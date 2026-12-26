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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// QuatTrans_Inverse (0008D730)
// QuatTrans_Inverse: the inverse of a rotation (ecx: quaternion, 16-byte aligned) and translation (+0x10, 3 floats)
// into out: the conjugate (times the sign mask at 0x007c3460), and the negated translation turned by it
void QuatTrans_Inverse(X86Context& c) {
    Push(c, c.ebp);  // 0008D730 push ebp
    c.ebp = c.esp;  // 0008D731 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008D733 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x6Cu;  // 0008D736 sub esp, 0x6C
    c.xmm[0] = M128(0x7C3460u);  // 0008D739 movaps xmm0, [0x007C3460]
    Push(c, c.esi);  // 0008D740 push esi
    c.esi = c.ecx;  // 0008D741 mov esi, ecx
    c.xmm[1] = M128(c.esi);  // 0008D743 movaps xmm1, [esi]
    c.eax = c.esp + 0x20u;  // 0008D746 lea eax, [esp+0x20]
    MulPs(c.xmm[1], c.xmm[0]);  // 0008D74A mulps xmm1, xmm0
    Push(c, c.eax);  // 0008D74D push eax
    c.ecx = c.esp + 0x34u;  // 0008D74E lea ecx, [esp+0x34]
    M128(c.esp + 0x24u) = c.xmm[1];  // 0008D752 movaps [esp+0x24], xmm1
    CallAt(c, 0x0001C890, 0x0008D75C);  // 0008D757 call 0x0001C890
    c.xmm[0] = X86Xmm{};  // 0008D75C xorps xmm0, xmm0
    c.ecx = c.esp + 0x30u;  // 0008D75F lea ecx, [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 0008D763 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x10u);  // 0008D766 subss xmm1, [esi+0x10]
    Push(c, c.ecx);  // 0008D76B push ecx
    c.edx = c.esp + 0xCu;  // 0008D76C lea edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0008D770 movss [esp+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 0008D776 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x14u);  // 0008D779 subss xmm1, [esi+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x18u);  // 0008D77E subss xmm0, [esi+0x18]
    Push(c, c.edx);  // 0008D783 push edx
    c.eax = c.esp + 0x1Cu;  // 0008D784 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0008D788 push eax
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0008D789 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0008D78F movss [esp+0x1C], xmm0
    CallAt(c, 0x0001C9F0, 0x0008D79A);  // 0008D795 call 0x0001C9F0
    c.esi = R32(c.esp + 0x2Cu);  // 0008D79A mov esi, [esp+0x2C]
    c.ecx = c.eax;  // 0008D79E mov ecx, eax
    c.eax = R32(c.ebp + 0x8u);  // 0008D7A0 mov eax, [ebp+0x08]
    c.edx = c.eax;  // 0008D7A3 mov edx, eax
    W32(c.edx, c.esi);  // 0008D7A5 mov [edx], esi
    c.esi = R32(c.esp + 0x30u);  // 0008D7A7 mov esi, [esp+0x30]
    W32(c.edx + 0x4u, c.esi);  // 0008D7AB mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x34u);  // 0008D7AE mov esi, [esp+0x34]
    W32(c.edx + 0x8u, c.esi);  // 0008D7B2 mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x38u);  // 0008D7B5 mov esi, [esp+0x38]
    W32(c.edx + 0xCu, c.esi);  // 0008D7B9 mov [edx+0x0C], esi
    c.edx = R32(c.ecx);  // 0008D7BC mov edx, [ecx]
    W32(c.eax + 0x10u, c.edx);  // 0008D7BE mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0008D7C1 mov edx, [ecx+0x04]
    W32(c.eax + 0x14u, c.edx);  // 0008D7C4 mov [eax+0x14], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0008D7C7 mov ecx, [ecx+0x08]
    c.esp = c.esp + 0xCu;  // 0008D7CA add esp, 0x0C
    W32(c.eax + 0x18u, c.ecx);  // 0008D7CD mov [eax+0x18], ecx
    c.esi = Pop(c);  // 0008D7D0 pop esi
    c.esp = c.ebp;  // 0008D7D1 mov esp, ebp
    c.ebp = Pop(c);  // 0008D7D3 pop ebp
    return Ret(c, 0x4);  // 0008D7D4 ret 0x04
}

// QuatTrans_Power (0008D7E0)
// QuatTrans_Power: a rotation and translation (second argument: quaternion, then 3 floats at +0x10) composed with
// itself power (third argument) times by squaring, from the identity (0x00909850), into out (first argument)
void QuatTrans_Power(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0008D7E0 push ebp
    c.ebp = c.esp;  // 0008D7E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0008D7E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 0008D7E6 sub esp, 0x84
    Push(c, c.ebx);  // 0008D7EC push ebx
    Push(c, c.esi);  // 0008D7ED push esi
    Push(c, c.edi);  // 0008D7EE push edi
    c.eax = R32(c.ebp + 0xCu);  // 0008D7EF mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0008D7F2 movss xmm0, dword ptr [eax+0x10]
    c.ecx = c.eax;  // 0008D7F7 mov ecx, eax
    c.edx = R32(c.ecx);  // 0008D7F9 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0008D7FB mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0008D7FF mov edx, [ecx+0x04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0008D802 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 0008D808 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x34u, c.edx);  // 0008D80D mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0008D811 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0008D814 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0008D817 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 0008D81D movss xmm0, dword ptr [eax+0x18]
    c.eax = R32(0x909854u);  // 0008D822 mov eax, [0x00909854]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0008D827 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x909860u));  // 0008D82D movss xmm0, dword ptr [0x00909860]
    W32(c.esp + 0x38u, c.edx);  // 0008D835 mov [esp+0x38], edx
    c.edx = R32(0x909850u);  // 0008D839 mov edx, [0x00909850]
    c.ebx = R32(c.ebp + 0x10u);  // 0008D83F mov ebx, [ebp+0x10]
    ua = c.ebx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0008D844 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x909864u));  // 0008D84A movss xmm0, dword ptr [0x00909864]
    W32(c.esp + 0x3Cu, c.ecx);  // 0008D852 mov [esp+0x3C], ecx
    c.ecx = R32(0x909858u);  // 0008D856 mov ecx, [0x00909858]
    W32(c.esp + 0x10u, c.edx);  // 0008D85C mov [esp+0x10], edx
    c.edx = R32(0x90985Cu);  // 0008D860 mov edx, [0x0090985C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0008D866 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x909868u));  // 0008D86C movss xmm0, dword ptr [0x00909868]
    W32(c.esp + 0x14u, c.eax);  // 0008D874 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 0008D878 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0008D87C mov [esp+0x1C], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0008D880 movss [esp+0x28], xmm0
    if (ua == 0) goto loc_0008D8DB;  // 0008D886 jz 0x0008D8DB
loc_0008D888:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 0008D88B jz 0x0008D8B1
        c.eax = c.esp + 0x30u;  // 0008D88D lea eax, [esp+0x30]
        Push(c, c.eax);  // 0008D891 push eax
        c.ecx = c.esp + 0x14u;  // 0008D892 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0008D896 push ecx
        c.edx = c.esp + 0x58u;  // 0008D897 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0008D89B push edx
        CallAt(c, 0x0001CAE0, 0x0008D8A1);  // 0008D89C call 0x0001CAE0
        c.ecx = 0x8u;  // 0008D8A1 mov ecx, 0x08
        c.esi = c.eax;  // 0008D8A6 mov esi, eax
        c.edi = c.esp + 0x1Cu;  // 0008D8A8 lea edi, [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 0008D8AC add esp, 0x0C
        x86_rep_movs(c, kernel::g_base, 4);  // 0008D8AF rep movsd
    }
    c.eax = c.esp + 0x30u;  // 0008D8B1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0008D8B5 push eax
    c.ecx = c.esp + 0x34u;  // 0008D8B6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0008D8BA push ecx
    c.edx = c.esp + 0x78u;  // 0008D8BB lea edx, [esp+0x78]
    Push(c, c.edx);  // 0008D8BF push edx
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 0008D8C0 sar ebx, 0x01
    CallAt(c, 0x0001CAE0, 0x0008D8C7);  // 0008D8C2 call 0x0001CAE0
    c.esp = c.esp + 0xCu;  // 0008D8C7 add esp, 0x0C
    ua = c.ebx;
    c.ecx = 0x8u;  // 0008D8CC mov ecx, 0x08
    c.esi = c.eax;  // 0008D8D1 mov esi, eax
    c.edi = c.esp + 0x30u;  // 0008D8D3 lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 0008D8D7 rep movsd
    if (ua != 0) goto loc_0008D888;  // 0008D8D9 jnz 0x0008D888
loc_0008D8DB:
    c.eax = R32(c.ebp + 0x8u);  // 0008D8DB mov eax, [ebp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 0008D8DE mov edx, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0008D8E2 movss xmm0, dword ptr [esp+0x20]
    c.ecx = c.eax;  // 0008D8E8 mov ecx, eax
    W32(c.ecx, c.edx);  // 0008D8EA mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 0008D8EC mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 0008D8F0 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 0008D8F3 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 0008D8F7 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0008D8FA mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 0008D8FE mov [ecx+0x0C], edx
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0008D901 movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0008D906 movss xmm0, dword ptr [esp+0x24]
    c.edi = Pop(c);  // 0008D90C pop edi
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0008D90D movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0008D912 movss xmm0, dword ptr [esp+0x24]
    c.esi = Pop(c);  // 0008D918 pop esi
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0008D919 movss [eax+0x18], xmm0
    c.ebx = Pop(c);  // 0008D91E pop ebx
    c.esp = c.ebp;  // 0008D91F mov esp, ebp
    c.ebp = Pop(c);  // 0008D921 pop ebp
    return Ret(c);  // 0008D922 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0008D730) { decomp::exact::QuatTrans_Inverse(ctx); }
DECOMP_FUNC(0008D7E0) { decomp::exact::QuatTrans_Power(ctx); }
