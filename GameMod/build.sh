#!/usr/bin/env bash
# Builds ddhook.so (logging-only hook library for darkest.bin.x86_64).
# Needs: gcc, cmake, git. funchook is built once into ~/funchook-root.
# I could not test the funchook build step myself: if cmake complains about an option name,
# check the build options in funchook's README (https://github.com/kubo/funchook).
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
PREFIX="${FUNCHOOK_PREFIX:-$HOME/funchook-root}"

if [ ! -f "$PREFIX/include/funchook.h" ]; then
  git clone --recursive https://github.com/kubo/funchook.git "$HERE/funchook-src"
  cmake -S "$HERE/funchook-src" -B "$HERE/funchook-src/build" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
        -DFUNCHOOK_BUILD_STATIC=ON -DFUNCHOOK_BUILD_SHARED=OFF \
        -DFUNCHOOK_BUILD_TESTS=OFF \
        -DCMAKE_INSTALL_PREFIX="$PREFIX"
  cmake --build "$HERE/funchook-src/build" -j
  cmake --install "$HERE/funchook-src/build"
fi

LIBDIR="$PREFIX/lib"; [ -d "$PREFIX/lib64" ] && LIBDIR="$PREFIX/lib64"

# funchook is built on a disassembler library (distorm by default, or capstone/zydis). A static
# libfunchook.a does NOT contain it, so it must be linked in too; otherwise the .so builds fine but the
# game dies at startup with "undefined symbol: distorm_decompose64".
EXTRA=()
if nm "$LIBDIR/libfunchook.a" 2>/dev/null | grep -q ' U distorm_'; then
  DISTORM="$(find "$PREFIX" "$HERE/funchook-src/build" -name 'libdistorm*.a' 2>/dev/null | head -1)"
  [ -n "$DISTORM" ] || { echo "libfunchook.a needs distorm but libdistorm.a was not found" >&2; exit 1; }
  EXTRA+=("$DISTORM")
elif nm "$LIBDIR/libfunchook.a" 2>/dev/null | grep -q ' U cs_'; then
  EXTRA+=(-lcapstone)
elif nm "$LIBDIR/libfunchook.a" 2>/dev/null | grep -q ' U Zydis'; then
  ZYDIS="$(find "$PREFIX" "$HERE/funchook-src/build" -name 'libZydis*.a' 2>/dev/null | head -1)"
  [ -n "$ZYDIS" ] || { echo "libfunchook.a needs Zydis but it was not found" >&2; exit 1; }
  EXTRA+=("$ZYDIS")
fi

# --no-undefined makes any missing symbol a build error instead of a crash inside the game.
gcc -Wall -Wextra -O2 -shared -fPIC -fno-strict-aliasing -Wl,--no-undefined \
    -I"$PREFIX/include" -o "$HERE/ddhook.so" "$HERE/ddhook.c" \
    -L"$LIBDIR" -lfunchook ${EXTRA[@]+"${EXTRA[@]}"} -ldl -lpthread
file "$HERE/ddhook.so"
echo "Built $HERE/ddhook.so"
echo "Steam launch options:  LD_PRELOAD=$HERE/ddhook.so %command%"
