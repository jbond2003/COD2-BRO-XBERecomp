// anim/nal_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// NAL_IK_TwoBoneAngles (000930B0)
// NAL_IK_TwoBoneAngles (cdecl, 13 arguments from args): the target (third) seen from the joint: the point (second)
// through the matrix (first) into p (eighth), the direction to the target into dir (ninth) normalised, its length
// over the eighth argument's slot; the cosines len*a + dir_scale*c (fourth to seventh floats: a b c d) into the
// eleventh and thirteenth clamped to [-1, 1], their sines (x87) into the tenth and twelfth
void NAL_IK_TwoBoneAngles(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 000930B0 sub esp, 0x0C
    c.eax = R32(c.esp + 0x10u);  // 000930B3 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000930B7 mov ecx, [esp+0x14]
    Push(c, c.esi);  // 000930BB push esi
    Push(c, c.eax);  // 000930BC push eax
    Push(c, c.ecx);  // 000930BD push ecx
    c.edx = c.esp + 0xCu;  // 000930BE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 000930C2 push edx
    CallAt(c, 0x0001C9F0, 0x000930C8);  // 000930C3 call 0x0001C9F0
    c.esi = R32(c.eax);  // 000930C8 mov esi, [eax]
    c.ecx = R32(c.esp + 0x3Cu);  // 000930CA mov ecx, [esp+0x3C]
    c.edx = c.ecx;  // 000930CE mov edx, ecx
    W32(c.edx, c.esi);  // 000930D0 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 000930D2 mov esi, [eax+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000930D5 mov [edx+0x04], esi
    c.eax = R32(c.eax + 0x8u);  // 000930D8 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 000930DB mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x28u);  // 000930DE mov eax, [esp+0x28]
    LoadSS(c, 0, R32(c.eax));  // 000930E2 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 000930E6 subss xmm0, [ecx]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000930EA movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000930F0 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 000930F5 subss xmm0, [ecx+0x04]
    c.edx = R32(c.esp + 0x10u);  // 000930FA mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000930FE movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00093104 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00093109 subss xmm0, [ecx+0x08]
    c.eax = R32(c.esp + 0x40u);  // 0009310E mov eax, [esp+0x40]
    c.ecx = c.eax;  // 00093112 mov ecx, eax
    W32(c.ecx, c.edx);  // 00093114 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 00093116 mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 0009311A mov [ecx+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009311D movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00093123 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 00093127 mov [ecx+0x08], edx
    x87_push(c, double(F(c.eax + 0x8u)));  // 0009312A fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 0009312D fld [eax+0x04]
    LoadSS(c, 3, R32(c.eax));  // 00093130 movss xmm3, dword ptr [eax]
    x87_push(c, double(F(c.eax)));  // 00093134 fld [eax]
    LoadSS(c, 2, R32(0x83EB20u));  // 00093136 movss xmm2, dword ptr [0x0083EB20]
    { double v = ST(c, 0); x87_push(c, v); }  // 0009313E fld st0
    c.xmm[0] = c.xmm[2];  // 00093140 movaps xmm0, xmm2
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00093143 fmul st0, st1
    c.esp = c.esp + 0xCu;  // 00093145 add esp, 0x0C
    { double v = ST(c, 2); x87_push(c, v); }  // 00093148 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0009314A fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0009314C faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 0009314E fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00093150 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00093152 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00093154 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 00093156 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00093158 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0009315A fstp st0
    FstpF(c, c.esp + 0x30u);  // 0009315C fstp [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00093160 movss xmm1, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00093166 divss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009316A mulss xmm3, xmm0
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 0009316E movss [esp+0x04], xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 00093174 movss xmm3, dword ptr [eax+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 00093179 mov ecx, [esp+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009317D mulss xmm3, xmm0
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 00093181 movss [esp+0x08], xmm3
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 00093187 movss xmm3, dword ptr [eax+0x08]
    c.edx = R32(c.esp + 0x8u);  // 0009318C mov edx, [esp+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00093190 mulss xmm3, xmm0
    W32(c.eax, c.ecx);  // 00093194 mov [eax], ecx
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00093196 movss [esp+0x0C], xmm3
    c.ecx = R32(c.esp + 0xCu);  // 0009319C mov ecx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 000931A0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 000931A3 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x3Cu);  // 000931A6 mov eax, [esp+0x3C]
    c.xmm[3] = c.xmm[1];  // 000931AA movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 000931AD mulss xmm3, [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 000931B3 mulss xmm1, [esp+0x24]
    c.xmm[4] = c.xmm[0];  // 000931B9 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 000931BC mulss xmm4, [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 000931C2 mulss xmm0, [esp+0x2C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000931C8 addss xmm3, xmm4
    W32(c.eax, c.xmm[3].u[0]);  // 000931CC movss [eax], xmm3
    c.ecx = R32(c.esp + 0x44u);  // 000931D0 mov ecx, [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000931D4 addss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 000931D8 movss [ecx], xmm1
    LoadSS(c, 0, R32(c.eax));  // 000931DC movss xmm0, dword ptr [eax]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(0x83EB34u));  // 000931E3 movss xmm1, dword ptr [0x0083EB34]
    c.esi = Pop(c);  // 000931EB pop esi
    if (fa > fb) {  // 000931EC jbe 0x000931F3
        c.xmm[0] = c.xmm[2];  // 000931EE movaps xmm0, xmm2
        goto loc_000931FB;  // 000931F1 jmp 0x000931FB
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000931FB;  // 000931F6 jbe 0x000931FB
    c.xmm[0] = c.xmm[1];  // 000931F8 movaps xmm0, xmm1
loc_000931FB:
    W32(c.eax, c.xmm[0].u[0]);  // 000931FB movss [eax], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 000931FF movss xmm0, dword ptr [ecx]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) {  // 00093206 jnbe 0x00093210
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        c.xmm[2] = c.xmm[0];  // 0009320B movaps xmm2, xmm0
        if (fa > fb) goto loc_00093213;  // 0009320E jnbe 0x00093213
    }
    c.xmm[1] = c.xmm[2];  // 00093210 movaps xmm1, xmm2
loc_00093213:
    W32(c.ecx, c.xmm[1].u[0]);  // 00093213 movss [ecx], xmm1
    x87_push(c, double(F(c.eax)));  // 00093217 fld [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 00093219 fld st0
    c.edx = R32(c.esp + 0x34u);  // 0009321B mov edx, [esp+0x34]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 0009321F fmulp st1, st0
    c.eax = R32(c.esp + 0x3Cu);  // 00093221 mov eax, [esp+0x3C]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00093225 fsubr [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009322B fsqrt
    FstpF(c, c.edx);  // 0009322D fstp [edx]
    x87_push(c, double(F(c.ecx)));  // 0009322F fld [ecx]
    { double v = ST(c, 0); x87_push(c, v); }  // 00093231 fld st0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 00093233 fmulp st1, st0
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00093235 fsubr [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009323B fsqrt
    FstpF(c, c.eax);  // 0009323D fstp [eax]
    c.esp = c.esp + 0xCu;  // 0009323F add esp, 0x0C
    return Ret(c);  // 00093242 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000930B0) { decomp::exact::NAL_IK_TwoBoneAngles(ctx); }
