// ddhook.c - logging-only hook library for Darkest Dungeon 1 (Linux x86_64, darkest.bin.x86_64)
//
// What it does: finds a handful of game functions by NAME in the executable's own symbol table,
// hooks them with funchook, and writes every call (arguments + a peek at the objects they point to)
// to a log file. It changes nothing in the game. Use the log to work out which ids / struct fields
// belong to which Archipelago location, then build the real bridge on top of this.
//
// Build: see build.sh.  Use: Steam launch options ->  LD_PRELOAD=/full/path/ddhook.so %command%
// Log:   ~/ddhook.log (override with DDHOOK_LOG=/some/file)

#define _GNU_SOURCE
#include <ctype.h>
#include <dlfcn.h>
#include <elf.h>
#include <fcntl.h>
#include <link.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>

#include <funchook.h>

typedef uintptr_t u64;

static FILE *g_log;
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static __thread int g_depth;
static struct timespec g_t0;

static void logf_(const char *fmt, ...) {
    if (!g_log) return;
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    long ms = (t.tv_sec - g_t0.tv_sec) * 1000 + (t.tv_nsec - g_t0.tv_nsec) / 1000000;
    pthread_mutex_lock(&g_mu);
    fprintf(g_log, "[%7ld ms] %*s", ms, g_depth * 2, "");
    va_list ap;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fputc('\n', g_log);
    pthread_mutex_unlock(&g_mu);
}

// ---------------------------------------------------------------- safe memory peeking
// process_vm_readv on our own pid returns an error instead of crashing on bad addresses.
static size_t safe_read(u64 addr, void *buf, size_t n) {
    struct iovec l = {buf, n}, r = {(void *)addr, n};
    ssize_t k = process_vm_readv(getpid(), &l, 1, &r, 1, 0);
    return k < 0 ? 0 : (size_t)k;
}

static int looks_like_ptr(u64 v) { return v >= 0x10000 && v < 0x00007fffffffffffULL; }

// If p points at a printable NUL-terminated string of >= 3 chars, copy it to out.
static int probe_string(u64 p, char *out, size_t cap) {
    char tmp[64];
    size_t got = safe_read(p, tmp, sizeof tmp);
    if (got < 4) return 0;
    size_t i = 0;
    while (i < got && i + 1 < cap && tmp[i] && isprint((unsigned char)tmp[i])) {
        out[i] = tmp[i];
        i++;
    }
    if (i < 3 || (i < got && tmp[i] != 0)) return 0;
    out[i] = 0;
    return 1;
}

// Hex-dump `size` bytes at addr as 8-byte words; for every word that looks like a pointer, show the
// string it points at, or (one level deeper) the strings that its target's own pointers point at.
// This is how item ids / names are usually found inside a native object.
static void dump_object(const char *what, u64 addr, size_t size) {
    if (!looks_like_ptr(addr)) {
        logf_("  %s = 0x%lx (not a pointer)", what, (unsigned long)addr);
        return;
    }
    u64 words[64];
    if (size > sizeof words) size = sizeof words;
    size_t got = safe_read(addr, words, size);
    logf_("  %s @ 0x%lx (%zu bytes readable)", what, (unsigned long)addr, got);
    for (size_t i = 0; i + 8 <= got; i += 8) {
        u64 w = words[i / 8];
        char s[64];
        if (looks_like_ptr(w) && probe_string(w, s, sizeof s)) {
            logf_("    +0x%02zx: 0x%016lx  -> \"%s\"", i, (unsigned long)w, s);
        } else if (looks_like_ptr(w)) {
            u64 inner[6];
            size_t g2 = safe_read(w, inner, sizeof inner);
            int shown = 0;
            for (size_t j = 0; j + 8 <= g2 && !shown; j += 8) {
                if (looks_like_ptr(inner[j / 8]) && probe_string(inner[j / 8], s, sizeof s)) {
                    logf_("    +0x%02zx: 0x%016lx  -> [+0x%zx] -> \"%s\"", i, (unsigned long)w, j, s);
                    shown = 1;
                }
            }
            if (!shown) logf_("    +0x%02zx: 0x%016lx  (ptr)", i, (unsigned long)w);
        } else {
            logf_("    +0x%02zx: 0x%016lx  (%u, %u)", i, (unsigned long)w, (unsigned)(w & 0xffffffffu),
                  (unsigned)(w >> 32));
        }
    }
}

// ---------------------------------------------------------------- target table
enum {
    T_AttemptPurchase,
    T_DoFreePurchase,
    T_DoFreeUnpurchase,
    T_QuestOnRaidFinish,
    T_EstateOnRaidFinish,
    T_AddEstateItem,
    T_AddInventorySystem,
    T_RaidReadPage,
    T_RefreshUpgrades,
    T_LogBuildingUpgrade,
    T_COUNT
};

typedef u64 (*anyfn)(u64, u64, u64, u64, u64, u64);

struct target {
    const char *label;
    const char *needle;      // substring of the mangled name, cheap prefilter
    const char *demangled;   // exact demangled name, or prefix when largest != 0
    int largest;             // 1: demangled is a prefix; of all matches take the biggest function
    int dump_arg;            // which argument (0..5) to hex-dump, -1 for none
    size_t dump_size;
    // filled at runtime
    u64 addr;
    size_t size;
    anyfn orig;
};

static struct target g_t[T_COUNT] = {
    [T_AttemptPurchase] = {"Upgrade::AttemptPurchase", "AttemptPurchase",
                           "Upgrade::AttemptPurchase(Upgrade::PurchaseIdentifier const&)", 0, 0, 32},
    [T_DoFreePurchase] = {"Upgrade::DoFreePurchase", "DoFreePurchase",
                          "Upgrade::DoFreePurchase(Upgrade::PurchaseIdentifier const&)", 0, 0, 32},
    [T_DoFreeUnpurchase] = {"Upgrade::DoFreeUnpurchase", "DoFreeUnpurchase",
                            "Upgrade::DoFreeUnpurchase(Upgrade::PurchaseIdentifier const&)", 0, 0, 32},
    [T_QuestOnRaidFinish] = {"Quest::System::OnRaidFinish", "OnRaidFinish",
                             "Quest::System::OnRaidFinish(Campaign::RaidFinishResults const&)", 0, 1, 192},
    [T_EstateOnRaidFinish] = {"Estate::System::OnRaidFinish", "OnRaidFinish",
                              "Estate::System::OnRaidFinish(Campaign::RaidFinishResults const&)", 0, 1, 192},
    [T_AddEstateItem] = {"Estate::System::AddEstateItem", "AddEstateItem",
                         "Estate::System::AddEstateItem(Inventory::Item const*)", 0, 1, 96},
    [T_AddInventorySystem] = {"Estate::System::AddInventorySystem", "AddInventorySystem",
                              "Estate::System::AddInventorySystem(", 1, 1, 64},
    [T_RaidReadPage] = {"Journal::System::RaidReadPage", "RaidReadPage",
                        "Journal::System::RaidReadPage(unsigned int, bool)", 0, -1, 0},
    [T_RefreshUpgrades] = {"Town::RefreshUpgrades", "RefreshUpgrades", "Town::RefreshUpgrades()", 0, -1, 0},
    [T_LogBuildingUpgrade] = {"Town::LogBuildingUpgrade", "LogBuildingUpgrade",
                              "Town::LogBuildingUpgrade(unsigned int const&, unsigned int)", 0, 0, 8},
};

// ---------------------------------------------------------------- generic pass-through hooks
// Every hook has the same shape: take the six integer/pointer argument registers, log them, call the
// original with the same six values, log and return rax. That is correct for any function whose
// arguments are integers/pointers (no floats) and whose result fits in rax. Check each hooked
// function in Ghidra before relying on that for anything beyond logging.
static u64 run_hook(int idx, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f) {
    struct target *t = &g_t[idx];
    if (!t->orig) return 0;  // should be impossible: a hook only runs once its trampoline exists
    u64 args[6] = {a, b, c, d, e, f};
    logf_("> %s(0x%lx, 0x%lx, 0x%lx, 0x%lx)", t->label, (unsigned long)a, (unsigned long)b,
          (unsigned long)c, (unsigned long)d);
    if (t->dump_arg >= 0) dump_object("arg", args[t->dump_arg], t->dump_size);
    g_depth++;
    u64 r = t->orig(a, b, c, d, e, f);
    g_depth--;
    logf_("< %s = 0x%lx", t->label, (unsigned long)r);
    return r;
}

#define DEFHOOK(ID)                                                                     \
    static u64 hook_##ID(u64 a, u64 b, u64 c, u64 d, u64 e, u64 f) {                    \
        return run_hook(T_##ID, a, b, c, d, e, f);                                      \
    }
DEFHOOK(AttemptPurchase)
DEFHOOK(DoFreePurchase)
DEFHOOK(DoFreeUnpurchase)
DEFHOOK(QuestOnRaidFinish)
DEFHOOK(EstateOnRaidFinish)
DEFHOOK(AddEstateItem)
DEFHOOK(AddInventorySystem)
DEFHOOK(RaidReadPage)
DEFHOOK(RefreshUpgrades)
DEFHOOK(LogBuildingUpgrade)

static void *const g_hooks[T_COUNT] = {
    [T_AttemptPurchase] = hook_AttemptPurchase,
    [T_DoFreePurchase] = hook_DoFreePurchase,
    [T_DoFreeUnpurchase] = hook_DoFreeUnpurchase,
    [T_QuestOnRaidFinish] = hook_QuestOnRaidFinish,
    [T_EstateOnRaidFinish] = hook_EstateOnRaidFinish,
    [T_AddEstateItem] = hook_AddEstateItem,
    [T_AddInventorySystem] = hook_AddInventorySystem,
    [T_RaidReadPage] = hook_RaidReadPage,
    [T_RefreshUpgrades] = hook_RefreshUpgrades,
    [T_LogBuildingUpgrade] = hook_LogBuildingUpgrade,
};

// ---------------------------------------------------------------- symbol lookup (reads .symtab from disk)
typedef char *(*demangle_fn)(const char *, char *, size_t *, int *);

static int base_cb(struct dl_phdr_info *info, size_t sz, void *data) {
    (void)sz;
    *(u64 *)data = info->dlpi_addr;  // first entry is the main program: 0 for a fixed-address (EXEC) binary
    return 1;
}

static int resolve_symbols(const char *exe_path) {
    // The C++ demangler lives in libstdc++. Use whichever copy is already in the process; if the game
    // links it statically the symbol is in the exe itself (found below), else load the system one.
    demangle_fn demangle = (demangle_fn)dlsym(RTLD_DEFAULT, "__cxa_demangle");
    if (!demangle) {
        void *h = dlopen("libstdc++.so.6", RTLD_NOW | RTLD_GLOBAL);
        if (h) demangle = (demangle_fn)dlsym(h, "__cxa_demangle");
    }
    if (!demangle) {
        logf_("ERROR: no __cxa_demangle available (dlsym and dlopen of libstdc++.so.6 both failed)");
        return 0;
    }
    int fd = open(exe_path, O_RDONLY);
    if (fd < 0) {
        logf_("ERROR: cannot open %s", exe_path);
        return 0;
    }
    struct stat st;
    fstat(fd, &st);
    unsigned char *map = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    if (map == MAP_FAILED) {
        logf_("ERROR: mmap failed");
        return 0;
    }
    Elf64_Ehdr *eh = (Elf64_Ehdr *)map;
    u64 base = 0;
    dl_iterate_phdr(base_cb, &base);
    Elf64_Shdr *sh = (Elf64_Shdr *)(map + eh->e_shoff);
    int found = 0;
    for (int s = 0; s < eh->e_shnum; s++) {
        if (sh[s].sh_type != SHT_SYMTAB) continue;
        Elf64_Sym *sym = (Elf64_Sym *)(map + sh[s].sh_offset);
        size_t n = sh[s].sh_size / sizeof(Elf64_Sym);
        const char *str = (const char *)(map + sh[sh[s].sh_link].sh_offset);
        for (size_t i = 0; i < n; i++) {
            if (ELF64_ST_TYPE(sym[i].st_info) != STT_FUNC || sym[i].st_shndx == SHN_UNDEF) continue;
            const char *name = str + sym[i].st_name;
            if (name[0] != '_' || name[1] != 'Z') continue;
            for (int t = 0; t < T_COUNT; t++) {
                struct target *tg = &g_t[t];
                if (!strstr(name, tg->needle)) continue;
                int status = 0;
                char *dm = demangle(name, NULL, NULL, &status);
                if (!dm) continue;
                int match = tg->largest ? strncmp(dm, tg->demangled, strlen(tg->demangled)) == 0
                                        : strcmp(dm, tg->demangled) == 0;
                free(dm);
                if (!match) continue;
                if (tg->addr && !(tg->largest && sym[i].st_size > tg->size)) continue;
                tg->addr = base + sym[i].st_value;
                tg->size = sym[i].st_size;
            }
        }
    }
    munmap(map, st.st_size);
    for (int t = 0; t < T_COUNT; t++) {
        if (g_t[t].addr) {
            found++;
            logf_("resolved %-36s @ 0x%lx (size 0x%zx)", g_t[t].label, (unsigned long)g_t[t].addr, g_t[t].size);
        } else {
            logf_("NOT FOUND %s", g_t[t].label);
        }
    }
    return found;
}

// ---------------------------------------------------------------- startup
static int install_hooks(void) {
    funchook_t *fh = funchook_create();
    int n = 0;
    for (int t = 0; t < T_COUNT; t++) {
        if (!g_t[t].addr) continue;
        void *target = (void *)g_t[t].addr;
        int rc = funchook_prepare(fh, &target, g_hooks[t]);
        if (rc != 0) {
            logf_("prepare FAILED for %s: %s", g_t[t].label, funchook_error_message(fh));
            continue;
        }
        g_t[t].orig = (anyfn)target;  // funchook replaces `target` with the trampoline to the original
        n++;
    }
    int rc = funchook_install(fh, 0);
    if (rc != 0) {
        logf_("install FAILED: %s", funchook_error_message(fh));
        return 0;
    }
    return n;
}

__attribute__((constructor)) static void ddhook_init(void) {
    char exe[512];
    ssize_t n = readlink("/proc/self/exe", exe, sizeof exe - 1);
    if (n <= 0) return;
    exe[n] = 0;
    // Steam helper processes also load LD_PRELOAD libraries; only act inside the game itself.
    if (!strstr(exe, "darkest.bin.x86_64") && !getenv("DDHOOK_FORCE")) return;

    // Steam runs the game in a container with a private /tmp, so default to the home directory,
    // which is shared with the host.
    char defpath[600];
    const char *home = getenv("HOME");
    snprintf(defpath, sizeof defpath, "%s/ddhook.log", home ? home : "/tmp");
    const char *path = getenv("DDHOOK_LOG");
    g_log = fopen(path ? path : defpath, "a");
    if (!g_log) return;
    setvbuf(g_log, NULL, _IOLBF, 0);
    clock_gettime(CLOCK_MONOTONIC, &g_t0);
    logf_("==== ddhook loaded into %s (pid %d) ====", exe, (int)getpid());

    int found = resolve_symbols(exe);
    if (found == 0) {
        logf_("no targets resolved, not hooking anything");
        return;
    }
    int hooked = install_hooks();
    logf_("hooks installed: %d of %d", hooked, T_COUNT);
}

#ifdef DDHOOK_TEST
// Only for the offline test: push fake calls through the hook wrappers.
void ddhook_selftest(void *item, void *res) {
    hook_AddEstateItem(0x1234, (u64)item, 0, 0, 0, 0);
    hook_QuestOnRaidFinish(0x1234, (u64)res, 0, 0, 0, 0);
    hook_RaidReadPage(0x1234, 7, 1, 0, 0, 0);
    hook_RefreshUpgrades(0, 0, 0, 0, 0, 0);
}
#endif
