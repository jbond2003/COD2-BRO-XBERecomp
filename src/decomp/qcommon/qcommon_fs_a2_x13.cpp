// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Mat44_ToQuatTranslation (002AE350)
// Mat44_ToQuatTranslation: the 4x4 matrix's translation (its last row) into t when there is one, and its rotation's
// quaternion into q: from the trace when it is not below 0x0083eafc, else from the largest diagonal term (x87 square
// roots); the trace sum and then the root kept in q's stack slot. Answers whether the quaternion's x87 length is
// within 0x0083ed50 of 1. ecx the first two diagonal terms' sum, edx 0 off the trace path
void Mat44_ToQuatTranslation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 002AE350 push ecx
    ua = c.edx;
    c.ecx = R32(c.esp + 0x8u);  // 002AE353 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 002AE357 push esi
    if (ua != 0) {  // 002AE358 jz 0x002AE375
        Push(c, c.edi);  // 002AE35A push edi
        c.esi = c.eax + 0x30u;  // 002AE35B lea esi, [eax+0x30]
        c.edi = R32(c.esi);  // 002AE35E mov edi, [esi]
        W32(c.edx, c.edi);  // 002AE360 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 002AE362 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 002AE365 mov [edx+0x04], edi
        c.edi = R32(c.esi + 0x8u);  // 002AE368 mov edi, [esi+0x08]
        W32(c.edx + 0x8u, c.edi);  // 002AE36B mov [edx+0x08], edi
        c.esi = R32(c.esi + 0xCu);  // 002AE36E mov esi, [esi+0x0C]
        W32(c.edx + 0xCu, c.esi);  // 002AE371 mov [edx+0x0C], esi
        c.edi = Pop(c);  // 002AE374 pop edi
    }
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002AE375 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x28u));  // 002AE37A addss xmm0, [eax+0x28]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002AE37F movss [esp+0x04], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 002AE385 addss xmm0, [eax]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002AE390 movss [esp+0x0C], xmm0
    if (fa >= fb) {  // 002AE396 jb 0x002AE3FC
        x87_push(c, double(F(c.esp + 0xCu)));  // 002AE398 fld [esp+0x0C]
        LoadSS(c, 0, R32(0x83EB24u));  // 002AE39C movss xmm0, dword ptr [0x0083EB24]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE3A4 fadd [0x0083EB20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AE3AA fsqrt
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002AE3AC fst [esp+0x0C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE3B0 fmul [0x0083EB24]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002AE3B6 divss xmm0, [esp+0x0C]
        FstpF(c, c.ecx + 0xCu);  // 002AE3BC fstp [ecx+0x0C]
        LoadSS(c, 1, R32(c.eax + 0x18u));  // 002AE3BF movss xmm1, dword ptr [eax+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x24u);  // 002AE3C4 subss xmm1, [eax+0x24]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE3C9 mulss xmm1, xmm0
        W32(c.ecx, c.xmm[1].u[0]);  // 002AE3CD movss [ecx], xmm1
        LoadSS(c, 1, R32(c.eax + 0x20u));  // 002AE3D1 movss xmm1, dword ptr [eax+0x20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);  // 002AE3D6 subss xmm1, [eax+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE3DB mulss xmm1, xmm0
        W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 002AE3DF movss [ecx+0x04], xmm1
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 002AE3E4 movss xmm1, dword ptr [eax+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x10u);  // 002AE3E9 subss xmm1, [eax+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE3EE mulss xmm1, xmm0
        W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002AE3F2 movss [ecx+0x08], xmm1
        goto loc_002AE54F;  // 002AE3F7 jmp 0x002AE54F
    }
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002AE3FC movss xmm0, dword ptr [eax+0x14]
    c.edx = 0u;  // 002AE401 xor edx, edx
    if (c.xmm[0].f[0] > F(c.eax)) {  // 002AE406 jbe 0x002AE40D
        c.edx = 0x1u;  // 002AE408 mov edx, 0x01
    }
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 002AE40D movss xmm0, dword ptr [eax+0x28]
    c.esi = c.edx + c.edx * 4;  // 002AE412 lea esi, [edx+edx*4]
    if (c.xmm[0].f[0] > F(c.eax + c.esi * 4)) {  // 002AE419 jbe 0x002AE420
        c.edx = 0x2u;  // 002AE41B mov edx, 0x02
    }
    ua = c.edx; ub = 0x0u;
    c.edx = c.edx - 0x0u;  // 002AE420 sub edx, 0x00
    if (ua != ub) {  // 002AE423 jz 0x002AE4EE
        c.edx = c.edx - 1u;  // 002AE429 dec edx
        if (c.edx != 0) {  // 002AE42A jz 0x002AE492
            c.edx = c.edx - 1u;  // 002AE42C dec edx
            if (c.edx != 0) goto loc_002AE54F;  // 002AE42D jnz 0x002AE54F
            x87_push(c, double(F(c.eax + 0x14u)));  // 002AE433 fld [eax+0x14]
            LoadSS(c, 0, R32(0x83EB24u));  // 002AE436 movss xmm0, dword ptr [0x0083EB24]
            { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE43E fadd [eax]
            { uint32_t ea = (uint32_t)(c.eax + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE440 fsubr [eax+0x28]
            { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE443 fadd [0x0083EB20]
            { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AE449 fsqrt
            { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002AE44B fst [esp+0x0C]
            { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE44F fmul [0x0083EB24]
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002AE455 divss xmm0, [esp+0x0C]
            FstpF(c, c.ecx + 0x8u);  // 002AE45B fstp [ecx+0x08]
            LoadSS(c, 1, R32(c.eax + 0x20u));  // 002AE45E movss xmm1, dword ptr [eax+0x20]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002AE463 addss xmm1, [eax+0x08]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE468 mulss xmm1, xmm0
            W32(c.ecx, c.xmm[1].u[0]);  // 002AE46C movss [ecx], xmm1
            LoadSS(c, 1, R32(c.eax + 0x24u));  // 002AE470 movss xmm1, dword ptr [eax+0x24]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002AE475 addss xmm1, [eax+0x18]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE47A mulss xmm1, xmm0
            W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 002AE47E movss [ecx+0x04], xmm1
            LoadSS(c, 1, R32(c.eax + 0x4u));  // 002AE483 movss xmm1, dword ptr [eax+0x04]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x10u);  // 002AE488 subss xmm1, [eax+0x10]
            goto loc_002AE546;  // 002AE48D jmp 0x002AE546
        }
        x87_push(c, double(F(c.eax)));  // 002AE492 fld [eax]
        LoadSS(c, 0, R32(0x83EB24u));  // 002AE494 movss xmm0, dword ptr [0x0083EB24]
        { uint32_t ea = (uint32_t)(c.eax + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE49C fadd [eax+0x28]
        { uint32_t ea = (uint32_t)(c.eax + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE49F fsubr [eax+0x14]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE4A2 fadd [0x0083EB20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AE4A8 fsqrt
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002AE4AA fst [esp+0x0C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE4AE fmul [0x0083EB24]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002AE4B4 divss xmm0, [esp+0x0C]
        FstpF(c, c.ecx + 0x4u);  // 002AE4BA fstp [ecx+0x04]
        LoadSS(c, 1, R32(c.eax + 0x24u));  // 002AE4BD movss xmm1, dword ptr [eax+0x24]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002AE4C2 addss xmm1, [eax+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE4C7 mulss xmm1, xmm0
        W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002AE4CB movss [ecx+0x08], xmm1
        LoadSS(c, 1, R32(c.eax + 0x10u));  // 002AE4D0 movss xmm1, dword ptr [eax+0x10]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002AE4D5 addss xmm1, [eax+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE4DA mulss xmm1, xmm0
        W32(c.ecx, c.xmm[1].u[0]);  // 002AE4DE movss [ecx], xmm1
        LoadSS(c, 1, R32(c.eax + 0x20u));  // 002AE4E2 movss xmm1, dword ptr [eax+0x20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);  // 002AE4E7 subss xmm1, [eax+0x08]
        goto loc_002AE546;  // 002AE4EC jmp 0x002AE546
    }
    x87_push(c, double(F(c.eax)));  // 002AE4EE fld [eax]
    LoadSS(c, 0, R32(0x83EB24u));  // 002AE4F0 movss xmm0, dword ptr [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE4F8 fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE4FC fadd [0x0083EB20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AE502 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002AE504 fst [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE508 fmul [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002AE50E divss xmm0, [esp+0x0C]
    FstpF(c, c.ecx);  // 002AE514 fstp [ecx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002AE516 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002AE51B addss xmm1, [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE520 mulss xmm1, xmm0
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 002AE524 movss [ecx+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002AE529 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002AE52E addss xmm1, [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE533 mulss xmm1, xmm0
    W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002AE537 movss [ecx+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002AE53C movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x24u);  // 002AE541 subss xmm1, [eax+0x24]
loc_002AE546:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AE546 mulss xmm1, xmm0
    W32(c.ecx + 0xCu, c.xmm[1].u[0]);  // 002AE54A movss [ecx+0x0C], xmm1
loc_002AE54F:
    x87_push(c, double(F(c.ecx + 0xCu)));  // 002AE54F fld [ecx+0x0C]
    c.esi = Pop(c);  // 002AE552 pop esi
    x87_push(c, double(F(c.ecx + 0x8u)));  // 002AE553 fld [ecx+0x08]
    x87_push(c, double(F(c.ecx + 0x4u)));  // 002AE556 fld [ecx+0x04]
    x87_push(c, double(F(c.ecx)));  // 002AE559 fld [ecx]
    { double v = ST(c, 0); x87_push(c, v); }  // 002AE55B fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002AE55D fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 002AE55F fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002AE561 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002AE563 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 002AE565 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002AE567 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002AE569 faddp st1, st0
    { double v = ST(c, 4); x87_push(c, v); }  // 002AE56B fld st4
    { double s = ST(c, 5); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002AE56D fmul st0, st5
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002AE56F faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002AE571 fsqrt
    { ST(c, 4) = ST(c, 0); x87_pop(c); }  // 002AE573 fstp st4
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AE575 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AE577 fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AE579 fstp st0
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002AE57B fsubr [0x0083EB20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002AE581 fabs
    x87_push(c, double(F(0x83ED50u)));  // 002AE583 fld [0x0083ED50]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002AE589 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AE58B fstp st0
    if (da > db) {  // 002AE58D jbe 0x002AE598
        c.eax = 0x1u;  // 002AE58F mov eax, 0x01
        c.ecx = Pop(c);  // 002AE594 pop ecx
        return Ret(c, 0x4);  // 002AE595 ret 0x04
    }
    c.eax = 0u;  // 002AE598 xor eax, eax
    c.ecx = Pop(c);  // 002AE59A pop ecx
    return Ret(c, 0x4);  // 002AE59B ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002AE350) { decomp::exact::Mat44_ToQuatTranslation(ctx); }
