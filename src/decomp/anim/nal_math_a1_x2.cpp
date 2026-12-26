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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Quat_FromAxis3 (000262A0)
// Quat_FromAxis3 (cdecl): out (aligned) the quaternion of the rotation matrix m (three aligned rows), from its
// trace past [0x0083efb8] or else its largest diagonal element: the root of 1 plus that sum (x87), the
// differences and sums of the off-diagonal pairs scaled by [0x0083eb24] over the root; xmm0-xmm5 as the game
// leaves them
void Quat_FromAxis3(X86Context& c) {
    Push(c, c.ebp);  // 000262A0 push ebp
    c.ebp = c.esp;  // 000262A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000262A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000262A6 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 000262A9 mov eax, [ebp+0x0C]
    LoadSS(c, 2, R32(c.eax + 0x28u));  // 000262AC movss xmm2, dword ptr [eax+0x28]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 000262B1 movss xmm1, dword ptr [eax+0x14]
    LoadSS(c, 0, R32(c.eax));  // 000262B6 movss xmm0, dword ptr [eax]
    c.xmm[3] = c.xmm[2];  // 000262BA movaps xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000262BD addss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 000262C1 addss xmm3, xmm0
    if (c.xmm[3].f[0] >= F(0x83EFB8u)) {  // 000262CC jb 0x00026349
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(0x83EB20u));  // 000262CE addss xmm3, [0x0083EB20]
        W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 000262D6 movss [esp+0x0C], xmm3
        x87_push(c, double(F(c.esp + 0xCu)));  // 000262DC fld [esp+0x0C]
        c.xmm[1] = M128(c.eax);  // 000262E0 movaps xmm1, [eax]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000262E3 fsqrt
        c.xmm[4] = M128(c.eax + 0x10u);  // 000262E5 movaps xmm4, [eax+0x10]
        c.xmm[0] = c.xmm[1];  // 000262E9 movaps xmm0, xmm1
        ShufPs(c.xmm[0], c.xmm[1], 0x55u);  // 000262EC shufps xmm0, xmm1, 0x55
        c.xmm[2] = c.xmm[0];  // 000262F0 movaps xmm2, xmm0
        c.xmm[5] = c.xmm[1];  // 000262F3 movaps xmm5, xmm1
        ShufPs(c.xmm[5], c.xmm[1], 0xAAu);  // 000262F6 shufps xmm5, xmm1, 0xAA
        c.xmm[0] = c.xmm[4];  // 000262FA movaps xmm0, xmm4
        SubPs(c.xmm[0], c.xmm[2]);  // 000262FD subps xmm0, xmm2
        c.xmm[2] = M128(c.eax + 0x20u);  // 00026300 movaps xmm2, [eax+0x20]
        c.eax = R32(c.ebp + 0x8u);  // 00026304 mov eax, [ebp+0x08]
        c.xmm[1] = c.xmm[5];  // 00026307 movaps xmm1, xmm5
        SubPs(c.xmm[1], c.xmm[2]);  // 0002630A subps xmm1, xmm2
        c.xmm[5] = c.xmm[4];  // 0002630D movaps xmm5, xmm4
        ShufPs(c.xmm[5], c.xmm[4], 0xAAu);  // 00026310 shufps xmm5, xmm4, 0xAA
        SubPs(c.xmm[2], c.xmm[5]);  // 00026314 subps xmm2, xmm5
        c.xmm[3].u[0] = c.xmm[3].u[0];  // 00026317 movss xmm3, xmm3
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0002631B shufps xmm3, xmm3, 0x00
        ShufPs(c.xmm[2], c.xmm[1], 0x01u);  // 0002631F shufps xmm2, xmm1, 0x01
        ShufPs(c.xmm[0], c.xmm[3], 0x00u);  // 00026323 shufps xmm0, xmm3, 0x00
        ShufPs(c.xmm[2], c.xmm[0], 0x88u);  // 00026327 shufps xmm2, xmm0, 0x88
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0002632B fdivr [0x0083EB24]
        FstpF(c, c.esp + 0xCu);  // 00026331 fstp [esp+0x0C]
        LoadSS(c, 4, R32(c.esp + 0xCu));  // 00026335 movss xmm4, dword ptr [esp+0x0C]
        ShufPs(c.xmm[4], c.xmm[4], 0x00u);  // 0002633B shufps xmm4, xmm4, 0x00
        MulPs(c.xmm[2], c.xmm[4]);  // 0002633F mulps xmm2, xmm4
        M128(c.eax) = c.xmm[2];  // 00026342 movaps [eax], xmm2
        c.esp = c.ebp;  // 00026345 mov esp, ebp
        c.ebp = Pop(c);  // 00026347 pop ebp
        return Ret(c);  // 00026348 ret
    }
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0002634C jbe 0x000263BD
        if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0002643F;  // 00026351 jbe 0x0002643F
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00026357 subss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0002635B subss xmm1, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB20u));  // 0002635F addss xmm1, [0x0083EB20]
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00026367 movss [esp+0x0C], xmm1
        x87_push(c, double(F(c.esp + 0xCu)));  // 0002636D fld [esp+0x0C]
        c.xmm[3] = M128(c.eax);  // 00026371 movaps xmm3, [eax]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00026374 fsqrt
        c.xmm[2] = M128(c.eax + 0x20u);  // 00026376 movaps xmm2, [eax+0x20]
        c.xmm[0] = c.xmm[3];  // 0002637A movaps xmm0, xmm3
        ShufPs(c.xmm[0], c.xmm[3], 0xAAu);  // 0002637D shufps xmm0, xmm3, 0xAA
        c.xmm[4] = c.xmm[0];  // 00026381 movaps xmm4, xmm0
        c.xmm[0] = M128(c.eax + 0x10u);  // 00026384 movaps xmm0, [eax+0x10]
        c.xmm[5] = c.xmm[0];  // 00026388 movaps xmm5, xmm0
        ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 0002638B shufps xmm5, xmm0, 0xAA
        SubPs(c.xmm[4], c.xmm[2]);  // 0002638F subps xmm4, xmm2
        AddPs(c.xmm[2], c.xmm[5]);  // 00026392 addps xmm2, xmm5
        c.xmm[5] = c.xmm[3];  // 00026395 movaps xmm5, xmm3
        ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 00026398 shufps xmm5, xmm3, 0x55
        c.xmm[1].u[0] = c.xmm[1].u[0];  // 0002639C movss xmm1, xmm1
        AddPs(c.xmm[0], c.xmm[5]);  // 000263A0 addps xmm0, xmm5
        ShufPs(c.xmm[2], c.xmm[4], 0x01u);  // 000263A3 shufps xmm2, xmm4, 0x01
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000263A7 shufps xmm1, xmm1, 0x00
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000263AB fdivr [0x0083EB24]
        FstpF(c, c.esp + 0xCu);  // 000263B1 fstp [esp+0x0C]
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 000263B5 movss xmm3, dword ptr [esp+0x0C]
        goto loc_00026426;  // 000263BB jmp 0x00026426
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0002643F;  // 000263C0 jbe 0x0002643F
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000263C2 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000263C6 subss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 000263CA addss xmm0, [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000263D2 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 000263D8 fld [esp+0x0C]
    c.xmm[1] = M128(c.eax + 0x10u);  // 000263DC movaps xmm1, [eax+0x10]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000263E0 fsqrt
    c.xmm[2] = M128(c.eax + 0x20u);  // 000263E2 movaps xmm2, [eax+0x20]
    c.xmm[3] = c.xmm[1];  // 000263E6 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 000263E9 shufps xmm3, xmm1, 0xAA
    c.xmm[4] = c.xmm[2];  // 000263ED movaps xmm4, xmm2
    SubPs(c.xmm[4], c.xmm[3]);  // 000263F0 subps xmm4, xmm3
    c.xmm[3] = M128(c.eax);  // 000263F3 movaps xmm3, [eax]
    c.xmm[5] = c.xmm[3];  // 000263F6 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xAAu);  // 000263F9 shufps xmm5, xmm3, 0xAA
    AddPs(c.xmm[2], c.xmm[5]);  // 000263FD addps xmm2, xmm5
    c.xmm[5] = c.xmm[3];  // 00026400 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 00026403 shufps xmm5, xmm3, 0x55
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00026407 movss xmm0, xmm0
    AddPs(c.xmm[1], c.xmm[5]);  // 0002640B addps xmm1, xmm5
    ShufPs(c.xmm[2], c.xmm[4], 0x10u);  // 0002640E shufps xmm2, xmm4, 0x10
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00026412 shufps xmm0, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00026416 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0xCu);  // 0002641C fstp [esp+0x0C]
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 00026420 movss xmm3, dword ptr [esp+0x0C]
loc_00026426:
    c.eax = R32(c.ebp + 0x8u);  // 00026426 mov eax, [ebp+0x08]
    ShufPs(c.xmm[0], c.xmm[1], 0x00u);  // 00026429 shufps xmm0, xmm1, 0x00
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0002642D shufps xmm3, xmm3, 0x00
    ShufPs(c.xmm[0], c.xmm[2], 0x88u);  // 00026431 shufps xmm0, xmm2, 0x88
    MulPs(c.xmm[0], c.xmm[3]);  // 00026435 mulps xmm0, xmm3
    M128(c.eax) = c.xmm[0];  // 00026438 movaps [eax], xmm0
    c.esp = c.ebp;  // 0002643B mov esp, ebp
    c.ebp = Pop(c);  // 0002643D pop ebp
    return Ret(c);  // 0002643E ret
loc_0002643F:
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0002643F subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00026443 subss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB20u));  // 00026447 addss xmm2, [0x0083EB20]
    c.xmm[0] = c.xmm[2];  // 0002644F movaps xmm0, xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00026452 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 00026458 fld [esp+0x0C]
    c.xmm[1] = M128(c.eax);  // 0002645C movaps xmm1, [eax]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0002645F fsqrt
    c.xmm[4] = M128(c.eax + 0x10u);  // 00026461 movaps xmm4, [eax+0x10]
    c.xmm[3] = M128(c.eax + 0x20u);  // 00026465 movaps xmm3, [eax+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 00026469 mov eax, [ebp+0x08]
    c.xmm[2] = c.xmm[1];  // 0002646C movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0x55u);  // 0002646F shufps xmm2, xmm1, 0x55
    c.xmm[5] = c.xmm[4];  // 00026473 movaps xmm5, xmm4
    SubPs(c.xmm[5], c.xmm[2]);  // 00026476 subps xmm5, xmm2
    c.xmm[2] = c.xmm[4];  // 00026479 movaps xmm2, xmm4
    ShufPs(c.xmm[2], c.xmm[4], 0xAAu);  // 0002647C shufps xmm2, xmm4, 0xAA
    c.xmm[4] = c.xmm[3];  // 00026480 movaps xmm4, xmm3
    AddPs(c.xmm[4], c.xmm[2]);  // 00026483 addps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 00026486 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 00026489 shufps xmm2, xmm1, 0xAA
    AddPs(c.xmm[3], c.xmm[2]);  // 0002648D addps xmm3, xmm2
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00026490 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00026494 shufps xmm0, xmm0, 0x00
    ShufPs(c.xmm[3], c.xmm[4], 0x10u);  // 00026498 shufps xmm3, xmm4, 0x10
    ShufPs(c.xmm[0], c.xmm[5], 0x00u);  // 0002649C shufps xmm0, xmm5, 0x00
    ShufPs(c.xmm[3], c.xmm[0], 0x88u);  // 000264A0 shufps xmm3, xmm0, 0x88
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000264A4 fdivr [0x0083EB24]
    FstpF(c, c.esp + 0xCu);  // 000264AA fstp [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 000264AE movss xmm1, dword ptr [esp+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000264B4 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[3], c.xmm[1]);  // 000264B8 mulps xmm3, xmm1
    M128(c.eax) = c.xmm[3];  // 000264BB movaps [eax], xmm3
    c.esp = c.ebp;  // 000264BE mov esp, ebp
    c.ebp = Pop(c);  // 000264C0 pop ebp
    return Ret(c);  // 000264C1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000262A0) { decomp::exact::Quat_FromAxis3(ctx); }
