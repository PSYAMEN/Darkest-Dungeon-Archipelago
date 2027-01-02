
#include "SaveModifier.hpp"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
#include <algorithm>
#include <filesystem>


void PrintJsonEscaped(const std::string& s) {
                std::putchar('"');
                for (unsigned char c : s) {
                    switch (c) {
                    case '"':  std::printf("\\\""); break;
                    case '\\': std::printf("\\\\"); break;
                    case '\b': std::printf("\\b");  break;
                    case '\f': std::printf("\\f");  break;
                    case '\n': std::printf("\\n");  break;
                    case '\r': std::printf("\\r");  break;
                    case '\t': std::printf("\\t");  break;
                    default:
                        if (c < 0x20u) {
                            std::printf("\\u%04x", static_cast<unsigned int>(c));
                        } else {
                            std::putchar(static_cast<int>(c));
                        }
                        break;
                    }
                }
                std::putchar('"');
            }

            void PrintIndent(int indent) {
                for (int i = 0; i < indent; ++i) {
                    std::printf("  ");
                }
            }

            void PrintVariantJson(const Content& v, int indent);

            void PrintObjJson(const Entry& obj, int indent) {
                if (obj.content.empty()) {
                    std::printf("{}");
                    return;
                }

                std::printf("{\n");
                size_t idx = 0;
                const size_t count = obj.content.size();
                for (const auto& [key, val] : obj.content) {
                    PrintIndent(indent + 1);
                    PrintJsonEscaped(key);
                    std::printf(": ");
                    PrintVariantJson(val, indent + 1);
                    if (++idx < count) {
                        std::putchar(',');
                    }
                    std::putchar('\n');
                }
                PrintIndent(indent);
                std::putchar('}');
            }

            void PrintVariantJson(const Content& v, int indent) {
                std::visit([indent](const auto& arg) {
                    using T = std::decay_t<decltype(arg)>;

                    if constexpr (std::is_same_v<T, bool>) {
                        std::printf("%s", arg ? "true" : "false");
                    } else if constexpr (std::is_same_v<T, char>) {
                        std::string s(1, arg);
                        PrintJsonEscaped(s);
                    } else if constexpr (std::is_same_v<T, TwoBool>) {
                        std::printf("{\"a\":%s,\"b\":%s}",
                            arg.a ? "true" : "false",
                            arg.b ? "true" : "false");
                    } else if constexpr (std::is_same_v<T, TwoInt>) {
                        std::printf("{\"a\":%d,\"b\":%d}", arg.a, arg.b);
                    } else if constexpr (std::is_same_v<T, int32_t>) {
                        std::printf("%d", arg);
                    } else if constexpr (std::is_same_v<T, float>) {
                        std::printf("%.9g", static_cast<double>(arg));
                    } else if constexpr (std::is_same_v<T, std::string>) {
                        PrintJsonEscaped(arg);
                    } else if constexpr (std::is_same_v<T, Entry>) {
                        if (arg.valid) {
                            std::printf("null");
                        } else {
                            PrintObjJson(arg, indent);
                        }
                    } else if constexpr (std::is_same_v<T, std::vector<int32_t>>) {
                        std::putchar('[');
                        for (size_t i = 0; i < arg.size(); ++i) {
                            if (i > 0) std::printf(", ");
                            std::printf("%d", arg[i]);
                        }
                        std::putchar(']');
                    } else if constexpr (std::is_same_v<T, std::vector<float>>) {
                        std::putchar('[');
                        for (size_t i = 0; i < arg.size(); ++i) {
                            if (i > 0) std::printf(", ");
                            std::printf("%.9g", static_cast<double>(arg[i]));
                        }
                        std::putchar(']');
                    } else if constexpr (std::is_same_v<T, std::vector<std::string>>) {
                        std::putchar('[');
                        for (size_t i = 0; i < arg.size(); ++i) {
                            if (i > 0) std::printf(", ");
                            PrintJsonEscaped(arg[i]);
                        }
                        std::putchar(']');
                    }
                    }, v);
            }

        void PrintDsonAsJson(const Entry& root, int indent = 0) {
            PrintObjJson(root, indent);
            std::putchar('\n');
        }








constexpr uint8_t kMagic[4] = { 0x01, 0xB1, 0x00, 0x00 };
constexpr int32_t kHeaderSize = 64;

struct Meta1Entry {
    int32_t parentIndex = -1;
    int32_t meta2EntryIdx = 0;
    int32_t numDirectChildren = 0;
    int32_t numAllChildren = 0;
};
struct Meta2Entry {
    int32_t nameHash = 0;
    int32_t offset = 0;
    int32_t fieldInfo = 0;
};
enum class FieldHint {
        Auto,
        Object,
        Bool,
        Char,
        TwoBool,
        String,
        File,
        Int,
        Float,
        IntVector,
        StringVector,
        FloatArray,
        TwoInt
    };
using TypeHints = std::unordered_map<std::string, FieldHint>;


SaveModifier::SaveModifier(std::string s){
    upgrades_path=s+"persist.upgrades.json";
    trikets_path=s+"persist.estate.json";
    journal_path=s+"persist.journal.json";
    mission_path=s+"persist.progression.json";
}




uint16_t ReadU16LE(const uint8_t* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}
int32_t ReadI32LE(const uint8_t* p) {
    uint32_t u = static_cast<uint32_t>(p[0])
        | (static_cast<uint32_t>(p[1]) << 8)
        | (static_cast<uint32_t>(p[2]) << 16)
        | (static_cast<uint32_t>(p[3]) << 24);
    return static_cast<int32_t>(u);
}
float ReadFloatLE(const uint8_t* p) {
    uint32_t u = static_cast<uint32_t>(ReadI32LE(p));
    float f = 0.0f;
    std::memcpy(&f, &u, sizeof(float));
    return f;
}
Content DecodePayload(
    const std::string& name,
    const uint8_t* payload,
    size_t size,
    const TypeHints& hints
) {
    auto it = hints.find(name);
    FieldHint hint = (it != hints.end()) ? it->second : FieldHint::Auto;
    if (hint == FieldHint::Bool) {
        return size > 0 && payload[0] != 0;
    }
    if (hint == FieldHint::Char) {
        return size > 0 ? static_cast<char>(payload[0]) : '\0';
    }
    if (hint == FieldHint::Int && size >= 4) {
        return ReadI32LE(payload);
    }
    if (hint == FieldHint::Float && size >= 4) {
        return ReadFloatLE(payload);
    }
    if (hint == FieldHint::TwoBool && size >= 8) {
        return TwoBool(ReadI32LE(payload) != 0, ReadI32LE(payload + 4) != 0);
    }
    if (hint == FieldHint::TwoInt && size >= 8) {
        return TwoInt(ReadI32LE(payload), ReadI32LE(payload + 4));
    }
    if (hint == FieldHint::FloatArray) {
        std::vector<float> vec;
        for (size_t i = 0; i + 4 <= size; i += 4) vec.push_back(ReadFloatLE(payload + i));
        return vec;
    }
    if (hint == FieldHint::IntVector && size >= 4) {
        int32_t count = ReadI32LE(payload);
        std::vector<int32_t> vec;
        size_t pos = 4;
        for (int32_t i = 0; i < count && pos + 4 <= size; ++i, pos += 4) {
            vec.push_back(ReadI32LE(payload + pos));
        }
        return vec;
    }
    if (hint == FieldHint::StringVector && size >= 4) {
        int32_t count = ReadI32LE(payload);
        std::vector<std::string> vec;
        size_t pos = 4;
        for (int32_t i = 0; i < count && pos + 4 <= size; ++i) {
            int32_t slen = ReadI32LE(payload + pos);
            pos += 4;
            if (slen <= 0 || pos + static_cast<size_t>(slen) > size) break;
            size_t actual = static_cast<size_t>(slen);
            if (payload[pos + actual - 1] == 0) --actual;
            vec.emplace_back(reinterpret_cast<const char*>(payload + pos), actual);
            pos += static_cast<size_t>(slen);
        }
        return vec;
    }
    // Heuristic fallback
    if (size == 1) {
        return payload[0] <= 1 ? Content(payload[0] != 0) : Content(static_cast<char>(payload[0]));
    }
    if (size >= 4) {
        int32_t maybeLen = ReadI32LE(payload);
        if (maybeLen > 0 && static_cast<size_t>(maybeLen) + 4 == size) {
            const uint8_t* strStart = payload + 4;
            size_t actual = static_cast<size_t>(maybeLen);
            if (strStart[actual - 1] == 0) --actual;
            return std::string(reinterpret_cast<const char*>(strStart), actual);
        }
        if (size == 4) {
            return ReadI32LE(payload);
        }
        if (size == 8) {
            return TwoInt(ReadI32LE(payload), ReadI32LE(payload + 4));
        }
        if (size > 4 && (size % 4) == 0) {
            int32_t count = ReadI32LE(payload);
            if (count >= 0 && static_cast<size_t>(count) * 4 + 4 == size) {
                std::vector<int32_t> vec;
                for (int32_t i = 0; i < count; ++i) {
                    vec.push_back(ReadI32LE(payload + 4 + static_cast<size_t>(i) * 4));
                }
                return vec;
            }
        }
    }
    return std::string(reinterpret_cast<const char*>(payload), size);
}

Entry SaveModifier::GetFileContent(std::string p){
    std::ifstream file(p,std::ios::binary | std::ios::ate);
    if(!file) return Entry();
    std::streamsize size=file.tellg();
    if(size<=0)return Entry();

    std::vector<uint8_t> buf(static_cast<size_t>(size));
    file.seekg(0, std::ios::beg);
    if (!file.read(reinterpret_cast<char*>(buf.data()), size)) return Entry();

    
    if (buf.size() < kHeaderSize || !(buf.size() >= 4 && std::memcmp(buf.data(), kMagic, 4) == 0)) {
        throw std::runtime_error("Invalid DSON header or magic number");
    }
    int32_t numMeta1 = ReadI32LE(buf.data() + 20);
    int32_t meta1Offset = ReadI32LE(buf.data() + 24);
    int32_t numMeta2 = ReadI32LE(buf.data() + 44);
    int32_t meta2Offset = ReadI32LE(buf.data() + 48);
    int32_t dataLength = ReadI32LE(buf.data() + 56);
    int32_t dataOffset = ReadI32LE(buf.data() + 60);
    if (meta1Offset < 0 || meta2Offset < 0 || dataOffset < 0 ||
        static_cast<size_t>(dataOffset) + static_cast<size_t>(dataLength) > buf.size()) {
        throw std::runtime_error("DSON offsets out of bounds");
    }
    std::vector<Meta1Entry> meta1(static_cast<size_t>(numMeta1));
    for (int i = 0; i < numMeta1; ++i) {
        const uint8_t* p = buf.data() + meta1Offset + i * 16;
        meta1[i] = Meta1Entry{
            ReadI32LE(p), ReadI32LE(p + 4), ReadI32LE(p + 8), ReadI32LE(p + 12)
        };
    }
    std::vector<Meta2Entry> meta2(static_cast<size_t>(numMeta2));
    for (int i = 0; i < numMeta2; ++i) {
        const uint8_t* p = buf.data() + meta2Offset + i * 12;
        meta2[i] = Meta2Entry{ ReadI32LE(p), ReadI32LE(p + 4), ReadI32LE(p + 8) };
    }
    // Build sorted unique offsets for field-size heuristic
    std::vector<int32_t> offsets;
    offsets.reserve(meta2.size());
    for (const auto& m : meta2) offsets.push_back(m.offset);
    std::sort(offsets.begin(), offsets.end());
    offsets.erase(std::unique(offsets.begin(), offsets.end()), offsets.end());
    struct StackFrame {
        Entry* obj;
        int remainingChildren = 0;
    };
    Entry root;
    Entry* rootPtr=new Entry();
    std::vector<StackFrame> stack;
    stack.push_back(StackFrame{ rootPtr, numMeta1 > 0 ? meta1[0].numDirectChildren : 0 });
    const uint8_t* dataBase = buf.data() + dataOffset;
    for (size_t i = 0; i < meta2.size(); ++i) {
        const Meta2Entry& m = meta2[i];
        bool isObj = (m.fieldInfo & 1) != 0;
        uint32_t nameLen = (static_cast<uint32_t>(m.fieldInfo) >> 2) & 0x1FFu;
        uint32_t meta1Idx = (static_cast<uint32_t>(m.fieldInfo) >> 11) & 0xFFFFFu;
        size_t pos = static_cast<size_t>(m.offset);
        if (pos + nameLen > static_cast<size_t>(dataLength)) {
            throw std::runtime_error("Field name out of bounds");
        }
        std::string name(reinterpret_cast<const char*>(dataBase + pos),
            nameLen > 0 && dataBase[pos + nameLen - 1] == 0 ? nameLen - 1 : nameLen);
        pos += nameLen;
        auto& currentObj = stack.back().obj;
        if (isObj) {
            Entry* childObj = &currentObj->content[name].emplace<Entry>();
            int directChildren = (meta1Idx < meta1.size()) ? meta1[meta1Idx].numDirectChildren : 0;
            if (--stack.back().remainingChildren <= 0 && stack.size() > 1) {
                stack.pop_back();
            }
            if (directChildren > 0) {
                stack.push_back(StackFrame{ childObj, directChildren });
            }
        } else {
            size_t nextOff = static_cast<size_t>(dataLength);
            auto upper = std::upper_bound(offsets.begin(), offsets.end(), m.offset);
            if (upper != offsets.end()) nextOff = static_cast<size_t>(*upper);
            size_t alignedPos = (nextOff - pos == 1) ? pos : ((pos + 3u) & ~size_t(3u));
            const uint8_t* payload = dataBase + (alignedPos <= nextOff ? alignedPos : pos);
            size_t payloadSize = (alignedPos <= nextOff) ? (nextOff - alignedPos) : (nextOff - pos);
            currentObj->content[name] = DecodePayload(name, payload, payloadSize, { { "upgrades", FieldHint::Char } });
            if (--stack.back().remainingChildren <= 0 && stack.size() > 1) {
                stack.pop_back();
            }
        }
    }
    Entry result=std::move(*rootPtr);
    delete rootPtr;
    return result;

}


using Bytes = std::vector<uint8_t>;
 
void SetI32(Bytes& b, size_t at, int32_t v) {
    uint32_t u = static_cast<uint32_t>(v);
    for (int i = 0; i < 4; ++i) b[at + i] = static_cast<uint8_t>(u >> (8 * i));
}
void PushI32(Bytes& b, int32_t v) {
    b.resize(b.size() + 4);
    SetI32(b, b.size() - 4, v);
}
void PushFloat(Bytes& b, float f) {
    int32_t v;
    std::memcpy(&v, &f, 4);
    PushI32(b, v);
}
void Align(Bytes& b) {
    while (b.size() % 4) b.push_back(0);
}
void PushString(Bytes& b, const std::string& s) {
    Align(b);
    PushI32(b, static_cast<int32_t>(s.size() + 1));
    b.insert(b.end(), s.begin(), s.end());
    b.push_back(0);
}
 
struct Tables {
    Bytes meta1, meta2, data;
 
    void AddField(const std::string& name, const Content& value, int32_t parent) {
        uint32_t hash = 0;
        for (unsigned char c : name) hash = hash * 53 + c;
 
        const Entry* obj = std::get_if<Entry>(&value);
        int32_t meta2Index = static_cast<int32_t>(meta2.size() / 12);
        int32_t meta1Index = static_cast<int32_t>(meta1.size() / 16);
 
        uint32_t info = static_cast<uint32_t>(name.size() + 1) << 2;
        if (obj) info |= 1u | (static_cast<uint32_t>(meta1Index) << 11);
 
        PushI32(meta2, static_cast<int32_t>(hash));
        PushI32(meta2, static_cast<int32_t>(data.size()));
        PushI32(meta2, static_cast<int32_t>(info));
        data.insert(data.end(), name.begin(), name.end());
        data.push_back(0);
 
        if (!obj) {
            AddValue(value);
            return;
        }
 
        size_t at = meta1.size();
        PushI32(meta1, parent);
        PushI32(meta1, meta2Index);
        PushI32(meta1, static_cast<int32_t>(obj->content.size()));
        PushI32(meta1, 0);  // all descendants, filled in below
        for (const auto& [key, val] : obj->content) AddField(key, val, meta1Index);
        SetI32(meta1, at + 12, static_cast<int32_t>(meta2.size() / 12) - meta2Index - 1);
    }
 
    void AddValue(const Content& value) {
        std::visit([this](const auto& v) {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, bool> || std::is_same_v<T, char>) {
                data.push_back(static_cast<uint8_t>(v));  // 1 byte, not aligned
            } else if constexpr (std::is_same_v<T, std::string>) {
                PushString(data, v);
            } else if constexpr (std::is_same_v<T, int32_t>) {
                Align(data); PushI32(data, v);
            } else if constexpr (std::is_same_v<T, float>) {
                Align(data); PushFloat(data, v);
            } else if constexpr (std::is_same_v<T, TwoBool> || std::is_same_v<T, TwoInt>) {
                Align(data); PushI32(data, v.a); PushI32(data, v.b);
            } else if constexpr (std::is_same_v<T, std::vector<int32_t>>) {
                Align(data); PushI32(data, static_cast<int32_t>(v.size()));
                for (int32_t x : v) PushI32(data, x);
            } else if constexpr (std::is_same_v<T, std::vector<float>>) {
                Align(data);
                for (float x : v) PushFloat(data, x);
            } else if constexpr (std::is_same_v<T, std::vector<std::string>>) {
                Align(data); PushI32(data, static_cast<int32_t>(v.size()));
                for (const auto& s : v) PushString(data, s);
            }
        }, value);
    }
};

 
// Overwrites an existing DSON save with `root`. The old file is kept as .bak.

bool SaveModifier::WriteDsonFile(const Entry& root, const std::string& path){
 Bytes out(64);
    std::ifstream in(path, std::ios::binary);
    if (!in.read(reinterpret_cast<char*>(out.data()), 64)) return false;
    in.close();
 
    Tables t;
    for (const auto& [key, val] : root.content) t.AddField(key, val, -1);
 
    int32_t meta2Offset = static_cast<int32_t>(64 + t.meta1.size());
    int32_t dataOffset = static_cast<int32_t>(meta2Offset + t.meta2.size());
    SetI32(out, 16, static_cast<int32_t>(t.meta1.size()));
    SetI32(out, 20, static_cast<int32_t>(t.meta1.size() / 16));
    SetI32(out, 24, 64);
    SetI32(out, 44, static_cast<int32_t>(t.meta2.size() / 12));
    SetI32(out, 48, meta2Offset);
    SetI32(out, 56, static_cast<int32_t>(t.data.size()));
    SetI32(out, 60, dataOffset);
    for (const Bytes* part : {&t.meta1, &t.meta2, &t.data})
        out.insert(out.end(), part->begin(), part->end());
 
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::copy_file(path, path + ".bak", fs::copy_options::overwrite_existing, ec);
    if (ec) return false;
 
    std::ofstream tmp(path + ".tmp", std::ios::binary | std::ios::trunc);
    tmp.write(reinterpret_cast<const char*>(out.data()), static_cast<std::streamsize>(out.size()));
    tmp.close();
    if (!tmp) return false;
    fs::rename(path + ".tmp", path, ec);
    return !ec;
}

int32_t SaveModifier::StringHash(const std::string& str) {
    uint32_t hash = 0;
    for (unsigned char c : str) {
        hash = hash * 53 + c;
    }
    return static_cast<int32_t>(hash);
}

void SaveModifier::AddUpgrade(Upgrade u){
    Entry file=GetFileContent(upgrades_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    int new_highest = static_cast<int>(std::get<Entry>(base.content.at("purchases")).content.size());

    Entry new_upgrade;
    new_upgrade.valid=true;
    new_upgrade.content["instance_number"]=u.instance_number;//will always be 0
    new_upgrade.content["tree_id"]=StringHash(u.tree_id);
    new_upgrade.content["requirement_code"]=u.requirement_code;
    new_upgrade.content["is_purchased"]=u.is_purchased;
    std::get<Entry>(base.content.at("purchases")).content[std::to_string(new_highest)]=new_upgrade;

    WriteDsonFile(file,upgrades_path);
}

void SaveModifier::AddTrinket(Trinket t){
    Entry file=GetFileContent(trikets_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    Entry& trinkets = std::get<Entry>(base.content.at("trinkets"));
    Entry& items = std::get<Entry>(trinkets.content.at("items"));
    int new_highest = static_cast<int>(items.content.size());
    if (t.id == "dd_trinket") {
        Entry& dd_trinkets = std::get<Entry>(
            base.content.at("darkest_dungeon_trinket_unlocks")
        );

        if (dd_trinkets.content.size() == 0) {
            Entry dd_trinket;
            dd_trinket.content["amount"] = int32_t{1};
            dd_trinket.content["trinket_id"] = StringHash("dd_trinket");

            dd_trinkets.content["0"] = dd_trinket;
        }
        else {
            Entry& dd_trinket = std::get<Entry>(
                dd_trinkets.content.at("0")
            );

            int32_t& amount = std::get<int32_t>(
                dd_trinket.content.at("amount")
            );

            amount++;
        }

        WriteDsonFile(file,trikets_path);
        return;
    }
    Entry new_upgrade;
    new_upgrade.valid=true;
    new_upgrade.content["id"]=t.id;//will always be 0
    new_upgrade.content["type"]=t.type;
    new_upgrade.content["amount"]=t.amount;
    new_upgrade.content["added_buffs"]=t.added_buffs;
    new_upgrade.content["hero_name"]=t.hero_name;
    new_upgrade.content["previous_trinket_id"]=t.previous_trinket_id;
    new_upgrade.content["did_transform"]=t.did_transform;
    new_upgrade.content["trinkets_gained_count"]=t.trinkets_gained_count;
    
    items.content[std::to_string(new_highest)]=new_upgrade;

    WriteDsonFile(file,trikets_path);
}

void SaveModifier::AddJournal(int j){
    Entry file=GetFileContent(journal_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    std::vector<int>& pages = std::get<std::vector<int32_t>>(base.content.at("read_page_indexes"));
    pages.push_back(j);

    WriteDsonFile(file,journal_path);

}

void SaveModifier::AddMission(Mission m){
    Entry file=GetFileContent(mission_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    Entry& quests = std::get<Entry>(base.content.at("completed_plot_quests_data"));
    int new_highest = static_cast<int>(quests.content.size());

    Entry new_mission;
    new_mission.valid=true;
    new_mission.content["plot_quest_id"]=StringHash(m.plot_quest_id);
    new_mission.content["heroes"]=Entry();
    quests.content[std::to_string(new_highest)]=new_mission;

    WriteDsonFile(file,mission_path);
}


Entry SaveModifier::GetNewUpgrade(){
    Entry file=GetFileContent(upgrades_path);

    Entry new_upgrades;
    new_upgrades.valid=true;

    Entry* node=&file;
    for(const char* name : {"base_root","purchases"}){
        auto it=node->content.find(name);
        Entry* next = it==node->content.end() ? nullptr : std::get_if<Entry>(&it->second);
        if(!next){
            std::cerr<<"No '"<<name<<"' in "<<upgrades_path<<'\n';
            return new_upgrades;
        }
        node=next;
    }

    for(const auto& [key,value] : node->content){
        if(previous_upgrades.content.find(key)==previous_upgrades.content.end()){
            new_upgrades.content[key]=value;
        }
    }
    new_upgrades.content=node->content;   // every purchase, every time
    return new_upgrades;
}

Entry SaveModifier::GetNewTrinket(){
    Entry file=GetFileContent(trikets_path);

    Entry new_trinkets;
    new_trinkets.valid=true;

    Entry* node=&file;
    for(const char* name : {"base_root","trinkets","items"}){
        auto it=node->content.find(name);
        Entry* next = it==node->content.end() ? nullptr : std::get_if<Entry>(&it->second);
        if(!next){
            std::cerr<<"No '"<<name<<"' in "<<trikets_path<<'\n';
            return new_trinkets;    // nothing to send
        }
        node=next;
    }

    for(const auto& [key,value] : node->content){
        if(previous_trinkets.content.find(key)==previous_trinkets.content.end()){
            new_trinkets.content[key]=value;
        }
    }
    previous_trinkets=*node;
    return new_trinkets;
}

std::vector<int32_t> SaveModifier::GetNewJournal(){
    Entry file=GetFileContent(journal_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    std::vector<int32_t>& pages = std::get<std::vector<int32_t>>(base.content.at("read_page_indexes"));
    
    std::vector<int32_t> new_journal;
    for (int value : pages) {
        if (std::find(previous_journal.begin(), previous_journal.end(), value) == previous_journal.end()) {
            new_journal.push_back(value);
        }
    }
    previous_journal=pages;
    return new_journal;
}


/*
 * Building upgrade tree IDs
 *
 * id                               tree_id
 * --------------------------------------------
 * abbey.meditation                   880614383
 * abbey.prayer                       749215772
 * abbey.flagellation               -1071019785 
 *
 * tavern.bar                        1860802631
 * tavern.gambling                   1726731527
 * tavern.brothel                    1443689946
 *
 * sanitarium.cost                     32447680
 * sanitarium.slots                  1845516984
 * sanitarium.disease_quirk_cost    -1673338944
 *
 * blacksmith.weapon                 -884840462
 * blacksmith.armour                -1390846426
 * blacksmith.cost                  -1124022139
 *
 * guild.skill_levels                -166715556
 * guild.cost                       -1342456868
 *
 * stage_coach.numrecruits           -188906476
 * stage_coach.rostersize             802358465
 *
 * nomad_wagon.numitems              2122168966
 * nomad_wagon.cost                 -1793737067
 *
 * camping_trainer.cost               191263014
 */

void SaveModifier::RemoveJournal(std::vector<int32_t> j){
    Entry file=GetFileContent(journal_path);
    Entry& base = std::get<Entry>(file.content.at("base_root"));
    std::vector<int>& pages = std::get<std::vector<int32_t>>(base.content.at("read_page_indexes"));
    pages=j;

    WriteDsonFile(file,journal_path);
}

