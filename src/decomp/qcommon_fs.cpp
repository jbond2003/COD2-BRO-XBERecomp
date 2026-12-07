// The common engine's byte order helpers (the Xbox's little-endian "no swap" ones), the double-byte character sets'
// lead and trail byte tests the localized text uses (Korean KSC 5601, Japanese Shift-JIS, Chinese Big5 and GB 2312),
// two small constructors, a pak's top zone and its zone by key, the int hash map's lookup of a value, a vector
// scaled, a direction's byte, a string cleaned to lower case, a value taken out of a pointer array, the localization
// file's keywords and extensions, the pak's load progress, state, loaded zones, zones by name and zone stack, the
// axes of a yaw and of angles, and a vector's angles into out; also a 4x4 matrix's axes, the node ring, angles
// wrapped near another, a random point in the unit circle, the plane through three points, a string searched for
// another, a localization line's comment cut, a message's string line read, and 4x3 matrix products; also a
// localized string looked up by name, and a localization file's next line read.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kStdExceptionVtable = 0x00827904;
constexpr uint32_t kIntHashMap = 0x0095FE00;  // the int hash map IntHashMap_FindValue looks in (its end node +8)
constexpr uint32_t kIntHashMapFind = 0x00014E40;
constexpr uint32_t kByteDirs = 0x008D52D8;  // bytedirs: 0xa2 directions of 3 floats
constexpr uint32_t kToLower = 0x001EED48;
constexpr uint32_t kZoneMapFind = 0x000249A0;

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// a movss load: the float in lane 0, the others cleared
void LoadSs(X86Xmm& x, uint32_t bits) {
    x.u[0] = bits;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// al set to 1 or 0, the rest of eax kept (the game's mov al / xor al)
uint32_t SetAl(uint32_t eax, bool v) { return (eax & ~0xFFu) | (v ? 1u : 0u); }

}  // namespace

// Loc_IsKsc5601Punct: a KSC 5601 punctuation character (0xa1a1 to 0xa1ad)
bool Loc_IsKsc5601Punct(uint32_t c) { return c > 0xA1A0 && c < 0xA1AE; }

// Loc_IsShiftJisPunct: a Shift-JIS punctuation character (0x8140 to 0x8151)
bool Loc_IsShiftJisPunct(uint32_t c) { return c >= 0x8140 && c < 0x8152; }

// Loc_IsBig5Punct: a Big5 punctuation character (0xa140 to 0xa153)
bool Loc_IsBig5Punct(uint32_t c) { return c >= 0xA140 && c < 0xA154; }

// Loc_IsKsc5601Char: a KSC 5601 Hangul pair: lead 0xb0 to 0xc8, trail 0xa1 to 0xfe
bool Loc_IsKsc5601Char(uint8_t lead, uint8_t trail) {
    return lead >= 0xB0 && lead <= 0xC8 && trail > 0xA0 && trail < 0xFF;
}

// Loc_IsShiftJisChar: a Shift-JIS pair: lead 0x81 to 0x9f or 0xe0 to 0xef, trail 0x40 to 0x7e or 0x80 to 0xfc
bool Loc_IsShiftJisChar(uint8_t lead, uint8_t trail) {
    if (!((lead >= 0x81 && lead <= 0x9F) || (lead >= 0xE0 && lead <= 0xEF))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0x80 && trail <= 0xFC);
}

// Loc_IsBig5Char: a Big5 pair (the character's high byte the lead): lead 0xa1 to 0xc6 or 0xc9 to 0xf9, trail 0x40
// to 0x7e or 0xa1 to 0xfe
bool Loc_IsBig5Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    if (!((lead >= 0xA1 && lead <= 0xC6) || (lead >= 0xC9 && lead <= 0xF9))) return false;
    return (trail >= 0x40 && trail <= 0x7E) || (trail >= 0xA1 && trail <= 0xFE);
}

// Loc_IsGb2312Char: a GB 2312 pair (the character's high byte the lead): lead 0xa1 to 0xf7, trail 0xa1 to 0xfe
bool Loc_IsGb2312Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    return lead >= 0xA1 && lead <= 0xF7 && trail > 0xA0 && trail < 0xFF;
}

// Pak_TopZoneId: the last of the pak's zone stack (its count +0x374, the ids from +0x378), -1 when it is empty; edx
// the game's mask (0 when the count is 1)
uint32_t Pak_TopZoneId(X86Context& c, uint32_t pak) {
    if (at<uint32_t>(pak, 0x374) == 0) return 0xFFFFFFFFu;
    const uint32_t last = at<uint32_t>(pak, 0x374) - 1;
    c.edx = int32_t(last) <= 0 ? 0 : 0xFFFFFFFFu;
    return at<uint32_t>(pak + (last & c.edx) * 4, 0x378);
}

// IntHashMap_FindValue: the value (node +0xc) for the key whose address is key in the int hash map at 0x0095fe00, 0
// when it is absent. The lookup (0x00014e40: this in esi, the key's address in ecx, the found node written through
// eax) goes at the game's own esp, the node in the game's local below the two words it pushes. ecx the node (popped
// from that local), edx as the lookup leaves it
uint32_t IntHashMap_FindValue(X86Context& c, uint32_t esp0) {
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ecx);  // push ecx: the local
    kernel::W32(esp0 - 8, c.esi);  // push esi
    c.esp = esp0 - 8;
    CallScratch(kIntHashMapFind,
                {{&X86Context::ecx, esp0 + 4}, {&X86Context::eax, esp0 - 4}, {&X86Context::esi, kIntHashMap}}, {});
    c.esp = entry;
    const uint32_t node = kernel::R32(esp0 - 4);
    c.ecx = node;  // pop ecx: the local
    return node != title_global<uint32_t>(kIntHashMap + 8) ? node + 0x0C : 0;
}

// Vec3_SetScaled: out = (x, y, z) * scale, each product through the game's frame; eax and ecx out, edx the last
// product's bits, xmm0 the scale and xmm1 the last product (movss, the other lanes cleared)
uint32_t Vec3_SetScaled(X86Context& c, uint32_t out, uint32_t x, uint32_t y, uint32_t z, uint32_t scale) {
    LoadSs(c.xmm[0], scale);
    const float s = c.xmm[0].f[0];
    const float px = std::bit_cast<float>(x) * s;
    const float py = std::bit_cast<float>(y) * s;
    const float pz = std::bit_cast<float>(z) * s;
    at<float>(out, 0) = px;
    at<float>(out, 4) = py;
    at<float>(out, 8) = pz;
    LoadSs(c.xmm[1], Bits(pz));
    c.ecx = out;
    c.edx = Bits(pz);
    return out;
}

// DirToByte: the index of the bytedirs table's direction (0x008d52d8, 0xa2 of them) with the largest dot product with
// dir, above 0 (the first wins a tie); 0 for no dir. al the answer (the rest of eax kept), cl 0xa2 and edx past the
// table after the loop, xmm0 the last dot product, xmm1 the best, xmm2 the last term (the other lanes 0)
void DirToByte(X86Context& c, uint32_t dir) {
    c.eax &= ~0xFFu;
    if (dir == 0) return;
    LoadSs(c.xmm[1], 0);
    for (uint32_t i = 0; i < 0xA2; i++) {
        const uint32_t d = kByteDirs + i * 0x0C;
        float dot = at<float>(d, 8) * at<float>(dir, 8);
        float term = at<float>(d, 0) * at<float>(dir, 0);
        dot = dot + term;
        term = at<float>(d, 4) * at<float>(dir, 4);
        dot = dot + term;
        LoadSs(c.xmm[0], Bits(dot));
        LoadSs(c.xmm[2], Bits(term));
        if (dot > c.xmm[1].f[0]) {
            c.xmm[1] = c.xmm[0];
            c.eax = (c.eax & ~0xFFu) | i;
        }
    }
    c.ecx = (c.ecx & ~0xFFu) | 0xA2;
    c.edx = kByteDirs + 4 + 0xA2 * 0x0C;
}

// Q_CleanStrLower: src copied to dest without control characters (below 0x20, signed) and the colour escapes (0x1b
// and the byte after it), each character through tolower (0x001eed48, at the game's esp below its two pushes); dest
// ends in a 0. eax as the game leaves it (the last byte read into its al), ecx and edx as tolower leaves them
void Q_CleanStrLower(X86Context& c, uint32_t dest, uint32_t src, uint32_t esp0) {
    uint32_t eax = dest;
    auto load = [&](uint32_t from) {
        eax = (eax & ~0xFFu) | at<uint8_t>(from, 0);
        return int8_t(eax);
    };
    int8_t ch = load(src);
    while (ch != 0) {
        if (ch == 0x1B) {
            src += 2;
        } else {
            if (ch >= 0x20) {
                const uint32_t entry = c.esp;
                c.esp = esp0 - 8;
                eax = CallScratch(kToLower, {}, {uint32_t(int32_t(ch))});
                c.esp = entry;
                at<uint8_t>(dest, 0) = uint8_t(eax);
                dest++;
            }
            src++;
        }
        ch = load(src);
    }
    at<uint8_t>(dest, 0) = 0;
    c.eax = eax;
}

// PtrArray_RemoveValue: the first item equal to value taken out of the array (data +0, count +8), the ones after it
// moved down; eax, ecx and edx as the game's loops leave them
void PtrArray_RemoveValue(X86Context& c, uint32_t array, uint32_t value) {
    uint32_t p = at<uint32_t>(array, 0);
    uint32_t end = p + at<uint32_t>(array, 8) * 4;
    c.eax = p, c.ecx = end;
    if (p == end) return;
    c.edx = value;
    while (at<uint32_t>(p, 0) != value) {
        p += 4;
        if (p == end) break;
    }
    c.eax = p;
    if (p == end) return;
    end -= 4;
    c.ecx = end;
    while (p != end) {
        c.edx = at<uint32_t>(p, 4);
        at<uint32_t>(p, 0) = c.edx;
        p += 4;
    }
    c.eax = p;
    at<uint32_t>(array, 8) -= 1;
}

// Pak_FindZone: the zone of the pak (in eax) for the key in ecx: its zone map (+0x18; 0 for none) looked up by the
// key's address (0x000249a0, stdcall, the map's +8 in ebx; the key in the game's frame local, the call at the game's
// esp), the found index (0 when not below the map's +0x10) into the map's zones (+0x14); 0 when not found. ecx the
// key back from that local, edx as the lookup leaves it
uint32_t Pak_FindZone(X86Context& c, uint32_t pak, uint32_t key, uint32_t esp0) {
    const uint32_t map = at<uint32_t>(pak, 0x18);
    kernel::W32(esp0 - 4, key);    // push ecx
    kernel::W32(esp0 - 8, c.esi);  // push esi
    if (map == 0) return 0;
    kernel::W32(esp0 - 0x0C, c.ebx);  // push ebx
    const uint32_t entry = c.esp;
    c.esp = esp0 - 0x0C;
    const uint32_t found = CallScratch(kZoneMapFind, {{&X86Context::ebx, map + 8}, {&X86Context::edx, esp0 - 4}},
                                       {esp0 - 4});
    c.esp = entry;
    c.ecx = kernel::R32(esp0 - 4);  // pop ecx: the key's local
    if (found == 0) return 0;
    uint32_t index = at<uint32_t>(found, 0);
    if (!(index < at<uint32_t>(map, 0x10))) index = 0;
    return at<uint32_t>(at<uint32_t>(map, 0x14), index * 4);
}

// Pak_ReportProgress: the pak's progress callback (+0x35c; nothing without one) called with its share of the load:
// 1 - done - start (0x0083eb20, 0x008d9d40, 0x008d9d3c) plus done times fraction, the callback's float argument in
// the slot of the game's push ecx; ecx back from that slot, eax and edx as the callback leaves them, xmm0 and xmm1 as
// the game leaves them
void Pak_ReportProgress(X86Context& c, uint32_t pak, float fraction) {
    const uint32_t cb = at<uint32_t>(pak, 0x35C);
    c.eax = cb;
    if (cb == 0) return;
    const uint32_t esp0 = c.esp;
    float x0 = g(0x008D9D40);
    float x1 = g(0x0083EB20);
    x1 = x1 - x0;
    x1 = x1 - g(0x008D9D3C);
    x0 = x0 * fraction;
    x1 = x1 + x0;
    LoadSs(c.xmm[0], Bits(x0));
    LoadSs(c.xmm[1], Bits(x1));
    CallScratch(cb, {}, {Bits(x1)});
    c.ecx = kernel::R32(esp0 - 4);
}

// Pak_Clear: the pak's state cleared: its flag byte +0x14, +0x1c, +0x24, +0x350, +0x354, +0x358 and the 100-entry
// arrays at +0x38 and +0x1c4. edx 0 and eax past the second array, as the game leaves them
void Pak_Clear(X86Context& c, uint32_t pak) {
    c.edx = 0;
    at<uint8_t>(pak, 0x14) = 0;
    at<uint32_t>(pak, 0x358) = 0;
    at<uint32_t>(pak, 0x1C) = 0;
    at<uint32_t>(pak, 0x24) = 0;
    at<uint32_t>(pak, 0x354) = 0;
    for (uint32_t i = 0; i < 100; i++) {
        at<uint32_t>(pak, 0x38 + i * 4) = 0;
        at<uint32_t>(pak, 0x1C4 + i * 4) = 0;
    }
    at<uint32_t>(pak, 0x350) = 0;
    c.eax = pak + 0x1C4 + 100 * 4;
}

// Loc_MatchKeyword: the text at *cursor starting with keyword (strncmp, 0x001f1486, over the keyword's length): the
// cursor moved past it and the tabs and spaces after it, 1; else 0, with ecx and edx as strncmp leaves them. On a
// match ecx is the new cursor, edx keyword + 1 and al the character there before eax becomes 1. strncmp gets ecx's
// low byte 0, edx keyword + 1 and eax the text, as the game's strlen leaves them
uint32_t Loc_MatchKeyword(X86Context& c, uint32_t keyword, uint32_t cursor) {
    uint32_t len = 0;
    while (at<uint8_t>(keyword, len) != 0) len++;
    c.ecx &= ~0xFFu;  // the strlen loop's last byte
    c.edx = keyword + 1;
    c.eax = at<uint32_t>(cursor, 0);
    if (CallScratch(0x001F1486, {}, {keyword, c.eax, len}) != 0) return 0;
    c.edx = keyword + 1;
    c.ecx = at<uint32_t>(cursor, 0) + len;
    for (;;) {
        at<uint32_t>(cursor, 0) = c.ecx;
        const uint8_t ch = at<uint8_t>(c.ecx, 0);
        if (ch != 0x09 && ch != 0x20) break;
        c.ecx++;
    }
    return 1;
}

// Loc_StripFileExtension: name copied into the static buffer 0x0098b220, its last '.' cut off when it comes after the
// last backslash and the last '/' (strrchr, 0x001efd40, each at the game's esp as its pushes leave it); returns the
// buffer, ecx and edx as the last strrchr leaves them (the first gets the copy loop's eax, ecx and edx)
uint32_t Loc_StripFileExtension(X86Context& c, uint32_t name) {
    constexpr uint32_t kBuf = 0x0098B220;
    c.edx = kBuf - name;
    for (uint32_t i = 0;; i++) {
        const uint8_t ch = at<uint8_t>(name, i);
        at<uint8_t>(kBuf, i) = ch;
        if (ch == 0) {
            c.eax = name + i + 1;
            c.ecx &= ~0xFFu;
            break;
        }
    }
    const uint32_t entry = c.esp;
    kernel::W32(entry - 4, c.esi);  // push esi
    kernel::W32(entry - 8, c.edi);  // push edi
    c.esp = entry - 8;
    const uint32_t dot = CallScratch(0x001EFD40, {}, {kBuf, 0x2E});
    c.esp = entry - 0x10;
    const uint32_t back = CallScratch(0x001EFD40, {}, {kBuf, 0x5C});
    c.esp = entry - 0x18;
    const uint32_t slash = CallScratch(0x001EFD40, {}, {kBuf, 0x2F});
    c.esp = entry;
    if (dot != 0 && (back == 0 || dot > back) && (slash == 0 || dot > slash)) at<uint8_t>(dot, 0) = 0;
    return kBuf;
}

// Pak_CollectLoadedZoneIds: the zone ids (+0x74) of the zone manager's (0x0095f638) loaded zones (its list from
// +0x368, the end at +0x36c; each zone's next at +0) appended to list (count +0, at most 32 ids from +4), stopping at
// the zone whose next is 0 (that one not taken). eax, ecx and edx as the game's walk leaves them
void Pak_CollectLoadedZoneIds(X86Context& c, uint32_t list) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F638);
    c.ecx = mgr;
    if (mgr == 0) return;
    c.edx = at<uint32_t>(mgr, 0x368);
    c.eax = c.edx != 0 ? at<uint32_t>(c.edx, 0) : 0;
    c.ecx = mgr + 0x36C;
    if (c.edx == c.ecx || c.eax == 0) return;
    do {
        c.ecx = at<uint32_t>(list, 0);
        if (int32_t(c.ecx) < 0x20) {
            c.edx = at<uint32_t>(c.edx, 0x74);
            at<uint32_t>(list, c.ecx * 4 + 4) = c.edx;
            at<uint32_t>(list, 0) += 1;
        }
        c.edx = c.eax;
        c.eax = at<uint32_t>(c.eax, 0);
    } while (c.eax != 0);
}

// Pak_FindZoneByName: the zone named name in the pak's zone graph: from the pak's current graph (+0x1cc, -1 for
// none) through each graph's parent (its +0x3c), the graph (+4 + index * 4) whose zone map (+8 of it, 0x000249a0 by
// the name's address, the name kept in the game's argument slot) gives a zone (the index, 0 when not below +0x10, into
// its zones +0x14) that is not 0; 0 when none does. Each lookup at the game's esp below its four pushes; ecx and edx
// as the game leaves them
uint32_t Pak_FindZoneByName(X86Context& c, uint32_t name, uint32_t pak, uint32_t esp0) {
    uint32_t graph = at<uint32_t>(pak, 0x1CC);
    if (graph == 0xFFFFFFFFu) return 0;
    kernel::W32(esp0 + 4, name);  // the name over the pak's argument slot
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ebx);
    kernel::W32(esp0 - 8, c.ebp);
    kernel::W32(esp0 - 0x0C, c.esi);
    kernel::W32(esp0 - 0x10, c.edi);
    do {
        const uint32_t zones = at<uint32_t>(pak, graph * 4 + 4);
        c.ecx = esp0 + 4;
        c.esp = esp0 - 0x10;
        uint32_t found = CallScratch(kZoneMapFind, {{&X86Context::ebx, zones + 8}}, {esp0 + 4});
        c.esp = entry;
        if (found != 0) {
            uint32_t index = at<uint32_t>(found, 0);
            if (!(index < at<uint32_t>(zones, 0x10))) index = 0;
            c.edx = at<uint32_t>(zones, 0x14);
            found = at<uint32_t>(c.edx, index * 4);
            if (found != 0) return found;
        }
        graph = at<uint32_t>(at<uint32_t>(pak, graph * 4 + 4), 0x3C);
    } while (graph != 0xFFFFFFFFu);
    return 0;
}

// Pak_PushZoneIds_r: the zone's children (count +0x1c, their addresses +0x20; an index not below the count read as 0)
// pushed first, then the zone's id (+0x28) onto the pak's zone stack (count +0x374, at most 0x80, the ids from +0x378).
// eax the stack's count before the push, ecx and edx as the game leaves them
void Pak_PushZoneIds_r(X86Context& c, uint32_t pak, uint32_t zone) {
    c.eax = at<uint32_t>(zone, 0x1C);
    for (uint32_t i = 0; i < c.eax;) {
        const uint32_t index = i < at<uint32_t>(zone, 0x1C) ? i : 0;
        c.ecx = at<uint32_t>(zone, 0x20);
        c.edx = at<uint32_t>(c.ecx, index * 4);
        c.ecx = pak;
        Pak_PushZoneIds_r(c, pak, c.edx);
        c.eax = at<uint32_t>(zone, 0x1C);
        i++;
    }
    c.eax = at<uint32_t>(pak, 0x374);
    if (int32_t(c.eax) < 0x80) {
        c.ecx = at<uint32_t>(zone, 0x28);
        at<uint32_t>(pak, c.eax * 4 + 0x378) = c.ecx;
        at<uint32_t>(pak, 0x374) += 1;
    }
}

// YawToAxis: the axis of a yaw (degrees, times 0x0083edd8 on the x87 at the game's precision and stored back over
// its argument slot): its sine and cosine (0x000110f0: the angle on the stack, results through eax and ecx, a frame
// pointer, so at the game's esp; one result into the argument slot, the other into the game's local), then out =
// (c, s, 0, 0 - s, 0 - (0 - c), 0 - 0, 0, 0, 1) in the game's order (the first row only for a non-null out). ecx the
// local, eax and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void YawToAxis(X86Context& c, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    kernel::W32(esp0 - 4, c.ecx);  // push ecx: the local
    const float rad = float(X87(double(at<float>(esp0, 4)) * double(g(0x0083EDD8))));
    at<float>(esp0, 4) = rad;
    c.esp = esp0 - 4;
    CallScratch(0x000110F0, {{&X86Context::ecx, esp0 + 4}, {&X86Context::eax, esp0 - 4}}, {Bits(rad)});
    c.esp = entry;
    const float a = at<float>(esp0, 4);   // xmm2
    const float b = at<float>(esp0, uint32_t(-4));  // xmm3
    LoadSs(c.xmm[3], Bits(b));
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    if (out != 0) {
        at<float>(out, 0) = a;
        at<float>(out, 4) = b;
        at<float>(out, 8) = 0.0f;
    }
    const float na = 0.0f - a;
    at<float>(out, 0x20) = g(0x0083EB20);
    const float nb = 0.0f - b;
    at<float>(out, 0x0C) = nb;
    const float nna = 0.0f - na;
    const float zero = 0.0f - 0.0f;
    at<float>(out, 0x18) = 0.0f;
    at<float>(out, 0x1C) = 0.0f;
    at<float>(out, 0x10) = nna;
    at<float>(out, 0x14) = zero;
    LoadSs(c.xmm[1], Bits(zero));
    LoadSs(c.xmm[2], Bits(nna));
    c.ecx = kernel::R32(esp0 - 4);  // pop ecx
}

// AnglesToAxisVec4: the angles' axis (AnglesToAxis, 0x002a2af0: the angles and the forward row on the stack, the right
// and up rows in edi and esi; into the game's frame, at its esp) stored as three rows of 4 floats (the fourth left
// alone): forward, 0 - right, up. eax, ecx and edx as the call leaves them, xmm0..xmm3 as the game leaves them
void AnglesToAxisVec4(X86Context& c, uint32_t angles, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    const uint32_t axis = esp0 - 0x24;
    kernel::W32(esp0 - 0x28, c.esi);  // push esi
    kernel::W32(esp0 - 0x2C, c.edi);  // push edi
    c.esp = esp0 - 0x2C;
    CallScratch(0x002A2AF0, {{&X86Context::esi, axis + 0x18}, {&X86Context::edi, axis + 0x0C}}, {angles, axis});
    c.esp = entry;
    at<float>(out, 0) = at<float>(axis, 0);
    at<float>(out, 4) = at<float>(axis, 4);
    const float r0 = 0.0f - at<float>(axis, 0x0C);
    const float r2 = 0.0f - at<float>(axis, 0x14);
    const float r1 = 0.0f - at<float>(axis, 0x10);
    at<float>(out, 8) = at<float>(axis, 8);
    at<float>(out, 0x10) = r0;
    at<float>(out, 0x14) = r1;
    at<float>(out, 0x18) = r2;
    at<float>(out, 0x20) = at<float>(axis, 0x18);
    at<float>(out, 0x24) = at<float>(axis, 0x1C);
    at<float>(out, 0x28) = at<float>(axis, 0x20);
    LoadSs(c.xmm[3], at<uint32_t>(axis, 8));
    LoadSs(c.xmm[1], Bits(r0));
    LoadSs(c.xmm[2], Bits(r1));
    LoadSs(c.xmm[0], at<uint32_t>(axis, 0x20));
}

// vectoangles_ToOut: vectoangles (0x002a0850: the vector in esi, passed on, the angles through edi) into the game's
// frame local at its esp, then copied to out; xmm0 the last angle (movss), eax, ecx and edx as vectoangles leaves them
void vectoangles_ToOut(X86Context& c, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    const uint32_t angles = esp0 - 0x0C;
    kernel::W32(esp0 - 0x10, c.ebx);  // push ebx
    kernel::W32(esp0 - 0x14, c.edi);  // push edi
    c.esp = esp0 - 0x14;
    CallScratch(0x002A0850, {{&X86Context::ebx, out}, {&X86Context::edi, angles}}, {});
    c.esp = entry;
    at<uint32_t>(out, 0) = at<uint32_t>(angles, 0);
    at<uint32_t>(out, 4) = at<uint32_t>(angles, 4);
    LoadSs(c.xmm[0], at<uint32_t>(angles, 8));
    at<uint32_t>(out, 8) = c.xmm[0].u[0];
}

// MatrixInverse43: the inverse of a rotation and translation (4x3, rows of 3): the rotation transposed, the
// translation turned back through it; read and written in the game's order (in and out may be the same matrix)
void MatrixInverse43(X86Context& ctx, uint32_t out, uint32_t in) {
    static const uint8_t kFrom[9] = {0, 3, 6, 1, 4, 7, 2, 5, 8};  // out[i] = in[kFrom[i]]
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(in, kFrom[i] * 4u);
    ctx.edx = at<uint32_t>(in, 0x20);
    const float x = 0.0f - at<float>(in, 0x24);
    const float z = 0.0f - at<float>(in, 0x2C);
    const float y = 0.0f - at<float>(in, 0x28);
    float a = at<float>(out, 0x0C) * y;
    float b = at<float>(out, 0x18) * z;
    a += b;
    b = at<float>(out, 0x00) * x;
    a += b;
    at<float>(out, 0x24) = a;
    a = at<float>(out, 0x10) * y;
    b = at<float>(out, 0x1C) * z;
    a += b;
    b = x * at<float>(out, 0x04);
    a += b;
    at<float>(out, 0x28) = a;
    const float c = y * at<float>(out, 0x14);
    a = at<float>(out, 0x20) * z;
    b = at<float>(out, 0x08) * x;
    a += b;
    a += c;
    at<float>(out, 0x2C) = a;
    ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
    ctx.xmm[0].f[0] = c, ctx.xmm[1].f[0] = x, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
}

// Mat43_UntransformPoint: a point brought back into a 4x3 matrix's frame (the point less the origin, through the
// transposed rotation)
void Mat43_UntransformPoint(X86Context& ctx, uint32_t m, uint32_t out, uint32_t p) {
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    const float d1 = at<float>(p, 4) - at<float>(m, 0x28);
    const float d2 = at<float>(p, 8) - at<float>(m, 0x2C);
    const float d0 = at<float>(p, 0) - at<float>(m, 0x24);
    for (uint32_t r = 0; r < 3; r++) {
        float a = at<float>(m, r * 12 + 8) * d2;
        const float b = at<float>(m, r * 12 + 4) * d1;
        a += b;
        const float c = at<float>(m, r * 12) * d0;
        a += c;
        at<float>(out, r * 4) = a;
        if (r == 2) {
            ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
            ctx.xmm[0].f[0] = d0, ctx.xmm[1].f[0] = c, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
        }
    }
}

// Vec3NormalizeSimd: an aligned vector divided by its length (all four lanes), left alone when the length is 0; the
// length in xmm0 (the game's stack frame written as it does)
void Vec3NormalizeSimd(X86Context& ctx, uint32_t v) {
    const uint32_t frame = ((ctx.esp - 4) & ~15u) - 0x20;
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    X86Xmm x2;
    X86Xmm sq;
    for (int i = 0; i < 4; i++) {
        x2.f[i] = at<float>(v, i * 4);
        sq.f[i] = x2.f[i] * x2.f[i];
    }
    X86Xmm x3;
    x3.u[0] = x3.u[1] = sq.u[1], x3.u[2] = x3.u[3] = sq.u[1];
    sq.f[0] = sq.f[0] + sq.f[1];
    sq.f[0] = sq.f[0] + sq.f[2];
    const float zero_len = title_global<float>(0x0082E680);
    for (int i = 0; i < 4; i++) at<uint32_t>(frame, 0x10 + i * 4) = sq.u[i];
    X86Xmm x1;
    if (!(sq.f[0] < zero_len || sq.f[0] > zero_len)) {  // ucomiss: equal or unordered
        x1 = sq;
        ctx.eax = sq.u[2], ctx.edx = sq.u[3];  // the game's copy through eax and edx
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = sq.u[i];
    } else {
        for (int i = 0; i < 4; i++) x3.u[i] = title_global<uint32_t>(0x0082E670 + i * 4);
        const float r = 1.0f / std::sqrt(sq.f[0]);
        at<float>(frame, 0x10) = r;
        const float sr = sq.f[0] * r;
        const float srr = sr * r;
        for (int i = 0; i < 4; i++) x1.u[i] = title_global<uint32_t>(0x0082E660 + i * 4);
        x1.f[0] = x1.f[0] - srr;
        x1.f[0] = x1.f[0] * sr;
        x1.f[0] = x1.f[0] * x3.f[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = x1.u[i];
    }
    const float len = x1.f[0];
    // lahf after ucomiss len, 0: ah 0x47 unordered, 0x42 equal, 0x03 less, 0x02 greater
    const uint32_t ah = len != len ? 0x47 : len == 0.0f ? 0x42 : len < 0.0f ? 0x03 : 0x02;
    ctx.eax = (ctx.eax & ~0xFF00u) | (ah << 8);
    if (!(len == 0.0f)) {  // the game's lahf test: divides unless equal to 0 (a NaN length divides)
        for (int i = 0; i < 4; i++) {
            x3.f[i] = len;
            x2.f[i] = x2.f[i] / len;
            at<float>(v, i * 4) = x2.f[i];
        }
    }
    ctx.xmm[0].f[0] = len;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1] = x1, ctx.xmm[2] = x2, ctx.xmm[3] = x3;
}

// HashMap_Find / HashMap_Find_2: the iterator of a key in a hash map (this in ecx: +0x08 the end node, +0x14 the
// buckets' list positions, +0x20 the mask, +0x24 the bucket count; nodes keyed at +0x08, unsigned in the first and
// signed in the second), the bucket's sorted nodes walked to the first not below the key, the end when it is not
// the key; stored at out and returned. The game keeps the node it stopped on in its key argument's slot.
template <bool kSigned>
uint32_t HashMap_FindThis(X86Context& ctx, uint32_t map, uint32_t esp0) {
    const uint32_t out = kernel::R32(esp0 + 4);
    const uint32_t mask = at<uint32_t>(map, 0x20);
    const uint32_t key = at<uint32_t>(kernel::R32(esp0 + 8), 0);
    at<uint32_t>(esp0, -4) = map;  // its pushes of ecx, esi and edi
    at<uint32_t>(esp0, -8) = ctx.esi;
    at<uint32_t>(esp0, -12) = ctx.edi;
    uint32_t bucket = (key ^ 0xDEADBEEFu) & mask;
    if (!(at<uint32_t>(map, 0x24) > bucket)) bucket += 0xFFFFFFFFu - (mask >> 1);
    const uint32_t slot = at<uint32_t>(map, 0x14) + bucket * 4;
    const uint32_t last = at<uint32_t>(slot, 4);
    auto below = [](uint32_t a, uint32_t b) { return kSigned ? int32_t(a) < int32_t(b) : a < b; };
    uint32_t node = at<uint32_t>(slot, 0);
    kernel::W32(esp0 + 8, node);
    if (node != last) {
        for (;;) {
            if (!below(at<uint32_t>(node, 8), key)) {
                kernel::W32(esp0 + 8, node);
                uint32_t found = node;
                if (below(key, at<uint32_t>(node, 8))) {
                    found = at<uint32_t>(map, 8);
                    at<uint32_t>(esp0, -4) = found;
                }
                ctx.edx = last;
                at<uint32_t>(out, 0) = found;
                ctx.ecx = at<uint32_t>(esp0, -4);  // its pop of ecx (the end node over it when the key was missing)
                return out;
            }
            node = at<uint32_t>(node, 0);
            if (node == last) break;
        }
        kernel::W32(esp0 + 8, node);
    }
    ctx.edx = at<uint32_t>(map, 8);
    ctx.ecx = map;
    at<uint32_t>(out, 0) = ctx.edx;
    return out;
}

// MemContext_FindById: a memory context by its id (this in ecx: +0x18 the context list, +0x38 the zone records by
// id, +0x1c4 the contexts found so far by id), through the zone record when it has one, else the list searched for
// the id (+0x28); cached for the next time; 0 for none or id -1
uint32_t MemContext_FindById(X86Context& ctx, uint32_t self, int32_t id, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t list = at<uint32_t>(self, 0x18);
    ctx.edx = list;
    if (list == 0 || id == -1) return 0;
    const uint32_t cache = self + uint32_t(id) * 4 + 0x1C4;
    if (const uint32_t found = at<uint32_t>(cache, 0)) return found;
    at<uint32_t>(esp0, -12) = ctx.esi;
    const uint32_t record = at<uint32_t>(self + uint32_t(id) * 4, 0x38);
    if (record != 0 && at<uint32_t>(record, 0x78) != 0) {
        const uint32_t found = CallScratch(0x0028D8B0, {{&X86Context::esi, record},  // ZoneRecord_GetContext
                                                        {&X86Context::eax, at<uint32_t>(record, 0x78)}}, {});
        at<uint32_t>(cache, 0) = found;
        return found;
    }
    at<uint32_t>(esp0, -16) = ctx.ebp;
    const int32_t count = at<int32_t>(list, 0x10);
    uint32_t i = 0;
    ctx.ecx = 0;
    if (count > 0) {
        do {
            const uint32_t index = i < at<uint32_t>(list, 0x10) ? i : 0;
            const uint32_t entry = at<uint32_t>(at<uint32_t>(list, 0x14), index * 4);
            if (at<int32_t>(entry, 0x28) == id) {
                ctx.ecx = i;
                at<uint32_t>(cache, 0) = entry;
                return entry;
            }
            i++;
            ctx.ecx = i;
        } while (int32_t(i) < count);
    }
    return 0;
}

// std_vector_Erase4: words [first, last) taken out of a vector of words (this in ecx, +0x08 its end), the rest moved
// down; the iterator to where they were, at out
uint32_t std_vector_Erase4(X86Context& ctx, uint32_t vec, uint32_t out, uint32_t first, uint32_t last, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.edi;  // its pushes
    if (first != last) {
        at<uint32_t>(esp0, -8) = ctx.esi;
        const uint32_t end = at<uint32_t>(vec, 8);
        uint32_t dest = first;
        if (last != end) {
            at<uint32_t>(esp0, -12) = ctx.ebx;
            for (uint32_t src = last; src != end; src += 4, dest += 4) at<uint32_t>(dest, 0) = at<uint32_t>(src, 0);
        }
        ctx.edx = dest;
        at<uint32_t>(vec, 8) = dest;
    }
    at<uint32_t>(out, 0) = first;
    return out;
}

// Com_FilterPath: a name matched against a filter (with * and ?) as paths: both copied (at most 127 characters) with
// '\\' and ':' made '/', then Com_Filter (0x00297280: the copied filter in eax; the copied name and the case flag on
// the stack). The copies are the game's frame buffers and the call goes at its esp
uint32_t Com_FilterPath(X86Context& ctx, uint32_t filter, uint32_t name, uint32_t esp0) {
    const uint32_t frame = esp0 - 0x108;  // its esp after sub esp, 0x100 and its pushes of esi and edi
    at<uint32_t>(frame, 4) = ctx.esi;
    at<uint32_t>(frame, 0) = ctx.edi;
    auto copy = [](uint32_t dest, uint32_t src) {
        uint32_t i = 0;
        for (; i < 0x7F; i++) {
            const uint8_t c = at<uint8_t>(src, i);
            if (c == 0) break;
            at<uint8_t>(dest, i) = (c == '\\' || c == ':') ? uint8_t('/') : c;
        }
        at<uint8_t>(dest, i) = 0;
    };
    const uint32_t filter_copy = frame + 0x88, name_copy = frame + 0x08;
    copy(filter_copy, filter);
    copy(name_copy, name);
    const uint32_t entry = ctx.esp;
    ctx.esp = frame;
    const uint32_t r = CallScratch(0x00297280, {{&X86Context::eax, filter_copy}, {&X86Context::ecx, name_copy},
                                                {&X86Context::edx, name_copy - name}},
                                   {name_copy, kernel::R32(esp0 + 4)});
    ctx.esp = entry;
    kernel::W32(frame - 12, 0x00299D41);  // the return address the game's call leaves there
    return r;
}

// Loc_AppendLanguageSuffix: once only, "_" and the language's name (0x008d5a80 by the language index 0x0095f5dc)
// appended to the localization file name (0x0095f828, 31 bytes, its length byte at 0x0095f847) through
// Str_AppendBounded (0x00044330), the length kept in the game's stack slot; the call goes at the game's esp
void Loc_AppendLanguageSuffix(X86Context& ctx, uint32_t esp0) {
    const uint32_t local = esp0 - 4;  // its push of ecx: the slot of the length
    at<uint32_t>(local, 0) = ctx.ecx;
    uint8_t& done = title_global<uint8_t>(0x0098AD11);
    ctx.eax = (ctx.eax & ~0xFFu) | done;
    if (done == 0) {
        uint8_t& len = title_global<uint8_t>(0x0095F847);
        const uint32_t name = 0x0095F828;
        uint8_t n = len;
        done = 1;
        if (n < 0x1E) {
            at<uint8_t>(name, n) = '_';
            n = uint8_t(len + 1);
            len = n;
            at<uint8_t>(name, n) = 0;
            n = len;
        }
        const uint32_t index = title_global<uint32_t>(0x0095F5DC);
        const uint32_t language = at<uint32_t>(index * 4, 0x008D5A80);
        at<uint32_t>(local, 0) = n;
        const uint32_t entry = ctx.esp;
        ctx.esp = local;
        CallScratch(0x00044330, {{&X86Context::eax, index}, {&X86Context::ecx, language}, {&X86Context::edx, local}},
                    {name, local, 0x1F, language});
        ctx.esp = entry;
        kernel::W32(local - 20, 0x0030F454);  // the return address the game's call leaves there
        const uint8_t al = at<uint8_t>(local, 0);
        ctx.eax = (ctx.eax & ~0xFFu) | al;
        len = al;
    }
    ctx.ecx = at<uint32_t>(local, 0);  // its pop of ecx
}

// Mat44_GetAxis: the three axes (rows +0, +0x10, +0x20, their x, y, z) of a 4x4 matrix copied into out's rows (16
// bytes apart). Each row goes through an aligned stack slot with its w taken from the constant at 0x0082eca0, as the
// game does it; xmm0 to xmm2, ecx and edx as the game leaves them
void Mat44_GetAxis(X86Context& ctx, uint32_t out, uint32_t m, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t slot = ((esp0 - 4) & ~15u) - 0x10;
    at<uint32_t>(slot, -0x10) = ctx.esi;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    X86Xmm& x2 = ctx.xmm[2];
    for (uint32_t r = 0; r < 3; r++) {
        const uint32_t row = m + r * 0x10;
        for (int i = 0; i < 4; i++) x1.u[i] = at<uint32_t>(0x0082ECA0, uint32_t(i) * 4);
        for (int i = 0; i < 4; i++) x0.u[i] = at<uint32_t>(row, uint32_t(i) * 4);
        x2.u[0] = x2.u[1] = x0.u[2];
        x2.u[2] = x2.u[3] = x1.u[0];
        x0.u[3] = x1.u[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(slot, uint32_t(i) * 4) = x0.u[i];
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 0x10 + i * 4) = x0.u[i];
        LoadSs(x0, x0.u[2]);
    }
    ctx.edx = at<uint32_t>(m, 0x28);
    ctx.ecx = at<uint32_t>(m, 0x2C);
}

// Com_InitNodeRing: the ring of 0x200 nodes (0x30 bytes each, from 0x00965cfa: the previous node's index +0, the
// next one's +2) linked in order, the ring's two floats and two words cleared and its name (the string object at
// 0x00965ce8) set; eax, ecx and edx as the string's assign leaves them
void Com_InitNodeRing(X86Context& ctx, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;
    for (uint32_t i = 1; i <= 0x200; i++) {
        const uint32_t node = 0x00965CFC + (i - 1) * 0x30;
        at<uint16_t>(node, -2) = uint16_t((i + 0x1FE) & 0x1FF);
        at<uint16_t>(node, 0) = uint16_t(i & 0x1FF);
    }
    title_global<uint32_t>(0x00965D00) = 0;
    title_global<uint32_t>(0x00965D04) = 0;
    title_global<uint16_t>(0x00965D08) = 0;
    title_global<uint16_t>(0x00965D0A) = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;  // xorps
    // the string's assign (thiscall, removing its argument) at the game's esp
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 4;
    CallScratch(0x0011DD20, {{&X86Context::ecx, 0x00965CE8}, {&X86Context::esi, 0}}, {0x00832B28});  // esi as the loop left it
    ctx.esp = esp;
    at<uint32_t>(esp0, -12) = 0x002A8486;  // the call's return address
}

// Com_ResetNodeRing: the ring set up again: its ready flag (0x0095f590) cleared, the ring's name released when it has
// one, the ring linked again, the flag set
void Com_ResetNodeRing(X86Context& ctx, uint32_t esp0) {
    if (title_global<uint32_t>(0x0095F590) != 0) title_global<uint32_t>(0x0095F590) = 0;
    const uint32_t name = title_global<uint32_t>(0x00965CE8);
    if (name != 0 && name + 6 != 0 && at<uint8_t>(name, 6) != 0)
        CallScratch(0x0011D660, {{&X86Context::ecx, 0x00965CE8}}, {});
    at<uint32_t>(esp0, -4) = 0x0029C5A5;  // the call's return address
    Com_InitNodeRing(ctx, esp0 - 4);
    title_global<uint32_t>(0x0095F590) = 1;
}

namespace {
// the wrap of AngleWrapNear and AngleWrapNear2: a moved by whole turns (360, 0x0083ebcc) until a - b is within
// [-180, 180] (0x0083eb60, 0x0083ebd0), as the game's loops do it; t is the scratch register the loops use
void WrapNear(X86Xmm& a, X86Xmm& t, float b) {
    const float half = g(0x0083EB60), full = g(0x0083EBCC);
    t = a;
    t.f[0] = t.f[0] - b;
    while (t.f[0] > half) {
        a.f[0] = a.f[0] - full;
        t = a;
        t.f[0] = t.f[0] - b;
    }
}

// the end of AngleWrapNear and AngleWrapNear2: the angle to 16 bits (cvttss2si of a * 65536 / 360) and back, then
// into (-180, 180]
void AngleShort(X86Context& ctx) {
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = x0.f[0] * g(0x0083EBD8);
    ctx.eax = uint32_t(sse_cvtt(x0.f[0])) & 0xFFFF;
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] * g(0x0083EBD4);
    if (x0.f[0] > ctx.xmm[5].f[0]) x0.f[0] = x0.f[0] - ctx.xmm[4].f[0];
}

}  // namespace

// AngleWrapNear: the angle a (xmm0) brought within a half turn of b (xmm2), then moved toward b by its difference
// times scale * (a constant times the step count), unless that overshoots, and rounded to the game's 16-bit angle;
// returns it in xmm0. The difference is stored in the pushed ecx slot (popped back into ecx) and the step and the
// difference's size into the arguments' slots, as the game does
void AngleWrapNear(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    X86Xmm& x3 = ctx.xmm[3];
    const float b = ctx.xmm[2].f[0];
    LoadSs(ctx.xmm[5], Bits(g(0x0083EB60)));
    LoadSs(ctx.xmm[4], Bits(g(0x0083EBCC)));
    WrapNear(x0, x1, b);
    LoadSs(x1, Bits(g(0x0083EBD0)));
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    while (x1.f[0] > x3.f[0]) {
        x0.f[0] = x0.f[0] + ctx.xmm[4].f[0];
        x3 = x0;
        x3.f[0] = x3.f[0] - b;
    }
    x1.f[0] = float(int32_t(at<uint32_t>(esp0, 8)));
    x1.f[0] = x1.f[0] * g(0x0083EB4C);
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    at<float>(esp0, -4) = x3.f[0];
    x1.f[0] = x1.f[0] * x3.f[0];
    x1.f[0] = x1.f[0] * at<float>(esp0, 4);
    const float diff = std::fabs(x3.f[0]);
    at<float>(esp0, 8) = diff;
    at<float>(esp0, 4) = x1.f[0];
    if (diff > g(0x0083EB88)) {
        const float step = std::fabs(x1.f[0]);
        at<float>(esp0, 4) = step;
        if (!(step > diff)) {
            x1.f[0] = x1.f[0] + b;
            x0 = x1;
        }
    }
    AngleShort(ctx);
    ctx.ecx = at<uint32_t>(esp0, -4);
}

// AngleWrapNear2: the angle a (xmm0) brought within a half turn of b (xmm1), then moved toward b by a fixed step
// (0x008ddaa0) times scale, in the difference's direction, unless that overshoots, and rounded to the game's 16-bit
// angle; returns it in xmm0
void AngleWrapNear2(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x2 = ctx.xmm[2];
    X86Xmm& x3 = ctx.xmm[3];
    const float b = ctx.xmm[1].f[0];
    LoadSs(ctx.xmm[5], Bits(g(0x0083EB60)));
    LoadSs(ctx.xmm[4], Bits(g(0x0083EBCC)));
    WrapNear(x0, x2, b);
    LoadSs(x2, Bits(g(0x0083EBD0)));
    x3 = x0;
    x3.f[0] = x3.f[0] - b;
    while (x2.f[0] > x3.f[0]) {
        x0.f[0] = x0.f[0] + ctx.xmm[4].f[0];
        x3 = x0;
        x3.f[0] = x3.f[0] - b;
    }
    for (int i = 0; i < 4; i++) x3.u[i] = 0;
    x2 = x0;
    x2.f[0] = x2.f[0] - b;
    const float d = x2.f[0];
    at<float>(esp0, -4) = d;  // [esp+4] of its 8 bytes
    LoadSs(x2, Bits(g(0x008DDAA0)));
    x2.f[0] = x2.f[0] * at<float>(esp0, 4);
    if (!(d > 0.0f)) {
        x3.f[0] = x3.f[0] - x2.f[0];
        x2 = x3;
    }
    at<float>(esp0, -8) = x2.f[0];  // [esp]
    const float size = std::fabs(d);
    at<float>(esp0, -4) = size;
    if (size > g(0x0083EB88)) {
        const float step = std::fabs(x2.f[0]);
        at<float>(esp0, -8) = step;
        if (!(step > size)) {
            x2.f[0] = x2.f[0] + b;
            x0 = x2;
        }
    }
    AngleShort(ctx);
}

// RandomPointInUnitCircle: an angle (rand() / 0x0083ebc8 * 360) and a radius (rand() / 0x0083ebc8), the point
// (cos, sin) of the angle in radians scaled by the radius into *x and *y; eax and ecx the outputs, as the game leaves
// them
void RandomPointInUnitCircle(X86Context& ctx, uint32_t esp0) {
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x0C;
    ctx.eax = CallScratch(0x001EFCC0, {}, {});
    kernel::W32(esp0 - 0x10, 0x002A32E8);
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] / g(0x0083EBC8);
    x0.f[0] = x0.f[0] * g(0x0083EBCC);
    at<float>(esp0, -0x0C) = x0.f[0];
    ctx.eax = CallScratch(0x001EFCC0, {}, {});
    x0.f[0] = float(int32_t(ctx.eax));
    x0.f[0] = x0.f[0] / g(0x0083EBC8);
    at<float>(esp0, -8) = x0.f[0];
    LoadSs(x0, at<uint32_t>(esp0, -0x0C));
    x0.f[0] = x0.f[0] * g(0x0083ED00);
    x0.f[0] = x0.f[0] / g(0x0083EB60);
    // the sine and cosine (ecx and eax the outputs, the angle pushed over the saved ecx slot)
    CallScratch(0x000110F0, {{&X86Context::ecx, esp0 - 0x0C}, {&X86Context::eax, esp0 - 4}}, {Bits(x0.f[0])});
    kernel::W32(esp0 - 0x14, 0x002A3340);
    ctx.esp = esp;
    LoadSs(x0, at<uint32_t>(esp0, -8));
    LoadSs(x1, at<uint32_t>(esp0, -0x0C));
    ctx.eax = at<uint32_t>(esp0, 4);
    ctx.ecx = at<uint32_t>(esp0, 8);
    x1.f[0] = x1.f[0] * x0.f[0];
    at<float>(ctx.eax, 0) = x1.f[0];
    LoadSs(x1, at<uint32_t>(esp0, -4));
    x1.f[0] = x1.f[0] * x0.f[0];
    at<float>(ctx.ecx, 0) = x1.f[0];
}

// PlaneFromPoints: the plane through a (esi), b (eax) and c (ecx): its normal (b - a) x (c - a) normalized and its
// distance a . normal into plane (edi); false when the normal's length (through the C library's square root) is
// 0x0083eafc, the normal then left unnormalized and the distance unset. The xmm registers, ecx and edx as the game
// leaves them
uint32_t PlaneFromPoints(X86Context& ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t plane, uint32_t esp0) {
    X86Xmm* x = ctx.xmm;
    auto ld = [&](int r, uint32_t addr) { LoadSs(x[r], at<uint32_t>(addr, 0)); };
    const uint32_t loc = esp0 - 0x10;  // its 16 bytes of locals
    ld(2, b + 4); x[2].f[0] = x[2].f[0] - at<float>(a, 4);
    ld(1, b + 8); x[1].f[0] = x[1].f[0] - at<float>(a, 8);
    ld(5, c + 4); x[5].f[0] = x[5].f[0] - at<float>(a, 4);
    ld(6, c + 8); x[6].f[0] = x[6].f[0] - at<float>(a, 8);
    ld(0, b); x[0].f[0] = x[0].f[0] - at<float>(a, 0);
    ld(4, c); x[4].f[0] = x[4].f[0] - at<float>(a, 0);
    x[3] = x[2];
    x[7] = x[1];
    x[7].f[0] = x[7].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[4].f[0];
    x[3].f[0] = x[3].f[0] * x[6].f[0];
    x[3].f[0] = x[3].f[0] - x[7].f[0];
    x[7] = x[0];
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] - x[2].f[0];
    x[2] = x[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    at<float>(loc, 0x0C) = x[0].f[0];
    at<float>(plane, 8) = x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[4].f[0];
    x[7].f[0] = x[7].f[0] * x[6].f[0];
    x[1].f[0] = x[1].f[0] - x[7].f[0];
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    x[0] = x[3];
    x[0].f[0] = x[0].f[0] * x[3].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    at<float>(loc, 0) = x[2].f[0];
    at<float>(loc, 4) = x[3].f[0];
    at<float>(plane, 0) = x[3].f[0];
    at<float>(loc, 8) = x[1].f[0];
    at<float>(plane, 4) = x[1].f[0];
    // the length through the C library's square root, at the game's esp
    x87_push(ctx, double(x[2].f[0]));
    const uint32_t esp = ctx.esp;
    ctx.esp = loc;
    CallScratch(0x0033ACF4, {}, {});
    ctx.esp = esp;
    kernel::W32(loc - 4, 0x00299E02);
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(loc, 0) = length;
    const float zero = g(0x0083EAFC);
    if (length == zero) return 0;
    LoadSs(x[0], Bits(g(0x0083EB20)));
    x[0].f[0] = x[0].f[0] / length;
    LoadSs(x[1], at<uint32_t>(loc, 4));
    LoadSs(x[2], at<uint32_t>(loc, 8));
    LoadSs(x[3], at<uint32_t>(loc, 0x0C));
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[0].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[0] = x[3];
    at<float>(plane, 8) = x[0].f[0];
    at<float>(plane, 0) = x[1].f[0];
    at<float>(plane, 4) = x[2].f[0];
    x[0].f[0] = x[0].f[0] * at<float>(a, 8);
    ld(3, a);
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    ld(0, a + 4);
    x[0].f[0] = x[0].f[0] * x[2].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    at<float>(plane, 0x0C) = x[3].f[0];
    return 1;
}

namespace {
}  // namespace

// Com_StringContains: the first place in str where sub appears (compared as is, or through the C library's toupper
// when casesensitive is 0), or 0. The search runs on the game's own argument slot (str moved on by one each step);
// ecx and edx as the game leaves them
uint32_t Com_StringContains(X86Context& ctx, uint32_t esp0) {
    const uint32_t sub = at<uint32_t>(esp0, 8), casesensitive_slot = esp0 + 0x0C;
    at<uint32_t>(esp0, -0x0C) = ctx.ebx;
    at<uint32_t>(esp0, -0x10) = ctx.ebp;
    at<uint32_t>(esp0, -0x14) = ctx.esi;
    at<uint32_t>(esp0, -0x18) = ctx.edi;
    const uint32_t str = at<uint32_t>(esp0, 4);
    uint32_t len_str = 0, len_sub = 0;
    while (at<uint8_t>(str, len_str) != 0) len_str++;
    while (at<uint8_t>(sub, len_sub) != 0) len_sub++;
    ctx.edx = (str + 1) & ~0xFFu;
    ctx.ecx = len_str - len_sub;
    const int32_t diff = int32_t(ctx.ecx);
    at<int32_t>(esp0, -4) = diff;
    at<uint32_t>(esp0, -8) = 0;
    if (diff < 0) return 0;
    uint32_t edi = str - sub;  // str's offset from sub, moved on with the search
    for (int32_t i = 0;;) {
        uint32_t n = 0;
        for (uint32_t c = at<uint8_t>(sub, 0); c != 0; c = at<uint8_t>(sub, n)) {
            const uint32_t p = sub + n;
            bool same;
            if (at<uint32_t>(casesensitive_slot, 0) != 0) {
                same = at<uint8_t>(edi + p, 0) == at<uint8_t>(p, 0);
            } else {
                const uint32_t esp = ctx.esp;
                ctx.esp = esp0 - 0x18;
                ctx.ecx = uint32_t(int32_t(at<int8_t>(edi + p, 0)));
                // the game's registers at its calls: ebx the count matched, esi the place in sub, edi the offset,
                // ebp sub (then the first result)
                const uint32_t a = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, sub}}, {ctx.ecx});
                ctx.esp = esp0 - 0x1C;
                ctx.edx = uint32_t(int32_t(at<int8_t>(p, 0)));
                const uint32_t b = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, a}}, {ctx.edx});
                ctx.esp = esp;
                kernel::W32(esp0 - 0x24, 0x00293D94);  // the second call's return address
                same = a == b;
            }
            if (!same) break;
            n++;
        }
        if (at<uint8_t>(sub, n) == 0) return at<uint32_t>(esp0, 4);
        i++;
        ctx.ecx = uint32_t(diff);
        at<int32_t>(esp0, -8) = i;
        at<uint32_t>(esp0, 4) += 1;
        edi++;
        if (i > diff) return 0;
    }
}

// Loc_StripLineComment: a line of the localization files cut at its first comment mark (0x008333ac) outside double
// quotes (the quotes counted from the line's start through every mark passed over), then its trailing white space (the
// C library's isspace) cleared from the end of the part after the last mark passed over, as the game does it. eax,
// ecx and edx as the game leaves them
void Loc_StripLineComment(X86Context& ctx, uint32_t line, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 8;
    // the game's esi and edi at its calls: the part searched and the quotes counted before it
    auto strstr = [&](uint32_t from, uint32_t count) {
        return CallScratch(0x001EFB10, {{&X86Context::esi, from}, {&X86Context::edi, count}}, {from, 0x008333AC});
    };
    uint32_t seg = line, quotes = 0;
    uint32_t found = strstr(seg, 0);
    kernel::W32(esp0 - 0x14, 0x002A8971);
    for (;;) {
        if (found == 0) {
            ctx.esp = esp;
            return;
        }
        ctx.ecx = found - seg;
        ctx.edx = quotes;
        for (int32_t i = 0; i < int32_t(ctx.ecx); i++)
            if (at<uint8_t>(seg, uint32_t(i)) == 0x22) ctx.edx++;
        if (!(ctx.edx & 1)) break;
        seg = found + 1;
        quotes = ctx.edx;
        found = strstr(seg, quotes);
        kernel::W32(esp0 - 0x14, 0x002A89A5);
    }
    at<uint8_t>(found, 0) = 0;
    ctx.eax = found;
    if (at<uint8_t>(seg, 0) == 0) {
        ctx.esp = esp;
        return;
    }
    uint32_t len = 0;
    while (at<uint8_t>(seg, len) != 0) len++;
    ctx.eax = len;
    ctx.edx = seg + 1;
    ctx.ecx &= ~0xFFu;
    for (int32_t i = int32_t(len) - 1; i >= 0; i--) {
        const uint32_t c = uint32_t(int32_t(at<int8_t>(seg, uint32_t(i))));
        ctx.eax = CallScratch(0x001EEFA0, {{&X86Context::esi, seg}, {&X86Context::edi, uint32_t(i)}}, {c});
        kernel::W32(esp0 - 0x10, 0x002A89DA);
        if (ctx.eax == 0) break;
        at<uint8_t>(seg, uint32_t(i)) = 0;
    }
    ctx.esp = esp;
}

// MSG_ReadStringLine: the string at a message's read position (data +4, read count +0x10) copied into the static
// buffer at 0x0098b3c8 when it is shorter than 0x100 and ends before the message's size (+0xc), the read count moved
// past it and its terminator; else the buffer emptied. Returns the buffer; ecx and edx as the game leaves them
uint32_t MSG_ReadStringLine(X86Context& ctx, uint32_t msg, uint32_t esp0) {
    constexpr uint32_t kBuffer = 0x0098B3C8;
    at<uint32_t>(esp0, -4) = ctx.ebx;
    at<uint32_t>(esp0, -8) = ctx.esi;
    const int32_t read = at<int32_t>(msg, 0x10);
    const uint32_t src = at<uint32_t>(msg, 4) + uint32_t(read);
    int32_t len = 0;
    while (at<uint8_t>(src, uint32_t(len)) != 0) len++;
    ctx.ecx = src;
    ctx.edx &= ~0xFFu;
    if (len >= 0x100 || Wrap(uint32_t(read) + uint32_t(len)) >= at<int32_t>(msg, 0x0C)) {
        title_global<uint8_t>(kBuffer) = 0;
        return kBuffer;
    }
    for (uint32_t i = 0;; i++) {
        const uint8_t c = at<uint8_t>(src, i);
        title_global<uint8_t>(kBuffer + i) = c;
        if (c == 0) break;
    }
    uint32_t copied = 0;
    while (title_global<uint8_t>(kBuffer + copied) != 0) copied++;
    ctx.edx = kBuffer + 1;
    ctx.ecx = uint32_t(at<int32_t>(msg, 0x10)) + copied + 1;
    at<uint32_t>(msg, 0x10) = ctx.ecx;
    return kBuffer;
}

// MatrixMultiply43: out = a * b for 4x3 matrices (three rows of axes, then the translation row: b's translation
// added), each element the sum of its three products in the game's order, element by element in the game's order
// (so out may be one of the inputs as the game allows it); xmm0 and xmm1 the last sum and product
void MatrixMultiply43(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18}, {0x0C, 0x10, 0x0C, 0x0C, 0x00, 0x14, 0x18},
        {0x18, 0x1C, 0x0C, 0x18, 0x00, 0x20, 0x18}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04},
        {0x10, 0x14, 0x1C, 0x10, 0x10, 0x0C, 0x04}, {0x1C, 0x20, 0x1C, 0x1C, 0x10, 0x18, 0x04},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20}, {0x14, 0x14, 0x20, 0x10, 0x14, 0x0C, 0x08},
        {0x20, 0x20, 0x20, 0x1C, 0x14, 0x18, 0x08}, {0x24, 0x28, 0x0C, 0x24, 0x00, 0x2C, 0x18},
        {0x28, 0x2C, 0x1C, 0x28, 0x10, 0x24, 0x04}, {0x2C, 0x2C, 0x20, 0x28, 0x14, 0x24, 0x08},
    };
    float sum = 0.0f, term = 0.0f;
    for (const Element& e : kOrder) {
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.out >= 0x24) sum = sum + at<float>(b, e.out);
        at<float>(out, e.out) = sum;
    }
    LoadSs(ctx.xmm[0], Bits(sum));
    LoadSs(ctx.xmm[1], Bits(term));
    ctx.ecx = a;
}

// MatrixMultiply43To44: out (4x4) = a (a 4x4's three axes and translation, rows 16 bytes apart) * b (4x3), each
// element the sum of its three products in the game's order (b's translation added to the translation row), the
// fourth column 0, 0, 0, 1 (0x0083eb20); xmm0 and xmm1 the last value and product
void MatrixMultiply43To44(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2, trans; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18, 0}, {0x10, 0x14, 0x0C, 0x10, 0x00, 0x18, 0x18, 0},
        {0x20, 0x24, 0x0C, 0x20, 0x00, 0x28, 0x18, 0}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04, 0},
        {0x14, 0x18, 0x1C, 0x14, 0x10, 0x10, 0x04, 0}, {0x24, 0x28, 0x1C, 0x24, 0x10, 0x20, 0x04, 0},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20, 0}, {0x18, 0x18, 0x20, 0x14, 0x14, 0x10, 0x08, 0},
        {0x28, 0x28, 0x20, 0x24, 0x14, 0x20, 0x08, 0}, {0x30, 0x30, 0x00, 0x38, 0x18, 0x34, 0x0C, 0x24},
        {0x34, 0x38, 0x1C, 0x34, 0x10, 0x30, 0x04, 0x28}, {0x38, 0x30, 0x08, 0x38, 0x20, 0x34, 0x14, 0x2C},
    };
    float sum = 0.0f, term = 0.0f;
    for (int i = 0; i < 12; i++) {
        const Element& e = kOrder[i];
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.trans) sum = sum + at<float>(b, e.trans);
        at<float>(out, e.out) = sum;
        if (i == 8) at<uint32_t>(out, 0x0C) = at<uint32_t>(out, 0x1C) = at<uint32_t>(out, 0x2C) = 0;
    }
    at<float>(out, 0x3C) = g(0x0083EB20);
    LoadSs(ctx.xmm[0], Bits(g(0x0083EB20)));
    LoadSs(ctx.xmm[1], Bits(term));
}


// Loc_ReadLine: the next line of a localization file's text (the cursor at cursor) copied into out: up to its line
// end (the C library's strchr and strncpy, 0x1ef5e0 and 0x1eed80), the cursor moved to the line end and on past the
// characters of 0x008333a8; or, with no line end, the rest copied and the cursor moved to its end. A copied line has
// its trailing white space (isspace) cleared and its comment cut (Loc_StripLineComment). 0 when the text is used up,
// else 1; ecx and edx as the game leaves them. Its stack argument is not read
uint32_t Loc_ReadLine(X86Context& ctx, uint32_t cursor, uint32_t out, uint32_t esp0) {
    const uint32_t text = at<uint32_t>(cursor, 0);
    if (at<uint8_t>(text, 0) == 0) return 0;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 8;
    const uint32_t nl = CallScratch(0x001EF5E0, {}, {text, 0x0A});
    if (nl) {
        const uint32_t len = nl - text;
        CallScratch(0x001EED80, {}, {out, text, len});
        at<uint8_t>(out, len) = 0;
        ctx.edx = text + len;
        at<uint32_t>(cursor, 0) = ctx.edx;
        ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(ctx.edx, 0);
        while (at<uint8_t>(at<uint32_t>(cursor, 0), 0) != 0) {
            const int8_t ch = at<int8_t>(at<uint32_t>(cursor, 0), 0);
            if (!CallScratch(0x001EF5E0, {}, {0x008333A8, uint32_t(int32_t(ch))})) break;
            ctx.edx = at<uint32_t>(cursor, 0) + 1;
            at<uint32_t>(cursor, 0) = ctx.edx;
        }
    } else {
        uint32_t i = 0;
        for (;;) {
            const uint8_t ch = at<uint8_t>(text, i);
            at<uint8_t>(out, i) = ch;
            i++;
            if (!ch) break;
        }
        ctx.ecx = (text + i) & ~0xFFu;
        ctx.edx = text + (i - 1);
        at<uint32_t>(cursor, 0) = ctx.edx;
    }
    ctx.esp = esp0 - 4;
    if (at<uint8_t>(out, 0) != 0) {
        uint32_t len = 0;
        while (at<uint8_t>(out, len)) len++;
        ctx.ecx &= ~0xFFu;  // the inline strlen's registers
        ctx.edx = out + 1;
        for (int32_t i = int32_t(len) - 1; i >= 0; i--) {
            ctx.ecx = uint32_t(int32_t(at<int8_t>(out, uint32_t(i))));
            if (!CallScratch(0x001EEFA0, {}, {ctx.ecx})) break;
            at<uint8_t>(out, uint32_t(i)) = 0;
        }
        CallScratch(0x002A8960, {{&X86Context::eax, out}}, {});
    }
    ctx.esp = esp;
    return 1;
}

}  // namespace decomp

using decomp::Arg;

// LongNoSwap: the int on the stack, as it is
DECOMP_FUNC(002A9770) {
    ctx.eax = Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// ShortNoSwap: the short on the stack, as it is, into ax (the rest of eax kept)
DECOMP_FUNC(002A97B0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (Arg(ctx, 0) & 0xFFFFu);
    decomp::ReturnCdecl(ctx);
}

// Long64NoSwap: the 64-bit int on the stack, as it is, in edx:eax
DECOMP_FUNC(002A9700) {
    ctx.eax = Arg(ctx, 0);
    ctx.edx = Arg(ctx, 1);
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B40) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsKsc5601Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8B80) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisPunct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the character in eax; the answer in al
DECOMP_FUNC(002A8BD0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsBig5Punct(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; 1 or 0 in eax
DECOMP_FUNC(002A8C20) {
    ctx.eax = decomp::Loc_IsKsc5601Char(uint8_t(ctx.eax), uint8_t(ctx.ecx)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the lead byte in al, the trail byte in cl; the answer in al
DECOMP_FUNC(002A8BA0) {
    ctx.eax = decomp::SetAl(ctx.eax, decomp::Loc_IsShiftJisChar(uint8_t(ctx.eax), uint8_t(ctx.ecx)));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; the answer in al, eax's upper bytes from ecx shifted right by 8
DECOMP_FUNC(002A8BF0) {
    ctx.eax = decomp::SetAl(ctx.ecx >> 8, decomp::Loc_IsBig5Char(ctx.ecx));
    decomp::ReturnCdecl(ctx);
}

// the character in ecx; 1 or 0 in eax
DECOMP_FUNC(002AFA40) {
    ctx.eax = decomp::Loc_IsGb2312Char(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// HashStrMap_Ctor: an empty map (its two words cleared); this in ecx, returned
DECOMP_FUNC(00093C00) {
    decomp::at<uint32_t>(ctx.ecx, 0) = 0;
    decomp::at<uint32_t>(ctx.ecx, 4) = 0;
    ctx.eax = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// std_exception_Ctor: std::exception with no message (its text and "free it" flag cleared, its vtable set); this in
// ecx, returned
DECOMP_FUNC(001EF700) {
    decomp::at<uint32_t>(ctx.ecx, 4) = 0;
    decomp::at<uint32_t>(ctx.ecx, 8) = 0;
    decomp::at<uint32_t>(ctx.ecx, 0) = decomp::kStdExceptionVtable;
    ctx.eax = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// the pak in ecx
DECOMP_FUNC(0028C700) {
    ctx.eax = decomp::Pak_TopZoneId(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the key on the stack (its address passed on)
DECOMP_FUNC(002F6320) {
    ctx.eax = decomp::IntHashMap_FindValue(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out and the vector's x, y, z and the scale on the stack
DECOMP_FUNC(00182090) {
    ctx.eax = decomp::Vec3_SetScaled(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the direction in esi; the answer in al
DECOMP_FUNC(00295B80) {
    decomp::DirToByte(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the output in eax
DECOMP_FUNC(00248DD0) {
    decomp::Q_CleanStrLower(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the array and the value on the stack
DECOMP_FUNC(0019BA60) {
    decomp::PtrArray_RemoveValue(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the key in ecx
DECOMP_FUNC(0028FAD0) {
    ctx.eax = decomp::Pak_FindZone(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the fraction on the stack (removed by the function)
DECOMP_FUNC(0028BD30) {
    decomp::Pak_ReportProgress(ctx, ctx.eax, decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the pak in ecx
DECOMP_FUNC(0028BDB0) {
    decomp::Pak_Clear(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the keyword in edi, the cursor's address in esi
DECOMP_FUNC(002A89F0) {
    ctx.eax = decomp::Loc_MatchKeyword(ctx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(002A8A80) {
    ctx.eax = decomp::Loc_StripFileExtension(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(0028CCF0) {
    decomp::Pak_CollectLoadedZoneIds(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the pak on the stack (removed by the function; the name left in its slot)
DECOMP_FUNC(0028F5C0) {
    ctx.eax = decomp::Pak_FindZoneByName(ctx, ctx.eax, Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the pak in ecx, the zone on the stack (removed by the function)
DECOMP_FUNC(0028BC50) {
    decomp::Pak_PushZoneIds_r(ctx, ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// out in esi, the yaw on the stack (the game leaves it in radians there)
DECOMP_FUNC(002A4520) {
    decomp::YawToAxis(ctx, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the angles in ecx, out in ebx
DECOMP_FUNC(002DB350) {
    decomp::AnglesToAxisVec4(ctx, ctx.ecx, ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out on the stack
DECOMP_FUNC(002A2C40) {
    decomp::vectoangles_ToOut(ctx, Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(00297500) {
    decomp::MatrixInverse43(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the matrix in eax, out in ecx, the point on the stack
DECOMP_FUNC(002BFC10) {
    ctx.edx = decomp::Arg(ctx, 0);
    decomp::Mat43_UntransformPoint(ctx, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx
DECOMP_FUNC(002A3180) {
    decomp::Vec3NormalizeSimd(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Cmd_NglStats_f, Cmd_Invinc_f, Cmd_List_f, Cmd_Echo_f: commands left empty in this build
DECOMP_FUNC(00248DB0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0024D240) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(002AA870) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(002AAAD0) { decomp::ReturnCdecl(ctx); }

// HashMap_Find: this in ecx, out and the key's address on the stack (removed by the function)
DECOMP_FUNC(0017CB40) {
    ctx.eax = decomp::HashMap_FindThis<false>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// HashMap_Find_2: the same with signed keys
DECOMP_FUNC(001E6330) {
    ctx.eax = decomp::HashMap_FindThis<true>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// this in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(0028E550) {
    ctx.eax = decomp::MemContext_FindById(ctx, ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// this in ecx; out, first and last on the stack (removed by the function)
DECOMP_FUNC(0017CD50) {
    using decomp::Arg;
    ctx.eax = decomp::std_vector_Erase4(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    ctx.esp += 16;
}

// the filter in edx, the name in eax, the case flag on the stack
DECOMP_FUNC(00299CC0) {
    ctx.eax = decomp::Com_FilterPath(ctx, ctx.edx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030F3F0) {
    decomp::Loc_AppendLanguageSuffix(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(0029C8C0) {
    decomp::Mat44_GetAxis(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A8410) {
    decomp::Com_InitNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029C570) {
    decomp::Com_ResetNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b in xmm2, scale and the step count on the stack; returns in xmm0
DECOMP_FUNC(0024C0E0) {
    decomp::AngleWrapNear(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in xmm0, b in xmm1, scale on the stack; returns in xmm0
DECOMP_FUNC(0024C1D0) {
    decomp::AngleWrapNear2(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// x and y on the stack
DECOMP_FUNC(002A32E0) {
    decomp::RandomPointInUnitCircle(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in esi, b in eax, c in ecx, the plane in edi
DECOMP_FUNC(00299D50) {
    ctx.eax = decomp::PlaneFromPoints(ctx, ctx.esi, ctx.eax, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// str, sub and casesensitive on the stack
DECOMP_FUNC(00293D20) {
    ctx.eax = decomp::Com_StringContains(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the line in eax
DECOMP_FUNC(002A8960) {
    decomp::Loc_StripLineComment(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// the message in edi
DECOMP_FUNC(002AA480) {
    ctx.eax = decomp::MSG_ReadStringLine(ctx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
// b in eax, out in edx, a on the stack
DECOMP_FUNC(002954A0) {
    decomp::MatrixMultiply43(ctx, decomp::Arg(ctx, 0), ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}
// a in ecx, b in eax, out in edx
DECOMP_FUNC(00295060) {
    decomp::MatrixMultiply43To44(ctx, ctx.ecx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

namespace decomp {

// ---- a localized string looked up by name ----
namespace {

constexpr uint32_t kLocStrings = 0x0095F5D8;    // the localized strings' table
constexpr uint32_t kLocHashName = 0x00024440;   // the name's key (the name in eax)
constexpr uint32_t kLocFind = 0x002984F0;       // the table's entry for a key (the table in eax; the key, popped)
constexpr uint32_t kLocMissing = 0x008379B4;    // what an entry with no text gives

// Loc_GetString: the localized text of a name (in esi): the name itself when the table has no entry for it, the
// "missing" text when its entry has none; 0 for 0
uint32_t Loc_GetString(X86Context& c, uint32_t name) {
    if (name == 0) return 0;
    const uint32_t esp0 = c.esp;
    const uint32_t table = title_global<uint32_t>(kLocStrings);
    kernel::W32(esp0 - 4, c.edi);  // push edi
    c.esp = esp0 - 4;
    const uint32_t key = CallScratch(kLocHashName, {{&X86Context::eax, name}}, {});
    const uint32_t entry = CallScratch(kLocFind, {{&X86Context::eax, table}}, {key});
    c.esp = esp0;
    if (entry == 0) return name;
    const uint32_t text = at<uint32_t>(entry, 8);
    return text != 0 ? text : kLocMissing;
}

}  // namespace
}  // namespace decomp

// the name in esi
DECOMP_FUNC(0029D5F0) {
    ctx.eax = decomp::Loc_GetString(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the cursor's address in eax, the line's buffer in ebx; one stack argument, removed by the function
DECOMP_FUNC(002AF930) {
    ctx.eax = decomp::Loc_ReadLine(ctx, ctx.eax, ctx.ebx, ctx.esp);
    ctx.esp += 4 + 4;
}
