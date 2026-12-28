// Every hand held weapon in every mission, for the console's give (console.cpp): a mission of the original game has only
// the weapons it uses.
//
// A weapon is four things. In the main pack of each mission that has it (<mission>.cod) are its settings, text (the item
// .cfgstr: a table "WEAPONFILE:<name>", names, values), its two anim trees, which say what animations the gun and the
// arms play (.atrb), and its sounds, in the mission's bank (.wbk). Its models and animations are in that mission's
// weapons.cod.
// The game keeps a list of all its packs, each with the packs it needs beside it; a mission's main pack needs its own
// weapons.cod. So a second weapons.cod is put into that list (Pak_ParseFli, when the game starts), and the game loads
// it with the mission, finds things in it and lets it go again by itself. The settings are read here and given to the
// game's own BG_ParseWeaponFile after the mission's weapons (BG_InitDefaultWeapon), so the mission's own weapons keep
// their numbers, which saved games hold. The anim trees follow the mission's as its .atrb loads.
// The game readies a weapon's models and animations as it is given.
// The game has 12 sound banks at a time, too few for one from each mission: the weapons' sounds are put together here
// into one bank of their own, a file in the console's cache folder made from the player's own game files, which is
// loaded after the mission's.
//
// Packs load into a pool of blocks of 768 KB, 33 unless the game's own setting num_banks says otherwise; it is given
// as many more as the packs brought in take, and the game's main heap, which the pool is in, as much more room. The
// sound memory grows by the bank of the weapons. So the parts of the level have the room they had. It all needs a
// console with 128 MB of memory (mem::kPhysicalSize).

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "core/log.h"
#include "cpu/x86_ops.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"
#include "mission_weapons.h"

using kernel::R32;
using kernel::W32;

X86_EXTERN_FUNC(__imp__sub_0028CBD0);
X86_EXTERN_FUNC(__imp__sub_00043FB0);
X86_EXTERN_FUNC(__imp__sub_000C8320);
X86_EXTERN_FUNC(__imp__sub_002909D0);
X86_EXTERN_FUNC(__imp__sub_002AEB70);
X86_EXTERN_FUNC(__imp__sub_002C2AA0);
X86_EXTERN_FUNC(__imp__sub_002CE8F0);

namespace {

std::string Lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) { return char(std::tolower(ch)); });
    return s;
}

std::string Text(uint32_t at) {  // the text at a guest address, empty for 0
    return at ? std::string(reinterpret_cast<const char*>(kernel::HostPtr(at))) : std::string();
}

constexpr uint32_t kZones = 0x95F638;  // the zone manager: +0x18 the list of packs, +0x34 the mission's, +0x38 those loaded
constexpr uint32_t kAnimTrees = 0x95F524;  // +4 the mission's anim trees: a count and the place of 12 bytes each {name, nodes}
constexpr uint32_t kWeaponCount = 0x95F4D4;
constexpr uint32_t kParseWeapon = 0x2BC7D0, kRelocateTable = 0x55B00, kHashName = 0x292FE0, kCvarGet = 0x29C2D0,
                   kAllocPhysical = 0x1E763A, kFindWeapon = 0x2ACB00;
constexpr uint32_t kNumBanks = 0x838440;  // "num_banks"
constexpr uint32_t kBlocks = 33, kMostBlocks = 64, kBlockSize = 0xC0000;
constexpr uint32_t kMainHeap = 0x901AF0, kSecondHeap = 0x901B08;  // start, end, size
constexpr char kWeaponPrefix[] = "WEAPONFILE:";

// the weapons a soldier can carry that have the models and animations of the player's own hands in some mission. The colt
// and the Panzerfaust have none in any
constexpr mission_weapons::Weapon kWeapons[] = {
    {"m1garand", "M1 Garand"},
    {"m1carbine", "M1A1 Carbine"},
    {"thompson", "Thompson"},
    {"bar", "BAR"},
    {"springfield", "Springfield"},
    {"mg30cal", "M1919"},
    {"bazooka", "Bazooka"},
    {"fraggrenade", "Frag grenades"},
    {"kar98", "Kar98k"},
    {"kar98_sniper", "Scoped Kar98k"},
    {"gewehr43", "Gewehr 43"},
    {"mp40", "MP40"},
    {"mp44", "MP44"},
    {"mg34", "MG34"},
    {"panzerschreck", "Panzerschreck"},
    {"stielhandgranate", "Stick grenades"},
    {"carcano", "Carcano"},
    {"beretta_smg", "Beretta SMG"},
    {"breda_lmg", "Breda LMG"},
    {"mas36", "MAS-36"},
    {"mas_smg", "MAS SMG"},
    {"chatellerault", "Chatellerault"},
    {"binoculars", "Binoculars"},
};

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
            LOGE("weapons: %s: its weapon settings could not be read", main_pack.c_str());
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

// The missions, folder and main pack (they differ for Piano Lupo). Those first are the ones weapons are taken from:
// between them they have all, in the fewest packs. The Liberator is not here: its player has a bomber's guns
const std::vector<Mission>& Missions() {
    static const std::vector<Mission> all = [] {
        std::vector<Mission> found;
        for (const auto& [folder, main] : std::initializer_list<std::pair<const char*, const char*>>{
                 {"gela", "gela"}, {"oran", "oran"}, {"eilndrf", "eilndrf"}, {"mons", "mons"}, {"piano", "lupo"},
                 {"kasspass", "kasspass"}, {"prologue", "prologue"}, {"tunisia", "tunisia"}, {"kassrine", "kassrine"},
                 {"troina", "troina"}, {"omaha", "omaha"}, {"buchholz", "buchholz"}, {"dragonth", "dragonth"}})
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
std::map<std::string, Plan> g_plans;  // made once, when the game starts
uint32_t g_more_blocks = 0;

void MakePlans() {
    if (static bool made = false; std::exchange(made, true)) return;
    for (const Mission& here : Missions()) {
        Plan& plan = g_plans[here.folder];
        const Settings& own = SettingsOf(here.pack);
        const auto items = Items(WeaponPack(here.folder));
        for (const auto& [name, title] : kWeapons) {
            const auto mine = own.weapons.find(name);
            if (mine != own.weapons.end() && !Missing(own, mine->second, items)) continue;  // it has it
            const Source from = FindSource(name);
            if (!from.mission) LOGR("weapons: no mission has %s", name);
            if (!from.mission || from.mission == &here) continue;
            plan.weapons.emplace_back(name, from.mission);
            plan.packs.insert(from.mission->folder);
        }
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

std::map<std::string, uint32_t> g_numbers;  // the mission's number of each weapon of kWeapons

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
    __imp__sub_00043FB0(ctx, base);
    MakePlans();
    uint32_t most = 0;
    for (const auto& [folder, plan] : g_plans) {
        uint32_t blocks = 0;
        for (const std::string& from : plan.packs) {
            uint64_t size = 0;
            for (const auto& [name, item] : Items(WeaponPack(from))) size = std::max(size, item.at + item.size);
            blocks += uint32_t(size / kBlockSize) + 1;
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
    LOGR("weapons: %u more blocks for packs, %u KB of the console's memory left", most,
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
    __imp__sub_002909D0(ctx, base);
}

// Pak_ParseFli: the game's list of packs, read once as it starts
X86_FUNC(sub_0028CBD0) {
    __imp__sub_0028CBD0(ctx, base);
    MakePlans();
    for (const auto& [folder, plan] : g_plans) {
        if (plan.packs.empty()) continue;
        const uint32_t main = FindPack(Lower(FindMission(folder)->pack.substr(3)));
        std::vector<uint32_t> needs;
        for (uint32_t i = 0; main && i < R32(main + 0x1C); i++) needs.push_back(R32(R32(main + 0x20) + i * 4));
        for (const std::string& from : plan.packs) {
            const uint32_t pack = FindPack(WeaponPack(from).substr(3));
            if (main && pack) needs.push_back(pack);
            else LOGE("weapons: %s: weapons.cod of %s is not in the game's list", folder.c_str(), from.c_str());
        }
        // the same place when it is read again
        static std::map<std::string, std::pair<uint32_t, size_t>> places;
        auto& [list, room] = places[folder];
        if (main && room < needs.size()) list = mem::AllocSystem(uint32_t(needs.size() * 4)), room = needs.size();
        if (!list) continue;
        for (size_t i = 0; i < needs.size(); i++) W32(list + uint32_t(i) * 4, needs[i]);
        W32(main + 0x20, list);
        W32(main + 0x1C, uint32_t(needs.size()));
    }
}

// Stream_LoadAtrb (name, data, size, the pack's number): the mission's anim trees. A weapon the player holds has two there
// by its name, its own and the arms'; those of the weapons brought in follow the mission's
X86_FUNC(sub_002AEB70) {
    const uint32_t id = R32(ctx.esp + 16);
    __imp__sub_002AEB70(ctx, base);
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
    LOGR("weapons: %s: %u anim trees brought in", folder.c_str(), count - R32(trees));
    W32(trees + 4, list);
    W32(trees, count);
}

namespace {

// The weapons' sounds, one bank (.wbk) made of those of every mission: the shots the player hears of the gun in hand
// (<gun>_fire_1st and its _ringoff), the reloads (gr_) and the bolts (gf_). The other sounds of a weapon are in the packs
// always loaded. A bank: "WAVEBK11"; +0x10 the size of its head, +0x14 of the sounds kept in memory, +0x18 the place and
// +0x1C the size of those read as they play; +0x40 a count and the place of its sounds, 40 bytes each {name, flags,
// size, samples, group, settings, 0, place, rate, 0}, +0x50 the size and place of their settings, +0x60 of the texts
struct WeaponBank {
    std::vector<uint8_t> bytes;
    uint32_t memory = 0;  // of its head and the sounds kept in memory
};
constexpr char kBankFile[] = "Z:\\weapons.wbk";  // the console's cache

// the mission's own bank: name.xbox.wbk, not name.en.xbox.wbk (speech) nor name.xtra.xbox.wbk
bool IsBank(const std::string& name) {
    const size_t dot = name.find('.');
    return dot != std::string::npos && name.compare(dot, std::string::npos, ".xbox.wbk") == 0;
}

bool IsWeaponSound(const std::string& name) {
    return name.find("_fire_1st") != std::string::npos || name.rfind("gr_", 0) == 0 || name.rfind("gf_", 0) == 0;
}

const WeaponBank& SoundsOfWeapons() {
    static const WeaponBank all = [] {
        constexpr uint32_t kEntry = 0x28, kEntries = 0x100, kStreamed = 0x200;
        const auto put = [](std::vector<uint8_t>& d, uint32_t v) {
            for (int i = 0; i < 4; i++) d.push_back(uint8_t(v >> (i * 8)));
        };
        const auto round = [](std::vector<uint8_t>& d, size_t to) { d.resize((d.size() + to - 1) / to * to); };
        std::vector<uint8_t> entries, settings, texts, kept, streamed;
        std::set<std::string> there;
        for (const Mission& m : Missions()) {
            for (const auto& [item_name, item] : Items(m.pack)) {
                std::vector<uint8_t> head, sound;
                if (!IsBank(item_name) || !kernel::ReadGameFile(m.pack, item.at, 0x100, head) ||
                    std::memcmp(head.data(), "WAVEBK11", 8) != 0 ||
                    !kernel::ReadGameFile(m.pack, item.at, Word(head, 0x10), head))
                    continue;
                const uint32_t list = Word(head, 0x44), texts_at = Word(head, 0x64), settings_at = Word(head, 0x54);
                std::set<uint32_t> ends = {Word(head, 0x50)};  // a sound's settings go up to the next's
                for (uint32_t i = 0; i < Word(head, 0x40); i++) ends.insert(Word(head, list + i * kEntry + 20));
                std::map<std::pair<bool, uint32_t>, uint32_t> placed;  // sounds may share a place
                for (uint32_t i = 0; i < Word(head, 0x40); i++) {
                    const uint32_t at = list + i * kEntry, flags = Word(head, at + 4), size = Word(head, at + 8);
                    const std::string name = TextAt(head, texts_at + Word(head, at));
                    if (!IsWeaponSound(Lower(name)) || there.count(Lower(name))) continue;
                    const bool stream = flags & kStreamed;
                    std::vector<uint8_t>& to = stream ? streamed : kept;
                    const uint32_t place = Word(head, at + 28);
                    const auto [known, first] = placed.try_emplace({stream, place}, uint32_t(to.size()));
                    if (first) {
                        const uint64_t from = item.at + place + (stream ? 0 : Word(head, 0x10));
                        if (!kernel::ReadGameFile(m.pack, from, size, sound)) {
                            placed.erase(known);
                            continue;
                        }
                        to.insert(to.end(), sound.begin(), sound.end());
                        round(to, stream ? 0x8000 : 16);
                    }
                    there.insert(Lower(name));
                    const auto text = [&](const std::string& t) {
                        const uint32_t start = uint32_t(texts.size());
                        texts.insert(texts.end(), t.c_str(), t.c_str() + t.size() + 1);
                        return start;
                    };
                    const uint32_t mine = Word(head, at + 20), end = *ends.upper_bound(mine);
                    put(entries, text(name));
                    put(entries, flags);
                    put(entries, size);
                    put(entries, Word(head, at + 12));
                    put(entries, text(TextAt(head, texts_at + Word(head, at + 16))));
                    put(entries, uint32_t(settings.size()));
                    put(entries, Word(head, at + 24));
                    put(entries, known->second);  // (from the start of the file for one read as it plays: below)
                    put(entries, Word(head, at + 32));
                    put(entries, Word(head, at + 36));
                    settings.insert(settings.end(), head.begin() + settings_at + mine, head.begin() + settings_at + end);
                }
            }
        }
        WeaponBank bank;
        const uint32_t count = uint32_t(entries.size() / kEntry);
        if (!count) return bank;
        std::vector<uint8_t> d(kEntries);
        round(entries, 16);
        const uint32_t settings_at = uint32_t(d.size() + entries.size());
        const uint32_t settings_size = uint32_t(settings.size()), texts_size = uint32_t(texts.size());
        round(settings, 16);
        const uint32_t texts_at = settings_at + uint32_t(settings.size());
        d.insert(d.end(), entries.begin(), entries.end());
        d.insert(d.end(), settings.begin(), settings.end());
        d.insert(d.end(), texts.begin(), texts.end());
        round(d, 0x1000);
        round(kept, 0x1000);
        const uint32_t head_size = uint32_t(d.size()), kept_size = uint32_t(kept.size());
        d.insert(d.end(), kept.begin(), kept.end());
        round(d, 0x8000);
        const uint32_t stream_at = uint32_t(d.size());
        d.insert(d.end(), streamed.begin(), streamed.end());
        const auto set = [&](uint32_t at, uint32_t v) { std::memcpy(d.data() + at, &v, 4); };
        for (uint32_t i = 0; i < count; i++) {
            const uint32_t at = kEntries + i * kEntry;
            if (Word(d, at + 4) & kStreamed) set(at + 28, Word(d, at + 28) + stream_at);
        }
        std::memcpy(d.data(), "WAVEBK11", 8);
        set(0x10, head_size);
        set(0x14, kept_size);
        set(0x18, stream_at);
        set(0x1C, uint32_t(streamed.size()));
        std::memcpy(d.data() + 0x20, "weapons.xbox.wbk", 16);
        set(0x40, count);
        set(0x44, kEntries);
        set(0x50, settings_size);
        set(0x54, settings_at);
        set(0x60, texts_size);
        set(0x64, texts_at);
        std::ofstream out(kernel::ResolvePath(kBankFile, 0), std::ios::binary | std::ios::trunc);
        out.write(reinterpret_cast<const char*>(d.data()), std::streamsize(d.size()));
        out.close();
        if (!out) {
            LOGE("weapons: their sounds could not be written to the cache folder");
            return bank;
        }
        bank.memory = head_size + kept_size;
        LOGR("weapons: %u sounds put together, %u KB kept in memory", count, bank.memory >> 10);
        return bank;
    }();
    return all;
}

uint32_t g_file = 0, g_bank = 0;  // the bank loaded, and its file
std::string g_bank_in;            // the mission it was loaded in
constexpr uint32_t kFiles = 0x95F6F4, kOpenFile = 0xC9D40, kCloseFile = 0xCAC90, kLoadBank = 0xC6180, kFreeBank = 0xC5CA0,
                   kBankLoading = 0xC5C20;

void LoadBank(X86Context& ctx) {
    static const uint32_t name = mem::AllocSystem(sizeof(kBankFile));  // the game keeps the name it opens
    if (!name || !SoundsOfWeapons().memory) return;
    std::memcpy(kernel::HostPtr(name), kBankFile, sizeof(kBankFile));
    const uint32_t file = kernel::CallGuest(ctx, kOpenFile, {R32(kFiles), name});
    if (file == 0xFFFFFFFF) {
        LOGE("weapons: the file of their sounds did not open");
        return;
    }
    const uint32_t bank = kernel::CallGuest(ctx, kLoadBank, {0, file, 0});
    if (bank == 0xFFFFFFFF) {
        LOGE("weapons: no place for their sounds");
        kernel::CallGuest(ctx, kCloseFile, {file});
        return;
    }
    g_file = file, g_bank = bank;
}

}  // namespace

// SndMem_Init (its place, its size): the sound memory, made larger by the bank of the weapons
X86_FUNC(sub_000C8320) {
    MakePlans();
    uint32_t more = SoundsOfWeapons().memory;
    if (more) more = (more + 0x1FFF) & ~0xFFFu;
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
        LOGR("weapons: %u KB more sound memory", more >> 10);
    }
    __imp__sub_000C8320(ctx, base);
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
    // the first bank with a sound has it, so the weapons' follows the mission's: a new mission's comes before it again
    const X86Context saved = ctx;
    const bool other = !folder.empty() && folder != g_bank_in;
    if (g_file && other) {
        if (kernel::CallGuest(ctx, kBankLoading, {g_bank}) != 0xFFFFFFFF) kernel::CallGuest(ctx, kFreeBank, {g_bank});
        kernel::CallGuest(ctx, kCloseFile, {g_file});
        g_file = 0;
    }
    ctx = saved;
    __imp__sub_002CE8F0(ctx, base);
    if (!other) return;
    g_bank_in = folder;
    if (!g_plans.count(folder)) return;
    const X86Context after = ctx;
    LoadBank(ctx);
    ctx = after;
}

// The game stops when two weapons of one kind of ammo differ in how much of it can be carried, and missions do differ
// (Omaha): a weapon brought in takes the limits of those before it. {the ammo's name, its limit} in a definition
void ShareLimits(uint32_t weapon) {
    constexpr uint32_t kDefinitions = 0x95F4D8, kLimits[][2] = {{0x594, 0x5A4}, {0x5AC, 0x5B4}};
    const uint32_t defs = R32(kDefinitions), mine = R32(defs + weapon * 4);
    for (const auto& [name, limit] : kLimits) {
        const std::string ammo = R32(mine + name) ? Lower(Text(R32(mine + name))) : "";
        for (uint32_t i = 1; i < weapon && !ammo.empty(); i++) {
            const uint32_t other = R32(defs + i * 4);
            if (!R32(other + name) || Lower(Text(R32(other + name))) != ammo) continue;
            W32(mine + limit, R32(other + limit));
            break;
        }
    }
}

// BG_InitDefaultWeapon: the mission's weapons read as it loads; those brought in follow them
X86_FUNC(sub_002C2AA0) {
    __imp__sub_002C2AA0(ctx, base);
    g_numbers.clear();
    const auto plan = g_plans.find(FolderOf(R32(R32(kZones) + 0x34)));
    if (plan == g_plans.end()) return;
    const Settings& own = SettingsOf(FindMission(plan->first)->pack);
    const X86Context saved = ctx;
    for (const auto& [weapon, from] : plan->second.weapons) {
        if (own.weapons.count(weapon)) continue;  // its settings are the same, only its models and animations were missing
        const uint32_t settings = LoadSettings(ctx, *from);
        if (!settings) continue;
        const uint32_t entry = settings + SettingsOf(from->pack).weapons.at(weapon), before = R32(kWeaponCount);
        kernel::CallGuest(ctx, kParseWeapon, {R32(entry) + uint32_t(sizeof(kWeaponPrefix)) - 1, entry});
        if (R32(kWeaponCount) == before) continue;
        g_numbers[weapon] = R32(kWeaponCount);
        ShareLimits(R32(kWeaponCount));
    }
    for (const auto& [name, title] : kWeapons) {
        if (g_numbers.count(name)) continue;
        ctx.esi = Hash(ctx, name);
        if (const uint32_t own = kernel::CallGuest(ctx, kFindWeapon, {}) & 0xFF) g_numbers[name] = own;
    }
    ctx = saved;
    LOGR("weapons: %s: %u, of which %u can be given", plan->first.c_str(), R32(kWeaponCount), uint32_t(g_numbers.size()));
}

namespace mission_weapons {

namespace {

constexpr uint32_t kDefs = 0x95F4D8, kGiving = 0x986018;
constexpr uint32_t kGiveWeapon = 0x2B5690, kTakeWeapon = 0x2B5530, kAddAmmo = 0x24E7A0, kSelectWeapon = 0x2CDE20;
constexpr uint32_t kSlot = 0x9C;  // of a weapon's definition: 1 and 2 the two guns, 3 pistol, 4 and 5 grenades
constexpr uint32_t kPrimary = 1, kPrimaryB = 2, kGrenade = 4, kSmokeGrenade = 5;
constexpr uint32_t kInHand = 0x80, kOwned = 0x3F0, kSlots = 0x3F8;  // of the player's state

uint8_t& SlotOf(uint32_t state, uint32_t slot) { return *reinterpret_cast<uint8_t*>(kernel::HostPtr(state + kSlots + slot)); }

void AddAmmo(X86Context& ctx, uint32_t player, uint32_t weapon) {
    ctx.eax = player;
    kernel::CallGuest(ctx, kAddAmmo, {weapon, 998, 1});  // (as the game's own give; no more than it holds is kept)
}

bool Has(uint32_t state, uint32_t weapon) { return R32(state + kOwned + (weapon >> 5) * 4) >> (weapon & 31) & 1; }

void GiveOne(X86Context& ctx, uint32_t player, uint32_t weapon) {
    const uint32_t state = R32(player + 0x23C);
    W32(kGiving, 1);  // (as the game's own give)
    ctx.eax = weapon, ctx.esi = state;
    kernel::CallGuest(ctx, kGiveWeapon, {});
    W32(kGiving, 0);
    AddAmmo(ctx, player, weapon);
}

std::string Plain(const std::string& s) {  // "M1 Garand" -> "m1garand"
    std::string out;
    for (char c : Lower(s))
        if (std::isalnum(uint8_t(c))) out += c;
    return out;
}

}  // namespace

std::span<const Weapon> All() { return kWeapons; }

const Weapon* Find(const std::string& typed) {
    const std::string word = Plain(typed);
    for (const Weapon& w : kWeapons)
        if (!word.empty() && (word == Plain(w.name) || word == Plain(w.title))) return &w;
    return nullptr;
}

bool Give(X86Context& ctx, uint32_t player, const Weapon& weapon) {
    const auto number = g_numbers.find(weapon.name);
    if (number == g_numbers.end()) return false;
    const uint32_t n = number->second, state = R32(player + 0x23C), slot = R32(R32(R32(kDefs) + n * 4) + kSlot);
    const X86Context saved = ctx;
    const bool has = Has(state, n);
    uint32_t instead = 0;  // no place left: it takes that of the one in hand
    if (!has && (slot == kPrimary || slot == kPrimaryB) && SlotOf(state, kPrimary) && SlotOf(state, kPrimaryB)) {
        instead = R32(state + kInHand);
        if (instead != SlotOf(state, kPrimaryB)) instead = SlotOf(state, kPrimary);
    } else if (!has && slot < 7) {
        instead = SlotOf(state, slot);
    }
    if (instead) {
        ctx.eax = instead, ctx.ecx = state;
        kernel::CallGuest(ctx, kTakeWeapon, {});
    }
    GiveOne(ctx, player, n);
    if (slot != kGrenade && slot != kSmokeGrenade) {
        ctx.esi = n;
        kernel::CallGuest(ctx, kSelectWeapon, {});
    }
    ctx = saved;
    return true;
}

int GiveAll(X86Context& ctx, uint32_t player) {
    const X86Context saved = ctx;
    for (const auto& [name, number] : g_numbers) GiveOne(ctx, player, number);
    ctx = saved;
    return int(g_numbers.size());
}

void FillAmmo(X86Context& ctx, uint32_t player) {
    const X86Context saved = ctx;
    for (uint32_t n = 1; n <= R32(kWeaponCount); n++)
        if (Has(R32(player + 0x23C), n)) AddAmmo(ctx, player, n);
    ctx = saved;
}

}  // namespace mission_weapons
