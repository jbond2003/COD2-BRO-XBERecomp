// The server game's use list: Player_GetUseList, the entities a player could use (press the use button on) right
// now, best first. Player_UpdateCursorHints takes the hint from its first entry.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"

namespace decomp {

namespace {

using namespace decomp::regs;

constexpr uint32_t kChkStk = 0x001F0FB0;             // _chkstk (eax the frame size)
constexpr uint32_t kSinCos = 0x000110F0;             // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kAreaEntities = 0x002CC400;       // SV_AreaEntities(list, max, contents; ecx mins, eax maxs)
constexpr uint32_t kCanItemBeGrabbed = 0x002B68F0;   // BG_CanItemBeGrabbed(ecx entity state, edx 0, ps)
constexpr uint32_t kQsort = 0x001EF880;              // qsort(base, count, size, compare)
constexpr uint32_t kCompareUse = 0x00248AA0;         // UseList_CompareScore: the lower score first
constexpr uint32_t kDObjGetBoneIndex = 0x0023A440;   // the bone of a name's hash in a DObj (eax), ret 4
constexpr uint32_t kGetWorldTagMatrix = 0x002E3780;  // G_DObjGetWorldTagMatrix(ent, tag, out 4x4)
constexpr uint32_t kCrtSqrt = 0x0033ACF4;            // __CIsqrt: its argument and result on the x87 stack
constexpr uint32_t kSvTrace = 0x002E9AF0;            // SV_Trace(results, mins, maxs, end, pass, mask, 0...), ebx start
constexpr uint32_t kEntHandles = 0x0097A968;         // the entity handles: entity, then its use count (8 bytes)
constexpr uint32_t kConstTriggerUse = 0x0097A81C;    // scr_const_trigger_use
constexpr uint32_t kHashBits = 0x0098F154;           // bit 1: kTagAimHash made, bit 2: kSecondHash made
constexpr uint32_t kTagAimHash = 0x0098F150;         // the hash of "tag_aim" (0x00839A18)
constexpr uint32_t kSecondHash = 0x0098F14C;         // the hash of "second_88" (0x0083B390)
constexpr uint32_t kOriginBits = 0x0098B840;         // bit 1: kTagOriginHash made
constexpr uint32_t kTagOriginHash = 0x0098B83C;      // the hash of "tag_origin" (0x00832B04)
constexpr uint32_t kDegToRad = 0x0083EDD8;
constexpr uint32_t kZero4 = 0x0082E680;              // 16 bytes of 0.0
constexpr uint32_t kThree4 = 0x0082E660;             // 3.0 x 4
constexpr uint32_t kHalf4 = 0x0082E670;              // 0.5 x 4
constexpr uint32_t kZeroVec = 0x0082E290;            // vec4 (0, 0, 0, 1)
constexpr uint32_t kOne = 0x0083EB20;
constexpr uint32_t kZero = 0x0083EAFC;
constexpr uint32_t kPenalty = 0x0083F0DC;            // 100000: the score of an entity behind something

void LoadPS(X86Xmm& r, uint32_t a) {
    for (uint32_t i = 0; i < 4; i++) r.u[i] = R32(a + i * 4);
}
void StorePS(uint32_t a, const X86Xmm& r) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, r.u[i]);
}
// shufps d, s, imm
void Shufps(X86Xmm& d, const X86Xmm& s, uint32_t imm) {
    const X86Xmm a = d, b = s;
    d.u[0] = a.u[imm & 3];
    d.u[1] = a.u[(imm >> 2) & 3];
    d.u[2] = b.u[(imm >> 4) & 3];
    d.u[3] = b.u[(imm >> 6) & 3];
}

// lahf after ucomiss / fucomip of a with b: ZF, PF, CF of the compare in ah (SF 0, bit 1 set)
void Lahf(X86Context& c, double a, double b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    SetHigh8(c.eax, zf << 6 | pf << 2 | 2u | cf);
}
// test ah, 0x44; jnp: false (the jump taken) when exactly one of ZF and PF is set, that is when equal and ordered
bool AhParityEven(const X86Context& c) { return __builtin_parity(uint8_t(c.eax >> 8) & 0x44) == 0; }

double& St(X86Context& c, uint32_t i) { return c.st[(c.top + i) & 7]; }
void Fld(X86Context& c, uint32_t a) { x87_push(c, double(F(a))); }
void Fstp(X86Context& c, uint32_t a) {
    W32(a, Bits(float(St(c, 0))));
    x87_pop(c);
}

// the game's hash of a name, lower case: h = rotl(h, 5) ^ character. ch holds the character in its low byte (the
// first one already loaded), p points at it; tmp is the register the game rotates in
void HashName(uint32_t& ch, uint32_t& h, uint32_t& tmp, uint32_t& p) {
    do {
        if (int8_t(ch) >= 0x41 && int8_t(ch) <= 0x5A) SetLow8(ch, uint8_t(ch) + 0x20);
        tmp = h;
        h = h << 5;
        tmp = tmp >> 27;
        tmp = tmp | h;
        h = uint32_t(int32_t(int8_t(ch)));
        SetLow8(ch, R8(p + 1));
        h = h ^ tmp;
        p = p + 1;
    } while (uint8_t(ch) != 0);
}

}  // namespace

// Player_GetUseList(player, list): fills list (8 bytes an entry: the entity, its score) with the entities near the
// player he could use, and sorts it by score (lower first); returns how many of them are usable.
// The candidates are SV_AreaEntities' entities (contents 0x204000) in the box 150 units around the eye (96 below it)
// that are not the player: items (type 2), entities with contents 0x200000 (use triggers) and actors whose +0x1374
// is set. One counts if its center (the middle of its absmin/absmax) is no higher than the player's origin + 100, no
// farther from the eye than 100 (128 for a turret, type 0x0e) and in front of the view (the dot of the eye-to-center
// direction with the view's forward is above 0; for a turret at least 0.38). Its score is (1 - (dot - 0.76) / 0.24)
// * 200, 200 less for a trigger_use, 10000 more for an item the player cannot pick up (BG_CanItemBeGrabbed), plus the
// distance. After the first sort the entities but the ungrabbable items are walked in order until one is usable:
// its point is the center (the eye height for a turret 0x0e; the bone tag_aim, or tag_origin, for a turret 0x0a). A
// trigger_use with a cone (+0x90 below 1) that the player does not face (the trigger's yaw +0x94 against the view's
// flat forward, then against an old eye-to-center delta, the game's own leftover) is passed over with 100000 added;
// a "second_88" entity (+0x268) or one whose point lies within 15 units of the player's origin (x and y) is usable;
// otherwise a trace (mask 0x200011) from the eye to the point decides: a clear one or one ending on the entity is
// usable, one stopped before gets 100000 added. The list is sorted again; the count is the walked entities less the
// ones passed over. Registers, the frame and the x87 stack are left as the game leaves them.
void Player_GetUseList(X86Context& c) {
    uint32_t &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi, &ebp = c.ebp;
    X86Xmm* x = c.xmm;
    Push(c, ebp);
    ebp = c.esp;
    c.esp &= 0xFFFFFFF0u;
    eax = 0x1664;
    CallAt(c, kChkStk, 0x00264070);
    Push(c, ebx);
    Push(c, esi);
    Push(c, edi);
    const uint32_t s = c.esp;  // the frame; the locals at s + their offset
    const uint32_t area = s + 0x170;  // SV_AreaEntities' list, 0x540 entity numbers

    // rep stosd: the area list cleared
    eax = 0;
    for (uint32_t i = 0; i < 0x540; i++) W32(area + i * 4, eax);
    ecx = 0;
    edi = area + 0x540 * 4;

    // the view's forward (s+0x54) from the player state's angles (+0x9c pitch, +0xa0 yaw)
    edi = R32(ebp + 8);  // the player
    esi = R32(edi + 0x23C);  // his player state
    LoadSS(c, 0, R32(esi + 0xA0));
    x[0].f[0] = x[0].f[0] * F(kDegToRad);
    ebx = 0;
    Push(c, ecx);  // SinCos' argument slot, esp = s - 4 until SV_AreaEntities
    ecx = s + 0x0C;
    eax = s + 0x18;
    W32(s + 0x160, ebx);
    W32(s + 0x1C, ebx);  // the entries filled
    W32(s + 0x14, ebx);  // the items that cannot be grabbed
    W32(s + 0xAC, esi);
    W32(c.esp, x[0].u[0]);
    CallAt(c, kSinCos, 0x002640C7);  // yaw: sin s+0x18, cos s+0x0c
    LoadSS(c, 0, R32(esi + 0x9C));
    x[0].f[0] = x[0].f[0] * F(kDegToRad);
    ecx = s + 0x20;
    eax = s + 0x10;
    W32(c.esp, x[0].u[0]);
    CallAt(c, kSinCos, 0x002640E9);  // pitch: sin s+0x10, cos s+0x20
    LoadSS(c, 0, R32(s + 0x20));
    LoadSS(c, 5, R32(edi + 0x140));  // xmm5, xmm6, xmm4: the eye, kept through the first walk
    LoadSS(c, 4, R32(esi + 0xAC));
    LoadSS(c, 6, R32(edi + 0x144));
    x[1] = x[0];
    x[0].f[0] = x[0].f[0] * F(s + 0x18);
    x[1].f[0] = x[1].f[0] * F(s + 0x0C);
    W32(s + 0x58, x[0].u[0]);
    x[0] = X86Xmm{};
    x[0].f[0] = x[0].f[0] - F(s + 0x10);
    W32(s + 0x5C, x[0].u[0]);
    LoadSS(c, 0, R32(edi + 0x148));
    W32(s + 0x54, x[1].u[0]);
    x[4].f[0] = x[4].f[0] + x[0].f[0];  // the eye's z: viewheight + origin z

    // the box: mins s+0x80, maxs s+0x60; the eye at s+0xc0
    LoadSS(c, 0, R32(0x0083EBF0));  // 150
    x[1] = x[5];
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    W32(s + 0x80, x[1].u[0]);
    x[1] = x[6];
    x[1].f[0] = x[1].f[0] - x[0].f[0];
    W32(s + 0x84, x[1].u[0]);
    LoadSS(c, 1, R32(0x00830BF0));  // 96
    x[2] = x[4];
    x[2].f[0] = x[2].f[0] - x[1].f[0];
    W32(s + 0x88, x[2].u[0]);
    x[2] = x[5];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    W32(s + 0x60, x[2].u[0]);
    Push(c, 0x00204000);
    x[2] = x[6];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    eax = area;
    Push(c, 0x540);
    x[0] = x[4];
    Push(c, eax);
    x[0].f[0] = x[0].f[0] + x[1].f[0];
    eax = s + 0x60;
    ecx = s + 0x80;
    W32(s + 0xC0, x[5].u[0]);
    W32(s + 0xC4, x[6].u[0]);
    W32(s + 0xC8, x[4].u[0]);
    W32(s + 0x64, x[2].u[0]);
    W32(s + 0x68, x[0].u[0]);
    CallAt(c, kAreaEntities, 0x002641E1);
    c.esp += 0x10;
    esi = 0;
    W32(s + 0x20, eax);  // how many

    // the first walk: each candidate's entry (ebx at its score)
    if (int32_t(eax) > int32_t(ebx)) {
        ebx = R32(ebp + 0xC) + 4;
        do {
            ecx = R32(area + esi * 4);
            eax = ecx & 0xFFF;
            edi = 0;
            if (int32_t(eax) < 0x540) {
                edx = R32(kEntHandles + 4 + eax * 8);
                ecx = ecx >> 12;
                if (ecx == edx) edi = R32(kEntHandles + eax * 8);
            }
            edx = R32(ebp + 8);
            if (edx == edi) goto next1;
            SetLow8(ecx, R8(edi));  // the entity's type, in cl to the end
            if (uint8_t(ecx) != 2 && (R32(edi + 0x134) & 0x200000) == 0) {
                eax = R32(edi + 0x240);  // an actor that can be used
                if (eax == 0) goto next1;
                if (R8(eax + 0x1374) == 0) goto next1;
            }
            LoadSS(c, 0, R32(0x0083EB90));  // the range: 100, 128 for a turret 0x0e
            W32(s + 0x0C, x[0].u[0]);
            if (uint8_t(ecx) == 0x0E) {
                LoadSS(c, 0, R32(0x0083EBE8));
                W32(s + 0x0C, x[0].u[0]);
            }
            // the delta from the eye to the center (absmin +0x100, absmax +0x110), s+0x30
            LoadSS(c, 3, R32(0x0083EB24));  // 0.5
            LoadSS(c, 1, R32(edi + 0x114));
            x[1].f[0] = x[1].f[0] + F(edi + 0x104);
            LoadSS(c, 0, R32(edi + 0x110));
            x[0].f[0] = x[0].f[0] + F(edi + 0x100);
            LoadSS(c, 2, R32(edi + 0x118));
            x[2].f[0] = x[2].f[0] + F(edi + 0x108);
            x[1].f[0] = x[1].f[0] * x[3].f[0];
            x[0].f[0] = x[0].f[0] * x[3].f[0];
            x[1].f[0] = x[1].f[0] - x[6].f[0];
            x[0].f[0] = x[0].f[0] - x[5].f[0];
            W32(s + 0x34, x[1].u[0]);
            LoadSS(c, 1, R32(edx + 0x148));
            x[1].f[0] = x[1].f[0] + F(0x008FF00C);  // 100
            x[2].f[0] = x[2].f[0] * x[3].f[0];
            {
                const bool too_high = x[2].f[0] > x[1].f[0];
                W32(s + 0x30, x[0].u[0]);
                x[0] = x[2];
                x[0].f[0] = x[0].f[0] - x[4].f[0];
                W32(s + 0x38, x[0].u[0]);
                if (too_high) goto next1;
            }
            // its length (s+0x40, rsqrt with one Newton step) and the delta normalized
            LoadPS(x[2], s + 0x30);
            x[1] = x[2];
            for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] * x[2].f[i];
            x[3] = x[1];
            x[7] = x[1];
            Shufps(x[3], x[1], 0xAA);
            Shufps(x[7], x[1], 0x55);
            x[1].f[0] = x[1].f[0] + x[7].f[0];
            x[1].f[0] = x[1].f[0] + x[3].f[0];
            {
                const float a = x[1].f[0], b = F(kZero4);
                const bool zf = a != a || b != b || a == b;
                StorePS(s + 0x70, x[1]);
                if (zf) {
                    eax = R32(s + 0x70);
                    W32(s + 0x40, eax);
                    eax = R32(s + 0x74);
                    W32(s + 0x44, eax);
                    eax = R32(s + 0x78);
                    W32(s + 0x48, eax);
                    eax = R32(s + 0x7C);
                    W32(s + 0x4C, eax);
                } else {
                    StorePS(s + 0x60, x[1]);
                    x[3].f[0] = 1.0f / std::sqrt(x[1].f[0]);
                    W32(s + 0x60, x[3].u[0]);
                    LoadPS(x[3], s + 0x60);
                    x[1].f[0] = x[1].f[0] * x[3].f[0];
                    x[7] = x[1];
                    x[7].f[0] = x[7].f[0] * x[3].f[0];
                    LoadPS(x[3], kThree4);
                    x[3].f[0] = x[3].f[0] - x[7].f[0];
                    x[3].f[0] = x[3].f[0] * x[1].f[0];
                    x[3].f[0] = x[3].f[0] * F(kHalf4);
                    StorePS(s + 0x40, x[3]);
                }
            }
            LoadSS(c, 3, R32(s + 0x40));
            x[1] = X86Xmm{};
            Lahf(c, x[3].f[0], x[1].f[0]);
            if (AhParityEven(c)) {
                x[0].u[0] = x[3].u[0];
                Shufps(x[0], x[0], 0x00);
                x[7] = x[0];
                Shufps(x[7], x[0], 0x00);
                for (int i = 0; i < 4; i++) x[2].f[i] = x[2].f[i] / x[7].f[i];
                StorePS(s + 0x30, x[2]);
                LoadSS(c, 0, R32(s + 0x38));
            }
            if (x[3].f[0] > F(s + 0x0C)) goto next1;  // too far
            // in front: the dot with the forward
            x[0].f[0] = x[0].f[0] * F(s + 0x5C);
            LoadSS(c, 2, R32(s + 0x34));
            x[2].f[0] = x[2].f[0] * F(s + 0x58);
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            LoadSS(c, 2, R32(s + 0x30));
            x[2].f[0] = x[2].f[0] * F(s + 0x54);
            x[0].f[0] = x[0].f[0] + x[2].f[0];
            if (x[1].f[0] >= x[0].f[0]) goto next1;
            if (uint8_t(ecx) == 0x0E) {
                LoadSS(c, 1, R32(0x0083F1AC));  // 0.38
                if (x[1].f[0] > x[0].f[0]) goto next1;
            }
            // the score
            x[0].f[0] = x[0].f[0] - F(0x0083F1A8);  // 0.76
            x[0].f[0] = x[0].f[0] / F(0x0083F1A4);  // 0.24
            LoadSS(c, 1, R32(kOne));
            x[1].f[0] = x[1].f[0] - x[0].f[0];
            LoadSS(c, 0, R32(0x0083EF08));  // 200
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            W32(ebx, x[1].u[0]);
            ecx = R32(edi + 0x260);  // the classname
            if (ecx == R32(kConstTriggerUse)) {
                x[1].f[0] = x[1].f[0] - x[0].f[0];
                W32(ebx, x[1].u[0]);
            }
            if (R8(edi) == 2) {
                edx = R32(edx + 0x23C);
                Push(c, edx);
                edx = 0;
                ecx = edi;
                CallAt(c, kCanItemBeGrabbed, 0x00264466);
                c.esp += 4;
                if (eax == 0) {
                    eax = R32(s + 0x14);
                    LoadSS(c, 0, R32(ebx));
                    x[0].f[0] = x[0].f[0] + F(0x0083F010);  // 10000
                    eax = eax + 1;
                    W32(ebx, x[0].u[0]);
                    W32(s + 0x14, eax);
                }
            }
            ecx = R32(s + 0x1C);
            x[3].f[0] = x[3].f[0] + F(ebx);
            ecx = ecx + 1;
            W32(ebx - 4, edi);
            W32(ebx, x[3].u[0]);
            W32(s + 0x1C, ecx);
            ebx = ebx + 8;
        next1:
            eax = R32(s + 0x20);
            esi = esi + 1;
        } while (int32_t(esi) < int32_t(eax));
    }

    esi = R32(s + 0x1C);
    eax = R32(ebp + 0xC);
    Push(c, kCompareUse);
    Push(c, 8);
    Push(c, esi);
    Push(c, eax);
    CallAt(c, kQsort, 0x002644BF);
    edx = R32(s + 0x14);
    eax = 0;
    esi = esi - edx;  // the ungrabbable items, sorted last, left out
    c.esp += 0x10;
    W32(s + 0x1C, esi);
    W32(s + 0x10, eax);  // the entries passed over
    W32(s + 0x20, eax);  // the index
    if (int32_t(esi) <= int32_t(eax)) goto done;

    // the second walk, in score order, until an entity is usable (edi and s+0x14 at the entry's score)
    edi = R32(ebp + 0xC) + 4;
    W32(s + 0x14, edi);
    for (;;) {
        esi = R32(edi - 4);
        // the point: the center (s+0x40)
        LoadSS(c, 3, R32(0x0083EB24));
        LoadSS(c, 0, R32(esi + 0x110));
        LoadSS(c, 1, R32(esi + 0x114));
        LoadSS(c, 2, R32(esi + 0x118));
        SetLow8(eax, R8(esi));
        x[0].f[0] = x[0].f[0] + F(esi + 0x100);
        x[1].f[0] = x[1].f[0] + F(esi + 0x104);
        x[2].f[0] = x[2].f[0] + F(esi + 0x108);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[1].f[0] = x[1].f[0] * x[3].f[0];
        x[2].f[0] = x[2].f[0] * x[3].f[0];
        W32(s + 0x40, x[0].u[0]);
        W32(s + 0x44, x[1].u[0]);
        W32(s + 0x48, x[2].u[0]);
        if (uint8_t(eax) == 0x0E) {
            LoadSS(c, 0, R32(s + 0xC8));  // at the eye's height
            W32(s + 0x48, x[0].u[0]);
        }
        if (uint8_t(eax) == 0x0A) {
            // a turret: its tag_aim, or tag_origin, when its DObj has one
            SetLow8(eax, R8(kHashBits));
            ebx = 1;
            if ((uint8_t(ebx) & uint8_t(eax)) == 0) {
                W32(kHashBits, R32(kHashBits) | ebx);
                ecx = 0;
                edx = 0x00839A18;
                SetLow8(eax, 0x74);
                HashName(eax, ecx, ebx, edx);
                W32(kTagAimHash, ecx);
                ebx = 1;
            } else {
                ecx = R32(kTagAimHash);
            }
            eax = R32(esi + 0x22C);  // its DObj
            if (eax == 0) {
                eax = 0xFFFFFFFFu;
            } else {
                if (ecx != 0) {
                    Push(c, ecx);
                    CallAt(c, kDObjGetBoneIndex, 0x002645CB);
                } else {
                    eax = 0xFFFFFFFFu;
                }
                if ((uint8_t(ebx) & R8(kOriginBits)) == 0) {
                    W32(kOriginBits, R32(kOriginBits) | ebx);
                    edx = 0;
                    edi = 0x00832B04;
                    SetLow8(ecx, 0x74);
                    HashName(ecx, edx, ebx, edi);
                    edi = R32(s + 0x14);
                    W32(kTagOriginHash, edx);
                }
                if (int32_t(eax) < 0) {
                    ecx = R32(kTagOriginHash);
                    if (R32(kTagAimHash) == ecx) eax = 0;
                }
            }
            if (int32_t(eax) >= 0) {
                edx = s + 0xF0;
                Push(c, edx);
                Push(c, eax);
                Push(c, esi);
                CallAt(c, kGetWorldTagMatrix, 0x00264641);
                LoadSS(c, 0, R32(s + 0x120));
                W32(s + 0x40, x[0].u[0]);
                LoadSS(c, 0, R32(s + 0x124));
                W32(s + 0x44, x[0].u[0]);
                LoadSS(c, 0, R32(s + 0x128));
                c.esp += 0xC;
                W32(s + 0x48, x[0].u[0]);
            }
        }

        // a trigger_use with a cone (+0x90 below 1, its yaw +0x94) the player must face
        eax = R32(esi + 0x260);
        if (eax == R32(kConstTriggerUse)) {
            LoadSS(c, 0, R32(kOne));
            if (x[0].f[0] > F(esi + 0x90)) {
                // the view's forward flat (s+0x24)
                LoadSS(c, 2, R32(s + 0x58));
                LoadSS(c, 1, R32(s + 0x54));
                x[0] = X86Xmm{};
                x[3] = x[2];
                x[3].f[0] = x[3].f[0] * x[2].f[0];
                W32(s + 0x28, x[2].u[0]);
                x[2] = x[1];
                W32(s + 0x2C, x[0].u[0]);
                x[0].f[0] = x[0].f[0] * x[0].f[0];
                x[2].f[0] = x[2].f[0] * x[1].f[0];
                x[3].f[0] = x[3].f[0] + x[2].f[0];
                x[3].f[0] = x[3].f[0] + x[0].f[0];
                W32(s + 0x18, x[3].u[0]);
                Fld(c, s + 0x18);
                W32(s + 0x24, x[1].u[0]);
                W32(s + 0xA0, x[0].u[0]);
                CallAt(c, kCrtSqrt, 0x002646EB);
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                Fstp(c, s + 0x18);
                Fld(c, kZero);
                Fld(c, s + 0x18);
                Lahf(c, St(c, 0), St(c, 1));
                x87_pop(c);
                x87_pop(c);
                if (AhParityEven(c)) {
                    LoadSS(c, 0, R32(kOne));
                    x[0].f[0] = x[0].f[0] / F(s + 0x18);
                    x[1] = x[0];
                    x[1].f[0] = x[1].f[0] * F(s + 0x54);
                    W32(s + 0x24, x[1].u[0]);
                    x[1] = x[0];
                    x[1].f[0] = x[1].f[0] * F(s + 0x58);
                    x[0].f[0] = x[0].f[0] * F(kZero);
                    W32(s + 0x28, x[1].u[0]);
                    W32(s + 0x2C, x[0].u[0]);
                }
                // the trigger's direction (s+0x70)
                LoadSS(c, 0, R32(esi + 0x94));
                x[0].f[0] = x[0].f[0] * F(kDegToRad);
                Push(c, ecx);
                ecx = s + 0x9C;
                eax = s + 0x98;
                W32(c.esp, x[0].u[0]);
                CallAt(c, kSinCos, 0x0026476E);
                x[0] = X86Xmm{};
                x[0].f[0] = x[0].f[0] * F(kDegToRad);
                ecx = s + 0xA8;
                eax = s + 0xA4;
                W32(c.esp, x[0].u[0]);
                CallAt(c, kSinCos, 0x00264791);
                LoadSS(c, 0, R32(s + 0xA8));
                x[2] = X86Xmm{};
                x[1] = x[0];
                x[0].f[0] = x[0].f[0] * F(s + 0x98);
                x[1].f[0] = x[1].f[0] * F(s + 0x9C);
                x[3] = x[0];
                x[0] = x[2];
                x[0].f[0] = x[0].f[0] - F(s + 0xA4);
                W32(s + 0x78, x[0].u[0]);
                x[0].f[0] = x[0].f[0] * F(s + 0x2C);
                W32(s + 0x70, x[1].u[0]);
                x[1].f[0] = x[1].f[0] * F(s + 0x24);
                W32(s + 0x74, x[3].u[0]);
                x[3].f[0] = x[3].f[0] * F(s + 0x28);
                x[0].f[0] = x[0].f[0] + x[3].f[0];
                x[0].f[0] = x[0].f[0] + x[1].f[0];
                x[1] = x[2];
                c.esp += 4;
                x[1].f[0] = x[1].f[0] - x[0].f[0];
                if (!(x[1].f[0] > F(esi + 0x90))) goto passed_over;
                // again with the flat delta of s+0x30 (the first walk's last one)
                Fld(c, s + 0x34);
                LoadSS(c, 0, R32(s + 0x30));
                St(c, 0) = x87_prec(c, St(c, 0) * double(F(s + 0x34)));
                W32(s + 0x24, x[0].u[0]);
                Fld(c, s + 0x30);
                LoadSS(c, 0, R32(s + 0x34));
                St(c, 0) = x87_prec(c, St(c, 0) * double(F(s + 0x30)));
                W32(s + 0x28, x[0].u[0]);
                W32(s + 0x2C, x[2].u[0]);
                St(c, 1) = x87_prec(c, St(c, 1) + St(c, 0));
                x87_pop(c);
                St(c, 0) = x87_prec(c, St(c, 0) + double(F(s + 0xA0)));
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                CallAt(c, kCrtSqrt, 0x00264848);
                Fstp(c, s + 0x0C);
                Fld(c, s + 0x0C);
                Fstp(c, s + 0x0C);
                Fld(c, kZero);
                Fld(c, s + 0x0C);
                Lahf(c, St(c, 0), St(c, 1));
                x87_pop(c);
                x87_pop(c);
                if (AhParityEven(c)) {
                    LoadSS(c, 0, R32(kOne));
                    x[0].f[0] = x[0].f[0] / F(s + 0x0C);
                    LoadSS(c, 2, R32(s + 0x30));
                    LoadSS(c, 3, R32(s + 0x34));
                    x[2].f[0] = x[2].f[0] * x[0].f[0];
                    x[3].f[0] = x[3].f[0] * x[0].f[0];
                    x[0].f[0] = x[0].f[0] * F(kZero);
                } else {
                    LoadSS(c, 3, R32(s + 0x28));
                    LoadSS(c, 2, R32(s + 0x24));
                    LoadSS(c, 0, R32(s + 0x2C));
                }
                LoadSS(c, 1, R32(s + 0x78));
                x[1].f[0] = x[1].f[0] * x[0].f[0];
                LoadSS(c, 0, R32(s + 0x74));
                x[0].f[0] = x[0].f[0] * x[3].f[0];
                x[1].f[0] = x[1].f[0] + x[0].f[0];
                LoadSS(c, 0, R32(s + 0x70));
                x[0].f[0] = x[0].f[0] * x[2].f[0];
                x[1].f[0] = x[1].f[0] + x[0].f[0];
                x[0] = X86Xmm{};
                x[0].f[0] = x[0].f[0] - x[1].f[0];
                LoadSS(c, 1, R32(esi + 0x90));
                if (x[1].f[0] > x[0].f[0]) {
                passed_over:
                    LoadSS(c, 0, R32(edi));
                    x[0].f[0] = x[0].f[0] + F(kPenalty);
                    W32(edi, x[0].u[0]);
                    goto next2;
                }
            }
        }

        // a "second_88" is usable as it is
        SetLow8(ecx, R8(kHashBits));
        eax = 2;
        if ((uint8_t(eax) & uint8_t(ecx)) == 0) {
            W32(kHashBits, R32(kHashBits) | eax);
            ecx = 0;
            edx = 0x0083B390;
            SetLow8(eax, 0x73);
            HashName(eax, ecx, edi, edx);
            W32(kSecondHash, ecx);
        }
        edx = R32(kSecondHash);
        if (R32(esi + 0x268) == edx) goto done;

        // so is one whose point is within 15 units of the player's origin in x and y
        LoadSS(c, 1, R32(0x0083EF10));  // 15
        x[0] = X86Xmm{};
        ecx = R32(ebp + 8);
        LoadPS(x[3], kZero4);
        W32(s + 0xB8, x[0].u[0]);
        eax = ecx + 0x140;
        ecx = R32(ecx + 0x23C);
        W32(s + 0xBC, x[1].u[0]);
        W32(s + 0xB4, x[1].u[0]);
        W32(s + 0xB0, x[1].u[0]);
        LoadPS(x[0], s + 0xB0);
        x[2] = x[0];
        LoadPS(x[0], eax);
        edx = R32(eax);
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[2].f[i];
        LoadSS(c, 2, R32(ecx + 0xAC));
        ecx = R32(eax + 4);
        W32(s + 0xD0, edx);
        edx = R32(eax + 8);
        eax = R32(eax + 0xC);
        W32(s + 0xEC, x[1].u[0]);
        W32(s + 0xE4, x[1].u[0]);
        W32(s + 0xE0, x[1].u[0]);
        W32(s + 0xE8, x[2].u[0]);
        LoadPS(x[2], s + 0xE0);
        W32(s + 0xD4, ecx);
        W32(s + 0xD8, edx);
        W32(s + 0xDC, eax);
        LoadPS(x[1], s + 0xD0);
        for (int i = 0; i < 4; i++) x[1].f[i] = x[1].f[i] + x[2].f[i];
        LoadPS(x[2], s + 0x40);
        x[4] = x[2];
        for (int i = 0; i < 4; i++) x[0].f[i] = x[0].f[i] - x[2].f[i];
        for (int i = 0; i < 4; i++) x[4].f[i] = x[4].f[i] - x[1].f[i];
        for (int i = 0; i < 4; i++) x[0].f[i] = sse_max(x[0].f[i], x[4].f[i]);
        for (int i = 0; i < 4; i++) x[0].u[i] = sse_cmp(x[0].f[i], x[3].f[i], 1);
        ecx = (x[0].u[0] >> 31) | (x[0].u[1] >> 31) << 1 | (x[0].u[2] >> 31) << 2 | (x[0].u[3] >> 31) << 3;
        ecx = ecx & 3;
        if (uint8_t(ecx) == 3) goto done;

        // else a trace from the eye (s+0xc0) to the point, a point's size (s+0x60, s+0x80), the player passed
        edx = R32(kZeroVec + 8);
        eax = R32(kZeroVec);
        ecx = R32(kZeroVec + 4);
        edi = R32(kZeroVec + 0xC);
        for (int i = 0; i < 5; i++) Push(c, 0);
        W32(s + 0x88, edx);
        W32(s + 0x68, edx);
        edx = R32(s + 0xAC);
        W32(s + 0x80, eax);
        W32(s + 0x60, eax);
        eax = R32(edx + 0x7C);  // his client number
        Push(c, 0x00200011);
        Push(c, eax);
        eax = s + 0x40;
        Push(c, eax);
        W32(s + 0x84, ecx);
        W32(s + 0x64, ecx);
        ecx = s + 0x80;
        Push(c, ecx);
        edx = s + 0x60;
        Push(c, edx);
        eax = s + 0x130;
        Push(c, eax);
        ebx = s + 0xC0;
        W32(s + 0x8C, edi);
        W32(s + 0x6C, edi);
        CallAt(c, kSvTrace, 0x00264AB8);
        ecx = R32(s + 0x160);  // the entity hit
        eax = ecx & 0xFFF;
        c.esp += 0x2C;
        edx = 0;
        if (int32_t(eax) < 0x540) {
            edi = R32(kEntHandles + 4 + eax * 8);
            ecx = ecx >> 12;
            if (ecx == edi) edx = R32(kEntHandles + eax * 8);
        }
        LoadSS(c, 0, R32(kOne));
        if (!(x[0].f[0] > F(s + 0x150))) goto done;  // clear
        if (edx == esi) goto done;  // stopped on the entity
        eax = R32(s + 0x14);
        LoadSS(c, 0, R32(eax));
        x[0].f[0] = x[0].f[0] + F(kPenalty);
        W32(eax, x[0].u[0]);
        edi = eax;

    next2:
        eax = R32(s + 0x10);
        ecx = R32(s + 0x1C);
        eax = eax + 1;
        W32(s + 0x10, eax);
        eax = R32(s + 0x20);
        eax = eax + 1;
        edi = edi + 8;
        W32(s + 0x20, eax);
        W32(s + 0x14, edi);
        if (int32_t(eax) >= int32_t(ecx)) break;
    }

done:
    esi = R32(s + 0x1C);
    ecx = R32(ebp + 0xC);
    Push(c, kCompareUse);
    Push(c, 8);
    Push(c, esi);
    Push(c, ecx);
    CallAt(c, kQsort, 0x00264B4D);
    ecx = R32(s + 0x10);
    c.esp += 0x10;
    edi = Pop(c);
    eax = esi;
    esi = Pop(c);
    eax = eax - ecx;
    ebx = Pop(c);
    c.esp = ebp;
    ebp = Pop(c);
}

}  // namespace decomp

// the player and the list on the stack
DECOMP_FUNC(00264060) {
    decomp::Player_GetUseList(ctx);
    decomp::ReturnCdecl(ctx);
}
