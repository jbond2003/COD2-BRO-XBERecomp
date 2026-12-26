// script/g_scr_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Scr_Acos (000139E0)
// acos and asin of x through the game's C library (the result stays on the x87 stack)
void Scr_Acos(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 000139E0 fld [esp+0x04]
    CallAt(c, 0x001F0FF4, 0x000139E9);  // 000139E4 call 0x001F0FF4
    return Ret(c);  // 000139E9 ret
}

// Scr_Atan2 (00013A10)
// atan2(y, x) without the C library: 0 when |y| + |x| is 0; otherwise the smaller of |y|, |x| over their length,
// a series below 0.5 and the half-angle form above, turned into the right quadrant
void Scr_Atan2(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 00013A10 sub esp, 0x0C
    x87_push(c, double(F(c.esp + 0x14u)));  // 00013A13 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00013A17 fabs
    FstpF(c, c.esp + 0x4u);  // 00013A19 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00013A1D fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00013A21 fabs
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00013A23 fst [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013A26 fadd [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00013A2A fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00013A30 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00013A32 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00013A34 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00013A38 jp 0x00013A44
        x87_push(c, double(F(0x83EAFCu)));  // 00013A3A fld [0x0083EAFC]
        c.esp = c.esp + 0xCu;  // 00013A40 add esp, 0x0C
        return Ret(c);  // 00013A43 ret
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 00013A44 fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp));  // 00013A48 movss xmm0, dword ptr [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013A4D fmul [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00013A51 movss xmm1, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    x87_push(c, double(F(c.esp + 0x14u)));  // 00013A5A fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013A5E fmul [esp+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00013A62 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00013A64 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013A66 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x8u);  // 00013A6C fstp [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 00013A70 movss xmm4, dword ptr [esp+0x08]
    if (fa > fb) {  // 00013A76 jbe 0x00013B5F
        LoadSS(c, 0, R32(0x83EB24u));  // 00013A7C movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00013A84 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp, c.xmm[4].u[0]);  // 00013A8B movss [esp], xmm4
        if (fa > fb) {  // 00013A90 jbe 0x00013AE3
            c.xmm[3] = c.xmm[4];  // 00013A92 movaps xmm3, xmm4
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00013A95 mulss xmm3, xmm4
            c.xmm[0] = c.xmm[3];  // 00013A99 movaps xmm0, xmm3
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00013A9C mulss xmm0, xmm4
            c.xmm[2] = c.xmm[0];  // 00013AA0 movaps xmm2, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 00013AA3 mulss xmm0, [0x0083EE9C]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00013AAB mulss xmm2, xmm3
            c.xmm[1] = c.xmm[2];  // 00013AAF movaps xmm1, xmm2
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE98u));  // 00013AB2 mulss xmm2, [0x0083EE98]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00013ABA mulss xmm1, xmm3
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE94u));  // 00013ABE mulss xmm1, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00013AC6 addss xmm1, xmm2
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00013ACA addss xmm1, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 00013ACE movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00013AD6 addss xmm1, xmm4
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00013ADA subss xmm0, xmm1
            goto loc_00013C22;  // 00013ADE jmp 0x00013C22
        }
        x87_push(c, double(F(0x83EB20u)));  // 00013AE3 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013AE9 fsub [esp]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013AEC fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00013AF2 fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00013AF4 fsqrt
        FstpF(c, c.esp);  // 00013AF6 fstp [esp]
        LoadSS(c, 3, R32(c.esp));  // 00013AF9 movss xmm3, dword ptr [esp]
        c.xmm[4] = c.xmm[3];  // 00013AFE movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00013B01 mulss xmm4, xmm3
        c.xmm[0] = c.xmm[4];  // 00013B05 movaps xmm0, xmm4
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00013B08 mulss xmm0, xmm3
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 00013B0C mulss xmm3, [0x0083EBA8]
        c.xmm[2] = c.xmm[0];  // 00013B14 movaps xmm2, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 00013B17 mulss xmm0, [0x0083EE90]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00013B1F mulss xmm2, xmm4
        c.xmm[1] = c.xmm[2];  // 00013B23 movaps xmm1, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED2Cu));  // 00013B26 mulss xmm2, [0x0083ED2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00013B2E mulss xmm1, xmm4
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE8Cu));  // 00013B32 mulss xmm1, [0x0083EE8C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00013B3A subss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00013B3E subss xmm1, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 00013B42 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00013B4A subss xmm1, xmm3
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EE88u));  // 00013B4E addss xmm1, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00013B56 subss xmm0, xmm1
        goto loc_00013C22;  // 00013B5A jmp 0x00013C22
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00013B5F mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00013B63 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp, c.xmm[4].u[0]);  // 00013B6E movss [esp], xmm4
    if (fa > fb) {  // 00013B73 jbe 0x00013BB7
        c.xmm[3] = c.xmm[4];  // 00013B75 movaps xmm3, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00013B78 mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 00013B7C movaps xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00013B7F mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 00013B83 movaps xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE9Cu));  // 00013B86 mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00013B8E mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 00013B92 movaps xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE98u));  // 00013B95 mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00013B9D mulss xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE94u));  // 00013BA1 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00013BA9 addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00013BAD addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00013BB1 addss xmm0, xmm4
        goto loc_00013C22;  // 00013BB5 jmp 0x00013C22
    }
    x87_push(c, double(F(0x83EB20u)));  // 00013BB7 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013BBD fsub [esp]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00013BC0 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00013BC6 fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00013BC8 fsqrt
    FstpF(c, c.esp);  // 00013BCA fstp [esp]
    LoadSS(c, 3, R32(c.esp));  // 00013BCD movss xmm3, dword ptr [esp]
    c.xmm[4] = c.xmm[3];  // 00013BD2 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00013BD5 mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 00013BD9 movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00013BDC mulss xmm1, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 00013BE0 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 00013BE8 movaps xmm2, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE90u));  // 00013BEB mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00013BF3 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 00013BF7 movaps xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED2Cu));  // 00013BFA mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00013C02 mulss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE8Cu));  // 00013C06 mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00013C0E subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00013C12 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00013C16 subss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE88u));  // 00013C1A addss xmm0, [0x0083EE88]
loc_00013C22:
    c.xmm[1] = X86Xmm{};  // 00013C22 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x14u);
    W32(c.esp, c.xmm[0].u[0]);  // 00013C2A movss [esp], xmm0
    if (fa > fb) {  // 00013C2F jbe 0x00013C45
        LoadSS(c, 2, R32(0x83ED00u));  // 00013C31 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00013C39 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 00013C3D movaps xmm0, xmm2
        W32(c.esp, c.xmm[0].u[0]);  // 00013C40 movss [esp], xmm0
    }
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 00013C4A jbe 0x00013C55
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00013C4C subss xmm1, xmm0
        W32(c.esp, c.xmm[1].u[0]);  // 00013C50 movss [esp], xmm1
    }
    x87_push(c, double(F(c.esp)));  // 00013C55 fld [esp]
    c.esp = c.esp + 0xCu;  // 00013C58 add esp, 0x0C
    return Ret(c);  // 00013C5B ret
}

// Scr_Closer (00013FA0)
// whether c is farther from a than b is: |a - c|^2 > |a - b|^2 (SSE; false when either is not a number)
void Scr_Closer(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00013FA0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00013FA4 mov ecx, [esp+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00013FA8 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);  // 00013FAD subss xmm2, [ecx+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00013FB2 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 00013FB7 subss xmm0, [ecx+0x08]
    LoadSS(c, 1, R32(c.eax));  // 00013FBC movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 00013FC0 subss xmm1, [ecx]
    c.ecx = R32(c.esp + 0xCu);  // 00013FC4 mov ecx, [esp+0x0C]
    c.xmm[3] = c.xmm[2];  // 00013FC8 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00013FCB mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 00013FCF movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00013FD2 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00013FD6 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x8u);  // 00013FDB subss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00013FE0 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00013FE4 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 00013FE8 movss xmm3, dword ptr [eax+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x4u);  // 00013FED subss xmm3, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00013FF2 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 00013FF6 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx);  // 00013FFA subss xmm2, [ecx]
    c.xmm[4] = c.xmm[3];  // 00013FFE movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00014001 mulss xmm4, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 00014005 mulss xmm1, xmm1
    c.xmm[3] = c.xmm[2];  // 00014009 movaps xmm3, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0001400C addss xmm1, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00014010 mulss xmm3, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00014014 addss xmm1, xmm3
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0001401B jbe 0x00014023
        c.eax = 0x1u;  // 0001401D mov eax, 0x01
        return Ret(c);  // 00014022 ret
    }
    c.eax = 0u;  // 00014023 xor eax, eax
    return Ret(c);  // 00014025 ret
}

// Scr_FloatToInt (0011A750)
// a script float as an int, truncated; the script's undefined float becomes its undefined int
void Scr_FloatToInt(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0011A750 movss xmm0, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0011A75D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0011A761 jnp 0x0011A76C
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0011A763 cvttss2si eax, xmm0
        W32(c.ecx, c.eax);  // 0011A767 mov [ecx], eax
        return Ret(c, 0x4);  // 0011A769 ret 0x04
    }
    c.eax = R32(0x922EC0u);  // 0011A76C mov eax, [0x00922EC0]
    W32(c.ecx, c.eax);  // 0011A771 mov [ecx], eax
    c.eax = R32(0x922EC0u);  // 0011A773 mov eax, [0x00922EC0]
    return Ret(c, 0x4);  // 0011A778 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000139E0) { decomp::exact::Scr_Acos(ctx); }
DECOMP_FUNC(00013A10) { decomp::exact::Scr_Atan2(ctx); }
DECOMP_FUNC(00013FA0) { decomp::exact::Scr_Closer(ctx); }
DECOMP_FUNC(0011A750) { decomp::exact::Scr_FloatToInt(ctx); }
