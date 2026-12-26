// game/g_weapon: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Bullet_RandomSpreadFixed (002D5BF0)
// Bullet_RandomSpreadFixed: the end of a bullet with spread, from the axis and start in edi (forward, right, up,
// then the start at +0x24) into esi: the start plus forward times the range (0x0083f010) plus right and up times
// the spread circle's point, its radius tan(spread degrees, stack 0) times the range times a random fraction, its
// angle random. In the game's frame: tan's result and then cos in the spread's slot, sin at -8, the fraction at
// -0xc, the radius at -4. eax and ecx are left at the sin and cos slots
void Bullet_RandomSpreadFixed(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002D5BF0 sub esp, 0x0C
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D5BF3 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D5BF7 fmul [0x0083ED00]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D5BFD fdiv [0x0083EB60]
    CallAt(c, 0x0033AF10, 0x002D5C08);  // 002D5C03 call 0x0033AF10
    FstpF(c, c.esp + 0x10u);  // 002D5C08 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D5C0C fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83F010u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D5C10 fmul [0x0083F010]
    FstpF(c, c.esp + 0x8u);  // 002D5C16 fstp [esp+0x08]
    CallAt(c, 0x001EFCC0, 0x002D5C1F);  // 002D5C1A call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D5C1F cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 002D5C23 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002D5C2B mulss xmm0, [0x0083EBCC]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D5C33 movss [esp+0x10], xmm0
    CallAt(c, 0x001EFCC0, 0x002D5C3E);  // 002D5C39 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002D5C3E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 002D5C42 divss xmm0, [0x0083EBC8]
    W32(c.esp, c.xmm[0].u[0]);  // 002D5C4A movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002D5C4F movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 002D5C55 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB60u);  // 002D5C5D divss xmm0, [0x0083EB60]
    Push(c, c.ecx);  // 002D5C65 push ecx
    c.ecx = c.esp + 0x14u;  // 002D5C66 lea ecx, [esp+0x14]
    c.eax = c.esp + 0x8u;  // 002D5C6A lea eax, [esp+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 002D5C6E movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002D5C78);  // 002D5C73 call 0x000110F0
    LoadSS(c, 3, R32(c.edi));  // 002D5C78 movss xmm3, dword ptr [edi]
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 002D5C7C movss xmm2, dword ptr [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002D5C82 movss xmm0, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002D5C88 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D5C8E mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D5C92 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002D5C96 movss xmm2, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D5C9C mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D5CA0 mulss xmm1, xmm2
    LoadSS(c, 2, R32(0x83F010u));  // 002D5CA4 movss xmm2, dword ptr [0x0083F010]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002D5CAC mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x24u));  // 002D5CB0 addss xmm3, [edi+0x24]
    W32(c.esi, c.xmm[3].u[0]);  // 002D5CB5 movss [esi], xmm3
    LoadSS(c, 3, R32(c.edi + 0x4u));  // 002D5CB9 movss xmm3, dword ptr [edi+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002D5CBE mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x28u));  // 002D5CC2 addss xmm3, [edi+0x28]
    W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 002D5CC7 movss [esi+0x04], xmm3
    LoadSS(c, 3, R32(c.edi + 0x8u));  // 002D5CCC movss xmm3, dword ptr [edi+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002D5CD1 mulss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.edi + 0x2Cu));  // 002D5CD5 addss xmm3, [edi+0x2C]
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 002D5CDA movss [esi+0x08], xmm3
    LoadSS(c, 2, R32(c.edi + 0xCu));  // 002D5CDF movss xmm2, dword ptr [edi+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D5CE4 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi));  // 002D5CE8 addss xmm2, [esi]
    W32(c.esi, c.xmm[2].u[0]);  // 002D5CEC movss [esi], xmm2
    LoadSS(c, 2, R32(c.edi + 0x10u));  // 002D5CF0 movss xmm2, dword ptr [edi+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D5CF5 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x4u));  // 002D5CF9 addss xmm2, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 002D5CFE movss [esi+0x04], xmm2
    LoadSS(c, 2, R32(c.edi + 0x14u));  // 002D5D03 movss xmm2, dword ptr [edi+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D5D08 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002D5D0C addss xmm2, xmm3
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 002D5D10 movss [esi+0x08], xmm2
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002D5D15 movss xmm0, dword ptr [edi+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D5D1A mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi));  // 002D5D1E addss xmm0, [esi]
    W32(c.esi, c.xmm[0].u[0]);  // 002D5D22 movss [esi], xmm0
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002D5D26 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D5D2B mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 002D5D2F addss xmm0, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002D5D34 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002D5D39 movss xmm0, dword ptr [edi+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D5D3E mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D5D42 addss xmm0, xmm2
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002D5D46 movss [esi+0x08], xmm0
    c.esp = c.esp + 0x10u;  // 002D5D4B add esp, 0x10
    return Ret(c);  // 002D5D4E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D5BF0) { decomp::exact::Bullet_RandomSpreadFixed(ctx); }
