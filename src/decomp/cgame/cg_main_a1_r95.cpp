// cgame / cg_main, agent 1 round 95: a random point
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// CG_RandomPointInDisc (0027CA20): (xmm0 the least distance, edi the centre, esi where it goes) random points made until one lies far enough from the centre
void CG_RandomPointInDisc(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0027CA20 sub esp, 0x10
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0027CA23 mulss xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027CA27 movss [esp+0x0C], xmm0
    // 0027CA2D lea ecx, [ecx] (filler)
loc_0027CA30:
    CallAt(c, 0x001EFCC0, 0x0027CA35);  // 0027CA30 call 0x001EFCC0
    W32(c.esp, c.eax);  // 0027CA35 mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027CA38 fild [esp]
    c.ecx = c.esp + 0x4u;  // 0027CA3B lea ecx, [esp+0x04]
    FstpF(c, c.esp);  // 0027CA3F fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0027CA42 fld [esp]
    { uint32_t ea = (uint32_t)(0x83EBC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027CA45 fdiv [0x0083EBC8]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0027CA4B fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027CA4D fsub [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027CA53 fmul [0x0083ED00]
    FstpF(c, c.esp);  // 0027CA59 fstp [esp]
    c.eax = R32(c.esp);  // 0027CA5C mov eax, [esp]
    Push(c, c.eax);  // 0027CA5F push eax
    c.eax = c.esp + 0xCu;  // 0027CA60 lea eax, [esp+0x0C]
    CallAt(c, 0x000110F0, 0x0027CA69);  // 0027CA64 call 0x000110F0
    c.esp = c.esp + 0x4u;  // 0027CA69 add esp, 0x04
    CallAt(c, 0x001EFCC0, 0x0027CA71);  // 0027CA6C call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0027CA71 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 0027CA75 divss xmm0, [0x0083EBC8]
    c.xmm[1] = c.xmm[0];  // 0027CA7D movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 0027CA80 mulss xmm0, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 0027CA86 mulss xmm1, [esp+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0027CA8C movss [esi+0x04], xmm0
    W32(c.esi, c.xmm[1].u[0]);  // 0027CA91 movss [esi], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);  // 0027CA95 subss xmm0, [edi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi);  // 0027CA9A subss xmm1, [edi]
    c.xmm[2] = c.xmm[0];  // 0027CA9E movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0027CAA1 mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 0027CAA5 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027CAA8 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0027CAAC addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0027CAB0 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0027CA30;  // 0027CAB9 jnbe 0x0027CA30
    c.esp = c.esp + 0x10u;  // 0027CABF add esp, 0x10
    return Ret(c);  // 0027CAC2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0027CA20) { decomp::CG_RandomPointInDisc(ctx); }
