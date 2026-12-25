// server / sv: SV_EntitySightTrace, instruction by instruction, drafted by tools/decomp/draft.py. An earlier version was
// not written register for register: the fourth word of its vectors, which the game never sets and copies on, then
// differed in play.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// SV_EntitySightTrace: whether a sight trace (start, mins, end in edi, maxs in ebx) is blocked by the entity of a
// handle: 0 when the entity's contents (+0x134) miss the mask or its bounds (+0x100 absmin, +0x110 absmax) miss the
// trace's box (the start and end's packed min plus mins less 0x0082e640, their max plus maxs plus it); else -1 when
// CM_TransformedSightTrace hits it, 0 when not
void SV_EntitySightTrace(X86Context& c) {
    Push(c, c.ebp);  // 002E75D0 push ebp
    c.ebp = c.esp;  // 002E75D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E75D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 002E75D6 sub esp, 0x2C
    c.ecx = R32(c.ebp + 0x10u);  // 002E75D9 mov ecx, [ebp+0x10]
    c.eax = c.ecx;  // 002E75DC mov eax, ecx
    Push(c, c.esi);  // 002E75DE push esi
    c.eax = c.eax & 0xFFFu;  // 002E75DF and eax, 0xFFF
    c.esi = 0u;  // 002E75E4 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002E7602;  // 002E75EB jnl 0x002E7602
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002E75ED mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002E75F4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002E7602;  // 002E75F9 jnz 0x002E7602
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002E75FB mov esi, [eax*8+0x97A968]
loc_002E7602:
    c.eax = R32(c.ebp + 0x14u);  // 002E7602 mov eax, [ebp+0x14]
    if ((R32(c.esi + 0x134u) & c.eax) == 0) goto loc_002E7766;  // 002E760B jz 0x002E7766
    c.ecx = R32(c.ebp + 0x8u);  // 002E7611 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E7614 movaps xmm1, [ecx]
    c.edx = R32(c.ebp + 0xCu);  // 002E7617 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 002E761A mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E761C mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E761F movaps xmm2, [edi]
    W32(c.esp + 0x10u, c.eax);  // 002E7622 mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 002E7626 mov eax, [edx+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 002E7629 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E762D mov ecx, [edx+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 002E7630 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 002E7634 mov [esp+0x1C], ecx
    c.xmm[0] = c.xmm[1];  // 002E7638 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 002E763B minps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 002E763E maxps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E7641 movaps xmm2, [esp+0x10]
    c.edx = c.ebx;  // 002E7646 mov edx, ebx
    c.eax = R32(c.edx);  // 002E7648 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 002E764A mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 002E764D mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 002E7651 mov eax, [edx+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002E7654 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E640u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E7657 movaps xmm2, [0x0082E640]
    W32(c.esp + 0x14u, c.ecx);  // 002E765E mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 002E7662 mov ecx, [edx+0x0C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002E7665 subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002E7668 movaps [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.eax);  // 002E766D mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 002E7671 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E7675 movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E767A addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x100u));  // 002E767D movss xmm0, dword ptr [esi+0x100]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002E7685 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E7688 movaps [esp+0x10], xmm1
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) goto loc_002E7766;  // 002E7692 jnbe 0x002E7766
    LoadSS(c, 0, R32(c.esi + 0x104u));  // 002E7698 movss xmm0, dword ptr [esi+0x104]
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) goto loc_002E7766;  // 002E76A5 jnbe 0x002E7766
    LoadSS(c, 0, R32(c.esi + 0x108u));  // 002E76AB movss xmm0, dword ptr [esi+0x108]
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) goto loc_002E7766;  // 002E76B8 jnbe 0x002E7766
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002E76BE movss xmm0, dword ptr [esp+0x20]
    if (c.xmm[0].f[0] > F(c.esi + 0x110u)) goto loc_002E7766;  // 002E76CB jnbe 0x002E7766
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002E76D1 movss xmm0, dword ptr [esp+0x24]
    if (c.xmm[0].f[0] > F(c.esi + 0x114u)) goto loc_002E7766;  // 002E76DE jnbe 0x002E7766
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002E76E4 movss xmm0, dword ptr [esp+0x28]
    if (c.xmm[0].f[0] > F(c.esi + 0x118u)) goto loc_002E7766;  // 002E76F1 jnbe 0x002E7766
    c.ecx = c.esi;  // 002E76F3 mov ecx, esi
    CallAt(c, 0x002CF830, 0x002E76FA);  // 002E76F5 call 0x002CF830
    c.ecx = c.eax;  // 002E76FA mov ecx, eax
    c.eax = R32(c.esi + 0xDCu);  // 002E76FC mov eax, [esi+0xDC]
    if (c.eax != 0) {  // 002E7704 jz 0x002E770E
        c.eax = c.esi + 0x150u;  // 002E7706 lea eax, [esi+0x150]
        goto loc_002E7738;  // 002E770C jmp 0x002E7738
    }
    c.eax = R32(0x82E294u);  // 002E770E mov eax, [0x0082E294]
    c.edx = R32(0x82E290u);  // 002E7713 mov edx, [0x0082E290]
    W32(c.esp + 0x14u, c.eax);  // 002E7719 mov [esp+0x14], eax
    c.eax = R32(0x82E29Cu);  // 002E771D mov eax, [0x0082E29C]
    W32(c.esp + 0x10u, c.edx);  // 002E7722 mov [esp+0x10], edx
    c.edx = R32(0x82E298u);  // 002E7726 mov edx, [0x0082E298]
    W32(c.esp + 0x1Cu, c.eax);  // 002E772C mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 002E7730 mov [esp+0x18], edx
    c.eax = c.esp + 0x10u;  // 002E7734 lea eax, [esp+0x10]
loc_002E7738:
    c.edx = R32(c.ebp + 0x18u);  // 002E7738 mov edx, [ebp+0x18]
    Push(c, c.edx);  // 002E773B push edx
    c.edx = R32(c.ebp + 0x14u);  // 002E773C mov edx, [ebp+0x14]
    Push(c, c.eax);  // 002E773F push eax
    Push(c, c.edx);  // 002E7740 push edx
    c.edx = R32(c.ebp + 0x8u);  // 002E7741 mov edx, [ebp+0x08]
    Push(c, c.ecx);  // 002E7744 push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002E7745 mov ecx, [ebp+0x0C]
    Push(c, c.ebx);  // 002E7748 push ebx
    Push(c, c.ecx);  // 002E7749 push ecx
    Push(c, c.edx);  // 002E774A push edx
    c.eax = c.esi + 0x140u;  // 002E774B lea eax, [esi+0x140]
    Push(c, 0x0u);  // 002E7751 push 0x00
    c.ecx = c.edi;  // 002E7753 mov ecx, edi
    CallAt(c, 0x002E6DC0, 0x002E775A);  // 002E7755 call 0x002E6DC0
    c.esp = c.esp + 0x20u;  // 002E775A add esp, 0x20
    c.eax = 0u - c.eax;  // 002E775D neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 002E775F sbb eax, eax
    c.esi = Pop(c);  // 002E7761 pop esi
    c.esp = c.ebp;  // 002E7762 mov esp, ebp
    c.ebp = Pop(c);  // 002E7764 pop ebp
    return Ret(c);  // 002E7765 ret
loc_002E7766:
    c.eax = 0u;  // 002E7766 xor eax, eax
    c.esi = Pop(c);  // 002E7768 pop esi
    c.esp = c.ebp;  // 002E7769 mov esp, ebp
    c.ebp = Pop(c);  // 002E776B pop ebp
    return Ret(c);  // 002E776C ret
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(002E75D0) { decomp::SV_EntitySightTrace(ctx); }
