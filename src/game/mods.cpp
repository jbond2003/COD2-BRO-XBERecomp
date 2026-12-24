// Mods: folders under mods\ beside the exe, one for each mod.
//
//   mods\<mod>\weapons\<weapon>.txt   lines of a setting and its value ("fireTime 0.1"): only those change
//   mods\<mod>\textures\              images named as the texture dump names them, as in textures\replacement
//   mods\<mod>\missions\<mission>.txt  weapons brought into a mission from another (mission_weapons.cpp)
//   originals\weapons\                every weapon the game has loaded, written here to copy from; never read
//                                     (not under mods\, whose changes make the textures load again)
//
// Mods are taken in the order of their names; where two change the same thing the later one's counts.
//
// The game keeps a weapon as text, a table of names and values in the mission's pack, and turns it into a weapon when
// the mission loads: BG_ParseWeaponFile (0x2BC7D0: the weapon's name, its table) looks each of its 266 settings
// (0x8D2440: name, offset, type) up in the table with NameTable_Find (0x249A0) and reads the text it finds. While it
// does, a setting a mod gives is found with the mod's text instead, so every kind of setting is read by the game's own
// code. The files are read each time a mission loads.

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "app/app.h"
#include "core/log.h"
#include "cpu/x86_ops.h"
#include "gpu/texturedumper.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"
#include "mods.h"

using kernel::R32;
using kernel::W32;

X86_EXTERN_FUNC(decomp_sub_002BC7D0);
X86_EXTERN_FUNC(decomp_sub_000249A0);

namespace fs = std::filesystem;

namespace mods {

std::string Lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) { return char(std::tolower(ch)); });
    return s;
}

std::string Trim(const std::string& s) {
    const size_t a = s.find_first_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}

std::string Utf8(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(s.begin(), s.end());
}

std::string Text(uint32_t at) {
    return at ? std::string(reinterpret_cast<const char*>(kernel::HostPtr(at))) : std::string();
}

fs::path Root() { return app::ExeDir() / "mods"; }

// the mods in the order they are taken
std::vector<fs::path> Mods() {
    std::vector<fs::path> mods;
    std::error_code ec;
    for (fs::directory_iterator it(Root(), ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code one;
        if (it->is_directory(one)) mods.push_back(it->path());
    }
    std::sort(mods.begin(), mods.end(), [](const fs::path& a, const fs::path& b) {
        const std::string x = Lower(Utf8(a.filename())), y = Lower(Utf8(b.filename()));
        return x != y ? x < y : a < b;
    });
    return mods;
}

// the file of a folder with this name, in any case (Linux tells a.txt from A.txt)
fs::path FindFile(const fs::path& dir, const std::string& name) {
    std::error_code ec;
    for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec))
        if (Lower(Utf8(it->path().filename())) == Lower(name)) return it->path();
    return {};
}

}  // namespace mods

using namespace mods;

namespace {

constexpr uint32_t kFields = 0x8D2440, kFieldCount = 0x10A, kFieldSize = 12;
constexpr uint32_t kCvarChains = 0x9472F8, kCvarChainCount = 256, kCvarNext = 0x28;
constexpr uintmax_t kMostFile = 256 * 1024;  // a weapon's settings are a few KB
constexpr size_t kMostValue = 1023;
constexpr int kMostComplaints = 10;  // lines in the log for one file

// a weapon's name as a file name; empty for one that cannot be
std::string FileName(const std::string& weapon) {
    const bool ok = !weapon.empty() && weapon.find_first_of("/\\:*?\"<>|") == std::string::npos && weapon[0] != '.';
    return ok ? weapon + ".txt" : "";
}

const std::map<std::string, uint32_t>& FieldTypes() {  // by the setting's name in lower case
    static const auto types = [] {
        std::map<std::string, uint32_t> m;
        for (uint32_t i = 0; i < kFieldCount; i++)
            m.emplace(Lower(Text(R32(kFields + i * kFieldSize))), R32(kFields + i * kFieldSize + 8));
        return m;
    }();
    return types;
}

// The kinds of setting: 0 to 3 text, 4 and 5 (on or off) whole numbers, 6 numbers, 7 seconds, 8 to 14 one of a list of
// words (0x2AD160 has the lists). The game stops at a word it does not know, so a mod's is looked up here first.
struct Words {
    uint32_t list, count;
};
constexpr uint32_t kFirstWords = 8;
constexpr Words kWords[] = {{0x8D237C, 6}, {0x8D23D0, 13}, {0x8D2404, 6}, {0x8D2394, 5},
                            {0x8D23A8, 7}, {0x8D23C4, 3},  {0x8D241C, 9}};

// what is wrong with a value for a setting of a kind; empty when nothing is
std::string Wrong(uint32_t type, const std::string& value) {
    if (value.empty()) return "has no value";
    if (value.size() > kMostValue) return "has too long a value";
    if (type >= 4 && type <= 7) {
        char* end = nullptr;
        const double v = std::strtod(value.c_str(), &end);
        if (end == value.c_str() || *end || !std::isfinite(v) || std::fabs(v) > 1e6) return "needs a number";
    }
    if (type >= kFirstWords && type < kFirstWords + std::size(kWords)) {
        std::string all;
        for (uint32_t i = 0; i < kWords[type - kFirstWords].count; i++) {
            const std::string word = Text(R32(kWords[type - kFirstWords].list + i * 4));
            if (Lower(word) == Lower(value)) return "";
            all += (i ? ", " : "") + word;
        }
        return "needs one of: " + all;
    }
    return "";
}

// a mod's text in guest memory, kept for good (the weapon points at it) and once for each text: the address of a word
// that points at it, as NameTable_Find gives the game's own
uint32_t GuestCell(const std::string& text) {
    static std::unordered_map<std::string, uint32_t> cells;
    static uint32_t block = 0, left = 0;
    if (const auto it = cells.find(text); it != cells.end()) return it->second;
    constexpr uint32_t kBlock = 0x4000;
    const uint32_t size = (uint32_t(text.size()) + 1 + 4 + 3) & ~3u;
    if (size > left) {
        block = mem::AllocSystem(kBlock);
        left = block ? kBlock : 0;
        if (!block) return 0;
    }
    const uint32_t cell = block;
    block += size, left -= size;
    W32(cell, cell + 4);
    std::memcpy(kernel::HostPtr(cell + 4), text.c_str(), text.size() + 1);
    cells.emplace(text, cell);
    return cell;
}

using Settings = std::map<std::string, uint32_t>;  // a setting's name in lower case, its GuestCell

void ReadWeapon(const fs::path& file, const std::string& mod, Settings& out) {
    std::error_code ec;
    const uintmax_t size = fs::file_size(file, ec);
    std::ifstream in(file, std::ios::binary);
    if (ec || size > kMostFile || !in) {
        LOGE("mods: %s: %s could not be read", mod.c_str(), Utf8(file.filename()).c_str());
        return;
    }
    if (std::string all{std::istreambuf_iterator<char>(in), {}}; all.find('\0') != std::string::npos) {
        LOGR("mods: %s: %s is not a text file (or not saved as UTF-8)", mod.c_str(), Utf8(file.filename()).c_str());
        return;
    }
    in.clear();
    in.seekg(0);
    std::string line;
    int number = 0, taken = 0, skipped = 0;
    while (std::getline(in, line)) {
        number++;
        if (number == 1 && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3);  // Notepad's UTF-8 mark
        line = Trim(line);
        if (line.empty() || line[0] == '#' || line.rfind("//", 0) == 0) continue;
        const size_t gap = line.find_first_of(" \t");
        const std::string name = Lower(line.substr(0, gap));
        const std::string value = gap == std::string::npos ? "" : Trim(line.substr(gap));
        const auto type = FieldTypes().find(name);
        std::string wrong = type == FieldTypes().end() ? "is not a weapon setting" : Wrong(type->second, value);
        const uint32_t cell = wrong.empty() ? GuestCell(value) : 0;
        if (!cell) {
            if (wrong.empty()) wrong = "found no memory";
            if (++skipped <= kMostComplaints)
                LOGR("mods: %s: %s line %d left out: %.64s %s", mod.c_str(), Utf8(file.filename()).c_str(), number,
                     name.c_str(), wrong.c_str());
            continue;
        }
        out[name] = cell;
        taken++;
    }
    LOGR("mods: %s: %s, %d settings taken, %d left out", mod.c_str(), Utf8(file.filename()).c_str(), taken, skipped);
}

// the value the game's own table {count, {name, value}s} has for each name (lower case)
std::map<std::string, std::string> TableText(uint32_t table) {
    std::map<std::string, std::string> all;
    const uint32_t count = R32(table), entries = R32(table + 4);
    for (uint32_t i = 0; entries && i < count && i < 0x10000; i++) {
        const uint32_t name = R32(entries + i * 8), value = R32(entries + i * 8 + 4);
        if (name) all.emplace(Lower(Text(name)), Text(value));
    }
    return all;
}

std::string Mission() {
    for (uint32_t i = 0; i < kCvarChainCount; i++)
        for (uint32_t v = R32(kCvarChains + i * 4), n = 0; v && n < 4096; v = R32(v + kCvarNext), n++)
            if (Lower(Text(R32(v))) == "mapname") {
                std::string s = Text(R32(v + 4));
                return s.substr(s.find_last_of("/\\") + 1);  // npos + 1 is 0
            }
    return "";
}

// the weapon as the game has it, written once to be copied from; one that differs in another mission gets a file of
// its own with that mission's name
void WriteOriginal(const std::string& weapon, uint32_t table) {
    const fs::path dir = app::ExeDir() / "originals" / "weapons";
    std::error_code ec;
    fs::create_directories(Root(), ec);  // ready for a mod
    fs::create_directories(dir, ec);
    if (ec) return;
    const auto values = TableText(table);
    std::ostringstream text;
    text << "# " << weapon << ", as the game has it. This file is only for reading.\r\n"
         << "# To change the weapon, make a file with this name in mods\\<your mod>\\weapons with just the lines you\r\n"
         << "# change. Lines with # in front are settings this weapon does not use.\r\n\r\n";
    for (uint32_t i = 0; i < kFieldCount; i++) {
        const std::string name = Text(R32(kFields + i * kFieldSize));
        const auto v = values.find(Lower(name));
        const bool set = v != values.end() && !v->second.empty();
        text << (set ? "" : "# ") << name << (set ? " " + v->second : "") << "\r\n";
    }
    const std::string mission = Mission();
    for (const std::string& name : {weapon + ".txt", weapon + " (" + mission + ").txt"}) {
        const fs::path file = dir / name;
        if (fs::exists(file, ec)) {
            std::ifstream in(file, std::ios::binary);
            std::ostringstream had;
            had << in.rdbuf();
            if (had.str() == text.str()) return;
            if (FileName(mission).empty()) return;
            continue;
        }
        std::ofstream(file, std::ios::binary) << text.str();
        return;
    }
}

// the weapon being read: its table and what the mods change in it. A file is read by one thread at a time, and only
// that thread looks into this table
std::atomic<uint32_t> g_table{0};
Settings g_settings;

const bool g_textures = [] {
    gpu::texturedumper::g_mod_root = Root;
    gpu::texturedumper::g_mod_packs = [] {
        std::vector<fs::path> dirs;
        for (const fs::path& mod : Mods()) dirs.push_back(mod / "textures");
        std::reverse(dirs.begin(), dirs.end());  // the first to have an image gives it
        return dirs;
    };
    return true;
}();

}  // namespace

// BG_ParseWeaponFile (name, table)
X86_FUNC(sub_002BC7D0) {
    const std::string weapon = Text(R32(ctx.esp + 4));
    const uint32_t info = R32(ctx.esp + 8);
    const std::string file = FileName(weapon);
    g_settings.clear();
    if (info && !file.empty()) {
        WriteOriginal(weapon, info + 8);
        for (const fs::path& mod : Mods())
            if (const fs::path f = FindFile(mod / "weapons", file); !f.empty())
                ReadWeapon(f, Utf8(mod.filename()), g_settings);
    }
    g_table = g_settings.empty() ? 0 : info + 8;
    decomp_sub_002BC7D0(ctx, base);
    g_table = 0;
}

// NameTable_Find (ebx the table; the name's holder; ret 4) -> the address of the value's pointer, 0 when not found
X86_FUNC(sub_000249A0) {
    if (const uint32_t table = g_table.load(std::memory_order_relaxed); table && ctx.ebx == table) {
        const auto it = g_settings.find(Lower(Text(R32(R32(ctx.esp + 4)))));
        if (it != g_settings.end()) {
            ctx.eax = it->second;
            ctx.esp += 8;
            return;
        }
    }
    decomp_sub_000249A0(ctx, base);
}
