// game / actor, agent 3 round 16: small functions (0x1FA450, 0x1FA4E0, 0x1FA6B0, 0x1FA790, 0x1FA9A0, 0x1FAA50,
// 0x1FABC0, 0x1FAE70, 0x1FB070, 0x1FB100, 0x1FB150, 0x1FB1A0, 0x1FB260, 0x1FB290, 0x1FB390, 0x1FB3A0, 0x1FB3C0,
// 0x1FB3E0, 0x1FB440, 0x1FB450, 0x1FB4C0, 0x1FB520, 0x1FB540, 0x1FB570, 0x1FB5A0, 0x1FB620, 0x1FB700, 0x1FB710,
// 0x1FB740, 0x1FB750, 0x1FB770, 0x1FB7C0, 0x1FB7D0, 0x1FB850, 0x1FB8A0, 0x1FBD00, 0x1FBD30, 0x1FBD50, 0x1FBDE0,
// 0x1FBE00, 0x1FBE60, 0x1FBE90, 0x1FBEA0, 0x1FBEF0, 0x1FBF70, 0x1FBFE0, 0x1FC000, 0x1FC0B0, 0x1FC100, 0x1FC110,
// 0x1FC120, 0x1FC230, 0x1FC250, 0x1FC280, 0x1FD650, 0x1FD680, 0x1FD6D0, 0x1FD790, 0x1FDE10, 0x1FDE20, 0x1FDF20,
// 0x1FDF60).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r16(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r16(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r16(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r16(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r16(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_SetStanceFromNode (001FA450): (eax the node, ecx the actor) the actor's +0x3B4 set to 1, 2 or 3 from the node's
// kind (+4 0, 1 or 2); other kinds leave it
void Actor_SetStanceFromNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.eax + 0x4u);  // 001FA450 mov eax, [eax+0x04]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 001FA453 sub eax, 0x00
    if (ua != ub) {  // 001FA456 jz 0x001FA474
        c.eax = c.eax - 1u;  // 001FA458 dec eax
        if (c.eax != 0) {  // 001FA459 jz 0x001FA469
            c.eax = c.eax - 1u;  // 001FA45B dec eax
            if (c.eax != 0) goto loc_001FA47E;  // 001FA45C jnz 0x001FA47E
            W32(c.ecx + 0x3B4u, 0x3u);  // 001FA45E mov dword ptr [ecx+0x3B4], 0x03
            return Ret(c);  // 001FA468 ret
        }
        W32(c.ecx + 0x3B4u, 0x2u);  // 001FA469 mov dword ptr [ecx+0x3B4], 0x02
        return Ret(c);  // 001FA473 ret
    }
    W32(c.ecx + 0x3B4u, 0x1u);  // 001FA474 mov dword ptr [ecx+0x3B4], 0x01
loc_001FA47E:
    return Ret(c);  // 001FA47E ret
}

// Actor_NoOp_1FA4E0 (001FA4E0): an empty function (ret)
void Actor_NoOp_1FA4E0(X86Context& c) {
    return Ret(c);  // 001FA4E0 ret
}

// Actor_ClearSentientSlotTime (001FA6B0): (esi the actor) the sentient slot of the actor's target (+4 +0x3C, an index
// into the 0x30-byte table at 0x985378) given the time 0x7FFFFFFF at +0x86C
void Actor_ClearSentientSlotTime(X86Context& c) {
    c.eax = R32(c.esi + 0x4u);  // 001FA6B0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 001FA6B3 mov ecx, [eax+0x3C]
    c.ecx = c.ecx - R32(0x985378u);  // 001FA6B6 sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 001FA6BC mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 001FA6C1 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 001FA6C3 sar edx, 0x04
    c.eax = c.edx;  // 001FA6C6 mov eax, edx
    c.eax = c.eax >> 31u;  // 001FA6C8 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 001FA6CB add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 001FA6CD lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 001FA6D0 shl ecx, 0x04
    W32(c.ecx + c.esi * 1 + 0x86Cu, 0x7FFFFFFFu);  // 001FA6D3 mov dword ptr [ecx+esi*1+0x86C], 0x7FFFFFFF
    return Ret(c);  // 001FA6DE ret
}

// Actor_HasPendingPathSlot (001FA790): (eax the actor) 1 when one of its sixteen 0x18-byte slots from +0x12A8 is in
// use, else 0
void Actor_HasPendingPathSlot(X86Context& c) {
    c.ecx = 0u;  // 001FA790 xor ecx, ecx
    c.eax = c.eax + 0x12BCu;  // 001FA792 add eax, 0x12BC
loc_001FA797:
    c.edx = R32(c.eax - 0x14u);  // 001FA797 mov edx, [eax-0x14]
    if (c.edx != 0) {  // 001FA79C jz 0x001FA7A3
        if (R32(c.eax) != 0x0u) goto loc_001FA7AF;  // 001FA7A1 jnz 0x001FA7AF
    }
    c.ecx = c.ecx + 1u;  // 001FA7A3 inc ecx
    c.eax = c.eax + 0x18u;  // 001FA7A4 add eax, 0x18
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_001FA797;  // 001FA7AA jl 0x001FA797
    c.eax = 0u;  // 001FA7AC xor eax, eax
    return Ret(c);  // 001FA7AE ret
loc_001FA7AF:
    c.eax = 0x1u;  // 001FA7AF mov eax, 0x01
    return Ret(c);  // 001FA7B4 ret
}

// Actor_PointInSightCone (001FA9A0): (eax the eye, edx the direction, the point and the range squared; ret 8) 1 when
// the point is within the range and in front of the eye within the cone, else 0
void Actor_PointInSightCone(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 001FA9A0 mov ecx, [esp+0x04]
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 001FA9A4 movss xmm3, dword ptr [eax+0x04]
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 001FA9A9 movss xmm4, dword ptr [eax+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x4u);  // 001FA9AE subss xmm3, [ecx+0x04]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.ecx + 0x8u);  // 001FA9B3 subss xmm4, [ecx+0x08]
    LoadSS(c, 2, R32(c.eax));  // 001FA9B8 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 001FA9BC subss xmm2, [ecx]
    c.xmm[5] = X86Xmm{};  // 001FA9C0 xorps xmm5, xmm5
    c.xmm[0] = c.xmm[4];  // 001FA9C3 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 001FA9C6 mulss xmm0, xmm4
    c.xmm[1] = c.xmm[3];  // 001FA9CA movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 001FA9CD mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FA9D1 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 001FA9D5 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 001FA9D8 mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FA9DC addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 001FA9E0 movss xmm1, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf_a3_r16(c.xmm[1].f[0], c.xmm[5].f[0]));  // 001FA9E9 lahf
    if (EvenParity_a3_r16(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001FA9ED jnp 0x001FA9FD
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_001FAA41;  // 001FA9F2 jnbe 0x001FAA41
        if (c.xmm[0].f[0] > F(0x985FD0u)) goto loc_001FAA41;  // 001FA9FB jnbe 0x001FAA41
    }
    SetHigh8(c.eax, LahfOf_a3_r16(c.xmm[6].f[0], c.xmm[5].f[0]));  // 001FAA00 lahf
    if (!EvenParity_a3_r16(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001FAA46;  // 001FAA04 jnp 0x001FAA46
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 001FAA06 movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 001FAA0B mulss xmm1, xmm4
    LoadSS(c, 4, R32(c.edx + 0x4u));  // 001FAA0F movss xmm4, dword ptr [edx+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 001FAA14 mulss xmm4, xmm3
    LoadSS(c, 3, R32(c.edx));  // 001FAA18 movss xmm3, dword ptr [edx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 001FAA1C addss xmm1, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FAA20 mulss xmm3, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 001FAA24 addss xmm1, xmm3
    if (c.xmm[5].f[0] > c.xmm[1].f[0]) goto loc_001FAA41;  // 001FAA2B jnbe 0x001FAA41
    c.xmm[2] = c.xmm[1];  // 001FAA2D movaps xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 001FAA30 mulss xmm0, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FAA34 mulss xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 001FAA38 mulss xmm0, xmm6
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_001FAA46;  // 001FAA3F jbe 0x001FAA46
loc_001FAA41:
    c.eax = 0u;  // 001FAA41 xor eax, eax
    return Ret(c, 0x8);  // 001FAA43 ret 0x08
loc_001FAA46:
    c.eax = 0x1u;  // 001FAA46 mov eax, 0x01
    return Ret(c, 0x8);  // 001FAA4B ret 0x08
}

// Actor_PointInTriangle2D (001FAA50): (eax, edx, the third corner; esi the point; ret 4) 1 when the point is on the
// inner side of all three edges of the triangle in x/y, else 0
void Actor_PointInTriangle2D(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 001FAA50 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 001FAA54 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x4u);  // 001FAA59 subss xmm0, [edx+0x04]
    LoadSS(c, 1, R32(c.edx));  // 001FAA5E movss xmm1, dword ptr [edx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax);  // 001FAA62 subss xmm1, [eax]
    LoadSS(c, 3, R32(c.ecx));  // 001FAA66 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax);  // 001FAA6A subss xmm3, [eax]
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 001FAA6E movss xmm2, dword ptr [ecx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x4u);  // 001FAA73 subss xmm2, [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FAA78 mulss xmm2, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 001FAA7C mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FAA80 addss xmm3, xmm2
    LoadSS(c, 2, R32(c.esi));  // 001FAA84 movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);  // 001FAA88 subss xmm2, [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FAA8C mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 001FAA90 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);  // 001FAA95 subss xmm0, [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FAA9A mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FAA9E addss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FAAA2 mulss xmm3, xmm2
    c.xmm[2] = X86Xmm{};  // 001FAAA6 xorps xmm2, xmm2
    if (!(c.xmm[3].f[0] >= c.xmm[2].f[0])) {  // 001FAAAC jnb 0x001FAB05
        LoadSS(c, 0, R32(c.esi));  // 001FAAAE movss xmm0, dword ptr [esi]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 001FAAB2 subss xmm0, [ecx]
        LoadSS(c, 1, R32(c.ecx + 0x4u));  // 001FAAB6 movss xmm1, dword ptr [ecx+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 001FAABB subss xmm1, [esi+0x04]
        LoadSS(c, 3, R32(c.eax));  // 001FAAC0 movss xmm3, dword ptr [eax]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx);  // 001FAAC4 subss xmm3, [ecx]
        LoadSS(c, 4, R32(c.eax + 0x4u));  // 001FAAC8 movss xmm4, dword ptr [eax+0x04]
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.ecx + 0x4u);  // 001FAACD subss xmm4, [ecx+0x04]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 001FAAD2 mulss xmm4, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 001FAAD6 mulss xmm3, xmm1
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 001FAADA addss xmm3, xmm4
        LoadSS(c, 4, R32(c.edx + 0x4u));  // 001FAADE movss xmm4, dword ptr [edx+0x04]
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.ecx + 0x4u);  // 001FAAE3 subss xmm4, [ecx+0x04]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 001FAAE8 mulss xmm4, xmm0
        LoadSS(c, 0, R32(c.edx));  // 001FAAEC movss xmm0, dword ptr [edx]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 001FAAF0 subss xmm0, [ecx]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FAAF4 mulss xmm0, xmm1
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 001FAAF8 addss xmm4, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 001FAAFC mulss xmm3, xmm4
        if (!(c.xmm[3].f[0] >= c.xmm[2].f[0])) goto loc_001FAB08;  // 001FAB03 jb 0x001FAB08
    }
    c.eax = 0u;  // 001FAB05 xor eax, eax
    return Ret(c);  // 001FAB07 ret
loc_001FAB08:
    c.eax = 0x1u;  // 001FAB08 mov eax, 0x01
    return Ret(c);  // 001FAB0D ret
}

// Actor_NoOp_1FABC0 (001FABC0): an empty function (ret)
void Actor_NoOp_1FABC0(X86Context& c) {
    return Ret(c);  // 001FABC0 ret
}

// Actor_DecayTurnRate (001FAE70): (ecx the actor) while its +0x3BC flags are set, +0x3B4 scaled by 0x83EB48 plus
// 0x83EB44 and capped at 0x83EB40 (then flag 2 set)
void Actor_DecayTurnRate(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.ecx + 0x3BCu);  // 001FAE70 mov eax, [ecx+0x3BC]
    if (((c.eax & 0xFF) & 0x2u) == 0) goto loc_001FAEAF;  // 001FAE78 jz 0x001FAEAF
    LoadSS(c, 0, R32(c.ecx + 0x3B4u));  // 001FAE7A movss xmm0, dword ptr [ecx+0x3B4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB48u));  // 001FAE82 mulss xmm0, [0x0083EB48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB44u));  // 001FAE8A addss xmm0, [0x0083EB44]
    LoadSS(c, 1, R32(0x83EB40u));  // 001FAE92 movss xmm1, dword ptr [0x0083EB40]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x3B4u, c.xmm[0].u[0]);  // 001FAE9D movss [ecx+0x3B4], xmm0
    if (!(fa > fb)) goto loc_001FAEAF;  // 001FAEA5 jbe 0x001FAEAF
    W32(c.ecx + 0x3B4u, c.xmm[1].u[0]);  // 001FAEA7 movss [ecx+0x3B4], xmm1
loc_001FAEAF:
    c.eax = c.eax | 0x2u;  // 001FAEAF or eax, 0x02
    W32(c.ecx + 0x3BCu, c.eax);  // 001FAEB2 mov [ecx+0x3BC], eax
    return Ret(c);  // 001FAEB8 ret
}

// Actor_CopyPath (001FB070): (eax the source, edx the destination) a path copied: its points (count at +0x382, 0x1C
// bytes each) and the 0x5C-byte header at +0x380
void Actor_CopyPath(X86Context& c) {
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x382u)))));  // 001FB070 movsx ecx, word ptr [eax+0x382]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 001FB077 imul ecx, ecx, 0x1C
    Push(c, c.ebx);  // 001FB07A push ebx
    Push(c, c.esi);  // 001FB07B push esi
    c.ebx = c.ecx;  // 001FB07C mov ebx, ecx
    Push(c, c.edi);  // 001FB07E push edi
    c.ecx = c.ecx >> 2u;  // 001FB07F shr ecx, 0x02
    c.esi = c.eax;  // 001FB082 mov esi, eax
    c.edi = c.edx;  // 001FB084 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 001FB086 rep movsd
    c.ecx = c.ebx;  // 001FB088 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001FB08A and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 001FB08D rep movsb
    c.esi = c.eax + 0x380u;  // 001FB08F lea esi, [eax+0x380]
    c.edi = c.edx + 0x380u;  // 001FB095 lea edi, [edx+0x380]
    c.ecx = 0x17u;  // 001FB09B mov ecx, 0x17
    x86_rep_movs(c, kernel::g_base, 4);  // 001FB0A0 rep movsd
    c.edi = Pop(c);  // 001FB0A2 pop edi
    c.esi = Pop(c);  // 001FB0A3 pop esi
    c.ebx = Pop(c);  // 001FB0A4 pop ebx
    return Ret(c);  // 001FB0A5 ret
}

// Actor_GetSuppressionDecayed (001FB100): (ecx the actor) +0x20C less the time since +0x21C (against 0x98540C) times
// +0x224, clamped to 0..0x83EB60
void Actor_GetSuppressionDecayed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x21Cu);  // 001FB100 mov eax, [ecx+0x21C]
    ua = c.eax; ub = R32(0x98540Cu);
    c.eax = c.eax - R32(0x98540Cu);  // 001FB106 sub eax, [0x0098540C]
    if (int32_t(ua - ub) < 0) {  // 001FB10C jns 0x001FB110
        c.eax = 0u;  // 001FB10E xor eax, eax
    }
    LoadSS(c, 0, R32(c.ecx + 0x20Cu));  // 001FB110 movss xmm0, dword ptr [ecx+0x20C]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001FB118 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x224u));  // 001FB11C mulss xmm1, [ecx+0x224]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001FB124 subss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 001FB128 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 001FB12E jnbe 0x001FB13D
        LoadSS(c, 1, R32(0x83EB60u));  // 001FB130 movss xmm1, dword ptr [0x0083EB60]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_001FB140;  // 001FB13B jbe 0x001FB140
    }
    c.xmm[0] = c.xmm[1];  // 001FB13D movaps xmm0, xmm1
loc_001FB140:
    return Ret(c);  // 001FB140 ret
}

// Actor_GetAlertDecayed (001FB150): (ecx the actor) +0x208 less the time since +0x21C times +0x220, clamped to
// 0..0x83EB60
void Actor_GetAlertDecayed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x21Cu);  // 001FB150 mov eax, [ecx+0x21C]
    ua = c.eax; ub = R32(0x98540Cu);
    c.eax = c.eax - R32(0x98540Cu);  // 001FB156 sub eax, [0x0098540C]
    if (int32_t(ua - ub) < 0) {  // 001FB15C jns 0x001FB160
        c.eax = 0u;  // 001FB15E xor eax, eax
    }
    LoadSS(c, 0, R32(c.ecx + 0x208u));  // 001FB160 movss xmm0, dword ptr [ecx+0x208]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001FB168 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x220u));  // 001FB16C mulss xmm1, [ecx+0x220]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001FB174 subss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 001FB178 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 001FB17E jnbe 0x001FB18D
        LoadSS(c, 1, R32(0x83EB60u));  // 001FB180 movss xmm1, dword ptr [0x0083EB60]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_001FB190;  // 001FB18B jbe 0x001FB190
    }
    c.xmm[0] = c.xmm[1];  // 001FB18D movaps xmm0, xmm1
loc_001FB190:
    return Ret(c);  // 001FB190 ret
}

// Actor_SetLookAtPoint (001FB1A0): (eax the actor, ecx the point, xmm1 the blend time) the look-at point (+0x1EC) set,
// its time (+0x200) clamped to 0x83EB5C, the look-at on (+0x1E8 1)
void Actor_SetLookAtPoint(X86Context& c) {
    float fa = 0, fb = 0;
    c.edx = R32(c.ecx);  // 001FB1A0 mov edx, [ecx]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 001FB1A2 movss xmm0, dword ptr [0x0083EB5C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x1ECu, c.edx);  // 001FB1AD mov [eax+0x1EC], edx
    c.edx = R32(c.ecx + 0x4u);  // 001FB1B3 mov edx, [ecx+0x04]
    W32(c.eax + 0x1F0u, c.edx);  // 001FB1B6 mov [eax+0x1F0], edx
    c.ecx = R32(c.ecx + 0x8u);  // 001FB1BC mov ecx, [ecx+0x08]
    W32(c.eax + 0x1F4u, c.ecx);  // 001FB1BF mov [eax+0x1F4], ecx
    if (fa > fb) {  // 001FB1C5 jbe 0x001FB1CF
        W32(c.eax + 0x200u, c.xmm[1].u[0]);  // 001FB1C7 movss [eax+0x200], xmm1
    }
    fa = c.xmm[0].f[0]; fb = F(c.eax + 0x200u);
    W32(c.eax + 0x1E8u, 0x1u);  // 001FB1D6 mov dword ptr [eax+0x1E8], 0x01
    if (fa > fb) {  // 001FB1E0 jbe 0x001FB1EA
        W32(c.eax + 0x200u, c.xmm[0].u[0]);  // 001FB1E2 movss [eax+0x200], xmm0
    }
    return Ret(c);  // 001FB1EA ret
}

// Actor_NoOp_1FB260 (001FB260): an empty function (ret)
void Actor_NoOp_1FB260(X86Context& c) {
    return Ret(c);  // 001FB260 ret
}

// Actor_ComparePlayerDistance (001FB290): (two points) -1, 1 or 0 as the first is nearer than, farther than or as far
// from the player (0x95EE10) as the second
void Actor_ComparePlayerDistance(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001FB290 mov eax, [esp+0x04]
    LoadSS(c, 4, R32(0x95EE14u));  // 001FB294 movss xmm4, dword ptr [0x0095EE14]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 001FB29C movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(0x95EE10u));  // 001FB2A1 movss xmm3, dword ptr [0x0095EE10]
    LoadSS(c, 1, R32(c.eax));  // 001FB2A9 movss xmm1, dword ptr [eax]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001FB2AD movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(0x95EE18u));  // 001FB2B2 movss xmm5, dword ptr [0x0095EE18]
    c.eax = R32(c.esp + 0x8u);  // 001FB2BA mov eax, [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 001FB2BE subss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 001FB2C2 subss xmm2, xmm4
    c.xmm[6] = c.xmm[2];  // 001FB2C6 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 001FB2C9 mulss xmm6, xmm2
    c.xmm[2] = c.xmm[1];  // 001FB2CD movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FB2D0 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 001FB2D4 movss xmm1, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 001FB2D9 subss xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 001FB2DD mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 001FB2E1 addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FB2E5 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 001FB2E9 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 001FB2ED subss xmm2, xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 001FB2F1 movss xmm3, dword ptr [eax+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 001FB2F6 subss xmm3, xmm4
    c.xmm[4] = c.xmm[3];  // 001FB2FA movaps xmm4, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 001FB2FD subss xmm1, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 001FB301 mulss xmm4, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 001FB305 mulss xmm1, xmm1
    c.xmm[3] = c.xmm[2];  // 001FB309 movaps xmm3, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 001FB30C addss xmm1, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001FB310 mulss xmm3, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 001FB314 addss xmm1, xmm3
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001FB31B jbe 0x001FB321
        c.eax = c.eax | 0xFFFFFFFFu;  // 001FB31D or eax, 0xFFFFFFFF
        return Ret(c);  // 001FB320 ret
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 001FB324 jbe 0x001FB32C
        c.eax = 0x1u;  // 001FB326 mov eax, 0x01
        return Ret(c);  // 001FB32B ret
    }
    c.eax = 0u;  // 001FB32C xor eax, eax
    return Ret(c);  // 001FB32E ret
}

// Actor_NoOp_1FB390 (001FB390): an empty function (ret)
void Actor_NoOp_1FB390(X86Context& c) {
    return Ret(c);  // 001FB390 ret
}

// Actor_IsSentientAlive (001FB3A0): (eax the sentient) 1 when its entity is set and in use, else 0
void Actor_IsSentientAlive(X86Context& c) {
    c.eax = R32(c.eax);  // 001FB3A0 mov eax, [eax]
    if (c.eax == 0) goto loc_001FB3B8;  // 001FB3A4 jz 0x001FB3B8
    if ((R32(c.eax + 0x2A4u) & 0x10000000u) == 0) goto loc_001FB3B8;  // 001FB3B0 jz 0x001FB3B8
    c.eax = 0x1u;  // 001FB3B2 mov eax, 0x01
    return Ret(c);  // 001FB3B7 ret
loc_001FB3B8:
    c.eax = 0u;  // 001FB3B8 xor eax, eax
    return Ret(c);  // 001FB3BA ret
}

// Actor_IsSentientValid (001FB3C0): (eax the sentient) 1 when its entity is set and in use, else 0 (a second copy)
void Actor_IsSentientValid(X86Context& c) {
    c.eax = R32(c.eax);  // 001FB3C0 mov eax, [eax]
    if (c.eax == 0) goto loc_001FB3D8;  // 001FB3C4 jz 0x001FB3D8
    if ((R32(c.eax + 0x2A4u) & 0x8000000u) == 0) goto loc_001FB3D8;  // 001FB3D0 jz 0x001FB3D8
    c.eax = 0x1u;  // 001FB3D2 mov eax, 0x01
    return Ret(c);  // 001FB3D7 ret
loc_001FB3D8:
    c.eax = 0u;  // 001FB3D8 xor eax, eax
    return Ret(c);  // 001FB3DA ret
}

// Actor_NoOp_1FB3E0 (001FB3E0): an empty function (ret)
void Actor_NoOp_1FB3E0(X86Context& c) {
    return Ret(c);  // 001FB3E0 ret
}

// Actor_GetTeamFlags (001FB440): (eax the team) the word at 0x8FEDB0 + team*8
void Actor_GetTeamFlags(X86Context& c) {
    c.eax = R32(c.eax * 8 + 0x8FEDB0u);  // 001FB440 mov eax, [eax*8+0x8FEDB0]
    return Ret(c);  // 001FB447 ret
}

// Actor_GetTeamScale (001FB450): (eax the team) the float at 0x8FEDB4 + team*8 in xmm0
void Actor_GetTeamScale(X86Context& c) {
    LoadSS(c, 0, R32(c.eax * 8 + 0x8FEDB4u));  // 001FB450 movss xmm0, dword ptr [eax*8+0x8FEDB4]
    return Ret(c);  // 001FB459 ret
}

// Actor_ClearScriptGoals (001FB4C0): the 0x500 bytes at 0x98A570 cleared
void Actor_ClearScriptGoals(X86Context& c) {
    Push(c, c.edi);  // 001FB4C0 push edi
    c.ecx = 0x140u;  // 001FB4C1 mov ecx, 0x140
    c.eax = 0u;  // 001FB4C6 xor eax, eax
    c.edi = 0x98A570u;  // 001FB4C8 mov edi, 0x98A570
    x86_rep_stos(c, kernel::g_base, 4);  // 001FB4CD rep stosd
    c.edi = Pop(c);  // 001FB4CF pop edi
    return Ret(c);  // 001FB4D0 ret
}

// Actor_SetAimFunc_Turret (001FB520): (eax the actor) its aim function (+0x254) 0x987BA8, mode 4 (+0x27C) and the flag
// +0x285 set
void Actor_SetAimFunc_Turret(X86Context& c) {
    W32(c.eax + 0x254u, 0x987BA8u);  // 001FB520 mov dword ptr [eax+0x254], 0x987BA8
    W32(c.eax + 0x27Cu, 0x4u);  // 001FB52A mov dword ptr [eax+0x27C], 0x04
    W8(c.eax + 0x285u, uint8_t(0x1u));  // 001FB534 mov byte ptr [eax+0x285], 0x01
    return Ret(c);  // 001FB53B ret
}

// Actor_SetAimFunc (001FB540): (eax the actor, ecx the function; the mode and flag; ret 8) the aim function set, the
// mode unless locked (+0x280)
void Actor_SetAimFunc(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x8u)));  // 001FB540 mov dl, byte ptr [esp+0x08]
    W32(c.eax + 0x254u, c.ecx);  // 001FB544 mov [eax+0x254], ecx
    c.ecx = R32(c.eax + 0x280u);  // 001FB54A mov ecx, [eax+0x280]
    ua = c.ecx;
    W8(c.eax + 0x285u, uint8_t((c.edx & 0xFF)));  // 001FB552 mov byte ptr [eax+0x285], dl
    if (ua == 0) {  // 001FB558 jnz 0x001FB55E
        c.ecx = R32(c.esp + 0x4u);  // 001FB55A mov ecx, [esp+0x04]
    }
    W32(c.eax + 0x27Cu, c.ecx);  // 001FB55E mov [eax+0x27C], ecx
    return Ret(c, 0x8);  // 001FB564 ret 0x08
}

// Actor_SetAimFunc_Default (001FB570): (eax the actor) the aim function 0x987B48, flag clear, the mode from +0x280 or 4
void Actor_SetAimFunc_Default(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x280u);  // 001FB570 mov ecx, [eax+0x280]
    c.edx = 0u;  // 001FB576 xor edx, edx
    ua = c.ecx; ub = c.edx;
    W32(c.eax + 0x254u, 0x987B48u);  // 001FB57A mov dword ptr [eax+0x254], 0x987B48
    W8(c.eax + 0x285u, uint8_t((c.edx & 0xFF)));  // 001FB584 mov byte ptr [eax+0x285], dl
    if (ua != ub) {  // 001FB58A jz 0x001FB593
        W32(c.eax + 0x27Cu, c.ecx);  // 001FB58C mov [eax+0x27C], ecx
        return Ret(c);  // 001FB592 ret
    }
    W32(c.eax + 0x27Cu, 0x4u);  // 001FB593 mov dword ptr [eax+0x27C], 0x04
    return Ret(c);  // 001FB59D ret
}

// Actor_SetAimFunc_Script (001FB5A0): (eax the actor) the aim function 0x987B78, mode 4, flag clear
void Actor_SetAimFunc_Script(X86Context& c) {
    W32(c.eax + 0x254u, 0x987B78u);  // 001FB5A0 mov dword ptr [eax+0x254], 0x987B78
    W32(c.eax + 0x27Cu, 0x4u);  // 001FB5AA mov dword ptr [eax+0x27C], 0x04
    W8(c.eax + 0x285u, uint8_t(0x0u));  // 001FB5B4 mov byte ptr [eax+0x285], 0x00
    return Ret(c);  // 001FB5BB ret
}

// Actor_SetAimFunc_Idle (001FB620): (eax the actor) the aim function 0x987A98, mode 4, flag clear
void Actor_SetAimFunc_Idle(X86Context& c) {
    W32(c.eax + 0x254u, 0x987A98u);  // 001FB620 mov dword ptr [eax+0x254], 0x987A98
    W32(c.eax + 0x27Cu, 0x4u);  // 001FB62A mov dword ptr [eax+0x27C], 0x04
    W8(c.eax + 0x285u, uint8_t(0x0u));  // 001FB634 mov byte ptr [eax+0x285], 0x00
    return Ret(c);  // 001FB63B ret
}

// Actor_SetAimDirty (001FB700): (eax the actor) +0x26C set to 1
void Actor_SetAimDirty(X86Context& c) {
    W8(c.eax + 0x26Cu, uint8_t(0x1u));  // 001FB700 mov byte ptr [eax+0x26C], 0x01
    return Ret(c);  // 001FB707 ret
}

// Actor_RestoreAimFunc (001FB710): (eax the actor) the aim function, mode and flag restored from their saved copies
// (+0x250, +0x278, +0x284)
void Actor_RestoreAimFunc(X86Context& c) {
    c.ecx = R32(c.eax + 0x250u);  // 001FB710 mov ecx, [eax+0x250]
    c.edx = R32(c.eax + 0x278u);  // 001FB716 mov edx, [eax+0x278]
    W32(c.eax + 0x254u, c.ecx);  // 001FB71C mov [eax+0x254], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x284u)));  // 001FB722 mov cl, byte ptr [eax+0x284]
    W32(c.eax + 0x27Cu, c.edx);  // 001FB728 mov [eax+0x27C], edx
    W8(c.eax + 0x285u, uint8_t((c.ecx & 0xFF)));  // 001FB72E mov byte ptr [eax+0x285], cl
    return Ret(c);  // 001FB734 ret
}

// Actor_NoOp_1FB740 (001FB740): an empty function (ret)
void Actor_NoOp_1FB740(X86Context& c) {
    return Ret(c);  // 001FB740 ret
}

// Actor_ResetGoalPos (001FB750): (eax the goal) its position (+0) set from +0x30
void Actor_ResetGoalPos(X86Context& c) {
    c.ecx = R32(c.eax + 0x30u);  // 001FB750 mov ecx, [eax+0x30]
    c.edx = R32(c.eax + 0x34u);  // 001FB753 mov edx, [eax+0x34]
    W32(c.eax, c.ecx);  // 001FB756 mov [eax], ecx
    c.ecx = R32(c.eax + 0x38u);  // 001FB758 mov ecx, [eax+0x38]
    W32(c.eax + 0x4u, c.edx);  // 001FB75B mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 001FB75E mov [eax+0x08], ecx
    return Ret(c);  // 001FB761 ret
}

// Actor_GetGrenadeFraction (001FB770): (eax the actor, xmm1 the value) 1 below +0x800, 0 past +0x804, else 1 less the
// fraction between them
void Actor_GetGrenadeFraction(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x800u));  // 001FB770 movss xmm0, dword ptr [eax+0x800]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 001FB77B jbe 0x001FB786
        LoadSS(c, 0, R32(0x83EB20u));  // 001FB77D movss xmm0, dword ptr [0x0083EB20]
        return Ret(c);  // 001FB785 ret
    }
    if (c.xmm[1].f[0] > F(c.eax + 0x804u)) {  // 001FB78D jbe 0x001FB793
        c.xmm[0] = X86Xmm{};  // 001FB78F xorps xmm0, xmm0
        return Ret(c);  // 001FB792 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x804u));  // 001FB793 movss xmm0, dword ptr [eax+0x804]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x800u);  // 001FB79B subss xmm0, [eax+0x800]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x800u);  // 001FB7A3 subss xmm1, [eax+0x800]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 001FB7AB divss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001FB7AF movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001FB7B7 subss xmm0, xmm1
    return Ret(c);  // 001FB7BB ret
}

// Actor_NoOp_1FB7C0 (001FB7C0): an empty function (ret)
void Actor_NoOp_1FB7C0(X86Context& c) {
    return Ret(c);  // 001FB7C0 ret
}

// Actor_GetEntity (001FB850): (eax the actor index) the entity of the actor at 0x985384
void Actor_GetEntity(X86Context& c) {
    c.ecx = R32(c.eax * 4 + 0x985384u);  // 001FB850 mov ecx, [eax*4+0x985384]
    c.eax = R32(c.ecx);  // 001FB857 mov eax, [ecx]
    return Ret(c);  // 001FB859 ret
}

// Actor_SetMoveMode (001FB8A0): (ecx the actor, eax the value) +0x12C set
void Actor_SetMoveMode(X86Context& c) {
    W32(c.ecx + 0x12Cu, c.eax);  // 001FB8A0 mov [ecx+0x12C], eax
    return Ret(c);  // 001FB8A6 ret
}

// Actor_StartPathFollow (001FBD00): (eax the path) 0 when it has no points, else its index (+0x7A8) the point count
// plus one and +0x7AC -2, returning 1
void Actor_StartPathFollow(X86Context& c) {
    if (uint32_t(R16(c.eax + 0x740u)) == 0x0u) {  // 001FBD08 jnz 0x001FBD0D
        c.eax = 0u;  // 001FBD0A xor eax, eax
        return Ret(c);  // 001FBD0C ret
    }
    W32(c.eax + 0x7ACu, 0xFFFFFFFEu);  // 001FBD0D mov dword ptr [eax+0x7AC], 0xFFFFFFFE
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x740u)))));  // 001FBD17 movsx ecx, word ptr [eax+0x740]
    c.ecx = c.ecx + 1u;  // 001FBD1E inc ecx
    W32(c.eax + 0x7A8u, c.ecx);  // 001FBD1F mov [eax+0x7A8], ecx
    c.eax = 0x1u;  // 001FBD25 mov eax, 0x01
    return Ret(c);  // 001FBD2A ret
}

// Actor_GetPathGoal (001FBD30): (ecx the path, eax the out) the goal point (+0x750) copied out
void Actor_GetPathGoal(X86Context& c) {
    c.edx = R32(c.ecx + 0x750u);  // 001FBD30 mov edx, [ecx+0x750]
    W32(c.eax, c.edx);  // 001FBD36 mov [eax], edx
    c.edx = R32(c.ecx + 0x754u);  // 001FBD38 mov edx, [ecx+0x754]
    W32(c.eax + 0x4u, c.edx);  // 001FBD3E mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x758u);  // 001FBD41 mov ecx, [ecx+0x758]
    W32(c.eax + 0x8u, c.ecx);  // 001FBD47 mov [eax+0x08], ecx
    return Ret(c);  // 001FBD4A ret
}

// Actor_IsPositive (001FBD50): (eax a number) 1 when it is above 0
void Actor_IsPositive(X86Context& c) {
    c.eax = 0u;  // 001FBD50 xor eax, eax
    SetLow8(c.eax, (int16_t(uint32_t(R16(c.ecx + 0x740u))) > int16_t((c.eax & 0xFFFF))) ? 1u : 0u);  // 001FBD59 setnle al
    return Ret(c);  // 001FBD5C ret
}

// Actor_SetPathRadius (001FBDE0): (eax the path, xmm0 the radius) the radius (+0x79C) and its square (+0x7A0) set
void Actor_SetPathRadius(X86Context& c) {
    c.xmm[1] = c.xmm[0];  // 001FBDE0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FBDE3 mulss xmm1, xmm0
    W32(c.eax + 0x79Cu, c.xmm[0].u[0]);  // 001FBDE7 movss [eax+0x79C], xmm0
    W32(c.eax + 0x7A0u, c.xmm[1].u[0]);  // 001FBDEF movss [eax+0x7A0], xmm1
    return Ret(c);  // 001FBDF7 ret
}

// Actor_IsWithinGoalRadius (001FBE00): (eax the actor, ecx the point; the radius; ret 4) 1 when the point is within the
// goal's radius in x/y and height
void Actor_IsWithinGoalRadius(X86Context& c) {
    c.eax = R32(c.eax + 0x4u);  // 001FBE00 mov eax, [eax+0x04]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 001FBE03 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x14u);  // 001FBE08 subss xmm0, [eax+0x14]
    LoadSS(c, 1, R32(c.ecx));  // 001FBE0D movss xmm1, dword ptr [ecx]
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 001FBE11 movss xmm2, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xCu);  // 001FBE16 subss xmm1, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x10u);  // 001FBE1B subss xmm2, [eax+0x10]
    c.xmm[3] = c.xmm[0];  // 001FBE20 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 001FBE23 mulss xmm3, xmm0
    if (!(c.xmm[3].f[0] > F(0x83EB6Cu))) {  // 001FBE2E jnbe 0x001FBE49
        c.xmm[0] = c.xmm[2];  // 001FBE30 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FBE33 mulss xmm0, xmm2
        c.xmm[2] = c.xmm[1];  // 001FBE37 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FBE3A mulss xmm2, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FBE3E addss xmm0, xmm2
        if (!(c.xmm[0].f[0] > F(c.esp + 0x4u))) goto loc_001FBE4E;  // 001FBE47 jbe 0x001FBE4E
    }
    c.eax = 0u;  // 001FBE49 xor eax, eax
    return Ret(c, 0x4);  // 001FBE4B ret 0x04
loc_001FBE4E:
    c.eax = 0x1u;  // 001FBE4E mov eax, 0x01
    return Ret(c, 0x4);  // 001FBE53 ret 0x04
}

// Actor_CompareNodeY (001FBE60): (two nodes) qsort compare of their +4 floats: -1, 1 or 0
void Actor_CompareNodeY(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001FBE60 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 001FBE64 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 001FBE68 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 001FBE6D subss xmm0, [ecx+0x04]
    c.xmm[1] = X86Xmm{};  // 001FBE72 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001FBE78 jbe 0x001FBE7E
        c.eax = c.eax | 0xFFFFFFFFu;  // 001FBE7A or eax, 0xFFFFFFFF
        return Ret(c);  // 001FBE7D ret
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 001FBE81 jbe 0x001FBE89
        c.eax = 0x1u;  // 001FBE83 mov eax, 0x01
        return Ret(c);  // 001FBE88 ret
    }
    c.eax = 0u;  // 001FBE89 xor eax, eax
    return Ret(c);  // 001FBE8B ret
}

// Actor_NoOp_1FBE90 (001FBE90): an empty function (ret)
void Actor_NoOp_1FBE90(X86Context& c) {
    return Ret(c);  // 001FBE90 ret
}

// Actor_SetUpVector (001FBEA0): (eax the vector) set to (0, 0, 0x830C1C)
void Actor_SetUpVector(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 001FBEA0 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 001FBEA3 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 001FBEA7 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(0x830C1Cu));  // 001FBEAC movss xmm0, dword ptr [0x00830C1C]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FBEB4 movss [eax+0x08], xmm0
    return Ret(c);  // 001FBEB9 ret
}

// Actor_StateDispatch_3C (001FBEF0): (ecx the actor) a tail call through the state table at 0x830C3C (9 words a state)
// by the current state (+0x20 indexes +8)
void Actor_StateDispatch_3C(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001FBEF0 mov eax, [ecx+0x20]
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 001FBEF3 mov eax, [ecx+eax*4+0x08]
    c.edx = c.eax + c.eax * 8;  // 001FBEF7 lea edx, [eax+eax*8]
    return Jump(c, R32(c.edx * 4 + 0x830C3Cu));  // 001FBEFA jmp [edx*4+0x830C3C]
}

// Actor_HasSentientInList (001FBF70): (eax the list, ecx the sentient) 1 when it is among the list's +0xA0 entries from
// +0x38, else 0
void Actor_HasSentientInList(X86Context& c) {
    Push(c, c.esi);  // 001FBF70 push esi
    c.esi = R32(c.eax + 0xA0u);  // 001FBF71 mov esi, [eax+0xA0]
    c.edx = 0u;  // 001FBF77 xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_001FBF99;  // 001FBF7B jle 0x001FBF99
    c.eax = c.eax + 0x38u;  // 001FBF7D add eax, 0x38
loc_001FBF80:
    if (R32(c.eax + 0x4u) == c.edi) {  // 001FBF83 jnz 0x001FBF91
        c.ecx = R32(c.eax);  // 001FBF85 mov ecx, [eax]
        if (c.ecx == 0x1u) goto loc_001FBF9D;  // 001FBF8A jz 0x001FBF9D
        if (c.ecx == 0x2u) goto loc_001FBF9D;  // 001FBF8F jz 0x001FBF9D
    }
    c.edx = c.edx + 1u;  // 001FBF91 inc edx
    c.eax = c.eax + 0x8u;  // 001FBF92 add eax, 0x08
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_001FBF80;  // 001FBF97 jl 0x001FBF80
loc_001FBF99:
    c.eax = 0u;  // 001FBF99 xor eax, eax
    c.esi = Pop(c);  // 001FBF9B pop esi
    return Ret(c);  // 001FBF9C ret
loc_001FBF9D:
    c.eax = 0x1u;  // 001FBF9D mov eax, 0x01
    c.esi = Pop(c);  // 001FBFA2 pop esi
    return Ret(c);  // 001FBFA3 ret
}

// Actor_StateDispatch_30 (001FBFE0): (ecx the actor) a tail call through the state table at 0x830C30 by the current
// state
void Actor_StateDispatch_30(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001FBFE0 mov eax, [ecx+0x20]
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 001FBFE3 mov eax, [ecx+eax*4+0x08]
    c.eax = c.eax + c.eax * 8;  // 001FBFE7 lea eax, [eax+eax*8]
    return Jump(c, R32(c.eax * 4 + 0x830C30u));  // 001FBFEA jmp [eax*4+0x830C30]
}

// Actor_StateDispatch_2C (001FC000): (ecx the actor) a tail call through the state table at 0x830C2C by the current
// state
void Actor_StateDispatch_2C(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001FC000 mov eax, [ecx+0x20]
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 001FC003 mov eax, [ecx+eax*4+0x08]
    c.eax = c.eax + c.eax * 8;  // 001FC007 lea eax, [eax+eax*8]
    return Jump(c, R32(c.eax * 4 + 0x830C2Cu));  // 001FC00A jmp [eax*4+0x830C2C]
}

// Actor_IterEntity (001FC0B0): (eax the iterator) the word it points to
void Actor_IterEntity(X86Context& c) {
    c.eax = R32(c.eax);  // 001FC0B0 mov eax, [eax]
    return Ret(c);  // 001FC0B2 ret
}

// Actor_SetStateIdle (001FC100): (eax the actor) +8 and +0xA4 set to 5
void Actor_SetStateIdle(X86Context& c) {
    c.ecx = 0x5u;  // 001FC100 mov ecx, 0x05
    W32(c.eax + 0x8u, c.ecx);  // 001FC105 mov [eax+0x08], ecx
    W32(c.eax + 0xA4u, c.ecx);  // 001FC108 mov [eax+0xA4], ecx
    return Ret(c);  // 001FC10E ret
}

// Actor_GetAimFunc (001FC110): (eax the actor) its aim function (+0x254)
void Actor_GetAimFunc(X86Context& c) {
    c.eax = R32(c.eax + 0x254u);  // 001FC110 mov eax, [eax+0x254]
    return Ret(c);  // 001FC116 ret
}

// Actor_GetNextIndex (001FC120): (eax the actor) the next actor's index (+0x1382, sign-extended)
void Actor_GetNextIndex(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x1382u)))));  // 001FC120 movsx eax, word ptr [eax+0x1382]
    return Ret(c);  // 001FC127 ret
}

// Actor_CopyState20 (001FC230): (eax the source, ecx the destination) 0x14 bytes copied
void Actor_CopyState20(X86Context& c) {
    c.edx = R32(c.eax);  // 001FC230 mov edx, [eax]
    W32(c.ecx, c.edx);  // 001FC232 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001FC234 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 001FC237 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 001FC23A mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 001FC23D mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 001FC240 mov edx, [eax+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 001FC243 mov [ecx+0x0C], edx
    c.eax = R32(c.eax + 0x10u);  // 001FC246 mov eax, [eax+0x10]
    W32(c.ecx + 0x10u, c.eax);  // 001FC249 mov [ecx+0x10], eax
    return Ret(c);  // 001FC24C ret
}

// Actor_ClearWord (001FC250): (eax) the word it points to cleared
void Actor_ClearWord(X86Context& c) {
    W32(c.eax, 0x0u);  // 001FC250 mov dword ptr [eax], 0x00
    return Ret(c);  // 001FC256 ret
}

// Actor_SetSpeedScale (001FC280): (eax the actor; the scale; ret 4) +0x24 set to the absolute scale, or 0x83EB60 when
// that is larger
void Actor_SetSpeedScale(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));  // 001FC280 fld [esp+0x04]
    LoadSS(c, 0, R32(0x83EB60u));  // 001FC284 movss xmm0, dword ptr [0x0083EB60]
    { ST_a3_r16(c, 0) = std::fabs(ST_a3_r16(c, 0)); }  // 001FC28C fabs
    FstpF_a3_r16(c, c.esp + 0x4u);  // 001FC28E fstp [esp+0x04]
    x87_push(c, double(F(0x83EB60u)));  // 001FC292 fld [0x0083EB60]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001FC298 fld [esp+0x04]
    da = ST_a3_r16(c, 0); db = ST_a3_r16(c, 1); x87_pop(c);  // 001FC29C fcomip st0, st1
    { ST_a3_r16(c, 0) = ST_a3_r16(c, 0); x87_pop(c); }  // 001FC29E fstp st0
    if (!(da > db)) {  // 001FC2A0 jnbe 0x001FC2A8
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 001FC2A2 movss xmm0, dword ptr [esp+0x04]
    }
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 001FC2A8 movss [eax+0x24], xmm0
    return Ret(c, 0x4);  // 001FC2AD ret 0x04
}

// Actor_SetYawShort (001FD650): (ecx the angles, xmm0 the yaw) +0xC set to the yaw rounded to a short angle
void Actor_SetYawShort(X86Context& c) {
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 001FD650 mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001FD658 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 001FD65C and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001FD661 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 001FD665 mulss xmm0, [0x0083EBD4]
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 001FD66D movss [ecx+0x0C], xmm0
    return Ret(c);  // 001FD672 ret
}

// Actor_SetAnglesShort (001FD680): (eax the angles, xmm1 the pitch; the yaw; ret 4) +4 and +8 set to the angles rounded
// to short angles
void Actor_SetAnglesShort(X86Context& c) {
    LoadSS(c, 0, R32(0x83EBD8u));  // 001FD680 movss xmm0, dword ptr [0x0083EBD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001FD688 mulss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 001FD68C cvttss2si ecx, xmm1
    LoadSS(c, 1, R32(0x83EBD4u));  // 001FD690 movss xmm1, dword ptr [0x0083EBD4]
    c.ecx = c.ecx & 0xFFFFu;  // 001FD698 and ecx, 0xFFFF
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 001FD69E cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FD6A2 mulss xmm2, xmm1
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 001FD6A6 movss [eax+0x04], xmm2
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 001FD6AB movss xmm2, dword ptr [esp+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FD6B1 mulss xmm2, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 001FD6B5 cvttss2si edx, xmm2
    c.edx = c.edx & 0xFFFFu;  // 001FD6B9 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001FD6BF cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001FD6C3 mulss xmm0, xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FD6C7 movss [eax+0x08], xmm0
    return Ret(c, 0x4);  // 001FD6CC ret 0x04
}

// Actor_TraceToEyeTail (001FD6D0): (ecx the actor) a tail call of 0x1FCBF0 with the entity's origin (+0x140) and the
// actor's +0x3C0
void Actor_TraceToEyeTail(X86Context& c) {
    c.eax = R32(c.ecx);  // 001FD6D0 mov eax, [ecx]
    c.eax = c.eax + 0x140u;  // 001FD6D2 add eax, 0x140
    c.ecx = c.ecx + 0x3C0u;  // 001FD6D7 add ecx, 0x3C0
    return Jump(c, 0x001FCBF0);  // 001FD6DD jmp 0x001FCBF0
}

// Actor_IsNodeWithinRadius (001FD790): (ecx the node, edx the actor) 1 when the node (+0x44) is within the actor's goal
// radius
void Actor_IsNodeWithinRadius(X86Context& c) {
    c.eax = R32(c.edx + 0x4u);  // 001FD790 mov eax, [edx+0x04]
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 001FD793 movss xmm0, dword ptr [ecx+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x14u);  // 001FD798 subss xmm0, [eax+0x14]
    LoadSS(c, 1, R32(c.ecx + 0x44u));  // 001FD79D movss xmm1, dword ptr [ecx+0x44]
    LoadSS(c, 2, R32(c.ecx + 0x48u));  // 001FD7A2 movss xmm2, dword ptr [ecx+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xCu);  // 001FD7A7 subss xmm1, [eax+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x10u);  // 001FD7AC subss xmm2, [eax+0x10]
    c.xmm[3] = c.xmm[0];  // 001FD7B1 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 001FD7B4 mulss xmm3, xmm0
    if (!(c.xmm[3].f[0] > F(0x83EB6Cu))) {  // 001FD7BF jnbe 0x001FD7D9
        c.xmm[0] = c.xmm[2];  // 001FD7C1 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FD7C4 mulss xmm0, xmm2
        c.xmm[2] = c.xmm[1];  // 001FD7C8 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FD7CB mulss xmm2, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 001FD7CF addss xmm0, xmm2
        if (!(c.xmm[0].f[0] > F(c.eax + 0x1Cu))) goto loc_001FD7DC;  // 001FD7D7 jbe 0x001FD7DC
    }
    c.eax = 0u;  // 001FD7D9 xor eax, eax
    return Ret(c);  // 001FD7DB ret
loc_001FD7DC:
    c.eax = 0x1u;  // 001FD7DC mov eax, 0x01
    return Ret(c);  // 001FD7E1 ret
}

// Actor_DestroyVtbl (001FDE10): (ecx the object) its vtable set to 0x83CE3C, then the base destructor (0x28D7D0)
void Actor_DestroyVtbl(X86Context& c) {
    W32(c.ecx, 0x83CE3Cu);  // 001FDE10 mov dword ptr [ecx], 0x83CE3C
    return Jump(c, 0x0028D7D0);  // 001FDE16 jmp 0x0028D7D0
}

// Actor_ConstructSensor (001FDE20): (edx the object) the vtable 0x838220 set, registered in the list at 0x9719FC (count
// 0x9719F8, at most its size), cleared and given the vtable 0x83CE48; returned
void Actor_ConstructSensor(X86Context& c) {
    W32(c.edx, 0x838220u);  // 001FDE20 mov dword ptr [edx], 0x838220
    c.eax = R32(0x9719F8u);  // 001FDE26 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 001FDE2E jnl 0x001FDE3D
        W32(c.eax * 4 + 0x9719FCu, c.edx);  // 001FDE30 mov [eax*4+0x9719FC], edx
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 001FDE37 inc [0x009719F8]
    }
    Push(c, c.edi);  // 001FDE3D push edi
    c.eax = 0u;  // 001FDE3E xor eax, eax
    c.edi = c.edx + 0x4u;  // 001FDE40 lea edi, [edx+0x04]
    c.ecx = 0x63u;  // 001FDE43 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 001FDE48 rep stosd
    W32(c.edx, 0x83CE48u);  // 001FDE4A mov dword ptr [edx], 0x83CE48
    c.eax = c.edx;  // 001FDE50 mov eax, edx
    c.edi = Pop(c);  // 001FDE52 pop edi
    return Ret(c);  // 001FDE53 ret
}

// Actor_GetAccuracyBase (001FDF20): (eax the sentient) for an AI 0x98A558 less 0x830C1C, else 0x984D08 less the
// player's +0x428
void Actor_GetAccuracyBase(X86Context& c) {
    c.eax = R32(c.eax);  // 001FDF20 mov eax, [eax]
    c.ecx = R32(c.eax + 0x240u);  // 001FDF22 mov ecx, [eax+0x240]
    if (c.ecx != 0) {  // 001FDF2A jz 0x001FDF3D
        LoadSS(c, 0, R32(0x98A558u));  // 001FDF2C movss xmm0, dword ptr [0x0098A558]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x830C1Cu);  // 001FDF34 subss xmm0, [0x00830C1C]
        return Ret(c);  // 001FDF3C ret
    }
    c.ecx = R32(c.eax + 0x23Cu);  // 001FDF3D mov ecx, [eax+0x23C]
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x428u)));  // 001FDF43 cvtsi2ss xmm0, [ecx+0x428]
    LoadSS(c, 1, R32(0x984D08u));  // 001FDF4B movss xmm1, dword ptr [0x00984D08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 001FDF53 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 001FDF57 movaps xmm0, xmm1
    return Ret(c);  // 001FDF5A ret
}

// Actor_GetAimHeightPoint (001FDF60): (ecx the sentient, eax the out) the entity origin with its height blended between
// two levels by AI or player
void Actor_GetAimHeightPoint(X86Context& c) {
    c.edx = R32(c.ecx);  // 001FDF60 mov edx, [ecx]
    c.edx = R32(c.edx + 0x140u);  // 001FDF62 mov edx, [edx+0x140]
    W32(c.eax, c.edx);  // 001FDF68 mov [eax], edx
    c.edx = R32(c.ecx);  // 001FDF6A mov edx, [ecx]
    c.edx = R32(c.edx + 0x144u);  // 001FDF6C mov edx, [edx+0x144]
    W32(c.eax + 0x4u, c.edx);  // 001FDF72 mov [eax+0x04], edx
    c.edx = R32(c.ecx);  // 001FDF75 mov edx, [ecx]
    LoadSS(c, 0, R32(c.edx + 0x148u));  // 001FDF77 movss xmm0, dword ptr [edx+0x148]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001FDF7F movss [eax+0x08], xmm0
    c.ecx = R32(c.ecx);  // 001FDF84 mov ecx, [ecx]
    c.edx = R32(c.ecx + 0x240u);  // 001FDF86 mov edx, [ecx+0x240]
    if (c.edx != 0) {  // 001FDF8E jz 0x001FDFA2
        LoadSS(c, 2, R32(0x98A558u));  // 001FDF90 movss xmm2, dword ptr [0x0098A558]
        LoadSS(c, 1, R32(0x98A568u));  // 001FDF98 movss xmm1, dword ptr [0x0098A568]
        goto loc_001FDFB2;  // 001FDFA0 jmp 0x001FDFB2
    }
    LoadSS(c, 2, R32(0x984D08u));  // 001FDFA2 movss xmm2, dword ptr [0x00984D08]
    LoadSS(c, 1, R32(0x97A8A8u));  // 001FDFAA movss xmm1, dword ptr [0x0097A8A8]
loc_001FDFB2:
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 001FDFB2 subss xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB24u));  // 001FDFB6 mulss xmm2, [0x0083EB24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001FDFBE addss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001FDFC2 addss xmm2, xmm1
    W32(c.eax + 0x8u, c.xmm[2].u[0]);  // 001FDFC6 movss [eax+0x08], xmm2
    return Ret(c);  // 001FDFCB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001FA450) { decomp::Actor_SetStanceFromNode(ctx); }
DECOMP_FUNC(001FA4E0) { decomp::Actor_NoOp_1FA4E0(ctx); }
DECOMP_FUNC(001FA6B0) { decomp::Actor_ClearSentientSlotTime(ctx); }
DECOMP_FUNC(001FA790) { decomp::Actor_HasPendingPathSlot(ctx); }
DECOMP_FUNC(001FA9A0) { decomp::Actor_PointInSightCone(ctx); }
DECOMP_FUNC(001FAA50) { decomp::Actor_PointInTriangle2D(ctx); }
DECOMP_FUNC(001FABC0) { decomp::Actor_NoOp_1FABC0(ctx); }
DECOMP_FUNC(001FAE70) { decomp::Actor_DecayTurnRate(ctx); }
DECOMP_FUNC(001FB070) { decomp::Actor_CopyPath(ctx); }
DECOMP_FUNC(001FB100) { decomp::Actor_GetSuppressionDecayed(ctx); }
DECOMP_FUNC(001FB150) { decomp::Actor_GetAlertDecayed(ctx); }
DECOMP_FUNC(001FB1A0) { decomp::Actor_SetLookAtPoint(ctx); }
DECOMP_FUNC(001FB260) { decomp::Actor_NoOp_1FB260(ctx); }
DECOMP_FUNC(001FB290) { decomp::Actor_ComparePlayerDistance(ctx); }
DECOMP_FUNC(001FB390) { decomp::Actor_NoOp_1FB390(ctx); }
DECOMP_FUNC(001FB3A0) { decomp::Actor_IsSentientAlive(ctx); }
DECOMP_FUNC(001FB3C0) { decomp::Actor_IsSentientValid(ctx); }
DECOMP_FUNC(001FB3E0) { decomp::Actor_NoOp_1FB3E0(ctx); }
DECOMP_FUNC(001FB440) { decomp::Actor_GetTeamFlags(ctx); }
DECOMP_FUNC(001FB450) { decomp::Actor_GetTeamScale(ctx); }
DECOMP_FUNC(001FB4C0) { decomp::Actor_ClearScriptGoals(ctx); }
DECOMP_FUNC(001FB520) { decomp::Actor_SetAimFunc_Turret(ctx); }
DECOMP_FUNC(001FB540) { decomp::Actor_SetAimFunc(ctx); }
DECOMP_FUNC(001FB570) { decomp::Actor_SetAimFunc_Default(ctx); }
DECOMP_FUNC(001FB5A0) { decomp::Actor_SetAimFunc_Script(ctx); }
DECOMP_FUNC(001FB620) { decomp::Actor_SetAimFunc_Idle(ctx); }
DECOMP_FUNC(001FB700) { decomp::Actor_SetAimDirty(ctx); }
DECOMP_FUNC(001FB710) { decomp::Actor_RestoreAimFunc(ctx); }
DECOMP_FUNC(001FB740) { decomp::Actor_NoOp_1FB740(ctx); }
DECOMP_FUNC(001FB750) { decomp::Actor_ResetGoalPos(ctx); }
DECOMP_FUNC(001FB770) { decomp::Actor_GetGrenadeFraction(ctx); }
DECOMP_FUNC(001FB7C0) { decomp::Actor_NoOp_1FB7C0(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Actor_MarkPathNodeUsed (001FB7D0): (ecx the path, eax the index) the node's word +0x10 set to 1 when the index is in
// range
static void Actor_MarkPathNodeUsed(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_001FB7E3;  // 001FB7D2 jl 0x001FB7E3
    if (int32_t(c.eax) >= int32_t(0x5u)) goto loc_001FB7E3;  // 001FB7D7 jnl 0x001FB7E3
    c.eax = c.eax + c.eax * 2;  // 001FB7D9 lea eax, [eax+eax*2]
    W16(c.ecx + c.eax * 8 + 0x10u, uint16_t(0x1u));  // 001FB7DC mov word ptr [ecx+eax*8+0x10], 0x01
loc_001FB7E3:
    return Ret(c);  // 001FB7E3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB7D0) { decomp::exact::Actor_MarkPathNodeUsed(ctx); }
DECOMP_FUNC(001FB850) { decomp::Actor_GetEntity(ctx); }
DECOMP_FUNC(001FB8A0) { decomp::Actor_SetMoveMode(ctx); }
DECOMP_FUNC(001FBD00) { decomp::Actor_StartPathFollow(ctx); }
DECOMP_FUNC(001FBD30) { decomp::Actor_GetPathGoal(ctx); }
DECOMP_FUNC(001FBD50) { decomp::Actor_IsPositive(ctx); }
DECOMP_FUNC(001FBDE0) { decomp::Actor_SetPathRadius(ctx); }
DECOMP_FUNC(001FBE00) { decomp::Actor_IsWithinGoalRadius(ctx); }
DECOMP_FUNC(001FBE60) { decomp::Actor_CompareNodeY(ctx); }
DECOMP_FUNC(001FBE90) { decomp::Actor_NoOp_1FBE90(ctx); }
DECOMP_FUNC(001FBEA0) { decomp::Actor_SetUpVector(ctx); }
DECOMP_FUNC(001FBEF0) { decomp::Actor_StateDispatch_3C(ctx); }
DECOMP_FUNC(001FBF70) { decomp::Actor_HasSentientInList(ctx); }
DECOMP_FUNC(001FBFE0) { decomp::Actor_StateDispatch_30(ctx); }
DECOMP_FUNC(001FC000) { decomp::Actor_StateDispatch_2C(ctx); }
DECOMP_FUNC(001FC0B0) { decomp::Actor_IterEntity(ctx); }
DECOMP_FUNC(001FC100) { decomp::Actor_SetStateIdle(ctx); }
DECOMP_FUNC(001FC110) { decomp::Actor_GetAimFunc(ctx); }
DECOMP_FUNC(001FC120) { decomp::Actor_GetNextIndex(ctx); }
DECOMP_FUNC(001FC230) { decomp::Actor_CopyState20(ctx); }
DECOMP_FUNC(001FC250) { decomp::Actor_ClearWord(ctx); }
DECOMP_FUNC(001FC280) { decomp::Actor_SetSpeedScale(ctx); }
DECOMP_FUNC(001FD650) { decomp::Actor_SetYawShort(ctx); }
DECOMP_FUNC(001FD680) { decomp::Actor_SetAnglesShort(ctx); }
DECOMP_FUNC(001FD6D0) { decomp::Actor_TraceToEyeTail(ctx); }
DECOMP_FUNC(001FD790) { decomp::Actor_IsNodeWithinRadius(ctx); }
DECOMP_FUNC(001FDE10) { decomp::Actor_DestroyVtbl(ctx); }
DECOMP_FUNC(001FDE20) { decomp::Actor_ConstructSensor(ctx); }
DECOMP_FUNC(001FDF20) { decomp::Actor_GetAccuracyBase(ctx); }
DECOMP_FUNC(001FDF60) { decomp::Actor_GetAimHeightPoint(ctx); }
