// collision / phys, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// Ragdoll_BodyToPose (00230E40): (a ragdoll body, a pose) one body's place and turn taken from the physics (G_SetPoseFromPhysics) when it is active, turned back by the bone's own offset, and written as the pose's quaternion and position
void Ragdoll_BodyToPose(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00230E40 push ebp
    c.ebp = c.esp;  // 00230E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00230E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 00230E46 sub esp, 0x104
    Push(c, c.ebx);  // 00230E4C push ebx
    Push(c, c.esi);  // 00230E4D push esi
    Push(c, c.edi);  // 00230E4E push edi
    c.eax = R32(c.ebp + 0x8u);  // 00230E4F mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 00230E52 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00230E54 mov edx, [eax+0x04]
    c.eax = R32(c.ebp + 0x10u);  // 00230E57 mov eax, [ebp+0x10]
    W32(c.esp + 0x6Cu, c.ecx);  // 00230E5A mov [esp+0x6C], ecx
    W32(c.esp + 0xCCu, c.edx);  // 00230E5E mov [esp+0xCC], edx
    c.ecx = c.eax;  // 00230E65 mov ecx, eax
    c.edx = R32(c.ecx);  // 00230E67 mov edx, [ecx]
    W32(c.esp + 0xB0u, c.edx);  // 00230E69 mov [esp+0xB0], edx
    c.edx = R32(c.ecx + 0x4u);  // 00230E70 mov edx, [ecx+0x04]
    W32(c.esp + 0xB4u, c.edx);  // 00230E73 mov [esp+0xB4], edx
    c.edx = R32(c.ecx + 0x8u);  // 00230E7A mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230E7D mov ecx, [ecx+0x0C]
    W32(c.esp + 0xBCu, c.ecx);  // 00230E80 mov [esp+0xBC], ecx
    W32(c.esp + 0xB8u, c.edx);  // 00230E87 mov [esp+0xB8], edx
    c.edx = c.eax + 0x10u;  // 00230E8E lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00230E91 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00230E93 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00230E97 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00230E9A mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00230E9E mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00230EA1 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00230EA4 mov [esp+0x48], ecx
    c.eax = c.eax + 0x20u;  // 00230EA8 add eax, 0x20
    c.ecx = R32(c.eax);  // 00230EAB mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00230EAD mov [esp+0x10], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00230EB1 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 00230EB5 mov edx, [eax+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00230EB8 mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00230EBB mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.edx);  // 00230EBF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00230EC3 mov edx, [eax+0x0C]
    c.ebx = R32(c.ebp + 0xCu);  // 00230EC6 mov ebx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00230EC9 movaps xmm0, [esp+0xB0]
    W32(c.esp + 0x1Cu, c.edx);  // 00230ED1 mov [esp+0x1C], edx
    c.eax = c.ebx;  // 00230ED5 mov eax, ebx
    c.ecx = R32(c.eax);  // 00230ED7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00230ED9 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00230EDC mov [esp+0x30], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00230EE0 mov ecx, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 00230EE3 mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.edx);  // 00230EE7 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 00230EEB mov edx, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 00230EEE mov [esp+0x3C], edx
    c.eax = c.ebx + 0x10u;  // 00230EF2 lea eax, [ebx+0x10]
    c.ecx = c.eax;  // 00230EF5 mov ecx, eax
    c.edx = R32(c.ecx);  // 00230EF7 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00230EF9 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 00230EFD mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00230F00 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00230F04 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230F07 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00230F0A mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.edx);  // 00230F0E mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00230F12 movaps xmm3, [esp+0x20]
    c.edx = c.ebx + 0x20u;  // 00230F17 lea edx, [ebx+0x20]
    c.ecx = c.edx;  // 00230F1A mov ecx, edx
    c.esi = R32(c.ecx);  // 00230F1C mov esi, [ecx]
    W32(c.esp + 0x50u, c.esi);  // 00230F1E mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230F22 mov esi, [ecx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 00230F25 mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230F29 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230F2C mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 00230F2F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00230F32 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x58u, c.esi);  // 00230F36 mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.ecx);  // 00230F3A mov [esp+0x5C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00230F3E movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00230F43 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00230F46 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00230F49 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00230F4D mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00230F50 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00230F53 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00230F57 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00230F5C mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00230F5F addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00230F62 addps xmm0, xmm2
    c.ecx = c.ebx;  // 00230F65 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00230F67 mov esi, [ecx]
    W32(c.esp + 0x50u, c.esi);  // 00230F69 mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230F6D mov esi, [ecx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 00230F70 mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230F74 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230F77 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 00230F7A mov [esp+0x5C], ecx
    W32(c.esp + 0x58u, c.esi);  // 00230F7E mov [esp+0x58], esi
    c.ecx = c.eax;  // 00230F82 mov ecx, eax
    c.esi = R32(c.ecx);  // 00230F84 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 00230F86 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230F8A mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00230F8D mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230F91 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230F94 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00230F97 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 00230F9B mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00230F9F movaps xmm3, [esp+0x20]
    c.ecx = c.edx;  // 00230FA4 mov ecx, edx
    c.esi = R32(c.ecx);  // 00230FA6 mov esi, [ecx]
    W32(c.esp + 0x30u, c.esi);  // 00230FA8 mov [esp+0x30], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230FAC mov esi, [ecx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 00230FAF mov [esp+0x34], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230FB3 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230FB6 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00230FB9 mov [esp+0x3C], ecx
    W32(c.esp + 0x38u, c.esi);  // 00230FBD mov [esp+0x38], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00230FC1 movaps xmm2, [esp+0x30]
    c.ecx = c.ebx;  // 00230FC6 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00230FC8 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 00230FCA mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230FCE mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00230FD1 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230FD5 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230FD8 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00230FDB mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 00230FDF mov [esp+0x28], esi
    c.ecx = c.eax;  // 00230FE3 mov ecx, eax
    c.esi = R32(c.ecx);  // 00230FE5 mov esi, [ecx]
    W32(c.esp + 0x30u, c.esi);  // 00230FE7 mov [esp+0x30], esi
    c.esi = R32(c.ecx + 0x4u);  // 00230FEB mov esi, [ecx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 00230FEE mov [esp+0x34], esi
    c.esi = R32(c.ecx + 0x8u);  // 00230FF2 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00230FF5 mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00230FF8 movaps [esp+0xB0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00231000 movaps xmm0, [esp+0x40]
    c.xmm[1] = c.xmm[0];  // 00231005 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00231008 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023100C mulps xmm2, xmm1
    W32(c.esp + 0x3Cu, c.ecx);  // 0023100F mov [esp+0x3C], ecx
    c.xmm[1] = c.xmm[0];  // 00231013 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00231016 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0023101A mulps xmm3, xmm1
    W32(c.esp + 0x38u, c.esi);  // 0023101D mov [esp+0x38], esi
    c.xmm[1] = c.xmm[0];  // 00231021 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00231024 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00231028 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0023102D mulps xmm0, xmm1
    c.ecx = c.edx;  // 00231030 mov ecx, edx
    c.esi = R32(c.ecx);  // 00231032 mov esi, [ecx]
    W32(c.esp + 0x40u, c.esi);  // 00231034 mov [esp+0x40], esi
    c.esi = R32(c.ecx + 0x4u);  // 00231038 mov esi, [ecx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0023103B addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0023103E movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00231043 addps xmm0, xmm2
    W32(c.esp + 0x44u, c.esi);  // 00231046 mov [esp+0x44], esi
    c.esi = R32(c.ecx + 0x8u);  // 0023104A mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0023104D mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00231050 movaps [esp+0x50], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00231055 movaps xmm0, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0023105A mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.ecx);  // 0023105E mov [esp+0x4C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00231062 movaps xmm2, [esp+0x40]
    c.xmm[1] = c.xmm[0];  // 00231067 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0023106A shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0023106E mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00231071 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00231074 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00231078 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0023107B movaps xmm1, xmm0
    c.ecx = R32(c.esp + 0xB0u);  // 0023107E mov ecx, [esp+0xB0]
    W32(c.esp + 0x70u, c.ecx);  // 00231085 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 00231089 mov ecx, [esp+0xB4]
    W32(c.esp + 0x74u, c.ecx);  // 00231090 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 00231094 mov ecx, [esp+0xB8]
    W32(c.esp + 0x78u, c.ecx);  // 0023109B mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0xBCu);  // 0023109F mov ecx, [esp+0xBC]
    W32(c.esp + 0x7Cu, c.ecx);  // 002310A6 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x50u);  // 002310AA mov ecx, [esp+0x50]
    W32(c.esp + 0x80u, c.ecx);  // 002310AE mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x54u);  // 002310B5 mov ecx, [esp+0x54]
    W32(c.esp + 0x84u, c.ecx);  // 002310B9 mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x58u);  // 002310C0 mov ecx, [esp+0x58]
    W32(c.esp + 0x88u, c.ecx);  // 002310C4 mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 002310CB mov ecx, [esp+0x5C]
    W32(c.esp + 0x8Cu, c.ecx);  // 002310CF mov [esp+0x8C], ecx
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002310D6 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002310DA movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002310DF mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002310E2 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002310E5 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002310E8 movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 002310ED mov ecx, [esp+0x10]
    W32(c.esp + 0x90u, c.ecx);  // 002310F1 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x14u);  // 002310F8 mov ecx, [esp+0x14]
    W32(c.esp + 0x94u, c.ecx);  // 002310FC mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00231103 mov ecx, [esp+0x18]
    W32(c.esp + 0x98u, c.ecx);  // 00231107 mov [esp+0x98], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0023110E mov ecx, [esp+0x1C]
    W32(c.esp + 0x9Cu, c.ecx);  // 00231112 mov [esp+0x9C], ecx
    c.ecx = 0xCu;  // 00231119 mov ecx, 0x0C
    c.esi = c.esp + 0x70u;  // 0023111E lea esi, [esp+0x70]
    c.edi = c.esp + 0xD0u;  // 00231122 lea edi, [esp+0xD0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00231129 rep movsd
    c.ecx = c.ebx;  // 0023112B mov ecx, ebx
    c.esi = R32(c.ecx);  // 0023112D mov esi, [ecx]
    W32(c.esp + 0x30u, c.esi);  // 0023112F mov [esp+0x30], esi
    c.esi = R32(c.ecx + 0x4u);  // 00231133 mov esi, [ecx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 00231136 mov [esp+0x34], esi
    c.esi = R32(c.ecx + 0x8u);  // 0023113A mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0023113D mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00231140 mov [esp+0x3C], ecx
    c.ecx = R32(c.eax);  // 00231144 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00231146 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0023114A mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0023114D mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00231151 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00231154 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00231157 mov [esp+0x48], ecx
    c.ecx = R32(c.edx);  // 0023115B mov ecx, [edx]
    W32(c.esp + 0x4Cu, c.eax);  // 0023115D mov [esp+0x4C], eax
    c.eax = R32(c.edx + 0x4u);  // 00231161 mov eax, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00231164 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x10u, c.ecx);  // 00231169 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0023116D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00231170 mov edx, [edx+0x0C]
    c.ebx = c.ebx + 0x30u;  // 00231173 add ebx, 0x30
    W32(c.esp + 0x14u, c.eax);  // 00231176 mov [esp+0x14], eax
    c.eax = R32(c.ebx);  // 0023117A mov eax, [ebx]
    W32(c.esp + 0x18u, c.ecx);  // 0023117C mov [esp+0x18], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 00231180 mov ecx, [ebx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00231183 mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00231187 mov ecx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023118A movaps xmm0, [ecx+0x30]
    W32(c.esp + 0x1Cu, c.edx);  // 0023118E mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00231192 movaps xmm2, [esp+0x10]
    c.edx = R32(c.ebx + 0x8u);  // 00231197 mov edx, [ebx+0x08]
    c.xmm[1] = c.xmm[0];  // 0023119A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0023119D shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002311A1 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002311A4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 002311A7 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002311AB mulps xmm3, xmm1
    W32(c.esp + 0x20u, c.eax);  // 002311AE mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0xCu);  // 002311B2 mov eax, [ebx+0x0C]
    c.xmm[1] = c.xmm[0];  // 002311B5 movaps xmm1, xmm0
    W32(c.esp + 0x38u, c.esi);  // 002311B8 mov [esp+0x38], esi
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002311BC shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002311C0 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 002311C5 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 002311C9 mov [esp+0x2C], eax
    c.ebx = R32(c.esp + 0xCCu);  // 002311CD mov ebx, [esp+0xCC]
    ua = c.ebx;
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002311D6 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002311D9 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002311DE addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002311E1 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002311E4 addps xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002311E7 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002311EA addps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002311ED movaps [esp+0x100], xmm3
    if (ua == 0) {  // 002311F5 jnz 0x002312CC
        c.xmm[0] = X86Xmm{};  // 002311FB xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB20u));  // 002311FE movss xmm1, dword ptr [0x0083EB20]
        c.eax = R32(c.esp + 0x104u);  // 00231206 mov eax, [esp+0x104]
        c.edx = R32(c.esp + 0x100u);  // 0023120D mov edx, [esp+0x100]
        c.ecx = R32(c.esp + 0x108u);  // 00231214 mov ecx, [esp+0x108]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0023121B movss [esp+0x1C], xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00231221 movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00231227 movss [esp+0x14], xmm0
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0023122D movss [esp+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00231233 movaps xmm2, [esp+0x10]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00231238 movss [esp+0x1C], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0023123E movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00231244 movss [esp+0x14], xmm1
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023124A movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00231250 movaps [esp+0x70], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00231255 movaps xmm2, [esp+0x10]
        W32(c.esp + 0xA4u, c.eax);  // 0023125A mov [esp+0xA4], eax
        c.eax = R32(c.esp + 0x6Cu);  // 00231261 mov eax, [esp+0x6C]
        W32(c.esp + 0xA0u, c.edx);  // 00231265 mov [esp+0xA0], edx
        c.edx = R32(c.esp + 0x10Cu);  // 0023126C mov edx, [esp+0x10C]
        W32(c.esp + 0xA8u, c.ecx);  // 00231273 mov [esp+0xA8], ecx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0023127A movss [esp+0x1C], xmm0
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00231280 movss [esp+0x18], xmm1
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00231286 movss [esp+0x14], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023128C movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00231292 movaps xmm0, [esp+0x10]
        c.edi = c.eax + 0x160u;  // 00231297 lea edi, [eax+0x160]
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0023129D movaps [esp+0x80], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002312A5 movaps [esp+0x90], xmm0
        W32(c.esp + 0xACu, c.edx);  // 002312AD mov [esp+0xAC], edx
        c.ecx = 0x10u;  // 002312B4 mov ecx, 0x10
        c.esi = c.esp + 0x70u;  // 002312B9 lea esi, [esp+0x70]
        x86_rep_movs(c, kernel::g_base, 4);  // 002312BD rep movsd
        CallAt(c, 0x002DDF80, 0x002312C4);  // 002312BF call 0x002DDF80
        { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002312C4 movaps xmm3, [esp+0x100]
    }
    c.edx = R32(c.esp + 0x6Cu);  // 002312CC mov edx, [esp+0x6C]
    c.eax = c.edx + 0x160u;  // 002312D0 lea eax, [edx+0x160]
    c.esi = c.eax;  // 002312D6 mov esi, eax
    c.ecx = 0xCu;  // 002312D8 mov ecx, 0x0C
    c.edi = c.esp + 0x70u;  // 002312DD lea edi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 002312E1 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002312E3 movaps xmm1, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002312E8 movaps xmm5, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002312F0 movaps xmm4, [esp+0x90]
    c.xmm[2] = c.xmm[1];  // 002312F8 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[5]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[1]; }  // 002312FB shufps xmm2, xmm5, 0x44
    { X86Xmm a = c.xmm[1], b = c.xmm[5]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[3]; }  // 002312FF shufps xmm1, xmm5, 0xEE
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00231303 shufps xmm1, xmm4, 0xA8
    c.xmm[0] = c.xmm[2];  // 00231307 movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0023130A shufps xmm0, xmm4, 0x08
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[3]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0023130E shufps xmm2, xmm4, 0x5D
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00231312 movaps xmm4, [eax+0x30]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 00231316 subps xmm3, xmm4
    c.xmm[4] = c.xmm[3];  // 00231319 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0023131C shufps xmm4, xmm3, 0xAA
    c.xmm[5] = c.xmm[1];  // 00231320 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00231323 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 00231326 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00231329 shufps xmm4, xmm3, 0x55
    c.xmm[6] = c.xmm[2];  // 0023132D movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00231330 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 00231333 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00231336 shufps xmm4, xmm3, 0x00
    c.xmm[3] = c.xmm[0];  // 0023133A movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0023133D mulps xmm3, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00231340 addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00231343 addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00231346 movaps [esp+0x20], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0023134B movaps xmm3, [esp+0xF0]
    c.xmm[4] = c.xmm[3];  // 00231353 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00231356 shufps xmm4, xmm3, 0xAA
    c.xmm[5] = c.xmm[1];  // 0023135A movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0023135D mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 00231360 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00231363 shufps xmm4, xmm3, 0x55
    c.xmm[6] = c.xmm[2];  // 00231367 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0023136A mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 0023136D movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00231370 shufps xmm4, xmm3, 0x00
    c.xmm[3] = c.xmm[0];  // 00231374 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00231377 mulps xmm3, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0023137A addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 0023137D addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00231380 movaps [esp+0x30], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00231385 movaps xmm3, [esp+0xE0]
    c.xmm[4] = c.xmm[3];  // 0023138D movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00231390 shufps xmm4, xmm3, 0xAA
    c.xmm[5] = c.xmm[1];  // 00231394 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00231397 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[3];  // 0023139A movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 0023139D shufps xmm4, xmm3, 0x55
    c.xmm[6] = c.xmm[2];  // 002313A1 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 002313A4 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[3];  // 002313A7 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002313AA shufps xmm4, xmm3, 0x00
    c.xmm[3] = c.xmm[0];  // 002313AE movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 002313B1 mulps xmm3, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002313B4 addps xmm3, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 002313B7 addps xmm3, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 002313BA movaps [esp+0x40], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002313BF movaps xmm3, [esp+0xD0]
    c.xmm[4] = c.xmm[3];  // 002313C7 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002313CA shufps xmm4, xmm3, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002313CE mulps xmm1, xmm4
    c.xmm[4] = c.xmm[3];  // 002313D1 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002313D4 shufps xmm4, xmm3, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002313D8 mulps xmm2, xmm4
    c.xmm[4] = c.xmm[3];  // 002313DB movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002313DE shufps xmm4, xmm3, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002313E2 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002313E5 addps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 002313E8 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002313EB movaps [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 002313F0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 002313F4 mov ecx, [esp+0x14]
    W32(c.esp + 0x70u, c.eax);  // 002313F8 mov [esp+0x70], eax
    c.eax = R32(c.esp + 0x18u);  // 002313FC mov eax, [esp+0x18]
    c.edx = R32(c.edx + 0x22Cu);  // 00231400 mov edx, [edx+0x22C]
    W32(c.esp + 0x74u, c.ecx);  // 00231406 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0023140A mov ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.eax);  // 0023140E mov [esp+0x78], eax
    c.eax = R32(c.esp + 0x40u);  // 00231412 mov eax, [esp+0x40]
    W32(c.esp + 0x7Cu, c.ecx);  // 00231416 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0023141A mov ecx, [esp+0x44]
    W32(c.esp + 0x80u, c.eax);  // 0023141E mov [esp+0x80], eax
    c.eax = R32(c.esp + 0x48u);  // 00231425 mov eax, [esp+0x48]
    W32(c.esp + 0x84u, c.ecx);  // 00231429 mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00231430 mov ecx, [esp+0x4C]
    W32(c.esp + 0x88u, c.eax);  // 00231434 mov [esp+0x88], eax
    c.eax = R32(c.esp + 0x30u);  // 0023143B mov eax, [esp+0x30]
    W32(c.esp + 0x8Cu, c.ecx);  // 0023143F mov [esp+0x8C], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00231446 mov ecx, [esp+0x34]
    W32(c.esp + 0x90u, c.eax);  // 0023144A mov [esp+0x90], eax
    c.eax = R32(c.esp + 0x38u);  // 00231451 mov eax, [esp+0x38]
    W32(c.esp + 0x94u, c.ecx);  // 00231455 mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0023145C mov ecx, [esp+0x3C]
    W32(c.esp + 0x98u, c.eax);  // 00231460 mov [esp+0x98], eax
    c.eax = R32(c.esp + 0x20u);  // 00231467 mov eax, [esp+0x20]
    W32(c.esp + 0x9Cu, c.ecx);  // 0023146B mov [esp+0x9C], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00231472 mov ecx, [esp+0x24]
    W32(c.esp + 0xA0u, c.eax);  // 00231476 mov [esp+0xA0], eax
    c.eax = R32(c.esp + 0x28u);  // 0023147D mov eax, [esp+0x28]
    W32(c.esp + 0xA4u, c.ecx);  // 00231481 mov [esp+0xA4], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00231488 mov ecx, [esp+0x2C]
    W32(c.esp + 0xA8u, c.eax);  // 0023148C mov [esp+0xA8], eax
    c.eax = R32(c.edx + 0x20u);  // 00231493 mov eax, [edx+0x20]
    c.ebx = c.ebx << 6u;  // 00231496 shl ebx, 0x06
    W32(c.esp + 0xACu, c.ecx);  // 00231499 mov [esp+0xAC], ecx
    c.edi = c.eax + c.ebx * 1 + 0x30u;  // 002314A0 lea edi, [eax+ebx*1+0x30]
    c.ecx = 0x10u;  // 002314A4 mov ecx, 0x10
    c.esi = c.esp + 0x70u;  // 002314A9 lea esi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 002314AD rep movsd
    c.edi = Pop(c);  // 002314AF pop edi
    c.esi = Pop(c);  // 002314B0 pop esi
    c.ebx = Pop(c);  // 002314B1 pop ebx
    c.esp = c.ebp;  // 002314B2 mov esp, ebp
    c.ebp = Pop(c);  // 002314B4 pop ebp
    return Ret(c);  // 002314B5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00230E40) { decomp::Ragdoll_BodyToPose(ctx); }
