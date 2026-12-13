// anim / dobj, agent 3 round 19: small functions (0x23B160).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r19(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r19(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// DObj_FindFirstOverZero (0023B160): (the object at [esp+4]) the first of the slots at +0x24 whose float is above zero;
// -1 when none
void DObj_FindFirstOverZero(X86Context& c) {
    c.xmm[1] = X86Xmm{};  // 0023B160 xorps xmm1, xmm1
    Push(c, c.esi);  // 0023B163 push esi
    c.esi = R32(c.esp + 0x8u);  // 0023B164 mov esi, [esp+0x08]
    c.edx = 0u;  // 0023B168 xor edx, edx
    c.esi = c.esi + 0x24u;  // 0023B16A add esi, 0x24
    c.ecx = c.ecx;  // 0023B16D lea ecx, [ecx]
loc_0023B170:
    c.ecx = R32(c.esi);  // 0023B170 mov ecx, [esi]
    if (c.ecx != 0) {  // 0023B174 jz 0x0023B188
        LoadSS(c, 2, R32(c.ecx));  // 0023B176 movss xmm2, dword ptr [ecx]
        SetHigh8(c.eax, LahfOf_a3_r19(c.xmm[2].f[0], c.xmm[1].f[0]));  // 0023B17D lahf
        if (!EvenParity_a3_r19(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0023B196;  // 0023B181 jnp 0x0023B196
        if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_0023B196;  // 0023B186 jnbe 0x0023B196
    }
    c.edx = c.edx + 1u;  // 0023B188 inc edx
    c.esi = c.esi + 0x4u;  // 0023B189 add esi, 0x04
    if (int32_t(c.edx) < int32_t(0x5u)) goto loc_0023B170;  // 0023B18F jl 0x0023B170
    c.eax = c.eax | 0xFFFFFFFFu;  // 0023B191 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0023B194 pop esi
    return Ret(c);  // 0023B195 ret
loc_0023B196:
    c.eax = c.edx;  // 0023B196 mov eax, edx
    c.esi = Pop(c);  // 0023B198 pop esi
    return Ret(c);  // 0023B199 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0023B160) { decomp::DObj_FindFirstOverZero(ctx); }
