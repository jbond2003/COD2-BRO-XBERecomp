// collision/cm: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// WindingArea (002B2260)
// WindingArea: a winding's (numpoints, then its points) area: half the length of the cross product of each fan
// triangle's two edges from point 0, summed on the x87 at the game's precision and stored as a float each step
void WindingArea(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002B2260 sub esp, 0x0C
    c.eax = R32(c.edi);  // 002B2263 mov eax, [edi]
    ua = c.eax; ub = 0x2u;
    c.xmm[0] = X86Xmm{};  // 002B2268 xorps xmm0, xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 002B226B movss [esp], xmm0
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B233C;  // 002B2270 jle 0x002B233C
    Push(c, c.ebx);  // 002B2276 push ebx
    Push(c, c.esi);  // 002B2277 push esi
    c.esi = c.edi + 0x14u;  // 002B2278 lea esi, [edi+0x14]
    c.ebx = c.eax - 0x2u;  // 002B227B lea ebx, [eax-0x02]
    // 002B227E mov edi, edi (filler)
loc_002B2280:
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 002B2280 movss xmm0, dword ptr [esi+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 002B2285 subss xmm0, [edi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002B228A movss xmm2, dword ptr [esi+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0xCu);  // 002B228F subss xmm2, [edi+0x0C]
    LoadSS(c, 6, R32(c.esi));  // 002B2294 movss xmm6, dword ptr [esi]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.edi + 0x8u);  // 002B2298 subss xmm6, [edi+0x08]
    LoadSS(c, 7, R32(c.esi + 0x4u));  // 002B229D movss xmm7, dword ptr [esi+0x04]
    c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.edi + 0xCu);  // 002B22A2 subss xmm7, [edi+0x0C]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002B22A7 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4u);  // 002B22AC subss xmm1, [edi+0x04]
    LoadSS(c, 5, R32(c.esi - 0x4u));  // 002B22B1 movss xmm5, dword ptr [esi-0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.edi + 0x4u);  // 002B22B6 subss xmm5, [edi+0x04]
    c.xmm[4] = c.xmm[0];  // 002B22BB movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 002B22BE mulss xmm4, xmm7
    c.xmm[3] = c.xmm[2];  // 002B22C2 movaps xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002B22C5 mulss xmm0, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002B22C9 mulss xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002B22CD subss xmm3, xmm4
    c.xmm[4] = c.xmm[1];  // 002B22D1 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002B22D4 mulss xmm1, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002B22D8 subss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002B22DC movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B22DF mulss xmm1, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 002B22E3 mulss xmm4, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002B22E7 mulss xmm2, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002B22EB subss xmm4, xmm2
    c.xmm[0] = c.xmm[4];  // 002B22EF movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002B22F2 mulss xmm0, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B22F6 addss xmm1, xmm0
    c.xmm[0] = c.xmm[3];  // 002B22FA movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B22FD mulss xmm0, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2301 addss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002B2305 movss [esp+0x0C], xmm1
    x87_push(c, double(F(c.esp + 0xCu)));  // 002B230B fld [esp+0x0C]
    CallAt(c, 0x0033ACF4, 0x002B2314);  // 002B230F call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002B2314 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B2318 fld [esp+0x10]
    c.esi = c.esi + 0xCu;  // 002B231C add esi, 0x0C
    c.ebx = c.ebx - 1u;  // 002B231F dec ebx
    ua = c.ebx;
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B2320 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B2326 fadd [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 002B232A fstp [esp+0x08]
    if (ua != 0) goto loc_002B2280;  // 002B232E jnz 0x002B2280
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B2334 movss xmm0, dword ptr [esp+0x08]
    c.esi = Pop(c);  // 002B233A pop esi
    c.ebx = Pop(c);  // 002B233B pop ebx
loc_002B233C:
    c.esp = c.esp + 0xCu;  // 002B233C add esp, 0x0C
    return Ret(c);  // 002B233F ret
}

// WindingPlane (002B2340)
// WindingPlane: a winding's (esi) plane from its first three points: the normal (edi) the cross product of (p2 - p0)
// and (p1 - p0), normalized unless its length equals 0x0083eafc (then all zero), the distance p0 . normal into dist
void WindingPlane(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 002B2340 sub esp, 0x10
    LoadSS(c, 2, R32(c.esi + 0x20u));  // 002B2343 movss xmm2, dword ptr [esi+0x20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x8u);  // 002B2348 subss xmm2, [esi+0x08]
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 002B234D movss xmm1, dword ptr [esi+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0xCu);  // 002B2352 subss xmm1, [esi+0x0C]
    LoadSS(c, 5, R32(c.esi + 0x14u));  // 002B2357 movss xmm5, dword ptr [esi+0x14]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esi + 0x8u);  // 002B235C subss xmm5, [esi+0x08]
    LoadSS(c, 6, R32(c.esi + 0x18u));  // 002B2361 movss xmm6, dword ptr [esi+0x18]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.esi + 0xCu);  // 002B2366 subss xmm6, [esi+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002B236B movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);  // 002B2370 subss xmm0, [esi+0x04]
    LoadSS(c, 4, R32(c.esi + 0x10u));  // 002B2375 movss xmm4, dword ptr [esi+0x10]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esi + 0x4u);  // 002B237A subss xmm4, [esi+0x04]
    c.xmm[3] = c.xmm[2];  // 002B237F movaps xmm3, xmm2
    c.xmm[7] = c.xmm[1];  // 002B2382 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002B2385 mulss xmm7, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002B2389 mulss xmm2, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002B238D mulss xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 002B2391 subss xmm3, xmm7
    c.xmm[7] = c.xmm[0];  // 002B2395 movaps xmm7, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002B2398 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002B239C subss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002B23A0 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002B23A3 mulss xmm2, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B23A7 movss [esp+0x0C], xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002B23AD movss [edi+0x08], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002B23B2 mulss xmm1, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002B23B6 mulss xmm7, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 002B23BA subss xmm1, xmm7
    c.xmm[0] = c.xmm[1];  // 002B23BE movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B23C1 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002B23C5 addss xmm2, xmm0
    c.xmm[0] = c.xmm[3];  // 002B23C9 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B23CC mulss xmm0, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002B23D0 addss xmm2, xmm0
    W32(c.esp, c.xmm[2].u[0]);  // 002B23D4 movss [esp], xmm2
    x87_push(c, double(F(c.esp)));  // 002B23D9 fld [esp]
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 002B23DC movss [esp+0x04], xmm3
    W32(c.edi, c.xmm[3].u[0]);  // 002B23E2 movss [edi], xmm3
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002B23E6 movss [esp+0x08], xmm1
    W32(c.edi + 0x4u, c.xmm[1].u[0]);  // 002B23EC movss [edi+0x04], xmm1
    CallAt(c, 0x0033ACF4, 0x002B23F6);  // 002B23F1 call 0x0033ACF4
    FstpF(c, c.esp);  // 002B23F6 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002B23F9 fld [esp]
    FstpF(c, c.esp);  // 002B23FC fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002B23FF fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002B2405 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B2408 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B240A fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002B240C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B2410 jnp 0x002B244D
        LoadSS(c, 0, R32(0x83EB20u));  // 002B2412 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 002B241A divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 002B241F movss xmm1, dword ptr [esp+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2425 mulss xmm1, xmm0
        W32(c.edi, c.xmm[1].u[0]);  // 002B2429 movss [edi], xmm1
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 002B242D movss xmm1, dword ptr [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2433 mulss xmm1, xmm0
        W32(c.edi + 0x4u, c.xmm[1].u[0]);  // 002B2437 movss [edi+0x04], xmm1
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 002B243C movss xmm1, dword ptr [esp+0x0C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2442 mulss xmm1, xmm0
        W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002B2446 movss [edi+0x08], xmm1
        goto loc_002B245E;  // 002B244B jmp 0x002B245E
    }
    c.xmm[0] = X86Xmm{};  // 002B244D xorps xmm0, xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002B2450 movss [edi+0x08], xmm0
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002B2455 movss [edi+0x04], xmm0
    W32(c.edi, c.xmm[0].u[0]);  // 002B245A movss [edi], xmm0
loc_002B245E:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002B245E movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 002B2463 mulss xmm0, [edi]
    LoadSS(c, 1, R32(c.esi + 0xCu));  // 002B2467 movss xmm1, dword ptr [esi+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x8u));  // 002B246C mulss xmm1, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 002B2471 mov eax, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B2475 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002B2479 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x4u));  // 002B247E mulss xmm1, [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B2483 addss xmm0, xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 002B2487 movss [eax], xmm0
    c.esp = c.esp + 0x10u;  // 002B248B add esp, 0x10
    return Ret(c);  // 002B248E ret
}

// G_FilterCachedCandidates (00203F60)
// the cached candidates (eax: +0x430 mins, +0x440 maxs, the lists at +0x450 and +0x454) cover the box from the two
// corners (the first two arguments, 16 bytes each, either order) grown by the radius (the third; its height by
// the radius times 0x0083eba8) within the slack at 0x0082e3c0 on x, y and z: then 0x002c6630 filters them into the
// box for the last three arguments, and al is 1. xmm0..xmm3 as the game leaves them
void G_FilterCachedCandidates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00203F60 push ebp
    c.ebp = c.esp;  // 00203F61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00203F63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 00203F66 sub esp, 0x2C
    ua = c.eax;
    Push(c, c.esi);  // 00203F6B push esi
    if (ua == 0) goto loc_00204054;  // 00203F6C jz 0x00204054
    c.edx = R32(c.eax + 0x450u);  // 00203F72 mov edx, [eax+0x450]
    if (c.edx == 0) goto loc_00204054;  // 00203F7A jz 0x00204054
    c.ecx = R32(c.eax + 0x454u);  // 00203F80 mov ecx, [eax+0x454]
    if (c.ecx == 0) goto loc_00204054;  // 00203F88 jz 0x00204054
    c.esi = R32(c.ebp + 0xCu);  // 00203F8E mov esi, [ebp+0x0C]
    c.xmm[2] = M128(c.esi);  // 00203F91 movaps xmm2, [esi]
    c.esi = R32(c.ebp + 0x8u);  // 00203F94 mov esi, [ebp+0x08]
    c.xmm[0] = M128(c.esi);  // 00203F97 movaps xmm0, [esi]
    c.xmm[3] = X86Xmm{};  // 00203F9A xorps xmm3, xmm3
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00203F9D movss [esp+0x18], xmm3
    c.xmm[1] = c.xmm[0];  // 00203FA3 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 00203FA6 maxps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00203FA9 minps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00203FAC movaps xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00203FAF movss xmm0, dword ptr [ebp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00203FB4 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00203FBA movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00203FC0 movss [esp+0x10], xmm0
    c.xmm[3] = M128(c.esp + 0x10u);  // 00203FC6 movaps xmm3, [esp+0x10]
    SubPs(c.xmm[1], c.xmm[3]);  // 00203FCB subps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 00203FCE movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 00203FD1 mulss xmm3, [0x0083EBA8]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00203FD9 movss [esp+0x18], xmm3
    c.xmm[3] = M128(c.eax + 0x440u);  // 00203FDF movaps xmm3, [eax+0x440]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00203FE6 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00203FEC movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00203FF2 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 00203FF8 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[2], c.xmm[0]);  // 00203FFD addps xmm2, xmm0
    c.xmm[0] = M128(0x82E3C0u);  // 00204000 movaps xmm0, [0x0082E3C0]
    M128(c.esp + 0x10u) = c.xmm[2];  // 00204007 movaps [esp+0x10], xmm2
    SubPs(c.xmm[2], c.xmm[3]);  // 0020400C subps xmm2, xmm3
    c.xmm[3] = M128(c.eax + 0x430u);  // 0020400F movaps xmm3, [eax+0x430]
    SubPs(c.xmm[3], c.xmm[1]);  // 00204016 subps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 00204019 maxps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 0020401C cmpps xmm3, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 00204020 movmskps eax, xmm3
    c.eax = c.eax & 0x7u;  // 00204023 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    M128(c.esp + 0x20u) = c.xmm[1];  // 00204028 movaps [esp+0x20], xmm1
    if (ua != ub) goto loc_00204054;  // 0020402D jnz 0x00204054
    c.eax = R32(c.ebp + 0x18u);  // 0020402F mov eax, [ebp+0x18]
    Push(c, c.eax);  // 00204032 push eax
    Push(c, c.edx);  // 00204033 push edx
    c.edx = R32(c.ebp + 0x14u);  // 00204034 mov edx, [ebp+0x14]
    Push(c, c.edx);  // 00204037 push edx
    c.eax = c.esp + 0x1Cu;  // 00204038 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0020403C push eax
    c.eax = R32(c.ebp + 0x1Cu);  // 0020403D mov eax, [ebp+0x1C]
    c.edx = c.esp + 0x30u;  // 00204040 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00204044 push edx
    CallAt(c, 0x002C6630, 0x0020404A);  // 00204045 call 0x002C6630
    c.esp = c.esp + 0x14u;  // 0020404A add esp, 0x14
    SetLow8(c.eax, 0x1u);  // 0020404D mov al, 0x01
    c.esi = Pop(c);  // 0020404F pop esi
    c.esp = c.ebp;  // 00204050 mov esp, ebp
    c.ebp = Pop(c);  // 00204052 pop ebp
    return Ret(c);  // 00204053 ret
loc_00204054:
    SetLow8(c.eax, 0u);  // 00204054 xor al, al
    c.esi = Pop(c);  // 00204056 pop esi
    c.esp = c.ebp;  // 00204057 mov esp, ebp
    c.ebp = Pop(c);  // 00204059 pop ebp
    return Ret(c);  // 0020405A ret
}

// Vec4Normalize (002A3240)
// a 16-byte vector normalized into out: all four lanes times 1 / its length (the squares summed x, y, z, the length
// through the C library's sqrt and kept as a float); a zero length clears out's x, y and z. Returns the length (0 for
// zero) on the x87, and leaves the registers as the game's code does: its 16-aligned frame below a saved ebp (the
// vector at +0x20, the squares with their sum in lane 0 at +0x10, the length at +0xc), the sqrt called from there
// (0x002a328a) with eax, ecx and edx as it leaves them, ah the flags of the sum's compare with 0 (lahf), xmm2 the y
// square in all lanes; then xmm0 1 / length in all lanes and xmm1 the result, or for a zero length xmm0 0 and xmm1 the
// sum in lane 0
void Vec4Normalize(X86Context& c) {
    Push(c, c.ebp);  // 002A3240 push ebp
    c.ebp = c.esp;  // 002A3241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002A3243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 002A3246 sub esp, 0x30
    c.xmm[0] = M128(c.eax);  // 002A3249 movaps xmm0, [eax]
    M128(c.esp + 0x20u) = c.xmm[0];  // 002A324C movaps [esp+0x20], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002A3251 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002A3254 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002A3257 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002A325A shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002A325E shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A3262 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A3266 addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 002A326A movaps [esp+0x10], xmm0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002A326F movss xmm1, dword ptr [esp+0x10]
    c.xmm[0] = X86Xmm{};  // 002A3275 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A327B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A327F jnp 0x002A32BB
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A3281 fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A328A);  // 002A3285 call 0x0033ACF4
        FstpF(c, c.esp + 0xCu);  // 002A328A fstp [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 002A328E fld [esp+0x0C]
        LoadSS(c, 0, R32(0x83EB20u));  // 002A3292 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1] = M128(c.esp + 0x20u);  // 002A329A movaps xmm1, [esp+0x20]
        FstpF(c, c.esp + 0xCu);  // 002A329F fstp [esp+0x0C]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002A32A3 divss xmm0, [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 002A32A9 fld [esp+0x0C]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002A32AD shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 002A32B1 mulps xmm1, xmm0
        M128(c.esi) = c.xmm[1];  // 002A32B4 movaps [esi], xmm1
        c.esp = c.ebp;  // 002A32B7 mov esp, ebp
        c.ebp = Pop(c);  // 002A32B9 pop ebp
        return Ret(c);  // 002A32BA ret
    }
    x87_push(c, double(F(0x83EAFCu)));  // 002A32BB fld [0x0083EAFC]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002A32C1 movss [esi+0x08], xmm0
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002A32C6 movss [esi+0x04], xmm0
    W32(c.esi, c.xmm[0].u[0]);  // 002A32CB movss [esi], xmm0
    c.esp = c.ebp;  // 002A32CF mov esp, ebp
    c.ebp = Pop(c);  // 002A32D1 pop ebp
    return Ret(c);  // 002A32D2 ret
}

// CM_PushPointOutOfBrush (002C6400)
// CM_PushPointOutOfBrush: the shallowest way out of a brush for a sphere: per axis (half size + radius) less
// |point - center| on the x87 (compared unrounded with 0x0083eafc, kept as a float), per side plane -((point . n -
// dist) - radius); any depth below 0 is outside (0). Else out is the point pushed by depth + the skin 0x008fef1c
// along the nearest plane (all four lanes) or, when no plane is nearer than the nearest axis, to that box face on
// the point's side. The answer in al; the rest of eax is what the game left there on each path
void CM_PushPointOutOfBrush(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002C6400 push ebp
    c.ebp = c.esp;  // 002C6401 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C6403 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 002C6406 sub esp, 0x48
    c.xmm[5] = M128(c.esi);  // 002C6409 movaps xmm5, [esi]
    Push(c, c.ebx);  // 002C640C push ebx
    Push(c, c.edi);  // 002C640D push edi
    c.edi = c.eax;  // 002C640E mov edi, eax
    c.eax = c.edi + 0x20u;  // 002C6410 lea eax, [edi+0x20]
    c.ecx = R32(c.eax);  // 002C6413 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002C6415 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002C6418 movss [esp+0x2C], xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002C641E movss [esp+0x28], xmm2
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002C6424 movss [esp+0x24], xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002C642A movss [esp+0x20], xmm2
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C6430 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x20u, c.ecx);  // 002C6435 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C6439 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 002C643C mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002C6440 mov edx, [eax+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002C6443 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002C6447 mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 002C644B movaps xmm1, [esp+0x20]
    c.eax = c.edi + 0x10u;  // 002C6450 lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 002C6453 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002C6455 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002C6458 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C645C mov ecx, [eax+0x08]
    AddPs(c.xmm[1], c.xmm[0]);  // 002C645F addps xmm1, xmm0
    W32(c.esp + 0x24u, c.edx);  // 002C6462 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 002C6466 mov edx, [eax+0x0C]
    M128(c.esp + 0x10u) = c.xmm[1];  // 002C6469 movaps [esp+0x10], xmm1
    W32(c.esp + 0x28u, c.ecx);  // 002C646E mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002C6472 mov [esp+0x2C], edx
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C6476 movaps xmm0, [esp+0x20]
    c.xmm[1] = c.xmm[5];  // 002C647B movaps xmm1, xmm5
    SubPs(c.xmm[1], c.xmm[0]);  // 002C647E subps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 002C6481 movaps [esp+0x30], xmm1
    x87_push(c, double(F(c.esp + 0x30u)));  // 002C6486 fld [esp+0x30]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002C648A fabs
    c.ebx = 0u;  // 002C648C xor ebx, ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C648E fsubr [esp+0x10]
    W32(c.esp + 0x8u, c.ebx);  // 002C6492 mov [esp+0x08], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002C6496 fst [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002C649A fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C64A0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C64A2 fstp st0
    if (da > db) goto loc_002C65CA;  // 002C64A4 jnbe 0x002C65CA
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 002C64AA movss xmm6, dword ptr [esp+0x0C]
    c.ecx = 0x1u;  // 002C64B0 mov ecx, 0x01
    c.eax = 0x4u;  // 002C64B5 mov eax, 0x04
    // 002C64BA lea ebx, [ebx] (filler)
loc_002C64C0:
    x87_push(c, double(F(c.esp + c.eax + 0x30u)));  // 002C64C0 fld [esp+eax*1+0x30]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002C64C4 fabs
    { uint32_t ea = (uint32_t)(c.esp + c.eax + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C64C6 fsubr [esp+eax*1+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002C64CA fst [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002C64CE fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C64D4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C64D6 fstp st0
    if (da > db) goto loc_002C65CA;  // 002C64D8 jnbe 0x002C65CA
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C64DE movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) {  // 002C64E7 jbe 0x002C64F2
        c.xmm[6] = c.xmm[0];  // 002C64E9 movaps xmm6, xmm0
        W32(c.esp + 0x8u, c.ecx);  // 002C64EC mov [esp+0x08], ecx
        c.ebx = c.ecx;  // 002C64F0 mov ebx, ecx
    }
    c.eax = c.eax + 0x4u;  // 002C64F2 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002C64F5 inc ecx
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_002C64C0;  // 002C64F9 jl 0x002C64C0
    c.edx = R32(c.edi + 0x30u);  // 002C64FB mov edx, [edi+0x30]
    c.xmm[3] = X86Xmm{};  // 002C64FE xorps xmm3, xmm3
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 002C6501 or ecx, 0xFFFFFFFF
    c.eax = 0u;  // 002C6504 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_002C65D6;  // 002C6508 jbe 0x002C65D6
    c.ebx = R32(c.edi + 0x34u);  // 002C650E mov ebx, [edi+0x34]
    c.xmm[4] = M128(0x82E620u);  // 002C6511 movaps xmm4, [0x0082E620]
    c.xmm[2].u[0] = c.xmm[2].u[0];  // 002C6518 movss xmm2, xmm2
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002C651C shufps xmm2, xmm2, 0x00
    c.edi = c.ebx;  // 002C6520 mov edi, ebx
loc_002C6522:
    c.xmm[1] = M128(c.edi);  // 002C6522 movaps xmm1, [edi]
    c.xmm[0] = c.xmm[5];  // 002C6525 movaps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 002C6528 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002C652B movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002C652E shufps xmm1, xmm0, 0xAA
    c.xmm[7] = c.xmm[0];  // 002C6532 movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 002C6535 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002C6539 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C653D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edi + 0xCu));  // 002C6541 movss xmm1, dword ptr [edi+0x0C]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002C6546 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002C654A subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002C654E subss xmm0, xmm2
    c.xmm[1] = c.xmm[4];  // 002C6552 movaps xmm1, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 002C6555 xorps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 002C6558 movaps [esp+0x40], xmm1
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002C655D movss xmm0, dword ptr [esp+0x40]
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002C65CA;  // 002C6566 jnbe 0x002C65CA
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) {  // 002C656B jbe 0x002C6572
        c.xmm[6] = c.xmm[0];  // 002C656D movaps xmm6, xmm0
        c.ecx = c.eax;  // 002C6570 mov ecx, eax
    }
    c.eax = c.eax + 1u;  // 002C6572 inc eax
    c.edi = c.edi + 0x10u;  // 002C6573 add edi, 0x10
    if (c.eax < c.edx) goto loc_002C6522;  // 002C6578 jb 0x002C6522
    if (c.ecx == 0xFFFFFFFFu) goto loc_002C65D2;  // 002C657D jz 0x002C65D2
    LoadSS(c, 0, R32(0x8FEF1Cu));  // 002C657F movss xmm0, dword ptr [0x008FEF1C]
    c.eax = R32(c.esi);  // 002C6587 mov eax, [esi]
    c.edx = R32(c.esi + 0x8u);  // 002C6589 mov edx, [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002C658C addss xmm0, xmm6
    c.ecx = c.ecx << 4u;  // 002C6590 shl ecx, 0x04
    c.xmm[1] = M128(c.ecx + c.ebx);  // 002C6593 movaps xmm1, [ecx+ebx*1]
    c.ecx = R32(c.esi + 0x4u);  // 002C6597 mov ecx, [esi+0x04]
    W32(c.esp + 0x20u, c.eax);  // 002C659A mov [esp+0x20], eax
    c.eax = R32(c.esi + 0xCu);  // 002C659E mov eax, [esi+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C65A1 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002C65A5 mulps xmm1, xmm0
    W32(c.esp + 0x24u, c.ecx);  // 002C65A8 mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002C65AC mov ecx, [ebp+0x08]
    W32(c.esp + 0x2Cu, c.eax);  // 002C65AF mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.edx);  // 002C65B3 mov [esp+0x28], edx
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C65B7 movaps xmm0, [esp+0x20]
    AddPs(c.xmm[0], c.xmm[1]);  // 002C65BC addps xmm0, xmm1
    M128(c.ecx) = c.xmm[0];  // 002C65BF movaps [ecx], xmm0
    SetLow8(c.eax, 0x1u);  // 002C65C2 mov al, 0x01
    c.edi = Pop(c);  // 002C65C4 pop edi
    c.ebx = Pop(c);  // 002C65C5 pop ebx
    c.esp = c.ebp;  // 002C65C6 mov esp, ebp
    c.ebp = Pop(c);  // 002C65C8 pop ebp
    return Ret(c);  // 002C65C9 ret
loc_002C65CA:
    SetLow8(c.eax, 0u);  // 002C65CA xor al, al
    c.edi = Pop(c);  // 002C65CC pop edi
    c.ebx = Pop(c);  // 002C65CD pop ebx
    c.esp = c.ebp;  // 002C65CE mov esp, ebp
    c.ebp = Pop(c);  // 002C65D0 pop ebp
    return Ret(c);  // 002C65D1 ret
loc_002C65D2:
    c.ebx = R32(c.esp + 0x8u);  // 002C65D2 mov ebx, [esp+0x08]
loc_002C65D6:
    c.ecx = R32(c.esi);  // 002C65D6 mov ecx, [esi]
    c.eax = R32(c.ebp + 0x8u);  // 002C65D8 mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(0x8FEF1Cu));  // 002C65DB movss xmm0, dword ptr [0x008FEF1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.ebx * 4 + 0x10u));  // 002C65E3 addss xmm0, [esp+ebx*4+0x10]
    fa = c.xmm[3].f[0]; fb = F(c.esp + c.ebx * 4 + 0x30u);
    c.edx = c.eax;  // 002C65EE mov edx, eax
    W32(c.edx, c.ecx);  // 002C65F0 mov [edx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 002C65F2 mov ecx, [esi+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 002C65F5 mov [edx+0x04], ecx
    c.ecx = R32(c.esi + 0x8u);  // 002C65F8 mov ecx, [esi+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 002C65FB mov [edx+0x08], ecx
    c.ecx = R32(c.esi + 0xCu);  // 002C65FE mov ecx, [esi+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 002C6601 mov [edx+0x0C], ecx
    W32(c.esp + c.ebx * 4 + 0x10u, c.xmm[0].u[0]);  // 002C6604 movss [esp+ebx*4+0x10], xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002C660A subss xmm3, xmm0
    if (!(fa > fb)) {  // 002C660E jnbe 0x002C6613
        c.xmm[3] = c.xmm[0];  // 002C6610 movaps xmm3, xmm0
    }
    LoadSS(c, 0, R32(c.esp + c.ebx * 4 + 0x20u));  // 002C6613 movss xmm0, dword ptr [esp+ebx*4+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C6619 addss xmm0, xmm3
    W32(c.eax + c.ebx * 4, c.xmm[0].u[0]);  // 002C661D movss [eax+ebx*4], xmm0
    c.edi = Pop(c);  // 002C6622 pop edi
    SetLow8(c.eax, 0x1u);  // 002C6623 mov al, 0x01
    c.ebx = Pop(c);  // 002C6625 pop ebx
    c.esp = c.ebp;  // 002C6626 mov esp, ebp
    c.ebp = Pop(c);  // 002C6628 pop ebp
    return Ret(c);  // 002C6629 ret
}

// CM_FilterBoxCandidates (002C6630)
// CM_FilterBoxCandidates: the gathered brushes (list +0x800, count +0x804) and triangles (list +0x1000 of {mesh,
// index}, count +0x1004) kept when in the content mask (+8) and their bounds (+0x10 center, +0x20 half size) meet
// the box - for a triangle also its corners' bounds, within the margins at 0x0082e3c0 - up to 0x200 each (packed
// max/min, a not-a-number lane fails). Returns the input triangle count
void CM_FilterBoxCandidates(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002C6630 push ebp
    c.ebp = c.esp;  // 002C6631 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C6633 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 002C6636 sub esp, 0x34
    Push(c, c.ebx);  // 002C6639 push ebx
    Push(c, c.esi);  // 002C663A push esi
    Push(c, c.edi);  // 002C663B push edi
    c.esi = c.eax;  // 002C663C mov esi, eax
    c.eax = R32(c.ebp + 0x18u);  // 002C663E mov eax, [ebp+0x18]
    c.edi = c.ecx;  // 002C6641 mov edi, ecx
    c.ecx = 0u;  // 002C6643 xor ecx, ecx
    W32(c.eax + 0x1004u, c.ecx);  // 002C6645 mov [eax+0x1004], ecx
    W32(c.esi + 0x804u, c.ecx);  // 002C664B mov [esi+0x804], ecx
    c.ebx = R32(c.edi + 0x804u);  // 002C6651 mov ebx, [edi+0x804]
    if (int32_t(c.ebx) <= int32_t(c.ecx)) goto loc_002C66CD;  // 002C6659 jle 0x002C66CD
    goto loc_002C6660;  // 002C665B jmp 0x002C6660
loc_002C6660:
    c.edx = R32(c.edi + 0x800u);  // 002C6660 mov edx, [edi+0x800]
    c.eax = R32(c.edx + c.ecx * 4);  // 002C6666 mov eax, [edx+ecx*4]
    c.edx = R32(c.ebp + 0x10u);  // 002C6669 mov edx, [ebp+0x10]
    if ((R32(c.eax + 0x8u) & c.edx) == 0) goto loc_002C66C8;  // 002C666F jz 0x002C66C8
    c.xmm[0] = M128(c.eax + 0x10u);  // 002C6671 movaps xmm0, [eax+0x10]
    c.xmm[1] = M128(c.eax + 0x20u);  // 002C6675 movaps xmm1, [eax+0x20]
    c.eax = R32(c.ebp + 0x8u);  // 002C6679 mov eax, [ebp+0x08]
    c.xmm[2] = M128(c.eax);  // 002C667C movaps xmm2, [eax]
    c.edx = R32(c.ebp + 0xCu);  // 002C667F mov edx, [ebp+0x0C]
    c.xmm[3] = M128(c.edx);  // 002C6682 movaps xmm3, [edx]
    SubPs(c.xmm[2], c.xmm[0]);  // 002C6685 subps xmm2, xmm0
    SubPs(c.xmm[0], c.xmm[3]);  // 002C6688 subps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002C668B maxps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002C668E cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002C6692 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002C6695 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002C66C8;  // 002C669A jnz 0x002C66C8
    c.eax = R32(c.esi + 0x804u);  // 002C669C mov eax, [esi+0x804]
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C66C8;  // 002C66A7 jnl 0x002C66C8
    c.edx = R32(c.esi + 0x800u);  // 002C66A9 mov edx, [esi+0x800]
    c.edx = c.edx + c.eax * 4;  // 002C66AF lea edx, [edx+eax*4]
    c.eax = c.eax + 1u;  // 002C66B2 inc eax
    ua = c.edx;
    W32(c.esi + 0x804u, c.eax);  // 002C66B5 mov [esi+0x804], eax
    if (ua == 0) goto loc_002C66C8;  // 002C66BB jz 0x002C66C8
    c.eax = R32(c.edi + 0x800u);  // 002C66BD mov eax, [edi+0x800]
    c.eax = R32(c.eax + c.ecx * 4);  // 002C66C3 mov eax, [eax+ecx*4]
    W32(c.edx, c.eax);  // 002C66C6 mov [edx], eax
loc_002C66C8:
    c.ecx = c.ecx + 1u;  // 002C66C8 inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebx)) goto loc_002C6660;  // 002C66CB jl 0x002C6660
loc_002C66CD:
    c.ecx = R32(c.ebp + 0x14u);  // 002C66CD mov ecx, [ebp+0x14]
    c.eax = R32(c.ecx + 0x1004u);  // 002C66D0 mov eax, [ecx+0x1004]
    c.edi = 0u;  // 002C66D6 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 002C66DA mov [esp+0x0C], eax
    if (int32_t(ua) <= 0) goto loc_002C6830;  // 002C66DE jle 0x002C6830
loc_002C66E4:
    c.edx = R32(c.ebp + 0x14u);  // 002C66E4 mov edx, [ebp+0x14]
    c.eax = R32(c.edx + 0x1000u);  // 002C66E7 mov eax, [edx+0x1000]
    c.ecx = R32(c.eax + c.edi * 8);  // 002C66ED mov ecx, [eax+edi*8]
    c.esi = R32(c.ecx + 0x8u);  // 002C66F0 mov esi, [ecx+0x08]
    c.edx = c.eax + c.edi * 8;  // 002C66F3 lea edx, [eax+edi*8]
    c.eax = R32(c.ebp + 0x10u);  // 002C66F6 mov eax, [ebp+0x10]
    if ((c.eax & c.esi) == 0) goto loc_002C6823;  // 002C66FB jz 0x002C6823
    c.eax = R32(c.ebp + 0x8u);  // 002C6701 mov eax, [ebp+0x08]
    c.xmm[2] = M128(c.eax);  // 002C6704 movaps xmm2, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 002C6707 mov eax, [ebp+0x0C]
    c.xmm[0] = M128(c.ecx + 0x10u);  // 002C670A movaps xmm0, [ecx+0x10]
    c.xmm[4] = M128(c.eax);  // 002C670E movaps xmm4, [eax]
    c.xmm[1] = M128(c.ecx + 0x20u);  // 002C6711 movaps xmm1, [ecx+0x20]
    c.xmm[3] = c.xmm[2];  // 002C6715 movaps xmm3, xmm2
    SubPs(c.xmm[3], c.xmm[0]);  // 002C6718 subps xmm3, xmm0
    SubPs(c.xmm[0], c.xmm[4]);  // 002C671B subps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002C671E maxps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002C6721 cmpps xmm0, xmm1, 0x01
    { c.eax = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002C6725 movmskps eax, xmm0
    c.eax = c.eax & 0x7u;  // 002C6728 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002C6823;  // 002C672D jnz 0x002C6823
    c.esi = R32(c.ecx + 0x3Cu);  // 002C6733 mov esi, [ecx+0x3C]
    c.eax = R32(c.edx + 0x4u);  // 002C6736 mov eax, [edx+0x04]
    c.eax = R32(c.esi + c.eax * 4);  // 002C6739 mov eax, [esi+eax*4]
    c.ecx = R32(c.ecx + 0x34u);  // 002C673C mov ecx, [ecx+0x34]
    c.esi = c.eax;  // 002C673F mov esi, eax
    c.esi = c.esi & 0x3Fu;  // 002C6741 and esi, 0x3F
    c.esi = c.esi << 4u;  // 002C6744 shl esi, 0x04
    c.esi = c.esi + c.ecx;  // 002C6747 add esi, ecx
    c.ebx = R32(c.esi);  // 002C6749 mov ebx, [esi]
    W32(c.esp + 0x30u, c.ebx);  // 002C674B mov [esp+0x30], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002C674F mov ebx, [esi+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 002C6752 mov [esp+0x34], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002C6756 mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002C6759 mov esi, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 002C675C mov [esp+0x3C], esi
    c.esi = c.eax;  // 002C6760 mov esi, eax
    c.esi = c.esi >> 6u;  // 002C6762 shr esi, 0x06
    c.eax = c.eax >> 12u;  // 002C6765 shr eax, 0x0C
    c.esi = c.esi & 0x3Fu;  // 002C6768 and esi, 0x3F
    c.eax = c.eax & 0x3Fu;  // 002C676B and eax, 0x3F
    c.esi = c.esi << 4u;  // 002C676E shl esi, 0x04
    c.esi = c.esi + c.ecx;  // 002C6771 add esi, ecx
    c.eax = c.eax << 4u;  // 002C6773 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002C6776 add eax, ecx
    c.ecx = R32(c.eax);  // 002C6778 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ebx);  // 002C677A mov [esp+0x38], ebx
    c.ebx = R32(c.esi);  // 002C677E mov ebx, [esi]
    W32(c.esp + 0x10u, c.ecx);  // 002C6780 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002C6784 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ebx);  // 002C6787 mov [esp+0x20], ebx
    c.ebx = R32(c.esi + 0x4u);  // 002C678B mov ebx, [esi+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002C678E mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C6792 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002C6795 mov eax, [eax+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 002C6798 mov [esp+0x24], ebx
    c.ebx = R32(c.esi + 0x8u);  // 002C679C mov ebx, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002C679F mov esi, [esi+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002C67A2 mov [esp+0x18], ecx
    W32(c.esp + 0x28u, c.ebx);  // 002C67A6 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.esi);  // 002C67AA mov [esp+0x2C], esi
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C67AE movaps xmm0, [esp+0x20]
    W32(c.esp + 0x1Cu, c.eax);  // 002C67B3 mov [esp+0x1C], eax
    c.xmm[3] = M128(c.esp + 0x10u);  // 002C67B7 movaps xmm3, [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 002C67BC movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002C67BF maxps xmm1, xmm3
    c.xmm[5] = c.xmm[1];  // 002C67C2 movaps xmm5, xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 002C67C5 movaps xmm1, [esp+0x30]
    c.xmm[6] = c.xmm[1];  // 002C67CA movaps xmm6, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002C67CD minps xmm0, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 002C67D0 minps xmm1, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = sse_max(a, b); } }  // 002C67D3 maxps xmm6, xmm5
    SubPs(c.xmm[1], c.xmm[4]);  // 002C67D6 subps xmm1, xmm4
    SubPs(c.xmm[2], c.xmm[6]);  // 002C67D9 subps xmm2, xmm6
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002C67DC maxps xmm1, xmm2
    { uint32_t ea = (uint32_t)(0x82E3C0u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002C67DF cmpps xmm1, [0x0082E3C0], 0x01
    { c.ecx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002C67E7 movmskps ecx, xmm1
    c.ecx = c.ecx & 0x7u;  // 002C67EA and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) goto loc_002C6823;  // 002C67F0 jnz 0x002C6823
    c.eax = R32(c.ebp + 0x18u);  // 002C67F2 mov eax, [ebp+0x18]
    c.eax = R32(c.eax + 0x1004u);  // 002C67F5 mov eax, [eax+0x1004]
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C6823;  // 002C6800 jnl 0x002C6823
    c.esi = R32(c.ebp + 0x18u);  // 002C6802 mov esi, [ebp+0x18]
    c.ecx = R32(c.esi + 0x1000u);  // 002C6805 mov ecx, [esi+0x1000]
    c.ecx = c.ecx + c.eax * 8;  // 002C680B lea ecx, [ecx+eax*8]
    c.eax = c.eax + 1u;  // 002C680E inc eax
    ua = c.ecx;
    W32(c.esi + 0x1004u, c.eax);  // 002C6811 mov [esi+0x1004], eax
    if (ua == 0) goto loc_002C6823;  // 002C6817 jz 0x002C6823
    c.eax = R32(c.edx);  // 002C6819 mov eax, [edx]
    W32(c.ecx, c.eax);  // 002C681B mov [ecx], eax
    c.edx = R32(c.edx + 0x4u);  // 002C681D mov edx, [edx+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002C6820 mov [ecx+0x04], edx
loc_002C6823:
    c.eax = R32(c.esp + 0xCu);  // 002C6823 mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 002C6827 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002C66E4;  // 002C682A jl 0x002C66E4
loc_002C6830:
    c.edi = Pop(c);  // 002C6830 pop edi
    c.esi = Pop(c);  // 002C6831 pop esi
    c.ebx = Pop(c);  // 002C6832 pop ebx
    c.esp = c.ebp;  // 002C6833 mov esp, ebp
    c.ebp = Pop(c);  // 002C6835 pop ebp
    return Ret(c);  // 002C6836 ret
}

// CM_GatherQuadTreeCandidates_r (002C6840)
// CM_GatherQuadTreeCandidates_r: the box (mins, maxs) gathered from a quad tree's node (a word: above 0 its first
// child, else minus a leaf at tree +0xc): a node recurses into each of its four children (index + quadrant) whose
// cell (center + table 0x00963870 / 0x00960120 times the half size) meets the box in x and y (0x0082e680), with the
// child's center (+ 0x0095ff30 times half the half size) in the game's frame. A leaf's objects (+4 word indexes:
// brushes of 0x50 bytes at tree +0x34 below +0x30, meshes of 0x40 at +0x3c above) not yet marked with the checkcount
// (clip map +0x60) are marked; one whose box (center +0x10, half size +0x20) meets the box is a brush (type 9) added
// to the brush list (+0x800, count +0x804, at most 0x200), or a mesh whose box tree walk (root +0x40, the walk stack
// at 0x0090a020; 0x0001bf40) finds triangles (packed corner indexes +0x3c into +0x34) whose bounds meet the box added
// to the triangle list (+0x1000 {mesh, triangle}, count +0x1004, at most 0x200). Returns what the game leaves in eax
void CM_GatherQuadTreeCandidates_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C6840 push ebp
    c.ebp = c.esp;  // 002C6841 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C6843 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 002C6846 sub esp, 0x64
    c.eax = R32(c.ebp + 0x10u);  // 002C6849 mov eax, [ebp+0x10]
    SetLow16(c.eax, uint32_t(R16(c.eax)));  // 002C684C mov ax, word ptr [eax]
    Push(c, c.ebx);  // 002C684F push ebx
    c.edx = 0u;  // 002C6850 xor edx, edx
    ua = (c.eax & 0xFFFF); ub = (c.edx & 0xFFFF);
    Push(c, c.esi);  // 002C6855 push esi
    Push(c, c.edi);  // 002C6856 push edi
    W32(c.esp + 0x10u, c.edx);  // 002C6857 mov [esp+0x10], edx
    if (int16_t(ua) > int16_t(ub)) goto loc_002C6AA6;  // 002C685B jnle 0x002C6AA6
    c.ecx = R32(0x95F6B8u);  // 002C6861 mov ecx, [0x0095F6B8]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002C6867 movsx eax, ax
    c.eax = c.eax << 3u;  // 002C686A shl eax, 0x03
    W32(c.esp + 0x18u, c.ecx);  // 002C686D mov [esp+0x18], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002C6871 mov ecx, [ebp+0x08]
    c.esi = c.eax;  // 002C6874 mov esi, eax
    c.eax = R32(c.ecx + 0xCu);  // 002C6876 mov eax, [ecx+0x0C]
    c.eax = c.eax - c.esi;  // 002C6879 sub eax, esi
    c.esi = R32(c.eax);  // 002C687B mov esi, [eax]
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 002C687F mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.esi);  // 002C6883 mov [esp+0x1C], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C6BE9;  // 002C6887 jle 0x002C6BE9
    c.ebx = R32(c.ebp + 0x20u);  // 002C688D mov ebx, [ebp+0x20]
    goto loc_002C68A0;  // 002C6890 jmp 0x002C68A0
loc_002C6892:
    c.eax = R32(c.esp + 0x14u);  // 002C6892 mov eax, [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 002C6896 mov ecx, [ebp+0x08]
    // 002C6899 lea esp, [esp] (filler)
loc_002C68A0:
    c.eax = R32(c.eax + 0x4u);  // 002C68A0 mov eax, [eax+0x04]
    c.esi = uint32_t(R16(c.eax + c.edx * 2));  // 002C68A3 movzx esi, word ptr [eax+edx*2]
    c.eax = R32(c.ecx + 0x30u);  // 002C68A7 mov eax, [ecx+0x30]
    if (int32_t(c.esi) < int32_t(c.eax)) {  // 002C68AC jnl 0x002C68B9
        c.eax = R32(c.ecx + 0x34u);  // 002C68AE mov eax, [ecx+0x34]
        c.esi = c.esi + c.esi * 4;  // 002C68B1 lea esi, [esi+esi*4]
        c.esi = c.esi << 4u;  // 002C68B4 shl esi, 0x04
        goto loc_002C68C1;  // 002C68B7 jmp 0x002C68C1
    }
    c.esi = c.esi - c.eax;  // 002C68B9 sub esi, eax
    c.eax = R32(c.ecx + 0x3Cu);  // 002C68BB mov eax, [ecx+0x3C]
    c.esi = c.esi << 6u;  // 002C68BE shl esi, 0x06
loc_002C68C1:
    c.ecx = R32(c.esp + 0x18u);  // 002C68C1 mov ecx, [esp+0x18]
    c.esi = c.esi + c.eax;  // 002C68C5 add esi, eax
    c.eax = R32(c.ecx + 0x60u);  // 002C68C7 mov eax, [ecx+0x60]
    if (R32(c.esi + 0xCu) == c.eax) goto loc_002C6A8A;  // 002C68CD jz 0x002C6A8A
    c.edi = R32(c.ebp + 0x1Cu);  // 002C68D3 mov edi, [ebp+0x1C]
    c.xmm[1] = M128(c.esi + 0x20u);  // 002C68D6 movaps xmm1, [esi+0x20]
    W32(c.esi + 0xCu, c.eax);  // 002C68DA mov [esi+0x0C], eax
    c.xmm[0] = M128(c.esi + 0x10u);  // 002C68DD movaps xmm0, [esi+0x10]
    c.xmm[2] = M128(c.edi);  // 002C68E1 movaps xmm2, [edi]
    c.xmm[3] = M128(c.ebx);  // 002C68E4 movaps xmm3, [ebx]
    SubPs(c.xmm[2], c.xmm[0]);  // 002C68E7 subps xmm2, xmm0
    SubPs(c.xmm[0], c.xmm[3]);  // 002C68EA subps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002C68ED maxps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002C68F0 cmpps xmm0, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002C68F4 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 002C68F7 and edx, 0x07
    if ((c.edx & 0xFF) != 0x7u) goto loc_002C6A8A;  // 002C68FD jnz 0x002C6A8A
    c.eax = R32(c.esi);  // 002C6903 mov eax, [esi]
    c.ecx = c.esi;  // 002C6905 mov ecx, esi
    CallAt(c, R32(c.eax + 0x20u), 0x002C690A);  // 002C6907 call [eax+0x20]
    if (c.eax == 0x9u) {  // 002C690D jnz 0x002C6942
        c.edx = R32(c.ebp + 0x28u);  // 002C690F mov edx, [ebp+0x28]
        c.eax = R32(c.edx + 0x804u);  // 002C6912 mov eax, [edx+0x804]
        if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C6A8A;  // 002C691D jnl 0x002C6A8A
        c.ecx = R32(c.edx + 0x800u);  // 002C6923 mov ecx, [edx+0x800]
        c.ecx = c.ecx + c.eax * 4;  // 002C6929 lea ecx, [ecx+eax*4]
        c.eax = c.eax + 1u;  // 002C692C inc eax
        ua = c.ecx;
        W32(c.edx + 0x804u, c.eax);  // 002C692F mov [edx+0x804], eax
        if (ua == 0) goto loc_002C6A8A;  // 002C6935 jz 0x002C6A8A
        W32(c.ecx, c.esi);  // 002C693B mov [ecx], esi
        goto loc_002C6A8A;  // 002C693D jmp 0x002C6A8A
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 002C6942 mov ax, word ptr [esi+0x40]
    c.ecx = 0u;  // 002C6946 xor ecx, ecx
    Push(c, c.ebx);  // 002C6948 push ebx
    W16(0x90A020u, uint16_t((c.ecx & 0xFFFF)));  // 002C6949 mov word ptr [0x0090A020], cx
    W16(0x90A024u, uint16_t((c.ecx & 0xFFFF)));  // 002C6950 mov word ptr [0x0090A024], cx
    Push(c, c.edi);  // 002C6957 push edi
    c.ecx = c.esi;  // 002C6958 mov ecx, esi
    W16(0x90A022u, uint16_t((c.eax & 0xFFFF)));  // 002C695A mov word ptr [0x0090A022], ax
    W16(0x90A620u, uint16_t(0x3u));  // 002C6960 mov word ptr [0x0090A620], 0x03
    CallAt(c, 0x0001BF40, 0x002C696E);  // 002C6969 call 0x0001BF40
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002C6A8A;  // 002C6972 jz 0x002C6A8A
    goto loc_002C6980;  // 002C6978 jmp 0x002C6980
loc_002C6980:
    c.ecx = R32(c.esi + 0x34u);  // 002C6980 mov ecx, [esi+0x34]
    c.edx = (c.eax & 0xFFFF);  // 002C6983 movzx edx, ax
    c.eax = R32(c.esi + 0x3Cu);  // 002C6986 mov eax, [esi+0x3C]
    c.eax = R32(c.eax + c.edx * 4);  // 002C6989 mov eax, [eax+edx*4]
    c.edi = c.eax;  // 002C698C mov edi, eax
    c.edi = c.edi & 0x3Fu;  // 002C698E and edi, 0x3F
    c.edi = c.edi << 4u;  // 002C6991 shl edi, 0x04
    c.edi = c.edi + c.ecx;  // 002C6994 add edi, ecx
    c.ebx = R32(c.edi);  // 002C6996 mov ebx, [edi]
    W32(c.esp + 0x40u, c.ebx);  // 002C6998 mov [esp+0x40], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002C699C mov ebx, [edi+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 002C699F mov [esp+0x44], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002C69A3 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002C69A6 mov edi, [edi+0x0C]
    W32(c.esp + 0x4Cu, c.edi);  // 002C69A9 mov [esp+0x4C], edi
    c.edi = c.eax;  // 002C69AD mov edi, eax
    c.eax = c.eax >> 12u;  // 002C69AF shr eax, 0x0C
    c.edi = c.edi >> 6u;  // 002C69B2 shr edi, 0x06
    c.eax = c.eax & 0x3Fu;  // 002C69B5 and eax, 0x3F
    c.edi = c.edi & 0x3Fu;  // 002C69B8 and edi, 0x3F
    c.eax = c.eax << 4u;  // 002C69BB shl eax, 0x04
    c.edi = c.edi << 4u;  // 002C69BE shl edi, 0x04
    c.edi = c.edi + c.ecx;  // 002C69C1 add edi, ecx
    c.eax = c.eax + c.ecx;  // 002C69C3 add eax, ecx
    c.ecx = R32(c.eax);  // 002C69C5 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ebx);  // 002C69C7 mov [esp+0x48], ebx
    c.ebx = R32(c.edi);  // 002C69CB mov ebx, [edi]
    c.xmm[2] = M128(c.esp + 0x40u);  // 002C69CD movaps xmm2, [esp+0x40]
    W32(c.esp + 0x30u, c.ebx);  // 002C69D2 mov [esp+0x30], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002C69D6 mov ebx, [edi+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 002C69D9 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002C69DD mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 002C69E0 mov [esp+0x34], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002C69E4 mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002C69E7 mov edi, [edi+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 002C69EA mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C69EE mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002C69F1 mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.ebx);  // 002C69F4 mov [esp+0x38], ebx
    c.ebx = R32(c.ebp + 0x20u);  // 002C69F8 mov ebx, [ebp+0x20]
    W32(c.esp + 0x2Cu, c.eax);  // 002C69FB mov [esp+0x2C], eax
    c.xmm[3] = c.xmm[2];  // 002C69FF movaps xmm3, xmm2
    W32(c.esp + 0x3Cu, c.edi);  // 002C6A02 mov [esp+0x3C], edi
    c.xmm[0] = M128(c.esp + 0x30u);  // 002C6A06 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 002C6A0B mov [esp+0x28], ecx
    c.xmm[4] = M128(c.esp + 0x20u);  // 002C6A0F movaps xmm4, [esp+0x20]
    c.ecx = R32(c.ebp + 0x1Cu);  // 002C6A14 mov ecx, [ebp+0x1C]
    c.xmm[1] = c.xmm[0];  // 002C6A17 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002C6A1A maxps xmm1, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002C6A1D maxps xmm3, xmm1
    c.xmm[1] = M128(c.ecx);  // 002C6A20 movaps xmm1, [ecx]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002C6A23 minps xmm0, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 002C6A26 minps xmm2, xmm0
    c.xmm[0] = M128(0x82E3C0u);  // 002C6A29 movaps xmm0, [0x0082E3C0]
    SubPs(c.xmm[1], c.xmm[3]);  // 002C6A30 subps xmm1, xmm3
    c.xmm[3] = M128(c.ebx);  // 002C6A33 movaps xmm3, [ebx]
    SubPs(c.xmm[2], c.xmm[3]);  // 002C6A36 subps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 002C6A39 maxps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 002C6A3C cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002C6A40 movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 002C6A43 and eax, 0x07
    if ((c.eax & 0xFF) != 0x7u) goto loc_002C6A74;  // 002C6A48 jnz 0x002C6A74
    c.edi = R32(c.ebp + 0x24u);  // 002C6A4A mov edi, [ebp+0x24]
    c.ecx = R32(c.edi + 0x1004u);  // 002C6A4D mov ecx, [edi+0x1004]
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_002C6A74;  // 002C6A59 jnl 0x002C6A74
    c.eax = R32(c.edi + 0x1000u);  // 002C6A5B mov eax, [edi+0x1000]
    c.eax = c.eax + c.ecx * 8;  // 002C6A61 lea eax, [eax+ecx*8]
    c.ecx = c.ecx + 1u;  // 002C6A64 inc ecx
    ua = c.eax;
    W32(c.edi + 0x1004u, c.ecx);  // 002C6A67 mov [edi+0x1004], ecx
    if (ua == 0) goto loc_002C6A74;  // 002C6A6D jz 0x002C6A74
    W32(c.eax, c.esi);  // 002C6A6F mov [eax], esi
    W32(c.eax + 0x4u, c.edx);  // 002C6A71 mov [eax+0x04], edx
loc_002C6A74:
    c.ecx = R32(c.ebp + 0x1Cu);  // 002C6A74 mov ecx, [ebp+0x1C]
    Push(c, c.ebx);  // 002C6A77 push ebx
    Push(c, c.ecx);  // 002C6A78 push ecx
    c.ecx = c.esi;  // 002C6A79 mov ecx, esi
    CallAt(c, 0x0001BF40, 0x002C6A80);  // 002C6A7B call 0x0001BF40
    if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002C6980;  // 002C6A84 jnz 0x002C6980
loc_002C6A8A:
    c.edx = R32(c.esp + 0x10u);  // 002C6A8A mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x1Cu);  // 002C6A8E mov eax, [esp+0x1C]
    c.edx = c.edx + 1u;  // 002C6A92 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 002C6A95 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002C6892;  // 002C6A99 jl 0x002C6892
    c.edi = Pop(c);  // 002C6A9F pop edi
    c.esi = Pop(c);  // 002C6AA0 pop esi
    c.ebx = Pop(c);  // 002C6AA1 pop ebx
    c.esp = c.ebp;  // 002C6AA2 mov esp, ebp
    c.ebp = Pop(c);  // 002C6AA4 pop ebp
    return Ret(c);  // 002C6AA5 ret
loc_002C6AA6:
    LoadSS(c, 3, R32(c.ebp + 0x18u));  // 002C6AA6 movss xmm3, dword ptr [ebp+0x18]
    c.edi = R32(c.ebp + 0x14u);  // 002C6AAB mov edi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 002C6AAE mov ebx, [ebp+0x08]
    c.xmm[4] = c.xmm[3];  // 002C6AB1 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EB24u));  // 002C6AB4 mulss xmm4, [0x0083EB24]
    c.xmm[3].u[0] = c.xmm[3].u[0];  // 002C6ABC movss xmm3, xmm3
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002C6AC0 shufps xmm3, xmm3, 0x00
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002C6AC4 movss [esp+0x14], xmm4
    M128(c.esp + 0x60u) = c.xmm[3];  // 002C6ACA movaps [esp+0x60], xmm3
    c.esi = 0u;  // 002C6ACF xor esi, esi
loc_002C6AD1:
    c.xmm[1] = M128(c.esi + 0x963870u);  // 002C6AD1 movaps xmm1, [esi+0x963870]
    c.edx = c.edi;  // 002C6AD8 mov edx, edi
    c.eax = R32(c.edx);  // 002C6ADA mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002C6ADC mov ecx, [edx+0x04]
    W32(c.esp + 0x40u, c.eax);  // 002C6ADF mov [esp+0x40], eax
    c.eax = R32(c.edx + 0x8u);  // 002C6AE3 mov eax, [edx+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 002C6AE6 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002C6AEA mov ecx, [edx+0x0C]
    W32(c.esp + 0x48u, c.eax);  // 002C6AED mov [esp+0x48], eax
    c.eax = R32(c.edx);  // 002C6AF1 mov eax, [edx]
    W32(c.esp + 0x4Cu, c.ecx);  // 002C6AF3 mov [esp+0x4C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002C6AF7 mov ecx, [edx+0x04]
    c.xmm[0] = M128(c.esp + 0x40u);  // 002C6AFA movaps xmm0, [esp+0x40]
    W32(c.esp + 0x30u, c.eax);  // 002C6AFF mov [esp+0x30], eax
    c.eax = R32(c.edx + 0x8u);  // 002C6B03 mov eax, [edx+0x08]
    MulPs(c.xmm[1], c.xmm[3]);  // 002C6B06 mulps xmm1, xmm3
    AddPs(c.xmm[0], c.xmm[1]);  // 002C6B09 addps xmm0, xmm1
    c.xmm[1] = M128(c.esi + 0x960120u);  // 002C6B0C movaps xmm1, [esi+0x960120]
    W32(c.esp + 0x34u, c.ecx);  // 002C6B13 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002C6B17 mov ecx, [edx+0x0C]
    c.edx = R32(c.ebp + 0x1Cu);  // 002C6B1A mov edx, [ebp+0x1C]
    W32(c.esp + 0x3Cu, c.ecx);  // 002C6B1D mov [esp+0x3C], ecx
    MulPs(c.xmm[1], c.xmm[3]);  // 002C6B21 mulps xmm1, xmm3
    W32(c.esp + 0x38u, c.eax);  // 002C6B24 mov [esp+0x38], eax
    c.xmm[2] = M128(c.esp + 0x30u);  // 002C6B28 movaps xmm2, [esp+0x30]
    c.eax = R32(c.ebp + 0x20u);  // 002C6B2D mov eax, [ebp+0x20]
    AddPs(c.xmm[2], c.xmm[1]);  // 002C6B30 addps xmm2, xmm1
    c.xmm[1] = M128(c.edx);  // 002C6B33 movaps xmm1, [edx]
    SubPs(c.xmm[1], c.xmm[2]);  // 002C6B36 subps xmm1, xmm2
    c.xmm[2] = M128(c.eax);  // 002C6B39 movaps xmm2, [eax]
    SubPs(c.xmm[0], c.xmm[2]);  // 002C6B3C subps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 002C6B3F maxps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 002C6B42 cmpps xmm0, [0x0082E680], 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 002C6B4A movmskps ecx, xmm0
    c.ecx = c.ecx & 0x3u;  // 002C6B4D and ecx, 0x03
    if ((c.ecx & 0xFF) == 0x3u) {  // 002C6B53 jnz 0x002C6BD4
        c.xmm[1] = M128(c.esi + 0x95FF30u);  // 002C6B55 movaps xmm1, [esi+0x95FF30]
        c.edx = c.edi;  // 002C6B5C mov edx, edi
        c.ecx = R32(c.edx);  // 002C6B5E mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 002C6B60 mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002C6B64 mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 002C6B67 mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002C6B6B mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002C6B6E mov edx, [edx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 002C6B71 mov [esp+0x28], ecx
        c.ecx = R32(c.ebp + 0x28u);  // 002C6B75 mov ecx, [ebp+0x28]
        Push(c, c.ecx);  // 002C6B78 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 002C6B79 mov ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edx);  // 002C6B7D mov [esp+0x30], edx
        c.edx = R32(c.ebp + 0x24u);  // 002C6B81 mov edx, [ebp+0x24]
        Push(c, c.edx);  // 002C6B84 push edx
        Push(c, c.eax);  // 002C6B85 push eax
        c.eax = R32(c.ebp + 0x1Cu);  // 002C6B86 mov eax, [ebp+0x1C]
        Push(c, c.eax);  // 002C6B89 push eax
        c.eax = R32(c.ebp + 0x10u);  // 002C6B8A mov eax, [ebp+0x10]
        Push(c, c.ecx);  // 002C6B8D push ecx
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 002C6B8E movsx ecx, word ptr [eax]
        c.edx = c.esp + 0x64u;  // 002C6B91 lea edx, [esp+0x64]
        Push(c, c.edx);  // 002C6B95 push edx
        c.ecx = c.ecx + R32(c.esp + 0x28u);  // 002C6B96 add ecx, [esp+0x28]
        c.edx = R32(c.ebx + 0x4u);  // 002C6B9A mov edx, [ebx+0x04]
        c.eax = c.edx + c.ecx * 2;  // 002C6B9D lea eax, [edx+ecx*2]
        c.ecx = R32(c.ebp + 0xCu);  // 002C6BA0 mov ecx, [ebp+0x0C]
        Push(c, c.eax);  // 002C6BA3 push eax
        c.xmm[0].u[0] = c.xmm[4].u[0];  // 002C6BA4 movss xmm0, xmm4
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C6BA8 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 002C6BAC mulps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x3Cu);  // 002C6BAF movaps xmm0, [esp+0x3C]
        Push(c, c.ecx);  // 002C6BB4 push ecx
        AddPs(c.xmm[0], c.xmm[1]);  // 002C6BB5 addps xmm0, xmm1
        Push(c, c.ebx);  // 002C6BB8 push ebx
        M128(c.esp + 0x74u) = c.xmm[0];  // 002C6BB9 movaps [esp+0x74], xmm0
        CallAt(c, 0x002C6840, 0x002C6BC3);  // 002C6BBE call 0x002C6840
        LoadSS(c, 4, R32(c.esp + 0x38u));  // 002C6BC3 movss xmm4, dword ptr [esp+0x38]
        c.xmm[3] = M128(c.esp + 0x84u);  // 002C6BC9 movaps xmm3, [esp+0x84]
        c.esp = c.esp + 0x24u;  // 002C6BD1 add esp, 0x24
    }
    c.edx = R32(c.esp + 0x10u);  // 002C6BD4 mov edx, [esp+0x10]
    c.edx = c.edx + 1u;  // 002C6BD8 inc edx
    c.esi = c.esi + 0x10u;  // 002C6BD9 add esi, 0x10
    ua = c.esi; ub = 0x40u;
    W32(c.esp + 0x10u, c.edx);  // 002C6BDF mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002C6AD1;  // 002C6BE3 jl 0x002C6AD1
loc_002C6BE9:
    c.edi = Pop(c);  // 002C6BE9 pop edi
    c.esi = Pop(c);  // 002C6BEA pop esi
    c.ebx = Pop(c);  // 002C6BEB pop ebx
    c.esp = c.ebp;  // 002C6BEC mov esp, ebp
    c.ebp = Pop(c);  // 002C6BEE pop ebp
    return Ret(c);  // 002C6BEF ret
}

// CM_QuadTreeTraceLeafs_r (002C6BF0)
// CM_QuadTreeTraceLeafs_r (cdecl): the cells of a quad tree the segment start -> end crosses, from the start. A leaf
// (child number at most 0) appends {its leaf record (+0xc base - number * 8), center, half size} to the cell list and
// returns the new count in eax (ecx the leaf record, edx the old count * 0x30, xmm0 the half size in lane 0). A node
// writes its first child's number into its own node argument and its half size times 0x0083eb24 (0.5) into its own
// half size argument, then gives each part of the segment to the child of its quadrant (child number + quadrant;
// center + 0x0095ff30[quadrant] * the new half size): the part ends where the segment crosses the center's y
// (packed divide, lane 1) when only y differs, its x (scalar divide) when only x differs, and when both differ at the
// nearer crossing t1, then the farther t2 = (ty + tx) - t1 when it is below 0x0083eb20 (1), into the quadrant across
// x when t1 == tx, else across y. eax, ecx, edx and the xmm registers as the last call leaves them. `ebp` is the
// game's frame pointer (the entry esp less 4).
void CM_QuadTreeTraceLeafs_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C6BF0 push ebp
    c.ebp = c.esp;  // 002C6BF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C6BF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 002C6BF6 sub esp, 0x64
    c.ecx = R32(c.ebp + 0x8u);  // 002C6BF9 mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0xCu);  // 002C6BFC mov edx, [ebp+0x0C]
    c.eax = R32(c.ecx + 0x4u);  // 002C6BFF mov eax, [ecx+0x04]
    SetLow16(c.eax, uint32_t(R16(c.eax + c.edx * 2)));  // 002C6C02 mov ax, word ptr [eax+edx*2]
    ua = (c.eax & 0xFFFF);
    Push(c, c.ebx);  // 002C6C09 push ebx
    Push(c, c.esi);  // 002C6C0A push esi
    Push(c, c.edi);  // 002C6C0B push edi
    if (int16_t(ua) <= 0) goto loc_002C71A0;  // 002C6C0C jle 0x002C71A0
    c.esi = R32(c.ebp + 0x18u);  // 002C6C12 mov esi, [ebp+0x18]
    c.xmm[0] = M128(c.esi);  // 002C6C15 movaps xmm0, [esi]
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002C6C18 movsx edx, ax
    c.eax = R32(c.ebp + 0x10u);  // 002C6C1B mov eax, [ebp+0x10]
    c.xmm[2] = M128(c.eax);  // 002C6C1E movaps xmm2, [eax]
    W32(c.ebp + 0xCu, c.edx);  // 002C6C21 mov [ebp+0x0C], edx
    M128(c.esp + 0x40u) = c.xmm[0];  // 002C6C24 movaps [esp+0x40], xmm0
    c.xmm[1] = c.xmm[2];  // 002C6C29 movaps xmm1, xmm2
    { c.xmm[1].u[0] = sse_cmp(c.xmm[1].f[0], c.xmm[0].f[0], 2); }  // 002C6C2C cmpss xmm1, xmm0, 0x02
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 002C6C31 movss [esp+0x40], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 002C6C37 movaps xmm1, [esp+0x40]
    { c.edi = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002C6C3C movmskps edi, xmm1
    c.edi = ~c.edi;  // 002C6C3F not edi
    c.edi = c.edi & 0x1u;  // 002C6C41 and edi, 0x01
    c.xmm[1] = c.xmm[0];  // 002C6C44 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 002C6C47 cmpps xmm1, xmm2, 0x01
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 002C6C4B movmskps edx, xmm1
    SetLow8(c.edx, (c.edx & 0xFF) & 0x2u);  // 002C6C4E and dl, 0x02
    SetLow8(c.edx, (c.edx & 0xFF) - 0x2u);  // 002C6C51 sub dl, 0x02
    c.edi = c.edi << 1u;  // 002C6C54 shl edi, 0x01
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 002C6C56 neg dl
    ua = (c.edx & 0xFF);
    LoadSS(c, 3, R32(c.ebp + 0x1Cu));  // 002C6C58 movss xmm3, dword ptr [ebp+0x1C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EB24u));  // 002C6C5D mulss xmm3, [0x0083EB24]
    M128(c.esp + 0x40u) = c.xmm[0];  // 002C6C65 movaps [esp+0x40], xmm0
    W32(c.ebp + 0x1Cu, c.xmm[3].u[0]);  // 002C6C6A movss [ebp+0x1C], xmm3
    c.edx = ua != 0 ? 0xFFFFFFFFu : 0u;  // 002C6C6F sbb edx, edx (the carry of the neg)
    c.edx = c.edx + 1u;  // 002C6C71 inc edx
    c.edi = c.edi | c.edx;  // 002C6C72 or edi, edx
    c.edx = R32(c.ebp + 0x14u);  // 002C6C74 mov edx, [ebp+0x14]
    c.xmm[1] = M128(c.edx);  // 002C6C77 movaps xmm1, [edx]
    c.xmm[4] = c.xmm[1];  // 002C6C7A movaps xmm4, xmm1
    { c.xmm[4].u[0] = sse_cmp(c.xmm[4].f[0], c.xmm[0].f[0], 2); }  // 002C6C7D cmpss xmm4, xmm0, 0x02
    W32(c.esp + 0x40u, c.xmm[4].u[0]);  // 002C6C82 movss [esp+0x40], xmm4
    c.xmm[4] = M128(c.esp + 0x40u);  // 002C6C88 movaps xmm4, [esp+0x40]
    { c.ebx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002C6C8D movmskps ebx, xmm4
    c.ebx = ~c.ebx;  // 002C6C90 not ebx
    c.ebx = c.ebx & 0x1u;  // 002C6C92 and ebx, 0x01
    c.xmm[4] = c.xmm[0];  // 002C6C95 movaps xmm4, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[4].u[i] = sse_cmp(c.xmm[4].f[i], v.f[i], 1); }  // 002C6C98 cmpps xmm4, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[4].u[0] >> 31) | (c.xmm[4].u[1] >> 31) << 1 | (c.xmm[4].u[2] >> 31) << 2 | (c.xmm[4].u[3] >> 31) << 3); }  // 002C6C9C movmskps edx, xmm4
    SetLow8(c.edx, (c.edx & 0xFF) & 0x2u);  // 002C6C9F and dl, 0x02
    SetLow8(c.edx, (c.edx & 0xFF) - 0x2u);  // 002C6CA2 sub dl, 0x02
    c.ebx = c.ebx << 1u;  // 002C6CA5 shl ebx, 0x01
    SetLow8(c.edx, 0u - (c.edx & 0xFF));  // 002C6CA7 neg dl
    c.edx = (c.edx & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 002C6CA9 sbb edx, edx (the carry of the neg)
    c.edx = c.edx + 1u;  // 002C6CAB inc edx
    c.ebx = c.ebx | c.edx;  // 002C6CAC or ebx, edx
    if (c.edi == c.ebx) {  // 002C6CB0 jnz 0x002C6D17
        c.edx = c.edi;  // 002C6CB2 mov edx, edi
        c.edx = c.edx << 4u;  // 002C6CB4 shl edx, 0x04
        c.edx = c.edx + 0x95FF30u;  // 002C6CB7 add edx, 0x95FF30
        c.xmm[0] = M128(c.edx);  // 002C6CBD movaps xmm0, [edx]
        c.edx = R32(c.esi);  // 002C6CC0 mov edx, [esi]
        W32(c.esp + 0x20u, c.edx);  // 002C6CC2 mov [esp+0x20], edx
        c.edx = R32(c.esi + 0x4u);  // 002C6CC6 mov edx, [esi+0x04]
        W32(c.esp + 0x24u, c.edx);  // 002C6CC9 mov [esp+0x24], edx
        c.edx = R32(c.esi + 0x8u);  // 002C6CCD mov edx, [esi+0x08]
        W32(c.esp + 0x28u, c.edx);  // 002C6CD0 mov [esp+0x28], edx
        c.edx = R32(c.esi + 0xCu);  // 002C6CD4 mov edx, [esi+0x0C]
        W32(c.esp + 0x2Cu, c.edx);  // 002C6CD7 mov [esp+0x2C], edx
        c.edx = R32(c.ebp + 0x1Cu);  // 002C6CDB mov edx, [ebp+0x1C]
        c.xmm[1] = M128(c.esp + 0x20u);  // 002C6CDE movaps xmm1, [esp+0x20]
        Push(c, c.edx);  // 002C6CE3 push edx
        c.edx = c.esp + 0x64u;  // 002C6CE4 lea edx, [esp+0x64]
        Push(c, c.edx);  // 002C6CE8 push edx
        c.edx = R32(c.ebp + 0x14u);  // 002C6CE9 mov edx, [ebp+0x14]
        Push(c, c.edx);  // 002C6CEC push edx
        Push(c, c.eax);  // 002C6CED push eax
        c.eax = R32(c.ebp + 0xCu);  // 002C6CEE mov eax, [ebp+0x0C]
        c.edi = c.edi + c.eax;  // 002C6CF1 add edi, eax
        c.xmm[3].u[0] = c.xmm[3].u[0];  // 002C6CF3 movss xmm3, xmm3
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002C6CF7 shufps xmm3, xmm3, 0x00
        MulPs(c.xmm[0], c.xmm[3]);  // 002C6CFB mulps xmm0, xmm3
        Push(c, c.edi);  // 002C6CFE push edi
        AddPs(c.xmm[1], c.xmm[0]);  // 002C6CFF addps xmm1, xmm0
        Push(c, c.ecx);  // 002C6D02 push ecx
        M128(c.esp + 0x78u) = c.xmm[1];  // 002C6D03 movaps [esp+0x78], xmm1
        CallAt(c, 0x002C6BF0, 0x002C6D0D);  // 002C6D08 call 0x002C6BF0
        c.esp = c.esp + 0x18u;  // 002C6D0D add esp, 0x18
        c.edi = Pop(c);  // 002C6D10 pop edi
        c.esi = Pop(c);  // 002C6D11 pop esi
        c.ebx = Pop(c);  // 002C6D12 pop ebx
        c.esp = c.ebp;  // 002C6D13 mov esp, ebp
        c.ebp = Pop(c);  // 002C6D15 pop ebp
        return Ret(c);  // 002C6D16 ret
    }
    c.ecx = c.ebx;  // 002C6D17 mov ecx, ebx
    c.ecx = c.ecx ^ c.edi;  // 002C6D19 xor ecx, edi
    if (((c.ecx & 0xFF) & 0x2u) == 0) {  // 002C6D1E jnz 0x002C6DE7
        c.edx = c.eax;  // 002C6D24 mov edx, eax
        c.ecx = R32(c.edx);  // 002C6D26 mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 002C6D28 mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002C6D2C mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 002C6D2F mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002C6D33 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002C6D36 mov edx, [edx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 002C6D39 mov [esp+0x28], ecx
        SubPs(c.xmm[0], c.xmm[2]);  // 002C6D3D subps xmm0, xmm2
        W32(c.esp + 0x2Cu, c.edx);  // 002C6D40 mov [esp+0x2C], edx
        SubPs(c.xmm[1], c.xmm[2]);  // 002C6D44 subps xmm1, xmm2
        DivPs(c.xmm[0], c.xmm[1]);  // 002C6D47 divps xmm0, xmm1
        M128(c.esp + 0x60u) = c.xmm[0];  // 002C6D4A movaps [esp+0x60], xmm0
        LoadSS(c, 0, R32(c.esp + 0x64u));  // 002C6D4F movss xmm0, dword ptr [esp+0x64]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C6D55 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 002C6D59 mulps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 002C6D5C movaps xmm0, [esp+0x20]
        AddPs(c.xmm[0], c.xmm[1]);  // 002C6D61 addps xmm0, xmm1
        c.ecx = c.edi;  // 002C6D64 mov ecx, edi
        c.ecx = c.ecx << 4u;  // 002C6D66 shl ecx, 0x04
        c.ecx = c.ecx + 0x95FF30u;  // 002C6D69 add ecx, 0x95FF30
        c.xmm[1] = M128(c.ecx);  // 002C6D6F movaps xmm1, [ecx]
        c.edx = c.esi;  // 002C6D72 mov edx, esi
        c.ecx = R32(c.edx);  // 002C6D74 mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 002C6D76 mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 002C6D7A mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 002C6D7D mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 002C6D81 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 002C6D84 mov edx, [edx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 002C6D87 mov [esp+0x28], ecx
        c.ecx = R32(c.ebp + 0x1Cu);  // 002C6D8B mov ecx, [ebp+0x1C]
        Push(c, c.ecx);  // 002C6D8E push ecx
        W32(c.esp + 0x30u, c.edx);  // 002C6D8F mov [esp+0x30], edx
        c.edx = c.esp + 0x64u;  // 002C6D93 lea edx, [esp+0x64]
        Push(c, c.edx);  // 002C6D97 push edx
        c.edx = R32(c.ebp + 0xCu);  // 002C6D98 mov edx, [ebp+0x0C]
        M128(c.esp + 0x48u) = c.xmm[0];  // 002C6D9B movaps [esp+0x48], xmm0
        c.ecx = c.esp + 0x48u;  // 002C6DA0 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 002C6DA4 push ecx
        Push(c, c.eax);  // 002C6DA5 push eax
        c.eax = R32(c.ebp + 0x8u);  // 002C6DA6 mov eax, [ebp+0x08]
        c.xmm[0].u[0] = c.xmm[3].u[0];  // 002C6DA9 movss xmm0, xmm3
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C6DAD shufps xmm0, xmm0, 0x00
        c.edi = c.edi + c.edx;  // 002C6DB1 add edi, edx
        M128(c.esp + 0x60u) = c.xmm[0];  // 002C6DB3 movaps [esp+0x60], xmm0
        MulPs(c.xmm[1], c.xmm[0]);  // 002C6DB8 mulps xmm1, xmm0
        c.xmm[0] = M128(c.esp + 0x30u);  // 002C6DBB movaps xmm0, [esp+0x30]
        Push(c, c.edi);  // 002C6DC0 push edi
        AddPs(c.xmm[0], c.xmm[1]);  // 002C6DC1 addps xmm0, xmm1
        Push(c, c.eax);  // 002C6DC4 push eax
        M128(c.esp + 0x78u) = c.xmm[0];  // 002C6DC5 movaps [esp+0x78], xmm0
        CallAt(c, 0x002C6BF0, 0x002C6DCF);  // 002C6DCA call 0x002C6BF0
        c.ecx = c.ebx;  // 002C6DCF mov ecx, ebx
        c.ecx = c.ecx << 4u;  // 002C6DD1 shl ecx, 0x04
        c.ecx = c.ecx + 0x95FF30u;  // 002C6DD4 add ecx, 0x95FF30
        c.xmm[0] = M128(c.ecx);  // 002C6DDA movaps xmm0, [ecx]
        { uint32_t ea = (uint32_t)(c.esp + 0x68u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002C6DDD mulps xmm0, [esp+0x68]
        goto loc_002C6EBB;  // 002C6DE2 jmp 0x002C6EBB
    }
    c.ecx = c.ebx;  // 002C6DE7 mov ecx, ebx
    c.ecx = c.ecx ^ c.edi;  // 002C6DE9 xor ecx, edi
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.xmm[4] = c.xmm[1];  // 002C6DEE movaps xmm4, xmm1
    SubPs(c.xmm[1], c.xmm[2]);  // 002C6DF1 subps xmm1, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002C6DF4 subss xmm4, xmm2
    if ((ua & ub) != 0) goto loc_002C6F11;  // 002C6DF8 jnz 0x002C6F11
    c.edx = c.eax;  // 002C6DFE mov edx, eax
    c.ecx = R32(c.edx);  // 002C6E00 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002C6E02 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002C6E06 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002C6E09 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002C6E0D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002C6E10 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002C6E13 mov [esp+0x28], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002C6E17 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 002C6E1B divss xmm0, xmm4
    M128(c.esp + 0x60u) = c.xmm[0];  // 002C6E1F movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002C6E24 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x2Cu, c.edx);  // 002C6E2A mov [esp+0x2C], edx
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C6E2E shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002C6E32 mulps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C6E35 movaps xmm0, [esp+0x20]
    AddPs(c.xmm[0], c.xmm[1]);  // 002C6E3A addps xmm0, xmm1
    c.ecx = c.edi;  // 002C6E3D mov ecx, edi
    c.ecx = c.ecx << 4u;  // 002C6E3F shl ecx, 0x04
    c.ecx = c.ecx + 0x95FF30u;  // 002C6E42 add ecx, 0x95FF30
    M128(c.esp + 0x40u) = c.xmm[0];  // 002C6E48 movaps [esp+0x40], xmm0
    c.xmm[0] = M128(c.ecx);  // 002C6E4D movaps xmm0, [ecx]
    c.edx = c.esi;  // 002C6E50 mov edx, esi
    c.ecx = R32(c.edx);  // 002C6E52 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002C6E54 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002C6E58 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002C6E5B mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002C6E5F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002C6E62 mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002C6E65 mov [esp+0x28], ecx
    c.ecx = R32(c.ebp + 0x1Cu);  // 002C6E69 mov ecx, [ebp+0x1C]
    Push(c, c.ecx);  // 002C6E6C push ecx
    W32(c.esp + 0x30u, c.edx);  // 002C6E6D mov [esp+0x30], edx
    c.xmm[1] = M128(c.esp + 0x24u);  // 002C6E71 movaps xmm1, [esp+0x24]
    c.edx = c.esp + 0x64u;  // 002C6E76 lea edx, [esp+0x64]
    Push(c, c.edx);  // 002C6E7A push edx
    c.edx = R32(c.ebp + 0xCu);  // 002C6E7B mov edx, [ebp+0x0C]
    c.ecx = c.esp + 0x48u;  // 002C6E7E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 002C6E82 push ecx
    Push(c, c.eax);  // 002C6E83 push eax
    c.eax = R32(c.ebp + 0x8u);  // 002C6E84 mov eax, [ebp+0x08]
    c.edi = c.edi + c.edx;  // 002C6E87 add edi, edx
    c.xmm[3].u[0] = c.xmm[3].u[0];  // 002C6E89 movss xmm3, xmm3
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002C6E8D shufps xmm3, xmm3, 0x00
    MulPs(c.xmm[0], c.xmm[3]);  // 002C6E91 mulps xmm0, xmm3
    Push(c, c.edi);  // 002C6E94 push edi
    AddPs(c.xmm[1], c.xmm[0]);  // 002C6E95 addps xmm1, xmm0
    Push(c, c.eax);  // 002C6E98 push eax
    M128(c.esp + 0x68u) = c.xmm[3];  // 002C6E99 movaps [esp+0x68], xmm3
    M128(c.esp + 0x78u) = c.xmm[1];  // 002C6E9E movaps [esp+0x78], xmm1
    CallAt(c, 0x002C6BF0, 0x002C6EA8);  // 002C6EA3 call 0x002C6BF0
    c.ecx = c.ebx;  // 002C6EA8 mov ecx, ebx
    c.ecx = c.ecx << 4u;  // 002C6EAA shl ecx, 0x04
    c.ecx = c.ecx + 0x95FF30u;  // 002C6EAD add ecx, 0x95FF30
    c.xmm[0] = M128(c.ecx);  // 002C6EB3 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002C6EB6 mulps xmm0, [esp+0x68]
loc_002C6EBB:
    c.eax = R32(c.esi + 0x4u);  // 002C6EBB mov eax, [esi+0x04]
    c.edx = R32(c.esi);  // 002C6EBE mov edx, [esi]
    c.ecx = R32(c.esi + 0x8u);  // 002C6EC0 mov ecx, [esi+0x08]
    W32(c.esp + 0x38u, c.edx);  // 002C6EC3 mov [esp+0x38], edx
    c.edx = R32(c.esi + 0xCu);  // 002C6EC7 mov edx, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 002C6ECA mov [esp+0x3C], eax
    c.eax = R32(c.ebp + 0x1Cu);  // 002C6ECE mov eax, [ebp+0x1C]
    Push(c, c.eax);  // 002C6ED1 push eax
    W32(c.esp + 0x44u, c.ecx);  // 002C6ED2 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 002C6ED6 mov [esp+0x48], edx
    c.edx = R32(c.ebp + 0x14u);  // 002C6EDA mov edx, [ebp+0x14]
    c.xmm[1] = M128(c.esp + 0x3Cu);  // 002C6EDD movaps xmm1, [esp+0x3C]
    c.ecx = c.esp + 0x7Cu;  // 002C6EE2 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 002C6EE6 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002C6EE7 mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 002C6EEA push edx
    c.edx = R32(c.ebp + 0x8u);  // 002C6EEB mov edx, [ebp+0x08]
    c.eax = c.esp + 0x64u;  // 002C6EEE lea eax, [esp+0x64]
    Push(c, c.eax);  // 002C6EF2 push eax
    c.ebx = c.ebx + c.ecx;  // 002C6EF3 add ebx, ecx
    Push(c, c.ebx);  // 002C6EF5 push ebx
    AddPs(c.xmm[1], c.xmm[0]);  // 002C6EF6 addps xmm1, xmm0
    Push(c, c.edx);  // 002C6EF9 push edx
    M128(c.esp + 0x90u) = c.xmm[1];  // 002C6EFA movaps [esp+0x90], xmm1
    CallAt(c, 0x002C6BF0, 0x002C6F07);  // 002C6F02 call 0x002C6BF0
    c.esp = c.esp + 0x30u;  // 002C6F07 add esp, 0x30
    c.edi = Pop(c);  // 002C6F0A pop edi
    c.esi = Pop(c);  // 002C6F0B pop esi
    c.ebx = Pop(c);  // 002C6F0C pop ebx
    c.esp = c.ebp;  // 002C6F0D mov esp, ebp
    c.ebp = Pop(c);  // 002C6F0F pop ebp
    return Ret(c);  // 002C6F10 ret
loc_002C6F11:
    c.xmm[5] = c.xmm[0];  // 002C6F11 movaps xmm5, xmm0
    SubPs(c.xmm[0], c.xmm[2]);  // 002C6F14 subps xmm0, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 002C6F17 subss xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] / c.xmm[4].f[0];  // 002C6F1B divss xmm5, xmm4
    DivPs(c.xmm[0], c.xmm[1]);  // 002C6F1F divps xmm0, xmm1
    M128(c.esp + 0x50u) = c.xmm[5];  // 002C6F22 movaps [esp+0x50], xmm5
    LoadSS(c, 4, R32(c.esp + 0x50u));  // 002C6F27 movss xmm4, dword ptr [esp+0x50]
    M128(c.esp + 0x60u) = c.xmm[0];  // 002C6F2D movaps [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002C6F32 movss xmm0, dword ptr [esp+0x64]
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 002C6F3B jbe 0x002C6F48
        c.xmm[2] = c.xmm[4];  // 002C6F3D movaps xmm2, xmm4
        W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 002C6F40 movss [esp+0x18], xmm2
        goto loc_002C6F51;  // 002C6F46 jmp 0x002C6F51
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C6F48 movss [esp+0x18], xmm0
    c.xmm[2] = c.xmm[0];  // 002C6F4E movaps xmm2, xmm0
loc_002C6F51:
    c.ecx = c.eax;  // 002C6F51 mov ecx, eax
    c.edx = R32(c.ecx);  // 002C6F53 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002C6F55 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002C6F59 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002C6F5C mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002C6F60 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002C6F63 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 002C6F66 mov [esp+0x28], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002C6F6A addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002C6F6E subss xmm0, xmm2
    W32(c.esp + 0x2Cu, c.ecx);  // 002C6F72 mov [esp+0x2C], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C6F76 movss [esp+0x1C], xmm0
    c.xmm[0].u[0] = c.xmm[2].u[0];  // 002C6F7C movss xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C6F80 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 002C6F84 mulps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 002C6F87 movaps xmm0, [esp+0x20]
    AddPs(c.xmm[0], c.xmm[1]);  // 002C6F8C addps xmm0, xmm1
    c.edx = c.edi;  // 002C6F8F mov edx, edi
    c.edx = c.edx << 4u;  // 002C6F91 shl edx, 0x04
    c.edx = c.edx + 0x95FF30u;  // 002C6F94 add edx, 0x95FF30
    M128(c.esp + 0x40u) = c.xmm[0];  // 002C6F9A movaps [esp+0x40], xmm0
    c.xmm[0] = M128(c.edx);  // 002C6F9F movaps xmm0, [edx]
    c.ecx = c.esi;  // 002C6FA2 mov ecx, esi
    c.edx = R32(c.ecx);  // 002C6FA4 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 002C6FA6 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 002C6FAA mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 002C6FAD mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 002C6FB1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002C6FB4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 002C6FB7 mov [esp+0x28], edx
    c.edx = R32(c.ebp + 0x1Cu);  // 002C6FBB mov edx, [ebp+0x1C]
    Push(c, c.edx);  // 002C6FBE push edx
    W32(c.esp + 0x30u, c.ecx);  // 002C6FBF mov [esp+0x30], ecx
    c.xmm[1] = M128(c.esp + 0x24u);  // 002C6FC3 movaps xmm1, [esp+0x24]
    c.ecx = c.esp + 0x64u;  // 002C6FC8 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 002C6FCC push ecx
    c.edx = c.esp + 0x48u;  // 002C6FCD lea edx, [esp+0x48]
    Push(c, c.edx);  // 002C6FD1 push edx
    c.edx = R32(c.ebp + 0x8u);  // 002C6FD2 mov edx, [ebp+0x08]
    Push(c, c.eax);  // 002C6FD5 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002C6FD6 mov eax, [ebp+0x0C]
    c.ecx = c.edi + c.eax * 1;  // 002C6FD9 lea ecx, [edi+eax*1]
    c.xmm[3].u[0] = c.xmm[3].u[0];  // 002C6FDC movss xmm3, xmm3
    ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 002C6FE0 shufps xmm3, xmm3, 0x00
    Push(c, c.ecx);  // 002C6FE4 push ecx
    MulPs(c.xmm[0], c.xmm[3]);  // 002C6FE5 mulps xmm0, xmm3
    AddPs(c.xmm[1], c.xmm[0]);  // 002C6FE8 addps xmm1, xmm0
    Push(c, c.edx);  // 002C6FEB push edx
    M128(c.esp + 0x48u) = c.xmm[3];  // 002C6FEC movaps [esp+0x48], xmm3
    M128(c.esp + 0x78u) = c.xmm[1];  // 002C6FF1 movaps [esp+0x78], xmm1
    CallAt(c, 0x002C6BF0, 0x002C6FFB);  // 002C6FF6 call 0x002C6BF0
    LoadSS(c, 0, R32(0x83EB20u));  // 002C6FFB movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 002C7003 movss xmm1, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 002C7009 add esp, 0x18
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002C713A;  // 002C700F jbe 0x002C713A
    c.eax = R32(c.ebp + 0x10u);  // 002C7015 mov eax, [ebp+0x10]
    c.edx = R32(c.eax);  // 002C7018 mov edx, [eax]
    c.ecx = R32(c.ebp + 0x14u);  // 002C701A mov ecx, [ebp+0x14]
    c.xmm[2] = M128(c.eax);  // 002C701D movaps xmm2, [eax]
    c.xmm[0] = M128(c.ecx);  // 002C7020 movaps xmm0, [ecx]
    c.ecx = R32(c.eax + 0x4u);  // 002C7023 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 002C7026 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 002C702A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002C702D mov eax, [eax+0x0C]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 002C7030 movss xmm1, xmm1
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002C7034 shufps xmm1, xmm1, 0x00
    SubPs(c.xmm[0], c.xmm[2]);  // 002C7038 subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002C703B mulps xmm0, xmm1
    W32(c.esp + 0x2Cu, c.eax);  // 002C703E mov [esp+0x2C], eax
    W32(c.esp + 0x24u, c.ecx);  // 002C7042 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 002C7046 mov [esp+0x28], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 002C704A movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[0]);  // 002C704F addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C7052 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0x50u)));  // 002C705D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x60u) = c.xmm[1];  // 002C7061 movaps [esp+0x60], xmm1
    if (!EvenParity(ua & ub)) {  // 002C7066 jp 0x002C706D
        c.edi = c.edi ^ 0x2u;  // 002C7068 xor edi, 0x02
        goto loc_002C7070;  // 002C706B jmp 0x002C7070
    }
    c.edi = c.edi ^ 0x1u;  // 002C706D xor edi, 0x01
loc_002C7070:
    c.eax = c.edi;  // 002C7070 mov eax, edi
    c.edi = R32(c.ebp + 0x1Cu);  // 002C7072 mov edi, [ebp+0x1C]
    c.ecx = c.eax;  // 002C7075 mov ecx, eax
    c.ecx = c.ecx << 4u;  // 002C7077 shl ecx, 0x04
    c.ecx = c.ecx + 0x95FF30u;  // 002C707A add ecx, 0x95FF30
    c.xmm[0] = M128(c.ecx);  // 002C7080 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002C7083 mulps xmm0, [esp+0x30]
    c.edx = c.esi;  // 002C7088 mov edx, esi
    c.ecx = R32(c.edx);  // 002C708A mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 002C708C mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002C7090 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 002C7093 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002C7097 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002C709A mov edx, [edx+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 002C709D mov [esp+0x28], ecx
    Push(c, c.edi);  // 002C70A1 push edi
    W32(c.esp + 0x30u, c.edx);  // 002C70A2 mov [esp+0x30], edx
    c.xmm[1] = M128(c.esp + 0x24u);  // 002C70A6 movaps xmm1, [esp+0x24]
    c.ecx = c.esp + 0x54u;  // 002C70AB lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 002C70AF push ecx
    c.edx = c.esp + 0x68u;  // 002C70B0 lea edx, [esp+0x68]
    Push(c, c.edx);  // 002C70B4 push edx
    c.edx = R32(c.ebp + 0xCu);  // 002C70B5 mov edx, [ebp+0x0C]
    c.ecx = c.esp + 0x4Cu;  // 002C70B8 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 002C70BC push ecx
    c.eax = c.eax + c.edx;  // 002C70BD add eax, edx
    Push(c, c.eax);  // 002C70BF push eax
    c.eax = R32(c.ebp + 0x8u);  // 002C70C0 mov eax, [ebp+0x08]
    AddPs(c.xmm[1], c.xmm[0]);  // 002C70C3 addps xmm1, xmm0
    Push(c, c.eax);  // 002C70C6 push eax
    M128(c.esp + 0x68u) = c.xmm[1];  // 002C70C7 movaps [esp+0x68], xmm1
    CallAt(c, 0x002C6BF0, 0x002C70D1);  // 002C70CC call 0x002C6BF0
    c.eax = R32(c.esi + 0x4u);  // 002C70D1 mov eax, [esi+0x04]
    c.edx = R32(c.esi);  // 002C70D4 mov edx, [esi]
    c.ecx = c.ebx;  // 002C70D6 mov ecx, ebx
    c.ecx = c.ecx << 4u;  // 002C70D8 shl ecx, 0x04
    c.ecx = c.ecx + 0x95FF30u;  // 002C70DB add ecx, 0x95FF30
    c.xmm[0] = M128(c.ecx);  // 002C70E1 movaps xmm0, [ecx]
    c.ecx = R32(c.esi + 0x8u);  // 002C70E4 mov ecx, [esi+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002C70E7 mulps xmm0, [esp+0x48]
    W32(c.esp + 0x3Cu, c.eax);  // 002C70EC mov [esp+0x3C], eax
    Push(c, c.edi);  // 002C70F0 push edi
    W32(c.esp + 0x3Cu, c.edx);  // 002C70F1 mov [esp+0x3C], edx
    c.edx = R32(c.esi + 0xCu);  // 002C70F5 mov edx, [esi+0x0C]
    W32(c.esp + 0x44u, c.ecx);  // 002C70F8 mov [esp+0x44], ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002C70FC mov ecx, [ebp+0x14]
    c.eax = c.esp + 0x6Cu;  // 002C70FF lea eax, [esp+0x6C]
    Push(c, c.eax);  // 002C7103 push eax
    c.eax = R32(c.ebp + 0xCu);  // 002C7104 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 002C7107 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002C7108 mov ecx, [ebp+0x08]
    W32(c.esp + 0x50u, c.edx);  // 002C710B mov [esp+0x50], edx
    c.xmm[1] = M128(c.esp + 0x44u);  // 002C710F movaps xmm1, [esp+0x44]
    c.edx = c.esp + 0x84u;  // 002C7114 lea edx, [esp+0x84]
    Push(c, c.edx);  // 002C711B push edx
    c.ebx = c.ebx + c.eax;  // 002C711C add ebx, eax
    Push(c, c.ebx);  // 002C711E push ebx
    AddPs(c.xmm[1], c.xmm[0]);  // 002C711F addps xmm1, xmm0
    Push(c, c.ecx);  // 002C7122 push ecx
    M128(c.esp + 0x80u) = c.xmm[1];  // 002C7123 movaps [esp+0x80], xmm1
    CallAt(c, 0x002C6BF0, 0x002C7130);  // 002C712B call 0x002C6BF0
    c.esp = c.esp + 0x30u;  // 002C7130 add esp, 0x30
    c.edi = Pop(c);  // 002C7133 pop edi
    c.esi = Pop(c);  // 002C7134 pop esi
    c.ebx = Pop(c);  // 002C7135 pop ebx
    c.esp = c.ebp;  // 002C7136 mov esp, ebp
    c.ebp = Pop(c);  // 002C7138 pop ebp
    return Ret(c);  // 002C7139 ret
loc_002C713A:
    c.ecx = R32(c.esi + 0x4u);  // 002C713A mov ecx, [esi+0x04]
    c.eax = R32(c.esi);  // 002C713D mov eax, [esi]
    c.edx = c.ebx;  // 002C713F mov edx, ebx
    c.edx = c.edx << 4u;  // 002C7141 shl edx, 0x04
    c.edx = c.edx + 0x95FF30u;  // 002C7144 add edx, 0x95FF30
    c.xmm[0] = M128(c.edx);  // 002C714A movaps xmm0, [edx]
    c.edx = R32(c.esi + 0x8u);  // 002C714D mov edx, [esi+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 002C7150 mulps xmm0, [esp+0x30]
    W32(c.esp + 0x20u, c.eax);  // 002C7155 mov [esp+0x20], eax
    c.eax = R32(c.esi + 0xCu);  // 002C7159 mov eax, [esi+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 002C715C mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x1Cu);  // 002C7160 mov ecx, [ebp+0x1C]
    Push(c, c.ecx);  // 002C7163 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 002C7164 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 002C7168 mov [esp+0x30], eax
    c.eax = R32(c.ebp + 0x14u);  // 002C716C mov eax, [ebp+0x14]
    c.xmm[1] = M128(c.esp + 0x24u);  // 002C716F movaps xmm1, [esp+0x24]
    c.edx = c.esp + 0x64u;  // 002C7174 lea edx, [esp+0x64]
    Push(c, c.edx);  // 002C7178 push edx
    c.edx = R32(c.ebp + 0xCu);  // 002C7179 mov edx, [ebp+0x0C]
    Push(c, c.eax);  // 002C717C push eax
    c.eax = R32(c.ebp + 0x8u);  // 002C717D mov eax, [ebp+0x08]
    c.ecx = c.esp + 0x4Cu;  // 002C7180 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 002C7184 push ecx
    c.ebx = c.ebx + c.edx;  // 002C7185 add ebx, edx
    Push(c, c.ebx);  // 002C7187 push ebx
    AddPs(c.xmm[1], c.xmm[0]);  // 002C7188 addps xmm1, xmm0
    Push(c, c.eax);  // 002C718B push eax
    M128(c.esp + 0x78u) = c.xmm[1];  // 002C718C movaps [esp+0x78], xmm1
    CallAt(c, 0x002C6BF0, 0x002C7196);  // 002C7191 call 0x002C6BF0
    c.esp = c.esp + 0x18u;  // 002C7196 add esp, 0x18
    c.edi = Pop(c);  // 002C7199 pop edi
    c.esi = Pop(c);  // 002C719A pop esi
    c.ebx = Pop(c);  // 002C719B pop ebx
    c.esp = c.ebp;  // 002C719C mov esp, ebp
    c.ebp = Pop(c);  // 002C719E pop ebp
    return Ret(c);  // 002C719F ret
loc_002C71A0:
    c.eax = R32(0x960030u);  // 002C71A0 mov eax, [0x00960030]
    c.esi = R32(0x960034u);  // 002C71A5 mov esi, [0x00960034]
    c.eax = c.eax + c.eax * 2;  // 002C71AB lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002C71AE shl eax, 0x04
    c.eax = c.eax + c.esi * 1 + 0x10u;  // 002C71B1 lea eax, [eax+esi*1+0x10]
    c.esi = R32(c.ebp + 0x18u);  // 002C71B5 mov esi, [ebp+0x18]
    c.edi = R32(c.esi);  // 002C71B8 mov edi, [esi]
    W32(c.eax, c.edi);  // 002C71BA mov [eax], edi
    c.edi = R32(c.esi + 0x4u);  // 002C71BC mov edi, [esi+0x04]
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 002C71BF movss xmm0, dword ptr [ebp+0x1C]
    W32(c.eax + 0x4u, c.edi);  // 002C71C4 mov [eax+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 002C71C7 mov edi, [esi+0x08]
    W32(c.eax + 0x8u, c.edi);  // 002C71CA mov [eax+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 002C71CD mov esi, [esi+0x0C]
    W32(c.eax + 0xCu, c.esi);  // 002C71D0 mov [eax+0x0C], esi
    c.eax = R32(0x960030u);  // 002C71D3 mov eax, [0x00960030]
    c.esi = R32(0x960034u);  // 002C71D8 mov esi, [0x00960034]
    c.eax = c.eax + c.eax * 2;  // 002C71DE lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002C71E1 shl eax, 0x04
    W32(c.eax + c.esi * 1 + 0x20u, c.xmm[0].u[0]);  // 002C71E4 movss [eax+esi*1+0x20], xmm0
    c.eax = R32(c.ecx + 0x4u);  // 002C71EA mov eax, [ecx+0x04]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.edx * 2)))));  // 002C71ED movsx edx, word ptr [eax+edx*2]
    c.ecx = R32(c.ecx + 0xCu);  // 002C71F1 mov ecx, [ecx+0x0C]
    c.eax = R32(0x960030u);  // 002C71F4 mov eax, [0x00960030]
    c.edx = c.edx << 3u;  // 002C71F9 shl edx, 0x03
    c.ecx = c.ecx - c.edx;  // 002C71FC sub ecx, edx
    c.edx = c.eax + c.eax * 2;  // 002C71FE lea edx, [eax+eax*2]
    c.eax = R32(0x960034u);  // 002C7201 mov eax, [0x00960034]
    c.edx = c.edx << 4u;  // 002C7206 shl edx, 0x04
    W32(c.edx + c.eax * 1, c.ecx);  // 002C7209 mov [edx+eax*1], ecx
    c.eax = R32(0x960030u);  // 002C720C mov eax, [0x00960030]
    c.edi = Pop(c);  // 002C7211 pop edi
    c.eax = c.eax + 1u;  // 002C7212 inc eax
    c.esi = Pop(c);  // 002C7213 pop esi
    W32(0x960030u, c.eax);  // 002C7214 mov [0x00960030], eax
    c.ebx = Pop(c);  // 002C7219 pop ebx
    c.esp = c.ebp;  // 002C721A mov esp, ebp
    c.ebp = Pop(c);  // 002C721C pop ebp
    return Ret(c);  // 002C721D ret
}

// Mat34_RotateVector (002C7220)
// a vector turned by the rows of a 3x3 (16-byte rows), in place: v = {row0 . v, row1 . v, row2 . v}, each dot product
// summed x, y, z; returns the last component (left in xmm0)
void Mat34_RotateVector(X86Context& c) {
    Push(c, c.ebp);  // 002C7220 push ebp
    c.ebp = c.esp;  // 002C7221 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C7223 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002C7226 sub esp, 0x1C
    c.xmm[0] = M128(c.ecx);  // 002C7229 movaps xmm0, [ecx]
    Push(c, c.esi);  // 002C722C push esi
    c.edx = c.eax;  // 002C722D mov edx, eax
    c.esi = R32(c.edx);  // 002C722F mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002C7231 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002C7235 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 002C7238 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002C723C mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002C723F mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 002C7242 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edx);  // 002C7246 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002C724A movaps xmm1, [esp+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 002C724F mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002C7252 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002C7255 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002C7259 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002C725C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C7260 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C7264 addss xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 002C7268 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C726D movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.xmm[0].u[0]);  // 002C7273 movss [eax], xmm0
    c.xmm[0] = M128(c.ecx + 0x10u);  // 002C7277 movaps xmm0, [ecx+0x10]
    MulPs(c.xmm[0], c.xmm[1]);  // 002C727B mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002C727E movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002C7281 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002C7285 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002C7288 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C728C addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C7290 addss xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 002C7294 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C7299 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002C729F movss [eax+0x04], xmm0
    c.xmm[0] = M128(c.ecx + 0x20u);  // 002C72A4 movaps xmm0, [ecx+0x20]
    MulPs(c.xmm[0], c.xmm[1]);  // 002C72A8 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002C72AB movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002C72AE movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002C72B1 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002C72B5 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C72B9 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C72BD addss xmm0, xmm1
    M128(c.esp + 0x10u) = c.xmm[0];  // 002C72C1 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C72C6 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002C72CC movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 002C72D1 pop esi
    c.esp = c.ebp;  // 002C72D2 mov esp, ebp
    c.ebp = Pop(c);  // 002C72D4 pop ebp
    return Ret(c);  // 002C72D5 ret
}

// CM_BoxLeafnums_r (002C73A0)
// Q3's CM_BoxLeafnums_r on packed SSE: down from node num, each node's plane {normal, dist} against the box (list +0x10
// mins, +0x20 maxs; per axis the maxs where the normal is at or above 0 for the far corner, at or below 0 for the
// near one), the positive distance past the plane kept in *min_distance when smaller; both sides recursed into the
// first child, else the side the box is on (side 0, only with NaN, reads the plane pointer as the game does); a leaf
// goes to the list's store callback (+0x34)
void CM_BoxLeafnums_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C73A0 push ebp
    c.ebp = c.esp;  // 002C73A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C73A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002C73A6 sub esp, 0x54
    c.edx = R32(0x95F6B8u);  // 002C73A9 mov edx, [0x0095F6B8]
    c.eax = R32(c.ebp + 0xCu);  // 002C73AF mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 002C73B2 push ebx
    c.ebx = R32(c.edx + 0xCu);  // 002C73B3 mov ebx, [edx+0x0C]
    Push(c, c.esi);  // 002C73B6 push esi
    Push(c, c.edi);  // 002C73B7 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002C73B8 mov edi, [ebp+0x08]
    goto loc_002C73C0;  // 002C73BB jmp 0x002C73C0
loc_002C73C0:
    ua = c.eax; ub = R32(c.edx + 0x8u);
    c.ecx = c.eax;  // 002C73C3 mov ecx, eax
    if (ua >= ub) {  // 002C73C5 jb 0x002C73C9
        c.ecx = 0u;  // 002C73C7 xor ecx, ecx
    }
    c.esi = R32(c.edx + 0xCu);  // 002C73C9 mov esi, [edx+0x0C]
    c.ecx = c.ecx << 4u;  // 002C73CC shl ecx, 0x04
    c.ecx = c.ecx + c.esi;  // 002C73CF add ecx, esi
    c.esi = c.ecx;  // 002C73D1 mov esi, ecx
    if (uint32_t(R16(c.esi)) != 0xFFFFu) goto loc_002C752F;  // 002C73D7 jnz 0x002C752F
    c.eax = R32(c.esi + 0x4u);  // 002C73DD mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 002C73E0 mov ecx, [eax]
    c.xmm[0] = M128(0x82E680u);  // 002C73E2 movaps xmm0, [0x0082E680]
    c.xmm[3] = M128(c.edi + 0x20u);  // 002C73E9 movaps xmm3, [edi+0x20]
    c.xmm[4] = M128(c.edi + 0x10u);  // 002C73ED movaps xmm4, [edi+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 002C73F1 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002C73F5 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002C73F8 mov [esp+0x14], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C73FC mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002C73FF mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002C7402 mov [esp+0x1C], eax
    c.xmm[6] = c.xmm[3];  // 002C7406 movaps xmm6, xmm3
    W32(c.esp + 0x18u, c.ecx);  // 002C7409 mov [esp+0x18], ecx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002C740D movaps xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 002C7412 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 2); }  // 002C7415 cmpps xmm2, xmm0, 0x02
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 2); }  // 002C7419 cmpps xmm0, xmm1, 0x02
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = a & b; } }  // 002C741D andps xmm6, xmm0
    c.xmm[5] = c.xmm[0];  // 002C7420 movaps xmm5, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 002C7423 andnps xmm5, xmm4
    c.xmm[0] = c.xmm[6];  // 002C7426 movaps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a | b; } }  // 002C7429 orps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[1]);  // 002C742C mulps xmm0, xmm1
    c.xmm[5] = c.xmm[0];  // 002C742F movaps xmm5, xmm0
    c.xmm[6] = c.xmm[0];  // 002C7432 movaps xmm6, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 002C7435 shufps xmm5, xmm0, 0xAA
    ShufPs(c.xmm[6], c.xmm[0], 0x55u);  // 002C7439 shufps xmm6, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002C743D addss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002C7441 addss xmm0, xmm5
    M128(c.esp + 0x20u) = c.xmm[0];  // 002C7445 movaps [esp+0x20], xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a & b; } }  // 002C744A andps xmm3, xmm2
    c.xmm[0] = c.xmm[2];  // 002C744D movaps xmm0, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 002C7450 andnps xmm0, xmm4
    c.xmm[4] = X86Xmm{};  // 002C7453 xorps xmm4, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a | b; } }  // 002C7456 orps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 002C7459 movaps xmm0, xmm3
    MulPs(c.xmm[0], c.xmm[1]);  // 002C745C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002C745F movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002C7462 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002C7465 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002C7469 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C746D addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 002C7471 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C7477 addss xmm0, xmm2
    M128(c.esp + 0x40u) = c.xmm[0];  // 002C747B movaps [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002C7480 movss xmm0, dword ptr [esp+0x20]
    c.eax = 0u;  // 002C7486 xor eax, eax
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    c.xmm[2] = c.xmm[4];  // 002C748B movaps xmm2, xmm4
    if (fa > fb) {  // 002C748E jbe 0x002C74AF
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002C7490 movss xmm0, xmm0
        c.xmm[2] = c.xmm[1];  // 002C7494 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 002C7497 shufps xmm2, xmm1, 0xFF
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C749B shufps xmm0, xmm0, 0x00
        SubPs(c.xmm[2], c.xmm[0]);  // 002C749F subps xmm2, xmm0
        M128(c.esp + 0x30u) = c.xmm[2];  // 002C74A2 movaps [esp+0x30], xmm2
        LoadSS(c, 2, R32(c.esp + 0x30u));  // 002C74A7 movss xmm2, dword ptr [esp+0x30]
        goto loc_002C74B4;  // 002C74AD jmp 0x002C74B4
    }
    c.eax = 0x1u;  // 002C74AF mov eax, 0x01
loc_002C74B4:
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002C74B4 movss xmm0, dword ptr [esp+0x40]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002C74BD jbe 0x002C74DE
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002C74BF movss xmm0, xmm0
        c.xmm[2] = c.xmm[1];  // 002C74C3 movaps xmm2, xmm1
        ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 002C74C6 shufps xmm2, xmm1, 0xFF
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002C74CA shufps xmm0, xmm0, 0x00
        SubPs(c.xmm[0], c.xmm[2]);  // 002C74CE subps xmm0, xmm2
        M128(c.esp + 0x50u) = c.xmm[0];  // 002C74D1 movaps [esp+0x50], xmm0
        LoadSS(c, 2, R32(c.esp + 0x50u));  // 002C74D6 movss xmm2, dword ptr [esp+0x50]
        goto loc_002C74E1;  // 002C74DC jmp 0x002C74E1
    }
    c.eax = c.eax | 0x2u;  // 002C74DE or eax, 0x02
loc_002C74E1:
    fa = c.xmm[2].f[0]; fb = c.xmm[4].f[0];
    c.ecx = R32(c.ebp + 0x10u);  // 002C74E4 mov ecx, [ebp+0x10]
    if (!(fa > fb)) goto loc_002C74F6;  // 002C74E7 jbe 0x002C74F6
    LoadSS(c, 0, R32(c.ecx));  // 002C74E9 movss xmm0, dword ptr [ecx]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_002C74F6;  // 002C74F0 jbe 0x002C74F6
    W32(c.ecx, c.xmm[2].u[0]);  // 002C74F2 movss [ecx], xmm2
loc_002C74F6:
    if (c.eax == 0x3u) {  // 002C74F9 jnz 0x002C7521
        Push(c, c.ecx);  // 002C74FB push ecx
        c.ecx = R32(c.esi + 0x8u);  // 002C74FC mov ecx, [esi+0x08]
        c.ecx = c.ecx - c.ebx;  // 002C74FF sub ecx, ebx
        c.ecx = uint32_t(int32_t(c.ecx) >> 4u);  // 002C7501 sar ecx, 0x04
        Push(c, c.ecx);  // 002C7504 push ecx
        Push(c, c.edi);  // 002C7505 push edi
        CallAt(c, 0x002C73A0, 0x002C750B);  // 002C7506 call 0x002C73A0
        c.eax = R32(c.esi + 0xCu);  // 002C750B mov eax, [esi+0x0C]
        c.edx = R32(0x95F6B8u);  // 002C750E mov edx, [0x0095F6B8]
        c.eax = c.eax - c.ebx;  // 002C7514 sub eax, ebx
        c.esp = c.esp + 0xCu;  // 002C7516 add esp, 0x0C
        c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002C7519 sar eax, 0x04
        goto loc_002C73C0;  // 002C751C jmp 0x002C73C0
    }
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);  // 002C7521 mov eax, [esi+eax*4+0x04]
    c.eax = c.eax - c.ebx;  // 002C7525 sub eax, ebx
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002C7527 sar eax, 0x04
    goto loc_002C73C0;  // 002C752A jmp 0x002C73C0
loc_002C752F:
    Push(c, c.eax);  // 002C752F push eax
    Push(c, c.edi);  // 002C7530 push edi
    CallAt(c, R32(c.edi + 0x34u), 0x002C7534);  // 002C7531 call [edi+0x34]
    c.esp = c.esp + 0x8u;  // 002C7534 add esp, 0x08
    c.edi = Pop(c);  // 002C7537 pop edi
    c.esi = Pop(c);  // 002C7538 pop esi
    c.ebx = Pop(c);  // 002C7539 pop ebx
    c.esp = c.ebp;  // 002C753A mov esp, ebp
    c.ebp = Pop(c);  // 002C753C pop ebp
    return Ret(c);  // 002C753D ret
}

// CM_PointLeafnumFromRoot (002C7540): CM_PointLeafnum_r from node 0
void CM_PointLeafnumFromRoot(X86Context& c) {
    c.eax = 0u;  // 002C7540 xor eax, eax
    return Jump(c, 0x002C1060);  // 002C7542 jmp 0x002C1060
}

// ChopWinding (002C7550): Q3's ChopWinding: a winding (esi) clipped by the plane of the arguments (0x2C1690, epsilon
// 0.1), the original and the back part freed (with the warning when already freed), the front part returned (in:
// ESI)
void ChopWinding(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 002C7550 mov edx, [esp+0x08]
    LoadSS(c, 1, R32(0x83EBF8u));  // 002C7554 movss xmm1, dword ptr [0x0083EBF8]
    c.esp = c.esp - 0x8u;  // 002C755C sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 002C755F lea eax, [esp+0x04]
    Push(c, c.eax);  // 002C7563 push eax
    c.eax = R32(c.esp + 0x10u);  // 002C7564 mov eax, [esp+0x10]
    c.ecx = c.esp + 0x4u;  // 002C7568 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002C756C push ecx
    Push(c, c.edx);  // 002C756D push edx
    Push(c, c.eax);  // 002C756E push eax
    Push(c, c.esi);  // 002C756F push esi
    CallAt(c, 0x002C1690, 0x002C7575);  // 002C7570 call 0x002C1690
    c.eax = R32(c.esi);  // 002C7575 mov eax, [esi]
    c.esp = c.esp + 0x14u;  // 002C7577 add esp, 0x14
    if (c.eax == 0xDEADDEADu) {  // 002C757F jnz 0x002C7590
        Push(c, 0x833ED0u);  // 002C7581 push 0x833ED0
        Push(c, 0x0u);  // 002C7586 push 0x00
        CallAt(c, 0x002938F0, 0x002C758D);  // 002C7588 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002C758D add esp, 0x08
    }
    c.ecx = R32(0x927B28u);  // 002C7590 mov ecx, [0x00927B28]
    c.ecx = c.ecx - 1u;  // 002C7596 dec ecx
    Push(c, c.esi);  // 002C7597 push esi
    W32(c.esi, 0xDEADDEADu);  // 002C7598 mov dword ptr [esi], 0xDEADDEAD
    W32(0x927B28u, c.ecx);  // 002C759E mov [0x00927B28], ecx
    CallAt(c, 0x000428D0, 0x002C75A9);  // 002C75A4 call 0x000428D0
    c.eax = R32(c.esp + 0x8u);  // 002C75A9 mov eax, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 002C75AD add esp, 0x04
    if (c.eax != 0) {  // 002C75B2 jz 0x002C75E7
        if (R32(c.eax) == 0xDEADDEADu) {  // 002C75BA jnz 0x002C75CB
            Push(c, 0x833ED0u);  // 002C75BC push 0x833ED0
            Push(c, 0x0u);  // 002C75C1 push 0x00
            CallAt(c, 0x002938F0, 0x002C75C8);  // 002C75C3 call 0x002938F0
            c.esp = c.esp + 0x8u;  // 002C75C8 add esp, 0x08
        }
        c.edx = R32(0x927B28u);  // 002C75CB mov edx, [0x00927B28]
        c.edx = c.edx - 1u;  // 002C75D1 dec edx
        Push(c, c.eax);  // 002C75D2 push eax
        W32(c.eax, 0xDEADDEADu);  // 002C75D3 mov dword ptr [eax], 0xDEADDEAD
        W32(0x927B28u, c.edx);  // 002C75D9 mov [0x00927B28], edx
        CallAt(c, 0x000428D0, 0x002C75E4);  // 002C75DF call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C75E4 add esp, 0x04
    }
    c.eax = R32(c.esp);  // 002C75E7 mov eax, [esp]
    c.esp = c.esp + 0x8u;  // 002C75EA add esp, 0x08
    return Ret(c);  // 002C75ED ret
}

// G_PushCapsuleOutOfSolids (002E2F50)
// G_PushCapsuleOutOfSolids(pm, radius): the player (pm +0: its position, 16 bytes) is pushed out of what it is stuck
// in, as three spheres of the radius: at the radius above its position, at half its height (pm +0x118) and at its
// height less the radius. The box around the spheres (the middle one's center, grown by 0x83eba8 times the radius
// and by 0x83eb90 more up and down) is kept in the player's collision entity (ps +0x7c's entity: box at +0x430 and
// +0x440, the candidates found in it at +0x450 and +0x454) and gathered again (CM_GatherBoxCandidates) only when the
// new box is not inside it by 0x82e3c0. The brushes and triangles in the box are filtered into the frame
// (CM_FilterBoxCandidates) and the entities in it listed (SV_AreaEntities, at 0x98e490). Then for each sphere, its
// center: each listed entity still alive and not the player pushes it out, a brush model (+0xdc) by each of its
// brushes of the player's content mask (pm +0x5c) in the entity's space (CM_PushPointOutOfBrush), any other entity to
// the radius plus 0x83eb94 from its box (+0x100 .. +0x110) when nearer than the radius (and farther than 0x83eb4c);
// then each static brush and each triangle (CM_PushSphereOutOfTriangle); the player's position moved with it.
// Returns al: something pushed it. The frame (an aligned 0x1934 bytes under the stack probe), its locals, the calls
// and their registers are the game's, as are the registers it leaves
void G_PushCapsuleOutOfSolids(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E2F50 push ebp
    c.ebp = c.esp;  // 002E2F51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E2F53 and esp, 0xFFFFFFF0
    c.eax = 0x1934u;  // 002E2F56 mov eax, 0x1934
    CallAt(c, 0x001F0FB0, 0x002E2F60);  // 002E2F5B call 0x001F0FB0
    Push(c, c.ebx);  // 002E2F60 push ebx
    Push(c, c.esi);  // 002E2F61 push esi
    Push(c, c.edi);  // 002E2F62 push edi
    c.ebx = R32(c.ebp + 0x8u);  // 002E2F63 mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx);  // 002E2F66 mov eax, [ebx]
    LoadSS(c, 0, R32(c.ebx + 0x108u));  // 002E2F68 movss xmm0, dword ptr [ebx+0x108]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x118u));  // 002E2F70 addss xmm0, [ebx+0x118]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002E2F78 mulss xmm0, [0x0083EB24]
    c.ecx = c.eax;  // 002E2F80 mov ecx, eax
    c.edx = R32(c.ecx);  // 002E2F82 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002E2F84 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E2F88 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002E2F8B mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E2F8F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E2F92 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E2F95 mov [esp+0x18], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002E2F99 addss xmm0, [esp+0x18]
    c.esi = 0u;  // 002E2F9F xor esi, esi
    W32(c.esp + 0x1Cu, c.ecx);  // 002E2FA1 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x120u;  // 002E2FA5 lea ecx, [esp+0x120]
    c.edx = c.esp + 0x930u;  // 002E2FAC lea edx, [esp+0x930]
    W32(c.esp + 0x1930u, c.edx);  // 002E2FB3 mov [esp+0x1930], edx
    W32(c.esp + 0x1934u, c.esi);  // 002E2FBA mov [esp+0x1934], esi
    W32(c.esp + 0x920u, c.ecx);  // 002E2FC1 mov [esp+0x920], ecx
    W32(c.esp + 0x924u, c.esi);  // 002E2FC8 mov [esp+0x924], esi
    c.ecx = R32(c.eax + 0x7Cu);  // 002E2FCF mov ecx, [eax+0x7C]
    c.eax = c.ecx;  // 002E2FD2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E2FD4 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 002E2FDE mov byte ptr [esp+0x0F], 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E2FE3 movss [esp+0x18], xmm0
    W32(c.esp + 0x48u, c.esi);  // 002E2FE9 mov [esp+0x48], esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E300A;  // 002E2FED jnl 0x002E300A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002E2FEF mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E2FF6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002E300A;  // 002E2FFB jnz 0x002E300A
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002E2FFD mov edx, [eax*8+0x97A968]
    W32(c.esp + 0x48u, c.edx);  // 002E3004 mov [esp+0x48], edx
    c.esi = c.edx;  // 002E3008 mov esi, edx
loc_002E300A:
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 002E300A movss xmm7, dword ptr [ebp+0x0C]
    LoadSS(c, 0, R32(0x83EBA8u));  // 002E300F movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[3] = M128(c.esi + 0x430u);  // 002E3017 movaps xmm3, [esi+0x430]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E301E shufps xmm0, xmm0, 0x00
    c.xmm[1].u[0] = c.xmm[7].u[0];  // 002E3022 movss xmm1, xmm7
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E3026 shufps xmm1, xmm1, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E302A mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E302D movaps xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[1];  // 002E3032 movaps xmm2, xmm1
    AddPs(c.xmm[1], c.xmm[0]);  // 002E3035 addps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E3038 movaps [esp+0x30], xmm1
    SubPs(c.xmm[2], c.xmm[0]);  // 002E303D subps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002E3040 movss xmm0, dword ptr [0x0083EB90]
    M128(c.esp + 0x10u) = c.xmm[2];  // 002E3048 movaps [esp+0x10], xmm2
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 002E304D movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002E3053 subss xmm1, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002E3057 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 002E305D movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E3063 addss xmm1, xmm0
    c.xmm[0] = M128(0x82E3C0u);  // 002E3067 movaps xmm0, [0x0082E3C0]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002E306E movss [esp+0x38], xmm1
    c.xmm[1] = M128(c.esi + 0x440u);  // 002E3074 movaps xmm1, [esi+0x440]
    c.xmm[2] = M128(c.esp + 0x30u);  // 002E307B movaps xmm2, [esp+0x30]
    c.edi = c.esi + 0x440u;  // 002E3080 lea edi, [esi+0x440]
    c.eax = c.esi + 0x430u;  // 002E3086 lea eax, [esi+0x430]
    SubPs(c.xmm[2], c.xmm[1]);  // 002E308C subps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E308F movaps xmm1, [esp+0x10]
    SubPs(c.xmm[3], c.xmm[1]);  // 002E3094 subps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002E3097 maxps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 002E309A cmpps xmm3, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 002E309E movmskps ecx, xmm3
    c.ecx = c.ecx & 0x7u;  // 002E30A1 and ecx, 0x07
    if ((c.ecx & 0xFF) != 0x7u) {  // 002E30A7 jz 0x002E30FF
        c.ecx = R32(c.esp + 0x10u);  // 002E30A9 mov ecx, [esp+0x10]
        c.edx = c.eax;  // 002E30AD mov edx, eax
        W32(c.edx, c.ecx);  // 002E30AF mov [edx], ecx
        c.ecx = R32(c.esp + 0x14u);  // 002E30B1 mov ecx, [esp+0x14]
        W32(c.edx + 0x4u, c.ecx);  // 002E30B5 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x18u);  // 002E30B8 mov ecx, [esp+0x18]
        W32(c.edx + 0x8u, c.ecx);  // 002E30BC mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 002E30BF mov ecx, [esp+0x1C]
        W32(c.edx + 0xCu, c.ecx);  // 002E30C3 mov [edx+0x0C], ecx
        c.ecx = R32(c.esp + 0x30u);  // 002E30C6 mov ecx, [esp+0x30]
        c.edx = c.edi;  // 002E30CA mov edx, edi
        W32(c.edx, c.ecx);  // 002E30CC mov [edx], ecx
        c.ecx = R32(c.esp + 0x34u);  // 002E30CE mov ecx, [esp+0x34]
        W32(c.edx + 0x4u, c.ecx);  // 002E30D2 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x38u);  // 002E30D5 mov ecx, [esp+0x38]
        W32(c.edx + 0x8u, c.ecx);  // 002E30D9 mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 002E30DC mov ecx, [esp+0x3C]
        W32(c.edx + 0xCu, c.ecx);  // 002E30E0 mov [edx+0x0C], ecx
        c.edx = R32(c.esi + 0x454u);  // 002E30E3 mov edx, [esi+0x454]
        c.ecx = R32(c.esi + 0x450u);  // 002E30E9 mov ecx, [esi+0x450]
        Push(c, c.edx);  // 002E30EF push edx
        Push(c, c.ecx);  // 002E30F0 push ecx
        Push(c, c.eax);  // 002E30F1 push eax
        CallAt(c, 0x002CB0F0, 0x002E30F7);  // 002E30F2 call 0x002CB0F0
        LoadSS(c, 7, R32(c.ebp + 0xCu));  // 002E30F7 movss xmm7, dword ptr [ebp+0x0C]
        c.esp = c.esp + 0xCu;  // 002E30FC add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x450u);  // 002E30FF mov eax, [esi+0x450]
    c.ecx = R32(c.ebx + 0x5Cu);  // 002E3105 mov ecx, [ebx+0x5C]
    c.edx = c.esp + 0x930u;  // 002E3108 lea edx, [esp+0x930]
    Push(c, c.edx);  // 002E310F push edx
    Push(c, c.eax);  // 002E3110 push eax
    Push(c, c.ecx);  // 002E3111 push ecx
    c.ecx = R32(c.esi + 0x454u);  // 002E3112 mov ecx, [esi+0x454]
    c.edx = c.esp + 0x3Cu;  // 002E3118 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 002E311C push edx
    c.eax = c.esp + 0x20u;  // 002E311D lea eax, [esp+0x20]
    Push(c, c.eax);  // 002E3121 push eax
    c.eax = c.esp + 0x134u;  // 002E3122 lea eax, [esp+0x134]
    CallAt(c, 0x002C6630, 0x002E312E);  // 002E3129 call 0x002C6630
    SetLow8(c.eax, uint32_t(R8(0x98E690u)));  // 002E312E mov al, byte ptr [0x0098E690]
    c.esp = c.esp + 0x14u;  // 002E3133 add esp, 0x14
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 002E3138 jnz 0x002E314F
        W32(0x98E690u, R32(0x98E690u) | 0x1u);  // 002E313A or dword ptr [0x0098E690], 0x01
        c.ecx = 0x80u;  // 002E3141 mov ecx, 0x80
        c.eax = 0u;  // 002E3146 xor eax, eax
        c.edi = 0x98E490u;  // 002E3148 mov edi, 0x98E490
        x86_rep_stos(c, kernel::g_base, 4);  // 002E314D rep stosd
    }
    c.ecx = R32(c.esp + 0x10u);  // 002E314F mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 002E3153 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 002E3157 mov eax, [esp+0x18]
    W32(0x98E470u, c.ecx);  // 002E315B mov [0x0098E470], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002E3161 mov ecx, [esp+0x1C]
    W32(0x98E474u, c.edx);  // 002E3165 mov [0x0098E474], edx
    c.edx = R32(c.esp + 0x30u);  // 002E316B mov edx, [esp+0x30]
    W32(0x98E478u, c.eax);  // 002E316F mov [0x0098E478], eax
    c.eax = R32(c.esp + 0x34u);  // 002E3174 mov eax, [esp+0x34]
    W32(0x98E47Cu, c.ecx);  // 002E3178 mov [0x0098E47C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 002E317E mov ecx, [esp+0x38]
    W32(0x98E480u, c.edx);  // 002E3182 mov [0x0098E480], edx
    c.edx = R32(c.esp + 0x3Cu);  // 002E3188 mov edx, [esp+0x3C]
    W32(0x98E484u, c.eax);  // 002E318C mov [0x0098E484], eax
    W32(0x98E488u, c.ecx);  // 002E3191 mov [0x0098E488], ecx
    W32(0x98E48Cu, c.edx);  // 002E3197 mov [0x0098E48C], edx
    c.eax = R32(c.ebx + 0x5Cu);  // 002E319D mov eax, [ebx+0x5C]
    Push(c, c.eax);  // 002E31A0 push eax
    Push(c, 0x80u);  // 002E31A1 push 0x80
    Push(c, 0x98E490u);  // 002E31A6 push 0x98E490
    c.eax = 0x98E480u;  // 002E31AB mov eax, 0x98E480
    c.ecx = 0x98E470u;  // 002E31B0 mov ecx, 0x98E470
    CallAt(c, 0x002CC400, 0x002E31BA);  // 002E31B5 call 0x002CC400
    W32(0x98E460u, c.eax);  // 002E31BA mov [0x0098E460], eax
    LoadSS(c, 0, R32(c.ebx + 0x118u));  // 002E31BF movss xmm0, dword ptr [ebx+0x118]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002E31C7 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002E31CF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x118u));  // 002E31D5 movss xmm0, dword ptr [ebx+0x118]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002E31DD subss xmm0, xmm7
    c.esp = c.esp + 0xCu;  // 002E31E1 add esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[7].u[0]);  // 002E31E4 movss [esp+0x30], xmm7
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002E31EA movss [esp+0x38], xmm0
    W32(c.esp + 0x44u, 0x0u);  // 002E31F0 mov dword ptr [esp+0x44], 0x00
    goto loc_002E3200;  // 002E31F8 jmp 0x002E3200
loc_002E31FA:
    c.ebx = R32(c.ebp + 0x8u);  // 002E31FA mov ebx, [ebp+0x08]
    // 002E31FD lea ecx, [ecx] (filler)
loc_002E3200:
    c.ecx = R32(c.ebx);  // 002E3200 mov ecx, [ebx]
    c.edx = R32(c.ecx);  // 002E3202 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E3204 mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 002E3207 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E320B mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 002E320E mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E3212 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x44u);  // 002E3215 mov ecx, [esp+0x44]
    W32(c.esp + 0x18u, c.edx);  // 002E3219 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E321D movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.ecx * 4 + 0x30u));  // 002E3223 addss xmm0, [esp+ecx*4+0x30]
    W32(c.esp + 0x1Cu, c.eax);  // 002E3229 mov [esp+0x1C], eax
    c.eax = R32(0x98E460u);  // 002E322D mov eax, [0x0098E460]
    c.edx = 0u;  // 002E3232 xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E3236 movss [esp+0x18], xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 002E323C mov [esp+0x2C], edx
    if (int32_t(ua) <= 0) goto loc_002E34BF;  // 002E3240 jle 0x002E34BF
    goto loc_002E3250;  // 002E3246 jmp 0x002E3250
loc_002E3250:
    c.ecx = R32(c.edx * 4 + 0x98E490u);  // 002E3250 mov ecx, [edx*4+0x98E490]
    c.eax = c.ecx;  // 002E3257 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002E3259 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002E34AD;  // 002E3263 jnl 0x002E34AD
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002E3269 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E3270 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002E34AD;  // 002E3275 jnz 0x002E34AD
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002E327B mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002E34AD;  // 002E3284 jz 0x002E34AD
    if (c.ebx == R32(c.esp + 0x48u)) goto loc_002E34AD;  // 002E328E jz 0x002E34AD
    c.eax = R32(c.ebx + 0xDCu);  // 002E3294 mov eax, [ebx+0xDC]
    if (c.eax == 0) goto loc_002E33FB;  // 002E329C jz 0x002E33FB
    c.edx = c.esp + 0xB0u;  // 002E32A2 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 002E32A9 push edx
    Push(c, c.ebx);  // 002E32AA push ebx
    CallAt(c, 0x002DE120, 0x002E32B0);  // 002E32AB call 0x002DE120
    c.ecx = 0xCu;  // 002E32B0 mov ecx, 0x0C
    c.esi = c.esp + 0xB0u;  // 002E32B5 lea esi, [esp+0xB0]
    c.edi = c.esp + 0xF0u;  // 002E32BC lea edi, [esp+0xF0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002E32C3 rep movsd
    c.xmm[4] = M128(c.esp + 0x100u);  // 002E32C5 movaps xmm4, [esp+0x100]
    c.xmm[3] = M128(c.esp + 0xF0u);  // 002E32CD movaps xmm3, [esp+0xF0]
    c.xmm[1] = M128(c.esp + 0x110u);  // 002E32D5 movaps xmm1, [esp+0x110]
    c.edi = R32(c.ebx + 0xDCu);  // 002E32DD mov edi, [ebx+0xDC]
    c.eax = R32(c.edi);  // 002E32E3 mov eax, [edi]
    c.xmm[0] = c.xmm[3];  // 002E32E5 movaps xmm0, xmm3
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 002E32E8 shufps xmm0, xmm4, 0x44
    c.xmm[2] = c.xmm[0];  // 002E32EC movaps xmm2, xmm0
    ShufPs(c.xmm[0], c.xmm[1], 0x5Du);  // 002E32EF shufps xmm0, xmm1, 0x5D
    ShufPs(c.xmm[2], c.xmm[1], 0x08u);  // 002E32F3 shufps xmm2, xmm1, 0x08
    ShufPs(c.xmm[3], c.xmm[4], 0xEEu);  // 002E32F7 shufps xmm3, xmm4, 0xEE
    c.xmm[4] = M128(c.esp + 0xE0u);  // 002E32FB movaps xmm4, [esp+0xE0]
    ShufPs(c.xmm[3], c.xmm[1], 0xA8u);  // 002E3303 shufps xmm3, xmm1, 0xA8
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E3307 movaps xmm1, [esp+0x10]
    SubPs(c.xmm[1], c.xmm[4]);  // 002E330C subps xmm1, xmm4
    c.xmm[5] = c.xmm[1];  // 002E330F movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0xAAu);  // 002E3312 shufps xmm5, xmm1, 0xAA
    MulPs(c.xmm[3], c.xmm[5]);  // 002E3316 mulps xmm3, xmm5
    c.xmm[5] = c.xmm[1];  // 002E3319 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x55u);  // 002E331C shufps xmm5, xmm1, 0x55
    MulPs(c.xmm[0], c.xmm[5]);  // 002E3320 mulps xmm0, xmm5
    c.xmm[5] = c.xmm[1];  // 002E3323 movaps xmm5, xmm1
    ShufPs(c.xmm[5], c.xmm[1], 0x00u);  // 002E3326 shufps xmm5, xmm1, 0x00
    MulPs(c.xmm[2], c.xmm[5]);  // 002E332A mulps xmm2, xmm5
    AddPs(c.xmm[2], c.xmm[0]);  // 002E332D addps xmm2, xmm0
    c.ebx = 0u;  // 002E3330 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    c.xmm[0] = c.xmm[2];  // 002E3334 movaps xmm0, xmm2
    AddPs(c.xmm[0], c.xmm[3]);  // 002E3337 addps xmm0, xmm3
    M128(c.esp + 0x90u) = c.xmm[0];  // 002E333A movaps [esp+0x90], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 002E3342 mov [esp+0x4C], ebx
    if (ua <= ub) goto loc_002E33A6;  // 002E3346 jbe 0x002E33A6
    goto loc_002E3350;  // 002E3348 jmp 0x002E3350
loc_002E3350:
    c.eax = R32(c.edi + 0x4u);  // 002E3350 mov eax, [edi+0x04]
    c.edx = R32(c.ebp + 0x8u);  // 002E3353 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x8u);  // 002E3356 mov ecx, [eax+ebx*1+0x08]
    c.esi = R32(c.edx + 0x5Cu);  // 002E335A mov esi, [edx+0x5C]
    c.eax = c.eax + c.ebx;  // 002E335D add eax, ebx
    if ((c.esi & c.ecx) != 0) {  // 002E3361 jz 0x002E3394
        LoadSS(c, 2, R32(c.ebp + 0xCu));  // 002E3363 movss xmm2, dword ptr [ebp+0x0C]
        c.ecx = c.esp + 0x90u;  // 002E3368 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 002E336F push ecx
        c.esi = c.ecx;  // 002E3370 mov esi, ecx
        CallAt(c, 0x002C6400, 0x002E3377);  // 002E3372 call 0x002C6400
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 002E3377 mov cl, byte ptr [esp+0x13]
        c.xmm[0] = M128(c.esp + 0x94u);  // 002E337B movaps xmm0, [esp+0x94]
        c.xmm[4] = M128(c.esp + 0xE4u);  // 002E3383 movaps xmm4, [esp+0xE4]
        c.esp = c.esp + 0x4u;  // 002E338B add esp, 0x04
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 002E338E or cl, al
        W8(c.esp + 0xFu, uint8_t((c.ecx & 0xFF)));  // 002E3390 mov byte ptr [esp+0x0F], cl
    }
    c.eax = R32(c.esp + 0x4Cu);  // 002E3394 mov eax, [esp+0x4C]
    c.ecx = R32(c.edi);  // 002E3398 mov ecx, [edi]
    c.eax = c.eax + 1u;  // 002E339A inc eax
    c.ebx = c.ebx + 0x40u;  // 002E339B add ebx, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x4Cu, c.eax);  // 002E33A0 mov [esp+0x4C], eax
    if (ua < ub) goto loc_002E3350;  // 002E33A4 jb 0x002E3350
loc_002E33A6:
    c.xmm[2] = M128(c.esp + 0xD0u);  // 002E33A6 movaps xmm2, [esp+0xD0]
    c.xmm[3] = M128(c.esp + 0xC0u);  // 002E33AE movaps xmm3, [esp+0xC0]
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 002E33B6 movss xmm7, dword ptr [ebp+0x0C]
    c.edx = R32(c.esp + 0x2Cu);  // 002E33BB mov edx, [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 002E33BF movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002E33C2 shufps xmm1, xmm0, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 002E33C6 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002E33C9 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 002E33CC shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 002E33D0 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002E33D3 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 002E33D6 shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0xB0u);  // 002E33DA movaps xmm0, [esp+0xB0]
    MulPs(c.xmm[0], c.xmm[1]);  // 002E33E2 mulps xmm0, xmm1
    AddPs(c.xmm[4], c.xmm[0]);  // 002E33E5 addps xmm4, xmm0
    AddPs(c.xmm[4], c.xmm[3]);  // 002E33E8 addps xmm4, xmm3
    c.xmm[0] = c.xmm[4];  // 002E33EB movaps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[2]);  // 002E33EE addps xmm0, xmm2
    M128(c.esp + 0x10u) = c.xmm[0];  // 002E33F1 movaps [esp+0x10], xmm0
    goto loc_002E34AD;  // 002E33F6 jmp 0x002E34AD
loc_002E33FB:
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E33FB movaps xmm1, [esp+0x10]
    c.xmm[2] = M128(c.ebx + 0x100u);  // 002E3400 movaps xmm2, [ebx+0x100]
    c.xmm[0] = M128(c.ebx + 0x110u);  // 002E3407 movaps xmm0, [ebx+0x110]
    c.xmm[3] = c.xmm[1];  // 002E340E movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 002E3411 maxps xmm3, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_min(a, b); } }  // 002E3414 minps xmm3, xmm0
    SubPs(c.xmm[1], c.xmm[3]);  // 002E3417 subps xmm1, xmm3
    c.xmm[0] = c.xmm[1];  // 002E341A movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002E341D mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002E3420 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002E3423 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 002E3427 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002E342A shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E342E addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E3432 addss xmm0, xmm2
    M128(c.esp + 0xA0u) = c.xmm[0];  // 002E3436 movaps [esp+0xA0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002E343E movss xmm0, dword ptr [esp+0xA0]
    c.xmm[2] = c.xmm[7];  // 002E3447 movaps xmm2, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002E344A mulss xmm2, xmm7
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002E34AD;  // 002E3451 jbe 0x002E34AD
    if (!(c.xmm[0].f[0] > F(0x83EB4Cu))) goto loc_002E34AD;  // 002E345A jbe 0x002E34AD
    x87_push(c, double(F(c.esp + 0xA0u)));  // 002E345C fld [esp+0xA0]
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 002E3463 mov byte ptr [esp+0x0F], 0x01
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002E3468 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002E346A fst [esp+0x2C]
    x87_push(c, double(F(c.ebp + 0xCu)));  // 002E346E fld [ebp+0x0C]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s)); }  // 002E3471 fsub st0, st1
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002E3473 movss xmm0, dword ptr [esp+0x2C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E3479 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 002E347D movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 002E3480 shufps xmm2, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x83EB94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E3484 fadd [0x0083EB94]
    DivPs(c.xmm[1], c.xmm[2]);  // 002E348A divps xmm1, xmm2
    FstpF(c, c.esp + 0x2Cu);  // 002E348D fstp [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002E3491 movss xmm0, dword ptr [esp+0x2C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E3497 shufps xmm0, xmm0, 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E349B fstp st0
    MulPs(c.xmm[0], c.xmm[1]);  // 002E349D mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E34A0 movaps xmm1, [esp+0x10]
    AddPs(c.xmm[1], c.xmm[0]);  // 002E34A5 addps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 002E34A8 movaps [esp+0x10], xmm1
loc_002E34AD:
    c.eax = R32(0x98E460u);  // 002E34AD mov eax, [0x0098E460]
    c.edx = c.edx + 1u;  // 002E34B2 inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x2Cu, c.edx);  // 002E34B5 mov [esp+0x2C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E3250;  // 002E34B9 jl 0x002E3250
loc_002E34BF:
    c.ebx = R32(c.esp + 0x924u);  // 002E34BF mov ebx, [esp+0x924]
    c.edi = 0u;  // 002E34C6 xor edi, edi
    if (int32_t(c.ebx) <= 0) goto loc_002E3500;  // 002E34CA jle 0x002E3500
    // 002E34CC lea esp, [esp] (filler)
loc_002E34D0:
    c.edx = R32(c.esp + 0x920u);  // 002E34D0 mov edx, [esp+0x920]
    c.eax = R32(c.edx + c.edi * 4);  // 002E34D7 mov eax, [edx+edi*4]
    c.ecx = c.esp + 0x10u;  // 002E34DA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002E34DE push ecx
    c.esi = c.ecx;  // 002E34DF mov esi, ecx
    c.xmm[2] = c.xmm[7];  // 002E34E1 movaps xmm2, xmm7
    CallAt(c, 0x002C6400, 0x002E34E9);  // 002E34E4 call 0x002C6400
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x13u)));  // 002E34E9 mov dl, byte ptr [esp+0x13]
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 002E34ED movss xmm7, dword ptr [ebp+0x0C]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 002E34F2 or dl, al
    c.esp = c.esp + 0x4u;  // 002E34F4 add esp, 0x04
    c.edi = c.edi + 1u;  // 002E34F7 inc edi
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 002E34FA mov byte ptr [esp+0x0F], dl
    if (int32_t(ua) < int32_t(ub)) goto loc_002E34D0;  // 002E34FE jl 0x002E34D0
loc_002E3500:
    c.eax = R32(c.esp + 0x1934u);  // 002E3500 mov eax, [esp+0x1934]
    c.esi = 0u;  // 002E3507 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_002E361C;  // 002E350B jle 0x002E361C
    c.ebx = R32(c.esp + 0x1930u);  // 002E3511 mov ebx, [esp+0x1930]
    goto loc_002E3520;  // 002E3518 jmp 0x002E3520
loc_002E3520:
    c.eax = R32(c.ebx + c.esi * 8 + 0x4u);  // 002E3520 mov eax, [ebx+esi*8+0x04]
    c.ecx = R32(c.ebx + c.esi * 8);  // 002E3524 mov ecx, [ebx+esi*8]
    c.edi = R32(c.ecx + 0x44u);  // 002E3527 mov edi, [ecx+0x44]
    c.edx = c.eax;  // 002E352A mov edx, eax
    c.edx = c.edx << 4u;  // 002E352C shl edx, 0x04
    c.edx = c.edx + c.edi;  // 002E352F add edx, edi
    c.edi = R32(c.edx);  // 002E3531 mov edi, [edx]
    W32(c.esp + 0x80u, c.edi);  // 002E3533 mov [esp+0x80], edi
    c.edi = R32(c.edx + 0x4u);  // 002E353A mov edi, [edx+0x04]
    W32(c.esp + 0x84u, c.edi);  // 002E353D mov [esp+0x84], edi
    c.edi = R32(c.edx + 0x8u);  // 002E3544 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E3547 mov edx, [edx+0x0C]
    W32(c.esp + 0x8Cu, c.edx);  // 002E354A mov [esp+0x8C], edx
    c.edx = R32(c.ecx + 0x3Cu);  // 002E3551 mov edx, [ecx+0x3C]
    c.eax = R32(c.edx + c.eax * 4);  // 002E3554 mov eax, [edx+eax*4]
    c.ecx = R32(c.ecx + 0x34u);  // 002E3557 mov ecx, [ecx+0x34]
    c.edx = c.eax;  // 002E355A mov edx, eax
    c.edx = c.edx & 0x3Fu;  // 002E355C and edx, 0x3F
    c.edx = c.edx << 4u;  // 002E355F shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E3562 add edx, ecx
    W32(c.esp + 0x88u, c.edi);  // 002E3564 mov [esp+0x88], edi
    c.edi = R32(c.edx);  // 002E356B mov edi, [edx]
    W32(c.esp + 0x70u, c.edi);  // 002E356D mov [esp+0x70], edi
    c.edi = R32(c.edx + 0x4u);  // 002E3571 mov edi, [edx+0x04]
    W32(c.esp + 0x74u, c.edi);  // 002E3574 mov [esp+0x74], edi
    c.edi = R32(c.edx + 0x8u);  // 002E3578 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E357B mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 002E357E mov [esp+0x7C], edx
    c.edx = c.eax;  // 002E3582 mov edx, eax
    c.edx = c.edx >> 6u;  // 002E3584 shr edx, 0x06
    c.edx = c.edx & 0x3Fu;  // 002E3587 and edx, 0x3F
    c.edx = c.edx << 4u;  // 002E358A shl edx, 0x04
    c.edx = c.edx + c.ecx;  // 002E358D add edx, ecx
    c.eax = c.eax >> 12u;  // 002E358F shr eax, 0x0C
    c.eax = c.eax & 0x3Fu;  // 002E3592 and eax, 0x3F
    W32(c.esp + 0x78u, c.edi);  // 002E3595 mov [esp+0x78], edi
    c.edi = R32(c.edx);  // 002E3599 mov edi, [edx]
    c.eax = c.eax << 4u;  // 002E359B shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 002E359E add eax, ecx
    c.ecx = R32(c.eax);  // 002E35A0 mov ecx, [eax]
    W32(c.esp + 0x60u, c.edi);  // 002E35A2 mov [esp+0x60], edi
    c.edi = R32(c.edx + 0x4u);  // 002E35A6 mov edi, [edx+0x04]
    W32(c.esp + 0x64u, c.edi);  // 002E35A9 mov [esp+0x64], edi
    c.edi = R32(c.edx + 0x8u);  // 002E35AD mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E35B0 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 002E35B3 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x4u);  // 002E35B7 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 002E35BA mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E35BE mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 002E35C1 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 002E35C5 mov edx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 002E35C8 mov [esp+0x58], ecx
    c.eax = c.esp + 0x80u;  // 002E35CC lea eax, [esp+0x80]
    Push(c, c.eax);  // 002E35D3 push eax
    c.ecx = c.esp + 0x54u;  // 002E35D4 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 002E35D8 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002E35D9 mov ecx, [ebp+0x0C]
    W32(c.esp + 0x64u, c.edx);  // 002E35DC mov [esp+0x64], edx
    c.edx = c.esp + 0x68u;  // 002E35E0 lea edx, [esp+0x68]
    Push(c, c.edx);  // 002E35E4 push edx
    c.eax = c.esp + 0x7Cu;  // 002E35E5 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 002E35E9 push eax
    Push(c, c.ecx);  // 002E35EA push ecx
    c.ecx = c.esp + 0x24u;  // 002E35EB lea ecx, [esp+0x24]
    c.eax = c.ecx;  // 002E35EF mov eax, ecx
    W32(c.esp + 0x7Cu, c.edi);  // 002E35F1 mov [esp+0x7C], edi
    CallAt(c, 0x002D1F30, 0x002E35FA);  // 002E35F5 call 0x002D1F30
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x23u)));  // 002E35FA mov dl, byte ptr [esp+0x23]
    SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 002E35FE or dl, al
    c.eax = R32(c.esp + 0x1948u);  // 002E3600 mov eax, [esp+0x1948]
    c.esp = c.esp + 0x14u;  // 002E3607 add esp, 0x14
    c.esi = c.esi + 1u;  // 002E360A inc esi
    ua = c.esi; ub = c.eax;
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 002E360D mov byte ptr [esp+0x0F], dl
    if (int32_t(ua) < int32_t(ub)) goto loc_002E3520;  // 002E3611 jl 0x002E3520
    LoadSS(c, 7, R32(c.ebp + 0xCu));  // 002E3617 movss xmm7, dword ptr [ebp+0x0C]
loc_002E361C:
    c.eax = R32(c.ebp + 0x8u);  // 002E361C mov eax, [ebp+0x08]
    c.edx = R32(c.eax);  // 002E361F mov edx, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 002E3621 mov ecx, [esp+0x10]
    W32(c.edx, c.ecx);  // 002E3625 mov [edx], ecx
    c.ecx = R32(c.esp + 0x14u);  // 002E3627 mov ecx, [esp+0x14]
    W32(c.edx + 0x4u, c.ecx);  // 002E362B mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002E362E mov ecx, [esp+0x18]
    W32(c.edx + 0x8u, c.ecx);  // 002E3632 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002E3635 mov ecx, [esp+0x1C]
    W32(c.edx + 0xCu, c.ecx);  // 002E3639 mov [edx+0x0C], ecx
    c.eax = R32(c.eax);  // 002E363C mov eax, [eax]
    c.ecx = R32(c.esp + 0x44u);  // 002E363E mov ecx, [esp+0x44]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002E3642 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.ecx * 4 + 0x30u);  // 002E3647 subss xmm0, [esp+ecx*4+0x30]
    c.ecx = c.ecx + 1u;  // 002E364D inc ecx
    ua = c.ecx; ub = 0x3u;
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002E3651 movss [eax+0x08], xmm0
    W32(c.esp + 0x44u, c.ecx);  // 002E3656 mov [esp+0x44], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002E31FA;  // 002E365A jl 0x002E31FA
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 002E3660 mov al, byte ptr [esp+0x0F]
    c.edi = Pop(c);  // 002E3664 pop edi
    c.esi = Pop(c);  // 002E3665 pop esi
    c.ebx = Pop(c);  // 002E3666 pop ebx
    c.esp = c.ebp;  // 002E3667 mov esp, ebp
    c.ebp = Pop(c);  // 002E3669 pop ebp
    return Ret(c);  // 002E366A ret
}

// CM_TraceThroughWorld (002E4980)
// CM_TraceThroughWorld: the checkcount bumped; a box or capsule trace (+0xfc 0) goes to 0x002e04e0; a ray trace takes
// the nearest hit of 0x002d37f0 (point and plane, surface flags and contents in the game's frame): the flags and
// contents (+0x124, +0x128) always, and when the hit's distance over the trace's length (each by rsqrtss and one
// Newton step, a zero or NaN square kept as is) is below the fraction (+0x120), the fraction from the start's and
// end's plane distances (less 0x0083ec68 at the start) and the plane (+0x110)
void CM_TraceThroughWorld(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E4980 push ebp
    c.ebp = c.esp;  // 002E4981 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E4983 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x5Cu;  // 002E4986 sub esp, 0x5C
    Push(c, c.edi);  // 002E4989 push edi
    c.edi = c.eax;  // 002E498A mov edi, eax
    c.eax = R32(0x95F6B8u);  // 002E498C mov eax, [0x0095F6B8]
    W32(c.eax + 0x60u, R32(c.eax + 0x60u) + 1u);  // 002E4991 inc [eax+0x60]
    c.eax = R32(c.edi + 0xFCu);  // 002E4994 mov eax, [edi+0xFC]
    if (c.eax == 0) goto loc_002E4BE7;  // 002E499C jz 0x002E4BE7
    c.xmm[1] = M128(c.esi);  // 002E49A2 movaps xmm1, [esi]
    c.xmm[0] = M128(c.ebx);  // 002E49A5 movaps xmm0, [ebx]
    SubPs(c.xmm[0], c.xmm[1]);  // 002E49A8 subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002E49AB mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002E49AE movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002E49B1 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002E49B4 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002E49B8 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E49BC addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E49C0 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 002E49C4 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 002E49CE movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 002E49D3 jnz 0x002E49F7
        c.eax = R32(c.esp + 0x10u);  // 002E49D5 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 002E49D9 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 002E49DD mov edx, [esp+0x18]
        W32(c.esp + 0x20u, c.eax);  // 002E49E1 mov [esp+0x20], eax
        c.eax = R32(c.esp + 0x1Cu);  // 002E49E5 mov eax, [esp+0x1C]
        W32(c.esp + 0x24u, c.ecx);  // 002E49E9 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 002E49ED mov [esp+0x28], edx
        W32(c.esp + 0x2Cu, c.eax);  // 002E49F1 mov [esp+0x2C], eax
        goto loc_002E4A35;  // 002E49F5 jmp 0x002E4A35
    }
    c.xmm[2] = M128(0x82E670u);  // 002E49F7 movaps xmm2, [0x0082E670]
    M128(c.esp + 0x30u) = c.xmm[0];  // 002E49FE movaps [esp+0x30], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002E4A03 rsqrtss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002E4A07 movss [esp+0x30], xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 002E4A0D movaps xmm1, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E4A12 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002E4A16 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002E4A19 mulss xmm3, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002E4A1D movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002E4A24 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E4A28 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E4A2C mulss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 002E4A30 movaps [esp+0x20], xmm1
loc_002E4A35:
    c.ecx = c.esp + 0xCu;  // 002E4A35 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002E4A39 push ecx
    c.edx = c.esp + 0xCu;  // 002E4A3A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002E4A3E push edx
    c.eax = c.esp + 0x48u;  // 002E4A3F lea eax, [esp+0x48]
    Push(c, c.eax);  // 002E4A43 push eax
    Push(c, c.ebx);  // 002E4A44 push ebx
    Push(c, c.esi);  // 002E4A45 push esi
    Push(c, c.edi);  // 002E4A46 push edi
    CallAt(c, 0x002D37F0, 0x002E4A4C);  // 002E4A47 call 0x002D37F0
    c.esp = c.esp + 0x18u;  // 002E4A4C add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_002E4BEC;  // 002E4A51 jz 0x002E4BEC
    c.ecx = R32(c.esp + 0x8u);  // 002E4A57 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002E4A5B mov edx, [esp+0x0C]
    c.xmm[0] = M128(c.esp + 0x40u);  // 002E4A5F movaps xmm0, [esp+0x40]
    W32(c.edi + 0x124u, c.ecx);  // 002E4A64 mov [edi+0x124], ecx
    W32(c.edi + 0x128u, c.edx);  // 002E4A6A mov [edi+0x128], edx
    c.xmm[2] = M128(c.esi);  // 002E4A70 movaps xmm2, [esi]
    c.xmm[1] = c.xmm[0];  // 002E4A73 movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[2]);  // 002E4A76 subps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[1]);  // 002E4A79 mulps xmm1, xmm1
    c.xmm[3] = c.xmm[1];  // 002E4A7C movaps xmm3, xmm1
    c.xmm[4] = c.xmm[1];  // 002E4A7F movaps xmm4, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xAAu);  // 002E4A82 shufps xmm3, xmm1, 0xAA
    ShufPs(c.xmm[4], c.xmm[1], 0x55u);  // 002E4A86 shufps xmm4, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002E4A8A addss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002E4A8E addss xmm1, xmm3
    c.xmm[3] = M128(0x82E680u);  // 002E4A92 movaps xmm3, [0x0082E680]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E4A9C movaps [esp+0x30], xmm1
    if (!((fa < fb || fa > fb))) {  // 002E4AA1 jnz 0x002E4AC5
        c.eax = R32(c.esp + 0x30u);  // 002E4AA3 mov eax, [esp+0x30]
        c.ecx = R32(c.esp + 0x34u);  // 002E4AA7 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x38u);  // 002E4AAB mov edx, [esp+0x38]
        W32(c.esp + 0x10u, c.eax);  // 002E4AAF mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x3Cu);  // 002E4AB3 mov eax, [esp+0x3C]
        W32(c.esp + 0x14u, c.ecx);  // 002E4AB7 mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 002E4ABB mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 002E4ABF mov [esp+0x1C], eax
        goto loc_002E4B03;  // 002E4AC3 jmp 0x002E4B03
    }
    c.xmm[4] = M128(0x82E670u);  // 002E4AC5 movaps xmm4, [0x0082E670]
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E4ACC movaps [esp+0x30], xmm1
    { float a = c.xmm[3].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 002E4AD1 rsqrtss xmm3, xmm1
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 002E4AD5 movss [esp+0x30], xmm3
    c.xmm[3] = M128(c.esp + 0x30u);  // 002E4ADB movaps xmm3, [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002E4AE0 mulss xmm1, xmm3
    c.xmm[5] = c.xmm[1];  // 002E4AE4 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002E4AE7 mulss xmm5, xmm3
    c.xmm[3] = M128(0x82E660u);  // 002E4AEB movaps xmm3, [0x0082E660]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 002E4AF2 subss xmm3, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002E4AF6 mulss xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E4AFA mulss xmm3, xmm4
    M128(c.esp + 0x10u) = c.xmm[3];  // 002E4AFE movaps [esp+0x10], xmm3
loc_002E4B03:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002E4B03 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x20u);  // 002E4B09 divss xmm1, [esp+0x20]
    LoadSS(c, 3, R32(c.edi + 0x120u));  // 002E4B0F movss xmm3, dword ptr [edi+0x120]
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_002E4BEC;  // 002E4B1A jbe 0x002E4BEC
    c.xmm[3] = M128(c.esp + 0x50u);  // 002E4B20 movaps xmm3, [esp+0x50]
    MulPs(c.xmm[0], c.xmm[3]);  // 002E4B25 mulps xmm0, xmm3
    c.xmm[1] = c.xmm[0];  // 002E4B28 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002E4B2B shufps xmm1, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002E4B2F movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002E4B32 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E4B36 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E4B3A addss xmm0, xmm1
    c.xmm[1] = M128(0x82E620u);  // 002E4B3E movaps xmm1, [0x0082E620]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 002E4B45 xorps xmm1, xmm0
    c.ecx = R32(c.esp + 0x50u);  // 002E4B48 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 002E4B4C mov edx, [esp+0x54]
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E4B50 movaps [esp+0x30], xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 002E4B55 mulps xmm2, xmm3
    c.eax = R32(c.esp + 0x58u);  // 002E4B58 mov eax, [esp+0x58]
    c.xmm[0] = c.xmm[2];  // 002E4B5C movaps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002E4B5F movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002E4B62 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002E4B66 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E4B6A addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E4B6E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002E4B72 movss xmm1, dword ptr [esp+0x30]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E4B78 shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E4B7C addss xmm0, xmm1
    M128(c.esp + 0x30u) = c.xmm[0];  // 002E4B80 movaps [esp+0x30], xmm0
    c.xmm[0] = M128(c.ebx);  // 002E4B85 movaps xmm0, [ebx]
    MulPs(c.xmm[0], c.xmm[3]);  // 002E4B88 mulps xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 002E4B8B movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002E4B8E movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002E4B91 shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002E4B95 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E4B99 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E4B9D addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E4BA1 addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 002E4BA5 movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002E4BAA movss xmm0, dword ptr [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 002E4BB0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EC68u);  // 002E4BB3 subss xmm1, [0x0083EC68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002E4BBB subss xmm0, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002E4BC1 divss xmm1, xmm0
    W32(c.edi + 0x120u, c.xmm[1].u[0]);  // 002E4BC5 movss [edi+0x120], xmm1
    c.edi = c.edi + 0x110u;  // 002E4BCD add edi, 0x110
    W32(c.edi, c.ecx);  // 002E4BD3 mov [edi], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 002E4BD5 mov ecx, [esp+0x5C]
    W32(c.edi + 0x4u, c.edx);  // 002E4BD9 mov [edi+0x04], edx
    W32(c.edi + 0x8u, c.eax);  // 002E4BDC mov [edi+0x08], eax
    W32(c.edi + 0xCu, c.ecx);  // 002E4BDF mov [edi+0x0C], ecx
    c.edi = Pop(c);  // 002E4BE2 pop edi
    c.esp = c.ebp;  // 002E4BE3 mov esp, ebp
    c.ebp = Pop(c);  // 002E4BE5 pop ebp
    return Ret(c);  // 002E4BE6 ret
loc_002E4BE7:
    CallAt(c, 0x002E04E0, 0x002E4BEC);  // 002E4BE7 call 0x002E04E0
loc_002E4BEC:
    c.edi = Pop(c);  // 002E4BEC pop edi
    c.esp = c.ebp;  // 002E4BED mov esp, ebp
    c.ebp = Pop(c);  // 002E4BEF pop ebp
    return Ret(c);  // 002E4BF0 ret
}

// CM_SightTrace (002E4C00)
// CM_SightTrace: whether a box or capsule moving from start (ecx) to end (eax) is blocked, in a model or the world. The
// checkcount (clip map +0x60) bumped; a sight trace's work (0x170 bytes, zeroed) built in the game's own aligned frame:
// the box centered (offset (mins + maxs) * 0x0083eb24 added to start and end, taken from mins and maxs), the delta
// (+0xe0) and its squared length (+0xf0), the mask (+0xf8), the fraction 1 (+0x120); the capsule block (+0x140, 0x30
// bytes) copied from the caller's, or made from the flag: radius (+0x164) the smaller of max x and max z (max x unless
// it is larger), the half height (+0x168) max z, the axis offset {0, 0, max z - radius}. The bounds (+0x20, +0x30)
// around both ends widened by the box, or for a capsule by |offset| + radius (kept at +0x150); the box's eight corners
// (+0x60, 16 bytes apart); a ray (+0xfc) when max y + max x + max z equals 0x0083eafc. A model: the temporary box (+0x48
// 0x1fe) outside the mask answers 0, else its capsule (0x002da1d0) or box (0x002d3e10) sight test; another model its
// brushes (0x002d41f0). The world: the checkcount bumped again, the ray walk (0x2d2f90) or the capsule walk (0x2e1740),
// 1 when blocked, else 0
void CM_SightTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E4C00 push ebp
    c.ebp = c.esp;  // 002E4C01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E4C03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x194u;  // 002E4C06 sub esp, 0x194
    Push(c, c.ebx);  // 002E4C0C push ebx
    c.ebx = R32(0x95F6B8u);  // 002E4C0D mov ebx, [0x0095F6B8]
    Push(c, c.esi);  // 002E4C13 push esi
    Push(c, c.edi);  // 002E4C14 push edi
    c.edi = c.eax;  // 002E4C15 mov edi, eax
    c.eax = 0u;  // 002E4C17 xor eax, eax
    W32(c.esp + 0x160u, c.eax);  // 002E4C19 mov [esp+0x160], eax
    W32(c.esp + 0x164u, c.eax);  // 002E4C20 mov [esp+0x164], eax
    c.esi = c.ecx;  // 002E4C27 mov esi, ecx
    c.ecx = R32(c.ebx + 0x60u);  // 002E4C29 mov ecx, [ebx+0x60]
    Push(c, 0x170u);  // 002E4C2C push 0x170
    Push(c, c.eax);  // 002E4C31 push eax
    c.eax = c.esp + 0x38u;  // 002E4C32 lea eax, [esp+0x38]
    c.ecx = c.ecx + 1u;  // 002E4C36 inc ecx
    Push(c, c.eax);  // 002E4C37 push eax
    W32(c.ebx + 0x60u, c.ecx);  // 002E4C38 mov [ebx+0x60], ecx
    CallAt(c, 0x002971A0, 0x002E4C40);  // 002E4C3B call 0x002971A0
    c.eax = R32(c.ebp + 0xCu);  // 002E4C40 mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x14u);  // 002E4C43 mov ecx, [ebp+0x14]
    c.xmm[6] = M128(c.eax);  // 002E4C46 movaps xmm6, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 002E4C49 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x134u, c.ecx);  // 002E4C51 mov [esp+0x134], ecx
    LoadSS(c, 1, R32(0x83EB24u));  // 002E4C58 movss xmm1, dword ptr [0x0083EB24]
    c.edx = c.eax;  // 002E4C60 mov edx, eax
    c.ecx = R32(c.edx);  // 002E4C62 mov ecx, [edx]
    c.eax = R32(c.esi);  // 002E4C64 mov eax, [esi]
    W32(c.esp + 0x2Cu, c.ecx);  // 002E4C66 mov [esp+0x2C], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E4C6A mov ecx, [edx+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 002E4C6D mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E4C71 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E4C74 mov edx, [edx+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 002E4C77 mov [esp+0x34], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002E4C7B mov ecx, [ebp+0x08]
    W32(c.esp + 0x38u, c.edx);  // 002E4C7E mov [esp+0x38], edx
    c.edx = R32(c.ecx);  // 002E4C82 mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.edx);  // 002E4C84 mov [esp+0x1C], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E4C88 mov edx, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 002E4C8B mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E4C8F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E4C92 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x24u, c.edx);  // 002E4C95 mov [esp+0x24], edx
    c.edx = R32(c.ebp + 0x8u);  // 002E4C99 mov edx, [ebp+0x08]
    c.xmm[5] = M128(c.edx);  // 002E4C9C movaps xmm5, [edx]
    c.edx = R32(c.esi + 0x8u);  // 002E4C9F mov edx, [esi+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 002E4CA2 mov [esp+0x28], ecx
    c.xmm[2] = M128(c.esp + 0x1Cu);  // 002E4CA6 movaps xmm2, [esp+0x1C]
    c.ecx = R32(c.esi + 0x4u);  // 002E4CAB mov ecx, [esi+0x04]
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 002E4CAE movss [esp+0x15C], xmm0
    c.xmm[0] = M128(c.esp + 0x2Cu);  // 002E4CB7 movaps xmm0, [esp+0x2C]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E4CBC addps xmm2, xmm0
    W32(c.esp + 0x1Cu, c.eax);  // 002E4CBF mov [esp+0x1C], eax
    c.eax = R32(c.esi + 0xCu);  // 002E4CC3 mov eax, [esi+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 002E4CC6 mov [esp+0x20], ecx
    c.ecx = R32(c.edi);  // 002E4CCA mov ecx, [edi]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E4CCC shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[2];  // 002E4CD0 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E4CD3 mulps xmm0, xmm1
    W32(c.esp + 0x24u, c.edx);  // 002E4CD6 mov [esp+0x24], edx
    c.edx = R32(c.edi + 0x4u);  // 002E4CDA mov edx, [edi+0x04]
    W32(c.esp + 0x28u, c.eax);  // 002E4CDD mov [esp+0x28], eax
    c.xmm[1] = M128(c.esp + 0x1Cu);  // 002E4CE1 movaps xmm1, [esp+0x1C]
    c.eax = R32(c.edi + 0x8u);  // 002E4CE6 mov eax, [edi+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 002E4CE9 mov [esp+0x1C], ecx
    c.ecx = R32(c.edi + 0xCu);  // 002E4CED mov ecx, [edi+0x0C]
    SubPs(c.xmm[5], c.xmm[0]);  // 002E4CF0 subps xmm5, xmm0
    SubPs(c.xmm[6], c.xmm[0]);  // 002E4CF3 subps xmm6, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 002E4CF6 addps xmm1, xmm0
    W32(c.esp + 0x20u, c.edx);  // 002E4CF9 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 002E4CFD mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 002E4D01 mov [esp+0x28], ecx
    c.xmm[2] = M128(c.esp + 0x1Cu);  // 002E4D05 movaps xmm2, [esp+0x1C]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E4D0A addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002E4D0D movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 002E4D10 subps xmm0, xmm1
    M128(c.esp + 0x11Cu) = c.xmm[0];  // 002E4D13 movaps [esp+0x11C], xmm0
    c.esp = c.esp + 0xCu;  // 002E4D1B add esp, 0x0C
    M128(c.esp + 0x70u) = c.xmm[5];  // 002E4D1E movaps [esp+0x70], xmm5
    M128(c.esp + 0x80u) = c.xmm[6];  // 002E4D23 movaps [esp+0x80], xmm6
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E4D2B movaps [esp+0x30], xmm1
    M128(c.esp + 0x40u) = c.xmm[2];  // 002E4D30 movaps [esp+0x40], xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 002E4D35 mulps xmm0, xmm0
    c.esi = R32(c.ebp + 0x1Cu);  // 002E4D38 mov esi, [ebp+0x1C]
    ua = c.esi;
    c.xmm[3] = c.xmm[0];  // 002E4D3D movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 002E4D40 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002E4D43 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002E4D47 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E4D4B addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E4D4F addss xmm0, xmm3
    M128(c.esp + 0x10u) = c.xmm[0];  // 002E4D53 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E4D58 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 002E4D5E movss [esp+0x120], xmm0
    if (ua != 0) {  // 002E4D67 jz 0x002E4DB2
        c.ecx = 0xCu;  // 002E4D69 mov ecx, 0x0C
        c.edi = c.esp + 0x170u;  // 002E4D6E lea edi, [esp+0x170]
        x86_rep_movs(c, kernel::g_base, 4);  // 002E4D75 rep movsd
        LoadSS(c, 7, R32(c.esp + 0x194u));  // 002E4D77 movss xmm7, dword ptr [esp+0x194]
        LoadSS(c, 3, R32(c.esp + 0x88u));  // 002E4D80 movss xmm3, dword ptr [esp+0x88]
        LoadSS(c, 4, R32(c.esp + 0x80u));  // 002E4D89 movss xmm4, dword ptr [esp+0x80]
        c.xmm[5] = M128(c.esp + 0x70u);  // 002E4D92 movaps xmm5, [esp+0x70]
        c.xmm[6] = M128(c.esp + 0x80u);  // 002E4D97 movaps xmm6, [esp+0x80]
        c.xmm[2] = M128(c.esp + 0x40u);  // 002E4D9F movaps xmm2, [esp+0x40]
        c.xmm[1] = M128(c.esp + 0x30u);  // 002E4DA4 movaps xmm1, [esp+0x30]
        c.ecx = R32(c.esp + 0x190u);  // 002E4DA9 mov ecx, [esp+0x190]
        goto loc_002E4E10;  // 002E4DB0 jmp 0x002E4E10
    }
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 002E4DB2 movss xmm3, dword ptr [esp+0x88]
    c.ecx = R32(c.ebp + 0x18u);  // 002E4DBB mov ecx, [ebp+0x18]
    LoadSS(c, 4, R32(c.esp + 0x80u));  // 002E4DBE movss xmm4, dword ptr [esp+0x80]
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x190u, c.ecx);  // 002E4DCA mov [esp+0x190], ecx
    c.xmm[7] = c.xmm[3];  // 002E4DD1 movaps xmm7, xmm3
    if (!(fa > fb)) {  // 002E4DD4 jnbe 0x002E4DD9
        c.xmm[7] = c.xmm[4];  // 002E4DD6 movaps xmm7, xmm4
    }
    c.xmm[0] = X86Xmm{};  // 002E4DD9 xorps xmm0, xmm0
    W32(c.esp + 0x170u, c.xmm[0].u[0]);  // 002E4DDC movss [esp+0x170], xmm0
    W32(c.esp + 0x174u, c.xmm[0].u[0]);  // 002E4DE5 movss [esp+0x174], xmm0
    c.xmm[0] = c.xmm[3];  // 002E4DEE movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002E4DF1 subss xmm0, xmm7
    W32(c.esp + 0x194u, c.xmm[7].u[0]);  // 002E4DF5 movss [esp+0x194], xmm7
    W32(c.esp + 0x198u, c.xmm[3].u[0]);  // 002E4DFE movss [esp+0x198], xmm3
    W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 002E4E07 movss [esp+0x178], xmm0
loc_002E4E10:
    ua = c.ecx;
    c.xmm[0] = c.xmm[1];  // 002E4E12 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E4E15 minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E4E18 maxps xmm1, xmm2
    if (ua != 0) {  // 002E4E1B jz 0x002E4E4D
        c.xmm[2] = M128(c.esp + 0x170u);  // 002E4E1D movaps xmm2, [esp+0x170]
        c.xmm[6] = M128(0x82E0B0u);  // 002E4E25 movaps xmm6, [0x0082E0B0]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = ~a & b; } }  // 002E4E2C andnps xmm6, xmm2
        c.xmm[5].u[0] = c.xmm[7].u[0];  // 002E4E2F movss xmm5, xmm7
        ShufPs(c.xmm[5], c.xmm[5], 0x00u);  // 002E4E33 shufps xmm5, xmm5, 0x00
        c.xmm[2] = c.xmm[6];  // 002E4E37 movaps xmm2, xmm6
        AddPs(c.xmm[2], c.xmm[5]);  // 002E4E3A addps xmm2, xmm5
        M128(c.esp + 0x180u) = c.xmm[2];  // 002E4E3D movaps [esp+0x180], xmm2
        SubPs(c.xmm[0], c.xmm[2]);  // 002E4E45 subps xmm0, xmm2
        AddPs(c.xmm[1], c.xmm[2]);  // 002E4E48 addps xmm1, xmm2
        goto loc_002E4E53;  // 002E4E4B jmp 0x002E4E53
    }
    AddPs(c.xmm[0], c.xmm[5]);  // 002E4E4D addps xmm0, xmm5
    AddPs(c.xmm[1], c.xmm[6]);  // 002E4E50 addps xmm1, xmm6
loc_002E4E53:
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 002E4E53 movss xmm2, dword ptr [esp+0x74]
    LoadSS(c, 5, R32(c.esp + 0x78u));  // 002E4E59 movss xmm5, dword ptr [esp+0x78]
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E4E5F movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 002E4E64 movss xmm0, dword ptr [esp+0x84]
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 002E4E6D movss [esp+0xB4], xmm0
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 002E4E76 movss [esp+0xC4], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 002E4E7F movss [esp+0xF4], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 002E4E88 movss [esp+0x104], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E4E91 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E4E95 addss xmm0, xmm3
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E4EA0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x60u) = c.xmm[1];  // 002E4EA4 movaps [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 002E4EA9 movss xmm1, dword ptr [esp+0x70]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 002E4EAF movss [esp+0x90], xmm1
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 002E4EB8 movss [esp+0x94], xmm2
    W32(c.esp + 0x98u, c.xmm[5].u[0]);  // 002E4EC1 movss [esp+0x98], xmm5
    W32(c.esp + 0xA0u, c.xmm[4].u[0]);  // 002E4ECA movss [esp+0xA0], xmm4
    W32(c.esp + 0xA4u, c.xmm[2].u[0]);  // 002E4ED3 movss [esp+0xA4], xmm2
    W32(c.esp + 0xA8u, c.xmm[5].u[0]);  // 002E4EDC movss [esp+0xA8], xmm5
    W32(c.esp + 0xB0u, c.xmm[1].u[0]);  // 002E4EE5 movss [esp+0xB0], xmm1
    W32(c.esp + 0xB8u, c.xmm[5].u[0]);  // 002E4EEE movss [esp+0xB8], xmm5
    W32(c.esp + 0xC0u, c.xmm[4].u[0]);  // 002E4EF7 movss [esp+0xC0], xmm4
    W32(c.esp + 0xC8u, c.xmm[5].u[0]);  // 002E4F00 movss [esp+0xC8], xmm5
    W32(c.esp + 0xD0u, c.xmm[1].u[0]);  // 002E4F09 movss [esp+0xD0], xmm1
    W32(c.esp + 0xD4u, c.xmm[2].u[0]);  // 002E4F12 movss [esp+0xD4], xmm2
    W32(c.esp + 0xD8u, c.xmm[3].u[0]);  // 002E4F1B movss [esp+0xD8], xmm3
    W32(c.esp + 0xE0u, c.xmm[4].u[0]);  // 002E4F24 movss [esp+0xE0], xmm4
    W32(c.esp + 0xE4u, c.xmm[2].u[0]);  // 002E4F2D movss [esp+0xE4], xmm2
    W32(c.esp + 0xE8u, c.xmm[3].u[0]);  // 002E4F36 movss [esp+0xE8], xmm3
    W32(c.esp + 0xF0u, c.xmm[1].u[0]);  // 002E4F3F movss [esp+0xF0], xmm1
    W32(c.esp + 0xF8u, c.xmm[3].u[0]);  // 002E4F48 movss [esp+0xF8], xmm3
    W32(c.esp + 0x100u, c.xmm[4].u[0]);  // 002E4F51 movss [esp+0x100], xmm4
    W32(c.esp + 0x108u, c.xmm[3].u[0]);  // 002E4F5A movss [esp+0x108], xmm3
    W32(c.esp + 0x12Cu, 0x1u);  // 002E4F63 mov dword ptr [esp+0x12C], 0x01
    if (EvenParity(ua & ub)) {  // 002E4F6E jnp 0x002E4F7B
        W32(c.esp + 0x12Cu, 0x0u);  // 002E4F70 mov dword ptr [esp+0x12C], 0x00
    }
    c.esi = R32(c.ebp + 0x10u);  // 002E4F7B mov esi, [ebp+0x10]
    if (c.esi != 0) {  // 002E4F80 jz 0x002E4FDD
        if (R32(c.esi + 0x48u) == 0x1FEu) {  // 002E4F89 jnz 0x002E4FC9
            c.edx = R32(0x95F504u);  // 002E4F8B mov edx, [0x0095F504]
            c.eax = R32(c.edx + 0x4u);  // 002E4F91 mov eax, [edx+0x04]
            c.edx = R32(c.ebp + 0x14u);  // 002E4F94 mov edx, [ebp+0x14]
            if ((R32(c.eax + 0x8u) & c.edx) != 0) {  // 002E4F9A jz 0x002E4FC0
                if (c.ecx != 0) {  // 002E4F9E jz 0x002E4FB0
                    c.eax = c.esp + 0x30u;  // 002E4FA0 lea eax, [esp+0x30]
                    CallAt(c, 0x002DA1D0, 0x002E4FA9);  // 002E4FA4 call 0x002DA1D0
                    c.edi = Pop(c);  // 002E4FA9 pop edi
                    c.esi = Pop(c);  // 002E4FAA pop esi
                    c.ebx = Pop(c);  // 002E4FAB pop ebx
                    c.esp = c.ebp;  // 002E4FAC mov esp, ebp
                    c.ebp = Pop(c);  // 002E4FAE pop ebp
                    return Ret(c);  // 002E4FAF ret
                }
                c.esi = c.esp + 0x30u;  // 002E4FB0 lea esi, [esp+0x30]
                CallAt(c, 0x002D3E10, 0x002E4FB9);  // 002E4FB4 call 0x002D3E10
                c.edi = Pop(c);  // 002E4FB9 pop edi
                c.esi = Pop(c);  // 002E4FBA pop esi
                c.ebx = Pop(c);  // 002E4FBB pop ebx
                c.esp = c.ebp;  // 002E4FBC mov esp, ebp
                c.ebp = Pop(c);  // 002E4FBE pop ebp
                return Ret(c);  // 002E4FBF ret
            }
            c.eax = 0u;  // 002E4FC0 xor eax, eax
            c.edi = Pop(c);  // 002E4FC2 pop edi
            c.esi = Pop(c);  // 002E4FC3 pop esi
            c.ebx = Pop(c);  // 002E4FC4 pop ebx
            c.esp = c.ebp;  // 002E4FC5 mov esp, ebp
            c.ebp = Pop(c);  // 002E4FC7 pop ebp
            return Ret(c);  // 002E4FC8 ret
        }
        c.eax = c.esp + 0x30u;  // 002E4FC9 lea eax, [esp+0x30]
        Push(c, c.eax);  // 002E4FCD push eax
        CallAt(c, 0x002D41F0, 0x002E4FD3);  // 002E4FCE call 0x002D41F0
        c.esp = c.esp + 0x4u;  // 002E4FD3 add esp, 0x04
        c.edi = Pop(c);  // 002E4FD6 pop edi
        c.esi = Pop(c);  // 002E4FD7 pop esi
        c.ebx = Pop(c);  // 002E4FD8 pop ebx
        c.esp = c.ebp;  // 002E4FD9 mov esp, ebp
        c.ebp = Pop(c);  // 002E4FDB pop ebp
        return Ret(c);  // 002E4FDC ret
    }
    c.ecx = R32(c.ebx + 0x60u);  // 002E4FDD mov ecx, [ebx+0x60]
    c.esi = 0u;  // 002E4FE0 xor esi, esi
    c.ecx = c.ecx + 1u;  // 002E4FE2 inc ecx
    W32(c.ebx + 0x60u, c.ecx);  // 002E4FE3 mov [ebx+0x60], ecx
    c.eax = R32(c.esp + 0x12Cu);  // 002E4FE6 mov eax, [esp+0x12C]
    if (c.eax != 0) {  // 002E4FEF jz 0x002E5008
        c.ecx = c.esp + 0x40u;  // 002E4FF1 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 002E4FF5 push ecx
        c.edx = c.esp + 0x34u;  // 002E4FF6 lea edx, [esp+0x34]
        Push(c, c.edx);  // 002E4FFA push edx
        c.eax = c.edx;  // 002E4FFB mov eax, edx
        Push(c, c.eax);  // 002E4FFD push eax
        CallAt(c, 0x002D2F90, 0x002E5003);  // 002E4FFE call 0x002D2F90
        c.esp = c.esp + 0xCu;  // 002E5003 add esp, 0x0C
        goto loc_002E5011;  // 002E5006 jmp 0x002E5011
    }
    c.edi = c.esp + 0x30u;  // 002E5008 lea edi, [esp+0x30]
    CallAt(c, 0x002E1740, 0x002E5011);  // 002E500C call 0x002E1740
loc_002E5011:
    ua = (c.eax & 0xFF);
    c.eax = 0x1u;  // 002E5013 mov eax, 0x01
    if (ua == 0) {  // 002E5018 jnz 0x002E501C
        c.eax = c.esi;  // 002E501A mov eax, esi
    }
    c.edi = Pop(c);  // 002E501C pop edi
    c.esi = Pop(c);  // 002E501D pop esi
    c.ebx = Pop(c);  // 002E501E pop ebx
    c.esp = c.ebp;  // 002E501F mov esp, ebp
    c.ebp = Pop(c);  // 002E5021 pop ebp
    return Ret(c);  // 002E5022 ret
}

// CM_BoxTrace (002E5030)
// CM_BoxTrace: a box or capsule moved from start to end through a model or the world, into results (0x40 bytes: the
// end position, then the trace's plane, fraction and flags). Without a capsule block the fraction (+0x20) starts at
// 1, else the caller's stays. The checkcount (clip map +0x60) bumped; the trace work (0x170 bytes, zeroed) built in
// the game's own aligned frame as CM_SightTrace's (the fraction +0x120 from the results; the capsule block copied or
// made from the flag; the bounds widened by the box, or for a capsule by |offset| + radius; the box's eight corners).
// Start equal to end in x, y and z is a position test: the temporary box (+0x48 0x1fe) in the mask by its capsule
// (0x002cb5a0) or box (0x002d4250) test, another model's brushes (0x002cb560), the world's trees (0x002da9d0). Else a
// ray (+0xfc) when max y + max z + max x equals 0x0083eafc, the capsule's extents kept at +0x150, then the temporary
// box's capsule (0x002dab20) or box (0x002d4360) trace, a model's brushes (0x002d4f10) or the world (0x002e4980). The
// end position start + delta * fraction (+0x100) and the trace's 0x40 bytes copied out. eax: the start's third word
void CM_BoxTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E5030 push ebp
    c.ebp = c.esp;  // 002E5031 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E5033 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x194u;  // 002E5036 sub esp, 0x194
    Push(c, c.ebx);  // 002E503C push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 002E503D mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 002E5040 push esi
    Push(c, c.edi);  // 002E5041 push edi
    c.edi = c.ecx;  // 002E5042 mov edi, ecx
    c.esi = c.eax;  // 002E5044 mov esi, eax
    c.ecx = 0u;  // 002E5046 xor ecx, ecx
    if (c.esi == c.ecx) {  // 002E504A jnz 0x002E505C
        c.eax = R32(c.ebp + 0x8u);  // 002E504C mov eax, [ebp+0x08]
        LoadSS(c, 0, R32(0x83EB20u));  // 002E504F movss xmm0, dword ptr [0x0083EB20]
        W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 002E5057 movss [eax+0x20], xmm0
    }
    c.eax = R32(0x95F6B8u);  // 002E505C mov eax, [0x0095F6B8]
    W32(c.esp + 0x160u, c.ecx);  // 002E5061 mov [esp+0x160], ecx
    W32(c.esp + 0x164u, c.ecx);  // 002E5068 mov [esp+0x164], ecx
    c.edx = R32(c.eax + 0x60u);  // 002E506F mov edx, [eax+0x60]
    Push(c, 0x170u);  // 002E5072 push 0x170
    Push(c, c.ecx);  // 002E5077 push ecx
    c.ecx = c.esp + 0x38u;  // 002E5078 lea ecx, [esp+0x38]
    c.edx = c.edx + 1u;  // 002E507C inc edx
    Push(c, c.ecx);  // 002E507D push ecx
    W32(c.eax + 0x60u, c.edx);  // 002E507E mov [eax+0x60], edx
    CallAt(c, 0x002971A0, 0x002E5086);  // 002E5081 call 0x002971A0
    c.edx = R32(c.ebp + 0x8u);  // 002E5086 mov edx, [ebp+0x08]
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 002E5089 movss xmm0, dword ptr [edx+0x20]
    c.eax = R32(c.ebp + 0x1Cu);  // 002E508E mov eax, [ebp+0x1C]
    c.xmm[5] = M128(c.ebx);  // 002E5091 movaps xmm5, [ebx]
    W32(c.esp + 0x134u, c.eax);  // 002E5094 mov [esp+0x134], eax
    LoadSS(c, 1, R32(0x83EB24u));  // 002E509B movss xmm1, dword ptr [0x0083EB24]
    c.ecx = c.edi;  // 002E50A3 mov ecx, edi
    c.edx = R32(c.ecx);  // 002E50A5 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E50A7 mov eax, [ecx+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 002E50AA mov [esp+0x2C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E50AE mov edx, [ecx+0x08]
    W32(c.esp + 0x30u, c.eax);  // 002E50B1 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E50B5 mov eax, [ecx+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 002E50B8 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 002E50BC mov [esp+0x38], eax
    c.ecx = c.ebx;  // 002E50C0 mov ecx, ebx
    c.edx = R32(c.ecx);  // 002E50C2 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E50C4 mov eax, [ecx+0x04]
    c.ebx = R32(c.ebp + 0xCu);  // 002E50C7 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 002E50CA mov [esp+0x1C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E50CE mov edx, [ecx+0x08]
    W32(c.esp + 0x20u, c.eax);  // 002E50D1 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E50D5 mov eax, [ecx+0x0C]
    c.xmm[6] = M128(c.edi);  // 002E50D8 movaps xmm6, [edi]
    W32(c.esp + 0x24u, c.edx);  // 002E50DB mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 002E50DF mov [esp+0x28], eax
    c.xmm[2] = M128(c.esp + 0x1Cu);  // 002E50E3 movaps xmm2, [esp+0x1C]
    c.ecx = c.ebx;  // 002E50E8 mov ecx, ebx
    c.edx = R32(c.ecx);  // 002E50EA mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 002E50EC mov eax, [ecx+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 002E50EF mov [esp+0x1C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E50F3 mov edx, [ecx+0x08]
    W32(c.esp + 0x20u, c.eax);  // 002E50F6 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0xCu);  // 002E50FA mov eax, [ecx+0x0C]
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 002E50FD movss [esp+0x15C], xmm0
    c.xmm[0] = M128(c.esp + 0x2Cu);  // 002E5106 movaps xmm0, [esp+0x2C]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E510B addps xmm2, xmm0
    W32(c.esp + 0x24u, c.edx);  // 002E510E mov [esp+0x24], edx
    c.edx = R32(c.ebp + 0x10u);  // 002E5112 mov edx, [ebp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 002E5115 mov [esp+0x28], eax
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E5119 shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[2];  // 002E511D movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E5120 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x1Cu);  // 002E5123 movaps xmm1, [esp+0x1C]
    c.ecx = c.edx;  // 002E5128 mov ecx, edx
    c.eax = R32(c.ecx);  // 002E512A mov eax, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 002E512C mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 002E5130 mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 002E5133 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x8u);  // 002E5137 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E513A mov ecx, [ecx+0x0C]
    SubPs(c.xmm[5], c.xmm[0]);  // 002E513D subps xmm5, xmm0
    SubPs(c.xmm[6], c.xmm[0]);  // 002E5140 subps xmm6, xmm0
    AddPs(c.xmm[1], c.xmm[0]);  // 002E5143 addps xmm1, xmm0
    W32(c.esp + 0x24u, c.eax);  // 002E5146 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 002E514A mov [esp+0x28], ecx
    c.xmm[2] = M128(c.esp + 0x1Cu);  // 002E514E movaps xmm2, [esp+0x1C]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E5153 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002E5156 movaps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 002E5159 subps xmm0, xmm1
    M128(c.esp + 0x11Cu) = c.xmm[0];  // 002E515C movaps [esp+0x11C], xmm0
    MulPs(c.xmm[0], c.xmm[0]);  // 002E5164 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 002E5167 movaps xmm3, xmm0
    c.esp = c.esp + 0xCu;  // 002E516A add esp, 0x0C
    M128(c.esp + 0x70u) = c.xmm[5];  // 002E516D movaps [esp+0x70], xmm5
    M128(c.esp + 0x80u) = c.xmm[6];  // 002E5172 movaps [esp+0x80], xmm6
    M128(c.esp + 0x30u) = c.xmm[1];  // 002E517A movaps [esp+0x30], xmm1
    M128(c.esp + 0x40u) = c.xmm[2];  // 002E517F movaps [esp+0x40], xmm2
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 002E5184 shufps xmm3, xmm0, 0xAA
    c.xmm[4] = c.xmm[0];  // 002E5188 movaps xmm4, xmm0
    ua = c.esi;
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 002E518D shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E5191 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E5195 addss xmm0, xmm3
    M128(c.esp + 0x10u) = c.xmm[0];  // 002E5199 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E519E movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 002E51A4 movss [esp+0x120], xmm0
    c.xmm[0] = X86Xmm{};  // 002E51AD xorps xmm0, xmm0
    if (ua != 0) {  // 002E51B0 jz 0x002E51F2
        c.ecx = 0xCu;  // 002E51B2 mov ecx, 0x0C
        c.edi = c.esp + 0x170u;  // 002E51B7 lea edi, [esp+0x170]
        x86_rep_movs(c, kernel::g_base, 4);  // 002E51BE rep movsd
        LoadSS(c, 4, R32(c.esp + 0x194u));  // 002E51C0 movss xmm4, dword ptr [esp+0x194]
        LoadSS(c, 3, R32(c.esp + 0x88u));  // 002E51C9 movss xmm3, dword ptr [esp+0x88]
        c.xmm[5] = M128(c.esp + 0x70u);  // 002E51D2 movaps xmm5, [esp+0x70]
        c.xmm[6] = M128(c.esp + 0x80u);  // 002E51D7 movaps xmm6, [esp+0x80]
        c.xmm[2] = M128(c.esp + 0x40u);  // 002E51DF movaps xmm2, [esp+0x40]
        c.xmm[1] = M128(c.esp + 0x30u);  // 002E51E4 movaps xmm1, [esp+0x30]
        c.ecx = R32(c.esp + 0x190u);  // 002E51E9 mov ecx, [esp+0x190]
        goto loc_002E524A;  // 002E51F0 jmp 0x002E524A
    }
    c.ecx = R32(c.ebp + 0x20u);  // 002E51F2 mov ecx, [ebp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x80u));  // 002E51F5 movss xmm4, dword ptr [esp+0x80]
    LoadSS(c, 3, R32(c.esp + 0x88u));  // 002E51FE movss xmm3, dword ptr [esp+0x88]
    fa = c.xmm[4].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0x190u, c.ecx);  // 002E520A mov [esp+0x190], ecx
    if (fa > fb) {  // 002E5211 jbe 0x002E5216
        c.xmm[4] = c.xmm[3];  // 002E5213 movaps xmm4, xmm3
    }
    W32(c.esp + 0x170u, c.xmm[0].u[0]);  // 002E5216 movss [esp+0x170], xmm0
    W32(c.esp + 0x174u, c.xmm[0].u[0]);  // 002E521F movss [esp+0x174], xmm0
    c.xmm[0] = c.xmm[3];  // 002E5228 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002E522B subss xmm0, xmm4
    W32(c.esp + 0x194u, c.xmm[4].u[0]);  // 002E522F movss [esp+0x194], xmm4
    W32(c.esp + 0x198u, c.xmm[3].u[0]);  // 002E5238 movss [esp+0x198], xmm3
    W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 002E5241 movss [esp+0x178], xmm0
loc_002E524A:
    ua = c.ecx;
    c.xmm[7] = M128(0x82E0B0u);  // 002E524C movaps xmm7, [0x0082E0B0]
    c.xmm[0] = c.xmm[1];  // 002E5253 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E5256 minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E5259 maxps xmm1, xmm2
    c.xmm[2].u[0] = c.xmm[4].u[0];  // 002E525C movss xmm2, xmm4
    c.xmm[4] = M128(c.esp + 0x170u);  // 002E5260 movaps xmm4, [esp+0x170]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[7].u[i], b = v.u[i]; c.xmm[7].u[i] = ~a & b; } }  // 002E5268 andnps xmm7, xmm4
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 002E526B shufps xmm2, xmm2, 0x00
    c.xmm[4] = c.xmm[7];  // 002E526F movaps xmm4, xmm7
    AddPs(c.xmm[4], c.xmm[2]);  // 002E5272 addps xmm4, xmm2
    M128(c.esp + 0x10u) = c.xmm[4];  // 002E5275 movaps [esp+0x10], xmm4
    if (ua != 0) {  // 002E527A jz 0x002E5284
        SubPs(c.xmm[0], c.xmm[4]);  // 002E527C subps xmm0, xmm4
        AddPs(c.xmm[1], c.xmm[4]);  // 002E527F addps xmm1, xmm4
        goto loc_002E528A;  // 002E5282 jmp 0x002E528A
    }
    AddPs(c.xmm[0], c.xmm[5]);  // 002E5284 addps xmm0, xmm5
    AddPs(c.xmm[1], c.xmm[6]);  // 002E5287 addps xmm1, xmm6
loc_002E528A:
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 002E528A movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 4, R32(c.esp + 0x74u));  // 002E5290 movss xmm4, dword ptr [esp+0x74]
    LoadSS(c, 5, R32(c.esp + 0x78u));  // 002E5296 movss xmm5, dword ptr [esp+0x78]
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 002E529C movss [esp+0x90], xmm2
    W32(c.esp + 0xB0u, c.xmm[2].u[0]);  // 002E52A5 movss [esp+0xB0], xmm2
    W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 002E52AE movss [esp+0xD0], xmm2
    W32(c.esp + 0xF0u, c.xmm[2].u[0]);  // 002E52B7 movss [esp+0xF0], xmm2
    LoadSS(c, 2, R32(c.ebx));  // 002E52C0 movss xmm2, dword ptr [ebx]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.edx)));  // 002E52C7 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    M128(c.esp + 0x50u) = c.xmm[0];  // 002E52CB movaps [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 002E52D0 movss xmm0, dword ptr [esp+0x84]
    M128(c.esp + 0x60u) = c.xmm[1];  // 002E52D9 movaps [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 002E52DE movss xmm1, dword ptr [esp+0x80]
    W32(c.esp + 0x94u, c.xmm[4].u[0]);  // 002E52E7 movss [esp+0x94], xmm4
    W32(c.esp + 0x98u, c.xmm[5].u[0]);  // 002E52F0 movss [esp+0x98], xmm5
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 002E52F9 movss [esp+0xA0], xmm1
    W32(c.esp + 0xA4u, c.xmm[4].u[0]);  // 002E5302 movss [esp+0xA4], xmm4
    W32(c.esp + 0xA8u, c.xmm[5].u[0]);  // 002E530B movss [esp+0xA8], xmm5
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 002E5314 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[5].u[0]);  // 002E531D movss [esp+0xB8], xmm5
    W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 002E5326 movss [esp+0xC0], xmm1
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 002E532F movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[5].u[0]);  // 002E5338 movss [esp+0xC8], xmm5
    W32(c.esp + 0xD4u, c.xmm[4].u[0]);  // 002E5341 movss [esp+0xD4], xmm4
    W32(c.esp + 0xD8u, c.xmm[3].u[0]);  // 002E534A movss [esp+0xD8], xmm3
    W32(c.esp + 0xE0u, c.xmm[1].u[0]);  // 002E5353 movss [esp+0xE0], xmm1
    W32(c.esp + 0xE4u, c.xmm[4].u[0]);  // 002E535C movss [esp+0xE4], xmm4
    W32(c.esp + 0xE8u, c.xmm[3].u[0]);  // 002E5365 movss [esp+0xE8], xmm3
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 002E536E movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[3].u[0]);  // 002E5377 movss [esp+0xF8], xmm3
    W32(c.esp + 0x100u, c.xmm[1].u[0]);  // 002E5380 movss [esp+0x100], xmm1
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 002E5389 movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, c.xmm[3].u[0]);  // 002E5392 movss [esp+0x108], xmm3
    if (EvenParity(ua & ub)) goto loc_002E541C;  // 002E539B jp 0x002E541C
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 002E539D movss xmm2, dword ptr [ebx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.edx + 0x4u)));  // 002E53A6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E541C;  // 002E53AA jp 0x002E541C
    LoadSS(c, 2, R32(c.ebx + 0x8u));  // 002E53AC movss xmm2, dword ptr [ebx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.edx + 0x8u)));  // 002E53B5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E541C;  // 002E53B9 jp 0x002E541C
    c.esi = R32(c.ebp + 0x18u);  // 002E53BB mov esi, [ebp+0x18]
    if (c.esi != 0) {  // 002E53C0 jz 0x002E540E
        if (R32(c.esi + 0x48u) == 0x1FEu) {  // 002E53C9 jnz 0x002E5400
            c.edx = R32(0x95F504u);  // 002E53CB mov edx, [0x0095F504]
            c.eax = R32(c.edx + 0x4u);  // 002E53D1 mov eax, [edx+0x04]
            c.edx = R32(c.ebp + 0x1Cu);  // 002E53D4 mov edx, [ebp+0x1C]
            if ((R32(c.eax + 0x8u) & c.edx) == 0) goto loc_002E54CE;  // 002E53DA jz 0x002E54CE
            if (c.ecx != 0) {  // 002E53E2 jz 0x002E53F2
                c.eax = c.esp + 0x30u;  // 002E53E4 lea eax, [esp+0x30]
                CallAt(c, 0x002CB5A0, 0x002E53ED);  // 002E53E8 call 0x002CB5A0
                goto loc_002E54CE;  // 002E53ED jmp 0x002E54CE
            }
            c.esi = c.esp + 0x30u;  // 002E53F2 lea esi, [esp+0x30]
            CallAt(c, 0x002D4250, 0x002E53FB);  // 002E53F6 call 0x002D4250
            goto loc_002E54CE;  // 002E53FB jmp 0x002E54CE
        }
        c.ecx = c.esp + 0x30u;  // 002E5400 lea ecx, [esp+0x30]
        CallAt(c, 0x002CB560, 0x002E5409);  // 002E5404 call 0x002CB560
        goto loc_002E54CE;  // 002E5409 jmp 0x002E54CE
    }
    c.edi = c.esp + 0x30u;  // 002E540E lea edi, [esp+0x30]
    CallAt(c, 0x002DA9D0, 0x002E5417);  // 002E5412 call 0x002DA9D0
    goto loc_002E54CE;  // 002E5417 jmp 0x002E54CE
loc_002E541C:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E541C addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5420 addss xmm0, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002E542B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x12Cu, 0x1u);  // 002E542F mov dword ptr [esp+0x12C], 0x01
    if (EvenParity(ua & ub)) {  // 002E543A jnp 0x002E5447
        W32(c.esp + 0x12Cu, 0x0u);  // 002E543C mov dword ptr [esp+0x12C], 0x00
    }
    if (c.ecx != 0) {  // 002E5449 jz 0x002E5477
        c.eax = R32(c.esp + 0x10u);  // 002E544B mov eax, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 002E544F mov edx, [esp+0x14]
        W32(c.esp + 0x180u, c.eax);  // 002E5453 mov [esp+0x180], eax
        c.eax = R32(c.esp + 0x18u);  // 002E545A mov eax, [esp+0x18]
        W32(c.esp + 0x184u, c.edx);  // 002E545E mov [esp+0x184], edx
        c.edx = R32(c.esp + 0x1Cu);  // 002E5465 mov edx, [esp+0x1C]
        W32(c.esp + 0x188u, c.eax);  // 002E5469 mov [esp+0x188], eax
        W32(c.esp + 0x18Cu, c.edx);  // 002E5470 mov [esp+0x18C], edx
    }
    c.edi = R32(c.ebp + 0x18u);  // 002E5477 mov edi, [ebp+0x18]
    if (c.edi != 0) {  // 002E547C jz 0x002E54BC
        if (R32(c.edi + 0x48u) == 0x1FEu) {  // 002E5485 jnz 0x002E54B1
            c.eax = R32(0x95F504u);  // 002E5487 mov eax, [0x0095F504]
            c.edx = R32(c.eax + 0x4u);  // 002E548C mov edx, [eax+0x04]
            c.eax = R32(c.ebp + 0x1Cu);  // 002E548F mov eax, [ebp+0x1C]
            if ((R32(c.edx + 0x8u) & c.eax) == 0) goto loc_002E54CE;  // 002E5495 jz 0x002E54CE
            if (c.ecx != 0) {  // 002E5499 jz 0x002E54A6
                c.eax = c.esp + 0x30u;  // 002E549B lea eax, [esp+0x30]
                CallAt(c, 0x002DAB20, 0x002E54A4);  // 002E549F call 0x002DAB20
                goto loc_002E54CE;  // 002E54A4 jmp 0x002E54CE
            }
            c.esi = c.esp + 0x30u;  // 002E54A6 lea esi, [esp+0x30]
            CallAt(c, 0x002D4360, 0x002E54AF);  // 002E54AA call 0x002D4360
            goto loc_002E54CE;  // 002E54AF jmp 0x002E54CE
        }
        c.esi = c.esp + 0x30u;  // 002E54B1 lea esi, [esp+0x30]
        CallAt(c, 0x002D4F10, 0x002E54BA);  // 002E54B5 call 0x002D4F10
        goto loc_002E54CE;  // 002E54BA jmp 0x002E54CE
    }
    c.esi = c.esp + 0x30u;  // 002E54BC lea esi, [esp+0x30]
    c.ebx = c.esp + 0x40u;  // 002E54C0 lea ebx, [esp+0x40]
    c.eax = c.esi;  // 002E54C4 mov eax, esi
    CallAt(c, 0x002E4980, 0x002E54CB);  // 002E54C6 call 0x002E4980
    c.ebx = R32(c.ebp + 0xCu);  // 002E54CB mov ebx, [ebp+0x0C]
loc_002E54CE:
    c.ecx = R32(c.ebx);  // 002E54CE mov ecx, [ebx]
    c.edx = R32(c.ebx + 0x4u);  // 002E54D0 mov edx, [ebx+0x04]
    c.eax = R32(c.ebx + 0x8u);  // 002E54D3 mov eax, [ebx+0x08]
    LoadSS(c, 0, R32(c.esp + 0x150u));  // 002E54D6 movss xmm0, dword ptr [esp+0x150]
    c.xmm[1] = M128(c.esp + 0x110u);  // 002E54DF movaps xmm1, [esp+0x110]
    c.edi = R32(c.ebp + 0x8u);  // 002E54E7 mov edi, [ebp+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 002E54EA mov [esp+0x10], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 002E54EE mov ecx, [ebx+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E54F1 shufps xmm0, xmm0, 0x00
    W32(c.esp + 0x1Cu, c.ecx);  // 002E54F5 mov [esp+0x1C], ecx
    MulPs(c.xmm[1], c.xmm[0]);  // 002E54F9 mulps xmm1, xmm0
    W32(c.esp + 0x14u, c.edx);  // 002E54FC mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 002E5500 mov [esp+0x18], eax
    c.xmm[0] = M128(c.esp + 0x10u);  // 002E5504 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[0], c.xmm[1]);  // 002E5509 addps xmm0, xmm1
    c.ecx = 0x10u;  // 002E550C mov ecx, 0x10
    c.esi = c.esp + 0x130u;  // 002E5511 lea esi, [esp+0x130]
    M128(c.esp + 0x130u) = c.xmm[0];  // 002E5518 movaps [esp+0x130], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002E5520 rep movsd
    c.edi = Pop(c);  // 002E5522 pop edi
    c.esi = Pop(c);  // 002E5523 pop esi
    c.ebx = Pop(c);  // 002E5524 pop ebx
    c.esp = c.ebp;  // 002E5525 mov esp, ebp
    c.ebp = Pop(c);  // 002E5527 pop ebp
    return Ret(c);  // 002E5528 ret
}

// CM_TransformedSightTrace (002E6DC0)
// CM_TransformedSightTrace: CM_TransformedBoxTrace's sight version: the box centered (offset (mins + maxs) / 2, local
// mins and maxs), start and end made local to the origin; a model other than the temporary box (+0x48 not 0x1ff) with
// any angle not 0 turns them by its axes (AngleVectors, rows forward, -right, up; 0x002c7220) and the capsule's
// offset (half z - radius) with them, else the offset is straight up. The capsule block (offset, flag, radius
// min(x, z), half z) and all the vectors in the game's frame for CM_SightTrace (0x002e4c00), whose answer is returned
void CM_TransformedSightTrace(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E6DC0 push ebp
    c.ebp = c.esp;  // 002E6DC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E6DC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 002E6DC6 sub esp, 0xE4
    Push(c, c.ebx);  // 002E6DCC push ebx
    Push(c, c.esi);  // 002E6DCD push esi
    c.esi = R32(c.ebp + 0x14u);  // 002E6DCE mov esi, [ebp+0x14]
    Push(c, c.edi);  // 002E6DD1 push edi
    LoadSS(c, 1, R32(0x83EB24u));  // 002E6DD2 movss xmm1, dword ptr [0x0083EB24]
    c.edx = R32(c.ebp + 0xCu);  // 002E6DDA mov edx, [ebp+0x0C]
    c.edi = c.esi;  // 002E6DDD mov edi, esi
    c.ebx = R32(c.edi);  // 002E6DDF mov ebx, [edi]
    W32(c.esp + 0x20u, c.ebx);  // 002E6DE1 mov [esp+0x20], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002E6DE5 mov ebx, [edi+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 002E6DE8 mov [esp+0x24], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002E6DEC mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002E6DEF mov edi, [edi+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 002E6DF2 mov [esp+0x2C], edi
    c.edi = R32(c.ebp + 0x10u);  // 002E6DF6 mov edi, [ebp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 002E6DF9 mov [esp+0x28], ebx
    c.ebx = R32(c.edi);  // 002E6DFD mov ebx, [edi]
    c.xmm[0] = M128(c.esp + 0x20u);  // 002E6DFF movaps xmm0, [esp+0x20]
    W32(c.esp + 0x10u, c.ebx);  // 002E6E04 mov [esp+0x10], ebx
    c.ebx = R32(c.edi + 0x4u);  // 002E6E08 mov ebx, [edi+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 002E6E0B mov [esp+0x14], ebx
    c.ebx = R32(c.edi + 0x8u);  // 002E6E0F mov ebx, [edi+0x08]
    c.edi = R32(c.edi + 0xCu);  // 002E6E12 mov edi, [edi+0x0C]
    W32(c.esp + 0x18u, c.ebx);  // 002E6E15 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 002E6E19 mov [esp+0x1C], edi
    c.xmm[2] = M128(c.esp + 0x10u);  // 002E6E1D movaps xmm2, [esp+0x10]
    c.edi = R32(c.ebp + 0x10u);  // 002E6E22 mov edi, [ebp+0x10]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E6E25 addps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E6E28 shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[2];  // 002E6E2C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E6E2F mulps xmm0, xmm1
    c.xmm[1] = M128(c.edi);  // 002E6E32 movaps xmm1, [edi]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E6E35 subps xmm1, xmm0
    M128(c.esp + 0xD0u) = c.xmm[1];  // 002E6E38 movaps [esp+0xD0], xmm1
    c.xmm[1] = M128(c.esi);  // 002E6E40 movaps xmm1, [esi]
    c.esi = R32(c.edx);  // 002E6E43 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002E6E45 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002E6E49 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002E6E4C mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002E6E50 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E6E53 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002E6E56 mov [esp+0x2C], edx
    c.edx = R32(c.ecx);  // 002E6E5A mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 002E6E5C mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E6E60 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002E6E63 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E6E67 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E6E6A mov ecx, [ecx+0x0C]
    c.ebx = R32(c.ebp + 0x18u);  // 002E6E6D mov ebx, [ebp+0x18]
    W32(c.esp + 0x38u, c.edx);  // 002E6E70 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 002E6E74 mov [esp+0x3C], ecx
    c.edx = c.eax;  // 002E6E78 mov edx, eax
    c.ecx = R32(c.edx);  // 002E6E7A mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 002E6E7C mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E6E80 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 002E6E83 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E6E87 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E6E8A mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002E6E8D mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 002E6E91 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 002E6E93 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 002E6E97 mov edx, [eax+0x04]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E6E9A subps xmm1, xmm0
    M128(c.esp + 0xE0u) = c.xmm[1];  // 002E6E9D movaps [esp+0xE0], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E6EA5 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 002E6EAA mov [esp+0x28], esi
    c.xmm[2] = M128(c.esp + 0x20u);  // 002E6EAE movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E6EB3 addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[1]);  // 002E6EB6 subps xmm2, xmm1
    W32(c.esp + 0x10u, c.ecx);  // 002E6EB9 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E6EBD mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002E6EC0 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002E6EC4 mov edx, [eax+0x0C]
    M128(c.esp + 0x20u) = c.xmm[2];  // 002E6EC7 movaps [esp+0x20], xmm2
    c.xmm[2] = M128(c.esp + 0x30u);  // 002E6ECC movaps xmm2, [esp+0x30]
    W32(c.esp + 0x18u, c.ecx);  // 002E6ED1 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002E6ED5 mov [esp+0x1C], edx
    c.xmm[1] = M128(c.esp + 0x10u);  // 002E6ED9 movaps xmm1, [esp+0x10]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E6EDE addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[1]);  // 002E6EE1 subps xmm2, xmm1
    M128(c.esp + 0x30u) = c.xmm[2];  // 002E6EE4 movaps [esp+0x30], xmm2
    if (c.ebx == 0) goto loc_002E6F2C;  // 002E6EEB jz 0x002E6F2C
    if (R32(c.ebx + 0x48u) == 0x1FFu) goto loc_002E6F2C;  // 002E6EF4 jz 0x002E6F2C
    c.ecx = R32(c.ebp + 0x20u);  // 002E6EF6 mov ecx, [ebp+0x20]
    LoadSS(c, 0, R32(c.ecx));  // 002E6EF9 movss xmm0, dword ptr [ecx]
    c.xmm[2] = X86Xmm{};  // 002E6EFD xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E6F03 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6F25;  // 002E6F07 jp 0x002E6F25
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002E6F09 movss xmm0, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E6F11 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6F25;  // 002E6F15 jp 0x002E6F25
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002E6F17 movss xmm0, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E6F1F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6F32;  // 002E6F23 jnp 0x002E6F32
loc_002E6F25:
    c.eax = 0x1u;  // 002E6F25 mov eax, 0x01
    goto loc_002E6F34;  // 002E6F2A jmp 0x002E6F34
loc_002E6F2C:
    c.xmm[2] = X86Xmm{};  // 002E6F2C xorps xmm2, xmm2
    c.ecx = R32(c.ebp + 0x20u);  // 002E6F2F mov ecx, [ebp+0x20]
loc_002E6F32:
    c.eax = 0u;  // 002E6F32 xor eax, eax
loc_002E6F34:
    c.edx = R32(c.ebp + 0x24u);  // 002E6F34 mov edx, [ebp+0x24]
    LoadSS(c, 1, R32(c.esp + 0xE0u));  // 002E6F37 movss xmm1, dword ptr [esp+0xE0]
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 002E6F40 movss xmm0, dword ptr [esp+0xE8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xC0u, c.edx);  // 002E6F4C mov [esp+0xC0], edx
    if (fa > fb) {  // 002E6F53 jbe 0x002E6F58
        c.xmm[1] = c.xmm[0];  // 002E6F55 movaps xmm1, xmm0
    }
    ua = c.eax;
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 002E6F5A movss [esp+0xC8], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6F63 subss xmm0, xmm1
    W32(c.esp + 0xC4u, c.xmm[1].u[0]);  // 002E6F67 movss [esp+0xC4], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002E6F70 movss [esp+0x48], xmm0
    if (ua != 0) {  // 002E6F76 jz 0x002E7065
        c.eax = c.esp + 0x4Cu;  // 002E6F7C lea eax, [esp+0x4C]
        Push(c, c.eax);  // 002E6F80 push eax
        Push(c, c.ecx);  // 002E6F81 push ecx
        c.esi = c.esp + 0x6Cu;  // 002E6F82 lea esi, [esp+0x6C]
        c.edi = c.esp + 0x60u;  // 002E6F86 lea edi, [esp+0x60]
        CallAt(c, 0x002A2AF0, 0x002E6F8F);  // 002E6F8A call 0x002A2AF0
        c.xmm[5] = X86Xmm{};  // 002E6F8F xorps xmm5, xmm5
        LoadSS(c, 2, R32(c.esp + 0x54u));  // 002E6F92 movss xmm2, dword ptr [esp+0x54]
        LoadSS(c, 6, R32(c.esp + 0x5Cu));  // 002E6F98 movss xmm6, dword ptr [esp+0x5C]
        LoadSS(c, 7, R32(c.esp + 0x74u));  // 002E6F9E movss xmm7, dword ptr [esp+0x74]
        c.xmm[0] = c.xmm[5];  // 002E6FA4 movaps xmm0, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x60u);  // 002E6FA7 subss xmm0, [esp+0x60]
        W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002E6FAD movss [esp+0x88], xmm0
        LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 002E6FB6 movss xmm0, dword ptr [esp+0x6C]
        c.xmm[1] = c.xmm[5];  // 002E6FBC movaps xmm1, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 002E6FBF subss xmm1, [esp+0x64]
        W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 002E6FC5 movss [esp+0x78], xmm2
        LoadSS(c, 2, R32(c.esp + 0x58u));  // 002E6FCB movss xmm2, dword ptr [esp+0x58]
        W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 002E6FD1 movss [esp+0x98], xmm0
        LoadSS(c, 0, R32(c.esp + 0x70u));  // 002E6FDA movss xmm0, dword ptr [esp+0x70]
        c.xmm[4] = c.xmm[5];  // 002E6FE0 movaps xmm4, xmm5
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x68u);  // 002E6FE3 subss xmm4, [esp+0x68]
        c.esp = c.esp + 0x8u;  // 002E6FE9 add esp, 0x08
        c.ecx = c.esp + 0x70u;  // 002E6FEC lea ecx, [esp+0x70]
        c.eax = c.esp + 0x20u;  // 002E6FF0 lea eax, [esp+0x20]
        W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 002E6FF4 movss [esp+0x74], xmm2
        W32(c.esp + 0x78u, c.xmm[6].u[0]);  // 002E6FFA movss [esp+0x78], xmm6
        W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 002E7000 movss [esp+0x84], xmm1
        W32(c.esp + 0x88u, c.xmm[4].u[0]);  // 002E7009 movss [esp+0x88], xmm4
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 002E7012 movss [esp+0x94], xmm0
        W32(c.esp + 0x98u, c.xmm[7].u[0]);  // 002E701B movss [esp+0x98], xmm7
        CallAt(c, 0x002C7220, 0x002E7029);  // 002E7024 call 0x002C7220
        c.eax = c.esp + 0x30u;  // 002E7029 lea eax, [esp+0x30]
        CallAt(c, 0x002C7220, 0x002E7032);  // 002E702D call 0x002C7220
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 002E7032 movss xmm0, dword ptr [esp+0x48]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002E7038 mulss xmm4, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002E703C mulss xmm6, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 002E7040 subss xmm5, xmm4
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002E7044 mulss xmm7, xmm0
        W32(c.esp + 0xA0u, c.xmm[6].u[0]);  // 002E7048 movss [esp+0xA0], xmm6
        W32(c.esp + 0xA4u, c.xmm[5].u[0]);  // 002E7051 movss [esp+0xA4], xmm5
        W32(c.esp + 0xA8u, c.xmm[7].u[0]);  // 002E705A movss [esp+0xA8], xmm7
        goto loc_002E7080;  // 002E7063 jmp 0x002E7080
    }
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 002E7065 movss [esp+0xA0], xmm2
    W32(c.esp + 0xA4u, c.xmm[2].u[0]);  // 002E706E movss [esp+0xA4], xmm2
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 002E7077 movss [esp+0xA8], xmm0
loc_002E7080:
    c.edx = R32(c.ebp + 0x24u);  // 002E7080 mov edx, [ebp+0x24]
    c.eax = R32(c.ebp + 0x1Cu);  // 002E7083 mov eax, [ebp+0x1C]
    c.ecx = c.esp + 0xA0u;  // 002E7086 lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 002E708D push ecx
    Push(c, c.edx);  // 002E708E push edx
    Push(c, c.eax);  // 002E708F push eax
    Push(c, c.ebx);  // 002E7090 push ebx
    c.ecx = c.esp + 0xF0u;  // 002E7091 lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 002E7098 push ecx
    c.edx = c.esp + 0xE4u;  // 002E7099 lea edx, [esp+0xE4]
    Push(c, c.edx);  // 002E70A0 push edx
    c.eax = c.esp + 0x48u;  // 002E70A1 lea eax, [esp+0x48]
    c.ecx = c.esp + 0x38u;  // 002E70A5 lea ecx, [esp+0x38]
    CallAt(c, 0x002E4C00, 0x002E70AE);  // 002E70A9 call 0x002E4C00
    c.esp = c.esp + 0x18u;  // 002E70AE add esp, 0x18
    c.edi = Pop(c);  // 002E70B1 pop edi
    c.esi = Pop(c);  // 002E70B2 pop esi
    c.ebx = Pop(c);  // 002E70B3 pop ebx
    c.esp = c.ebp;  // 002E70B4 mov esp, ebp
    c.ebp = Pop(c);  // 002E70B6 pop ebp
    return Ret(c);  // 002E70B7 ret
}

// CM_TransformedBoxTrace (002E70C0)
// CM_TransformedBoxTrace: CM_BoxTrace against a model placed at origin with angles. The box centered (offset (mins +
// maxs) * 0x0083eb24, local mins and maxs), start and end made local to the origin; a model other than the temporary
// box (+0x48 not 0x1ff) with any angle not 0 turns them by its axes (AngleVectors, rows forward, -right, up;
// 0x002c7220) and the capsule's offset (max z - radius) with them, else the offset is straight up. The capsule block
// (offset, flag, radius the smaller of max x and max z, max z) and the trace (its fraction from the results) in the
// game's own frame for CM_BoxTrace; a turned trace that hit nearer than the results' fraction has its plane's normal
// turned back (the axes transposed, 0x002ba8e0). The end position start + (end - start) * fraction and the trace's
// 0x40 bytes copied out; eax the end's address as the game leaves it
void CM_TransformedBoxTrace(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E70C0 push ebp
    c.ebp = c.esp;  // 002E70C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E70C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x134u;  // 002E70C6 sub esp, 0x134
    c.edx = R32(c.ebp + 0x14u);  // 002E70CC mov edx, [ebp+0x14]
    Push(c, c.ebx);  // 002E70CF push ebx
    Push(c, c.esi);  // 002E70D0 push esi
    c.esi = 0u;  // 002E70D1 xor esi, esi
    W32(c.esp + 0x10Cu, c.esi);  // 002E70D3 mov [esp+0x10C], esi
    W32(c.esp + 0x110u, c.esi);  // 002E70DA mov [esp+0x110], esi
    c.esi = c.ecx;  // 002E70E1 mov esi, ecx
    LoadSS(c, 1, R32(0x83EB24u));  // 002E70E3 movss xmm1, dword ptr [0x0083EB24]
    Push(c, c.edi);  // 002E70EB push edi
    c.edi = R32(c.esi);  // 002E70EC mov edi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 002E70EE mov [esp+0x10], edi
    c.edi = R32(c.esi + 0x4u);  // 002E70F2 mov edi, [esi+0x04]
    W32(c.esp + 0x14u, c.edi);  // 002E70F5 mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x8u);  // 002E70F9 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002E70FC mov esi, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 002E70FF mov [esp+0x1C], esi
    c.esi = c.edx;  // 002E7103 mov esi, edx
    W32(c.esp + 0x18u, c.edi);  // 002E7105 mov [esp+0x18], edi
    c.edi = R32(c.esi);  // 002E7109 mov edi, [esi]
    c.xmm[0] = M128(c.esp + 0x10u);  // 002E710B movaps xmm0, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 002E7110 mov [esp+0x30], edi
    c.edi = R32(c.esi + 0x4u);  // 002E7114 mov edi, [esi+0x04]
    W32(c.esp + 0x34u, c.edi);  // 002E7117 mov [esp+0x34], edi
    c.edi = R32(c.esi + 0x8u);  // 002E711B mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 002E711E mov esi, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 002E7121 mov [esp+0x3C], esi
    c.esi = R32(c.ebp + 0xCu);  // 002E7125 mov esi, [ebp+0x0C]
    W32(c.esp + 0x38u, c.edi);  // 002E7128 mov [esp+0x38], edi
    c.xmm[2] = M128(c.esp + 0x30u);  // 002E712C movaps xmm2, [esp+0x30]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 002E7131 shufps xmm1, xmm1, 0x00
    AddPs(c.xmm[2], c.xmm[0]);  // 002E7135 addps xmm2, xmm0
    c.xmm[0] = c.xmm[2];  // 002E7138 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 002E713B mulps xmm0, xmm1
    c.xmm[1] = M128(c.edx);  // 002E713E movaps xmm1, [edx]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E7141 subps xmm1, xmm0
    M128(c.esp + 0x120u) = c.xmm[1];  // 002E7144 movaps [esp+0x120], xmm1
    c.xmm[1] = M128(c.ecx);  // 002E714C movaps xmm1, [ecx]
    c.ecx = c.esi;  // 002E714F mov ecx, esi
    c.edx = R32(c.ecx);  // 002E7151 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002E7153 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E7157 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002E715A mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E715E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E7161 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002E7164 mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x10u);  // 002E7168 mov edx, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 002E716B mov [esp+0x1C], ecx
    c.ecx = R32(c.edx);  // 002E716F mov ecx, [edx]
    c.xmm[2] = M128(c.esp + 0x10u);  // 002E7171 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x40u, c.ecx);  // 002E7176 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002E717A mov ecx, [edx+0x04]
    c.ebx = R32(c.ebp + 0x18u);  // 002E717D mov ebx, [ebp+0x18]
    W32(c.esp + 0x44u, c.ecx);  // 002E7180 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002E7184 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002E7187 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 002E718A mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 002E718E mov [esp+0x4C], edx
    c.ecx = c.eax;  // 002E7192 mov ecx, eax
    c.edx = R32(c.ecx);  // 002E7194 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 002E7196 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E719A mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 002E719D mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E71A1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E71A4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 002E71A7 mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 002E71AB mov edx, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E71AD subps xmm1, xmm0
    W32(c.esp + 0x3Cu, c.ecx);  // 002E71B0 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E71B4 mov ecx, [eax+0x04]
    M128(c.esp + 0x130u) = c.xmm[1];  // 002E71B7 movaps [esp+0x130], xmm1
    c.xmm[1] = M128(c.esp + 0x30u);  // 002E71BF movaps xmm1, [esp+0x30]
    W32(c.esp + 0x30u, c.edx);  // 002E71C4 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 002E71C8 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E71CB mov eax, [eax+0x0C]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E71CE addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[1]);  // 002E71D1 subps xmm2, xmm1
    W32(c.esp + 0x34u, c.ecx);  // 002E71D4 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 002E71D8 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 002E71DC mov [esp+0x3C], eax
    c.xmm[1] = M128(c.esp + 0x30u);  // 002E71E0 movaps xmm1, [esp+0x30]
    M128(c.esp + 0x10u) = c.xmm[2];  // 002E71E5 movaps [esp+0x10], xmm2
    ua = c.ebx;
    c.xmm[2] = M128(c.esp + 0x40u);  // 002E71EC movaps xmm2, [esp+0x40]
    AddPs(c.xmm[2], c.xmm[0]);  // 002E71F1 addps xmm2, xmm0
    SubPs(c.xmm[2], c.xmm[1]);  // 002E71F4 subps xmm2, xmm1
    M128(c.esp + 0x40u) = c.xmm[2];  // 002E71F7 movaps [esp+0x40], xmm2
    if (ua == 0) goto loc_002E7240;  // 002E71FC jz 0x002E7240
    if (R32(c.ebx + 0x48u) == 0x1FFu) goto loc_002E7240;  // 002E7205 jz 0x002E7240
    c.ecx = R32(c.ebp + 0x20u);  // 002E7207 mov ecx, [ebp+0x20]
    LoadSS(c, 0, R32(c.ecx));  // 002E720A movss xmm0, dword ptr [ecx]
    c.xmm[2] = X86Xmm{};  // 002E720E xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E7214 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E7236;  // 002E7218 jp 0x002E7236
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002E721A movss xmm0, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E7222 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E7236;  // 002E7226 jp 0x002E7236
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002E7228 movss xmm0, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002E7230 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E7246;  // 002E7234 jnp 0x002E7246
loc_002E7236:
    W32(c.esp + 0x2Cu, 0x1u);  // 002E7236 mov dword ptr [esp+0x2C], 0x01
    goto loc_002E724E;  // 002E723E jmp 0x002E724E
loc_002E7240:
    c.xmm[2] = X86Xmm{};  // 002E7240 xorps xmm2, xmm2
    c.ecx = R32(c.ebp + 0x20u);  // 002E7243 mov ecx, [ebp+0x20]
loc_002E7246:
    W32(c.esp + 0x2Cu, 0x0u);  // 002E7246 mov dword ptr [esp+0x2C], 0x00
loc_002E724E:
    c.edx = R32(c.ebp + 0x24u);  // 002E724E mov edx, [ebp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x130u));  // 002E7251 movss xmm1, dword ptr [esp+0x130]
    LoadSS(c, 0, R32(c.esp + 0x138u));  // 002E725A movss xmm0, dword ptr [esp+0x138]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xA0u, c.edx);  // 002E7266 mov [esp+0xA0], edx
    if (fa > fb) {  // 002E726D jbe 0x002E7272
        c.xmm[1] = c.xmm[0];  // 002E726F movaps xmm1, xmm0
    }
    c.eax = R32(c.esp + 0x2Cu);  // 002E7272 mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 002E7278 movss [esp+0xA8], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E7281 subss xmm0, xmm1
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 002E7285 movss [esp+0xA4], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002E728E movss [esp+0x58], xmm0
    if (ua != 0) {  // 002E7294 jz 0x002E7398
        c.eax = c.esp + 0x5Cu;  // 002E729A lea eax, [esp+0x5C]
        Push(c, c.eax);  // 002E729E push eax
        Push(c, c.ecx);  // 002E729F push ecx
        c.esi = c.esp + 0x7Cu;  // 002E72A0 lea esi, [esp+0x7C]
        c.edi = c.esp + 0x70u;  // 002E72A4 lea edi, [esp+0x70]
        CallAt(c, 0x002A2AF0, 0x002E72AD);  // 002E72A8 call 0x002A2AF0
        c.xmm[5] = X86Xmm{};  // 002E72AD xorps xmm5, xmm5
        LoadSS(c, 2, R32(c.esp + 0x64u));  // 002E72B0 movss xmm2, dword ptr [esp+0x64]
        LoadSS(c, 6, R32(c.esp + 0x6Cu));  // 002E72B6 movss xmm6, dword ptr [esp+0x6C]
        LoadSS(c, 7, R32(c.esp + 0x84u));  // 002E72BC movss xmm7, dword ptr [esp+0x84]
        c.xmm[0] = c.xmm[5];  // 002E72C5 movaps xmm0, xmm5
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x70u);  // 002E72C8 subss xmm0, [esp+0x70]
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 002E72CE movss [esp+0xC8], xmm0
        LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 002E72D7 movss xmm0, dword ptr [esp+0x7C]
        c.xmm[1] = c.xmm[5];  // 002E72DD movaps xmm1, xmm5
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x74u);  // 002E72E0 subss xmm1, [esp+0x74]
        W32(c.esp + 0xB8u, c.xmm[2].u[0]);  // 002E72E6 movss [esp+0xB8], xmm2
        LoadSS(c, 2, R32(c.esp + 0x68u));  // 002E72EF movss xmm2, dword ptr [esp+0x68]
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 002E72F5 movss [esp+0xD8], xmm0
        LoadSS(c, 0, R32(c.esp + 0x80u));  // 002E72FE movss xmm0, dword ptr [esp+0x80]
        c.xmm[4] = c.xmm[5];  // 002E7307 movaps xmm4, xmm5
        c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x78u);  // 002E730A subss xmm4, [esp+0x78]
        c.esp = c.esp + 0x8u;  // 002E7310 add esp, 0x08
        c.ecx = c.esp + 0xB0u;  // 002E7313 lea ecx, [esp+0xB0]
        c.eax = c.esp + 0x10u;  // 002E731A lea eax, [esp+0x10]
        W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 002E731E movss [esp+0xB4], xmm2
        W32(c.esp + 0xB8u, c.xmm[6].u[0]);  // 002E7327 movss [esp+0xB8], xmm6
        W32(c.esp + 0xC4u, c.xmm[1].u[0]);  // 002E7330 movss [esp+0xC4], xmm1
        W32(c.esp + 0xC8u, c.xmm[4].u[0]);  // 002E7339 movss [esp+0xC8], xmm4
        W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 002E7342 movss [esp+0xD4], xmm0
        W32(c.esp + 0xD8u, c.xmm[7].u[0]);  // 002E734B movss [esp+0xD8], xmm7
        CallAt(c, 0x002C7220, 0x002E7359);  // 002E7354 call 0x002C7220
        c.eax = c.esp + 0x40u;  // 002E7359 lea eax, [esp+0x40]
        CallAt(c, 0x002C7220, 0x002E7362);  // 002E735D call 0x002C7220
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002E7362 movss xmm0, dword ptr [esp+0x58]
        c.esi = R32(c.ebp + 0xCu);  // 002E7368 mov esi, [ebp+0x0C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002E736B mulss xmm4, xmm0
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002E736F mulss xmm6, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 002E7373 subss xmm5, xmm4
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002E7377 mulss xmm7, xmm0
        W32(c.esp + 0x80u, c.xmm[6].u[0]);  // 002E737B movss [esp+0x80], xmm6
        W32(c.esp + 0x84u, c.xmm[5].u[0]);  // 002E7384 movss [esp+0x84], xmm5
        W32(c.esp + 0x88u, c.xmm[7].u[0]);  // 002E738D movss [esp+0x88], xmm7
        goto loc_002E73B3;  // 002E7396 jmp 0x002E73B3
    }
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002E7398 movss [esp+0x80], xmm2
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 002E73A1 movss [esp+0x84], xmm2
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002E73AA movss [esp+0x88], xmm0
loc_002E73B3:
    c.ecx = R32(c.ebp + 0x24u);  // 002E73B3 mov ecx, [ebp+0x24]
    c.edx = R32(c.ebp + 0x1Cu);  // 002E73B6 mov edx, [ebp+0x1C]
    c.edi = R32(c.ebp + 0x8u);  // 002E73B9 mov edi, [ebp+0x08]
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002E73BC movss xmm0, dword ptr [edi+0x20]
    Push(c, c.ecx);  // 002E73C1 push ecx
    Push(c, c.edx);  // 002E73C2 push edx
    Push(c, c.ebx);  // 002E73C3 push ebx
    c.eax = c.esp + 0x12Cu;  // 002E73C4 lea eax, [esp+0x12C]
    Push(c, c.eax);  // 002E73CB push eax
    c.ecx = c.esp + 0x50u;  // 002E73CC lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002E73D0 push ecx
    c.edx = c.esp + 0x24u;  // 002E73D1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002E73D5 push edx
    c.eax = c.esp + 0xF8u;  // 002E73D6 lea eax, [esp+0xF8]
    Push(c, c.eax);  // 002E73DD push eax
    c.eax = c.esp + 0x9Cu;  // 002E73DE lea eax, [esp+0x9C]
    c.ecx = c.esp + 0x14Cu;  // 002E73E5 lea ecx, [esp+0x14C]
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 002E73EC movss [esp+0x11C], xmm0
    CallAt(c, 0x002E5030, 0x002E73FA);  // 002E73F5 call 0x002E5030
    c.eax = R32(c.esp + 0x48u);  // 002E73FA mov eax, [esp+0x48]
    LoadSS(c, 4, R32(c.esp + 0x11Cu));  // 002E73FE movss xmm4, dword ptr [esp+0x11C]
    c.esp = c.esp + 0x1Cu;  // 002E7407 add esp, 0x1C
    if (c.eax == 0) goto loc_002E7497;  // 002E740C jz 0x002E7497
    LoadSS(c, 0, R32(c.edi + 0x20u));  // 002E7412 movss xmm0, dword ptr [edi+0x20]
    if (!(c.xmm[0].f[0] > c.xmm[4].f[0])) goto loc_002E7497;  // 002E741A jbe 0x002E7497
    c.eax = c.esp + 0x80u;  // 002E741C lea eax, [esp+0x80]
    c.ecx = c.esp + 0xB0u;  // 002E7423 lea ecx, [esp+0xB0]
    CallAt(c, 0x002BA8E0, 0x002E742F);  // 002E742A call 0x002BA8E0
    c.ecx = R32(c.esp + 0xF0u);  // 002E742F mov ecx, [esp+0xF0]
    c.eax = R32(c.esp + 0xF8u);  // 002E7436 mov eax, [esp+0xF8]
    c.edx = R32(c.esp + 0xF4u);  // 002E743D mov edx, [esp+0xF4]
    W32(c.esp + 0x10u, c.ecx);  // 002E7444 mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0xFCu);  // 002E7448 mov ecx, [esp+0xFC]
    W32(c.esp + 0x18u, c.eax);  // 002E744F mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 002E7453 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x80u;  // 002E7457 lea ecx, [esp+0x80]
    c.eax = c.esp + 0x10u;  // 002E745E lea eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 002E7462 mov [esp+0x14], edx
    CallAt(c, 0x002C7220, 0x002E746B);  // 002E7466 call 0x002C7220
    c.edx = R32(c.esp + 0x10u);  // 002E746B mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 002E746F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 002E7473 mov ecx, [esp+0x18]
    W32(c.esp + 0xF0u, c.edx);  // 002E7477 mov [esp+0xF0], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002E747E mov edx, [esp+0x1C]
    W32(c.esp + 0xF4u, c.eax);  // 002E7482 mov [esp+0xF4], eax
    W32(c.esp + 0xF8u, c.ecx);  // 002E7489 mov [esp+0xF8], ecx
    W32(c.esp + 0xFCu, c.edx);  // 002E7490 mov [esp+0xFC], edx
loc_002E7497:
    c.xmm[0] = M128(c.esi);  // 002E7497 movaps xmm0, [esi]
    c.eax = c.esi;  // 002E749A mov eax, esi
    c.ecx = R32(c.eax);  // 002E749C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002E749E mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 002E74A1 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E74A5 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 002E74A8 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 002E74AC mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 002E74AF mov eax, [ebp+0x10]
    c.xmm[1] = M128(c.eax);  // 002E74B2 movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 002E74B5 subps xmm1, xmm0
    W32(c.esp + 0x48u, c.ecx);  // 002E74B8 mov [esp+0x48], ecx
    c.xmm[0].u[0] = c.xmm[4].u[0];  // 002E74BC movss xmm0, xmm4
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002E74C0 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 002E74C4 mulps xmm0, xmm1
    W32(c.esp + 0x4Cu, c.edx);  // 002E74C7 mov [esp+0x4C], edx
    c.xmm[1] = M128(c.esp + 0x40u);  // 002E74CB movaps xmm1, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[0]);  // 002E74D0 addps xmm1, xmm0
    c.ecx = 0x10u;  // 002E74D3 mov ecx, 0x10
    c.esi = c.esp + 0xE0u;  // 002E74D8 lea esi, [esp+0xE0]
    M128(c.esp + 0xE0u) = c.xmm[1];  // 002E74DF movaps [esp+0xE0], xmm1
    x86_rep_movs(c, kernel::g_base, 4);  // 002E74E7 rep movsd
    c.edi = Pop(c);  // 002E74E9 pop edi
    c.esi = Pop(c);  // 002E74EA pop esi
    c.ebx = Pop(c);  // 002E74EB pop ebx
    c.esp = c.ebp;  // 002E74EC mov esp, ebp
    c.ebp = Pop(c);  // 002E74EE pop ebp
    return Ret(c);  // 002E74EF ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B2260) { decomp::exact::WindingArea(ctx); }
DECOMP_FUNC(002B2340) { decomp::exact::WindingPlane(ctx); }
DECOMP_FUNC(00203F60) { decomp::exact::G_FilterCachedCandidates(ctx); }
DECOMP_FUNC(002A3240) { decomp::exact::Vec4Normalize(ctx); }
DECOMP_FUNC(002C6400) { decomp::exact::CM_PushPointOutOfBrush(ctx); }
DECOMP_FUNC(002C6630) { decomp::exact::CM_FilterBoxCandidates(ctx); }
DECOMP_FUNC(002C6840) { decomp::exact::CM_GatherQuadTreeCandidates_r(ctx); }
DECOMP_FUNC(002C6BF0) { decomp::exact::CM_QuadTreeTraceLeafs_r(ctx); }
DECOMP_FUNC(002C7220) { decomp::exact::Mat34_RotateVector(ctx); }
DECOMP_FUNC(002C73A0) { decomp::exact::CM_BoxLeafnums_r(ctx); }
DECOMP_FUNC(002C7540) { decomp::exact::CM_PointLeafnumFromRoot(ctx); }
DECOMP_FUNC(002C7550) { decomp::exact::ChopWinding(ctx); }
DECOMP_FUNC(002E2F50) { decomp::exact::G_PushCapsuleOutOfSolids(ctx); }
DECOMP_FUNC(002E4980) { decomp::exact::CM_TraceThroughWorld(ctx); }
DECOMP_FUNC(002E4C00) { decomp::exact::CM_SightTrace(ctx); }
DECOMP_FUNC(002E5030) { decomp::exact::CM_BoxTrace(ctx); }
DECOMP_FUNC(002E6DC0) { decomp::exact::CM_TransformedSightTrace(ctx); }
DECOMP_FUNC(002E70C0) { decomp::exact::CM_TransformedBoxTrace(ctx); }
