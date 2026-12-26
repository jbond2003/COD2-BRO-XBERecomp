// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FxRange_WithinN (000992E0)
// whether a value (always the first one) lies within a range's (ecx) lanes (lows from +4, highs `high` further),
// for up to `most` of `count` lanes; 1 or 0. edx the lane reached, xmm0 the last value read
void FxRange_WithinN(X86Context& c) {
    Push(c, c.esi);  // 000992E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000992E1 mov esi, [esp+0x08]
    if (int32_t(c.esi) > int32_t(0x1u)) {  // 000992E8 jle 0x000992EF
        c.esi = 0x1u;  // 000992EA mov esi, 0x01
    }
    c.edx = 0u;  // 000992EF xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_0009931B;  // 000992F3 jle 0x0009931B
    c.eax = c.ecx + 0x8u;  // 000992F5 lea eax, [ecx+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 000992F8 mov ecx, [esp+0x0C]
    // 000992FC lea esp, [esp] (filler)
loc_00099300:
    LoadSS(c, 0, R32(c.eax - 0x4u));  // 00099300 movss xmm0, dword ptr [eax-0x04]
    if (c.xmm[0].f[0] > F(c.ecx)) goto loc_00099324;  // 00099308 jnbe 0x00099324
    LoadSS(c, 0, R32(c.ecx));  // 0009930A movss xmm0, dword ptr [ecx]
    if (c.xmm[0].f[0] > F(c.eax)) goto loc_00099324;  // 00099311 jnbe 0x00099324
    c.edx = c.edx + 1u;  // 00099313 inc edx
    c.eax = c.eax + 0x4u;  // 00099314 add eax, 0x04
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_00099300;  // 00099319 jl 0x00099300
loc_0009931B:
    c.eax = 0x1u;  // 0009931B mov eax, 0x01
    c.esi = Pop(c);  // 00099320 pop esi
    return Ret(c, 0x8);  // 00099321 ret 0x08
loc_00099324:
    c.eax = 0u;  // 00099324 xor eax, eax
    c.esi = Pop(c);  // 00099326 pop esi
    return Ret(c, 0x8);  // 00099327 ret 0x08
}

// FxConst_WithinN (00099560)
// whether a value (always the first one) equals a constant's (ecx) lanes from +4, for up to `most` of `count`
// lanes; 1 or 0. ecx the lane's address, edx its index, xmm0 the value
void FxConst_WithinN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00099560 push esi
    c.esi = R32(c.esp + 0x8u);  // 00099561 mov esi, [esp+0x08]
    ua = c.esi; ub = 0x1u;
    Push(c, c.edi);  // 00099568 push edi
    if (int32_t(ua) > int32_t(ub)) {  // 00099569 jle 0x00099570
        c.esi = 0x1u;  // 0009956B mov esi, 0x01
    }
    c.edx = 0u;  // 00099570 xor edx, edx
    if (int32_t(c.esi) <= 0) goto loc_00099595;  // 00099574 jle 0x00099595
    c.edi = R32(c.esp + 0x10u);  // 00099576 mov edi, [esp+0x10]
    c.ecx = c.ecx + 0x4u;  // 0009957A add ecx, 0x04
    // 0009957D lea ecx, [ecx] (filler)
loc_00099580:
    LoadSS(c, 0, R32(c.edi));  // 00099580 movss xmm0, dword ptr [edi]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ecx)));  // 00099587 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0009959F;  // 0009958B jp 0x0009959F
    c.edx = c.edx + 1u;  // 0009958D inc edx
    c.ecx = c.ecx + 0x4u;  // 0009958E add ecx, 0x04
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_00099580;  // 00099593 jl 0x00099580
loc_00099595:
    c.edi = Pop(c);  // 00099595 pop edi
    c.eax = 0x1u;  // 00099596 mov eax, 0x01
    c.esi = Pop(c);  // 0009959B pop esi
    return Ret(c, 0x8);  // 0009959C ret 0x08
loc_0009959F:
    c.edi = Pop(c);  // 0009959F pop edi
    c.eax = 0u;  // 000995A0 xor eax, eax
    c.esi = Pop(c);  // 000995A2 pop esi
    return Ret(c, 0x8);  // 000995A3 ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000992E0) { decomp::exact::FxRange_WithinN(ctx); }
DECOMP_FUNC(00099560) { decomp::exact::FxConst_WithinN(ctx); }
