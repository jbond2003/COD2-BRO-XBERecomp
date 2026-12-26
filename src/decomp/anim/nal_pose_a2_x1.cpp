// anim/nal_pose: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// NAL_IK_BuildChainMatrices (00093250)
// NAL_IK_BuildChainMatrices (cdecl): the two-bone chain's matrices from the solved angles: the frame A = rows (dir,
// m = n x dir, n = (dir x pole) normalised through an x87 root, origin with w 1); upper = B * A with B turning by
// angle a (sine, cosine) twisted about x by t, lower = C * A with C turning by b and sitting length along B's x.
// Rows 0-2 of a product are A0*x + A1*y + A2*z, row 3 A3 + A0*x + A1*y + A2*z; xmm0-xmm6 as the game leaves them
void NAL_IK_BuildChainMatrices(X86Context& c) {
    Push(c, c.ebp);  // 00093250 push ebp
    c.ebp = c.esp;  // 00093251 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00093253 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD0u;  // 00093256 sub esp, 0xD0
    c.eax = R32(c.ebp + 0x20u);  // 0009325C mov eax, [ebp+0x20]
    c.ecx = R32(c.ebp + 0x24u);  // 0009325F mov ecx, [ebp+0x24]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00093262 movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00093267 mulss xmm1, [eax+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009326C movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 00093271 mulss xmm0, [ecx+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00093276 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 0009327B mulss xmm2, [ecx]
    LoadSS(c, 3, R32(c.ecx));  // 0009327F movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x4u));  // 00093283 mulss xmm3, [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00093288 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax));  // 0009328C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 00093290 mulss xmm0, [ecx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00093295 subss xmm2, xmm0
    LoadSS(c, 0, R32(c.eax));  // 00093299 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 0009329D mulss xmm0, [ecx+0x04]
    W32(c.esp, c.xmm[1].u[0]);  // 000932A2 movss [esp], xmm1
    x87_push(c, double(F(c.esp)));  // 000932A7 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000932AA fmul [esp]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 000932AD movss [esp+0x04], xmm2
    x87_push(c, double(F(c.esp + 0x4u)));  // 000932B3 fld [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000932B7 subss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000932BB fmul [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000932BF movss [esp+0x08], xmm0
    LoadSS(c, 6, R32(c.eax));  // 000932C5 movss xmm6, dword ptr [eax]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000932C9 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x8u)));  // 000932CB fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000932CF fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000932D3 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000932D5 fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000932D7 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x4Cu);  // 000932DD fstp [esp+0x4C]
    LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 000932E1 movss xmm3, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000932E7 mulss xmm0, xmm3
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000932EB movss [esp+0x18], xmm0
    c.xmm[4] = c.xmm[3];  // 000932F1 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000932F4 mulss xmm4, xmm1
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 000932F8 movss [esp+0x10], xmm4
    c.ecx = R32(c.esp + 0x10u);  // 000932FE mov ecx, [esp+0x10]
    c.xmm[1] = c.xmm[3];  // 00093302 movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00093305 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax));  // 00093309 movss xmm2, dword ptr [eax]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0009330D movss [esp+0x14], xmm1
    c.edx = R32(c.esp + 0x14u);  // 00093313 mov edx, [esp+0x14]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00093317 movss xmm1, dword ptr [eax+0x08]
    W32(c.esp, c.ecx);  // 0009331C mov [esp], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0009331F mov ecx, [esp+0x18]
    LoadSS(c, 5, R32(c.esp));  // 00093323 movss xmm5, dword ptr [esp]
    W32(c.esp + 0x8u, c.ecx);  // 00093328 mov [esp+0x08], ecx
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0009332C movss xmm4, dword ptr [esp+0x08]
    c.ecx = R32(c.ebp + 0x1Cu);  // 00093332 mov ecx, [ebp+0x1C]
    W32(c.esp + 0x4u, c.edx);  // 00093335 mov [esp+0x04], edx
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 00093339 movss xmm3, dword ptr [esp+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0009333F mulss xmm1, xmm3
    c.xmm[0] = c.xmm[4];  // 00093343 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00093346 mulss xmm0, [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009334B subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009334F movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 00093354 mulss xmm0, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00093358 mulss xmm6, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0009335C mulss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00093360 subss xmm2, xmm0
    c.xmm[0] = c.xmm[5];  // 00093364 movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 00093367 mulss xmm0, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0009336C subss xmm0, xmm6
    LoadSS(c, 6, R32(c.ecx));  // 00093370 movss xmm6, dword ptr [ecx]
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 00093374 movss [esp+0x10], xmm6
    LoadSS(c, 6, R32(c.ecx + 0x4u));  // 0009337A movss xmm6, dword ptr [ecx+0x04]
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 0009337F movss [esp+0x14], xmm6
    LoadSS(c, 6, R32(c.ecx + 0x8u));  // 00093385 movss xmm6, dword ptr [ecx+0x08]
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 0009338A movss [esp+0x18], xmm6
    LoadSS(c, 6, R32(0x83EB20u));  // 00093390 movss xmm6, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 00093398 movss [esp+0x04], xmm3
    c.xmm[3] = X86Xmm{};  // 0009339E xorps xmm3, xmm3
    W32(c.esp + 0x1Cu, c.xmm[6].u[0]);  // 000933A1 movss [esp+0x1C], xmm6
    W32(c.esp, c.xmm[5].u[0]);  // 000933A7 movss [esp], xmm5
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 000933AC movss [esp+0x08], xmm4
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 000933B2 movss [esp+0x0C], xmm3
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000933B8 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax));  // 000933BE movss xmm0, dword ptr [eax]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000933C2 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000933C8 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 000933CD movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000933D3 movss xmm0, dword ptr [eax+0x08]
    c.edx = c.esp + 0x10u;  // 000933D8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000933DC push edx
    c.eax = c.esp + 0x4u;  // 000933DD lea eax, [esp+0x04]
    Push(c, c.eax);  // 000933E1 push eax
    c.ecx = c.esp + 0x28u;  // 000933E2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 000933E6 push ecx
    c.edx = c.esp + 0x3Cu;  // 000933E7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 000933EB push edx
    c.ecx = c.esp + 0xA0u;  // 000933EC lea ecx, [esp+0xA0]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 000933F3 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 000933F9 movss [esp+0x34], xmm2
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 000933FF movss [esp+0x3C], xmm3
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00093405 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[3].u[0]);  // 0009340B movss [esp+0x4C], xmm3
    CallAt(c, 0x000260D0, 0x00093416);  // 00093411 call 0x000260D0
    c.xmm[0] = X86Xmm{};  // 00093416 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 00093419 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 3, R32(c.ebp + 0xCu));  // 00093421 movss xmm3, dword ptr [ebp+0x0C]
    LoadSS(c, 2, R32(c.ebp + 0x28u));  // 00093426 movss xmm2, dword ptr [ebp+0x28]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0009342B movss [esp+0x3C], xmm1
    c.xmm[4] = c.xmm[0];  // 00093431 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 00093434 subss xmm4, xmm3
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 00093438 movss [esp+0x10], xmm4
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 0009343E movss xmm4, dword ptr [ebp+0x10]
    c.xmm[1] = c.xmm[0];  // 00093443 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00093446 subss xmm1, xmm2
    c.eax = c.esp + 0x30u;  // 0009344A lea eax, [esp+0x30]
    Push(c, c.eax);  // 0009344E push eax
    c.xmm[5] = c.xmm[4];  // 0009344F movaps xmm5, xmm4
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00093452 movss [esp+0x50], xmm1
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00093458 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x2Cu));  // 0009345E movss xmm1, dword ptr [ebp+0x2C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00093463 mulss xmm5, xmm1
    c.ecx = c.esp + 0x24u;  // 00093467 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0009346B push ecx
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0009346C movss [esp+0x1C], xmm5
    c.xmm[5] = c.xmm[4];  // 00093472 movaps xmm5, xmm4
    c.edx = c.esp + 0x18u;  // 00093475 lea edx, [esp+0x18]
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 00093479 movss [esp+0x08], xmm4
    c.xmm[4] = c.xmm[3];  // 0009347F movaps xmm4, xmm3
    Push(c, c.edx);  // 00093482 push edx
    c.eax = c.esp + 0xCu;  // 00093483 lea eax, [esp+0x0C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 00093487 mulss xmm5, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0009348B mulss xmm4, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0009348F mulss xmm3, xmm2
    Push(c, c.eax);  // 00093493 push eax
    c.ecx = c.esp + 0x60u;  // 00093494 lea ecx, [esp+0x60]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00093498 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0009349E movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000934A4 movss [esp+0x48], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 000934AA movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 000934B0 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000934B6 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 000934BC movss [esp+0x28], xmm5
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 000934C2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 000934C8 movss [esp+0x14], xmm4
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 000934CE movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000934D4 movss [esp+0x1C], xmm0
    CallAt(c, 0x000260D0, 0x000934DF);  // 000934DA call 0x000260D0
    c.xmm[0] = M128(c.esp + 0x50u);  // 000934DF movaps xmm0, [esp+0x50]
    c.xmm[2] = M128(c.esp + 0x90u);  // 000934E4 movaps xmm2, [esp+0x90]
    c.xmm[1] = c.xmm[0];  // 000934EC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000934EF shufps xmm1, xmm0, 0x00
    c.xmm[3] = c.xmm[1];  // 000934F3 movaps xmm3, xmm1
    c.xmm[1] = c.xmm[2];  // 000934F6 movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[3]);  // 000934F9 mulps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 000934FC movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000934FF shufps xmm3, xmm0, 0x55
    c.xmm[4] = c.xmm[3];  // 00093503 movaps xmm4, xmm3
    c.xmm[3] = M128(c.esp + 0xA0u);  // 00093506 movaps xmm3, [esp+0xA0]
    c.xmm[5] = c.xmm[3];  // 0009350E movaps xmm5, xmm3
    MulPs(c.xmm[5], c.xmm[4]);  // 00093511 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00093514 movaps xmm4, xmm0
    AddPs(c.xmm[1], c.xmm[5]);  // 00093517 addps xmm1, xmm5
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0009351A shufps xmm4, xmm0, 0xAA
    c.eax = R32(c.ebp + 0x30u);  // 0009351E mov eax, [ebp+0x30]
    c.xmm[0] = c.xmm[4];  // 00093521 movaps xmm0, xmm4
    c.xmm[4] = M128(c.esp + 0xB0u);  // 00093524 movaps xmm4, [esp+0xB0]
    c.xmm[5] = c.xmm[4];  // 0009352C movaps xmm5, xmm4
    MulPs(c.xmm[5], c.xmm[0]);  // 0009352F mulps xmm5, xmm0
    c.xmm[0] = M128(c.esp + 0x60u);  // 00093532 movaps xmm0, [esp+0x60]
    AddPs(c.xmm[1], c.xmm[5]);  // 00093537 addps xmm1, xmm5
    M128(c.esp + 0x30u) = c.xmm[1];  // 0009353A movaps [esp+0x30], xmm1
    c.edx = R32(c.esp + 0x30u);  // 0009353F mov edx, [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 00093543 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00093546 shufps xmm1, xmm0, 0x00
    c.xmm[5] = c.xmm[1];  // 0009354A movaps xmm5, xmm1
    c.xmm[1] = c.xmm[2];  // 0009354D movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[5]);  // 00093550 mulps xmm1, xmm5
    c.xmm[5] = c.xmm[0];  // 00093553 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 00093556 shufps xmm5, xmm0, 0x55
    c.xmm[6] = c.xmm[3];  // 0009355A movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[5]);  // 0009355D mulps xmm6, xmm5
    AddPs(c.xmm[1], c.xmm[6]);  // 00093560 addps xmm1, xmm6
    c.xmm[5] = c.xmm[0];  // 00093563 movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 00093566 shufps xmm5, xmm0, 0xAA
    c.ecx = c.eax;  // 0009356A mov ecx, eax
    W32(c.ecx, c.edx);  // 0009356C mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 0009356E mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 00093572 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00093575 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 00093579 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0009357C mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 00093580 mov [ecx+0x0C], edx
    c.xmm[0] = c.xmm[4];  // 00093583 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[5]);  // 00093586 mulps xmm0, xmm5
    AddPs(c.xmm[1], c.xmm[0]);  // 00093589 addps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x70u);  // 0009358C movaps xmm0, [esp+0x70]
    M128(c.esp + 0x20u) = c.xmm[1];  // 00093591 movaps [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 00093596 mov edx, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 0009359A movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0009359D shufps xmm1, xmm0, 0x00
    c.xmm[5] = c.xmm[1];  // 000935A1 movaps xmm5, xmm1
    c.xmm[1] = c.xmm[2];  // 000935A4 movaps xmm1, xmm2
    MulPs(c.xmm[1], c.xmm[5]);  // 000935A7 mulps xmm1, xmm5
    c.xmm[5] = c.xmm[0];  // 000935AA movaps xmm5, xmm0
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000935AD shufps xmm5, xmm0, 0x55
    c.xmm[6] = c.xmm[3];  // 000935B1 movaps xmm6, xmm3
    MulPs(c.xmm[6], c.xmm[5]);  // 000935B4 mulps xmm6, xmm5
    AddPs(c.xmm[1], c.xmm[6]);  // 000935B7 addps xmm1, xmm6
    c.xmm[5] = c.xmm[0];  // 000935BA movaps xmm5, xmm0
    c.ecx = c.eax + 0x10u;  // 000935BD lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 000935C0 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 000935C2 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 000935C6 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 000935C9 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 000935CD mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000935D0 mov edx, [esp+0x2C]
    ShufPs(c.xmm[5], c.xmm[0], 0xAAu);  // 000935D4 shufps xmm5, xmm0, 0xAA
    c.xmm[0] = c.xmm[4];  // 000935D8 movaps xmm0, xmm4
    MulPs(c.xmm[0], c.xmm[5]);  // 000935DB mulps xmm0, xmm5
    AddPs(c.xmm[1], c.xmm[0]);  // 000935DE addps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x80u);  // 000935E1 movaps xmm0, [esp+0x80]
    M128(c.esp + 0x10u) = c.xmm[1];  // 000935E9 movaps [esp+0x10], xmm1
    W32(c.ecx + 0xCu, c.edx);  // 000935EE mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x10u);  // 000935F1 mov edx, [esp+0x10]
    c.xmm[1] = c.xmm[0];  // 000935F5 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000935F8 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 000935FC mulps xmm2, xmm1
    c.xmm[1] = M128(c.esp + 0xC0u);  // 000935FF movaps xmm1, [esp+0xC0]
    AddPs(c.xmm[1], c.xmm[2]);  // 00093607 addps xmm1, xmm2
    c.ecx = c.eax + 0x20u;  // 0009360A lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 0009360D mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 0009360F mov edx, [esp+0x14]
    c.xmm[2] = c.xmm[0];  // 00093613 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00093616 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0009361A mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0009361D movaps xmm2, xmm0
    W32(c.ecx + 0x4u, c.edx);  // 00093620 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 00093623 mov edx, [esp+0x18]
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00093627 shufps xmm2, xmm0, 0xAA
    AddPs(c.xmm[1], c.xmm[3]);  // 0009362B addps xmm1, xmm3
    MulPs(c.xmm[4], c.xmm[2]);  // 0009362E mulps xmm4, xmm2
    AddPs(c.xmm[1], c.xmm[4]);  // 00093631 addps xmm1, xmm4
    M128(c.esp) = c.xmm[1];  // 00093634 movaps [esp], xmm1
    W32(c.ecx + 0x8u, c.edx);  // 00093638 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0009363B mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 0009363F movss xmm0, dword ptr [ebp+0x08]
    LoadSS(c, 2, R32(c.ebp + 0x2Cu));  // 00093644 movss xmm2, dword ptr [ebp+0x2C]
    LoadSS(c, 4, R32(c.ebp + 0x18u));  // 00093649 movss xmm4, dword ptr [ebp+0x18]
    LoadSS(c, 3, R32(c.ebp + 0x28u));  // 0009364E movss xmm3, dword ptr [ebp+0x28]
    W32(c.ecx + 0xCu, c.edx);  // 00093653 mov [ecx+0x0C], edx
    c.ecx = R32(c.esp);  // 00093656 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 00093659 mov edx, [esp+0x04]
    c.eax = c.eax + 0x30u;  // 0009365D add eax, 0x30
    W32(c.eax, c.ecx);  // 00093660 mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00093662 mov ecx, [esp+0x08]
    c.xmm[1] = c.xmm[0];  // 00093666 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp + 0x10u));  // 00093669 mulss xmm1, [ebp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 0009366E mulss xmm0, [ebp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00093673 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 00093676 mov edx, [esp+0x0C]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0009367A movss [esp+0x30], xmm1
    W32(c.eax + 0x8u, c.ecx);  // 00093680 mov [eax+0x08], ecx
    c.xmm[1] = c.xmm[0];  // 00093683 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00093686 mulss xmm1, xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0009368A movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00093690 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[5] = c.xmm[4];  // 00093696 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 00093699 mulss xmm5, xmm2
    W32(c.eax + 0xCu, c.edx);  // 0009369D mov [eax+0x0C], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000936A0 mulss xmm0, xmm3
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 000936A4 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000936AA movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000936B2 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x14u));  // 000936B8 movss xmm1, dword ptr [ebp+0x14]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 000936BD movss [esp+0x14], xmm5
    c.xmm[5] = c.xmm[4];  // 000936C3 movaps xmm5, xmm4
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 000936C6 movss [esp+0x28], xmm2
    W32(c.esp, c.xmm[4].u[0]);  // 000936CC movss [esp], xmm4
    c.eax = c.esp + 0x30u;  // 000936D1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 000936D5 push eax
    c.xmm[4] = c.xmm[1];  // 000936D6 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000936D9 mulss xmm4, xmm2
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 000936DD movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 000936E3 xorps xmm0, xmm0
    c.ecx = c.esp + 0x24u;  // 000936E6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 000936EA push ecx
    c.xmm[2] = c.xmm[0];  // 000936EB movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000936EE subss xmm2, xmm4
    c.edx = c.esp + 0x18u;  // 000936F2 lea edx, [esp+0x18]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 000936F6 movss [esp+0x0C], xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000936FC movss [esp+0x18], xmm1
    Push(c, c.edx);  // 00093702 push edx
    c.eax = c.esp + 0xCu;  // 00093703 lea eax, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00093707 mulss xmm1, xmm3
    c.xmm[2] = c.xmm[0];  // 0009370B movaps xmm2, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0009370E mulss xmm5, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00093712 subss xmm2, xmm1
    Push(c, c.eax);  // 00093716 push eax
    c.ecx = c.esp + 0x60u;  // 00093717 lea ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0009371B movss [esp+0x30], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00093721 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 00093727 movss [esp+0x28], xmm5
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0009372D movss [esp+0x2C], xmm0
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00093733 movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00093739 movss [esp+0x1C], xmm0
    CallAt(c, 0x000260D0, 0x00093744);  // 0009373F call 0x000260D0
    c.xmm[2] = M128(c.esp + 0x50u);  // 00093744 movaps xmm2, [esp+0x50]
    c.xmm[0] = c.xmm[2];  // 00093749 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 0009374C shufps xmm0, xmm2, 0x00
    c.xmm[1] = c.xmm[0];  // 00093750 movaps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x90u);  // 00093753 movaps xmm0, [esp+0x90]
    c.xmm[3] = c.xmm[0];  // 0009375B movaps xmm3, xmm0
    MulPs(c.xmm[3], c.xmm[1]);  // 0009375E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[2];  // 00093761 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0x55u);  // 00093764 shufps xmm1, xmm2, 0x55
    c.xmm[4] = c.xmm[1];  // 00093768 movaps xmm4, xmm1
    c.xmm[1] = M128(c.esp + 0xA0u);  // 0009376B movaps xmm1, [esp+0xA0]
    c.xmm[5] = c.xmm[1];  // 00093773 movaps xmm5, xmm1
    MulPs(c.xmm[5], c.xmm[4]);  // 00093776 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[2];  // 00093779 movaps xmm4, xmm2
    ShufPs(c.xmm[4], c.xmm[2], 0xAAu);  // 0009377C shufps xmm4, xmm2, 0xAA
    c.xmm[2] = M128(c.esp + 0xB0u);  // 00093780 movaps xmm2, [esp+0xB0]
    AddPs(c.xmm[3], c.xmm[5]);  // 00093788 addps xmm3, xmm5
    c.xmm[5] = c.xmm[2];  // 0009378B movaps xmm5, xmm2
    MulPs(c.xmm[5], c.xmm[4]);  // 0009378E mulps xmm5, xmm4
    c.eax = R32(c.ebp + 0x34u);  // 00093791 mov eax, [ebp+0x34]
    AddPs(c.xmm[3], c.xmm[5]);  // 00093794 addps xmm3, xmm5
    M128(c.esp + 0x30u) = c.xmm[3];  // 00093797 movaps [esp+0x30], xmm3
    c.xmm[3] = M128(c.esp + 0x60u);  // 0009379C movaps xmm3, [esp+0x60]
    c.edx = R32(c.esp + 0x30u);  // 000937A1 mov edx, [esp+0x30]
    c.xmm[4] = c.xmm[3];  // 000937A5 movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000937A8 shufps xmm4, xmm3, 0x00
    c.xmm[5] = c.xmm[4];  // 000937AC movaps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 000937AF movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[5]);  // 000937B2 mulps xmm4, xmm5
    c.xmm[5] = c.xmm[3];  // 000937B5 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 000937B8 shufps xmm5, xmm3, 0x55
    c.xmm[6] = c.xmm[1];  // 000937BC movaps xmm6, xmm1
    MulPs(c.xmm[6], c.xmm[5]);  // 000937BF mulps xmm6, xmm5
    AddPs(c.xmm[4], c.xmm[6]);  // 000937C2 addps xmm4, xmm6
    c.xmm[5] = c.xmm[3];  // 000937C5 movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0xAAu);  // 000937C8 shufps xmm5, xmm3, 0xAA
    c.ecx = c.eax;  // 000937CC mov ecx, eax
    W32(c.ecx, c.edx);  // 000937CE mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 000937D0 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 000937D4 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 000937D7 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 000937DB mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 000937DE mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 000937E2 mov [ecx+0x0C], edx
    c.xmm[3] = c.xmm[2];  // 000937E5 movaps xmm3, xmm2
    MulPs(c.xmm[3], c.xmm[5]);  // 000937E8 mulps xmm3, xmm5
    AddPs(c.xmm[4], c.xmm[3]);  // 000937EB addps xmm4, xmm3
    c.xmm[3] = M128(c.esp + 0x70u);  // 000937EE movaps xmm3, [esp+0x70]
    M128(c.esp + 0x20u) = c.xmm[4];  // 000937F3 movaps [esp+0x20], xmm4
    c.edx = R32(c.esp + 0x20u);  // 000937F8 mov edx, [esp+0x20]
    c.xmm[4] = c.xmm[3];  // 000937FC movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 000937FF shufps xmm4, xmm3, 0x00
    c.xmm[5] = c.xmm[4];  // 00093803 movaps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00093806 movaps xmm4, xmm0
    MulPs(c.xmm[4], c.xmm[5]);  // 00093809 mulps xmm4, xmm5
    c.xmm[5] = c.xmm[3];  // 0009380C movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x55u);  // 0009380F shufps xmm5, xmm3, 0x55
    c.xmm[6] = c.xmm[1];  // 00093813 movaps xmm6, xmm1
    c.ecx = c.eax + 0x10u;  // 00093816 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00093819 mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0009381B mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 0009381F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 00093822 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 00093826 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00093829 mov edx, [esp+0x2C]
    MulPs(c.xmm[6], c.xmm[5]);  // 0009382D mulps xmm6, xmm5
    c.xmm[5] = c.xmm[3];  // 00093830 movaps xmm5, xmm3
    AddPs(c.xmm[4], c.xmm[6]);  // 00093833 addps xmm4, xmm6
    ShufPs(c.xmm[5], c.xmm[3], 0xAAu);  // 00093836 shufps xmm5, xmm3, 0xAA
    c.xmm[3] = c.xmm[2];  // 0009383A movaps xmm3, xmm2
    W32(c.ecx + 0xCu, c.edx);  // 0009383D mov [ecx+0x0C], edx
    MulPs(c.xmm[3], c.xmm[5]);  // 00093840 mulps xmm3, xmm5
    AddPs(c.xmm[4], c.xmm[3]);  // 00093843 addps xmm4, xmm3
    c.xmm[3] = M128(c.esp + 0x80u);  // 00093846 movaps xmm3, [esp+0x80]
    M128(c.esp + 0x10u) = c.xmm[4];  // 0009384E movaps [esp+0x10], xmm4
    c.edx = R32(c.esp + 0x10u);  // 00093853 mov edx, [esp+0x10]
    c.xmm[4] = c.xmm[3];  // 00093857 movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x00u);  // 0009385A shufps xmm4, xmm3, 0x00
    MulPs(c.xmm[0], c.xmm[4]);  // 0009385E mulps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 00093861 movaps xmm4, xmm0
    c.xmm[0] = M128(c.esp + 0xC0u);  // 00093864 movaps xmm0, [esp+0xC0]
    c.ecx = c.eax + 0x20u;  // 0009386C lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 0009386F mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 00093871 mov edx, [esp+0x14]
    AddPs(c.xmm[0], c.xmm[4]);  // 00093875 addps xmm0, xmm4
    W32(c.ecx + 0x4u, c.edx);  // 00093878 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 0009387B mov edx, [esp+0x18]
    c.xmm[4] = c.xmm[3];  // 0009387F movaps xmm4, xmm3
    ShufPs(c.xmm[4], c.xmm[3], 0x55u);  // 00093882 shufps xmm4, xmm3, 0x55
    MulPs(c.xmm[1], c.xmm[4]);  // 00093886 mulps xmm1, xmm4
    AddPs(c.xmm[0], c.xmm[1]);  // 00093889 addps xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 0009388C movaps xmm1, xmm3
    W32(c.ecx + 0x8u, c.edx);  // 0009388F mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00093892 mov edx, [esp+0x1C]
    ShufPs(c.xmm[1], c.xmm[3], 0xAAu);  // 00093896 shufps xmm1, xmm3, 0xAA
    MulPs(c.xmm[2], c.xmm[1]);  // 0009389A mulps xmm2, xmm1
    AddPs(c.xmm[0], c.xmm[2]);  // 0009389D addps xmm0, xmm2
    M128(c.esp) = c.xmm[0];  // 000938A0 movaps [esp], xmm0
    W32(c.ecx + 0xCu, c.edx);  // 000938A4 mov [ecx+0x0C], edx
    c.eax = c.eax + 0x30u;  // 000938A7 add eax, 0x30
    c.ecx = R32(c.esp);  // 000938AA mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 000938AD mov edx, [esp+0x04]
    W32(c.eax, c.ecx);  // 000938B1 mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 000938B3 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 000938B7 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 000938BA mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 000938BE mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 000938C1 mov [eax+0x0C], edx
    c.esp = c.ebp;  // 000938C4 mov esp, ebp
    c.ebp = Pop(c);  // 000938C6 pop ebp
    return Ret(c);  // 000938C7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00093250) { decomp::exact::NAL_IK_BuildChainMatrices(ctx); }
