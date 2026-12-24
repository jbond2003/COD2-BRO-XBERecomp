// Weapons in missions that do not have them, from the mods folder (mods.cpp):
//
//   mods\<mod>\missions\<mission>.txt     the mission's folder in the game's files: prologue, oran, gela ...
//     weapon mg30cal                      the weapon is there for the mission to use
//     swap thompson mg30cal               and the player gets it wherever the mission gives a thompson
//
// A weapon is four things. In the main pack of each mission that has it (<mission>.cod) are its settings, text (the item
// .cfgstr: a table "WEAPONFILE:<name>", names, values), its two anim trees, which say what animations the gun and the
// arms play (.atrb), and its sounds, in the mission's bank (.wbk). Its models and animations are in that mission's
// weapons.cod.
// The game keeps a list of all its packs, each with the packs it needs beside it; a mission's main pack needs its own
// weapons.cod. So a second weapons.cod is put into that list (Pak_ParseFli, when the game starts), and the game loads
// it with the mission, finds things in it and lets it go again by itself. The settings are read here and given to the
// game's own BG_ParseWeaponFile after the mission's weapons (BG_InitDefaultWeapon), so the mission's own weapons keep
// their numbers, which saved games hold. The anim trees follow the mission's as its .atrb loads, the other mission's bank
// is loaded after the mission's, and the weapon is asked for ahead (G_RegisterWeapon), as the mission's scripts do.
//
// Packs load into a pool of blocks of 768 KB, 33 unless the game's own setting num_banks says otherwise; it is given
// as many more as the packs brought in take, and the game's main heap, which the pool is in, as much more room. The
// sound memory grows by the banks brought in. So the
// parts of the level have the room they had. Without such a mod nothing here changes.

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/log.h"
#include "cpu/x86_ops.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"
#include "mods.h"

using kernel::R32;
using kernel::W32;
using mods::Lower;
using mods::Text;

X86_EXTERN_FUNC(decomp_sub_0028CBD0);
X86_EXTERN_FUNC(decomp_sub_00043FB0);
X86_EXTERN_FUNC(decomp_sub_00248B60);
X86_EXTERN_FUNC(decomp_sub_000C8320);
X86_EXTERN_FUNC(decomp_sub_002909D0);
X86_EXTERN_FUNC(decomp_sub_002ACB00);
X86_EXTERN_FUNC(decomp_sub_002AEB70);
X86_EXTERN_FUNC(decomp_sub_002C2AA0);
X86_EXTERN_FUNC(decomp_sub_002CE8F0);

namespace {

namespace fs = std::filesystem;

constexpr uint32_t kZones = 0x95F638;  // the zone manager: +0x18 the list of packs, +0x34 the mission's, +0x38 those loaded
constexpr uint32_t kAnimTrees = 0x95F524;  // +4 the mission's anim trees: a count and the place of 12 bytes each {name, nodes}
constexpr uint32_t kWeaponCount = 0x95F4D4;
constexpr uint32_t kParseWeapon = 0x2BC7D0, kRelocateTable = 0x55B00, kHashName = 0x292FE0, kRegisterWeapon = 0x24ACC0, kCvarGet = 0x29C2D0,
                   kAllocPhysical = 0x1E763A;
constexpr uint32_t kNumBanks = 0x838440;  // "num_banks"
constexpr uint32_t kBlocks = 33, kMostBlocks = 64, kBlockSize = 0xC0000;
constexpr uint32_t kMostPack = 6;  // the largest weapons.cod in blocks, for a size not known (a disc image)
constexpr uint32_t kMainHeap = 0x901AF0, kSecondHeap = 0x901B08;  // start, end, size
constexpr char kWeaponPrefix[] = "WEAPONFILE:";

// where the script functions that take the player and a weapon's name come back to after looking the name up
constexpr uint32_t kPlayerLookups[] = {0x2F77B0, 0x2F7F51, 0x2F8062, 0x2F812D, 0x2F81CC,
                                       0x2F83C1, 0x2FCD47, 0x2FCE0D, 0x2FFC5E, 0x306BEC};

uint32_t Word(const std::vector<uint8_t>& d, size_t at) {
    uint32_t v = 0;
    if (at + 4 <= d.size()) std::memcpy(&v, d.data() + at, 4);
    return v;
}

std::string TextAt(const std::vector<uint8_t>& d, size_t at) {
    if (at >= d.size()) return "";
    const auto end = std::find(d.begin() + at, d.end(), 0);
    return end == d.end() ? "" : std::string(d.begin() + at, end);
}

// a pack's items by name (lower case): their place and size in the file. The pack: +0xC groups, from +0x1C 24 bytes
// each {name[12], sections, items (16 bits each), the sections' and items' places}; a section 28 bytes, its place
// first; an item 20 bytes {name, source, size, section, place in the section}
struct Item {
    uint64_t at;
    uint32_t size;
};
std::map<std::string, Item> Items(const std::string& pack) {
    std::map<std::string, Item> items;
    std::vector<uint8_t> d;
    if (!kernel::ReadGameFile(pack, 0, 0x20000, d) || Word(d, 0) != 0x4650414B) return items;  // "KAPF"
    for (uint32_t g = 0; g < Word(d, 0xC) && g < 16; g++) {
        const size_t group = 0x1C + g * 24;
        const uint32_t count = Word(d, group + 12) >> 16, sections = Word(d, group + 16), list = Word(d, group + 20);
        for (uint32_t i = 0; i < count; i++) {
            const size_t item = size_t(list) + i * 20;
            const uint64_t at = uint64_t(Word(d, size_t(sections) + Word(d, item + 12) * 28)) + Word(d, item + 16);
            items.emplace(Lower(TextAt(d, Word(d, item))), Item{at, Word(d, item + 8)});
        }
    }
    return items;
}

// a mission's weapon settings (.cfgstr) with its pointers made offsets from its start. It holds, at +0x10, a count and
// the place of its entries {name, ?, count, {name, value}s}; at +0x18 a table of chains: a word in one has in its low
// bits how far from itself what it points at is, above them how far on the chain's next word is (0 ends it)
struct Settings {
    std::vector<uint8_t> raw, text;
    std::map<std::string, uint32_t> weapons;  // each weapon (lower case), its entry
};

bool Relocate(std::vector<uint8_t>& d) {
    const uint32_t table = Word(d, 0x18), count = Word(d, table), chains = Word(d, table + 4);
    const uint32_t bits = Word(d, chains);
    if (!table || !count || count > 0x1000 || bits < 1 || bits > 30) return false;
    const uint32_t low = 31 - bits;
    size_t left = d.size();
    for (uint32_t i = 1; i < count; i++) {
        for (uint32_t p = Word(d, chains + i * 4);;) {
            if (p + 4 > d.size() || !left--) return false;
            uint32_t w = Word(d, p), to = 0, next = 0;
            if (w >> 31) {
                to = w & 0x40000000 ? w : w & 0x7FFFFFFF;
            } else {
                to = w & ((1u << low) - 1);
                if (to >> (low - 1)) to |= ~((1u << low) - 1);
                next = w >> low;
            }
            to += p;
            std::memcpy(d.data() + p, &to, 4);
            if (!next) break;
            p += next;
        }
    }
    return true;
}

struct Mission {
    std::string folder, pack;  // "gela", "D:\sp\gela\gela.cod"
};

std::string Folder(const std::string& pack) {  // sp\gela\gela.cod -> gela
    const size_t a = pack.find('\\'), b = a == std::string::npos ? a : pack.find('\\', a + 1);
    return b == std::string::npos ? "" : Lower(pack.substr(a + 1, b - a - 1));
}

const Settings& SettingsOf(const std::string& main_pack) {
    static std::map<std::string, Settings> all;
    if (const auto it = all.find(main_pack); it != all.end()) return it->second;
    Settings& s = all[main_pack];
    for (const auto& [name, item] : Items(main_pack)) {
        if (name.size() < 7 || name.compare(name.size() - 7, 7, ".cfgstr") != 0) continue;
        if (!kernel::ReadGameFile(main_pack, item.at, item.size, s.raw) || Word(s.raw, 0) != 0x43464753) continue;
        s.text = s.raw;
        if (!Relocate(s.text)) {
            LOGE("mission weapons: %s: its weapon settings could not be read", main_pack.c_str());
            s.raw.clear(), s.text.clear();
            break;
        }
        const uint32_t count = Word(s.text, 0x10), list = Word(s.text, 0x14);
        for (uint32_t i = 0; i < count && i < 0x1000; i++) {
            const uint32_t entry = Word(s.text, list + i * 4);
            const std::string title = TextAt(s.text, Word(s.text, entry));
            if (title.rfind(kWeaponPrefix, 0) == 0) s.weapons.emplace(Lower(title.substr(sizeof(kWeaponPrefix) - 1)), entry);
        }
        break;
    }
    return s;
}

// how many of a weapon's models and animations are not in the packs it would have (its mission's weapons.cod and the
// two always loaded)
int Missing(const Settings& s, uint32_t entry, const std::map<std::string, Item>& weapons) {
    static const auto always = [] {
        auto items = Items("D:\\sp\\global.cod");
        items.merge(Items("D:\\sp\\anim.cod"));
        return items;
    }();
    std::set<std::string> gone;
    const uint32_t count = Word(s.text, entry + 8), list = Word(s.text, entry + 12);
    const auto ends = [](const std::string& t, const char* e) {
        const size_t n = std::strlen(e);
        return t.size() >= n && t.compare(t.size() - n, n, e) == 0;
    };
    for (uint32_t i = 0; i < count && i < 0x1000; i++) {
        const std::string name = TextAt(s.text, Word(s.text, list + i * 8));
        const std::string value = Lower(TextAt(s.text, Word(s.text, list + i * 8 + 4)));
        const char* kind = ends(name, "Model") ? ".xbmesh" : ends(name, "Anim") ? ".xbanim" : nullptr;
        if (!kind || value.empty() || value == "none") continue;
        if (Word(s.text, list + i * 8 + 4) == 0) continue;  // (an empty setting points at the start: "SGFC")
        if (!weapons.count(value + kind) && !always.count(value + kind)) gone.insert(value + kind);
    }
    return int(gone.size());
}

// what the mods ask for in one mission
struct Wants {
    std::vector<std::string> weapons;                            // as asked, each once
    std::vector<std::pair<std::string, std::string>> swaps;      // what the mission gives, what it is instead
};

std::map<std::string, Wants> ReadWants() {
    std::map<std::string, Wants> all;
    for (const fs::path& mod : mods::Mods()) {
        std::error_code ec;
        std::vector<fs::path> files;
        for (fs::directory_iterator it(mod / "missions", ec), end; !ec && it != end; it.increment(ec))
            if (Lower(mods::Utf8(it->path().extension())) == ".txt") files.push_back(it->path());
        std::sort(files.begin(), files.end());
        for (const fs::path& file : files) {
            Wants& wants = all[Lower(mods::Utf8(file.stem()))];
            const auto weapon = [&](const std::string& w) {
                if (std::find(wants.weapons.begin(), wants.weapons.end(), w) == wants.weapons.end()) wants.weapons.push_back(w);
            };
            std::ifstream in(file, std::ios::binary);
            std::string line;
            for (int number = 1; number < 1000 && std::getline(in, line); number++) {
                if (number == 1 && line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3);  // Notepad's UTF-8 mark
                line = Lower(mods::Trim(line));
                if (line.empty() || line[0] == '#' || line.rfind("//", 0) == 0) continue;
                std::vector<std::string> words;
                for (size_t a = 0, b; (a = line.find_first_not_of(" \t", a)) != std::string::npos; a = b)
                    words.push_back(line.substr(a, (b = std::min(line.find_first_of(" \t", a), line.size())) - a));
                if (words.size() == 2 && words[0] == "weapon") {
                    weapon(words[1]);
                } else if (words.size() == 3 && words[0] == "swap") {
                    weapon(words[2]);
                    std::erase_if(wants.swaps, [&](const auto& s) { return s.first == words[1]; });  // the later counts
                    wants.swaps.emplace_back(words[1], words[2]);
                } else {
                    LOGR("mission weapons: %s: line %d left out: %.64s", mods::Utf8(file.filename()).c_str(), number,
                         line.c_str());
                }
            }
        }
    }
    return all;
}

// Every mission of the game's files, from its folders: the main pack is the one with the weapon settings
const std::vector<Mission>& Missions() {
    static const std::vector<Mission> all = [] {
        std::vector<Mission> found;
        // the game's own names, folder and main pack (they differ for Piano Lupo)
        for (const auto& [folder, main] : std::initializer_list<std::pair<const char*, const char*>>{
                 {"prologue", "prologue"}, {"oran", "oran"}, {"tunisia", "tunisia"}, {"kasspass", "kasspass"},
                 {"kassrine", "kassrine"}, {"liberatr", "liberatr"}, {"gela", "gela"}, {"piano", "lupo"},
                 {"troina", "troina"}, {"omaha", "omaha"}, {"mons", "mons"}, {"eilndrf", "eilndrf"},
                 {"buchholz", "buchholz"}, {"dragonth", "dragonth"}})
            found.push_back({folder, std::string("D:\\sp\\") + folder + "\\" + main + ".cod"});
        return found;
    }();
    return all;
}

std::string WeaponPack(const std::string& folder) { return "D:\\sp\\" + folder + "\\weapons.cod"; }

// the mission a weapon is taken from: the first with all of its models and animations, else the one with most
struct Source {
    const Mission* mission = nullptr;
    int missing = 0;
};
Source FindSource(const std::string& weapon) {
    static std::map<std::string, Source> known;
    if (const auto it = known.find(weapon); it != known.end()) return it->second;
    Source best;
    for (const Mission& m : Missions()) {
        const Settings& s = SettingsOf(m.pack);
        const auto entry = s.weapons.find(weapon);
        if (entry == s.weapons.end()) continue;
        const int missing = Missing(s, entry->second, Items(WeaponPack(m.folder)));
        if (!best.mission || missing < best.missing) best = {&m, missing};
        if (!missing) break;
    }
    return known[weapon] = best;
}

const Mission* FindMission(const std::string& folder) {
    for (const Mission& m : Missions())
        if (m.folder == folder) return &m;
    return nullptr;
}

// what is brought into a mission: from which missions, and which weapons
struct Plan {
    std::vector<std::pair<std::string, const Mission*>> weapons;
    std::set<std::string> packs;  // the other missions' folders
};
Plan MakePlan(const std::string& folder, const Wants& wants) {
    Plan plan;
    const Mission* here = FindMission(folder);
    if (!here) {
        LOGR("mission weapons: there is no mission %s", folder.c_str());
        return plan;
    }
    const Settings& own = SettingsOf(here->pack);
    for (const std::string& w : wants.weapons) {
        const auto mine = own.weapons.find(w);
        if (mine != own.weapons.end() && !Missing(own, mine->second, Items(WeaponPack(folder)))) continue;  // it has it
        const Source from = FindSource(w);
        if (!from.mission) {
            LOGR("mission weapons: %s: no mission has a weapon named %s", folder.c_str(), w.c_str());
            continue;
        }
        if (from.missing)
            LOGR("mission weapons: %s: %s from %s lacks %d of its models and animations", folder.c_str(), w.c_str(),
                 from.mission->folder.c_str(), from.missing);
        if (from.mission == here) continue;
        plan.weapons.emplace_back(w, from.mission);
        plan.packs.insert(from.mission->folder);
    }
    return plan;
}

std::map<std::string, Wants> g_wants;  // as the game's list of packs was given them, when it started
std::map<std::string, Plan> g_plans;
uint32_t g_more_blocks = 0;

void ReadPlans() {
    if (static bool read = false; !std::exchange(read, true)) {
        g_wants = ReadWants();
        for (const auto& [folder, wants] : g_wants) g_plans[folder] = MakePlan(folder, wants);
    }
}

// a pack in the game's list: +8 its name, +0x1C and +0x20 the packs it needs
uint32_t FindPack(const std::string& name) {
    const uint32_t list = R32(R32(kZones) + 0x18);
    for (uint32_t i = 0; list && i < R32(list + 0x10); i++) {
        const uint32_t pack = R32(R32(list + 0x14) + i * 4);
        if (Lower(Text(R32(pack + 8))) == name) return pack;
    }
    return 0;
}

struct Swap {
    uint32_t from, to;  // a name's hash, a weapon's number
};
std::vector<Swap> g_swaps;  // of the mission that is on; written while it loads, before its scripts run
std::vector<uint32_t> g_used;  // the weapons brought in and swapped to, by number

uint32_t Hash(X86Context& ctx, const std::string& name) {
    const uint32_t text = mem::AllocSystem(uint32_t(name.size()) + 1);
    if (!text) return 0;
    std::memcpy(kernel::HostPtr(text), name.c_str(), name.size() + 1);
    const uint32_t edx = ctx.edx;
    ctx.edx = text;
    const uint32_t hash = kernel::CallGuest(ctx, kHashName, {});
    ctx.edx = edx;
    mem::FreeSystem(text);
    return hash;
}

// another mission's settings in guest memory, as the game would have them (kept: the weapons point into them)
uint32_t LoadSettings(X86Context& ctx, const Mission& m) {
    static std::map<std::string, uint32_t> loaded;
    if (const auto it = loaded.find(m.folder); it != loaded.end()) return it->second;
    const Settings& s = SettingsOf(m.pack);
    const uint32_t at = s.raw.empty() ? 0 : mem::AllocSystem(uint32_t(s.raw.size()));
    if (!at) return 0;
    std::memcpy(kernel::HostPtr(at), s.raw.data(), s.raw.size());
    W32(at + 0x18, R32(at + 0x18) + at);
    const uint32_t ecx = ctx.ecx;
    ctx.ecx = R32(at + 0x18);
    kernel::CallGuest(ctx, kRelocateTable, {at});
    ctx.ecx = ecx;
    return loaded[m.folder] = at;
}

// another mission's anim trees (.atrb), as the game makes them of the file: +8 the table of places, then each node's
// animation (+0x24) and notes (+0x28) none. A tree used is written to, so they are read again for each mission
uint32_t LoadTrees(X86Context& ctx, const Mission& m) {
    struct Trees {
        std::vector<uint8_t> raw;
        uint32_t at = 0;
    };
    static std::map<std::string, Trees> all;
    const auto [it, first] = all.try_emplace(m.folder);
    Trees& t = it->second;
    if (first) {
        for (const auto& [name, item] : Items(m.pack))
            if (name.size() > 5 && name.compare(name.size() - 5, 5, ".atrb") == 0 &&
                kernel::ReadGameFile(m.pack, item.at, item.size, t.raw) && t.raw.size() > 12)
                t.at = mem::AllocSystem(uint32_t(t.raw.size()));
    }
    if (!t.at) return 0;
    std::memcpy(kernel::HostPtr(t.at), t.raw.data(), t.raw.size());
    W32(t.at + 8, R32(t.at + 8) + t.at);
    const X86Context saved = ctx;
    ctx.ecx = R32(t.at + 8);
    kernel::CallGuest(ctx, kRelocateTable, {t.at});
    ctx = saved;
    for (uint32_t i = 0; i < R32(t.at); i++) {
        const uint32_t tree = R32(t.at + 4) + i * 12;
        for (uint32_t n = 0; n < R32(tree + 4); n++) W32(R32(tree + 8) + n * 0x38 + 0x24, 0), W32(R32(tree + 8) + n * 0x38 + 0x28, 0);
    }
    return t.at;
}

// a mission by the number of its pack among those loaded
std::string FolderOf(uint32_t id) {
    const uint32_t pack = id < 0x63 ? R32(R32(kZones) + 0x38 + id * 4) : 0;
    return pack ? Folder(Text(pack + 8)) : "";
}

}  // namespace

// Mem_AllocPhysicalPools: the game's memory, made once before anything else: its main heap and a second one. The main heap
// made larger by the blocks the packs brought in take
X86_FUNC(sub_00043FB0) {
    decomp_sub_00043FB0(ctx, base);
    ReadPlans();
    uint32_t most = 0;
    for (const auto& [folder, plan] : g_plans) {
        uint32_t blocks = 0;
        for (const std::string& from : plan.packs) {
            std::error_code ec;
            const auto size = fs::file_size(kernel::ResolvePath(WeaponPack(from), 0), ec);
            blocks += ec ? kMostPack : uint32_t(size / kBlockSize) + 1;
        }
        most = std::max(most, blocks);
    }
    if (!most) return;
    most = std::min(most, kMostBlocks - kBlocks);
    const uint32_t size = R32(kMainHeap + 8), second = R32(kSecondHeap + 8);
    const X86Context saved = ctx;
    mem::FreeContiguous(R32(kMainHeap));
    mem::FreeContiguous(mem::VirtualFromPhysical(mem::PhysicalFromVirtual(R32(kSecondHeap))));
    for (;; most = 0) {  // (without them when there is no room, as it was)
        const uint32_t at = mem::AllocContiguous(size + most * kBlockSize, 0, 0xFFFFFFFF, 0x1000);
        if (!at && most) continue;
        W32(kMainHeap, at);
        W32(kMainHeap + 4, at + size + most * kBlockSize);
        W32(kMainHeap + 8, size + most * kBlockSize);
        break;
    }
    const uint32_t at = kernel::CallGuest(ctx, kAllocPhysical, {second, 0xFFFFFFFF, 0x1000, 0x404});
    W32(kSecondHeap, at);
    W32(kSecondHeap + 4, at + second);
    ctx = saved;
    g_more_blocks = most;
    LOGR("mission weapons: %u more blocks for packs, %u KB of the console's memory left", most,
         (mem::kPhysicalSize >> 10) - mem::Query().contiguous_used * 4);
}

// Stream_InitBanks (esi the pool): num_banks made first, with those blocks
X86_FUNC(sub_002909D0) {
    const uint32_t at = g_more_blocks ? mem::AllocSystem(16) : 0;
    if (at) {
        const std::string text = std::to_string(kBlocks + g_more_blocks);
        std::memcpy(kernel::HostPtr(at), text.c_str(), text.size() + 1);
        const X86Context saved = ctx;
        kernel::CallGuest(ctx, kCvarGet, {kNumBanks, at, 0x10});
        ctx = saved;
    }
    decomp_sub_002909D0(ctx, base);
}

// Pak_ParseFli: the game's list of packs, read once as it starts
X86_FUNC(sub_0028CBD0) {
    decomp_sub_0028CBD0(ctx, base);
    ReadPlans();
    for (const auto& [folder, plan] : g_plans) {
        if (plan.packs.empty()) continue;
        const uint32_t main = FindPack(Lower(FindMission(folder)->pack.substr(3)));
        std::vector<uint32_t> needs;
        for (uint32_t i = 0; main && i < R32(main + 0x1C); i++) needs.push_back(R32(R32(main + 0x20) + i * 4));
        for (const std::string& from : plan.packs) {
            const uint32_t pack = FindPack(WeaponPack(from).substr(3));
            if (main && pack) needs.push_back(pack);
            LOGR("mission weapons: %s: weapons.cod of %s %s", folder.c_str(), from.c_str(),
                 main && pack ? "added" : "is not in the game's list");
        }
        const uint32_t list = main ? mem::AllocSystem(uint32_t(needs.size() * 4)) : 0;
        if (!list) continue;
        for (size_t i = 0; i < needs.size(); i++) W32(list + uint32_t(i) * 4, needs[i]);
        W32(main + 0x20, list);
        W32(main + 0x1C, uint32_t(needs.size()));
    }
}

namespace {

// The game loads a weapon's models, animations and pictures only when the mission has asked for it ahead of its use;
// those brought in and swapped to are asked for here
void Register(X86Context& ctx) {
    const X86Context saved = ctx;
    for (const uint32_t weapon : g_used) {
        if (weapon > R32(kWeaponCount)) continue;
        ctx.ecx = weapon;
        kernel::CallGuest(ctx, kRegisterWeapon, {0});
    }
    ctx = saved;
}

}  // namespace

// the weapons asked for forgotten, as a mission starts
X86_FUNC(sub_00248B60) {
    decomp_sub_00248B60(ctx, base);
    Register(ctx);
}

// Stream_LoadAtrb (name, data, size, the pack's number): the mission's anim trees. A weapon the player holds has two there
// by its name, its own and the arms'; those of the weapons brought in follow the mission's
X86_FUNC(sub_002AEB70) {
    const uint32_t id = R32(ctx.esp + 16);
    decomp_sub_002AEB70(ctx, base);
    const std::string folder = FolderOf(id);
    const auto plan = g_plans.find(folder);
    if (plan == g_plans.end()) return;
    constexpr uint32_t kMost = 0x1000 / 12;
    static const uint32_t list = mem::AllocSystem(0x1000);
    const uint32_t trees = R32(R32(kAnimTrees) + 4);
    uint32_t count = R32(trees);
    if (!list || count > kMost) return;
    std::set<std::string> there;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t tree = R32(trees + 4) + i * 12;
        if (R32(tree)) there.insert(Lower(Text(R32(tree))));
        std::memcpy(kernel::HostPtr(list + i * 12), kernel::HostPtr(tree), 12);
    }
    for (const auto& [weapon, from] : plan->second.weapons) {
        const uint32_t theirs = LoadTrees(ctx, *from);
        for (uint32_t i = 0; theirs && i < R32(theirs) && count < kMost; i++) {
            const uint32_t tree = R32(theirs + 4) + i * 12;
            const std::string name = R32(tree) ? Lower(Text(R32(tree))) : "";
            if ((name != weapon && name != weapon + "_arms") || !there.insert(name).second) continue;
            std::memcpy(kernel::HostPtr(list + count++ * 12), kernel::HostPtr(tree), 12);
        }
    }
    LOGR("mission weapons: %s: %u anim trees brought in", folder.c_str(), count - R32(trees));
    W32(trees + 4, list);
    W32(trees, count);
}

namespace {

// the sound banks brought in: a weapon's sounds are found by name in any bank loaded, the first loaded winning
struct Bank {
    std::string from;
    uint32_t file, bank;
};
std::vector<Bank> g_banks;
constexpr uint32_t kFiles = 0x95F6F4, kOpenFile = 0xC9D40, kCloseFile = 0xCAC90, kLoadBank = 0xC6180, kFreeBank = 0xC5CA0,
                   kBankLoading = 0xC5C20, kSoundRoom = 0x91F650;

// the mission's own bank: name.xbox.wbk, not name.en.xbox.wbk (speech) nor name.xtra.xbox.wbk
bool IsBank(const std::string& name) {
    const size_t dot = name.find('.');
    return dot != std::string::npos && name.compare(dot, std::string::npos, ".xbox.wbk") == 0;
}

// a bank's bytes kept in memory: its head's and its sounds' (the rest is read as it plays)
uint32_t BankMemory(const Mission& m) {
    std::vector<uint8_t> head;
    for (const auto& [name, item] : Items(m.pack))
        if (IsBank(name) && kernel::ReadGameFile(m.pack, item.at, 0x20, head)) return Word(head, 0x10) + Word(head, 0x14);
    return 0;
}

void LoadBank(X86Context& ctx, const Mission& m) {
    static std::map<std::string, uint32_t> names;  // the game keeps the name it opens
    for (const auto& [name, item] : Items(m.pack)) {
        if (!IsBank(name)) continue;
        uint32_t& at = names[m.folder];
        if (!at && !(at = mem::AllocSystem(uint32_t(m.pack.size()) + 1))) return;
        std::memcpy(kernel::HostPtr(at), m.pack.c_str(), m.pack.size() + 1);
        const uint32_t room = R32(kSoundRoom);
        const uint32_t file = kernel::CallGuest(ctx, kOpenFile, {R32(kFiles), at});
        if (file == 0xFFFFFFFF) return;
        const uint32_t bank = kernel::CallGuest(ctx, kLoadBank, {0, file, uint32_t(item.at)});
        if (bank == 0xFFFFFFFF) {  // (the game has 12 at a time)
            LOGE("mission weapons: no place for the sounds of %s", m.folder.c_str());
            kernel::CallGuest(ctx, kCloseFile, {file});
            return;
        }
        g_banks.push_back({m.folder, file, bank});
        LOGR("mission weapons: sounds of %s asked for, %u KB of sound memory left before", m.folder.c_str(), room >> 10);
        return;
    }
}

}  // namespace

// SndMem_Init (its place, its size): the sound memory, made larger by the banks brought in
X86_FUNC(sub_000C8320) {
    ReadPlans();
    uint32_t more = 0;
    for (const auto& [folder, plan] : g_plans) {
        std::set<std::string> from;
        uint32_t bytes = 0;
        for (const auto& [weapon, mission] : plan.weapons)
            if (from.insert(mission->folder).second) bytes += BankMemory(*mission) + 0x1000;
        more = std::max(more, bytes);
    }
    more = (more + 0xFFF) & ~0xFFFu;
    const uint32_t old = R32(ctx.esp + 4), size = R32(ctx.esp + 8);
    if (more) {  // (made just before, nothing in it yet)
        mem::FreeContiguous(mem::VirtualFromPhysical(mem::PhysicalFromVirtual(old)));
        uint32_t at = mem::AllocContiguous(size + more, 0, 0xFFFFFFFF, 0x1000);
        if (!at) {
            more = 0;
            at = mem::AllocContiguous(size, 0, 0xFFFFFFFF, 0x1000);
        }
        W32(ctx.esp + 4, at);
        W32(ctx.esp + 8, size + more);
        LOGR("mission weapons: %u KB more sound memory", more >> 10);
    }
    decomp_sub_000C8320(ctx, base);
}

// S_LoadSoundBank (the sets of banks, the set's name in 32 bytes, whether not to wait): a set's place +0x20 is the number
// of the pack it is in
X86_FUNC(sub_002CE8F0) {
    const uint32_t sets = R32(ctx.esp + 4), name = R32(ctx.esp + 8);
    std::string folder;
    for (uint32_t i = 0; i < R32(sets + 8) && i < 16; i++) {
        const uint32_t set = sets + 0xC + i * 0x84;
        if (std::memcmp(kernel::HostPtr(set), kernel::HostPtr(name), 32) == 0) folder = FolderOf(R32(set + 0x20));
    }
    const auto plan = g_plans.find(folder);
    std::set<std::string> wanted;
    if (plan != g_plans.end())
        for (const auto& [weapon, from] : plan->second.weapons) wanted.insert(from->folder);
    const X86Context saved = ctx;
    if (!folder.empty()) {
        std::erase_if(g_banks, [&](const Bank& b) {
            const bool there = kernel::CallGuest(ctx, kBankLoading, {b.bank}) != 0xFFFFFFFF;
            if (there && wanted.contains(b.from)) return false;
            if (there) kernel::CallGuest(ctx, kFreeBank, {b.bank});
            kernel::CallGuest(ctx, kCloseFile, {b.file});
            return true;
        });
    }
    ctx = saved;
    decomp_sub_002CE8F0(ctx, base);
    const X86Context after = ctx;
    for (const std::string& from : wanted)
        if (std::none_of(g_banks.begin(), g_banks.end(), [&](const Bank& b) { return b.from == from; }))
            LoadBank(ctx, *FindMission(from));
    ctx = after;
}

// BG_InitDefaultWeapon: the mission's weapons read as it loads; those brought in follow them
X86_FUNC(sub_002C2AA0) {
    decomp_sub_002C2AA0(ctx, base);
    g_swaps.clear();
    g_used.clear();
    const std::string folder = FolderOf(R32(R32(kZones) + 0x34));
    const auto plan = g_plans.find(folder);
    if (plan == g_plans.end()) return;
    const X86Context saved = ctx;
    std::map<std::string, uint32_t> brought;  // the numbers of those brought in
    for (const auto& [weapon, from] : plan->second.weapons) {
        const uint32_t settings = LoadSettings(ctx, *from);
        const auto& entries = SettingsOf(from->pack).weapons;
        if (!settings) continue;
        const uint32_t entry = settings + entries.at(weapon), before = R32(kWeaponCount);
        kernel::CallGuest(ctx, kParseWeapon, {R32(entry) + uint32_t(sizeof(kWeaponPrefix)) - 1, entry});
        if (R32(kWeaponCount) == before) continue;
        brought[weapon] = R32(kWeaponCount);
        g_used.push_back(R32(kWeaponCount));
        LOGR("mission weapons: %s: %s from %s is weapon %u", folder.c_str(), weapon.c_str(), from->folder.c_str(),
             R32(kWeaponCount));
    }
    for (const auto& [name, instead] : g_wants[folder].swaps) {
        const auto b = brought.find(instead);
        uint32_t to = b != brought.end() ? b->second : 0;
        if (!to) {
            ctx.esi = Hash(ctx, instead);
            to = kernel::CallGuest(ctx, 0x2ACB00, {}) & 0xFF;
        }
        if (to) g_swaps.push_back({Hash(ctx, name), to});
        if (to) g_used.push_back(to);
        LOGR("mission weapons: %s: %s for the player's %s%s", folder.c_str(), instead.c_str(), name.c_str(),
             to ? "" : ": there is no such weapon");
    }
    ctx = saved;
}

// BG_FindWeaponIndexForHash (esi a weapon name's hash) -> its number. Only what scripts ask for the player is swapped:
// the soldiers of the mission keep their weapons
X86_FUNC(sub_002ACB00) {
    const uint32_t hash = ctx.esi, from = R32(ctx.esp);
    decomp_sub_002ACB00(ctx, base);
    if (g_swaps.empty() || std::find(std::begin(kPlayerLookups), std::end(kPlayerLookups), from) == std::end(kPlayerLookups))
        return;
    for (const Swap& s : g_swaps)
        if (s.from == hash) ctx.eax = s.to;
}
