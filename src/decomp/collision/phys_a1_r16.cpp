// collision / phys, agent 1 round 16: a ragdoll capsule's world collision, drafted by tools/decomp/draft.py and
// reviewed line by line against the game's listing (each line keeps the instruction it comes from): the same
// registers, pushes and return addresses as the game. Named by Ghidra.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <cmath>

namespace decomp {
namespace {
using namespace regs;

// RagdollCapsule_CollideWorld (0002A620): (capsule) a ragdoll capsule's spheres pushed out of the world: for each of its spheres (+0x80, 0x40 bytes each, count +0x84) that its trace test passes (0x2299A0), the push vector's length found, and when it is long enough a contact made against the world body (0xB4BC0, once) and added to the body pair (0xC2DE0) with the push's normal and depth
void RagdollCapsule_CollideWorld(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0002A620 push ebp
    c.ebp = c.esp;  // 0002A621 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0002A623 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xE4u;  // 0002A626 sub esp, 0xE4
    Push(c, c.ebx);  // 0002A62C push ebx
    Push(c, c.esi);  // 0002A62D push esi
    Push(c, c.edi);  // 0002A62E push edi
    c.edi = R32(c.ebp + 0x8u);  // 0002A62F mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x124u);  // 0002A632 mov eax, [edi+0x124]
    c.esi = 0u;  // 0002A638 xor esi, esi
    W32(c.esp + 0x18u, c.esi);  // 0002A63A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.eax);  // 0002A63E mov [esp+0x1C], eax
    CallAt(c, 0x000B4030, 0x0002A647);  // 0002A642 call 0x000B4030
    W32(c.esp + 0x24u, c.eax);  // 0002A647 mov [esp+0x24], eax
    ua = R32(c.edi + 0x84u); ub = c.esi;
    W32(c.esp + 0x28u, c.esi);  // 0002A651 mov [esp+0x28], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_0002A8FD;  // 0002A655 jle 0x0002A8FD
    W32(c.esp + 0x20u, c.esi);  // 0002A65B mov [esp+0x20], esi
loc_0002A660:
    c.esi = R32(c.edi + 0x80u);  // 0002A660 mov esi, [edi+0x80]
    c.esi = c.esi + R32(c.esp + 0x20u);  // 0002A666 add esi, [esp+0x20]
    c.ecx = R32(c.esi + 0x30u);  // 0002A66A mov ecx, [esi+0x30]
    c.ebx = c.esi + 0x10u;  // 0002A66D lea ebx, [esi+0x10]
    Push(c, c.ecx);  // 0002A670 push ecx
    c.eax = c.esi;  // 0002A671 mov eax, esi
    W32(c.esp + 0x30u, c.esi);  // 0002A673 mov [esp+0x30], esi
    CallAt(c, 0x002299A0, 0x0002A67C);  // 0002A677 call 0x002299A0
    c.esp = c.esp + 0x4u;  // 0002A67C add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0002A8DB;  // 0002A681 jz 0x0002A8DB
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A687 movaps xmm0, [ebx]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A68A movaps xmm1, [esi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0002A68D subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0002A690 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A693 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0002A696 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0002A699 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0002A69C shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0002A6A0 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0002A6A4 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0002A6A8 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A6AC movaps xmm2, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A6B6 movaps [esp+0x40], xmm0
    if (!((fa < fb || fa > fb))) {  // 0002A6BB jnz 0x0002A6DF
        c.edx = R32(c.esp + 0x40u);  // 0002A6BD mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 0002A6C1 mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x48u);  // 0002A6C5 mov ecx, [esp+0x48]
        W32(c.esp + 0x30u, c.edx);  // 0002A6C9 mov [esp+0x30], edx
        c.edx = R32(c.esp + 0x4Cu);  // 0002A6CD mov edx, [esp+0x4C]
        W32(c.esp + 0x34u, c.eax);  // 0002A6D1 mov [esp+0x34], eax
        W32(c.esp + 0x38u, c.ecx);  // 0002A6D5 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 0002A6D9 mov [esp+0x3C], edx
        goto loc_0002A726;  // 0002A6DD jmp 0x0002A726
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0002A6DF movaps xmm3, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A6E6 movaps [esp+0xA0], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 0002A6EE rsqrtss xmm2, xmm0
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0002A6F2 movss [esp+0xA0], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A6FB movaps xmm2, [esp+0xA0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0002A703 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 0002A707 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0002A70A mulss xmm4, xmm2
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A70E movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0002A715 subss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0002A719 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0002A71D mulss xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0002A721 movaps [esp+0x30], xmm2
loc_0002A726:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0002A726 movss xmm0, dword ptr [esp+0x30]
    if (!(c.xmm[0].f[0] > F(0x83ED50u))) goto loc_0002A8DB;  // 0002A733 jbe 0x0002A8DB
    c.eax = R32(c.esp + 0x18u);  // 0002A739 mov eax, [esp+0x18]
    ua = c.eax;
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 0002A73F movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0002A743 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 0002A747 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0002A74A shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a / b; } }  // 0002A74E divps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A751 movaps [esp+0xB0], xmm1
    if (ua == 0) {  // 0002A759 jnz 0x0002A779
        c.eax = R32(c.esp + 0x24u);  // 0002A75B mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x1Cu);  // 0002A75F mov ecx, [esp+0x1C]
        Push(c, c.eax);  // 0002A763 push eax
        Push(c, c.ecx);  // 0002A764 push ecx
        CallAt(c, 0x000B4BC0, 0x0002A76A);  // 0002A765 call 0x000B4BC0
        { uint32_t ea = (uint32_t)(c.esp + 0xB8u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A76A movaps xmm1, [esp+0xB8]
        c.esp = c.esp + 0x8u;  // 0002A772 add esp, 0x08
        W32(c.esp + 0x18u, c.eax);  // 0002A775 mov [esp+0x18], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0002A779 movss xmm0, dword ptr [esp+0x8C]
    c.eax = R32(c.ebx);  // 0002A782 mov eax, [ebx]
    c.ecx = R32(c.ebx + 0x4u);  // 0002A784 mov ecx, [ebx+0x04]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 0002A787 movss xmm2, dword ptr [esp+0x7C]
    c.edx = c.esp + 0x80u;  // 0002A78D lea edx, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A794 movups [edx], xmm1
    c.edx = R32(c.ebx + 0x8u);  // 0002A797 mov edx, [ebx+0x08]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0002A79A movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 0002A7A3 movss xmm0, dword ptr [esi+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F0C8u);  // 0002A7A8 addss xmm0, [0x0083F0C8]
    W32(c.esp + 0x54u, c.ecx);  // 0002A7B0 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 0002A7B4 mov [esp+0x58], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0002A7B8 mov edx, [esp+0x2C]
    W32(c.esp + 0x50u, c.eax);  // 0002A7BC mov [esp+0x50], eax
    c.eax = R32(c.ebx + 0xCu);  // 0002A7C0 mov eax, [ebx+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0002A7C3 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A7C7 mulps xmm0, xmm1
    W32(c.esp + 0x5Cu, c.eax);  // 0002A7CA mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0002A7CE movaps xmm3, [esp+0x50]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0002A7D3 addps xmm3, xmm0
    LoadSS(c, 0, R32(c.esi + 0x30u));  // 0002A7D6 movss xmm0, dword ptr [esi+0x30]
    c.esi = R32(c.esp + 0x1Cu);  // 0002A7DB mov esi, [esp+0x1C]
    c.ecx = c.esp + 0x70u;  // 0002A7DF lea ecx, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 0002A7E3 movups [ecx], xmm3
    c.esi = c.esi + 0x40u;  // 0002A7E6 add esi, 0x40
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0002A7E9 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A7ED mulps xmm0, xmm1
    c.ecx = 0xCu;  // 0002A7F0 mov ecx, 0x0C
    c.edi = c.esp + 0xC0u;  // 0002A7F5 lea edi, [esp+0xC0]
    x86_rep_movs(c, kernel::g_base, 4);  // 0002A7FC rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0002A7FE movaps xmm5, [esp+0xD0]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0002A806 movaps xmm3, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0002A80E movaps xmm4, [esp+0xE0]
    c.edx = c.edx + 0x20u;  // 0002A816 add edx, 0x20
    c.eax = R32(c.edx);  // 0002A819 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0002A81B mov ecx, [edx+0x04]
    c.xmm[1] = c.xmm[3];  // 0002A81E movaps xmm1, xmm3
    { X86Xmm a = c.xmm[1], b = c.xmm[5]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[1]; }  // 0002A821 shufps xmm1, xmm5, 0x44
    { X86Xmm a = c.xmm[3], b = c.xmm[5]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[3]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[3]; }  // 0002A825 shufps xmm3, xmm5, 0xEE
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 0002A829 movss [esp+0x7C], xmm2
    c.xmm[5] = c.xmm[0];  // 0002A82F movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 0002A832 shufps xmm5, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[4]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 0002A836 shufps xmm3, xmm4, 0xA8
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0002A83A mulps xmm3, xmm5
    c.xmm[2] = c.xmm[1];  // 0002A83D movaps xmm2, xmm1
    c.xmm[5] = c.xmm[0];  // 0002A840 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0002A843 shufps xmm5, xmm0, 0x55
    W32(c.esp + 0x60u, c.eax);  // 0002A847 mov [esp+0x60], eax
    c.eax = R32(c.edx + 0x8u);  // 0002A84B mov eax, [edx+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 0002A84E mov [esp+0x64], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0002A852 mov ecx, [edx+0x0C]
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0002A855 shufps xmm1, xmm4, 0x5D
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0002A859 mulps xmm1, xmm5
    Push(c, 0x45610000u);  // 0002A85C push 0x45610000
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0002A861 shufps xmm2, xmm4, 0x08
    LoadSS(c, 4, R32(c.esp + 0xA0u));  // 0002A865 movss xmm4, dword ptr [esp+0xA0]
    c.xmm[5] = c.xmm[0];  // 0002A86E movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0002A871 shufps xmm5, xmm0, 0x00
    W32(c.esp + 0x70u, c.ecx);  // 0002A875 mov [esp+0x70], ecx
    Push(c, 0x3F000000u);  // 0002A879 push 0x3F000000
    W32(c.esp + 0x70u, c.eax);  // 0002A87E mov [esp+0x70], eax
    c.eax = R32(c.esp + 0x24u);  // 0002A882 mov eax, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A886 movaps xmm0, [esp+0x68]
    c.ecx = R32(c.eax + 0x148u);  // 0002A88B mov ecx, [eax+0x148]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0002A891 mulps xmm2, xmm5
    Push(c, c.ecx);  // 0002A894 push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0002A895 addps xmm2, xmm1
    c.edx = c.esp + 0x9Cu;  // 0002A898 lea edx, [esp+0x9C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0002A89F addps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0002A8A2 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A8A5 movups [edx], xmm0
    c.edx = c.esp + 0x8Cu;  // 0002A8A8 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0002A8AF push edx
    c.ecx = c.esp + 0x80u;  // 0002A8B0 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0002A8B7 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 0002A8B8 mov ecx, [esp+0x38]
    c.edx = c.esp + 0xA4u;  // 0002A8BC lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0002A8C3 push edx
    Push(c, c.ecx);  // 0002A8C4 push ecx
    W32(c.esp + 0xB8u, c.xmm[4].u[0]);  // 0002A8C5 movss [esp+0xB8], xmm4
    Push(c, c.eax);  // 0002A8CE push eax
    c.ecx = R32(c.esp + 0x38u);  // 0002A8CF mov ecx, [esp+0x38]
    CallAt(c, 0x000C2DE0, 0x0002A8D8);  // 0002A8D3 call 0x000C2DE0
    c.edi = R32(c.ebp + 0x8u);  // 0002A8D8 mov edi, [ebp+0x08]
loc_0002A8DB:
    c.eax = R32(c.esp + 0x28u);  // 0002A8DB mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x20u);  // 0002A8DF mov edx, [esp+0x20]
    c.ecx = R32(c.edi + 0x84u);  // 0002A8E3 mov ecx, [edi+0x84]
    c.eax = c.eax + 1u;  // 0002A8E9 inc eax
    c.edx = c.edx + 0x40u;  // 0002A8EA add edx, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x28u, c.eax);  // 0002A8EF mov [esp+0x28], eax
    W32(c.esp + 0x20u, c.edx);  // 0002A8F3 mov [esp+0x20], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0002A660;  // 0002A8F7 jl 0x0002A660
loc_0002A8FD:
    c.edi = Pop(c);  // 0002A8FD pop edi
    c.esi = Pop(c);  // 0002A8FE pop esi
    c.ebx = Pop(c);  // 0002A8FF pop ebx
    c.esp = c.ebp;  // 0002A900 mov esp, ebp
    c.ebp = Pop(c);  // 0002A902 pop ebp
    return Ret(c, 0x4);  // 0002A903 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0002A620) { decomp::RagdollCapsule_CollideWorld(ctx); }
