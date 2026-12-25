// collision / phys, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// Ragdoll_CreateBodies (0022A590): (ret 0xC) a ragdoll's 8 bodies made from the skeleton's bones: box mass and inertia of each, position and rotation, and the joint to its parent bone (PhysWorld_AllocConstraint28c) with its limits
void Ragdoll_CreateBodies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0022A590 push ebp
    c.ebp = c.esp;  // 0022A591 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022A593 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x244u;  // 0022A596 sub esp, 0x244
    c.eax = R32(c.ebp + 0xCu);  // 0022A59C mov eax, [ebp+0x0C]
    ua = c.eax;
    Push(c, c.ebx);  // 0022A5A1 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0022A5A2 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0022A5A5 push esi
    Push(c, c.edi);  // 0022A5A6 push edi
    if (ua != 0) {  // 0022A5A7 jz 0x0022A5AF
        W32(c.ebx + 0x420u, c.eax);  // 0022A5A9 mov [ebx+0x420], eax
    }
    if ((uint32_t(R8(c.ebx + 0x450u)) & 0x1u) != 0) {  // 0022A5B6 jz 0x0022A5D7
        c.eax = R32(c.ebx + 0x450u);  // 0022A5B8 mov eax, [ebx+0x450]
        c.eax = c.eax | 0x2u;  // 0022A5BE or eax, 0x02
        c.ecx = c.ebx;  // 0022A5C1 mov ecx, ebx
        W32(c.ebx + 0x450u, c.eax);  // 0022A5C3 mov [ebx+0x450], eax
        CallAt(c, 0x00231710, 0x0022A5CE);  // 0022A5C9 call 0x00231710
        c.edi = Pop(c);  // 0022A5CE pop edi
        c.esi = Pop(c);  // 0022A5CF pop esi
        c.ebx = Pop(c);  // 0022A5D0 pop ebx
        c.esp = c.ebp;  // 0022A5D1 mov esp, ebp
        c.ebp = Pop(c);  // 0022A5D3 pop ebp
        return Ret(c, 0xC);  // 0022A5D4 ret 0x0C
    }
    c.eax = R32(c.ebx + 0x440u);  // 0022A5D7 mov eax, [ebx+0x440]
    c.ecx = R32(c.eax + 0x22Cu);  // 0022A5DD mov ecx, [eax+0x22C]
    c.eax = R32(c.ecx + 0x38u);  // 0022A5E3 mov eax, [ecx+0x38]
    c.edx = c.eax;  // 0022A5E6 mov edx, eax
    c.ecx = R32(c.edx);  // 0022A5E8 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 0022A5EA mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022A5EE mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0022A5F1 mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022A5F5 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022A5F8 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0022A5FB mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.ecx);  // 0022A5FF mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A603 movaps xmm0, [esp+0x10]
    c.ecx = c.eax + 0x10u;  // 0022A608 lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 0022A60B mov edx, ecx
    c.esi = R32(c.edx);  // 0022A60D mov esi, [edx]
    W32(c.esp + 0x50u, c.esi);  // 0022A60F mov [esp+0x50], esi
    c.esi = R32(c.edx + 0x4u);  // 0022A613 mov esi, [edx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 0022A616 mov [esp+0x54], esi
    c.esi = R32(c.edx + 0x8u);  // 0022A61A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022A61D mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 0022A620 mov [esp+0x5C], edx
    c.edx = R32(c.eax);  // 0022A624 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0022A626 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 0022A62A mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0022A62D mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0022A631 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022A634 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0022A637 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0022A63B mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 0022A63D mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022A641 mov eax, [ecx+0x04]
    W32(c.esp + 0x58u, c.esi);  // 0022A644 mov [esp+0x58], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A648 movaps xmm1, [esp+0x50]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0022A64D subps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0022A650 movss xmm0, dword ptr [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022A658 movaps [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A65D movaps xmm1, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 0022A662 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022A666 mov edx, [ecx+0x08]
    W32(c.esp + 0x54u, c.eax);  // 0022A669 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022A66D mov eax, [ecx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022A670 shufps xmm0, xmm0, 0x00
    W32(c.esp + 0x58u, c.edx);  // 0022A674 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0022A678 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A67C movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022A681 addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A684 movaps [esp+0x110], xmm0
    c.xmm[1] = c.xmm[2];  // 0022A68C movaps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022A68F mulps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0022A692 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBF8u);  // 0022A698 addss xmm0, [0x0083EBF8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0022A6A0 movss [esp+0x30], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A6A6 movaps xmm2, [esp+0x30]
    LoadSS(c, 0, R32(0x83EC18u));  // 0022A6AB movss xmm0, dword ptr [0x0083EC18]
    c.edx = c.esp + 0x7Cu;  // 0022A6B3 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0022A6B7 push edx
    c.eax = c.esp + 0x134u;  // 0022A6B8 lea eax, [esp+0x134]
    c.ecx = c.esp + 0x34u;  // 0022A6BF lea ecx, [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022A6C3 movaps [esp+0x64], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0022A6C8 movss xmm1, dword ptr [esp+0x40]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022A6CE shufps xmm0, xmm0, 0x00
    Push(c, c.eax);  // 0022A6D2 push eax
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022A6D3 mulps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022A6D6 movups [ecx], xmm2
    Push(c, c.ecx);  // 0022A6D9 push ecx
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0022A6DA movss [esp+0x48], xmm1
    CallAt(c, 0x000BB280, 0x0022A6E5);  // 0022A6E0 call 0x000BB280
    c.eax = R32(c.ebx + 0x420u);  // 0022A6E5 mov eax, [ebx+0x420]
    c.edx = R32(c.eax + 0x20u);  // 0022A6EB mov edx, [eax+0x20]
    c.ecx = R32(c.eax + 0x24u);  // 0022A6EE mov ecx, [eax+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A6F1 movaps xmm0, [esp+0x6C]
    c.eax = c.eax + 0x20u;  // 0022A6F6 add eax, 0x20
    W32(c.esp + 0x1Cu, c.edx);  // 0022A6F9 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 0022A6FD mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022A700 mov eax, [eax+0x0C]
    W32(c.esp + 0x20u, c.ecx);  // 0022A703 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 0022A707 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 0022A70B mov [esp+0x28], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A70F movaps xmm1, [esp+0x1C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022A714 addps xmm0, xmm1
    c.ecx = c.esp + 0x15Cu;  // 0022A717 lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 0022A71E push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A71F movaps [esp+0x70], xmm0
    CallAt(c, 0x0001C140, 0x0022A729);  // 0022A724 call 0x0001C140
    c.eax = R32(c.ebx + 0x444u);  // 0022A729 mov eax, [ebx+0x444]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A72F movaps xmm0, [0x0082E0B0]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A736 movaps xmm1, [esp+0x70]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0022A73B xorps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A73E movaps [esp+0x190], xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0xA0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A746 movaps xmm2, [eax+0xA0]
    c.edi = c.eax + 0x70u;  // 0022A74D lea edi, [eax+0x70]
    c.eax = R32(c.eax + 0x8u);  // 0022A750 mov eax, [eax+0x08]
    c.ecx = 0x10u;  // 0022A753 mov ecx, 0x10
    c.esi = c.esp + 0x160u;  // 0022A758 lea esi, [esp+0x160]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022A75F rep movsd
    c.edx = R32(c.ebx + 0x420u);  // 0022A761 mov edx, [ebx+0x420]
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x10u)));  // 0022A767 mov cl, byte ptr [ebp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0022A76A subps xmm2, xmm0
    LoadSS(c, 0, R32(c.edx + 0x10u));  // 0022A76D movss xmm0, dword ptr [edx+0x10]
    c.esp = c.esp + 0x10u;  // 0022A772 add esp, 0x10
    ua = (c.ecx & 0xFF);
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022A777 movaps [esp+0x190], xmm2
    W32(c.esp + 0x48u, c.eax);  // 0022A77F mov [esp+0x48], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0022A783 movss [esp+0x2C], xmm0
    if (ua != 0) {  // 0022A789 jz 0x0022A88B
        c.esi = R32(c.ebx + 0x440u);  // 0022A78F mov esi, [ebx+0x440]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 0022A795 divss xmm0, [esp+0x7C]
        c.xmm[2] = c.xmm[1];  // 0022A79B movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0022A79E shufps xmm2, xmm1, 0xAA
        c.esi = c.esi + 0x160u;  // 0022A7A2 add esi, 0x160
        c.ecx = 0x10u;  // 0022A7A8 mov ecx, 0x10
        c.edi = c.esp + 0x150u;  // 0022A7AD lea edi, [esp+0x150]
        x86_rep_movs(c, kernel::g_base, 4);  // 0022A7B4 rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x170u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022A7B6 movaps xmm3, [esp+0x170]
        { uint32_t ea = (uint32_t)(c.esp + 0x160u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022A7BE movaps xmm4, [esp+0x160]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022A7C6 mulps xmm3, xmm2
        c.xmm[2] = c.xmm[1];  // 0022A7C9 movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022A7CC shufps xmm2, xmm1, 0x55
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022A7D0 mulps xmm4, xmm2
        c.xmm[2] = c.xmm[1];  // 0022A7D3 movaps xmm2, xmm1
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022A7D6 shufps xmm2, xmm1, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A7DA movaps xmm1, [esp+0x150]
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022A7E2 mulps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A7E5 movaps xmm2, [esp+0x180]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022A7ED addps xmm2, xmm1
        LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0022A7F0 movss xmm1, dword ptr [esp+0x3C]
        Push(c, 0x3u);  // 0022A7F6 push 0x03
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022A7F8 addps xmm2, xmm4
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022A7FB addps xmm2, xmm3
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 0022A7FE movss xmm0, xmm0
        Push(c, 0x3F000000u);  // 0022A802 push 0x3F000000
        { uint32_t ea = (uint32_t)(c.esp + 0x188u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022A807 movaps [esp+0x188], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x138u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A80F movaps xmm2, [esp+0x138]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022A817 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022A81B mulps xmm0, xmm2
        c.ecx = c.esp + 0x38u;  // 0022A81E lea ecx, [esp+0x38]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A822 movups [ecx], xmm0
        c.xmm[0] = X86Xmm{};  // 0022A825 xorps xmm0, xmm0
        c.edx = c.esp + 0x58u;  // 0022A828 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0022A82C push edx
        c.ecx = c.esp + 0x1Cu;  // 0022A82D lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0022A831 push ecx
        c.edx = c.esp + 0x160u;  // 0022A832 lea edx, [esp+0x160]
        Push(c, c.edx);  // 0022A839 push edx
        c.edx = R32(c.esp + 0x40u);  // 0022A83A mov edx, [esp+0x40]
        c.ecx = c.esp + 0x44u;  // 0022A83E lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0022A842 push ecx
        Push(c, c.edx);  // 0022A843 push edx
        c.ecx = c.eax;  // 0022A844 mov ecx, eax
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0022A846 movss [esp+0x58], xmm1
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0022A84C movss [esp+0x6C], xmm0
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0022A852 movss [esp+0x70], xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0022A858 movss [esp+0x74], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0022A85E movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0022A864 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0022A86A movss [esp+0x34], xmm0
        CallAt(c, 0x000BBEA0, 0x0022A875);  // 0022A870 call 0x000BBEA0
        c.eax = R32(c.esp + 0x48u);  // 0022A875 mov eax, [esp+0x48]
        LoadSS(c, 0, R32(0x83EB5Cu));  // 0022A879 movss xmm0, dword ptr [0x0083EB5C]
        W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 0022A881 movss [eax+0x138], xmm0
        goto loc_0022A8E7;  // 0022A889 jmp 0x0022A8E7
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0022A88B mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0022A88F push ecx
    c.ecx = c.eax;  // 0022A890 mov ecx, eax
    CallAt(c, 0x000BBCC0, 0x0022A897);  // 0022A892 call 0x000BBCC0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0022A897 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 0022A89D divss xmm0, [esp+0x7C]
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0022A8A3 movss xmm1, dword ptr [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022A8A9 movaps xmm2, [esp+0x130]
    c.esi = R32(c.esp + 0x48u);  // 0022A8B1 mov esi, [esp+0x48]
    c.edx = c.esp + 0x30u;  // 0022A8B5 lea edx, [esp+0x30]
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 0022A8B9 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022A8BD shufps xmm0, xmm0, 0x00
    c.eax = c.edx;  // 0022A8C1 mov eax, edx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022A8C3 mulps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A8C6 movups [edx], xmm0
    Push(c, c.eax);  // 0022A8C9 push eax
    c.ecx = c.esi;  // 0022A8CA mov ecx, esi
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0022A8CC movss [esp+0x40], xmm1
    CallAt(c, 0x000BBCE0, 0x0022A8D7);  // 0022A8D2 call 0x000BBCE0
    LoadSS(c, 0, R32(0x83EB24u));  // 0022A8D7 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 0022A8DF movss [esi+0x148], xmm0
loc_0022A8E7:
    c.ecx = R32(c.esp + 0x48u);  // 0022A8E7 mov ecx, [esp+0x48]
    LoadSS(c, 0, R32(0x8DB410u));  // 0022A8EB movss xmm0, dword ptr [0x008DB410]
    W32(c.ecx + 0x134u, c.xmm[0].u[0]);  // 0022A8F3 movss [ecx+0x134], xmm0
    c.eax = R32(c.ebx + 0x420u);  // 0022A8FB mov eax, [ebx+0x420]
    LoadSS(c, 2, R32(c.eax + 0x34u));  // 0022A901 movss xmm2, dword ptr [eax+0x34]
    c.edx = R32(c.eax + 0x34u);  // 0022A906 mov edx, [eax+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x448u);  // 0022A909 subss xmm2, [ebx+0x448]
    c.eax = R32(c.ebx + 0x440u);  // 0022A911 mov eax, [ebx+0x440]
    c.ecx = R32(c.ebx + 0x4u);  // 0022A917 mov ecx, [ebx+0x04]
    W32(c.ebx + 0x448u, c.edx);  // 0022A91A mov [ebx+0x448], edx
    c.esi = R32(c.eax + 0x22Cu);  // 0022A920 mov esi, [eax+0x22C]
    Push(c, c.ecx);  // 0022A926 push ecx
    Push(c, c.esi);  // 0022A927 push esi
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0022A928 movss [esp+0xA0], xmm2
    CallAt(c, 0x00237CD0, 0x0022A936);  // 0022A931 call 0x00237CD0
    c.edx = R32(c.ebx + 0xCu);  // 0022A936 mov edx, [ebx+0x0C]
    { uint32_t ea = (uint32_t)(c.eax + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A939 movups xmm0, [eax+0x24]
    c.eax = c.eax + 0x24u;  // 0022A93D add eax, 0x24
    Push(c, c.edx);  // 0022A940 push edx
    Push(c, c.esi);  // 0022A941 push esi
    c.xmm[1] = c.xmm[0];  // 0022A942 movaps xmm1, xmm0
    CallAt(c, 0x00237CD0, 0x0022A94A);  // 0022A945 call 0x00237CD0
    { uint32_t ea = (uint32_t)(c.eax + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022A94A movups xmm0, [eax+0x24]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0022A94E subps xmm0, xmm1
    c.eax = c.eax + 0x24u;  // 0022A951 add eax, 0x24
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022A954 mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0022A957 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 0022A95A movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022A95D shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022A961 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0022A965 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0022A969 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A96D movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A977 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 0022A97C jnz 0x0022A9A0
        c.eax = R32(c.esp + 0x10u);  // 0022A97E mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0022A982 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 0022A986 mov edx, [esp+0x18]
        W32(c.esp + 0x50u, c.eax);  // 0022A98A mov [esp+0x50], eax
        c.eax = R32(c.esp + 0x1Cu);  // 0022A98E mov eax, [esp+0x1C]
        W32(c.esp + 0x54u, c.ecx);  // 0022A992 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.edx);  // 0022A996 mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.eax);  // 0022A99A mov [esp+0x5C], eax
        goto loc_0022A9E7;  // 0022A99E jmp 0x0022A9E7
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022A9A0 movaps xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022A9A7 movaps [esp+0xA0], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 0022A9AF rsqrtss xmm1, xmm0
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 0022A9B3 movss [esp+0xA0], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A9BC movaps xmm1, [esp+0xA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0022A9C4 mulss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 0022A9C8 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0022A9CB mulss xmm4, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022A9CF movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0022A9D6 subss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0022A9DA mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0022A9DE mulss xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022A9E2 movaps [esp+0x50], xmm1
loc_0022A9E7:
    c.eax = c.ebx + 0x4A0u;  // 0022A9E7 lea eax, [ebx+0x4A0]
    c.edi = 0u;  // 0022A9ED xor edi, edi
    c.ecx = c.eax;  // 0022A9EF mov ecx, eax
    c.edx = c.ebx + 0x20u;  // 0022A9F1 lea edx, [ebx+0x20]
    W32(c.esp + 0x4Cu, c.edi);  // 0022A9F4 mov [esp+0x4C], edi
    W32(c.esp + 0x78u, c.ecx);  // 0022A9F8 mov [esp+0x78], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0022A9FC mov [esp+0x2C], edx
    goto loc_0022AA10;  // 0022AA00 jmp 0x0022AA10
loc_0022AA02:
    LoadSS(c, 2, R32(c.esp + 0x98u));  // 0022AA02 movss xmm2, dword ptr [esp+0x98]
    goto loc_0022AA10;  // 0022AA0B jmp 0x0022AA10
loc_0022AA10:
    c.eax = R32(c.ecx - 0x4A0u);  // 0022AA10 mov eax, [ecx-0x4A0]
    ua = c.eax;
    W32(c.esp + 0x94u, c.eax);  // 0022AA18 mov [esp+0x94], eax
    if (int32_t(ua) < 0) {  // 0022AA1F jnl 0x0022AA2C
        W32(c.ecx, 0x0u);  // 0022AA21 mov dword ptr [ecx], 0x00
        goto loc_0022AEF8;  // 0022AA27 jmp 0x0022AEF8
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x10u)));  // 0022AA2C mov al, byte ptr [ebp+0x10]
    if ((c.eax & 0xFF) != 0) {  // 0022AA31 jz 0x0022AC70
        c.eax = R32(c.esp + 0x48u);  // 0022AA37 mov eax, [esp+0x48]
        Push(c, 0x0u);  // 0022AA3B push 0x00
        Push(c, c.eax);  // 0022AA3D push eax
        CallAt(c, 0x000B48C0, 0x0022AA43);  // 0022AA3E call 0x000B48C0
        c.ecx = R32(0x82E294u);  // 0022AA43 mov ecx, [0x0082E294]
        c.edi = R32(0x82E290u);  // 0022AA49 mov edi, [0x0082E290]
        c.edx = R32(0x82E298u);  // 0022AA4F mov edx, [0x0082E298]
        c.esi = c.eax;  // 0022AA55 mov esi, eax
        c.eax = R32(0x82E29Cu);  // 0022AA57 mov eax, [0x0082E29C]
        W32(c.esp + 0x1Cu, c.ecx);  // 0022AA5C mov [esp+0x1C], ecx
        c.ecx = c.esp + 0x1A8u;  // 0022AA60 lea ecx, [esp+0x1A8]
        Push(c, c.ecx);  // 0022AA67 push ecx
        W32(c.esp + 0xA8u, c.esi);  // 0022AA68 mov [esp+0xA8], esi
        W32(c.esp + 0x1Cu, c.edi);  // 0022AA6F mov [esp+0x1C], edi
        W32(c.esp + 0x24u, c.edx);  // 0022AA73 mov [esp+0x24], edx
        W32(c.esp + 0x28u, c.eax);  // 0022AA77 mov [esp+0x28], eax
        CallAt(c, 0x0001C140, 0x0022AA80);  // 0022AA7B call 0x0001C140
        c.edx = R32(c.esp + 0x20u);  // 0022AA80 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 0022AA84 mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x28u);  // 0022AA88 mov ecx, [esp+0x28]
        W32(c.esp + 0x1E0u, c.edx);  // 0022AA8C mov [esp+0x1E0], edx
        c.edx = R32(c.ebx + 0x4C0u);  // 0022AA93 mov edx, [ebx+0x4C0]
        W32(c.ebx + c.edx * 4 + 0x4A0u, c.esi);  // 0022AA99 mov [ebx+edx*4+0x4A0], esi
        c.edx = R32(c.ebx + 0x4C0u);  // 0022AAA0 mov edx, [ebx+0x4C0]
        c.esp = c.esp + 0xCu;  // 0022AAA6 add esp, 0x0C
        W32(c.esp + 0x1D8u, c.eax);  // 0022AAA9 mov [esp+0x1D8], eax
        W32(c.esp + 0x1DCu, c.ecx);  // 0022AAB0 mov [esp+0x1DC], ecx
        W32(c.esp + 0x1D0u, c.edi);  // 0022AAB7 mov [esp+0x1D0], edi
        c.edi = R32(c.esp + 0x2Cu);  // 0022AABE mov edi, [esp+0x2C]
        c.edx = c.edx + 1u;  // 0022AAC2 inc edx
        c.eax = c.esp + 0x210u;  // 0022AAC3 lea eax, [esp+0x210]
        W32(c.ebx + 0x4C0u, c.edx);  // 0022AACA mov [ebx+0x4C0], edx
        c.ecx = 0x10u;  // 0022AAD0 mov ecx, 0x10
        c.esi = c.esp + 0x1A0u;  // 0022AAD5 lea esi, [esp+0x1A0]
        x86_rep_movs(c, kernel::g_base, 4);  // 0022AADC rep movsd
        c.ecx = R32(c.esp + 0x94u);  // 0022AADE mov ecx, [esp+0x94]
        Push(c, c.eax);  // 0022AAE5 push eax
        c.eax = R32(c.ebx + 0x440u);  // 0022AAE6 mov eax, [ebx+0x440]
        CallAt(c, 0x002D6800, 0x0022AAF1);  // 0022AAEC call 0x002D6800
        c.ecx = c.eax;  // 0022AAF1 mov ecx, eax
        c.edx = R32(c.ecx);  // 0022AAF3 mov edx, [ecx]
        W32(c.esp + 0xC0u, c.edx);  // 0022AAF5 mov [esp+0xC0], edx
        c.edx = R32(c.ecx + 0x4u);  // 0022AAFC mov edx, [ecx+0x04]
        W32(c.esp + 0xC4u, c.edx);  // 0022AAFF mov [esp+0xC4], edx
        c.edx = R32(c.ecx + 0x8u);  // 0022AB06 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0022AB09 mov ecx, [ecx+0x0C]
        W32(c.esp + 0xC8u, c.edx);  // 0022AB0C mov [esp+0xC8], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022AB13 movaps xmm0, [esp+0x10]
        W32(c.esp + 0xCCu, c.ecx);  // 0022AB18 mov [esp+0xCC], ecx
        c.edx = c.eax + 0x10u;  // 0022AB1F lea edx, [eax+0x10]
        c.ecx = R32(c.edx);  // 0022AB22 mov ecx, [edx]
        W32(c.esp + 0xD0u, c.ecx);  // 0022AB24 mov [esp+0xD0], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0022AB2B mov ecx, [edx+0x04]
        W32(c.esp + 0xD4u, c.ecx);  // 0022AB2E mov [esp+0xD4], ecx
        c.ecx = R32(c.edx + 0x8u);  // 0022AB35 mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0022AB38 mov edx, [edx+0x0C]
        W32(c.esp + 0xD8u, c.ecx);  // 0022AB3B mov [esp+0xD8], ecx
        c.ecx = c.eax + 0x20u;  // 0022AB42 lea ecx, [eax+0x20]
        W32(c.esp + 0xDCu, c.edx);  // 0022AB45 mov [esp+0xDC], edx
        c.edx = R32(c.ecx);  // 0022AB4C mov edx, [ecx]
        W32(c.esp + 0xE0u, c.edx);  // 0022AB4E mov [esp+0xE0], edx
        c.edx = R32(c.ecx + 0x4u);  // 0022AB55 mov edx, [ecx+0x04]
        W32(c.esp + 0xE4u, c.edx);  // 0022AB58 mov [esp+0xE4], edx
        c.edx = R32(c.ecx + 0x8u);  // 0022AB5F mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 0022AB62 mov ecx, [ecx+0x0C]
        c.eax = c.eax + 0x30u;  // 0022AB65 add eax, 0x30
        W32(c.esp + 0xE8u, c.edx);  // 0022AB68 mov [esp+0xE8], edx
        c.edx = R32(c.eax);  // 0022AB6F mov edx, [eax]
        W32(c.esp + 0xECu, c.ecx);  // 0022AB71 mov [esp+0xEC], ecx
        c.ecx = R32(c.eax + 0x4u);  // 0022AB78 mov ecx, [eax+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022AB7B movaps xmm2, [esp+0xE0]
        W32(c.esp + 0xB0u, c.edx);  // 0022AB83 mov [esp+0xB0], edx
        c.edx = R32(c.eax + 0x8u);  // 0022AB8A mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 0022AB8D mov eax, [eax+0x0C]
        c.xmm[1] = c.xmm[0];  // 0022AB90 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022AB93 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022AB97 mulps xmm2, xmm1
        W32(c.esp + 0xB4u, c.ecx);  // 0022AB9A mov [esp+0xB4], ecx
        W32(c.esp + 0xB8u, c.edx);  // 0022ABA1 mov [esp+0xB8], edx
        W32(c.esp + 0xBCu, c.eax);  // 0022ABA8 mov [esp+0xBC], eax
        c.xmm[1] = c.xmm[0];  // 0022ABAF movaps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022ABB2 movaps xmm3, [esp+0xD0]
        c.eax = R32(c.esp + 0x48u);  // 0022ABBA mov eax, [esp+0x48]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022ABBE shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022ABC2 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 0022ABC5 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022ABC8 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022ABCC movaps xmm0, [esp+0xC0]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022ABD4 mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022ABD7 movaps xmm1, [esp+0xB0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022ABDF addps xmm1, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022ABE2 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022ABE5 addps xmm1, xmm2
        c.ecx = 0xCu;  // 0022ABE8 mov ecx, 0x0C
        c.esi = c.eax;  // 0022ABED mov esi, eax
        c.edi = c.esp + 0x1E0u;  // 0022ABEF lea edi, [esp+0x1E0]
        x86_rep_movs(c, kernel::g_base, 4);  // 0022ABF6 rep movsd
        { uint32_t ea = (uint32_t)(c.esp + 0x1E0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022ABF8 movaps xmm3, [esp+0x1E0]
        { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022AC00 movaps xmm5, [esp+0x1F0]
        { uint32_t ea = (uint32_t)(c.esp + 0x200u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022AC08 movaps xmm4, [esp+0x200]
        c.ecx = R32(c.ebx + 0x420u);  // 0022AC10 mov ecx, [ebx+0x420]
        c.esi = R32(c.esp + 0x9Cu);  // 0022AC16 mov esi, [esp+0x9C]
        c.edi = R32(c.esp + 0x4Cu);  // 0022AC1D mov edi, [esp+0x4C]
        c.xmm[0] = c.xmm[3];  // 0022AC21 movaps xmm0, xmm3
        { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 0022AC24 shufps xmm0, xmm5, 0x44
        c.xmm[2] = c.xmm[0];  // 0022AC28 movaps xmm2, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0022AC2B shufps xmm0, xmm4, 0x5D
        { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022AC2F shufps xmm2, xmm4, 0x08
        { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 0022AC33 shufps xmm3, xmm5, 0xEE
        { X86Xmm a = c.xmm[3], b = c.xmm[4]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0022AC37 shufps xmm3, xmm4, 0xA8
        { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022AC3B movaps xmm4, [eax+0x30]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0022AC3F subps xmm1, xmm4
        c.xmm[4] = c.xmm[1];  // 0022AC42 movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0022AC45 shufps xmm4, xmm1, 0xAA
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022AC49 mulps xmm3, xmm4
        c.xmm[4] = c.xmm[1];  // 0022AC4C movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0022AC4F shufps xmm4, xmm1, 0x55
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022AC53 mulps xmm0, xmm4
        c.xmm[4] = c.xmm[1];  // 0022AC56 movaps xmm4, xmm1
        { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 0022AC59 shufps xmm4, xmm1, 0x00
        LoadSS(c, 1, R32(c.ecx + 0x34u));  // 0022AC5D movss xmm1, dword ptr [ecx+0x34]
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022AC62 mulps xmm2, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022AC65 addps xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 0022AC68 movaps xmm0, xmm2
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022AC6B addps xmm0, xmm3
        goto loc_0022ACD1;  // 0022AC6E jmp 0x0022ACD1
    }
    c.esi = R32(c.ecx);  // 0022AC70 mov esi, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x12Cu));  // 0022AC72 movss xmm0, dword ptr [esp+0x12C]
    c.edx = c.esi + 0x30u;  // 0022AC7B lea edx, [esi+0x30]
    c.eax = R32(c.edx);  // 0022AC7E mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0022AC80 mov ecx, [edx+0x04]
    W32(c.esp + 0x80u, c.eax);  // 0022AC83 mov [esp+0x80], eax
    c.eax = R32(c.edx + 0x8u);  // 0022AC8A mov eax, [edx+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 0022AC8D mov [esp+0x84], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0022AC94 mov ecx, [edx+0x0C]
    W32(c.esp + 0x88u, c.eax);  // 0022AC97 mov [esp+0x88], eax
    c.edx = c.esp + 0x120u;  // 0022AC9E lea edx, [esp+0x120]
    W32(c.esp + 0x8Cu, c.ecx);  // 0022ACA5 mov [esp+0x8C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022ACAC movaps xmm1, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022ACB4 movups [edx], xmm1
    W32(c.esp + 0x12Cu, c.xmm[0].u[0]);  // 0022ACB7 movss [esp+0x12C], xmm0
    c.eax = c.edx;  // 0022ACC0 mov eax, edx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022ACC2 movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0022ACC5 subps xmm0, [esp+0x190]
    c.xmm[1].u[0] = c.xmm[2].u[0];  // 0022ACCD movss xmm1, xmm2
loc_0022ACD1:
    c.xmm[2] = c.xmm[0];  // 0022ACD1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0022ACD4 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022ACD8 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0022ACDC subps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[3]; c.xmm[2].u[3] = b.u[3]; }  // 0022ACDF shufps xmm2, xmm0, 0xF0
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 0022ACE3 shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022ACE7 movaps [esp+0x140], xmm0
    x87_push(c, double(F(c.esp + 0x140u)));  // 0022ACEF fld [esp+0x140]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0022ACF6 fabs
    LoadSS(c, 3, R32(0x83EB20u));  // 0022ACF8 movss xmm3, dword ptr [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 0022AD00 fdiv [esp+0x50]
    c.xmm[2] = X86Xmm{};  // 0022AD04 xorps xmm2, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0022AD07 fst [esp+0x4C]
    x87_push(c, double(F(0x83EAFCu)));  // 0022AD0B fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0022AD11 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0022AD13 fstp st0
    if (da > db) {  // 0022AD15 jbe 0x0022AD1C
        c.xmm[4] = c.xmm[2];  // 0022AD17 movaps xmm4, xmm2
        goto loc_0022AD2A;  // 0022AD1A jmp 0x0022AD2A
    }
    LoadSS(c, 4, R32(c.esp + 0x4Cu));  // 0022AD1C movss xmm4, dword ptr [esp+0x4C]
    if (!(c.xmm[4].f[0] > c.xmm[3].f[0])) goto loc_0022AD2A;  // 0022AD25 jbe 0x0022AD2A
    c.xmm[4] = c.xmm[3];  // 0022AD27 movaps xmm4, xmm3
loc_0022AD2A:
    c.xmm[1] = c.xmm[3];  // 0022AD2A movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0022AD2D subss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x10Cu));  // 0022AD31 movss xmm4, dword ptr [esp+0x10C]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBA8u);  // 0022AD3A mulss xmm1, [0x0083EBA8]
    W32(c.esp + 0x6Cu, c.xmm[3].u[0]);  // 0022AD42 movss [esp+0x6C], xmm3
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 0022AD48 movss [esp+0x60], xmm3
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0022AD4E movss [esp+0x68], xmm2
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0022AD54 movss [esp+0x64], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022AD5A movaps xmm5, [esp+0x60]
    c.ecx = c.esp + 0x100u;  // 0022AD5F lea ecx, [esp+0x100]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0022AD66 movups [ecx], xmm5
    LoadSS(c, 5, R32(0x83EB34u));  // 0022AD69 movss xmm5, dword ptr [0x0083EB34]
    W32(c.esp + 0x10Cu, c.xmm[4].u[0]);  // 0022AD71 movss [esp+0x10C], xmm4
    LoadSS(c, 4, R32(c.esp + 0xFCu));  // 0022AD7A movss xmm4, dword ptr [esp+0xFC]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0022AD83 movss [esp+0x3C], xmm2
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0022AD89 movss [esp+0x34], xmm2
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 0022AD8F movss [esp+0x30], xmm2
    W32(c.esp + 0x38u, c.xmm[5].u[0]);  // 0022AD95 movss [esp+0x38], xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022AD9B movaps xmm2, [esp+0x30]
    c.edx = c.esp + 0xF0u;  // 0022ADA0 lea edx, [esp+0xF0]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022ADA7 movups [edx], xmm2
    LoadSS(c, 2, R32(c.esp + 0xACu));  // 0022ADAA movss xmm2, dword ptr [esp+0xAC]
    W32(c.esp + 0xFCu, c.xmm[4].u[0]);  // 0022ADB3 movss [esp+0xFC], xmm4
    c.eax = c.esp + 0xA0u;  // 0022ADBC lea eax, [esp+0xA0]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022ADC3 movups [eax], xmm0
    c.eax = R32(c.ebx + 0x420u);  // 0022ADC6 mov eax, [ebx+0x420]
    W32(c.esp + 0xACu, c.xmm[2].u[0]);  // 0022ADCC movss [esp+0xAC], xmm2
    c.ecx = R32(c.eax + 0x5Cu);  // 0022ADD5 mov ecx, [eax+0x5C]
    c.edx = R32(c.eax + 0x40u);  // 0022ADD8 mov edx, [eax+0x40]
    LoadSS(c, 2, R32(0x8DB410u));  // 0022ADDB movss xmm2, dword ptr [0x008DB410]
    Push(c, c.ecx);  // 0022ADE3 push ecx
    c.xmm[0] = c.xmm[3];  // 0022ADE4 movaps xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x3Cu));  // 0022ADE7 movss xmm3, dword ptr [eax+0x3C]
    Push(c, c.edx);  // 0022ADEC push edx
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0022ADED mulss xmm3, xmm1
    c.esp = c.esp - 0x10u;  // 0022ADF1 sub esp, 0x10
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0022ADF4 mulss xmm3, xmm2
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 0022ADF8 movss [esp+0x0C], xmm3
    LoadSS(c, 3, R32(c.eax + 0x38u));  // 0022ADFE movss xmm3, dword ptr [eax+0x38]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0022AE03 mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.eax + 0x58u));  // 0022AE07 movss xmm1, dword ptr [eax+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 0022AE0C divss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0022AE10 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0022AE14 mulss xmm3, xmm2
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 0022AE18 movss [esp+0x08], xmm3
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0022AE1E movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x54u));  // 0022AE24 movss xmm1, dword ptr [eax+0x54]
    c.eax = R32(c.eax + 0x30u);  // 0022AE29 mov eax, [eax+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0022AE2C mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0022AE30 movss [esp], xmm1
    Push(c, c.eax);  // 0022AE35 push eax
    c.ecx = c.esp + 0x11Cu;  // 0022AE36 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 0022AE3D push ecx
    c.edx = c.esp + 0x110u;  // 0022AE3E lea edx, [esp+0x110]
    Push(c, c.edx);  // 0022AE45 push edx
    c.eax = c.esp + 0xC4u;  // 0022AE46 lea eax, [esp+0xC4]
    Push(c, c.eax);  // 0022AE4D push eax
    c.ecx = c.esi;  // 0022AE4E mov ecx, esi
    CallAt(c, 0x000B63F0, 0x0022AE55);  // 0022AE50 call 0x000B63F0
    if (c.edi == 0x2u) goto loc_0022AE69;  // 0022AE58 jz 0x0022AE69
    if (c.edi == 0x3u) goto loc_0022AE69;  // 0022AE5D jz 0x0022AE69
    if (c.edi == 0x4u) goto loc_0022AE69;  // 0022AE62 jz 0x0022AE69
    if (c.edi != 0x5u) goto loc_0022AE74;  // 0022AE67 jnz 0x0022AE74
loc_0022AE69:
    c.eax = R32(c.esi + 0xA4u);  // 0022AE69 mov eax, [esi+0xA4]
    c.eax = c.eax | 0x8u;  // 0022AE6F or eax, 0x08
    goto loc_0022AE7D;  // 0022AE72 jmp 0x0022AE7D
loc_0022AE74:
    c.eax = R32(c.esi + 0xA4u);  // 0022AE74 mov eax, [esi+0xA4]
    c.eax = c.eax & 0xFFFFFFF7u;  // 0022AE7A and eax, 0xFFFFFFF7
loc_0022AE7D:
    ua = c.edi;
    W32(c.esi + 0xA4u, c.eax);  // 0022AE7F mov [esi+0xA4], eax
    if (ua == 0) goto loc_0022AE96;  // 0022AE85 jz 0x0022AE96
    if (c.edi == 0x1u) goto loc_0022AE96;  // 0022AE8A jz 0x0022AE96
    if (c.edi == 0x4u) goto loc_0022AE96;  // 0022AE8F jz 0x0022AE96
    if (c.edi != 0x5u) goto loc_0022AEA1;  // 0022AE94 jnz 0x0022AEA1
loc_0022AE96:
    c.eax = R32(c.esi + 0xA4u);  // 0022AE96 mov eax, [esi+0xA4]
    c.eax = c.eax | 0x20u;  // 0022AE9C or eax, 0x20
    goto loc_0022AEAA;  // 0022AE9F jmp 0x0022AEAA
loc_0022AEA1:
    c.eax = R32(c.esi + 0xA4u);  // 0022AEA1 mov eax, [esi+0xA4]
    c.eax = c.eax & 0xFFFFFFDFu;  // 0022AEA7 and eax, 0xFFFFFFDF
loc_0022AEAA:
    W32(c.esi + 0xA4u, c.eax);  // 0022AEAA mov [esi+0xA4], eax
    c.eax = c.eax | 0x40u;  // 0022AEB0 or eax, 0x40
    W32(c.esi + 0xA4u, c.eax);  // 0022AEB3 mov [esi+0xA4], eax
    c.ecx = R32(c.ebx + 0x420u);  // 0022AEB9 mov ecx, [ebx+0x420]
    c.ecx = R32(c.ecx + 0x68u);  // 0022AEBF mov ecx, [ecx+0x68]
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 0022AEC2 sub ecx, 0x00
    if (ua != ub) {  // 0022AEC5 jz 0x0022AEE0
        c.ecx = c.ecx - 1u;  // 0022AEC7 dec ecx
        if (c.ecx != 0) {  // 0022AEC8 jz 0x0022AED2
            c.ecx = c.ecx - 1u;  // 0022AECA dec ecx
            if (c.ecx != 0) goto loc_0022AEF8;  // 0022AECB jnz 0x0022AEF8
            c.eax = c.eax | 0x10u;  // 0022AECD or eax, 0x10
            goto loc_0022AEF2;  // 0022AED0 jmp 0x0022AEF2
        }
        if (c.edi != 0) {  // 0022AED4 jz 0x0022AEDB
            if (c.edi != 0x1u) goto loc_0022AEEF;  // 0022AED9 jnz 0x0022AEEF
        }
        c.eax = c.eax | 0x10u;  // 0022AEDB or eax, 0x10
        goto loc_0022AEF2;  // 0022AEDE jmp 0x0022AEF2
    }
    if (c.edi != 0x2u) {  // 0022AEE3 jz 0x0022AEEA
        if (c.edi != 0x3u) goto loc_0022AEEF;  // 0022AEE8 jnz 0x0022AEEF
    }
    c.eax = c.eax | 0x10u;  // 0022AEEA or eax, 0x10
    goto loc_0022AEF2;  // 0022AEED jmp 0x0022AEF2
loc_0022AEEF:
    c.eax = c.eax & 0xFFFFFFEFu;  // 0022AEEF and eax, 0xFFFFFFEF
loc_0022AEF2:
    W32(c.esi + 0xA4u, c.eax);  // 0022AEF2 mov [esi+0xA4], eax
loc_0022AEF8:
    c.ecx = R32(c.esp + 0x78u);  // 0022AEF8 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x2Cu);  // 0022AEFC mov edx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 0022AF00 inc edi
    c.ecx = c.ecx + 0x4u;  // 0022AF01 add ecx, 0x04
    c.edx = c.edx + 0x40u;  // 0022AF04 add edx, 0x40
    ua = c.edi; ub = 0x8u;
    W32(c.esp + 0x4Cu, c.edi);  // 0022AF0A mov [esp+0x4C], edi
    W32(c.esp + 0x78u, c.ecx);  // 0022AF0E mov [esp+0x78], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0022AF12 mov [esp+0x2C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022AA02;  // 0022AF16 jl 0x0022AA02
    c.eax = R32(c.ebx + 0x4ACu);  // 0022AF1C mov eax, [ebx+0x4AC]
    c.ecx = R32(c.ebx + 0x4A8u);  // 0022AF22 mov ecx, [ebx+0x4A8]
    c.eax = c.eax + 0x30u;  // 0022AF28 add eax, 0x30
    c.edx = R32(c.eax);  // 0022AF2B mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0022AF2D mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 0022AF31 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022AF34 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0022AF38 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022AF3B mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0022AF3E mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0022AF42 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022AF46 movaps xmm0, [esp+0x30]
    c.ecx = c.ecx + 0x30u;  // 0022AF4B add ecx, 0x30
    c.edx = R32(c.ecx);  // 0022AF4E mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0022AF50 mov eax, [ecx+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0022AF53 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022AF57 mov edx, [ecx+0x08]
    W32(c.esp + 0x64u, c.eax);  // 0022AF5A mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022AF5E mov eax, [ecx+0x0C]
    c.ecx = R32(c.ebx + 0x4A0u);  // 0022AF61 mov ecx, [ebx+0x4A0]
    W32(c.esp + 0x6Cu, c.eax);  // 0022AF67 mov [esp+0x6C], eax
    c.eax = R32(c.ebx + 0x4A4u);  // 0022AF6B mov eax, [ebx+0x4A4]
    W32(c.esp + 0x68u, c.edx);  // 0022AF71 mov [esp+0x68], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022AF75 movaps xmm1, [esp+0x60]
    c.eax = c.eax + 0x30u;  // 0022AF7A add eax, 0x30
    c.edx = R32(c.eax);  // 0022AF7D mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0022AF7F mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 0022AF83 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022AF86 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0022AF8A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022AF8D mov eax, [eax+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0022AF90 mov [esp+0x38], edx
    c.ecx = c.ecx + 0x30u;  // 0022AF94 add ecx, 0x30
    c.edx = R32(c.ecx);  // 0022AF97 mov edx, [ecx]
    W32(c.esp + 0x3Cu, c.eax);  // 0022AF99 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022AF9D mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022AFA0 movaps xmm2, [esp+0x30]
    W32(c.esp + 0x60u, c.edx);  // 0022AFA5 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022AFA9 mov edx, [ecx+0x08]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022AFAC addps xmm1, xmm0
    W32(c.esp + 0x64u, c.eax);  // 0022AFAF mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022AFB3 mov eax, [ecx+0x0C]
    W32(c.esp + 0x68u, c.edx);  // 0022AFB6 mov [esp+0x68], edx
    W32(c.esp + 0x6Cu, c.eax);  // 0022AFBA mov [esp+0x6C], eax
    c.eax = R32(c.ebx + 0x420u);  // 0022AFBE mov eax, [ebx+0x420]
    c.ecx = R32(c.eax + 0x44u);  // 0022AFC4 mov ecx, [eax+0x44]
    LoadSS(c, 4, R32(c.eax + 0x4Cu));  // 0022AFC7 movss xmm4, dword ptr [eax+0x4C]
    LoadSS(c, 5, R32(c.eax));  // 0022AFCC movss xmm5, dword ptr [eax]
    LoadSS(c, 6, R32(c.eax + 0x48u));  // 0022AFD0 movss xmm6, dword ptr [eax+0x48]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022AFD5 movaps xmm3, [esp+0x60]
    c.xmm[0] = c.xmm[1];  // 0022AFDA movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022AFDD movaps xmm1, [esp+0x110]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022AFE5 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022AFE8 movaps [esp+0x80], xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0022AFF0 addps xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0022AFF3 movss xmm2, dword ptr [eax+0x08]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022AFF8 mulps xmm3, xmm1
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 0022AFFB movss xmm1, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0022B000 subss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x30u));  // 0022B004 movss xmm3, dword ptr [eax+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B009 movaps [esp+0x110], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0022B011 movss xmm0, dword ptr [eax+0x04]
    c.eax = R32(c.esp + 0x80u);  // 0022B016 mov eax, [esp+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0022B01D mulss xmm0, [0x00830670]
    c.edx = c.ebx + 0x4F0u;  // 0022B025 lea edx, [ebx+0x4F0]
    W32(c.edx, c.eax);  // 0022B02B mov [edx], eax
    c.eax = R32(c.esp + 0x88u);  // 0022B02D mov eax, [esp+0x88]
    W32(c.ebx + 0x4CCu, c.ecx);  // 0022B034 mov [ebx+0x4CC], ecx
    c.ecx = R32(c.esp + 0x84u);  // 0022B03A mov ecx, [esp+0x84]
    W32(c.edx + 0x4u, c.ecx);  // 0022B041 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x8Cu);  // 0022B044 mov ecx, [esp+0x8C]
    W32(c.edx + 0x8u, c.eax);  // 0022B04B mov [edx+0x08], eax
    W32(c.ebx + 0x4C8u, c.xmm[0].u[0]);  // 0022B04E movss [ebx+0x4C8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x110u));  // 0022B056 movss xmm0, dword ptr [esp+0x110]
    W32(c.ebx + 0x4D0u, c.xmm[6].u[0]);  // 0022B05F movss [ebx+0x4D0], xmm6
    W32(c.ebx + 0x4C4u, c.xmm[5].u[0]);  // 0022B067 movss [ebx+0x4C4], xmm5
    W32(c.ebx + 0x4D4u, c.xmm[4].u[0]);  // 0022B06F movss [ebx+0x4D4], xmm4
    W32(c.ebx + 0x4D8u, c.xmm[3].u[0]);  // 0022B077 movss [ebx+0x4D8], xmm3
    W32(c.ebx + 0x4E0u, c.xmm[2].u[0]);  // 0022B07F movss [ebx+0x4E0], xmm2
    W32(c.ebx + 0x4E4u, c.xmm[1].u[0]);  // 0022B087 movss [ebx+0x4E4], xmm1
    W32(c.edx + 0xCu, c.ecx);  // 0022B08F mov [edx+0x0C], ecx
    c.edi = Pop(c);  // 0022B092 pop edi
    W32(c.ebx + 0x500u, c.xmm[0].u[0]);  // 0022B093 movss [ebx+0x500], xmm0
    c.xmm[0] = X86Xmm{};  // 0022B09B xorps xmm0, xmm0
    c.esi = Pop(c);  // 0022B09E pop esi
    W32(c.ebx + 0x430u, c.xmm[0].u[0]);  // 0022B09F movss [ebx+0x430], xmm0
    W32(c.ebx + 0x434u, c.xmm[0].u[0]);  // 0022B0A7 movss [ebx+0x434], xmm0
    W32(c.ebx + 0x4DCu, c.xmm[0].u[0]);  // 0022B0AF movss [ebx+0x4DC], xmm0
    W32(c.ebx + 0x504u, 0x0u);  // 0022B0B7 mov dword ptr [ebx+0x504], 0x00
    c.ebx = Pop(c);  // 0022B0C1 pop ebx
    c.esp = c.ebp;  // 0022B0C2 mov esp, ebp
    c.ebp = Pop(c);  // 0022B0C4 pop ebp
    return Ret(c, 0xC);  // 0022B0C5 ret 0x0C
}

// Ragdoll_BlendBones (0022B500): (ret 0xC) for each bone of the skeleton its rotation turned between the animated and the body's by the blend (a slerp), carried down the bone tree, and its matrix written
void Ragdoll_BlendBones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0022B500 push ebp
    c.ebp = c.esp;  // 0022B501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022B503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x344u;  // 0022B506 sub esp, 0x344
    c.eax = R32(c.ebp + 0xCu);  // 0022B50C mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + 0x22Cu);  // 0022B50F mov ecx, [eax+0x22C]
    c.ecx = uint32_t(R8(c.ecx + 0x2Fu));  // 0022B515 movzx ecx, byte ptr [ecx+0x2F]
    c.edx = R32(c.ebp + 0x8u);  // 0022B519 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x5A4u);  // 0022B51C mov eax, [edx+0x5A4]
    ua = c.ecx; ub = c.eax;
    Push(c, c.ebx);  // 0022B524 push ebx
    Push(c, c.esi);  // 0022B525 push esi
    Push(c, c.edi);  // 0022B526 push edi
    W32(c.esp + 0x20u, c.ecx);  // 0022B527 mov [esp+0x20], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0022B52B jle 0x0022B533
        W32(c.esp + 0x20u, c.eax);  // 0022B52D mov [esp+0x20], eax
        c.ecx = c.eax;  // 0022B531 mov ecx, eax
    }
    c.esi = 0u;  // 0022B533 xor esi, esi
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 0022B537 mov [esp+0x18], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022C0E4;  // 0022B53B jle 0x0022C0E4
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 0022B541 movss xmm4, dword ptr [ebp+0x10]
    LoadSS(c, 5, R32(0x83EB20u));  // 0022B546 movss xmm5, dword ptr [0x0083EB20]
    c.xmm[7] = c.xmm[5];  // 0022B54E movaps xmm7, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[4].f[0];  // 0022B551 subss xmm7, xmm4
    c.xmm[2].u[0] = c.xmm[4].u[0];  // 0022B555 movss xmm2, xmm4
    c.xmm[3].u[0] = c.xmm[7].u[0];  // 0022B559 movss xmm3, xmm7
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022B55D shufps xmm2, xmm2, 0x00
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022B561 shufps xmm3, xmm3, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x2F0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022B565 movaps [esp+0x2F0], xmm2
    W32(c.esp + 0x28u, c.xmm[7].u[0]);  // 0022B56D movss [esp+0x28], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x310u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022B573 movaps [esp+0x310], xmm3
    W32(c.esp + 0x14u, c.esi);  // 0022B57B mov [esp+0x14], esi
    W32(c.esp + 0x1Cu, c.esi);  // 0022B57F mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.esi);  // 0022B583 mov [esp+0x24], esi
    goto loc_0022B591;  // 0022B587 jmp 0x0022B591
loc_0022B589:
    LoadSS(c, 5, R32(0x83EB20u));  // 0022B589 movss xmm5, dword ptr [0x0083EB20]
loc_0022B591:
    c.eax = R32(c.ebp + 0xCu);  // 0022B591 mov eax, [ebp+0x0C]
    c.ecx = R32(c.esp + 0x18u);  // 0022B594 mov ecx, [esp+0x18]
    c.edi = R32(c.eax + 0x22Cu);  // 0022B598 mov edi, [eax+0x22C]
    Push(c, c.ecx);  // 0022B59E push ecx
    Push(c, c.edi);  // 0022B59F push edi
    CallAt(c, 0x0023A2A0, 0x0022B5A5);  // 0022B5A0 call 0x0023A2A0
    c.edx = R32(c.ebp + 0x8u);  // 0022B5A5 mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0xB50u);  // 0022B5A8 mov ecx, [edx+0xB50]
    c.edx = R32(c.esp + 0x1Cu);  // 0022B5AE mov edx, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 0022B5B2 movaps xmm6, [ecx+edx*1]
    c.ebx = c.eax;  // 0022B5B6 mov ebx, eax
    c.eax = R32(0x8DFDD0u);  // 0022B5B8 mov eax, [0x008DFDD0]
    { uint32_t ea = (uint32_t)(c.esi + c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022B5BD movaps xmm0, [esi+eax*1+0x30]
    c.ecx = R32(c.esi + c.eax * 1 + 0x54u);  // 0022B5C2 mov ecx, [esi+eax*1+0x54]
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.xmm[1] = c.xmm[2];  // 0022B5C9 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022B5CC mulps xmm1, xmm0
    c.xmm[0] = c.xmm[3];  // 0022B5CF movaps xmm0, xmm3
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022B5D2 mulps xmm0, xmm6
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022B5D5 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B5D8 movaps [esp+0x120], xmm0
    if (ua != ub) {  // 0022B5E0 jz 0x0022B722
        if (c.ecx == 0) goto loc_0022C0B2;  // 0022B5E8 jz 0x0022C0B2
        c.edi = R32(c.edi + 0x20u);  // 0022B5EE mov edi, [edi+0x20]
        c.ebx = c.ebx << 6u;  // 0022B5F1 shl ebx, 0x06
        c.ebx = c.ebx + c.edi * 1 + 0x30u;  // 0022B5F4 lea ebx, [ebx+edi*1+0x30]
        c.edx = c.ebx;  // 0022B5F8 mov edx, ebx
        c.eax = R32(c.edx);  // 0022B5FA mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 0022B5FC mov ecx, [edx+0x04]
        W32(c.esp + 0x200u, c.eax);  // 0022B5FF mov [esp+0x200], eax
        c.eax = R32(c.edx + 0x8u);  // 0022B606 mov eax, [edx+0x08]
        W32(c.esp + 0x204u, c.ecx);  // 0022B609 mov [esp+0x204], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0022B610 mov ecx, [edx+0x0C]
        W32(c.esp + 0x208u, c.eax);  // 0022B613 mov [esp+0x208], eax
        W32(c.esp + 0x20Cu, c.ecx);  // 0022B61A mov [esp+0x20C], ecx
        c.edx = c.ebx + 0x10u;  // 0022B621 lea edx, [ebx+0x10]
        c.eax = R32(c.edx);  // 0022B624 mov eax, [edx]
        c.ecx = R32(c.edx + 0x4u);  // 0022B626 mov ecx, [edx+0x04]
        W32(c.esp + 0x80u, c.eax);  // 0022B629 mov [esp+0x80], eax
        c.eax = R32(c.edx + 0x8u);  // 0022B630 mov eax, [edx+0x08]
        W32(c.esp + 0x84u, c.ecx);  // 0022B633 mov [esp+0x84], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0022B63A mov ecx, [edx+0x0C]
        W32(c.esp + 0x88u, c.eax);  // 0022B63D mov [esp+0x88], eax
        c.edx = c.ebx + 0x20u;  // 0022B644 lea edx, [ebx+0x20]
        c.eax = R32(c.edx);  // 0022B647 mov eax, [edx]
        W32(c.esp + 0x8Cu, c.ecx);  // 0022B649 mov [esp+0x8C], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0022B650 mov ecx, [edx+0x04]
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 0022B653 movaps xmm6, [esp+0x80]
        W32(c.esp + 0x1B0u, c.eax);  // 0022B65B mov [esp+0x1B0], eax
        c.eax = R32(c.edx + 0x8u);  // 0022B662 mov eax, [edx+0x08]
        W32(c.esp + 0x1B4u, c.ecx);  // 0022B665 mov [esp+0x1B4], ecx
        c.ecx = R32(c.edx + 0xCu);  // 0022B66C mov ecx, [edx+0x0C]
        W32(c.esp + 0x1BCu, c.ecx);  // 0022B66F mov [esp+0x1BC], ecx
        W32(c.esp + 0x1B8u, c.eax);  // 0022B676 mov [esp+0x1B8], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022B67D movaps xmm5, [esp+0x1B0]
        c.ebx = c.ebx + 0x30u;  // 0022B685 add ebx, 0x30
        c.edx = R32(c.ebx);  // 0022B688 mov edx, [ebx]
        c.eax = R32(c.ebx + 0x4u);  // 0022B68A mov eax, [ebx+0x04]
        c.ecx = R32(c.ebx + 0x8u);  // 0022B68D mov ecx, [ebx+0x08]
        c.xmm[1] = c.xmm[0];  // 0022B690 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022B693 shufps xmm1, xmm0, 0xAA
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022B697 mulps xmm5, xmm1
        c.xmm[1] = c.xmm[0];  // 0022B69A movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022B69D shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0022B6A1 mulps xmm6, xmm1
        W32(c.esp + 0xA0u, c.edx);  // 0022B6A4 mov [esp+0xA0], edx
        c.edx = R32(c.ebx + 0xCu);  // 0022B6AB mov edx, [ebx+0x0C]
        c.xmm[1] = c.xmm[0];  // 0022B6AE movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022B6B1 shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x200u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022B6B5 movaps xmm0, [esp+0x200]
        W32(c.esp + 0xA8u, c.ecx);  // 0022B6BD mov [esp+0xA8], ecx
        W32(c.esp + 0xA4u, c.eax);  // 0022B6C4 mov [esp+0xA4], eax
        c.eax = R32(c.esp + 0x14u);  // 0022B6CB mov eax, [esp+0x14]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022B6CF mulps xmm0, xmm1
        W32(c.esp + 0xACu, c.edx);  // 0022B6D2 mov [esp+0xAC], edx
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022B6D9 movaps xmm1, [esp+0xA0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022B6E1 addps xmm1, xmm0
        { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022B6E4 addps xmm1, xmm6
        c.ecx = c.edi + c.eax * 1 + 0x60u;  // 0022B6E7 lea ecx, [edi+eax*1+0x60]
        { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022B6EB addps xmm1, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x220u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022B6EE movaps [esp+0x220], xmm1
        c.edx = R32(c.esp + 0x220u);  // 0022B6F6 mov edx, [esp+0x220]
        c.eax = R32(c.esp + 0x224u);  // 0022B6FD mov eax, [esp+0x224]
        W32(c.ecx, c.edx);  // 0022B704 mov [ecx], edx
        c.edx = R32(c.esp + 0x228u);  // 0022B706 mov edx, [esp+0x228]
        W32(c.ecx + 0x4u, c.eax);  // 0022B70D mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x22Cu);  // 0022B710 mov eax, [esp+0x22C]
        W32(c.ecx + 0x8u, c.edx);  // 0022B717 mov [ecx+0x08], edx
        W32(c.ecx + 0xCu, c.eax);  // 0022B71A mov [ecx+0x0C], eax
        goto loc_0022C0B2;  // 0022B71D jmp 0x0022C0B2
    }
    c.ecx = R32(c.ebp + 0x8u);  // 0022B722 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esi + c.eax + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022B725 movaps xmm1, [esi+eax*1+0x40]
    c.xmm[6] = X86Xmm{};  // 0022B72A xorps xmm6, xmm6
    c.esi = c.esi + c.eax * 1 + 0x40u;  // 0022B72D lea esi, [esi+eax*1+0x40]
    c.eax = R32(c.ecx + 0x5A0u);  // 0022B731 mov eax, [ecx+0x5A0]
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022B737 movaps xmm3, [eax+edx*1]
    c.eax = c.eax + c.edx;  // 0022B73B add eax, edx
    c.xmm[0] = c.xmm[3];  // 0022B73D movaps xmm0, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022B740 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0022B743 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022B746 shufps xmm2, xmm0, 0x0E
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022B74A addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0022B74D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022B750 shufps xmm2, xmm0, 0x01
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0022B754 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x2E0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B758 movaps [esp+0x2E0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2E0u));  // 0022B760 movss xmm0, dword ptr [esp+0x2E0]
    fa = c.xmm[6].f[0]; fb = c.xmm[0].f[0];
    c.xmm[2] = c.xmm[0];  // 0022B76C movaps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022B76F movaps [esp+0x190], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x300u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022B777 movaps [esp+0x300], xmm3
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0022B77F movss [esp+0x10], xmm2
    if (fa > fb) {  // 0022B785 jbe 0x0022B7CE
        c.xmm[2] = c.xmm[6];  // 0022B787 movaps xmm2, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0022B78A subss xmm2, xmm4
        W32(c.esp + 0xC4u, c.xmm[2].u[0]);  // 0022B78E movss [esp+0xC4], xmm2
        W32(c.esp + 0xCCu, c.xmm[6].u[0]);  // 0022B797 movss [esp+0xCC], xmm6
        W32(c.esp + 0xC8u, c.xmm[5].u[0]);  // 0022B7A0 movss [esp+0xC8], xmm5
        W32(c.esp + 0xC0u, c.xmm[7].u[0]);  // 0022B7A9 movss [esp+0xC0], xmm7
        { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022B7B2 movaps xmm5, [esp+0xC0]
        c.xmm[2] = c.xmm[6];  // 0022B7BA movaps xmm2, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0022B7BD subss xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0022B7C1 movaps [esp+0x40], xmm5
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0022B7C6 movss [esp+0x10], xmm2
        goto loc_0022B804;  // 0022B7CC jmp 0x0022B804
    }
    W32(c.esp + 0x1D8u, c.xmm[5].u[0]);  // 0022B7CE movss [esp+0x1D8], xmm5
    W32(c.esp + 0x1DCu, c.xmm[6].u[0]);  // 0022B7D7 movss [esp+0x1DC], xmm6
    W32(c.esp + 0x1D4u, c.xmm[4].u[0]);  // 0022B7E0 movss [esp+0x1D4], xmm4
    W32(c.esp + 0x1D0u, c.xmm[7].u[0]);  // 0022B7E9 movss [esp+0x1D0], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x1D0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022B7F2 movaps xmm0, [esp+0x1D0]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B7FA movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022B7FF movaps xmm5, [esp+0x40]
loc_0022B804:
    LoadSS(c, 0, R32(0x83EFD8u));  // 0022B804 movss xmm0, dword ptr [0x0083EFD8]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0022B967;  // 0022B80F jbe 0x0022B967
    LoadSS(c, 0, R32(0x83EB24u));  // 0022B815 movss xmm0, dword ptr [0x0083EB24]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 0022B820 jbe 0x0022B86F
        c.xmm[3] = c.xmm[2];  // 0022B822 movaps xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0022B825 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[2];  // 0022B829 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0022B82C mulss xmm0, xmm3
        c.xmm[1] = c.xmm[3];  // 0022B830 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0022B833 mulss xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE9Cu);  // 0022B837 mulss xmm0, [0x0083EE9C]
        c.xmm[4] = c.xmm[1];  // 0022B83F movaps xmm4, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EE98u);  // 0022B842 mulss xmm1, [0x0083EE98]
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0022B84A mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EFD4u);  // 0022B84E mulss xmm4, [0x0083EFD4]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 0022B856 subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0022B85A subss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 0022B85E subss xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] + F(0x83EE88u);  // 0022B862 addss xmm4, [0x0083EE88]
        c.xmm[1] = c.xmm[4];  // 0022B86A movaps xmm1, xmm4
        goto loc_0022B8E9;  // 0022B86D jmp 0x0022B8E9
    }
    x87_push(c, double(F(0x83EB20u)));  // 0022B86F fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0022B875 fsub [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0022B879 fmul [0x0083EB24]
    CallAt(c, 0x0033ACF4, 0x0022B884);  // 0022B87F call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 0022B884 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0022B888 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022B88C movaps xmm5, [esp+0x40]
    c.xmm[6] = X86Xmm{};  // 0022B891 xorps xmm6, xmm6
    FstpF(c, c.esp + 0x10u);  // 0022B894 fstp [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0022B898 movss xmm2, dword ptr [esp+0x10]
    c.xmm[3] = c.xmm[2];  // 0022B89E movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0022B8A1 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 0022B8A5 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0022B8A8 mulss xmm0, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBA8u);  // 0022B8AC mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 0022B8B4 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE90u);  // 0022B8B7 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0022B8BF mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 0022B8C3 movaps xmm4, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83ED2Cu);  // 0022B8C6 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0022B8CE mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EFD0u);  // 0022B8D2 mulss xmm4, [0x0083EFD0]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[4].f[0];  // 0022B8DA addss xmm1, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0022B8DE addss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0022B8E2 addss xmm2, xmm0
    c.xmm[1] = c.xmm[2];  // 0022B8E6 movaps xmm1, xmm2
loc_0022B8E9:
    { uint32_t ea = (uint32_t)(0x82E850u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022B8E9 movaps xmm3, [0x0082E850]
    c.xmm[1].u[0] = c.xmm[1].u[0];  // 0022B8F0 movss xmm1, xmm1
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022B8F4 shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[5];  // 0022B8F8 movaps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022B8FB mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0022B8FE movaps xmm1, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022B901 mulps xmm1, xmm0
    c.xmm[2] = c.xmm[1];  // 0022B904 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022B907 mulps xmm2, xmm0
    c.xmm[4] = c.xmm[1];  // 0022B90A movaps xmm4, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022B90D mulps xmm4, xmm2
    c.xmm[5] = c.xmm[3];  // 0022B910 movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0022B913 shufps xmm5, xmm3, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022B917 mulps xmm2, xmm5
    c.xmm[5] = c.xmm[3];  // 0022B91A movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0022B91D shufps xmm5, xmm3, 0x55
    c.xmm[7] = c.xmm[4];  // 0022B921 movaps xmm7, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 0022B924 mulps xmm7, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022B927 mulps xmm1, xmm4
    c.xmm[5] = c.xmm[3];  // 0022B92A movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 0022B92D shufps xmm5, xmm3, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x300u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022B931 movaps xmm3, [esp+0x300]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022B939 mulps xmm1, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022B93C addps xmm0, xmm1
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022B93F addps xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + 0x28u));  // 0022B942 movss xmm7, dword ptr [esp+0x28]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022B948 addps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0022B94B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022B94E shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 0022B952 divps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022B955 movaps xmm1, [esp+0x190]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B95D movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022B962 movaps xmm5, [esp+0x40]
loc_0022B967:
    c.xmm[0] = c.xmm[5];  // 0022B967 movaps xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0022B96A shufps xmm0, xmm5, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022B96E mulps xmm1, xmm0
    c.xmm[0] = c.xmm[5];  // 0022B971 movaps xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[5]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022B974 shufps xmm0, xmm5, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022B978 mulps xmm3, xmm0
    c.xmm[2] = c.xmm[3];  // 0022B97B movaps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022B97E addps xmm2, xmm1
    c.xmm[0] = c.xmm[2];  // 0022B981 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022B984 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0022B987 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 0022B98A movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022B98D shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022B991 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0022B995 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0022B999 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022B99D movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x320u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022B9A7 movaps [esp+0x320], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B9AF movaps [esp+0xE0], xmm0
    if (!((fa < fb || fa > fb))) {  // 0022B9B7 jnz 0x0022B9EC
        c.edx = R32(c.esp + 0xE0u);  // 0022B9B9 mov edx, [esp+0xE0]
        c.eax = R32(c.esp + 0xE4u);  // 0022B9C0 mov eax, [esp+0xE4]
        c.ecx = R32(c.esp + 0xE8u);  // 0022B9C7 mov ecx, [esp+0xE8]
        W32(c.esp + 0x30u, c.edx);  // 0022B9CE mov [esp+0x30], edx
        c.edx = R32(c.esp + 0xECu);  // 0022B9D2 mov edx, [esp+0xEC]
        W32(c.esp + 0x34u, c.eax);  // 0022B9D9 mov [esp+0x34], eax
        W32(c.esp + 0x38u, c.ecx);  // 0022B9DD mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 0022B9E1 mov [esp+0x3C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022B9E5 movaps xmm1, [esp+0x30]
        goto loc_0022BA33;  // 0022B9EA jmp 0x0022BA33
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022B9EC movaps xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022B9F3 movaps [esp+0x190], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 0022B9FB rsqrtss xmm1, xmm0
    W32(c.esp + 0x190u, c.xmm[1].u[0]);  // 0022B9FF movss [esp+0x190], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022BA08 movaps xmm1, [esp+0x190]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0022BA10 mulss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 0022BA14 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0022BA17 mulss xmm4, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022BA1B movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0022BA22 subss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0022BA26 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0022BA2A mulss xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022BA2E movaps [esp+0x30], xmm1
loc_0022BA33:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0022BA33 movss xmm0, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[6].f[0]));  // 0022BA3C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0022BA40 jnp 0x0022BA53
        c.xmm[0] = c.xmm[1];  // 0022BA42 movaps xmm0, xmm1
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022BA45 shufps xmm0, xmm1, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a / b; } }  // 0022BA49 divps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022BA4C movaps [esp+0x50], xmm2
        goto loc_0022BA79;  // 0022BA51 jmp 0x0022BA79
    }
    c.eax = R32(0x830640u);  // 0022BA53 mov eax, [0x00830640]
    c.ecx = R32(0x830644u);  // 0022BA58 mov ecx, [0x00830644]
    c.edx = R32(0x830648u);  // 0022BA5E mov edx, [0x00830648]
    W32(c.esp + 0x50u, c.eax);  // 0022BA64 mov [esp+0x50], eax
    c.eax = R32(0x83064Cu);  // 0022BA68 mov eax, [0x0083064C]
    W32(c.esp + 0x54u, c.ecx);  // 0022BA6D mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 0022BA71 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0022BA75 mov [esp+0x5C], eax
loc_0022BA79:
    LoadSS(c, 2, R32(c.esp + 0x32Cu));  // 0022BA79 movss xmm2, dword ptr [esp+0x32C]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022BA82 movaps xmm4, [0x0082E0B0]
    c.xmm[0] = c.xmm[2];  // 0022BA89 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);  // 0022BA8C mulss xmm0, [0x0083EBA8]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022BA94 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022BA98 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x330u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022BA9B movaps [esp+0x330], xmm0
    c.xmm[0] = c.xmm[1];  // 0022BAA3 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0022BAA6 mulss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0022BAAA movaps xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0022BAAD movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0022BAB0 mulss xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022BAB4 shufps xmm0, xmm0, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0022BAB8 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x330u));  // 0022BABC movss xmm1, dword ptr [esp+0x330]
    { uint32_t ea = (uint32_t)(c.esp + 0x340u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022BAC5 movaps [esp+0x340], xmm0
    LoadSS(c, 2, R32(c.esp + 0x340u));  // 0022BACD movss xmm2, dword ptr [esp+0x340]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022BAD6 shufps xmm2, xmm2, 0x00
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BADA shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[4];  // 0022BADE movaps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0022BAE1 xorps xmm0, [esp+0x50]
    c.xmm[3] = c.xmm[2];  // 0022BAE6 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022BAE9 shufps xmm3, xmm2, 0x00
    c.xmm[5] = c.xmm[0];  // 0022BAED movaps xmm5, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022BAF0 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 0022BAF3 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0022BAF6 subps xmm3, xmm5
    c.xmm[5] = c.xmm[1];  // 0022BAF9 movaps xmm5, xmm1
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0022BAFC shufps xmm5, xmm1, 0x00
    c.xmm[1] = c.xmm[0];  // 0022BB00 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022BB03 mulps xmm1, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = a ^ b; } }  // 0022BB06 xorps xmm4, xmm1
    c.xmm[5] = c.xmm[0];  // 0022BB09 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0022BB0C shufps xmm5, xmm0, 0x00
    c.xmm[6] = c.xmm[3];  // 0022BB10 movaps xmm6, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0022BB13 mulps xmm6, xmm5
    c.xmm[5] = c.xmm[2];  // 0022BB16 movaps xmm5, xmm2
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[0]; }  // 0022BB19 shufps xmm5, xmm1, 0x20
    { X86Xmm a = c.xmm[5], b = c.xmm[4]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0022BB1D shufps xmm5, xmm4, 0x58
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 0022BB21 addps xmm5, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x210u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0022BB24 movaps [esp+0x210], xmm5
    c.ecx = R32(c.esp + 0x210u);  // 0022BB2C mov ecx, [esp+0x210]
    c.edx = R32(c.esp + 0x214u);  // 0022BB33 mov edx, [esp+0x214]
    c.eax = R32(c.esp + 0x218u);  // 0022BB3A mov eax, [esp+0x218]
    c.xmm[5] = c.xmm[0];  // 0022BB41 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0022BB44 shufps xmm5, xmm0, 0x55
    c.xmm[6] = c.xmm[3];  // 0022BB48 movaps xmm6, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0022BB4B mulps xmm6, xmm5
    c.xmm[5] = c.xmm[4];  // 0022BB4E movaps xmm5, xmm4
    { X86Xmm a = c.xmm[5], b = c.xmm[2]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0022BB51 shufps xmm5, xmm2, 0x02
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0022BB55 shufps xmm5, xmm1, 0x08
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 0022BB59 addps xmm5, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0022BB5C movaps [esp+0x100], xmm5
    W32(c.esp + 0x270u, c.ecx);  // 0022BB64 mov [esp+0x270], ecx
    c.ecx = R32(c.esp + 0x21Cu);  // 0022BB6B mov ecx, [esp+0x21C]
    W32(c.esp + 0x274u, c.edx);  // 0022BB72 mov [esp+0x274], edx
    c.edx = R32(c.esp + 0x100u);  // 0022BB79 mov edx, [esp+0x100]
    W32(c.esp + 0x278u, c.eax);  // 0022BB80 mov [esp+0x278], eax
    c.eax = R32(c.esp + 0x104u);  // 0022BB87 mov eax, [esp+0x104]
    c.xmm[5] = c.xmm[0];  // 0022BB8E movaps xmm5, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BB91 shufps xmm1, xmm4, 0x01
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 0022BB95 shufps xmm5, xmm0, 0xAA
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022BB99 mulps xmm3, xmm5
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BB9C shufps xmm1, xmm2, 0x08
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022BBA0 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x1F0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022BBA3 movaps [esp+0x1F0], xmm1
    W32(c.esp + 0x27Cu, c.ecx);  // 0022BBAB mov [esp+0x27C], ecx
    c.ecx = R32(c.esp + 0x108u);  // 0022BBB2 mov ecx, [esp+0x108]
    W32(c.esp + 0x280u, c.edx);  // 0022BBB9 mov [esp+0x280], edx
    c.edx = R32(c.esp + 0x10Cu);  // 0022BBC0 mov edx, [esp+0x10C]
    W32(c.esp + 0x284u, c.eax);  // 0022BBC7 mov [esp+0x284], eax
    c.eax = R32(c.esp + 0x1F0u);  // 0022BBCE mov eax, [esp+0x1F0]
    W32(c.esp + 0x288u, c.ecx);  // 0022BBD5 mov [esp+0x288], ecx
    c.ecx = R32(c.esp + 0x1F4u);  // 0022BBDC mov ecx, [esp+0x1F4]
    W32(c.esp + 0x28Cu, c.edx);  // 0022BBE3 mov [esp+0x28C], edx
    c.edx = R32(c.esp + 0x1F8u);  // 0022BBEA mov edx, [esp+0x1F8]
    W32(c.esp + 0x290u, c.eax);  // 0022BBF1 mov [esp+0x290], eax
    c.eax = R32(c.esp + 0x1FCu);  // 0022BBF8 mov eax, [esp+0x1FC]
    W32(c.esp + 0x294u, c.ecx);  // 0022BBFF mov [esp+0x294], ecx
    W32(c.esp + 0x298u, c.edx);  // 0022BC06 mov [esp+0x298], edx
    W32(c.esp + 0x29Cu, c.eax);  // 0022BC0D mov [esp+0x29C], eax
    c.edx = R32(c.esp + 0x124u);  // 0022BC14 mov edx, [esp+0x124]
    c.eax = R32(c.esp + 0x128u);  // 0022BC1B mov eax, [esp+0x128]
    c.ecx = 0xCu;  // 0022BC22 mov ecx, 0x0C
    c.esi = c.esp + 0x270u;  // 0022BC27 lea esi, [esp+0x270]
    c.edi = c.esp + 0x2A0u;  // 0022BC2E lea edi, [esp+0x2A0]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022BC35 rep movsd
    c.ecx = R32(c.esp + 0x120u);  // 0022BC37 mov ecx, [esp+0x120]
    W32(c.esp + 0x2D0u, c.ecx);  // 0022BC3E mov [esp+0x2D0], ecx
    c.ecx = R32(c.esp + 0x12Cu);  // 0022BC45 mov ecx, [esp+0x12C]
    W32(c.esp + 0x2D4u, c.edx);  // 0022BC4C mov [esp+0x2D4], edx
    c.edx = R32(c.ebp + 0xCu);  // 0022BC53 mov edx, [ebp+0x0C]
    W32(c.esp + 0x2DCu, c.ecx);  // 0022BC56 mov [esp+0x2DC], ecx
    W32(c.esp + 0x2D8u, c.eax);  // 0022BC5D mov [esp+0x2D8], eax
    c.eax = R32(c.edx + 0x22Cu);  // 0022BC64 mov eax, [edx+0x22C]
    c.ecx = R32(c.eax + 0x20u);  // 0022BC6A mov ecx, [eax+0x20]
    c.edx = R32(c.esp + 0x14u);  // 0022BC6D mov edx, [esp+0x14]
    c.edi = c.ecx + c.edx * 1 + 0x30u;  // 0022BC71 lea edi, [ecx+edx*1+0x30]
    c.ebx = c.ebx << 6u;  // 0022BC75 shl ebx, 0x06
    c.eax = c.ebx + c.ecx * 1 + 0x30u;  // 0022BC78 lea eax, [ebx+ecx*1+0x30]
    c.ecx = c.eax;  // 0022BC7C mov ecx, eax
    c.edx = R32(c.ecx);  // 0022BC7E mov edx, [ecx]
    W32(c.esp + 0x60u, c.edx);  // 0022BC80 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022BC84 mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0022BC87 mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022BC8B mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BC8E mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 0022BC91 mov [esp+0x6C], ecx
    W32(c.esp + 0x68u, c.edx);  // 0022BC95 mov [esp+0x68], edx
    c.edx = c.eax + 0x10u;  // 0022BC99 lea edx, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x2A0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BC9C movaps xmm0, [esp+0x2A0]
    c.ecx = c.edx;  // 0022BCA4 mov ecx, edx
    c.esi = R32(c.ecx);  // 0022BCA6 mov esi, [ecx]
    W32(c.esp + 0x140u, c.esi);  // 0022BCA8 mov [esp+0x140], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BCAF mov esi, [ecx+0x04]
    W32(c.esp + 0x144u, c.esi);  // 0022BCB2 mov [esp+0x144], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BCB9 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BCBC mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14Cu, c.ecx);  // 0022BCBF mov [esp+0x14C], ecx
    W32(c.esp + 0x148u, c.esi);  // 0022BCC6 mov [esp+0x148], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022BCCD movaps xmm3, [esp+0x140]
    c.ebx = c.eax + 0x20u;  // 0022BCD5 lea ebx, [eax+0x20]
    c.ecx = c.ebx;  // 0022BCD8 mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022BCDA mov esi, [ecx]
    W32(c.esp + 0x230u, c.esi);  // 0022BCDC mov [esp+0x230], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BCE3 mov esi, [ecx+0x04]
    W32(c.esp + 0x234u, c.esi);  // 0022BCE6 mov [esp+0x234], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BCED mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BCF0 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x23Cu, c.ecx);  // 0022BCF3 mov [esp+0x23C], ecx
    W32(c.esp + 0x238u, c.esi);  // 0022BCFA mov [esp+0x238], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x230u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022BD01 movaps xmm2, [esp+0x230]
    c.ecx = c.eax;  // 0022BD09 mov ecx, eax
    c.esi = R32(c.ecx);  // 0022BD0B mov esi, [ecx]
    W32(c.esp + 0x180u, c.esi);  // 0022BD0D mov [esp+0x180], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BD14 mov esi, [ecx+0x04]
    W32(c.esp + 0x184u, c.esi);  // 0022BD17 mov [esp+0x184], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BD1E mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BD21 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0022BD24 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022BD27 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022BD2B mulps xmm2, xmm1
    W32(c.esp + 0x18Cu, c.ecx);  // 0022BD2E mov [esp+0x18C], ecx
    c.xmm[1] = c.xmm[0];  // 0022BD35 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022BD38 shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x188u, c.esi);  // 0022BD3C mov [esp+0x188], esi
    c.ecx = c.edx;  // 0022BD43 mov ecx, edx
    c.esi = R32(c.ecx);  // 0022BD45 mov esi, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022BD47 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022BD4A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BD4D shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BD51 movaps xmm0, [esp+0x60]
    W32(c.esp + 0x1C0u, c.esi);  // 0022BD56 mov [esp+0x1C0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BD5D mov esi, [ecx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022BD60 mulps xmm0, xmm1
    W32(c.esp + 0x1C4u, c.esi);  // 0022BD63 mov [esp+0x1C4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BD6A mov esi, [ecx+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BD6D addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BD70 addps xmm0, xmm2
    W32(c.esp + 0x2Cu, c.edi);  // 0022BD73 mov [esp+0x2C], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022BD77 movaps [esp+0x90], xmm0
    W32(c.esp + 0x1C8u, c.esi);  // 0022BD7F mov [esp+0x1C8], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0022BD86 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1CCu, c.ecx);  // 0022BD89 mov [esp+0x1CC], ecx
    c.ecx = c.ebx;  // 0022BD90 mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022BD92 mov esi, [ecx]
    W32(c.esp + 0x160u, c.esi);  // 0022BD94 mov [esp+0x160], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BD9B mov esi, [ecx+0x04]
    W32(c.esp + 0x164u, c.esi);  // 0022BD9E mov [esp+0x164], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BDA5 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BDA8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x16Cu, c.ecx);  // 0022BDAB mov [esp+0x16C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x2B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BDB2 movaps xmm0, [esp+0x2B0]
    W32(c.esp + 0x168u, c.esi);  // 0022BDBA mov [esp+0x168], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022BDC1 movaps xmm2, [esp+0x160]
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022BDC9 movaps xmm3, [esp+0x1C0]
    c.ecx = c.eax;  // 0022BDD1 mov ecx, eax
    c.esi = R32(c.ecx);  // 0022BDD3 mov esi, [ecx]
    W32(c.esp + 0x70u, c.esi);  // 0022BDD5 mov [esp+0x70], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BDD9 mov esi, [ecx+0x04]
    W32(c.esp + 0x74u, c.esi);  // 0022BDDC mov [esp+0x74], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BDE0 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BDE3 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x7Cu, c.ecx);  // 0022BDE6 mov [esp+0x7C], ecx
    W32(c.esp + 0x78u, c.esi);  // 0022BDEA mov [esp+0x78], esi
    c.ecx = c.edx;  // 0022BDEE mov ecx, edx
    c.esi = R32(c.ecx);  // 0022BDF0 mov esi, [ecx]
    W32(c.esp + 0x1A0u, c.esi);  // 0022BDF2 mov [esp+0x1A0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BDF9 mov esi, [ecx+0x04]
    W32(c.esp + 0x1A4u, c.esi);  // 0022BDFC mov [esp+0x1A4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BE03 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BE06 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1ACu, c.ecx);  // 0022BE09 mov [esp+0x1AC], ecx
    c.xmm[1] = c.xmm[0];  // 0022BE10 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022BE13 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022BE17 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022BE1A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022BE1D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022BE21 mulps xmm3, xmm1
    W32(c.esp + 0x1A8u, c.esi);  // 0022BE24 mov [esp+0x1A8], esi
    c.xmm[1] = c.xmm[0];  // 0022BE2B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BE2E shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BE32 movaps xmm0, [esp+0x180]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022BE3A mulps xmm0, xmm1
    c.ecx = c.ebx;  // 0022BE3D mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022BE3F mov esi, [ecx]
    W32(c.esp + 0x1E0u, c.esi);  // 0022BE41 mov [esp+0x1E0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BE48 mov esi, [ecx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BE4B addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022BE4E movaps xmm3, [esp+0x1A0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BE56 addps xmm0, xmm2
    W32(c.esp + 0x1E4u, c.esi);  // 0022BE59 mov [esp+0x1E4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BE60 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BE63 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1ECu, c.ecx);  // 0022BE66 mov [esp+0x1EC], ecx
    c.ecx = R32(c.esp + 0x90u);  // 0022BE6D mov ecx, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022BE74 movaps [esp+0xB0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x2C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BE7C movaps xmm0, [esp+0x2C0]
    W32(c.esp + 0x240u, c.ecx);  // 0022BE84 mov [esp+0x240], ecx
    c.ecx = R32(c.esp + 0x94u);  // 0022BE8B mov ecx, [esp+0x94]
    c.xmm[1] = c.xmm[0];  // 0022BE92 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022BE95 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x244u, c.ecx);  // 0022BE99 mov [esp+0x244], ecx
    c.ecx = R32(c.esp + 0x98u);  // 0022BEA0 mov ecx, [esp+0x98]
    W32(c.esp + 0x1E8u, c.esi);  // 0022BEA7 mov [esp+0x1E8], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x1E0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022BEAE movaps xmm2, [esp+0x1E0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022BEB6 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022BEB9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022BEBC shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022BEC0 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022BEC3 movaps xmm1, xmm0
    W32(c.esp + 0x248u, c.ecx);  // 0022BEC6 mov [esp+0x248], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 0022BECD mov ecx, [esp+0x9C]
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022BED4 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BED8 movaps xmm0, [esp+0x70]
    W32(c.esp + 0x24Cu, c.ecx);  // 0022BEDD mov [esp+0x24C], ecx
    c.ecx = R32(c.esp + 0xB0u);  // 0022BEE4 mov ecx, [esp+0xB0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022BEEB mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BEEE addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022BEF1 addps xmm0, xmm2
    W32(c.esp + 0x250u, c.ecx);  // 0022BEF4 mov [esp+0x250], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 0022BEFB mov ecx, [esp+0xB4]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022BF02 movaps [esp+0xD0], xmm0
    W32(c.esp + 0x254u, c.ecx);  // 0022BF0A mov [esp+0x254], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 0022BF11 mov ecx, [esp+0xB8]
    W32(c.esp + 0x258u, c.ecx);  // 0022BF18 mov [esp+0x258], ecx
    c.ecx = R32(c.esp + 0xBCu);  // 0022BF1F mov ecx, [esp+0xBC]
    W32(c.esp + 0x25Cu, c.ecx);  // 0022BF26 mov [esp+0x25C], ecx
    c.ecx = R32(c.esp + 0xD0u);  // 0022BF2D mov ecx, [esp+0xD0]
    W32(c.esp + 0x260u, c.ecx);  // 0022BF34 mov [esp+0x260], ecx
    c.ecx = R32(c.esp + 0xD4u);  // 0022BF3B mov ecx, [esp+0xD4]
    W32(c.esp + 0x264u, c.ecx);  // 0022BF42 mov [esp+0x264], ecx
    c.ecx = R32(c.esp + 0xD8u);  // 0022BF49 mov ecx, [esp+0xD8]
    W32(c.esp + 0x268u, c.ecx);  // 0022BF50 mov [esp+0x268], ecx
    c.ecx = R32(c.esp + 0xDCu);  // 0022BF57 mov ecx, [esp+0xDC]
    W32(c.esp + 0x26Cu, c.ecx);  // 0022BF5E mov [esp+0x26C], ecx
    c.ecx = 0xCu;  // 0022BF65 mov ecx, 0x0C
    c.esi = c.esp + 0x240u;  // 0022BF6A lea esi, [esp+0x240]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022BF71 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x2D0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022BF73 movaps xmm0, [esp+0x2D0]
    c.ecx = c.eax;  // 0022BF7B mov ecx, eax
    c.esi = R32(c.ecx);  // 0022BF7D mov esi, [ecx]
    W32(c.esp + 0x130u, c.esi);  // 0022BF7F mov [esp+0x130], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022BF86 mov esi, [ecx+0x04]
    W32(c.esp + 0x134u, c.esi);  // 0022BF89 mov [esp+0x134], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022BF90 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022BF93 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x13Cu, c.ecx);  // 0022BF96 mov [esp+0x13C], ecx
    c.ecx = R32(c.edx);  // 0022BF9D mov ecx, [edx]
    W32(c.esp + 0x110u, c.ecx);  // 0022BF9F mov [esp+0x110], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022BFA6 mov ecx, [edx+0x04]
    W32(c.esp + 0x114u, c.ecx);  // 0022BFA9 mov [esp+0x114], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022BFB0 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022BFB3 mov edx, [edx+0x0C]
    W32(c.esp + 0x118u, c.ecx);  // 0022BFB6 mov [esp+0x118], ecx
    c.ecx = R32(c.ebx);  // 0022BFBD mov ecx, [ebx]
    W32(c.esp + 0x11Cu, c.edx);  // 0022BFBF mov [esp+0x11C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0022BFC6 mov edx, [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022BFC9 movaps xmm3, [esp+0x110]
    LoadSS(c, 4, R32(c.ebp + 0x10u));  // 0022BFD1 movss xmm4, dword ptr [ebp+0x10]
    W32(c.esp + 0xF0u, c.ecx);  // 0022BFD6 mov [esp+0xF0], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 0022BFDD mov ecx, [ebx+0x08]
    W32(c.esp + 0xF4u, c.edx);  // 0022BFE0 mov [esp+0xF4], edx
    c.edx = R32(c.ebx + 0xCu);  // 0022BFE7 mov edx, [ebx+0x0C]
    c.eax = c.eax + 0x30u;  // 0022BFEA add eax, 0x30
    W32(c.esp + 0xF8u, c.ecx);  // 0022BFED mov [esp+0xF8], ecx
    c.ecx = R32(c.eax);  // 0022BFF4 mov ecx, [eax]
    W32(c.esp + 0xFCu, c.edx);  // 0022BFF6 mov [esp+0xFC], edx
    c.edx = R32(c.eax + 0x4u);  // 0022BFFD mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C000 movaps xmm2, [esp+0xF0]
    c.xmm[1] = c.xmm[0];  // 0022C008 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C00B shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C00F mulps xmm2, xmm1
    W32(c.esp + 0x150u, c.ecx);  // 0022C012 mov [esp+0x150], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022C019 mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[0];  // 0022C01C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C01F shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C023 mulps xmm3, xmm1
    W32(c.esp + 0x154u, c.edx);  // 0022C026 mov [esp+0x154], edx
    c.edx = R32(c.eax + 0xCu);  // 0022C02D mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x2Cu);  // 0022C030 mov eax, [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 0022C034 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C037 shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x138u, c.esi);  // 0022C03B mov [esp+0x138], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C042 movaps xmm0, [esp+0x130]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C04A mulps xmm0, xmm1
    W32(c.esp + 0x158u, c.ecx);  // 0022C04D mov [esp+0x158], ecx
    W32(c.esp + 0x15Cu, c.edx);  // 0022C054 mov [esp+0x15C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022C05B movaps xmm1, [esp+0x150]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C063 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C066 addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x310u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C069 movaps xmm3, [esp+0x310]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C071 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x2F0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C074 movaps xmm2, [esp+0x2F0]
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022C07C movaps [esp+0x170], xmm1
    c.ecx = R32(c.esp + 0x170u);  // 0022C084 mov ecx, [esp+0x170]
    c.edx = R32(c.esp + 0x174u);  // 0022C08B mov edx, [esp+0x174]
    c.eax = c.eax + 0x30u;  // 0022C092 add eax, 0x30
    W32(c.eax, c.ecx);  // 0022C095 mov [eax], ecx
    c.ecx = R32(c.esp + 0x178u);  // 0022C097 mov ecx, [esp+0x178]
    W32(c.eax + 0x4u, c.edx);  // 0022C09E mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x17Cu);  // 0022C0A1 mov edx, [esp+0x17C]
    W32(c.eax + 0x8u, c.ecx);  // 0022C0A8 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0022C0AB mov [eax+0x0C], edx
    c.esi = R32(c.esp + 0x24u);  // 0022C0AE mov esi, [esp+0x24]
loc_0022C0B2:
    c.eax = R32(c.esp + 0x18u);  // 0022C0B2 mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x1Cu);  // 0022C0B6 mov edi, [esp+0x1C]
    c.edx = R32(c.esp + 0x14u);  // 0022C0BA mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0022C0BE mov ecx, [esp+0x20]
    c.eax = c.eax + 1u;  // 0022C0C2 inc eax
    c.esi = c.esi + 0x60u;  // 0022C0C3 add esi, 0x60
    c.edi = c.edi + 0x10u;  // 0022C0C6 add edi, 0x10
    c.edx = c.edx + 0x40u;  // 0022C0C9 add edx, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.eax);  // 0022C0CE mov [esp+0x18], eax
    W32(c.esp + 0x24u, c.esi);  // 0022C0D2 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0022C0D6 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.edx);  // 0022C0DA mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022B589;  // 0022C0DE jl 0x0022B589
loc_0022C0E4:
    c.edi = Pop(c);  // 0022C0E4 pop edi
    c.esi = Pop(c);  // 0022C0E5 pop esi
    c.ebx = Pop(c);  // 0022C0E6 pop ebx
    c.esp = c.ebp;  // 0022C0E7 mov esp, ebp
    c.ebp = Pop(c);  // 0022C0E9 pop ebp
    return Ret(c, 0xC);  // 0022C0EA ret 0x0C
}

// PhysJoint_DebugDraw (0022DD40): (edi the joint; its flags; ret 4) the joint's debug picture: "Hinge" and "Swivel" with the axes, Min and MAX marks and angles as lines and text
void PhysJoint_DebugDraw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0022DD40 push ebp
    c.ebp = c.esp;  // 0022DD41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022DD43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x144u;  // 0022DD46 sub esp, 0x144
    Push(c, c.ebx);  // 0022DD4C push ebx
    Push(c, c.esi);  // 0022DD4D push esi
    Push(c, c.edi);  // 0022DD4E push edi
    c.edi = c.ecx;  // 0022DD4F mov edi, ecx
    if (c.edi == 0) goto loc_0022EB5F;  // 0022DD53 jz 0x0022EB5F
    c.xmm[1] = X86Xmm{};  // 0022DD59 xorps xmm1, xmm1
    LoadSS(c, 0, R32(0x83EB20u));  // 0022DD5C movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(c.edi + 0x30u);  // 0022DD64 mov eax, [edi+0x30]
    ua = (c.eax & 0xFF); ub = 0x10u;
    c.esi = R32(c.edi);  // 0022DD69 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 0022DD6B mov ebx, [edi+0x04]
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 0022DD6E movss [esp+0xD4], xmm1
    W32(c.esp + 0xD8u, c.xmm[1].u[0]);  // 0022DD77 movss [esp+0xD8], xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 0022DD80 movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x6Cu, 0x1A4u);  // 0022DD88 mov dword ptr [esp+0x6C], 0x1A4
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0022DD90 movss [esp+0xD0], xmm0
    W32(c.esp + 0xDCu, c.xmm[1].u[0]);  // 0022DD99 movss [esp+0xDC], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0022DDA2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0022DDA8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0022DDAE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0022DDB4 movss [esp+0x4C], xmm1
    if ((ua & ub) == 0) goto loc_0022E25B;  // 0022DDBA jz 0x0022E25B
    if ((uint32_t(R8(c.ebp + 0x8u)) & 0x1u) == 0) goto loc_0022EB5F;  // 0022DDC4 jz 0x0022EB5F
    Push(c, 0x3F800000u);  // 0022DDCA push 0x3F800000
    Push(c, 0x0u);  // 0022DDCF push 0x00
    Push(c, 0x1BAu);  // 0022DDD1 push 0x1BA
    Push(c, 0x1A4u);  // 0022DDD6 push 0x1A4
    Push(c, 0x83C644u);  // 0022DDDB push 0x83C644
    c.eax = c.esp + 0x54u;  // 0022DDE0 lea eax, [esp+0x54]
    CallAt(c, 0x0023BF30, 0x0022DDE9);  // 0022DDE4 call 0x0023BF30
    c.eax = c.edi + 0x10u;  // 0022DDE9 lea eax, [edi+0x10]
    c.ecx = R32(c.eax);  // 0022DDEC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022DDEE mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0022DDF1 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DDF5 mov ecx, [eax+0x08]
    W32(c.esp + 0x58u, c.edx);  // 0022DDF8 mov [esp+0x58], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DDFC mov edx, [eax+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 0022DDFF mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 0022DE03 mov [esp+0x60], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022DE07 movaps xmm0, [esp+0x54]
    c.eax = c.esi;  // 0022DE0C mov eax, esi
    c.ecx = R32(c.eax);  // 0022DE0E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022DE10 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0022DE13 mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DE17 mov ecx, [eax+0x08]
    W32(c.esp + 0x28u, c.edx);  // 0022DE1A mov [esp+0x28], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DE1E mov edx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0022DE21 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0022DE25 mov [esp+0x30], edx
    c.eax = c.esi + 0x10u;  // 0022DE29 lea eax, [esi+0x10]
    W32(c.esp + 0x8Cu, c.eax);  // 0022DE2C mov [esp+0x8C], eax
    c.ecx = R32(c.eax);  // 0022DE33 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022DE35 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0022DE38 mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DE3C mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 0022DE3F mov [esp+0x48], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DE43 mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0022DE46 mov [esp+0x4C], ecx
    c.eax = c.esi + 0x20u;  // 0022DE4A lea eax, [esi+0x20]
    W32(c.esp + 0x84u, c.eax);  // 0022DE4D mov [esp+0x84], eax
    c.ecx = R32(c.eax);  // 0022DE54 mov ecx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0022DE56 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 0022DE5A mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022DE5D movaps xmm3, [esp+0x44]
    W32(c.esp + 0xA4u, c.ecx);  // 0022DE62 mov [esp+0xA4], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DE69 mov ecx, [eax+0x08]
    W32(c.esp + 0xA8u, c.edx);  // 0022DE6C mov [esp+0xA8], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DE73 mov edx, [eax+0x0C]
    W32(c.esp + 0xACu, c.ecx);  // 0022DE76 mov [esp+0xAC], ecx
    c.xmm[1] = c.xmm[0];  // 0022DE7D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022DE80 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0xB0u, c.edx);  // 0022DE84 mov [esp+0xB0], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022DE8B movaps xmm2, [esp+0xA4]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022DE93 mulps xmm2, xmm1
    c.eax = c.esi + 0x30u;  // 0022DE96 lea eax, [esi+0x30]
    c.ecx = R32(c.eax);  // 0022DE99 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022DE9B mov edx, [eax+0x04]
    c.xmm[1] = c.xmm[0];  // 0022DE9E movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022DEA1 shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x34u, c.ecx);  // 0022DEA5 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DEA9 mov ecx, [eax+0x08]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022DEAC mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022DEAF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022DEB2 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022DEB6 movaps xmm0, [esp+0x24]
    W32(c.esp + 0x38u, c.edx);  // 0022DEBB mov [esp+0x38], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DEBF mov edx, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0022DEC2 mov [esp+0x3C], ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022DEC6 mulps xmm0, xmm1
    c.eax = c.edi + 0xF0u;  // 0022DEC9 lea eax, [edi+0xF0]
    c.ecx = R32(c.eax);  // 0022DECF mov ecx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0022DED1 mov [esp+0x40], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022DED5 movaps xmm1, [esp+0x34]
    c.edx = R32(c.eax + 0x4u);  // 0022DEDA mov edx, [eax+0x04]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022DEDD addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0022DEE0 movaps xmm0, xmm1
    W32(c.esp + 0x34u, c.ecx);  // 0022DEE3 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DEE7 mov ecx, [eax+0x08]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022DEEA addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022DEED addps xmm0, xmm2
    c.esp = c.esp + 0x14u;  // 0022DEF0 add esp, 0x14
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022DEF3 movaps [esp+0x90], xmm0
    W32(c.esp + 0x24u, c.edx);  // 0022DEFB mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.ecx);  // 0022DEFF mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0xCu);  // 0022DF03 mov edx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 0022DF06 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022DF0A movaps xmm1, [esp+0x20]
    c.eax = c.ebx;  // 0022DF0F mov eax, ebx
    c.ecx = R32(c.eax);  // 0022DF11 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022DF13 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0022DF16 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022DF1A mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 0022DF1D mov [esp+0x48], ecx
    W32(c.esp + 0x44u, c.edx);  // 0022DF21 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 0022DF25 mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0022DF28 mov [esp+0x4C], edx
    c.eax = c.ebx + 0x10u;  // 0022DF2C lea eax, [ebx+0x10]
    c.ecx = c.eax;  // 0022DF2F mov ecx, eax
    c.edx = R32(c.ecx);  // 0022DF31 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0022DF33 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022DF37 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022DF3A mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022DF3E mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022DF41 mov ecx, [ecx+0x0C]
    LoadSS(c, 2, R32(0x83EEF8u));  // 0022DF44 movss xmm2, dword ptr [0x0083EEF8]
    W32(c.esp + 0x3Cu, c.ecx);  // 0022DF4C mov [esp+0x3C], ecx
    c.ecx = c.ebx + 0x20u;  // 0022DF50 lea ecx, [ebx+0x20]
    W32(c.esp + 0x7Cu, c.ecx);  // 0022DF53 mov [esp+0x7C], ecx
    W32(c.esp + 0x38u, c.edx);  // 0022DF57 mov [esp+0x38], edx
    c.edx = R32(c.ecx);  // 0022DF5B mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022DF5D movaps xmm5, [esp+0x30]
    W32(c.esp + 0x10u, c.edx);  // 0022DF62 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022DF66 mov edx, [ecx+0x04]
    c.xmm[3] = c.xmm[1];  // 0022DF69 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0022DF6C shufps xmm3, xmm1, 0xAA
    W32(c.esp + 0x14u, c.edx);  // 0022DF70 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022DF74 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022DF77 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0022DF7A mov [esp+0x1C], ecx
    ua = uint32_t(R8(c.edi + 0x30u)); ub = 0x40u;
    W32(c.esp + 0x18u, c.edx);  // 0022DF82 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022DF86 movaps xmm4, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022DF8B mulps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0022DF8E movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022DF91 shufps xmm3, xmm1, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022DF95 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[1];  // 0022DF98 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022DF9B shufps xmm3, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022DF9F movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022DFA4 mulps xmm1, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022DFA7 addps xmm1, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022DFAA addps xmm1, xmm4
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022DFAD shufps xmm2, xmm2, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022DFB1 mulps xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 0022DFB4 movaps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022DFB7 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022DFBA addps xmm1, xmm3
    W32(c.esp + 0x74u, c.eax);  // 0022DFBD mov [esp+0x74], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022DFC1 movaps [esp+0xA0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022DFC9 movaps [esp+0x40], xmm1
    if ((ua & ub) != 0) {  // 0022DFCE jz 0x0022E03A
        Push(c, 0x3F800000u);  // 0022DFD0 push 0x3F800000
        Push(c, 0x0u);  // 0022DFD5 push 0x00
        Push(c, 0x1BAu);  // 0022DFD7 push 0x1BA
        Push(c, 0x1FEu);  // 0022DFDC push 0x1FE
        Push(c, 0x83C640u);  // 0022DFE1 push 0x83C640
        c.eax = c.esp + 0xE4u;  // 0022DFE6 lea eax, [esp+0xE4]
        W32(c.esp + 0x80u, 0x1FEu);  // 0022DFED mov dword ptr [esp+0x80], 0x1FE
        CallAt(c, 0x0023BF30, 0x0022DFFD);  // 0022DFF8 call 0x0023BF30
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022DFFD movaps xmm0, [esp+0x54]
        { uint32_t ea = (uint32_t)(c.esp + 0xB4u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022E002 movaps xmm2, [esp+0xB4]
        c.edx = c.esp + 0x94u;  // 0022E00A lea edx, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E011 movups [edx], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E014 movaps xmm0, [esp+0xA4]
        c.eax = c.esp + 0x94u;  // 0022E01C lea eax, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E023 movups [eax], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E026 movaps xmm0, [esp+0xA4]
        c.eax = R32(c.esp + 0x88u);  // 0022E02E mov eax, [esp+0x88]
        c.esp = c.esp + 0x14u;  // 0022E035 add esp, 0x14
        goto loc_0022E04E;  // 0022E038 jmp 0x0022E04E
    }
    c.ecx = c.esp + 0x80u;  // 0022E03A lea ecx, [esp+0x80]
    c.edx = c.esp + 0x80u;  // 0022E041 lea edx, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E048 movups [ecx], xmm1
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E04B movups [edx], xmm0
loc_0022E04E:
    c.ecx = c.edi + 0x100u;  // 0022E04E lea ecx, [edi+0x100]
    c.edx = R32(c.ecx);  // 0022E054 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0022E056 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E05A mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0022E05D mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E061 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E064 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0022E067 mov [esp+0x28], edx
    c.edx = R32(c.ebx);  // 0022E06B mov edx, [ebx]
    W32(c.esp + 0x2Cu, c.ecx);  // 0022E06D mov [esp+0x2C], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 0022E071 mov ecx, [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E074 movaps xmm1, [esp+0x20]
    W32(c.esp + 0x50u, c.edx);  // 0022E079 mov [esp+0x50], edx
    c.edx = R32(c.ebx + 0x8u);  // 0022E07D mov edx, [ebx+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 0022E080 mov [esp+0x54], ecx
    c.ecx = R32(c.ebx + 0xCu);  // 0022E084 mov ecx, [ebx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 0022E087 mov [esp+0x58], edx
    c.edx = R32(c.eax);  // 0022E08B mov edx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0022E08D mov [esp+0x5C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0022E091 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0022E094 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0022E098 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022E09B mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0022E09E mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x7Cu);  // 0022E0A2 mov eax, [esp+0x7C]
    W32(c.esp + 0x34u, c.ecx);  // 0022E0A6 mov [esp+0x34], ecx
    c.ecx = R32(c.eax);  // 0022E0AA mov ecx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0022E0AC mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x4u);  // 0022E0B0 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022E0B3 movaps xmm5, [esp+0x30]
    c.xmm[3] = c.xmm[1];  // 0022E0B8 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0022E0BB shufps xmm3, xmm1, 0xAA
    W32(c.esp + 0x10u, c.ecx);  // 0022E0BF mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E0C3 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0022E0C6 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E0CA mov edx, [eax+0x0C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x30u)));  // 0022E0CD mov al, byte ptr [edi+0x30]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x18u, c.ecx);  // 0022E0D2 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0022E0D6 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E0DA movaps xmm4, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E0DF mulps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0022E0E2 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022E0E5 shufps xmm3, xmm1, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022E0E9 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[1];  // 0022E0EC movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022E0EF shufps xmm3, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E0F3 movaps xmm1, [esp+0x50]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022E0F8 mulps xmm1, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E0FB addps xmm1, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E0FE addps xmm1, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022E101 mulps xmm1, xmm2
    c.xmm[3] = c.xmm[1];  // 0022E104 movaps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E107 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E10A addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E10D movaps [esp+0x40], xmm1
    if (int8_t(ua) < 0) {  // 0022E112 jns 0x0022E16F
        c.eax = R32(c.esp + 0x6Cu);  // 0022E114 mov eax, [esp+0x6C]
        Push(c, 0x3F800000u);  // 0022E118 push 0x3F800000
        Push(c, 0x0u);  // 0022E11D push 0x00
        c.eax = c.eax + 0x5Au;  // 0022E11F add eax, 0x5A
        Push(c, 0x1BAu);  // 0022E122 push 0x1BA
        Push(c, c.eax);  // 0022E127 push eax
        Push(c, 0x83C63Cu);  // 0022E128 push 0x83C63C
        c.eax = c.esp + 0xE4u;  // 0022E12D lea eax, [esp+0xE4]
        CallAt(c, 0x0023BF30, 0x0022E139);  // 0022E134 call 0x0023BF30
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E139 movaps xmm0, [esp+0x54]
        { uint32_t ea = (uint32_t)(c.esp + 0xB4u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022E13E movaps xmm2, [esp+0xB4]
        c.ecx = c.esp + 0x94u;  // 0022E146 lea ecx, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E14D movups [ecx], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E150 movaps xmm0, [esp+0xA4]
        c.edx = c.esp + 0x94u;  // 0022E158 lea edx, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E15F movups [edx], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E162 movaps xmm0, [esp+0xA4]
        c.esp = c.esp + 0x14u;  // 0022E16A add esp, 0x14
        goto loc_0022E183;  // 0022E16D jmp 0x0022E183
    }
    c.eax = c.esp + 0x80u;  // 0022E16F lea eax, [esp+0x80]
    c.ecx = c.esp + 0x80u;  // 0022E176 lea ecx, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E17D movups [eax], xmm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E180 movups [ecx], xmm0
loc_0022E183:
    c.eax = R32(c.esp + 0x78u);  // 0022E183 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x70u);  // 0022E187 mov ecx, [esp+0x70]
    c.edi = c.edi + 0xE0u;  // 0022E18B add edi, 0xE0
    c.edx = R32(c.edi);  // 0022E191 mov edx, [edi]
    W32(c.esp + 0x50u, c.edx);  // 0022E193 mov [esp+0x50], edx
    c.edx = R32(c.edi + 0x4u);  // 0022E197 mov edx, [edi+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0022E19A mov [esp+0x54], edx
    c.edx = R32(c.edi + 0x8u);  // 0022E19E mov edx, [edi+0x08]
    W32(c.esp + 0x58u, c.edx);  // 0022E1A1 mov [esp+0x58], edx
    c.edx = R32(c.edi + 0xCu);  // 0022E1A5 mov edx, [edi+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 0022E1A8 mov [esp+0x5C], edx
    c.edx = R32(c.esi);  // 0022E1AC mov edx, [esi]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E1AE movaps xmm1, [esp+0x50]
    W32(c.esp + 0x30u, c.edx);  // 0022E1B3 mov [esp+0x30], edx
    c.edx = R32(c.esi + 0x4u);  // 0022E1B7 mov edx, [esi+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022E1BA mov [esp+0x34], edx
    c.edx = R32(c.esi + 0x8u);  // 0022E1BE mov edx, [esi+0x08]
    W32(c.esp + 0x38u, c.edx);  // 0022E1C1 mov [esp+0x38], edx
    c.edx = R32(c.esi + 0xCu);  // 0022E1C5 mov edx, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0022E1C8 mov [esp+0x3C], edx
    c.edx = R32(c.eax);  // 0022E1CC mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0022E1CE mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 0022E1D2 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0022E1D5 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0022E1D9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022E1DC mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0022E1DF mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0022E1E3 mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 0022E1E5 mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022E1E9 mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022E1EC movaps xmm5, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 0022E1F1 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E1F5 mov edx, [ecx+0x08]
    c.xmm[3] = c.xmm[1];  // 0022E1F8 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0022E1FB shufps xmm3, xmm1, 0xAA
    W32(c.esp + 0x24u, c.eax);  // 0022E1FF mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022E203 mov eax, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0022E206 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0022E20A mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E20E movaps xmm4, [esp+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E213 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0022E216 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022E219 shufps xmm3, xmm1, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022E21D mulps xmm5, xmm3
    c.xmm[3] = c.xmm[1];  // 0022E220 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022E223 shufps xmm3, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E227 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022E22C mulps xmm1, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E22F addps xmm1, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E232 addps xmm1, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022E235 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0022E238 movaps xmm2, xmm0
    c.ecx = c.esp + 0x80u;  // 0022E23B lea ecx, [esp+0x80]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022E242 addps xmm2, xmm1
    c.edx = c.esp + 0x80u;  // 0022E245 lea edx, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022E24C movups [ecx], xmm2
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E24F movups [edx], xmm0
    c.edi = Pop(c);  // 0022E252 pop edi
    c.esi = Pop(c);  // 0022E253 pop esi
    c.ebx = Pop(c);  // 0022E254 pop ebx
    c.esp = c.ebp;  // 0022E255 mov esp, ebp
    c.ebp = Pop(c);  // 0022E257 pop ebp
    return Ret(c, 0x4);  // 0022E258 ret 0x04
loc_0022E25B:
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_0022EB5F;  // 0022E25D jz 0x0022EB5F
    Push(c, 0x3F800000u);  // 0022E263 push 0x3F800000
    Push(c, 0x0u);  // 0022E268 push 0x00
    Push(c, 0x1BAu);  // 0022E26A push 0x1BA
    Push(c, 0x1A4u);  // 0022E26F push 0x1A4
    Push(c, 0x83C634u);  // 0022E274 push 0x83C634
    c.eax = c.esp + 0x54u;  // 0022E279 lea eax, [esp+0x54]
    CallAt(c, 0x0023BF30, 0x0022E282);  // 0022E27D call 0x0023BF30
    c.eax = c.edi + 0xA0u;  // 0022E282 lea eax, [edi+0xA0]
    c.ecx = R32(c.eax);  // 0022E288 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022E28A mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0022E28D mov [esp+0x64], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E291 mov ecx, [eax+0x08]
    W32(c.esp + 0x68u, c.edx);  // 0022E294 mov [esp+0x68], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E298 mov edx, [eax+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 0022E29B mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0022E29F mov [esp+0x70], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E2A3 movaps xmm0, [esp+0x64]
    c.eax = c.esi;  // 0022E2A8 mov eax, esi
    c.ecx = R32(c.eax);  // 0022E2AA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022E2AC mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0022E2AF mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E2B3 mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 0022E2B6 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E2BA mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0022E2BD mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0022E2C1 mov [esp+0x50], edx
    c.eax = c.esi + 0x10u;  // 0022E2C5 lea eax, [esi+0x10]
    c.ecx = c.eax;  // 0022E2C8 mov ecx, eax
    c.edx = R32(c.ecx);  // 0022E2CA mov edx, [ecx]
    W32(c.esp + 0x24u, c.edx);  // 0022E2CC mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E2D0 mov edx, [ecx+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0022E2D3 mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E2D7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E2DA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x30u, c.ecx);  // 0022E2DD mov [esp+0x30], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0022E2E1 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E2E5 movaps xmm3, [esp+0x24]
    c.ecx = c.esi + 0x20u;  // 0022E2EA lea ecx, [esi+0x20]
    W32(c.esp + 0x84u, c.ecx);  // 0022E2ED mov [esp+0x84], ecx
    c.edx = R32(c.ecx);  // 0022E2F4 mov edx, [ecx]
    W32(c.esp + 0x34u, c.edx);  // 0022E2F6 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E2FA mov edx, [ecx+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0022E2FD mov [esp+0x38], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E301 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E304 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0022E307 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.ecx);  // 0022E30B mov [esp+0x40], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022E30F movaps xmm2, [esp+0x34]
    c.edx = c.edi + 0xB0u;  // 0022E314 lea edx, [edi+0xB0]
    c.ecx = R32(c.edx);  // 0022E31A mov ecx, [edx]
    W32(c.esp + 0x64u, c.ecx);  // 0022E31C mov [esp+0x64], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022E320 mov ecx, [edx+0x04]
    c.xmm[1] = c.xmm[0];  // 0022E323 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022E326 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x68u, c.ecx);  // 0022E32A mov [esp+0x68], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022E32E mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E331 mov edx, [edx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022E334 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E337 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022E33A shufps xmm1, xmm0, 0x55
    W32(c.esp + 0x6Cu, c.ecx);  // 0022E33E mov [esp+0x6C], ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022E342 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E345 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022E348 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E34C movaps xmm0, [esp+0x44]
    W32(c.esp + 0x70u, c.edx);  // 0022E351 mov [esp+0x70], edx
    c.ecx = c.ebx;  // 0022E355 mov ecx, ebx
    c.edx = R32(c.ecx);  // 0022E357 mov edx, [ecx]
    W32(c.esp + 0x44u, c.edx);  // 0022E359 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E35D mov edx, [ecx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E360 mulps xmm0, xmm1
    W32(c.esp + 0x48u, c.edx);  // 0022E363 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E367 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E36A mov ecx, [ecx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E36D addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E370 addps xmm0, xmm2
    c.esp = c.esp + 0x14u;  // 0022E373 add esp, 0x14
    W32(c.esp + 0x6Cu, 0x1FEu);  // 0022E376 mov dword ptr [esp+0x6C], 0x1FE
    W32(c.esp + 0x78u, c.eax);  // 0022E37E mov [esp+0x78], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E382 movaps [esp+0x80], xmm0
    W32(c.esp + 0x38u, c.edx);  // 0022E38A mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0022E38E mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E392 movaps xmm0, [esp+0x50]
    c.ecx = c.ebx + 0x10u;  // 0022E397 lea ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0022E39A mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0022E39C mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E3A0 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0022E3A3 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E3A7 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E3AA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0022E3AD mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.edx);  // 0022E3B1 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E3B5 movaps xmm3, [esp+0x10]
    c.ecx = c.ebx + 0x20u;  // 0022E3BA lea ecx, [ebx+0x20]
    c.edx = R32(c.ecx);  // 0022E3BD mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0022E3BF mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E3C3 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0022E3C6 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E3CA mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E3CD mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0022E3D0 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.edx);  // 0022E3D4 mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022E3D8 movaps xmm2, [esp+0x20]
    c.edx = c.edi + 0x10u;  // 0022E3DD lea edx, [edi+0x10]
    c.ecx = R32(c.edx);  // 0022E3E0 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 0022E3E2 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022E3E6 mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0022E3E9 mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022E3ED mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E3F0 mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 0022E3F3 mov [esp+0x58], ecx
    c.xmm[1] = c.xmm[0];  // 0022E3F7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022E3FA shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022E3FE mulps xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 0022E401 movaps xmm1, xmm2
    W32(c.esp + 0x5Cu, c.edx);  // 0022E404 mov [esp+0x5C], edx
    c.xmm[2] = c.xmm[0];  // 0022E408 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022E40B shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022E40F mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0022E412 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022E415 shufps xmm2, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E419 movaps xmm0, [esp+0x30]
    c.ecx = c.esi;  // 0022E41E mov ecx, esi
    c.edx = R32(c.ecx);  // 0022E420 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0022E422 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E426 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022E429 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E42D mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E430 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0022E433 mov [esp+0x3C], ecx
    W32(c.esp + 0x38u, c.edx);  // 0022E437 mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 0022E43B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0022E43D mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0022E440 mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x70u);  // 0022E444 mov ecx, [esp+0x70]
    W32(c.esp + 0x10u, c.edx);  // 0022E448 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 0022E44C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022E44F mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0022E452 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0022E456 mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 0022E458 mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022E45C mov eax, [ecx+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0022E45F mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E463 mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 0022E466 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022E46A mov eax, [ecx+0x0C]
    c.ecx = c.esi + 0x30u;  // 0022E46D lea ecx, [esi+0x30]
    W32(c.esp + 0x28u, c.edx);  // 0022E470 mov [esp+0x28], edx
    c.edx = R32(c.ecx);  // 0022E474 mov edx, [ecx]
    W32(c.esp + 0x2Cu, c.eax);  // 0022E476 mov [esp+0x2C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022E47A mov eax, [ecx+0x04]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E47D mulps xmm0, xmm2
    W32(c.esp + 0x40u, c.edx);  // 0022E480 mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E484 mov edx, [ecx+0x08]
    c.xmm[2] = c.xmm[0];  // 0022E487 movaps xmm2, xmm0
    W32(c.esp + 0x44u, c.eax);  // 0022E48A mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022E48E mov eax, [ecx+0x0C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022E491 addps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022E494 addps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022E497 movaps [esp+0xF0], xmm2
    W32(c.esp + 0x48u, c.edx);  // 0022E49F mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0022E4A3 mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E4A7 movaps xmm0, [esp+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E4AC movaps xmm3, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E4B1 movaps xmm4, [esp+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 0022E4B6 mov ecx, [ebp+0x08]
    c.xmm[1] = c.xmm[0];  // 0022E4B9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022E4BC shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022E4C0 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E4C3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022E4C6 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E4CA mulps xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E4CD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022E4D0 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E4D4 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E4D9 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E4DC movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E4E1 addps xmm1, xmm0
    c.ecx = c.ecx >> 1u;  // 0022E4E4 shr ecx, 0x01
    ua = (c.ecx & 0xFF); ub = 0x1u;
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E4E9 addps xmm1, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022E4EC addps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E4EF movaps [esp+0x90], xmm1
    if ((ua & ub) == 0) goto loc_0022E776;  // 0022E4F7 jz 0x0022E776
    c.eax = R32(c.edi + 0x194u);  // 0022E4FD mov eax, [edi+0x194]
    c.ecx = 0u;  // 0022E503 xor ecx, ecx
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 0022E507 jle 0x0022E532
        LoadSS(c, 0, R32(0x83EEF8u));  // 0022E509 movss xmm0, dword ptr [0x0083EEF8]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0022E511 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022E515 mulps xmm2, xmm0
        c.edx = c.esp + 0xC0u;  // 0022E518 lea edx, [esp+0xC0]
        c.xmm[0] = c.xmm[1];  // 0022E51F movaps xmm0, xmm1
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E522 addps xmm0, xmm2
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E525 movups [edx], xmm0
        c.edx = c.esp + 0xC0u;  // 0022E528 lea edx, [esp+0xC0]
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E52F movups [edx], xmm1
    }
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x7Cu, c.ecx);  // 0022E534 mov [esp+0x7C], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022E776;  // 0022E538 jle 0x0022E776
    LoadSS(c, 3, R32(0x83EEF8u));  // 0022E53E movss xmm3, dword ptr [0x0083EEF8]
    c.xmm[0] = X86Xmm{};  // 0022E546 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB24u));  // 0022E549 movss xmm2, dword ptr [0x0083EB24]
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022E551 shufps xmm3, xmm3, 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0022E555 movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0022E55B movss [esp+0x4C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022E561 movaps [esp+0xC0], xmm3
    W32(c.esp + 0x74u, c.ecx);  // 0022E569 mov [esp+0x74], ecx
    goto loc_0022E582;  // 0022E56D jmp 0x0022E582
loc_0022E56F:
    c.xmm[0] = X86Xmm{};  // 0022E56F xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E572 movaps xmm1, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E57A movaps xmm3, [esp+0xC0]
loc_0022E582:
    c.edx = R32(c.esp + 0x74u);  // 0022E582 mov edx, [esp+0x74]
    c.eax = R32(c.edi + 0x190u);  // 0022E586 mov eax, [edi+0x190]
    c.ecx = R32(c.esp + 0x7Cu);  // 0022E58C mov ecx, [esp+0x7C]
    LoadSS(c, 2, R32(0x83EB20u));  // 0022E590 movss xmm2, dword ptr [0x0083EB20]
    c.eax = c.eax + c.edx;  // 0022E598 add eax, edx
    c.edx = 0x1u;  // 0022E59A mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0022E59F shl edx, cl
    c.ecx = R32(c.edi + 0x30u);  // 0022E5A1 mov ecx, [edi+0x30]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0022E5A4 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0022E5AA movss [esp+0x48], xmm2
    if ((c.ecx & c.edx) != 0) {  // 0022E5B2 jz 0x0022E5C0
        W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0022E5B4 movss [esp+0x40], xmm2
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0022E5BA movss [esp+0x48], xmm0
    }
    c.ecx = c.eax;  // 0022E5C0 mov ecx, eax
    x87_push(c, double(F(c.eax + 0x10u)));  // 0022E5C2 fld [eax+0x10]
    c.edx = R32(c.ecx);  // 0022E5C5 mov edx, [ecx]
    W32(c.esp + 0x50u, c.edx);  // 0022E5C7 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E5CB mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0022E5CE mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E5D2 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E5D5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 0022E5D8 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 0022E5DC mov [esp+0x5C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E5E0 movaps xmm0, [esp+0x50]
    c.edx = c.esi;  // 0022E5E5 mov edx, esi
    c.ecx = R32(c.edx);  // 0022E5E7 mov ecx, [edx]
    W32(c.esp + 0x30u, c.ecx);  // 0022E5E9 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022E5ED mov ecx, [edx+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0022E5F0 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022E5F4 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E5F7 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.ecx);  // 0022E5FA mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x78u);  // 0022E5FE mov ecx, [esp+0x78]
    W32(c.esp + 0x3Cu, c.edx);  // 0022E602 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 0022E606 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0022E608 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E60C mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0022E60F mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E613 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022E616 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0022E619 mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x70u);  // 0022E61D mov edx, [esp+0x70]
    W32(c.esp + 0x1Cu, c.ecx);  // 0022E621 mov [esp+0x1C], ecx
    c.ecx = R32(c.edx);  // 0022E625 mov ecx, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022E627 movaps xmm5, [esp+0x10]
    W32(c.esp + 0x20u, c.ecx);  // 0022E62C mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022E630 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0022E633 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022E637 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E63A mov edx, [edx+0x0C]
    c.xmm[2] = c.xmm[0];  // 0022E63D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0022E640 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 0022E644 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0022E648 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E64C movaps xmm4, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E651 mulps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 0022E654 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022E657 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022E65B mulps xmm5, xmm2
    c.xmm[2] = c.xmm[0];  // 0022E65E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022E661 shufps xmm2, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E665 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E66A mulps xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0xACu));  // 0022E66D movss xmm2, dword ptr [esp+0xAC]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E676 addps xmm0, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E679 addps xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 0022E67C movaps xmm4, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E67F mulps xmm4, xmm3
    c.xmm[3] = c.xmm[1];  // 0022E682 movaps xmm3, xmm1
    c.ecx = c.esp + 0xA0u;  // 0022E685 lea ecx, [esp+0xA0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0022E68C addps xmm3, xmm4
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022E68F movups [ecx], xmm3
    W32(c.esp + 0xACu, c.xmm[2].u[0]);  // 0022E692 movss [esp+0xAC], xmm2
    LoadSS(c, 2, R32(c.esp + 0xBCu));  // 0022E69B movss xmm2, dword ptr [esp+0xBC]
    c.edx = c.esp + 0xB0u;  // 0022E6A4 lea edx, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E6AB movups [edx], xmm1
    W32(c.esp + 0xBCu, c.xmm[2].u[0]);  // 0022E6AE movss [esp+0xBC], xmm2
    LoadSS(c, 2, R32(c.esp + 0xECu));  // 0022E6B7 movss xmm2, dword ptr [esp+0xEC]
    c.ecx = c.esp + 0xE0u;  // 0022E6C0 lea ecx, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022E6C7 movups [ecx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 0022E6CA movss xmm0, dword ptr [esp+0x10C]
    c.edx = c.esp + 0x100u;  // 0022E6D3 lea edx, [esp+0x100]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E6DA movups [edx], xmm1
    W32(c.esp + 0xECu, c.xmm[2].u[0]);  // 0022E6DD movss [esp+0xEC], xmm2
    W32(c.esp + 0x10Cu, c.xmm[0].u[0]);  // 0022E6E6 movss [esp+0x10C], xmm0
    CallAt(c, 0x001F0FF4, 0x0022E6F4);  // 0022E6EF call 0x001F0FF4
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0022E6F4 fmul [0x0083EB60]
    { uint32_t ea = (uint32_t)(0x83F0ECu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0022E6FA fmul [0x0083F0EC]
    CallAt(c, 0x001F0BF4, 0x0022E705);  // 0022E700 call 0x001F0BF4
    Push(c, c.eax);  // 0022E705 push eax
    Push(c, 0x8325B8u);  // 0022E706 push 0x8325B8
    c.eax = c.esp + 0x118u;  // 0022E70B lea eax, [esp+0x118]
    Push(c, c.eax);  // 0022E712 push eax
    CallAt(c, 0x001EE901, 0x0022E718);  // 0022E713 call 0x001EE901
    c.ecx = R32(c.esp + 0x78u);  // 0022E718 mov ecx, [esp+0x78]
    Push(c, 0x3F800000u);  // 0022E71C push 0x3F800000
    Push(c, 0x0u);  // 0022E721 push 0x00
    Push(c, 0x1BAu);  // 0022E723 push 0x1BA
    Push(c, c.ecx);  // 0022E728 push ecx
    c.edx = c.esp + 0x12Cu;  // 0022E729 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 0022E730 push edx
    c.eax = c.esp + 0x60u;  // 0022E731 lea eax, [esp+0x60]
    CallAt(c, 0x0023BF30, 0x0022E73A);  // 0022E735 call 0x0023BF30
    c.edx = R32(c.esp + 0x8Cu);  // 0022E73A mov edx, [esp+0x8C]
    c.eax = R32(c.esp + 0x9Cu);  // 0022E741 mov eax, [esp+0x9C]
    c.ecx = R32(c.edi + 0x194u);  // 0022E748 mov ecx, [edi+0x194]
    c.edx = c.edx + 0x28u;  // 0022E74E add edx, 0x28
    W32(c.esp + 0x8Cu, c.edx);  // 0022E751 mov [esp+0x8C], edx
    c.edx = R32(c.esp + 0x94u);  // 0022E758 mov edx, [esp+0x94]
    c.esp = c.esp + 0x20u;  // 0022E75F add esp, 0x20
    c.eax = c.eax + 1u;  // 0022E762 inc eax
    c.edx = c.edx + 0x20u;  // 0022E763 add edx, 0x20
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x7Cu, c.eax);  // 0022E768 mov [esp+0x7C], eax
    W32(c.esp + 0x74u, c.edx);  // 0022E76C mov [esp+0x74], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022E56F;  // 0022E770 jl 0x0022E56F
loc_0022E776:
    if ((uint32_t(R8(c.ebp + 0x8u)) & 0x1u) == 0) goto loc_0022EB5F;  // 0022E77A jz 0x0022EB5F
    c.eax = c.esp + 0x110u;  // 0022E780 lea eax, [esp+0x110]
    Push(c, c.eax);  // 0022E787 push eax
    c.ecx = c.esp + 0xF4u;  // 0022E788 lea ecx, [esp+0xF4]
    c.eax = c.esp + 0x84u;  // 0022E78F lea eax, [esp+0x84]
    CallAt(c, 0x00029FF0, 0x0022E79B);  // 0022E796 call 0x00029FF0
    c.ecx = c.edi + 0xE0u;  // 0022E79B lea ecx, [edi+0xE0]
    c.edx = R32(c.ecx);  // 0022E7A1 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 0022E7A3 mov eax, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0022E7A6 mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E7AA mov edx, [ecx+0x08]
    W32(c.esp + 0x58u, c.eax);  // 0022E7AD mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022E7B1 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esi);  // 0022E7B4 mov ecx, [esi]
    W32(c.esp + 0x60u, c.eax);  // 0022E7B6 mov [esp+0x60], eax
    c.eax = R32(c.esi + 0x8u);  // 0022E7BA mov eax, [esi+0x08]
    W32(c.esp + 0x5Cu, c.edx);  // 0022E7BD mov [esp+0x5C], edx
    c.edx = R32(c.esi + 0x4u);  // 0022E7C1 mov edx, [esi+0x04]
    W32(c.esp + 0x3Cu, c.eax);  // 0022E7C4 mov [esp+0x3C], eax
    c.eax = R32(c.esp + 0x7Cu);  // 0022E7C8 mov eax, [esp+0x7C]
    W32(c.esp + 0x34u, c.ecx);  // 0022E7CC mov [esp+0x34], ecx
    c.ecx = R32(c.esi + 0xCu);  // 0022E7D0 mov ecx, [esi+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0022E7D3 mov [esp+0x38], edx
    c.edx = R32(c.eax);  // 0022E7D7 mov edx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0022E7D9 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0022E7DD mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E7E0 movaps xmm0, [esp+0x54]
    W32(c.esp + 0x14u, c.edx);  // 0022E7E5 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0022E7E9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022E7EC mov eax, [eax+0x0C]
    W32(c.esp + 0x20u, c.eax);  // 0022E7EF mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x74u);  // 0022E7F3 mov eax, [esp+0x74]
    W32(c.esp + 0x18u, c.ecx);  // 0022E7F7 mov [esp+0x18], ecx
    c.ecx = R32(c.eax);  // 0022E7FB mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0022E7FD mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x4u);  // 0022E801 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0022E804 mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E808 mov ecx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E80B movaps xmm3, [esp+0x14]
    W32(c.esp + 0x28u, c.edx);  // 0022E810 mov [esp+0x28], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E814 mov edx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0022E817 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0022E81B mov [esp+0x30], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022E81F movaps xmm2, [esp+0x24]
    c.eax = c.edi + 0xF0u;  // 0022E824 lea eax, [edi+0xF0]
    c.ecx = R32(c.eax);  // 0022E82A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022E82C mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0022E82F mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E833 mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 0022E836 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E83A mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0022E83D mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0022E841 mov [esp+0x50], edx
    c.eax = c.ebx;  // 0022E845 mov eax, ebx
    c.ecx = R32(c.eax);  // 0022E847 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022E849 mov edx, [eax+0x04]
    W32(c.esp + 0xA4u, c.ecx);  // 0022E84C mov [esp+0xA4], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022E853 mov ecx, [eax+0x08]
    c.xmm[1] = c.xmm[0];  // 0022E856 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022E859 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0xA8u, c.edx);  // 0022E85D mov [esp+0xA8], edx
    c.edx = R32(c.eax + 0xCu);  // 0022E864 mov edx, [eax+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022E867 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E86A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022E86D shufps xmm1, xmm0, 0x55
    W32(c.esp + 0xACu, c.ecx);  // 0022E871 mov [esp+0xAC], ecx
    c.eax = c.ebx + 0x10u;  // 0022E878 lea eax, [ebx+0x10]
    W32(c.esp + 0xB0u, c.edx);  // 0022E87B mov [esp+0xB0], edx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022E882 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022E885 movaps xmm1, xmm0
    c.ecx = c.eax;  // 0022E888 mov ecx, eax
    c.edx = R32(c.ecx);  // 0022E88A mov edx, [ecx]
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022E88C shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E890 movaps xmm0, [esp+0x34]
    W32(c.esp + 0xB4u, c.edx);  // 0022E895 mov [esp+0xB4], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022E89C mov edx, [ecx+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E89F mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E8A2 addps xmm0, xmm3
    W32(c.esp + 0xB8u, c.edx);  // 0022E8A5 mov [esp+0xB8], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E8AC mov edx, [ecx+0x08]
    c.esp = c.esp + 0x4u;  // 0022E8AF add esp, 0x04
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E8B2 addps xmm0, xmm2
    c.ecx = R32(c.ecx + 0xCu);  // 0022E8B5 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xB8u, c.edx);  // 0022E8B8 mov [esp+0xB8], edx
    W32(c.esp + 0xBCu, c.ecx);  // 0022E8BF mov [esp+0xBC], ecx
    c.ecx = c.ebx + 0x20u;  // 0022E8C6 lea ecx, [ebx+0x20]
    c.edx = c.ecx;  // 0022E8C9 mov edx, ecx
    c.esi = R32(c.edx);  // 0022E8CB mov esi, [edx]
    W32(c.esp + 0xE0u, c.esi);  // 0022E8CD mov [esp+0xE0], esi
    c.esi = R32(c.edx + 0x4u);  // 0022E8D4 mov esi, [edx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 0022E8D7 mov [esp+0xE4], esi
    c.esi = R32(c.edx + 0x8u);  // 0022E8DE mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E8E1 mov edx, [edx+0x0C]
    W32(c.esp + 0xECu, c.edx);  // 0022E8E4 mov [esp+0xEC], edx
    W32(c.esp + 0xE8u, c.esi);  // 0022E8EB mov [esp+0xE8], esi
    c.edx = c.edi + 0x100u;  // 0022E8F2 lea edx, [edi+0x100]
    c.esi = R32(c.edx);  // 0022E8F8 mov esi, [edx]
    W32(c.esp + 0x50u, c.esi);  // 0022E8FA mov [esp+0x50], esi
    c.esi = R32(c.edx + 0x4u);  // 0022E8FE mov esi, [edx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 0022E901 mov [esp+0x54], esi
    c.esi = R32(c.edx + 0x8u);  // 0022E905 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022E908 mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 0022E90B mov [esp+0x5C], edx
    c.edx = R32(c.ebx);  // 0022E90F mov edx, [ebx]
    W32(c.esp + 0x30u, c.edx);  // 0022E911 mov [esp+0x30], edx
    c.edx = R32(c.ebx + 0x4u);  // 0022E915 mov edx, [ebx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0022E918 mov [esp+0x34], edx
    c.edx = R32(c.ebx + 0x8u);  // 0022E91C mov edx, [ebx+0x08]
    W32(c.esp + 0x38u, c.edx);  // 0022E91F mov [esp+0x38], edx
    c.edx = R32(c.ebx + 0xCu);  // 0022E923 mov edx, [ebx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0022E926 mov [esp+0x3C], edx
    c.edx = R32(c.eax);  // 0022E92A mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0022E92C mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 0022E930 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022E933 movaps xmm5, [esp+0x120]
    W32(c.esp + 0x14u, c.edx);  // 0022E93B mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0022E93F mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0022E942 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0022E945 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 0022E949 mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 0022E94B mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0022E94F mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E952 movaps xmm4, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 0022E957 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022E95B mov edx, [ecx+0x08]
    W32(c.esp + 0x24u, c.eax);  // 0022E95E mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0xCu);  // 0022E962 mov eax, [ecx+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 0022E965 mov [esp+0x58], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E969 movaps xmm1, [esp+0x50]
    c.xmm[2] = c.xmm[1];  // 0022E96E movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0022E971 shufps xmm2, xmm1, 0xAA
    W32(c.esp + 0x28u, c.edx);  // 0022E975 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0022E979 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E97D movaps xmm3, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022E982 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0022E985 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022E988 shufps xmm2, xmm1, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E98C mulps xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 0022E98F movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0022E992 shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022E996 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0022E99B mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 0022E99E movaps xmm2, xmm1
    LoadSS(c, 1, R32(0x83EEF8u));  // 0022E9A1 movss xmm1, dword ptr [0x0083EEF8]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022E9A9 addps xmm2, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0022E9AC movaps xmm4, [esp+0x130]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0022E9B4 addps xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 0022E9B7 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0022E9BA shufps xmm3, xmm0, 0xAA
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0022E9BE mulps xmm4, xmm3
    c.xmm[3] = c.xmm[0];  // 0022E9C1 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0022E9C4 shufps xmm3, xmm0, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022E9C8 mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 0022E9CB movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0022E9CE shufps xmm3, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022E9D2 movaps xmm0, [esp+0x110]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E9DA mulps xmm0, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E9DD addps xmm0, xmm5
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022E9E0 shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022E9E4 addps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022E9E7 movaps [esp+0x80], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022E9EF movaps [esp+0xF0], xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022E9F7 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022E9FA movaps xmm3, [esp+0x90]
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0022EA02 movaps xmm5, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 0022EA0A movaps xmm6, [esp+0xB0]
    ua = uint32_t(R8(c.edi + 0x30u)); ub = 0x40u;
    c.esi = R32(c.esp + 0x6Cu);  // 0022EA16 mov esi, [esp+0x6C]
    c.xmm[4] = c.xmm[3];  // 0022EA1A movaps xmm4, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 0022EA1D addps xmm4, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EA20 movaps xmm0, [esp+0x40]
    c.ecx = c.esp + 0xC0u;  // 0022EA25 lea ecx, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 0022EA2C movups [ecx], xmm4
    c.xmm[4] = c.xmm[0];  // 0022EA2F movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0022EA32 shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0022EA36 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 0022EA39 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0022EA3C shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0022EA40 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 0022EA43 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 0022EA46 shufps xmm4, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EA4A movaps xmm0, [esp+0xA0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022EA52 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022EA55 addps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022EA58 addps xmm0, xmm5
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022EA5B mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 0022EA5E movaps xmm4, xmm0
    c.edx = c.esp + 0xC0u;  // 0022EA61 lea edx, [esp+0xC0]
    c.xmm[0] = c.xmm[3];  // 0022EA68 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022EA6B addps xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022EA6E movups [edx], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EA71 movaps [esp+0x40], xmm0
    if ((ua & ub) != 0) {  // 0022EA76 jz 0x0022EAD7
        Push(c, 0x3F800000u);  // 0022EA78 push 0x3F800000
        Push(c, 0x0u);  // 0022EA7D push 0x00
        Push(c, 0x1BAu);  // 0022EA7F push 0x1BA
        Push(c, c.esi);  // 0022EA84 push esi
        Push(c, 0x83C630u);  // 0022EA85 push 0x83C630
        c.eax = c.esp + 0xE4u;  // 0022EA8A lea eax, [esp+0xE4]
        CallAt(c, 0x0023BF30, 0x0022EA96);  // 0022EA91 call 0x0023BF30
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EA96 movaps xmm0, [esp+0x54]
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022EA9B movaps xmm3, [esp+0xA4]
        { uint32_t ea = (uint32_t)(c.esp + 0x94u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022EAA3 movaps xmm2, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.esp + 0x104u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022EAAB movaps xmm1, [esp+0x104]
        c.eax = c.esp + 0xD4u;  // 0022EAB3 lea eax, [esp+0xD4]
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EABA movups [eax], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EABD movaps xmm0, [esp+0xA4]
        c.ecx = c.esp + 0xD4u;  // 0022EAC5 lea ecx, [esp+0xD4]
        c.esp = c.esp + 0x14u;  // 0022EACC add esp, 0x14
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EACF movups [ecx], xmm0
        c.esi = c.esi + 0x28u;  // 0022EAD2 add esi, 0x28
        goto loc_0022EAEB;  // 0022EAD5 jmp 0x0022EAEB
    }
    c.edx = c.esp + 0x80u;  // 0022EAD7 lea edx, [esp+0x80]
    c.eax = c.esp + 0x80u;  // 0022EADE lea eax, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EAE5 movups [edx], xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022EAE8 movups [eax], xmm3
loc_0022EAEB:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x30u)));  // 0022EAEB mov al, byte ptr [edi+0x30]
    ua = (c.eax & 0xFF);
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022EAF0 mulps xmm2, xmm1
    c.xmm[0] = c.xmm[3];  // 0022EAF3 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022EAF6 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EAF9 movaps [esp+0x40], xmm0
    if (int8_t(ua) < 0) {  // 0022EAFE jns 0x0022EB4B
        Push(c, 0x3F800000u);  // 0022EB00 push 0x3F800000
        Push(c, 0x0u);  // 0022EB05 push 0x00
        Push(c, 0x1BAu);  // 0022EB07 push 0x1BA
        Push(c, c.esi);  // 0022EB0C push esi
        Push(c, 0x83C63Cu);  // 0022EB0D push 0x83C63C
        c.eax = c.esp + 0xE4u;  // 0022EB12 lea eax, [esp+0xE4]
        CallAt(c, 0x0023BF30, 0x0022EB1E);  // 0022EB19 call 0x0023BF30
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EB1E movaps xmm0, [esp+0x54]
        c.ecx = c.esp + 0x94u;  // 0022EB23 lea ecx, [esp+0x94]
        { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EB2A movups [ecx], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xA4u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022EB2D movaps xmm0, [esp+0xA4]
        c.edx = c.esp + 0x94u;  // 0022EB35 lea edx, [esp+0x94]
        c.esp = c.esp + 0x14u;  // 0022EB3C add esp, 0x14
        { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EB3F movups [edx], xmm0
        c.edi = Pop(c);  // 0022EB42 pop edi
        c.esi = Pop(c);  // 0022EB43 pop esi
        c.ebx = Pop(c);  // 0022EB44 pop ebx
        c.esp = c.ebp;  // 0022EB45 mov esp, ebp
        c.ebp = Pop(c);  // 0022EB47 pop ebp
        return Ret(c, 0x4);  // 0022EB48 ret 0x04
    }
    c.eax = c.esp + 0x80u;  // 0022EB4B lea eax, [esp+0x80]
    c.ecx = c.esp + 0x80u;  // 0022EB52 lea ecx, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022EB59 movups [eax], xmm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0022EB5C movups [ecx], xmm3
loc_0022EB5F:
    c.edi = Pop(c);  // 0022EB5F pop edi
    c.esi = Pop(c);  // 0022EB60 pop esi
    c.ebx = Pop(c);  // 0022EB61 pop ebx
    c.esp = c.ebp;  // 0022EB62 mov esp, ebp
    c.ebp = Pop(c);  // 0022EB64 pop ebp
    return Ret(c, 0x4);  // 0022EB65 ret 0x04
}

// Ent_CreatePhysics (002303F0): (an entity, a flag, a range) a physics body made for an entity from a pool of 30: box mass from its bounds, contact record, friction and bounce by size, the inherited velocity, then linked
void Ent_CreatePhysics(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002303F0 push ebp
    c.ebp = c.esp;  // 002303F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002303F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x114u;  // 002303F6 sub esp, 0x114
    c.eax = R32(0x8FCDE4u);  // 002303FC mov eax, [0x008FCDE4]
    ua = c.eax; ub = 0x1Eu;
    Push(c, c.ebx);  // 00230404 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00230405 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00230408 push esi
    Push(c, c.edi);  // 00230409 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002305F4;  // 0023040A jnl 0x002305F4
    c.esi = R32(c.eax * 4 + 0x8FCCF0u);  // 00230410 mov esi, [eax*4+0x8FCCF0]
    c.eax = c.eax + 1u;  // 00230417 inc eax
    ua = c.esi;
    W32(0x8FCDE4u, c.eax);  // 0023041A mov [0x008FCDE4], eax
    if (ua == 0) goto loc_002305F4;  // 0023041F jz 0x002305F4
    c.eax = R32(c.ebx + 0x22Cu);  // 00230425 mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_002305E8;  // 0023042D jz 0x002305E8
    c.eax = R32(c.eax + 0x38u);  // 00230433 mov eax, [eax+0x38]
    c.ecx = c.eax;  // 00230436 mov ecx, eax
    c.edx = R32(c.ecx);  // 00230438 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0023043A mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0023043E mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00230441 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00230445 mov edx, [ecx+0x08]
    W32(c.esp + 0x38u, c.edx);  // 00230448 mov [esp+0x38], edx
    c.ecx = R32(c.ecx + 0xCu);  // 0023044C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0023044F mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00230453 movaps xmm1, [esp+0x30]
    c.ecx = c.eax + 0x10u;  // 00230458 lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 0023045B mov edx, ecx
    c.edi = R32(c.edx);  // 0023045D mov edi, [edx]
    W32(c.esp + 0x20u, c.edi);  // 0023045F mov [esp+0x20], edi
    c.edi = R32(c.edx + 0x4u);  // 00230463 mov edi, [edx+0x04]
    W32(c.esp + 0x24u, c.edi);  // 00230466 mov [esp+0x24], edi
    c.edi = R32(c.edx + 0x8u);  // 0023046A mov edi, [edx+0x08]
    W32(c.esp + 0x28u, c.edi);  // 0023046D mov [esp+0x28], edi
    c.edx = R32(c.edx + 0xCu);  // 00230471 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00230474 mov [esp+0x2C], edx
    c.edx = R32(c.eax);  // 00230478 mov edx, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023047A movaps xmm0, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 0023047F mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 00230483 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00230486 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0023048A mov edx, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 0023048D mov [esp+0x38], edx
    c.eax = R32(c.eax + 0xCu);  // 00230491 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 00230494 mov [esp+0x3C], eax
    c.edx = R32(c.ecx);  // 00230498 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0023049A movaps xmm2, [esp+0x30]
    W32(c.esp + 0x20u, c.edx);  // 0023049F mov [esp+0x20], edx
    c.eax = R32(c.ecx + 0x4u);  // 002304A3 mov eax, [ecx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 002304A6 mov [esp+0x24], eax
    c.edx = R32(c.ecx + 0x8u);  // 002304AA mov edx, [ecx+0x08]
    W32(c.esp + 0x28u, c.edx);  // 002304AD mov [esp+0x28], edx
    c.eax = R32(c.ecx + 0xCu);  // 002304B1 mov eax, [ecx+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002304B4 subps xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 002304B7 movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x2Cu, c.eax);  // 002304BF mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002304C3 movaps xmm3, [esp+0x20]
    c.edx = c.esp + 0x7Cu;  // 002304C8 lea edx, [esp+0x7C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002304CC addps xmm3, xmm2
    Push(c, c.edx);  // 002304CF push edx
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002304D0 shufps xmm1, xmm1, 0x00
    c.eax = c.esp + 0xD4u;  // 002304D4 lea eax, [esp+0xD4]
    c.xmm[2] = c.xmm[3];  // 002304DB movaps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002304DE mulps xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002304E1 movss xmm1, dword ptr [esp+0x20]
    c.ecx = c.esp + 0x14u;  // 002304E7 lea ecx, [esp+0x14]
    Push(c, c.eax);  // 002304EB push eax
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002304EC movups [ecx], xmm0
    Push(c, c.ecx);  // 002304EF push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002304F0 movaps [esp+0x5C], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x6Cu); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002304F5 movaps [esp+0x6C], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002304FA movss [esp+0x28], xmm1
    CallAt(c, 0x000BB280, 0x00230505);  // 00230500 call 0x000BB280
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00230505 movaps xmm0, [esp+0x5C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0023050A mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0023050D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00230510 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00230513 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00230517 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0023051B addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0023051F addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00230523 movaps xmm1, [0x0082E680]
    c.esp = c.esp + 0xCu;  // 0023052A add esp, 0x0C
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00230530 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 00230535 jnz 0x00230559
        c.edx = R32(c.esp + 0x10u);  // 00230537 mov edx, [esp+0x10]
        c.eax = R32(c.esp + 0x14u);  // 0023053B mov eax, [esp+0x14]
        c.ecx = R32(c.esp + 0x18u);  // 0023053F mov ecx, [esp+0x18]
        W32(c.esp + 0x50u, c.edx);  // 00230543 mov [esp+0x50], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00230547 mov edx, [esp+0x1C]
        W32(c.esp + 0x54u, c.eax);  // 0023054B mov [esp+0x54], eax
        W32(c.esp + 0x58u, c.ecx);  // 0023054F mov [esp+0x58], ecx
        W32(c.esp + 0x5Cu, c.edx);  // 00230553 mov [esp+0x5C], edx
        goto loc_00230597;  // 00230557 jmp 0x00230597
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00230559 movaps xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00230560 movaps [esp+0x10], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 00230565 rsqrtss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00230569 movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023056F movaps xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00230574 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 00230578 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0023057B mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023057F movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00230586 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0023058A mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 0023058E mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00230592 movaps [esp+0x50], xmm1
loc_00230597:
    c.ecx = R32(c.esp + 0x64u);  // 00230597 mov ecx, [esp+0x64]
    c.eax = R32(c.esp + 0x60u);  // 0023059B mov eax, [esp+0x60]
    c.edx = R32(c.esp + 0x68u);  // 0023059F mov edx, [esp+0x68]
    W32(c.esp + 0x14u, c.ecx);  // 002305A3 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.eax);  // 002305A7 mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x6Cu);  // 002305AB mov eax, [esp+0x6C]
    c.ecx = c.esp + 0x90u;  // 002305AF lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 002305B6 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 002305B7 mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 002305BB mov [esp+0x20], eax
    CallAt(c, 0x0001C140, 0x002305C4);  // 002305BF call 0x0001C140
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002305C4 movaps xmm0, [0x0082E0B0]
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 002305CB xorps xmm0, [esp+0x64]
    c.esp = c.esp + 0x4u;  // 002305D0 add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002305D3 movaps [esp+0xC0], xmm0
    CallAt(c, 0x000B47B0, 0x002305E0);  // 002305DB call 0x000B47B0
    ua = c.eax;
    W32(c.esp + 0x4Cu, c.eax);  // 002305E2 mov [esp+0x4C], eax
    if (ua != 0) goto loc_002305FD;  // 002305E6 jnz 0x002305FD
loc_002305E8:
    c.eax = c.esi;  // 002305E8 mov eax, esi
    c.ecx = 0x8FB490u;  // 002305EA mov ecx, 0x8FB490
    CallAt(c, 0x0002B150, 0x002305F4);  // 002305EF call 0x0002B150
loc_002305F4:
    c.eax = 0u;  // 002305F4 xor eax, eax
    c.edi = Pop(c);  // 002305F6 pop edi
    c.esi = Pop(c);  // 002305F7 pop esi
    c.ebx = Pop(c);  // 002305F8 pop ebx
    c.esp = c.ebp;  // 002305F9 mov esp, ebp
    c.ebp = Pop(c);  // 002305FB pop ebp
    return Ret(c);  // 002305FC ret
loc_002305FD:
    c.ecx = R32(c.ebp + 0xCu);  // 002305FD mov ecx, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00230600 movss xmm0, dword ptr [esp+0x50]
    c.edx = c.esp + 0x90u;  // 00230606 lea edx, [esp+0x90]
    Push(c, c.edx);  // 0023060D push edx
    Push(c, c.ecx);  // 0023060E push ecx
    Push(c, c.eax);  // 0023060F push eax
    Push(c, c.ebx);  // 00230610 push ebx
    Push(c, c.esi);  // 00230611 push esi
    c.ecx = c.esp + 0x24u;  // 00230612 lea ecx, [esp+0x24]
    c.edx = c.ebx;  // 00230616 mov edx, ebx
    CallAt(c, 0x00225420, 0x0023061D);  // 00230618 call 0x00225420
    c.edx = c.esp + 0xE0u;  // 0023061D lea edx, [esp+0xE0]
    Push(c, c.edx);  // 00230624 push edx
    Push(c, c.ebx);  // 00230625 push ebx
    CallAt(c, 0x002DE120, 0x0023062B);  // 00230626 call 0x002DE120
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023062B movaps xmm0, [esp+0x60]
    c.xmm[1] = c.xmm[0];  // 00230630 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00230633 shufps xmm1, xmm0, 0xAA
    c.esi = c.eax;  // 00230637 mov esi, eax
    c.ecx = 0x10u;  // 00230639 mov ecx, 0x10
    c.edi = c.esp + 0x90u;  // 0023063E lea edi, [esp+0x90]
    x86_rep_movs(c, kernel::g_base, 4);  // 00230645 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00230647 movaps xmm2, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0023064F movaps xmm3, [esp+0xA0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00230657 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0023065A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0023065D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00230661 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00230664 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00230667 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023066B movaps xmm0, [esp+0x90]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00230673 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00230676 movaps xmm1, [esp+0xC0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0023067E addps xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 00230681 movss xmm0, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 00230686 divss xmm0, [esp+0x7C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0023068C addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0023068F addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00230692 movaps [esp+0xC0], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0023069A movaps xmm1, [esp+0xD0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002306A2 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002306A6 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002306A9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002306AC shufps xmm1, xmm0, 0x55
    c.xmm[2] = c.xmm[1];  // 002306B0 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002306B3 movaps [esp+0x10], xmm0
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 002306B8 cmpss xmm2, xmm0, 0x02
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002306BD movss [esp+0x10], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002306C3 movaps xmm2, [esp+0x10]
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 002306C8 movmskps eax, xmm2
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 002306CB xor al, 0xFF
    ua = (c.eax & 0xFF); ub = 0x1u;
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002306CF movaps [esp+0x80], xmm0
    if ((ua & ub) != 0) {  // 002306D7 jz 0x002306E2
        c.eax = c.esp + 0x80u;  // 002306D9 lea eax, [esp+0x80]
        goto loc_002306EB;  // 002306E0 jmp 0x002306EB
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002306E2 movaps [esp+0x60], xmm1
    c.eax = c.esp + 0x60u;  // 002306E7 lea eax, [esp+0x60]
loc_002306EB:
    c.ecx = R32(c.eax);  // 002306EB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002306ED mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 002306F0 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002306F4 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 002306F7 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 002306FB mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 002306FE mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00230702 mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00230706 movaps xmm3, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0023070B movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0023070E shufps xmm2, xmm0, 0xAA
    c.xmm[4] = c.xmm[2];  // 00230712 movaps xmm4, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00230715 movaps [esp+0x10], xmm3
    { c.xmm[4].u[0] = sse_cmp(c.xmm[4].f[0], c.xmm[3].f[0], 2); }  // 0023071A cmpss xmm4, xmm3, 0x02
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 0023071F movss [esp+0x10], xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00230725 movaps xmm3, [esp+0x10]
    { c.eax = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 0023072A movmskps eax, xmm3
    SetLow8(c.eax, (c.eax & 0xFF) ^ 0xFFu);  // 0023072D xor al, 0xFF
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00230731 jz 0x00230766
        c.xmm[2] = c.xmm[1];  // 00230733 movaps xmm2, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00230736 movaps [esp+0x10], xmm0
        { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 0023073B cmpss xmm2, xmm0, 0x02
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00230740 movss [esp+0x10], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00230746 movaps xmm2, [esp+0x10]
        { c.ecx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 0023074B movmskps ecx, xmm2
        SetLow8(c.ecx, (c.ecx & 0xFF) ^ 0xFFu);  // 0023074E xor cl, 0xFF
        if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 00230754 jz 0x0023075F
            c.eax = c.esp + 0x80u;  // 00230756 lea eax, [esp+0x80]
            goto loc_0023076F;  // 0023075D jmp 0x0023076F
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0023075F movaps [esp+0x10], xmm1
        goto loc_0023076B;  // 00230764 jmp 0x0023076B
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00230766 movaps [esp+0x10], xmm2
loc_0023076B:
    c.eax = c.esp + 0x10u;  // 0023076B lea eax, [esp+0x10]
loc_0023076F:
    LoadSS(c, 2, R32(c.eax));  // 0023076F movss xmm2, dword ptr [eax]
    LoadSS(c, 1, R32(0x83EB94u));  // 00230773 movss xmm1, dword ptr [0x0083EB94]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0023077E jbe 0x00230797
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00230780 divss xmm1, xmm2
        c.xmm[1].u[0] = c.xmm[1].u[0];  // 00230784 movss xmm1, xmm1
        { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00230788 shufps xmm1, xmm1, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0023078C mulps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0023078F movaps [esp+0x80], xmm0
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 00230797 movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.esp + 0x4Cu);  // 0023079F mov esi, [esp+0x4C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002307A3 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 002307A9 movss xmm0, dword ptr [0x0083ECE8]
    if (c.xmm[0].f[0] >= F(c.esp + 0x50u)) {  // 002307B6 jb 0x002307D8
        LoadSS(c, 0, R32(0x83ECA0u));  // 002307B8 movss xmm0, dword ptr [0x0083ECA0]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002307C0 movss [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x83ECCCu));  // 002307C6 movss xmm0, dword ptr [0x0083ECCC]
        W32(c.esi + 0x138u, c.xmm[0].u[0]);  // 002307CE movss [esi+0x138], xmm0
        goto loc_002307EC;  // 002307D6 jmp 0x002307EC
    }
    c.edx = R32(c.esp + 0x4Cu);  // 002307D8 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x83EBB8u));  // 002307DC movss xmm0, dword ptr [0x0083EBB8]
    W32(c.edx + 0x138u, c.xmm[0].u[0]);  // 002307E4 movss [edx+0x138], xmm0
loc_002307EC:
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002307EC movss xmm0, dword ptr [ebp+0x14]
    if (!(c.xmm[0].f[0] >= F(0x83EAFCu))) goto loc_0023080D;  // 002307F8 jb 0x0023080D
    LoadSS(c, 1, R32(0x83EB20u));  // 002307FA movss xmm1, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0023080D;  // 00230805 jb 0x0023080D
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00230807 movss [esp+0x48], xmm0
loc_0023080D:
    c.eax = R32(0x82E110u);  // 0023080D mov eax, [0x0082E110]
    c.edi = R32(0x82E11Cu);  // 00230812 mov edi, [0x0082E11C]
    c.ecx = R32(0x82E114u);  // 00230818 mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0023081E mov edx, [0x0082E118]
    W32(c.esp + 0x20u, c.eax);  // 00230824 mov [esp+0x20], eax
    W32(c.esp + 0x30u, c.eax);  // 00230828 mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 0023082C lea eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.edi);  // 00230830 mov [esp+0x2C], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00230834 mov [esp+0x3C], edi
    Push(c, c.eax);  // 00230838 push eax
    c.edi = c.esp + 0x24u;  // 00230839 lea edi, [esp+0x24]
    c.eax = c.ebx;  // 0023083D mov eax, ebx
    W32(c.esp + 0x28u, c.ecx);  // 0023083F mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00230843 mov [esp+0x2C], edx
    W32(c.esp + 0x38u, c.ecx);  // 00230847 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0023084B mov [esp+0x3C], edx
    CallAt(c, 0x00229F00, 0x00230854);  // 0023084F call 0x00229F00
    c.esp = c.esp + 0x4u;  // 00230854 add esp, 0x04
    c.eax = c.ebx;  // 00230857 mov eax, ebx
    CallAt(c, 0x002B7900, 0x0023085E);  // 00230859 call 0x002B7900
    c.edi = R32(c.ebx + 0x248u);  // 0023085E mov edi, [ebx+0x248]
    if (c.edi != 0) {  // 00230866 jz 0x0023086D
        CallAt(c, 0x002492F0, 0x0023086D);  // 00230868 call 0x002492F0
    }
    c.eax = R32(c.esp + 0x48u);  // 0023086D mov eax, [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00230871 movss xmm0, dword ptr [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00230877 movaps xmm1, [esp+0x20]
    Push(c, 0x3u);  // 0023087C push 0x03
    Push(c, c.eax);  // 0023087E push eax
    c.ecx = c.esp + 0x18u;  // 0023087F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00230883 push ecx
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00230884 movups [ecx], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00230887 movaps xmm1, [esp+0x3C]
    c.edx = c.esp + 0x5Cu;  // 0023088C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00230890 push edx
    c.eax = c.esp + 0xA0u;  // 00230891 lea eax, [esp+0xA0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00230898 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0023089E movss xmm0, dword ptr [esp+0x6C]
    Push(c, c.eax);  // 002308A4 push eax
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002308A5 movups [edx], xmm1
    c.edx = R32(c.ebp + 0x10u);  // 002308A8 mov edx, [ebp+0x10]
    c.ecx = c.esp + 0x94u;  // 002308AB lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 002308B2 push ecx
    Push(c, c.edx);  // 002308B3 push edx
    c.ecx = c.esi;  // 002308B4 mov ecx, esi
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002308B6 movss [esp+0x78], xmm0
    CallAt(c, 0x000BBEA0, 0x002308C1);  // 002308BC call 0x000BBEA0
    { uint32_t ea = (uint32_t)(0x989230u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002308C1 movaps xmm1, [0x00989230]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002308C8 movss xmm0, dword ptr [esp+0x1C]
    c.eax = c.esp + 0x10u;  // 002308CE lea eax, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002308D2 movups [eax], xmm1
    c.ecx = c.eax;  // 002308D5 mov ecx, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002308D7 movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002308DD movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002308E0 movaps [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 002308E5 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002308E9 mov ecx, [esp+0x14]
    LoadSS(c, 0, R32(0x989240u));  // 002308ED movss xmm0, dword ptr [0x00989240]
    c.edx = c.esi + 0xC0u;  // 002308F5 lea edx, [esi+0xC0]
    W32(c.edx, c.eax);  // 002308FB mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 002308FD mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 00230901 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00230904 mov ecx, [esp+0x1C]
    W32(c.edx + 0x8u, c.eax);  // 00230908 mov [edx+0x08], eax
    W32(c.esi + 0x134u, c.xmm[0].u[0]);  // 0023090B movss [esi+0x134], xmm0
    W32(c.edx + 0xCu, c.ecx);  // 00230913 mov [edx+0x0C], ecx
    W32(c.ebx + 0x2A4u, R32(c.ebx + 0x2A4u) | 0x400000u);  // 00230916 or dword ptr [ebx+0x2A4], 0x400000
    c.edi = Pop(c);  // 00230920 pop edi
    c.eax = c.esi;  // 00230921 mov eax, esi
    c.esi = Pop(c);  // 00230923 pop esi
    c.ebx = Pop(c);  // 00230924 pop ebx
    c.esp = c.ebp;  // 00230925 mov esp, ebp
    c.ebp = Pop(c);  // 00230927 pop ebp
    return Ret(c);  // 00230928 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0022A590) { decomp::Ragdoll_CreateBodies(ctx); }
DECOMP_FUNC(0022B500) { decomp::Ragdoll_BlendBones(ctx); }
DECOMP_FUNC(0022DD40) { decomp::PhysJoint_DebugDraw(ctx); }
DECOMP_FUNC(002303F0) { decomp::Ent_CreatePhysics(ctx); }
