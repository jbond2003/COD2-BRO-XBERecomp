// cgame/cg_view: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// PerpendicularVector (0029A230)
// PerpendicularVector (src in eax, dst in esi): the axis of src's smallest absolute coordinate (the first of equal
// ones; compared on the x87 stack) projected onto the plane normal to src (tempvec - src * (src . tempvec) /
// (src . src)), then normalized (left as is when its length is 0). eax comes back with the last lahf's flags in ah.
void PerpendicularVector(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 0029A230 sub esp, 0x20
    c.edx = R32(c.eax);  // 0029A233 mov edx, [eax]
    LoadSS(c, 1, R32(0x83EB20u));  // 0029A235 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp, c.edx);  // 0029A23D mov [esp], edx
    x87_push(c, double(F(c.esp)));  // 0029A240 fld [esp]
    c.ecx = 0u;  // 0029A243 xor ecx, ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0029A245 fabs
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0029A247 movss [esp+0x04], xmm1
    FstpF(c, c.esp + 0x8u);  // 0029A24D fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0029A251 fld [esp+0x08]
    x87_push(c, double(F(0x83EB20u)));  // 0029A255 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A25B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A25D fstp st0
    if (da > db) {  // 0029A25F jbe 0x0029A27B
        c.ecx = c.edx;  // 0029A261 mov ecx, edx
        W32(c.esp + 0x8u, c.ecx);  // 0029A263 mov [esp+0x08], ecx
        x87_push(c, double(F(c.esp + 0x8u)));  // 0029A267 fld [esp+0x08]
        c.ecx = 0u;  // 0029A26B xor ecx, ecx
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0029A26D fabs
        FstpF(c, c.esp + 0x4u);  // 0029A26F fstp [esp+0x04]
        x87_push(c, double(F(c.esp + 0x4u)));  // 0029A273 fld [esp+0x04]
        FstpF(c, c.esp + 0x4u);  // 0029A277 fstp [esp+0x04]
    }
    c.edx = R32(c.eax + 0x4u);  // 0029A27B mov edx, [eax+0x04]
    W32(c.esp, c.edx);  // 0029A27E mov [esp], edx
    x87_push(c, double(F(c.esp)));  // 0029A281 fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0029A284 fabs
    FstpF(c, c.esp + 0xCu);  // 0029A286 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A28A fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0029A28E fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A292 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A294 fstp st0
    if (da > db) {  // 0029A296 jbe 0x0029A2B5
        c.ecx = c.edx;  // 0029A298 mov ecx, edx
        W32(c.esp + 0x8u, c.ecx);  // 0029A29A mov [esp+0x08], ecx
        x87_push(c, double(F(c.esp + 0x8u)));  // 0029A29E fld [esp+0x08]
        c.ecx = 0x1u;  // 0029A2A2 mov ecx, 0x01
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0029A2A7 fabs
        FstpF(c, c.esp + 0xCu);  // 0029A2A9 fstp [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 0029A2AD fld [esp+0x0C]
        FstpF(c, c.esp + 0x4u);  // 0029A2B1 fstp [esp+0x04]
    }
    c.edx = R32(c.eax + 0x8u);  // 0029A2B5 mov edx, [eax+0x08]
    W32(c.esp, c.edx);  // 0029A2B8 mov [esp], edx
    x87_push(c, double(F(c.esp)));  // 0029A2BB fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0029A2BE fabs
    FstpF(c, c.esp + 0xCu);  // 0029A2C0 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A2C4 fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0029A2C8 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A2CC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A2CE fstp st0
    if (da > db) {  // 0029A2D0 jbe 0x0029A2D7
        c.ecx = 0x2u;  // 0029A2D2 mov ecx, 0x02
    }
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 0029A2D7 movss xmm3, dword ptr [eax+0x04]
    c.xmm[0] = X86Xmm{};  // 0029A2DC xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0029A2DF movss xmm2, dword ptr [eax+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029A2E4 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0029A2EA movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0029A2F0 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0029A2F6 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0029A2FA mulss xmm0, xmm0
    c.xmm[4] = c.xmm[3];  // 0029A2FE movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0029A301 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0029A305 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 0029A309 movss xmm4, dword ptr [eax+0x08]
    c.xmm[3] = c.xmm[2];  // 0029A30E movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0029A311 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0029A315 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 0029A319 movss xmm3, dword ptr [eax+0x04]
    W32(c.esp + c.ecx * 4 + 0x14u, c.xmm[1].u[0]);  // 0029A31E movss [esp+ecx*4+0x14], xmm1
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 0029A324 movss xmm5, dword ptr [esp+0x18]
    LoadSS(c, 6, R32(c.esp + 0x1Cu));  // 0029A32A movss xmm6, dword ptr [esp+0x1C]
    LoadSS(c, 7, R32(c.esp + 0x14u));  // 0029A330 movss xmm7, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0029A336 divss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0029A33A movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0029A33F mulss xmm0, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0029A343 mulss xmm2, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029A347 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 0029A34B movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 0029A34F mulss xmm2, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029A353 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 0029A357 movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A35B mulss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029A35F mulss xmm2, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0029A363 mulss xmm4, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0029A367 mulss xmm3, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0029A36B mulss xmm2, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0029A36F mulss xmm4, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0029A373 mulss xmm3, xmm0
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[2].f[0];  // 0029A377 subss xmm7, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 0029A37B subss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0029A37F subss xmm5, xmm3
    c.xmm[0] = c.xmm[7];  // 0029A383 movaps xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0029A386 mulss xmm0, xmm7
    c.xmm[1] = c.xmm[6];  // 0029A38A movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0029A38D mulss xmm1, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A391 addss xmm0, xmm1
    c.xmm[1] = c.xmm[5];  // 0029A395 movaps xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0029A398 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029A39C addss xmm0, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0029A3A0 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 0029A3A6 fld [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 0029A3AA movss [esp+0x08], xmm7
    W32(c.esi, c.xmm[7].u[0]);  // 0029A3B0 movss [esi], xmm7
    W32(c.esp, c.xmm[5].u[0]);  // 0029A3B4 movss [esp], xmm5
    W32(c.esi + 0x4u, c.xmm[5].u[0]);  // 0029A3B9 movss [esi+0x04], xmm5
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 0029A3BE movss [esp+0x10], xmm6
    W32(c.esi + 0x8u, c.xmm[6].u[0]);  // 0029A3C4 movss [esi+0x08], xmm6
    CallAt(c, 0x0033ACF4, 0x0029A3CE);  // 0029A3C9 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 0029A3CE fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A3D2 fld [esp+0x0C]
    FstpF(c, c.esp + 0x4u);  // 0029A3D6 fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 0029A3DA fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0029A3E0 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A3E4 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A3E6 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0029A3E8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0029A3EC jnp 0x0029A427
        LoadSS(c, 0, R32(0x83EB20u));  // 0029A3EE movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 0029A3F6 divss xmm0, [esp+0x04]
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 0029A3FC movss xmm1, dword ptr [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A402 mulss xmm1, xmm0
        W32(c.esi, c.xmm[1].u[0]);  // 0029A406 movss [esi], xmm1
        LoadSS(c, 1, R32(c.esp));  // 0029A40A movss xmm1, dword ptr [esp]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A40F mulss xmm1, xmm0
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 0029A413 movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 0029A418 movss xmm1, dword ptr [esp+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029A41E mulss xmm1, xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 0029A422 movss [esi+0x08], xmm1
    }
    c.esp = c.esp + 0x20u;  // 0029A427 add esp, 0x20
    return Ret(c);  // 0029A42A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0029A230) { decomp::exact::PerpendicularVector(ctx); }
