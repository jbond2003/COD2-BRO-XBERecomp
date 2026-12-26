// game/bg_pmove: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// PM_ReduceWalkSpeed (002CDFF0)
// walking: the velocity's length (on the x87) less 0x0083eb5c; at or below 0x0083eafc the velocity stopped, else the
// velocity (its four floats ps +0x10..+0x1c) normalized by its SSE length (rsqrtss and one Newton step with the
// constants 0x0082e660/0x0082e670; none when it is 0x0082e680) and scaled back to that speed
void PM_ReduceWalkSpeed(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002CDFF0 push ebp
    c.ebp = c.esp;  // 002CDFF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CDFF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 002CDFF6 sub esp, 0x30
    c.eax = R32(0x95FFACu);  // 002CDFF9 mov eax, [0x0095FFAC]
    if (c.eax == 0) goto loc_002CE14F;  // 002CE000 jz 0x002CE14F
    c.ecx = R32(0x92EFF4u);  // 002CE006 mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002CE00C mov edx, [ecx]
    x87_push(c, double(F(c.edx + 0x18u)));  // 002CE00E fld [edx+0x18]
    x87_push(c, double(F(c.edx + 0x14u)));  // 002CE011 fld [edx+0x14]
    x87_push(c, double(F(c.edx + 0x10u)));  // 002CE014 fld [edx+0x10]
    { double v = ST(c, 0); x87_push(c, v); }  // 002CE017 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002CE019 fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 002CE01B fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002CE01D fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002CE01F faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 002CE021 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002CE023 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002CE025 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002CE027 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 002CE029 fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CE02B fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CE02D fstp st0
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE02F fsub [0x0083EB5C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002CE035 fst [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002CE039 fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002CE03F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CE041 fstp st0
    if (da >= db) {  // 002CE043 jb 0x002CE05F
        c.xmm[0] = X86Xmm{};  // 002CE045 xorps xmm0, xmm0
        W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002CE048 movss [edx+0x18], xmm0
        c.eax = R32(c.ecx);  // 002CE04D mov eax, [ecx]
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002CE04F movss [eax+0x14], xmm0
        c.ecx = R32(c.ecx);  // 002CE054 mov ecx, [ecx]
        W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 002CE056 movss [ecx+0x10], xmm0
        c.esp = c.ebp;  // 002CE05B mov esp, ebp
        c.ebp = Pop(c);  // 002CE05D pop ebp
        return Ret(c);  // 002CE05E ret
    }
    c.xmm[0] = M128(c.edx + 0x10u);  // 002CE05F movaps xmm0, [edx+0x10]
    MulPs(c.xmm[0], c.xmm[0]);  // 002CE063 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002CE066 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002CE069 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002CE06C shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002CE070 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CE074 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CE078 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 002CE07C movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CE086 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 002CE08B jnz 0x002CE0AF
        c.eax = R32(c.esp + 0x20u);  // 002CE08D mov eax, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 002CE091 mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x24u);  // 002CE095 mov eax, [esp+0x24]
        W32(c.esp + 0x14u, c.eax);  // 002CE099 mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x28u);  // 002CE09D mov eax, [esp+0x28]
        W32(c.esp + 0x18u, c.eax);  // 002CE0A1 mov [esp+0x18], eax
        c.eax = R32(c.esp + 0x2Cu);  // 002CE0A5 mov eax, [esp+0x2C]
        W32(c.esp + 0x1Cu, c.eax);  // 002CE0A9 mov [esp+0x1C], eax
        goto loc_002CE0ED;  // 002CE0AD jmp 0x002CE0ED
    }
    c.xmm[2] = M128(0x82E670u);  // 002CE0AF movaps xmm2, [0x0082E670]
    M128(c.esp + 0x20u) = c.xmm[0];  // 002CE0B6 movaps [esp+0x20], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002CE0BB rsqrtss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002CE0BF movss [esp+0x20], xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 002CE0C5 movaps xmm1, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CE0CA mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002CE0CE movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002CE0D1 mulss xmm3, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002CE0D5 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002CE0DC subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CE0E0 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CE0E4 mulss xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 002CE0E8 movaps [esp+0x10], xmm1
loc_002CE0ED:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002CE0ED movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002CE0FA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CE0FE jnp 0x002CE11A
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002CE100 movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002CE104 shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 002CE108 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 002CE10B shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.edx + 0x10u);  // 002CE10F movaps xmm0, [edx+0x10]
        DivPs(c.xmm[0], c.xmm[1]);  // 002CE113 divps xmm0, xmm1
        M128(c.edx + 0x10u) = c.xmm[0];  // 002CE116 movaps [edx+0x10], xmm0
    }
    c.eax = R32(c.ecx);  // 002CE11A mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002CE11C movss xmm0, dword ptr [esp+0x0C]
    c.xmm[1] = c.xmm[0];  // 002CE122 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 002CE125 mulss xmm1, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002CE12A movss [eax+0x10], xmm1
    c.eax = R32(c.ecx);  // 002CE12F mov eax, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002CE131 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CE136 mulss xmm1, xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002CE13A movss [eax+0x14], xmm1
    c.ecx = R32(c.ecx);  // 002CE13F mov ecx, [ecx]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 002CE141 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CE146 mulss xmm1, xmm0
    W32(c.ecx + 0x18u, c.xmm[1].u[0]);  // 002CE14A movss [ecx+0x18], xmm1
loc_002CE14F:
    c.esp = c.ebp;  // 002CE14F mov esp, ebp
    c.ebp = Pop(c);  // 002CE151 pop ebp
    return Ret(c);  // 002CE152 ret
}

// PM_CheckProneTurn (002E2E40)
// whether the prone feet fit with the body turned to yaw: the yaw moved back toward ps +0xa0 by the part of the turn
// (as a short angle) over 0x0083eed4, normalized to 0..360, and BG_CheckProneFeet (0x002dc6f0, 30 units) with the
// trace argument and an angle limit lerped between 0x0083eb3c and 0x0083ef1c by that part, on the x87
void PM_CheckProneTurn(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E2E40 push ebp
    c.ebp = c.esp;  // 002E2E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E2E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002E2E46 sub esp, 0x10
    LoadSS(c, 3, R32(0x83EBCCu));  // 002E2E49 movss xmm3, dword ptr [0x0083EBCC]
    c.xmm[1] = c.xmm[0];  // 002E2E51 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0xA0u);  // 002E2E54 subss xmm1, [eax+0xA0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBD8u));  // 002E2E5C mulss xmm1, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002E2E64 cvttss2si ecx, xmm1
    c.ecx = c.ecx & 0xFFFFu;  // 002E2E68 and ecx, 0xFFFF
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 002E2E6E cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBD4u));  // 002E2E72 mulss xmm2, [0x0083EBD4]
    fa = c.xmm[2].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002E2E81 movss [esp+0x04], xmm2
    if (fa > fb) {  // 002E2E87 jbe 0x002E2E93
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002E2E89 subss xmm2, xmm3
        W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002E2E8D movss [esp+0x04], xmm2
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 002E2E93 fld [esp+0x04]
    LoadSS(c, 1, R32(0x83EB20u));  // 002E2E97 movss xmm1, dword ptr [0x0083EB20]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E2E9F fabs
    FstpF(c, c.esp + 0x8u);  // 002E2EA1 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002E2EA5 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EED4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E2EA9 fdiv [0x0083EED4]
    FstpF(c, c.esp + 0x8u);  // 002E2EAF fstp [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x8u);  // 002E2EB3 subss xmm1, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002E2EB9 movss [esp+0x0C], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E2EBF mulss xmm1, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E2EC3 subss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 002E2EC7 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002E2ECD movss [esp+0x04], xmm0
    if (!(fa > fb)) goto loc_002E2EE0;  // 002E2ED3 jbe 0x002E2EE0
loc_002E2ED5:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E2ED5 addss xmm0, xmm3
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002E2ED5;  // 002E2EDC jnbe 0x002E2ED5
    goto loc_002E2EEE;  // 002E2EDE jmp 0x002E2EEE
loc_002E2EE0:
    if (!(c.xmm[0].f[0] >= c.xmm[3].f[0])) goto loc_002E2EF4;  // 002E2EE3 jb 0x002E2EF4
loc_002E2EE5:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002E2EE5 subss xmm0, xmm3
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002E2EE5;  // 002E2EEC jnb 0x002E2EE5
loc_002E2EEE:
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002E2EEE movss [esp+0x04], xmm0
loc_002E2EF4:
    x87_push(c, double(F(c.esp + 0xCu)));  // 002E2EF4 fld [esp+0x0C]
    c.edx = R32(c.eax + 0x60u);  // 002E2EF8 mov edx, [eax+0x60]
    { uint32_t ea = (uint32_t)(0x83EB3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E2EFB fmul [0x0083EB3C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002E2F01 fld [esp+0x08]
    W32(c.esp + 0x8u, c.edx);  // 002E2F05 mov [esp+0x08], edx
    { uint32_t ea = (uint32_t)(0x83EF1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E2F09 fmul [0x0083EF1C]
    c.edx = R32(c.ebp + 0x8u);  // 002E2F0F mov edx, [ebp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002E2F12 faddp st1, st0
    FstpF(c, c.esp + 0xCu);  // 002E2F14 fstp [esp+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 002E2F18 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002E2F1C push ecx
    Push(c, c.edx);  // 002E2F1D push edx
    c.ecx = c.eax + 0x4E0u;  // 002E2F1E lea ecx, [eax+0x4E0]
    Push(c, c.ecx);  // 002E2F24 push ecx
    c.edx = c.eax + 0x4DCu;  // 002E2F25 lea edx, [eax+0x4DC]
    Push(c, c.edx);  // 002E2F2B push edx
    c.edx = R32(c.esp + 0x14u);  // 002E2F2C mov edx, [esp+0x14]
    c.ecx = c.eax + 0x4D8u;  // 002E2F30 lea ecx, [eax+0x4D8]
    Push(c, c.ecx);  // 002E2F36 push ecx
    Push(c, c.edx);  // 002E2F37 push edx
    Push(c, 0x41F00000u);  // 002E2F38 push 0x41F00000
    Push(c, c.eax);  // 002E2F3D push eax
    c.eax = R32(c.eax + 0x7Cu);  // 002E2F3E mov eax, [eax+0x7C]
    Push(c, c.eax);  // 002E2F41 push eax
    c.eax = 0u;  // 002E2F42 xor eax, eax
    CallAt(c, 0x002DC6F0, 0x002E2F49);  // 002E2F44 call 0x002DC6F0
    c.esp = c.esp + 0x24u;  // 002E2F49 add esp, 0x24
    c.esp = c.ebp;  // 002E2F4C mov esp, ebp
    c.ebp = Pop(c);  // 002E2F4E pop ebp
    return Ret(c);  // 002E2F4F ret
}

// PM_BeginWeaponReload (002EE940)
// a reload begun from ready, firing or rechambering with a real weapon: with a reload start animation (def +0x708
// and +0x5fc) legs 0xd, the start's time, state 7 and event 0x9b, then its delay; else PM_StartReload
void PM_BeginWeaponReload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002EE940;
loc_002BC490:
    c.eax = R32(0x92EFF4u);  // 002BC490 mov eax, [0x0092EFF4]
    Push(c, c.esi);  // 002BC495 push esi
    Push(c, c.edi);  // 002BC496 push edi
    c.edi = R32(c.eax);  // 002BC497 mov edi, [eax]
    c.eax = R32(c.edi + 0x84u);  // 002BC499 mov eax, [edi+0x84]
    if (c.eax == 0x7u) goto loc_002BC4F9;  // 002BC4A2 jz 0x002BC4F9
    if (c.eax == 0x8u) goto loc_002BC4F9;  // 002BC4A7 jz 0x002BC4F9
    c.ecx = R32(c.edi + 0x80u);  // 002BC4A9 mov ecx, [edi+0x80]
    c.edx = R32(0x95F4D8u);  // 002BC4AF mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 002BC4B5 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x5A0u);  // 002BC4B8 mov ecx, [eax+0x5A0]
    c.eax = R32(c.edi + c.ecx * 4 + 0x280u);  // 002BC4BE mov eax, [edi+ecx*4+0x280]
    ua = c.eax;
    c.esi = R32(0x960020u);  // 002BC4C7 mov esi, [0x00960020]
    if (ua != 0) goto loc_002BC4E1;  // 002BC4CD jnz 0x002BC4E1
    c.eax = R32(c.esi + 0x94u);  // 002BC4CF mov eax, [esi+0x94]
    if (c.eax != 0) goto loc_002BC4E1;  // 002BC4D7 jnz 0x002BC4E1
    c.eax = R32(c.esi + 0x5F4u);  // 002BC4D9 mov eax, [esi+0x5F4]
    goto loc_002BC4E7;  // 002BC4DF jmp 0x002BC4E7
loc_002BC4E1:
    c.eax = R32(c.esi + 0x5F0u);  // 002BC4E1 mov eax, [esi+0x5F0]
loc_002BC4E7:
    c.ecx = R32(c.esi + 0x5F8u);  // 002BC4E7 mov ecx, [esi+0x5F8]
    if (c.ecx == 0) goto loc_002BC519;  // 002BC4EF jz 0x002BC519
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_002BC519;  // 002BC4F3 jnl 0x002BC519
    c.eax = c.ecx;  // 002BC4F5 mov eax, ecx
    goto loc_002BC519;  // 002BC4F7 jmp 0x002BC519
loc_002BC4F9:
    c.esi = R32(0x960020u);  // 002BC4F9 mov esi, [0x00960020]
    c.eax = R32(c.esi + 0x600u);  // 002BC4FF mov eax, [esi+0x600]
    if (c.eax != 0) {  // 002BC507 jz 0x002BC517
        c.ecx = R32(c.esi + 0x5FCu);  // 002BC509 mov ecx, [esi+0x5FC]
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002BC519;  // 002BC511 jl 0x002BC519
        c.eax = c.ecx;  // 002BC513 mov eax, ecx
        goto loc_002BC519;  // 002BC515 jmp 0x002BC519
    }
    c.eax = 0u;  // 002BC517 xor eax, eax
loc_002BC519:
    c.ecx = R32(c.esi + 0x6D8u);  // 002BC519 mov ecx, [esi+0x6D8]
    if (c.ecx == 0) goto loc_002BC564;  // 002BC521 jz 0x002BC564
    c.edx = R32(c.edi + 0x80u);  // 002BC523 mov edx, [edi+0x80]
    Push(c, c.ebx);  // 002BC529 push ebx
    c.ecx = c.edx;  // 002BC52A mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002BC52C and ecx, 0x1F
    c.ebx = 0x1u;  // 002BC52F mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 002BC534 shl ebx, cl
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002BC536 sar edx, 0x05
    ua = R32(c.edi + c.edx * 4 + 0x400u); ub = c.ebx;
    c.ebx = Pop(c);  // 002BC540 pop ebx
    if ((ua & ub) == 0) goto loc_002BC564;  // 002BC541 jz 0x002BC564
    if (c.eax == 0) {  // 002BC545 jnz 0x002BC54A
        c.eax = R32(c.edi + 0x34u);  // 002BC547 mov eax, [edi+0x34]
    }
    c.esi = R32(c.esi + 0x5E4u);  // 002BC54A mov esi, [esi+0x5E4]
    if (int32_t(c.esi) < int32_t(c.eax)) c.eax = c.esi;  // 002BC552 cmovl eax, esi
    if (c.eax != 0) goto loc_002BC568;  // 002BC557 jnz 0x002BC568
    c.eax = 0x1u;  // 002BC559 mov eax, 0x01
    W32(c.edi + 0x38u, c.eax);  // 002BC55E mov [edi+0x38], eax
    c.edi = Pop(c);  // 002BC561 pop edi
    c.esi = Pop(c);  // 002BC562 pop esi
    return Ret(c);  // 002BC563 ret
loc_002BC564:
    if (c.eax == 0) goto loc_002BC56B;  // 002BC566 jz 0x002BC56B
loc_002BC568:
    W32(c.edi + 0x38u, c.eax);  // 002BC568 mov [edi+0x38], eax
loc_002BC56B:
    c.edi = Pop(c);  // 002BC56B pop edi
    c.esi = Pop(c);  // 002BC56C pop esi
    return Ret(c);  // 002BC56D ret
loc_002EE940:
    Push(c, c.esi);  // 002EE940 push esi
    c.esi = R32(0x92EFF4u);  // 002EE941 mov esi, [0x0092EFF4]
    c.ecx = R32(c.esi);  // 002EE947 mov ecx, [esi]
    c.eax = R32(c.ecx + 0x84u);  // 002EE949 mov eax, [ecx+0x84]
    if (c.eax == 0) goto loc_002EE961;  // 002EE951 jz 0x002EE961
    if (c.eax == 0x3u) goto loc_002EE961;  // 002EE956 jz 0x002EE961
    if (c.eax != 0x4u) goto loc_002EE9F3;  // 002EE95B jnz 0x002EE9F3
loc_002EE961:
    c.ecx = R32(c.ecx + 0x80u);  // 002EE961 mov ecx, [ecx+0x80]
    if (c.ecx == 0) goto loc_002EE9F3;  // 002EE969 jz 0x002EE9F3
    if (int32_t(c.ecx) > int32_t(R32(0x95F4D4u))) goto loc_002EE9F3;  // 002EE975 jnle 0x002EE9F3
    c.eax = R32(0x960020u);  // 002EE977 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x708u);  // 002EE97C mov ecx, [eax+0x708]
    if (c.ecx == 0) goto loc_002EE9ED;  // 002EE984 jz 0x002EE9ED
    c.ecx = R32(c.eax + 0x5FCu);  // 002EE986 mov ecx, [eax+0x5FC]
    if (c.ecx == 0) goto loc_002EE9ED;  // 002EE98E jz 0x002EE9ED
    c.ecx = 0xDu;  // 002EE990 mov ecx, 0x0D
    CallAt(c, 0x002AC7E0, 0x002EE99A);  // 002EE995 call 0x002AC7E0
    c.ecx = R32(0x960020u);  // 002EE99A mov ecx, [0x00960020]
    c.edx = R32(c.ecx + 0x5FCu);  // 002EE9A0 mov edx, [ecx+0x5FC]
    c.eax = R32(c.esi);  // 002EE9A6 mov eax, [esi]
    W32(c.eax + 0x34u, c.edx);  // 002EE9A8 mov [eax+0x34], edx
    c.eax = R32(c.esi);  // 002EE9AB mov eax, [esi]
    W32(c.eax + 0x84u, 0x7u);  // 002EE9AD mov dword ptr [eax+0x84], 0x07
    c.eax = R32(c.esi);  // 002EE9B7 mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002EE9B9 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002EE9BF and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x9Bu);  // 002EE9C2 mov dword ptr [eax+ecx*4+0xC8], 0x9B
    c.edx = R32(c.eax + 0xC4u);  // 002EE9CD mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EE9D3 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002EE9D6 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EE9E1 inc [eax+0xC4]
    c.esi = Pop(c);  // 002EE9E7 pop esi
    goto loc_002BC490;  // 002EE9E8 jmp 0x002BC490
loc_002EE9ED:
    c.esi = Pop(c);  // 002EE9ED pop esi
    return Jump(c, 0x002EC2E0);  // 002EE9EE jmp 0x002EC2E0
loc_002EE9F3:
    c.esi = Pop(c);  // 002EE9F3 pop esi
    return Ret(c);  // 002EE9F4 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002CDFF0) { decomp::exact::PM_ReduceWalkSpeed(ctx); }
DECOMP_FUNC(002E2E40) { decomp::exact::PM_CheckProneTurn(ctx); }
DECOMP_FUNC(002EE940) { decomp::exact::PM_BeginWeaponReload(ctx); }
