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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// AnimTransform_Multiply (0001CAE0)
// two rotation+translation transforms (16-byte aligned quaternion, then translation at +0x10) combined into out:
// the quaternion product of a and b, and a's translation turned by b's rotation plus b's translation
void AnimTransform_Multiply(X86Context& c) {
    Push(c, c.ebp);  // 0001CAE0 push ebp
    c.ebp = c.esp;  // 0001CAE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0001CAE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 0001CAE6 sub esp, 0x68
    Push(c, c.esi);  // 0001CAE9 push esi
    c.esi = R32(c.ebp + 0x10u);  // 0001CAEA mov esi, [ebp+0x10]
    c.xmm[0] = M128(c.esi);  // 0001CAED movaps xmm0, [esi]
    Push(c, c.edi);  // 0001CAF0 push edi
    c.edi = R32(c.ebp + 0xCu);  // 0001CAF1 mov edi, [ebp+0x0C]
    c.xmm[1] = M128(c.edi);  // 0001CAF4 movaps xmm1, [edi]
    c.xmm[2] = c.xmm[1];  // 0001CAF7 movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[0]);  // 0001CAFA mulps xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 0001CAFD movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x4Eu);  // 0001CB00 shufps xmm3, xmm2, 0x4E
    AddPs(c.xmm[3], c.xmm[2]);  // 0001CB04 addps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0001CB07 movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xC9u);  // 0001CB0A shufps xmm2, xmm1, 0xC9
    MulPs(c.xmm[2], c.xmm[0]);  // 0001CB0E mulps xmm2, xmm0
    c.xmm[4] = c.xmm[2];  // 0001CB11 movaps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 0001CB14 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 0001CB17 shufps xmm2, xmm0, 0xC9
    c.xmm[5] = c.xmm[1];  // 0001CB1B movaps xmm5, xmm1
    MulPs(c.xmm[5], c.xmm[2]);  // 0001CB1E mulps xmm5, xmm2
    c.xmm[2] = c.xmm[5];  // 0001CB21 movaps xmm2, xmm5
    SubPs(c.xmm[2], c.xmm[4]);  // 0001CB24 subps xmm2, xmm4
    c.xmm[4] = M128(0x8375D0u);  // 0001CB27 movaps xmm4, [0x008375D0]
    c.xmm[5] = c.xmm[3];  // 0001CB2E movaps xmm5, xmm3
    ShufPs(c.xmm[5], c.xmm[3], 0x11u);  // 0001CB31 shufps xmm5, xmm3, 0x11
    AddPs(c.xmm[5], c.xmm[3]);  // 0001CB35 addps xmm5, xmm3
    c.xmm[3] = c.xmm[2];  // 0001CB38 movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 0001CB3B shufps xmm3, xmm2, 0xC9
    c.xmm[2] = c.xmm[0];  // 0001CB3F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xFFu);  // 0001CB42 shufps xmm2, xmm0, 0xFF
    MulPs(c.xmm[5], c.xmm[4]);  // 0001CB46 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 0001CB49 movaps xmm4, xmm1
    MulPs(c.xmm[4], c.xmm[2]);  // 0001CB4C mulps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 0001CB4F movaps xmm2, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xFFu);  // 0001CB52 shufps xmm2, xmm1, 0xFF
    MulPs(c.xmm[0], c.xmm[2]);  // 0001CB56 mulps xmm0, xmm2
    AddPs(c.xmm[0], c.xmm[4]);  // 0001CB59 addps xmm0, xmm4
    AddPs(c.xmm[0], c.xmm[3]);  // 0001CB5C addps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[5]);  // 0001CB5F subps xmm0, xmm5
    Push(c, c.esi);  // 0001CB62 push esi
    c.ecx = c.esp + 0x34u;  // 0001CB63 lea ecx, [esp+0x34]
    M128(c.esp + 0x24u) = c.xmm[0];  // 0001CB67 movaps [esp+0x24], xmm0
    CallAt(c, 0x0001C890, 0x0001CB71);  // 0001CB6C call 0x0001C890
    Push(c, c.eax);  // 0001CB71 push eax
    c.edi = c.edi + 0x10u;  // 0001CB72 add edi, 0x10
    c.eax = c.esp + 0x18u;  // 0001CB75 lea eax, [esp+0x18]
    Push(c, c.edi);  // 0001CB79 push edi
    Push(c, c.eax);  // 0001CB7A push eax
    CallAt(c, 0x0001C9F0, 0x0001CB80);  // 0001CB7B call 0x0001C9F0
    LoadSS(c, 0, R32(c.eax));  // 0001CB80 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0001CB84 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0001CB89 movss xmm2, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x10u));  // 0001CB8E addss xmm0, [esi+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x14u));  // 0001CB93 addss xmm1, [esi+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esi + 0x18u));  // 0001CB98 addss xmm2, [esi+0x18]
    c.eax = R32(c.ebp + 0x8u);  // 0001CB9D mov eax, [ebp+0x08]
    c.edx = R32(c.esp + 0x2Cu);  // 0001CBA0 mov edx, [esp+0x2C]
    c.ecx = c.eax;  // 0001CBA4 mov ecx, eax
    W32(c.ecx, c.edx);  // 0001CBA6 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 0001CBA8 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.edx);  // 0001CBAC mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 0001CBAF mov edx, [esp+0x34]
    W32(c.ecx + 0x8u, c.edx);  // 0001CBB3 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 0001CBB6 mov edx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 0001CBBA add esp, 0x0C
    W32(c.ecx + 0xCu, c.edx);  // 0001CBBD mov [ecx+0x0C], edx
    c.edi = Pop(c);  // 0001CBC0 pop edi
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0001CBC1 movss [eax+0x10], xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 0001CBC6 movss [eax+0x14], xmm1
    W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 0001CBCB movss [eax+0x18], xmm2
    c.esi = Pop(c);  // 0001CBD0 pop esi
    c.esp = c.ebp;  // 0001CBD1 mov esp, ebp
    c.ebp = Pop(c);  // 0001CBD3 pop ebp
    return Ret(c);  // 0001CBD4 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001CAE0) { decomp::exact::AnimTransform_Multiply(ctx); }
