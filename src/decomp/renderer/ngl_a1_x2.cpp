// renderer/ngl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// nglAdvanceShaderTime (00045640)
// the shaders' clock (0x00901e90) moved on by `dt` (x87), the frame's four shader constants (0x00901ea0) set, and the
// clock made the scene's time. Returns the clock's bits
void nglAdvanceShaderTime(X86Context& c) {
    x87_push(c, double(F(0x901E90u)));  // 00045640 fld [0x00901E90]
    c.eax = R32(c.esp + 0x4u);  // 00045646 mov eax, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0004564A fadd [esp+0x08]
    FstpF(c, 0x901E90u);  // 0004564E fstp [0x00901E90]
    c.ecx = R32(c.eax);  // 00045654 mov ecx, [eax]
    W32(0x901EA0u, c.ecx);  // 00045656 mov [0x00901EA0], ecx
    c.edx = R32(c.eax + 0x4u);  // 0004565C mov edx, [eax+0x04]
    W32(0x901EA4u, c.edx);  // 0004565F mov [0x00901EA4], edx
    c.ecx = R32(c.eax + 0x8u);  // 00045665 mov ecx, [eax+0x08]
    W32(0x901EA8u, c.ecx);  // 00045668 mov [0x00901EA8], ecx
    c.edx = R32(c.eax + 0xCu);  // 0004566E mov edx, [eax+0x0C]
    c.eax = R32(0x901E90u);  // 00045671 mov eax, [0x00901E90]
    Push(c, c.eax);  // 00045676 push eax
    W32(0x901EACu, c.edx);  // 00045677 mov [0x00901EAC], edx
    CallAt(c, 0x0005E550, 0x00045682);  // 0004567D call 0x0005E550
    c.ecx = Pop(c);  // 00045682 pop ecx
    return Ret(c);  // 00045683 ret
}

// nglGetSceneFogColor (000456F0)
// the current scene's fog color (+0x3a0, four floats), kept at 0x00901eb0 and copied to `out`. Returns `out`
void nglGetSceneFogColor(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 000456F0 mov eax, [0x0090259C]
    c.eax = c.eax + 0x3A0u;  // 000456F5 add eax, 0x3A0
    c.ecx = R32(c.eax);  // 000456FA mov ecx, [eax]
    W32(0x901EB0u, c.ecx);  // 000456FC mov [0x00901EB0], ecx
    c.edx = R32(c.eax + 0x4u);  // 00045702 mov edx, [eax+0x04]
    W32(0x901EB4u, c.edx);  // 00045705 mov [0x00901EB4], edx
    c.edx = R32(c.eax + 0x8u);  // 0004570B mov edx, [eax+0x08]
    W32(0x901EB8u, c.edx);  // 0004570E mov [0x00901EB8], edx
    c.eax = R32(c.eax + 0xCu);  // 00045714 mov eax, [eax+0x0C]
    W32(0x901EBCu, c.eax);  // 00045717 mov [0x00901EBC], eax
    c.eax = R32(c.esp + 0x4u);  // 0004571C mov eax, [esp+0x04]
    c.edx = c.eax;  // 00045720 mov edx, eax
    W32(c.edx, c.ecx);  // 00045722 mov [edx], ecx
    c.ecx = R32(0x901EB4u);  // 00045724 mov ecx, [0x00901EB4]
    W32(c.edx + 0x4u, c.ecx);  // 0004572A mov [edx+0x04], ecx
    c.ecx = R32(0x901EB8u);  // 0004572D mov ecx, [0x00901EB8]
    W32(c.edx + 0x8u, c.ecx);  // 00045733 mov [edx+0x08], ecx
    c.ecx = R32(0x901EBCu);  // 00045736 mov ecx, [0x00901EBC]
    W32(c.edx + 0xCu, c.ecx);  // 0004573C mov [edx+0x0C], ecx
    return Ret(c);  // 0004573F ret
}

// nglListAddTranslucent (00046CA0)
// a node put at the head of the current scene's translucent list (+0x308, its link +4); the count (+0x310) raised
void nglListAddTranslucent(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 00046CA0 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x308u);  // 00046CA5 mov ecx, [eax+0x308]
    c.eax = R32(c.esp + 0x4u);  // 00046CAB mov eax, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00046CAF mov [eax+0x04], ecx
    c.edx = R32(0x90259Cu);  // 00046CB2 mov edx, [0x0090259C]
    W32(c.edx + 0x308u, c.eax);  // 00046CB8 mov [edx+0x308], eax
    c.eax = R32(0x90259Cu);  // 00046CBE mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 00046CC3 inc [eax+0x310]
    return Ret(c);  // 00046CC9 ret
}

// nglListAddNode (00046CD0)
// a node on the list its sort key asks for: the node's vtable +4 (ecx the node, ret 4) fills a pair (where, key) in
// the game's frame; where 1 the translucent list, else the opaque one; the key stored at +8. Called with the game's
// stack as at its entry
void nglListAddNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00046CD0 sub esp, 0x08
    Push(c, c.esi);  // 00046CD3 push esi
    c.esi = R32(c.esp + 0x10u);  // 00046CD4 mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 00046CD8 mov eax, [esi]
    c.ecx = c.esp + 0x4u;  // 00046CDA lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00046CDE push ecx
    c.ecx = c.esi;  // 00046CDF mov ecx, esi
    CallAt(c, R32(c.eax + 0x4u), 0x00046CE4);  // 00046CE1 call [eax+0x04]
    c.eax = R32(c.esp + 0x4u);  // 00046CE4 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 00046CE8 mov edx, [esp+0x08]
    W32(c.esi + 0x8u, c.edx);  // 00046CEC mov [esi+0x08], edx
    ua = c.eax; ub = 0x1u;
    c.eax = R32(0x90259Cu);  // 00046CF2 mov eax, [0x0090259C]
    if (ua == ub) {  // 00046CF7 jnz 0x00046D1E
        c.ecx = R32(c.eax + 0x308u);  // 00046CF9 mov ecx, [eax+0x308]
        W32(c.esi + 0x4u, c.ecx);  // 00046CFF mov [esi+0x04], ecx
        c.edx = R32(0x90259Cu);  // 00046D02 mov edx, [0x0090259C]
        W32(c.edx + 0x308u, c.esi);  // 00046D08 mov [edx+0x308], esi
        c.eax = R32(0x90259Cu);  // 00046D0E mov eax, [0x0090259C]
        W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 00046D13 inc [eax+0x310]
        c.esi = Pop(c);  // 00046D19 pop esi
        c.esp = c.esp + 0x8u;  // 00046D1A add esp, 0x08
        return Ret(c);  // 00046D1D ret
    }
    c.ecx = R32(c.eax + 0x304u);  // 00046D1E mov ecx, [eax+0x304]
    W32(c.esi + 0x4u, c.ecx);  // 00046D24 mov [esi+0x04], ecx
    c.edx = R32(0x90259Cu);  // 00046D27 mov edx, [0x0090259C]
    W32(c.edx + 0x304u, c.esi);  // 00046D2D mov [edx+0x304], esi
    c.eax = R32(0x90259Cu);  // 00046D33 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 00046D38 inc [eax+0x30C]
    c.esi = Pop(c);  // 00046D3E pop esi
    c.esp = c.esp + 0x8u;  // 00046D3F add esp, 0x08
    return Ret(c);  // 00046D42 ret
}

// nglStateCache_SetFogEnable (00046D50)
// the state cache's (ecx) fog enable (+0x8b): when it changes, D3D's fog render state (0x003f8498) is set and its
// dirty bit (0x2000 of 0x003f8320) raised. Returns whether it changed
void nglStateCache_SetFogEnable(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00046D50 mov al, byte ptr [esp+0x04]
    if (uint32_t(R8(c.ecx + 0x8Bu)) != (c.eax & 0xFF)) {  // 00046D5A jz 0x00046D75
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00046D5C or dword ptr [0x003F8320], 0x2000
        c.edx = (c.eax & 0xFF);  // 00046D66 movzx edx, al
        W32(0x3F8498u, c.edx);  // 00046D69 mov [0x003F8498], edx
        W8(c.ecx + 0x8Bu, uint8_t((c.eax & 0xFF)));  // 00046D6F mov byte ptr [ecx+0x8B], al
    }
    return Ret(c, 0x4);  // 00046D75 ret 0x04
}

// nglNode_ViewDepth (00046DF0)
// nglNode_ViewDepth: a node's (ecx) view depth: its position (+0x10's +0x10) through its matrix (+0xc), then the
// scene's view matrix, the z plus its radius (+0x10's +0x20), on the x87 stack. eax, ecx and edx as the game leaves
// them
void nglNode_ViewDepth(X86Context& c) {
    Push(c, c.ebp);  // 00046DF0 push ebp
    c.ebp = c.esp;  // 00046DF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00046DF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x4Cu;  // 00046DF6 sub esp, 0x4C
    c.eax = R32(c.ecx + 0xCu);  // 00046DF9 mov eax, [ecx+0x0C]
    Push(c, c.esi);  // 00046DFC push esi
    c.edx = c.eax;  // 00046DFD mov edx, eax
    c.esi = R32(c.edx);  // 00046DFF mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 00046E01 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 00046E05 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00046E08 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 00046E0C mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046E0F mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00046E12 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 00046E16 mov [esp+0x18], esi
    c.edx = c.eax + 0x10u;  // 00046E1A lea edx, [eax+0x10]
    c.esi = R32(c.edx);  // 00046E1D mov esi, [edx]
    W32(c.esp + 0x30u, c.esi);  // 00046E1F mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 00046E23 mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 00046E26 mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 00046E2A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046E2D mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 00046E30 mov [esp+0x3C], edx
    c.ecx = R32(c.ecx + 0x10u);  // 00046E34 mov ecx, [ecx+0x10]
    c.xmm[0] = M128(c.ecx + 0x10u);  // 00046E37 movaps xmm0, [ecx+0x10]
    c.xmm[2] = M128(c.esp + 0x10u);  // 00046E3B movaps xmm2, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00046E40 mov [esp+0x38], esi
    c.edx = c.eax + 0x20u;  // 00046E44 lea edx, [eax+0x20]
    c.esi = R32(c.edx);  // 00046E47 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00046E49 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 00046E4D mov esi, [edx+0x04]
    c.xmm[3] = M128(c.esp + 0x30u);  // 00046E50 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x44u, c.esi);  // 00046E55 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00046E59 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046E5C mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00046E5F mov [esp+0x4C], edx
    c.eax = c.eax + 0x30u;  // 00046E63 add eax, 0x30
    c.edx = R32(c.eax);  // 00046E66 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00046E68 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 00046E6C mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00046E6F mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 00046E73 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00046E76 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 00046E79 mov [esp+0x28], edx
    c.xmm[1] = c.xmm[0];  // 00046E7D movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00046E80 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 00046E84 mulps xmm2, xmm1
    W32(c.esp + 0x48u, c.esi);  // 00046E87 mov [esp+0x48], esi
    W32(c.esp + 0x2Cu, c.eax);  // 00046E8B mov [esp+0x2C], eax
    c.xmm[1] = M128(c.esp + 0x20u);  // 00046E8F movaps xmm1, [esp+0x20]
    c.eax = R32(0x90259Cu);  // 00046E94 mov eax, [0x0090259C]
    AddPs(c.xmm[1], c.xmm[2]);  // 00046E99 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00046E9C movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00046E9F shufps xmm2, xmm0, 0x55
    c.eax = c.eax + 0x150u;  // 00046EA3 add eax, 0x150
    MulPs(c.xmm[3], c.xmm[2]);  // 00046EA8 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00046EAB movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00046EAE shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x40u);  // 00046EB2 movaps xmm0, [esp+0x40]
    c.edx = c.eax;  // 00046EB7 mov edx, eax
    c.esi = R32(c.edx);  // 00046EB9 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00046EBB mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 00046EBF mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00046EC2 mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00046EC6 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046EC9 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00046ECC mov [esp+0x4C], edx
    W32(c.esp + 0x48u, c.esi);  // 00046ED0 mov [esp+0x48], esi
    c.edx = c.eax + 0x10u;  // 00046ED4 lea edx, [eax+0x10]
    c.esi = R32(c.edx);  // 00046ED7 mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 00046ED9 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 00046EDD mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00046EE0 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 00046EE4 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046EE7 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00046EEA mov [esp+0x2C], edx
    c.edx = c.eax + 0x20u;  // 00046EEE lea edx, [eax+0x20]
    W32(c.esp + 0x28u, c.esi);  // 00046EF1 mov [esp+0x28], esi
    c.esi = R32(c.edx);  // 00046EF5 mov esi, [edx]
    MulPs(c.xmm[0], c.xmm[2]);  // 00046EF7 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[3]);  // 00046EFA addps xmm1, xmm3
    AddPs(c.xmm[1], c.xmm[0]);  // 00046EFD addps xmm1, xmm0
    W32(c.esp + 0x10u, c.esi);  // 00046F00 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 00046F04 mov esi, [edx+0x04]
    c.xmm[0] = c.xmm[1];  // 00046F07 movaps xmm0, xmm1
    c.xmm[2] = M128(c.esp + 0x40u);  // 00046F0A movaps xmm2, [esp+0x40]
    c.xmm[3] = M128(c.esp + 0x20u);  // 00046F0F movaps xmm3, [esp+0x20]
    W32(c.esp + 0x14u, c.esi);  // 00046F14 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 00046F18 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00046F1B mov edx, [edx+0x0C]
    c.eax = c.eax + 0x30u;  // 00046F1E add eax, 0x30
    W32(c.esp + 0x1Cu, c.edx);  // 00046F21 mov [esp+0x1C], edx
    c.edx = R32(c.eax);  // 00046F25 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00046F27 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 00046F2B mov edx, [eax+0x04]
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00046F2E shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 00046F32 mulps xmm2, xmm1
    W32(c.esp + 0x34u, c.edx);  // 00046F35 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 00046F39 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00046F3C mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00046F3F mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00046F43 mov [esp+0x3C], eax
    c.xmm[1] = M128(c.esp + 0x30u);  // 00046F47 movaps xmm1, [esp+0x30]
    AddPs(c.xmm[1], c.xmm[2]);  // 00046F4C addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00046F4F movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00046F52 shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 00046F56 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 00046F59 movaps xmm2, xmm0
    W32(c.esp + 0x18u, c.esi);  // 00046F5C mov [esp+0x18], esi
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 00046F60 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x10u);  // 00046F64 movaps xmm0, [esp+0x10]
    AddPs(c.xmm[1], c.xmm[3]);  // 00046F69 addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 00046F6C mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 00046F6F addps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 00046F72 movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x48u)));  // 00046F77 fld [esp+0x48]
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00046F7B fadd [ecx+0x20]
    c.esi = Pop(c);  // 00046F7E pop esi
    c.esp = c.ebp;  // 00046F7F mov esp, ebp
    c.ebp = Pop(c);  // 00046F81 pop ebp
    return Ret(c);  // 00046F82 ret
}

// StateCacheSetter (00047DC0)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter(X86Context& c) {
    Push(c, c.ebx);  // 00047DC0 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00047DC1 mov bl, byte ptr [esp+0x08]
    Push(c, c.esi);  // 00047DC5 push esi
    c.esi = c.ecx;  // 00047DC6 mov esi, ecx
    if (uint32_t(R8(c.esi + 0x50u)) != (c.ebx & 0xFF)) {  // 00047DCB jz 0x00047DDD
        c.edx = (c.ebx & 0xFF);  // 00047DCD movzx edx, bl
        c.ecx = 0x40300u;  // 00047DD0 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00047DDA);  // 00047DD5 call 0x003E89F0
        W8(c.esi + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00047DDA mov byte ptr [esi+0x50], bl
    }
    c.esi = Pop(c);  // 00047DDD pop esi
    c.ebx = Pop(c);  // 00047DDE pop ebx
    return Ret(c, 0x4);  // 00047DDF ret 0x04
}

// StateCacheSetter_00047DF0 (00047DF0)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter_00047DF0(X86Context& c) {
    Push(c, c.esi);  // 00047DF0 push esi
    c.esi = c.ecx;  // 00047DF1 mov esi, ecx
    c.eax = R32(c.esi + 0x54u);  // 00047DF3 mov eax, [esi+0x54]
    Push(c, c.edi);  // 00047DF6 push edi
    c.edi = R32(c.esp + 0xCu);  // 00047DF7 mov edi, [esp+0x0C]
    if (c.eax != c.edi) {  // 00047DFD jz 0x00047E0E
        c.edx = c.edi;  // 00047DFF mov edx, edi
        c.ecx = 0x4033Cu;  // 00047E01 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00047E0B);  // 00047E06 call 0x003E89F0
        W32(c.esi + 0x54u, c.edi);  // 00047E0B mov [esi+0x54], edi
    }
    c.edi = Pop(c);  // 00047E0E pop edi
    c.esi = Pop(c);  // 00047E0F pop esi
    return Ret(c, 0x4);  // 00047E10 ret 0x04
}

// nglGetTextExtent (00065F00)
// nglGetTextExtent: a text's width and height in a font (+0x28 the glyphs, 0x1c bytes each from the first character
// +0x38: +8 the left, +0x10 the right, +0x18 the advance; +0x30 the line height), as _ftol'd integers to *width and
// *height when given. Glyph advances times the character scale add up at the x87's precision (unsigned); a tab is
// four spaces; a line ends with its last glyph's overhang and takes the largest width; code 1 skips a hex colour
// (strtol base 16), code 2 a scale (strtod) for both scales, code 3 two (the character and the line's), a line as
// high as its largest line scale. The cursor, both scales and the width go through the argument slots as the game
// leaves them. eax as the game's code leaves it
void nglGetTextExtent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x14u;  // 00065F00 sub esp, 0x14
    c.ecx = R32(c.esp + 0x1Cu);  // 00065F03 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00065F07 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[1] = X86Xmm{};  // 00065F0D xorps xmm1, xmm1
    Push(c, c.ebx);  // 00065F10 push ebx
    W32(c.esp + 0x20u, c.ecx);  // 00065F11 mov [esp+0x20], ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 00065F15 mov al, byte ptr [ecx]
    Push(c, c.esi);  // 00065F17 push esi
    c.esi = R32(c.esp + 0x20u);  // 00065F18 mov esi, [esp+0x20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00065F1C movss [esp+0x0C], xmm0
    SetLow8(c.ebx, 0u);  // 00065F22 xor bl, bl
    ua = (c.eax & 0xFF);
    c.xmm[0] = c.xmm[1];  // 00065F26 movaps xmm0, xmm1
    Push(c, c.edi);  // 00065F29 push edi
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00065F2A movss [esp+0x14], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00065F30 movss [esp+0x0C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00065F36 movss [esp+0x18], xmm1
    if (ua == 0) goto loc_0006614C;  // 00065F3C jz 0x0006614C
    goto loc_00065F50;  // 00065F42 jmp 0x00065F50
loc_00065F44:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00065F44 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[1] = X86Xmm{};  // 00065F4A xorps xmm1, xmm1
    // 00065F4D lea ecx, [ecx] (filler)
loc_00065F50:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00065F50 mov dl, byte ptr [ecx]
    c.eax = (c.edx & 0xFF);  // 00065F52 movzx eax, dl
    c.ecx = c.ecx + 1u;  // 00065F55 inc ecx
    c.edi = c.eax - 0x1u;  // 00065F56 lea edi, [eax-0x01]
    ua = c.edi; ub = 0x9u;
    W32(c.esp + 0x28u, c.ecx);  // 00065F5C mov [esp+0x28], ecx
    if (ua > ub) goto loc_000660D9;  // 00065F60 jnbe 0x000660D9
    switch (R32(c.edi * 4 + 0x66198u)) {  // 00065F66 jmp [edi*4+0x66198]
    case 0x65F6Du: goto loc_00065F6D;
    case 0x65F90u: goto loc_00065F90;
    case 0x65FDBu: goto loc_00065FDB;
    case 0x660D9u: goto loc_000660D9;
    case 0x660AAu: goto loc_000660AA;
    case 0x66036u: goto loc_00066036;
    default: return Jump(c, R32(c.edi * 4 + 0x66198u));
    }
loc_00065F6D:
    Push(c, 0x10u);  // 00065F6D push 0x10
    c.eax = c.esp + 0x2Cu;  // 00065F6F lea eax, [esp+0x2C]
    c.ecx = c.ecx + 1u;  // 00065F73 inc ecx
    Push(c, c.eax);  // 00065F74 push eax
    Push(c, c.ecx);  // 00065F75 push ecx
    W32(c.esp + 0x34u, c.ecx);  // 00065F76 mov [esp+0x34], ecx
    CallAt(c, 0x001F0EE6, 0x00065F7F);  // 00065F7A call 0x001F0EE6
    c.ecx = R32(c.esp + 0x34u);  // 00065F7F mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 00065F83 add esp, 0x0C
    c.ecx = c.ecx + 1u;  // 00065F86 inc ecx
    W32(c.esp + 0x28u, c.ecx);  // 00065F87 mov [esp+0x28], ecx
    goto loc_00066106;  // 00065F8B jmp 0x00066106
loc_00065F90:
    c.edx = c.esp + 0x28u;  // 00065F90 lea edx, [esp+0x28]
    c.ecx = c.ecx + 1u;  // 00065F94 inc ecx
    Push(c, c.edx);  // 00065F95 push edx
    Push(c, c.ecx);  // 00065F96 push ecx
    W32(c.esp + 0x30u, c.ecx);  // 00065F97 mov [esp+0x30], ecx
    CallAt(c, 0x001F0EFD, 0x00065FA0);  // 00065F9B call 0x001F0EFD
    FstpF(c, c.esp + 0x3Cu);  // 00065FA0 fstp [esp+0x3C]
    c.ecx = R32(c.esp + 0x30u);  // 00065FA4 mov ecx, [esp+0x30]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00065FA8 fld [esp+0x18]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00065FAC fld [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 00065FB0 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00065FB4 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00065FB7 inc ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00065FB8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00065FBA fstp st0
    W32(c.esp + 0x28u, c.ecx);  // 00065FBC mov [esp+0x28], ecx
    W32(c.esp + 0x38u, c.eax);  // 00065FC0 mov [esp+0x38], eax
    if (!(da > db)) goto loc_00066106;  // 00065FC4 jbe 0x00066106
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00065FCA movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00065FD0 movss [esp+0x10], xmm0
    goto loc_00066106;  // 00065FD6 jmp 0x00066106
loc_00065FDB:
    c.edx = c.esp + 0x28u;  // 00065FDB lea edx, [esp+0x28]
    c.ecx = c.ecx + 1u;  // 00065FDF inc ecx
    Push(c, c.edx);  // 00065FE0 push edx
    Push(c, c.ecx);  // 00065FE1 push ecx
    W32(c.esp + 0x30u, c.ecx);  // 00065FE2 mov [esp+0x30], ecx
    CallAt(c, 0x001F0EFD, 0x00065FEB);  // 00065FE6 call 0x001F0EFD
    FstpF(c, c.esp + 0x3Cu);  // 00065FEB fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x30u);  // 00065FEF mov eax, [esp+0x30]
    c.ecx = c.esp + 0x30u;  // 00065FF3 lea ecx, [esp+0x30]
    c.eax = c.eax + 1u;  // 00065FF7 inc eax
    Push(c, c.ecx);  // 00065FF8 push ecx
    Push(c, c.eax);  // 00065FF9 push eax
    W32(c.esp + 0x38u, c.eax);  // 00065FFA mov [esp+0x38], eax
    CallAt(c, 0x001F0EFD, 0x00066003);  // 00065FFE call 0x001F0EFD
    FstpF(c, c.esp + 0x48u);  // 00066003 fstp [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 00066007 mov ecx, [esp+0x38]
    x87_push(c, double(F(c.esp + 0x20u)));  // 0006600B fld [esp+0x20]
    x87_push(c, double(F(c.esp + 0x48u)));  // 0006600F fld [esp+0x48]
    c.esp = c.esp + 0x10u;  // 00066013 add esp, 0x10
    c.ecx = c.ecx + 1u;  // 00066016 inc ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00066017 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00066019 fstp st0
    W32(c.esp + 0x28u, c.ecx);  // 0006601B mov [esp+0x28], ecx
    if (!(da > db)) goto loc_00066106;  // 0006601F jbe 0x00066106
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00066025 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0006602B movss [esp+0x10], xmm0
    goto loc_00066106;  // 00066031 jmp 0x00066106
loc_00066036:
    if ((c.ebx & 0xFF) != 0) {  // 00066038 jz 0x00066070
        c.eax = R32(c.esi + 0x38u);  // 0006603A mov eax, [esi+0x38]
        c.edx = (c.ebx & 0xFF);  // 0006603D movzx edx, bl
        c.edx = c.edx - c.eax;  // 00066040 sub edx, eax
        c.eax = R32(c.esi + 0x28u);  // 00066042 mov eax, [esi+0x28]
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 00066045 imul edx, edx, 0x1C
        c.ebx = R32(c.eax + c.edx * 1 + 0x18u);  // 00066048 mov ebx, [eax+edx*1+0x18]
        c.edi = R32(c.eax + c.edx * 1 + 0x8u);  // 0006604C mov edi, [eax+edx*1+0x08]
        c.eax = c.eax + c.edx;  // 00066050 add eax, edx
        c.edx = R32(c.eax + 0x10u);  // 00066052 mov edx, [eax+0x10]
        c.edx = c.edx - c.ebx;  // 00066055 sub edx, ebx
        c.edx = c.edx + c.edi;  // 00066057 add edx, edi
        c.xmm[2].f[0] = float(int32_t(c.edx));  // 00066059 cvtsi2ss xmm2, edx
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 0006605D mulss xmm2, [esp+0x34]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00066063 addss xmm2, xmm0
        W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00066067 movss [esp+0x0C], xmm2
        c.xmm[0] = c.xmm[2];  // 0006606D movaps xmm0, xmm2
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00066075 jbe 0x0006607D
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00066077 movss [esp+0x14], xmm0
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x30u)));  // 0006607D cvtsi2ss xmm0, [esi+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00066082 mulss xmm0, [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 00066088 addss xmm0, [esp+0x18]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0006608E movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00066094 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0006609A movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000660A0 movss [esp+0x10], xmm0
    SetLow8(c.ebx, 0u);  // 000660A6 xor bl, bl
    goto loc_00066106;  // 000660A8 jmp 0x00066106
loc_000660AA:
    c.eax = R32(c.esi + 0x38u);  // 000660AA mov eax, [esi+0x38]
    c.edx = R32(c.esi + 0x28u);  // 000660AD mov edx, [esi+0x28]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 000660B0 imul eax, eax, 0x1C
    c.edx = c.edx - c.eax;  // 000660B3 sub edx, eax
    c.eax = R32(c.edx + 0x398u);  // 000660B5 mov eax, [edx+0x398]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(c.edx + 0x398u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000660BD fild [edx+0x398]
    if (int32_t(ua) < 0) {  // 000660C3 jnl 0x000660CB
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660C5 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660CB fmul [esp+0x34]
    SetLow8(c.ebx, 0x20u);  // 000660CF mov bl, 0x20
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660D1 fmul [0x007BD0C8]
    goto loc_000660FE;  // 000660D7 jmp 0x000660FE
loc_000660D9:
    c.eax = c.eax - R32(c.esi + 0x38u);  // 000660D9 sub eax, [esi+0x38]
    c.edi = R32(c.esi + 0x28u);  // 000660DC mov edi, [esi+0x28]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 000660DF imul eax, eax, 0x1C
    c.eax = R32(c.eax + c.edi * 1 + 0x18u);  // 000660E2 mov eax, [eax+edi*1+0x18]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 000660E8 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000660EC fild [esp+0x1C]
    if (int32_t(ua) < 0) {  // 000660F0 jnl 0x000660F8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660F2 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660F8 fmul [esp+0x34]
    SetLow8(c.ebx, (c.edx & 0xFF));  // 000660FC mov bl, dl
loc_000660FE:
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000660FE fadd [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00066102 fstp [esp+0x0C]
loc_00066106:
    if (uint32_t(R8(c.ecx)) != 0x0u) goto loc_00065F44;  // 00066109 jnz 0x00065F44
    if ((c.ebx & 0xFF) != 0) {  // 00066111 jz 0x00066146
        c.edx = R32(c.esi + 0x28u);  // 00066113 mov edx, [esi+0x28]
        c.ecx = (c.ebx & 0xFF);  // 00066116 movzx ecx, bl
        c.ecx = c.ecx - R32(c.esi + 0x38u);  // 00066119 sub ecx, [esi+0x38]
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0006611C imul ecx, ecx, 0x1C
        c.edi = R32(c.ecx + c.edx * 1 + 0x18u);  // 0006611F mov edi, [ecx+edx*1+0x18]
        c.eax = c.ecx + c.edx * 1;  // 00066123 lea eax, [ecx+edx*1]
        c.ecx = R32(c.eax + 0x10u);  // 00066126 mov ecx, [eax+0x10]
        c.edx = R32(c.eax + 0x8u);  // 00066129 mov edx, [eax+0x08]
        c.ecx = c.ecx - c.edi;  // 0006612C sub ecx, edi
        c.ecx = c.ecx + c.edx;  // 0006612E add ecx, edx
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00066130 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00066134 mulss xmm0, [esp+0x34]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0006613A addss xmm0, [esp+0x0C]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00066140 movss [esp+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00066146 movss xmm0, dword ptr [esp+0x0C]
loc_0006614C:
    c.edi = R32(c.esp + 0x2Cu);  // 0006614C mov edi, [esp+0x2C]
    if (c.edi != 0) {  // 00066152 jz 0x00066176
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 00066154 movss xmm1, dword ptr [esp+0x14]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0006615D movss [esp+0x38], xmm0
        if (!(fa > fb)) {  // 00066163 jnbe 0x0006616B
            W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00066165 movss [esp+0x38], xmm1
        }
        x87_push(c, double(F(c.esp + 0x38u)));  // 0006616B fld [esp+0x38]
        CallAt(c, 0x001F0BF4, 0x00066174);  // 0006616F call 0x001F0BF4
        W32(c.edi, c.eax);  // 00066174 mov [edi], eax
    }
    c.edi = R32(c.esp + 0x30u);  // 00066176 mov edi, [esp+0x30]
    if (c.edi != 0) {  // 0006617C jz 0x00066190
        { uint32_t ea = (uint32_t)(c.esi + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006617E fild [esi+0x30]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00066181 fmul [esp+0x10]
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00066185 fadd [esp+0x18]
        CallAt(c, 0x001F0BF4, 0x0006618E);  // 00066189 call 0x001F0BF4
        W32(c.edi, c.eax);  // 0006618E mov [edi], eax
    }
    c.edi = Pop(c);  // 00066190 pop edi
    c.esi = Pop(c);  // 00066191 pop esi
    c.ebx = Pop(c);  // 00066192 pop ebx
    c.esp = c.esp + 0x14u;  // 00066193 add esp, 0x14
    return Ret(c);  // 00066196 ret
}

// nglMeasureText (000662C0)
// text measured at a size: formatted into 0x400 bytes of the game's frame (vsprintf 0x1eea95, the arguments after
// `fmt` at `va`), then by nglGetTextExtent (0x65f00: font, text, width out, height out, x and y scale). Returns its eax
void nglMeasureText(X86Context& c) {
    c.ecx = R32(c.esp + 0x10u);  // 000662C0 mov ecx, [esp+0x10]
    c.esp = c.esp - 0x400u;  // 000662C4 sub esp, 0x400
    c.eax = c.esp + 0x414u;  // 000662CA lea eax, [esp+0x414]
    Push(c, c.eax);  // 000662D1 push eax
    Push(c, c.ecx);  // 000662D2 push ecx
    c.edx = c.esp + 0x8u;  // 000662D3 lea edx, [esp+0x08]
    Push(c, c.edx);  // 000662D7 push edx
    CallAt(c, 0x001EEA95, 0x000662DD);  // 000662D8 call 0x001EEA95
    c.eax = R32(c.esp + 0x418u);  // 000662DD mov eax, [esp+0x418]
    c.ecx = R32(c.esp + 0x414u);  // 000662E4 mov ecx, [esp+0x414]
    Push(c, 0x3F800000u);  // 000662EB push 0x3F800000
    Push(c, 0x3F800000u);  // 000662F0 push 0x3F800000
    Push(c, c.eax);  // 000662F5 push eax
    c.eax = R32(c.esp + 0x41Cu);  // 000662F6 mov eax, [esp+0x41C]
    Push(c, c.ecx);  // 000662FD push ecx
    c.edx = c.esp + 0x1Cu;  // 000662FE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00066302 push edx
    Push(c, c.eax);  // 00066303 push eax
    CallAt(c, 0x00065F00, 0x00066309);  // 00066304 call 0x00065F00
    c.esp = c.esp + 0x424u;  // 00066309 add esp, 0x424
    return Ret(c);  // 0006630F ret
}

// nglMeasureText_00066310 (00066310)
// text measured at a size: formatted into 0x400 bytes of the game's frame (vsprintf 0x1eea95, the arguments after
// `fmt` at `va`), then by nglGetTextExtent (0x65f00: font, text, width out, height out, x and y scale). Returns its eax
void nglMeasureText_00066310(X86Context& c) {
    c.ecx = R32(c.esp + 0x18u);  // 00066310 mov ecx, [esp+0x18]
    c.esp = c.esp - 0x400u;  // 00066314 sub esp, 0x400
    c.eax = c.esp + 0x41Cu;  // 0006631A lea eax, [esp+0x41C]
    Push(c, c.eax);  // 00066321 push eax
    Push(c, c.ecx);  // 00066322 push ecx
    c.edx = c.esp + 0x8u;  // 00066323 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00066327 push edx
    CallAt(c, 0x001EEA95, 0x0006632D);  // 00066328 call 0x001EEA95
    c.eax = R32(c.esp + 0x420u);  // 0006632D mov eax, [esp+0x420]
    c.ecx = R32(c.esp + 0x41Cu);  // 00066334 mov ecx, [esp+0x41C]
    c.edx = R32(c.esp + 0x418u);  // 0006633B mov edx, [esp+0x418]
    Push(c, c.eax);  // 00066342 push eax
    c.eax = R32(c.esp + 0x418u);  // 00066343 mov eax, [esp+0x418]
    Push(c, c.ecx);  // 0006634A push ecx
    Push(c, c.edx);  // 0006634B push edx
    c.edx = R32(c.esp + 0x41Cu);  // 0006634C mov edx, [esp+0x41C]
    Push(c, c.eax);  // 00066353 push eax
    c.ecx = c.esp + 0x1Cu;  // 00066354 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00066358 push ecx
    Push(c, c.edx);  // 00066359 push edx
    CallAt(c, 0x00065F00, 0x0006635F);  // 0006635A call 0x00065F00
    c.esp = c.esp + 0x424u;  // 0006635F add esp, 0x424
    return Ret(c);  // 00066365 ret
}

// nglListAddTextf (00066490)
// nglListAddTextf: the format (8th argument) printed with the arguments after it into a 1 KB buffer, then added as
// nglListAddText (font, buffer, the six arguments between)
void nglListAddTextf(X86Context& c) {
    c.ecx = R32(c.esp + 0x20u);  // 00066490 mov ecx, [esp+0x20]
    c.esp = c.esp - 0x400u;  // 00066494 sub esp, 0x400
    c.eax = c.esp + 0x424u;  // 0006649A lea eax, [esp+0x424]
    Push(c, c.eax);  // 000664A1 push eax
    Push(c, c.ecx);  // 000664A2 push ecx
    c.edx = c.esp + 0x8u;  // 000664A3 lea edx, [esp+0x08]
    Push(c, c.edx);  // 000664A7 push edx
    CallAt(c, 0x001EEA95, 0x000664AD);  // 000664A8 call 0x001EEA95
    c.eax = R32(c.esp + 0x428u);  // 000664AD mov eax, [esp+0x428]
    c.ecx = R32(c.esp + 0x424u);  // 000664B4 mov ecx, [esp+0x424]
    c.edx = R32(c.esp + 0x420u);  // 000664BB mov edx, [esp+0x420]
    Push(c, c.eax);  // 000664C2 push eax
    c.eax = R32(c.esp + 0x420u);  // 000664C3 mov eax, [esp+0x420]
    Push(c, c.ecx);  // 000664CA push ecx
    c.ecx = R32(c.esp + 0x420u);  // 000664CB mov ecx, [esp+0x420]
    Push(c, c.edx);  // 000664D2 push edx
    c.edx = R32(c.esp + 0x420u);  // 000664D3 mov edx, [esp+0x420]
    Push(c, c.eax);  // 000664DA push eax
    Push(c, c.ecx);  // 000664DB push ecx
    c.ecx = R32(c.esp + 0x424u);  // 000664DC mov ecx, [esp+0x424]
    Push(c, c.edx);  // 000664E3 push edx
    c.eax = c.esp + 0x24u;  // 000664E4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 000664E8 push eax
    Push(c, c.ecx);  // 000664E9 push ecx
    CallAt(c, 0x000661C0, 0x000664EF);  // 000664EA call 0x000661C0
    c.esp = c.esp + 0x42Cu;  // 000664EF add esp, 0x42C
    return Ret(c);  // 000664F5 ret
}

// nglLockVertexBuffer (00066940)
// a vertex buffer (ecx; its D3D buffer at +8) locked (0x3ebb30, stdcall (buffer, 0x20)). Returns the address of
// byte `offset`
void nglLockVertexBuffer(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8u);  // 00066940 mov ecx, [ecx+0x08]
    Push(c, 0x20u);  // 00066943 push 0x20
    Push(c, c.ecx);  // 00066945 push ecx
    CallAt(c, 0x003EBB30, 0x0006694B);  // 00066946 call 0x003EBB30
    c.eax = c.eax + R32(c.esp + 0x4u);  // 0006694B add eax, [esp+0x04]
    return Ret(c, 0x8);  // 0006694F ret 0x08
}

// Func_00066960 (00066960)
void Func_00066960(X86Context& c) {
    return Ret(c);  // 00066960 ret
}

// Func_00066A10 (00066A10)
// the vertex buffer in ecx: its D3D buffer (+8)
void Func_00066A10(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 00066A10 mov eax, [ecx+0x08]
    return Ret(c);  // 00066A13 ret
}

// nglMeshBuilder_SetBounds (00066A40)
// the mesh being built's (0x00902920) bounding sphere: its center (four words) at +0x20 and radius at +0x30, and
// the same into each of its sections (+8 the count, +0xc the list of 8-byte entries, the section at +4: center at
// +0x10, radius at +0x20). Returns the count of sections
void nglMeshBuilder_SetBounds(X86Context& c) {
    c.eax = R32(0x902920u);  // 00066A40 mov eax, [0x00902920]
    c.edx = R32(c.esp + 0x4u);  // 00066A45 mov edx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00066A49 movss xmm0, dword ptr [esp+0x08]
    c.eax = c.eax + 0x20u;  // 00066A4F add eax, 0x20
    Push(c, c.esi);  // 00066A52 push esi
    c.ecx = c.edx;  // 00066A53 mov ecx, edx
    c.esi = R32(c.ecx);  // 00066A55 mov esi, [ecx]
    W32(c.eax, c.esi);  // 00066A57 mov [eax], esi
    c.esi = R32(c.ecx + 0x4u);  // 00066A59 mov esi, [ecx+0x04]
    W32(c.eax + 0x4u, c.esi);  // 00066A5C mov [eax+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 00066A5F mov esi, [ecx+0x08]
    W32(c.eax + 0x8u, c.esi);  // 00066A62 mov [eax+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 00066A65 mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 00066A68 mov [eax+0x0C], ecx
    c.eax = R32(0x902920u);  // 00066A6B mov eax, [0x00902920]
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 00066A70 movss [eax+0x30], xmm0
    c.ecx = R32(0x902920u);  // 00066A75 mov ecx, [0x00902920]
    c.esi = R32(c.ecx + 0x8u);  // 00066A7B mov esi, [ecx+0x08]
    c.eax = 0u;  // 00066A7E xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_00066AC8;  // 00066A82 jbe 0x00066AC8
    Push(c, c.edi);  // 00066A84 push edi
loc_00066A85:
    c.ecx = R32(c.ecx + 0xCu);  // 00066A85 mov ecx, [ecx+0x0C]
    c.ecx = R32(c.ecx + c.eax * 8 + 0x4u);  // 00066A88 mov ecx, [ecx+eax*8+0x04]
    c.ecx = c.ecx + 0x10u;  // 00066A8C add ecx, 0x10
    c.esi = c.edx;  // 00066A8F mov esi, edx
    c.edi = R32(c.esi);  // 00066A91 mov edi, [esi]
    W32(c.ecx, c.edi);  // 00066A93 mov [ecx], edi
    c.edi = R32(c.esi + 0x4u);  // 00066A95 mov edi, [esi+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 00066A98 mov [ecx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 00066A9B mov edi, [esi+0x08]
    W32(c.ecx + 0x8u, c.edi);  // 00066A9E mov [ecx+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 00066AA1 mov esi, [esi+0x0C]
    W32(c.ecx + 0xCu, c.esi);  // 00066AA4 mov [ecx+0x0C], esi
    c.ecx = R32(0x902920u);  // 00066AA7 mov ecx, [0x00902920]
    c.ecx = R32(c.ecx + 0xCu);  // 00066AAD mov ecx, [ecx+0x0C]
    c.ecx = R32(c.ecx + c.eax * 8 + 0x4u);  // 00066AB0 mov ecx, [ecx+eax*8+0x04]
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 00066AB4 movss [ecx+0x20], xmm0
    c.ecx = R32(0x902920u);  // 00066AB9 mov ecx, [0x00902920]
    c.esi = R32(c.ecx + 0x8u);  // 00066ABF mov esi, [ecx+0x08]
    c.eax = c.eax + 1u;  // 00066AC2 inc eax
    if (c.eax < c.esi) goto loc_00066A85;  // 00066AC5 jb 0x00066A85
    c.edi = Pop(c);  // 00066AC7 pop edi
loc_00066AC8:
    c.esi = Pop(c);  // 00066AC8 pop esi
    return Ret(c);  // 00066AC9 ret
}

// ArenaAllocWrapper (00066AD0)
// the arenas' allocations (size, align; cdecl): the scene arena 0x009025a8, the GPU frame arena 0x00903c50, the
// scratch frame arena 0x00903c34. eax the address, ecx the size, edx the arena's new next
void ArenaAllocWrapper(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00066AD0 mov ecx, [esp+0x08]
    c.eax = R32(0x903C50u);  // 00066AD4 mov eax, [0x00903C50]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00066AD9 lea eax, [eax+ecx*1-0x01]
    c.ecx = c.ecx - 1u;  // 00066ADD dec ecx
    c.ecx = ~c.ecx;  // 00066ADE not ecx
    c.eax = c.eax & c.ecx;  // 00066AE0 and eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00066AE2 mov ecx, [esp+0x04]
    c.edx = c.eax + c.ecx * 1;  // 00066AE6 lea edx, [eax+ecx*1]
    W32(0x903C50u, c.edx);  // 00066AE9 mov [0x00903C50], edx
    return Ret(c);  // 00066AEF ret
}

// nglDynamicVB_EndFrame (00066F20)
// the dynamic vertex buffer's frame end (ecx the buffer): its counts (+0x20..+0x2c) cleared, its half (+0x30)
// flipped, and the buffer at +0x38 unlocked
void nglDynamicVB_EndFrame(X86Context& c) {
    c.eax = 0u;  // 00066F20 xor eax, eax
    W32(c.ecx + 0x24u, c.eax);  // 00066F22 mov [ecx+0x24], eax
    W32(c.ecx + 0x28u, c.eax);  // 00066F25 mov [ecx+0x28], eax
    W32(c.ecx + 0x20u, c.eax);  // 00066F28 mov [ecx+0x20], eax
    W32(c.ecx + 0x2Cu, c.eax);  // 00066F2B mov [ecx+0x2C], eax
    W32(c.ecx + 0x30u, R32(c.ecx + 0x30u) ^ 0x1u);  // 00066F2E xor dword ptr [ecx+0x30], 0x01
    c.ecx = c.ecx + 0x38u;  // 00066F32 add ecx, 0x38
    return Jump(c, 0x00066960);  // 00066F35 jmp 0x00066960
}

// nglFindMesh (00067450)
// a mesh by name, from the mesh manager (0x00902a80, vtable +8)
void nglFindMesh(X86Context& c) {
    c.ecx = R32(0x902A80u);  // 00067450 mov ecx, [0x00902A80]
    c.edx = R32(c.esp + 0x4u);  // 00067456 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0006745A mov eax, [ecx]
    Push(c, c.edx);  // 0006745C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x00067460);  // 0006745D call [eax+0x08]
    return Ret(c);  // 00067460 ret
}

// nglMeshFileFirstMesh (00067470)
void nglMeshFileFirstMesh(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00067470 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00067476 jz 0x0006747F
        c.eax = R32(c.eax + 0x138u);  // 00067478 mov eax, [eax+0x138]
        return Ret(c);  // 0006747E ret
    }
    c.eax = 0u;  // 0006747F xor eax, eax
    return Ret(c);  // 00067481 ret
}

// nglMeshNext (000674B0)
// the next mesh of a mesh file's list (+0x38), and a mesh file's first (+0x138); none for none
void nglMeshNext(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000674B0 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 000674B6 jnz 0x000674B9
        return Ret(c);  // 000674B8 ret
    }
    c.eax = R32(c.eax + 0x38u);  // 000674B9 mov eax, [eax+0x38]
    return Ret(c);  // 000674BC ret
}

// nglFindMeshPreferFile (000674C0)
// nglFindMeshPreferFile: a mesh by its 32-byte name (`key`): first among the file's meshes (+0x138, each +0 its name,
// +0x38 the next), else from the mesh manager (0x00902a80, its vtable +8 find, thiscall). Returns the mesh
void nglFindMeshPreferFile(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 000674C0 mov eax, [esp+0x08]
    c.eax = R32(c.eax + 0x138u);  // 000674C4 mov eax, [eax+0x138]
    ua = c.eax;
    Push(c, c.ebx);  // 000674CC push ebx
    Push(c, c.esi);  // 000674CD push esi
    Push(c, c.edi);  // 000674CE push edi
    c.edi = R32(c.esp + 0x10u);  // 000674CF mov edi, [esp+0x10]
    if (ua == 0) goto loc_000674FB;  // 000674D3 jz 0x000674FB
loc_000674D5:
    c.esi = R32(c.eax);  // 000674D5 mov esi, [eax]
    c.edx = 0u;  // 000674D7 xor edx, edx
    c.ecx = c.edi;  // 000674D9 mov ecx, edi
    c.esi = c.esi - c.edi;  // 000674DB sub esi, edi
    // 000674DD lea ecx, [ecx] (filler)
loc_000674E0:
    c.ebx = R32(c.esi + c.ecx * 1);  // 000674E0 mov ebx, [esi+ecx*1]
    if (c.ebx == R32(c.ecx)) {  // 000674E5 jnz 0x000674F4
        c.edx = c.edx + 1u;  // 000674E7 inc edx
        c.ecx = c.ecx + 0x4u;  // 000674E8 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_000674E0;  // 000674EE jl 0x000674E0
        c.edi = Pop(c);  // 000674F0 pop edi
        c.esi = Pop(c);  // 000674F1 pop esi
        c.ebx = Pop(c);  // 000674F2 pop ebx
        return Ret(c);  // 000674F3 ret
    }
    c.eax = R32(c.eax + 0x38u);  // 000674F4 mov eax, [eax+0x38]
    if (c.eax != 0) goto loc_000674D5;  // 000674F9 jnz 0x000674D5
loc_000674FB:
    c.ecx = R32(0x902A80u);  // 000674FB mov ecx, [0x00902A80]
    c.edx = R32(c.ecx);  // 00067501 mov edx, [ecx]
    Push(c, c.edi);  // 00067503 push edi
    CallAt(c, R32(c.edx + 0x8u), 0x00067507);  // 00067504 call [edx+0x08]
    c.edi = Pop(c);  // 00067507 pop edi
    c.esi = Pop(c);  // 00067508 pop esi
    c.ebx = Pop(c);  // 00067509 pop ebx
    return Ret(c);  // 0006750A ret
}

// nglMeshFileFindMesh (00067510)
// a mesh of a mesh file by its 32-byte key: the file's mesh list (+0x13c, each node's key at its +0, the next at
// +0xc) searched. Returns the node, 0 when none matches
void nglMeshFileFindMesh(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 00067510 mov eax, [esp+0x08]
    c.eax = R32(c.eax + 0x13Cu);  // 00067514 mov eax, [eax+0x13C]
    ua = c.eax;
    Push(c, c.ebx);  // 0006751C push ebx
    Push(c, c.esi);  // 0006751D push esi
    Push(c, c.edi);  // 0006751E push edi
    if (ua == 0) goto loc_0006754B;  // 0006751F jz 0x0006754B
    c.edi = R32(c.esp + 0x10u);  // 00067521 mov edi, [esp+0x10]
loc_00067525:
    c.esi = R32(c.eax);  // 00067525 mov esi, [eax]
    c.edx = 0u;  // 00067527 xor edx, edx
    c.ecx = c.edi;  // 00067529 mov ecx, edi
    c.esi = c.esi - c.edi;  // 0006752B sub esi, edi
    // 0006752D lea ecx, [ecx] (filler)
loc_00067530:
    c.ebx = R32(c.esi + c.ecx * 1);  // 00067530 mov ebx, [esi+ecx*1]
    if (c.ebx == R32(c.ecx)) {  // 00067535 jnz 0x00067544
        c.edx = c.edx + 1u;  // 00067537 inc edx
        c.ecx = c.ecx + 0x4u;  // 00067538 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_00067530;  // 0006753E jl 0x00067530
        c.edi = Pop(c);  // 00067540 pop edi
        c.esi = Pop(c);  // 00067541 pop esi
        c.ebx = Pop(c);  // 00067542 pop ebx
        return Ret(c);  // 00067543 ret
    }
    c.eax = R32(c.eax + 0xCu);  // 00067544 mov eax, [eax+0x0C]
    if (c.eax != 0) goto loc_00067525;  // 00067549 jnz 0x00067525
loc_0006754B:
    c.edi = Pop(c);  // 0006754B pop edi
    c.esi = Pop(c);  // 0006754C pop esi
    c.eax = 0u;  // 0006754D xor eax, eax
    c.ebx = Pop(c);  // 0006754F pop ebx
    return Ret(c);  // 00067550 ret
}

// nglSwapRedBlue (0007B220)
// a palette's red and blue swapped in each of its `count` 4-byte entries
void nglSwapRedBlue(X86Context& c) {
    Push(c, c.esi);  // 0007B220 push esi
    c.esi = R32(c.esp + 0xCu);  // 0007B221 mov esi, [esp+0x0C]
    c.eax = 0u;  // 0007B225 xor eax, eax
    if (int32_t(c.esi) == 0) goto loc_0007B244;  // 0007B229 jbe 0x0007B244
    c.ecx = R32(c.esp + 0x8u);  // 0007B22B mov ecx, [esp+0x08]
    Push(c, c.ebx);  // 0007B22F push ebx
loc_0007B230:
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 4)));  // 0007B230 mov dl, byte ptr [ecx+eax*4]
    SetLow8(c.ebx, uint32_t(R8(c.ecx + c.eax * 4 + 0x2u)));  // 0007B233 mov bl, byte ptr [ecx+eax*4+0x02]
    W8(c.ecx + c.eax * 4, uint8_t((c.ebx & 0xFF)));  // 0007B237 mov byte ptr [ecx+eax*4], bl
    W8(c.ecx + c.eax * 4 + 0x2u, uint8_t((c.edx & 0xFF)));  // 0007B23A mov byte ptr [ecx+eax*4+0x02], dl
    c.eax = c.eax + 1u;  // 0007B23E inc eax
    if (c.eax < c.esi) goto loc_0007B230;  // 0007B241 jb 0x0007B230
    c.ebx = Pop(c);  // 0007B243 pop ebx
loc_0007B244:
    c.esi = Pop(c);  // 0007B244 pop esi
    return Ret(c);  // 0007B245 ret
}

// nglQuadBatch_Reserve (0009D200)
// room for `count` more quads in the quad batch (used 0x00909f48, room 0x00909f34): with no room the current vertex
// buffer (0x00909f20, by 0x00909f2c) is unlocked, the batch marked full (0x00909f44) and 0 returned; otherwise the
// count is kept (0x00909f30) and the write pointer (0x00909f3c) returned
void nglQuadBatch_Reserve(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009D200 mov eax, [esp+0x04]
    c.ecx = R32(0x909F48u);  // 0009D204 mov ecx, [0x00909F48]
    c.edx = R32(0x909F34u);  // 0009D20A mov edx, [0x00909F34]
    c.ecx = c.ecx + c.eax;  // 0009D210 add ecx, eax
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 0009D214 jle 0x0009D235
        c.edx = R32(0x909F2Cu);  // 0009D216 mov edx, [0x00909F2C]
        c.ecx = R32(c.edx * 4 + 0x909F20u);  // 0009D21C mov ecx, [edx*4+0x909F20]
        CallAt(c, 0x00066960, 0x0009D228);  // 0009D223 call 0x00066960
        W32(0x909F44u, 0x1u);  // 0009D228 mov dword ptr [0x00909F44], 0x01
        c.eax = 0u;  // 0009D232 xor eax, eax
        return Ret(c);  // 0009D234 ret
    }
    W32(0x909F30u, c.eax);  // 0009D235 mov [0x00909F30], eax
    c.eax = R32(0x909F3Cu);  // 0009D23A mov eax, [0x00909F3C]
    return Ret(c);  // 0009D23F ret
}

// nglVertexWriter_ClearSlot (002A8CF0)
void nglVertexWriter_ClearSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002A8CF0 mov eax, [esp+0x04]
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);  // 002A8CF4 mov dword ptr [ecx+eax*4+0x04], 0x00
    return Ret(c, 0x4);  // 002A8CFC ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00045640) { decomp::exact::nglAdvanceShaderTime(ctx); }
DECOMP_FUNC(000456F0) { decomp::exact::nglGetSceneFogColor(ctx); }
DECOMP_FUNC(00046CA0) { decomp::exact::nglListAddTranslucent(ctx); }
DECOMP_FUNC(00046CD0) { decomp::exact::nglListAddNode(ctx); }
DECOMP_FUNC(00046D50) { decomp::exact::nglStateCache_SetFogEnable(ctx); }
DECOMP_FUNC(00046DF0) { decomp::exact::nglNode_ViewDepth(ctx); }
DECOMP_FUNC(00047DC0) { decomp::exact::StateCacheSetter(ctx); }
DECOMP_FUNC(00047DF0) { decomp::exact::StateCacheSetter_00047DF0(ctx); }
DECOMP_FUNC(00065F00) { decomp::exact::nglGetTextExtent(ctx); }
DECOMP_FUNC(000662C0) { decomp::exact::nglMeasureText(ctx); }
DECOMP_FUNC(00066310) { decomp::exact::nglMeasureText_00066310(ctx); }
DECOMP_FUNC(00066490) { decomp::exact::nglListAddTextf(ctx); }
DECOMP_FUNC(00066940) { decomp::exact::nglLockVertexBuffer(ctx); }
DECOMP_FUNC(00066960) { decomp::exact::Func_00066960(ctx); }
DECOMP_FUNC(00066A10) { decomp::exact::Func_00066A10(ctx); }
DECOMP_FUNC(00066A40) { decomp::exact::nglMeshBuilder_SetBounds(ctx); }
DECOMP_FUNC(00066AD0) { decomp::exact::ArenaAllocWrapper(ctx); }
DECOMP_FUNC(00066F20) { decomp::exact::nglDynamicVB_EndFrame(ctx); }
DECOMP_FUNC(00067450) { decomp::exact::nglFindMesh(ctx); }
DECOMP_FUNC(00067470) { decomp::exact::nglMeshFileFirstMesh(ctx); }
DECOMP_FUNC(000674B0) { decomp::exact::nglMeshNext(ctx); }
DECOMP_FUNC(000674C0) { decomp::exact::nglFindMeshPreferFile(ctx); }
DECOMP_FUNC(00067510) { decomp::exact::nglMeshFileFindMesh(ctx); }
DECOMP_FUNC(0007B220) { decomp::exact::nglSwapRedBlue(ctx); }
DECOMP_FUNC(0009D200) { decomp::exact::nglQuadBatch_Reserve(ctx); }
DECOMP_FUNC(002A8CF0) { decomp::exact::nglVertexWriter_ClearSlot(ctx); }
