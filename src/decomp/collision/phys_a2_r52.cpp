// collision / phys, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// VehiclePhys_Init (00233C40): a vehicle's physics: its 0x1C0 object and body made from the wheel bounds (box mass), the four wheels' and springs' settings filled in
void VehiclePhys_Init(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00233C40 push ebp
    c.ebp = c.esp;  // 00233C41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00233C43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x148u;  // 00233C46 sub esp, 0x148
    Push(c, c.esi);  // 00233C4C push esi
    c.esi = c.eax;  // 00233C4D mov esi, eax
    Push(c, c.edi);  // 00233C4F push edi
    c.eax = c.esp + 0x110u;  // 00233C50 lea eax, [esp+0x110]
    Push(c, c.eax);  // 00233C57 push eax
    Push(c, c.esi);  // 00233C58 push esi
    CallAt(c, 0x002DE120, 0x00233C5E);  // 00233C59 call 0x002DE120
    c.ecx = c.esp + 0x28u;  // 00233C5E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00233C62 push ecx
    c.edx = c.esp + 0x34u;  // 00233C63 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00233C67 push edx
    c.eax = c.esp + 0x68u;  // 00233C68 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00233C6C push eax
    c.ecx = c.esp + 0x11Cu;  // 00233C6D lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 00233C74 push ecx
    Push(c, c.esi);  // 00233C75 push esi
    CallAt(c, 0x00231550, 0x00233C7B);  // 00233C76 call 0x00231550
    c.eax = R32(c.esp + 0x44u);  // 00233C7B mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00233C7F mov ecx, [esp+0x48]
    c.edx = c.ebx + 0x160u;  // 00233C83 lea edx, [ebx+0x160]
    W32(c.edx, c.eax);  // 00233C89 mov [edx], eax
    c.eax = R32(c.esp + 0x4Cu);  // 00233C8B mov eax, [esp+0x4C]
    W32(c.edx + 0x4u, c.ecx);  // 00233C8F mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x50u);  // 00233C92 mov ecx, [esp+0x50]
    W32(c.edx + 0x8u, c.eax);  // 00233C96 mov [edx+0x08], eax
    W32(c.ebx + 0x154u, c.esi);  // 00233C99 mov [ebx+0x154], esi
    W32(c.edx + 0xCu, c.ecx);  // 00233C9F mov [edx+0x0C], ecx
    c.esi = c.esi + 0x160u;  // 00233CA2 add esi, 0x160
    c.edi = c.ebx + 0x170u;  // 00233CA8 lea edi, [ebx+0x170]
    c.ecx = 0x10u;  // 00233CAE mov ecx, 0x10
    c.esp = c.esp + 0x14u;  // 00233CB3 add esp, 0x14
    W32(c.esp + 0x2Cu, c.esi);  // 00233CB6 mov [esp+0x2C], esi
    x86_rep_movs(c, kernel::g_base, 4);  // 00233CBA rep movsd
    CallAt(c, 0x000B4B10, 0x00233CC1);  // 00233CBC call 0x000B4B10
    c.esi = R32(c.esp + 0x2Cu);  // 00233CC1 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 00233CC5 push esi
    c.ecx = c.eax;  // 00233CC6 mov ecx, eax
    W32(c.ebx + 0x30u, c.eax);  // 00233CC8 mov [ebx+0x30], eax
    CallAt(c, 0x000BBDE0, 0x00233CD0);  // 00233CCB call 0x000BBDE0
    CallAt(c, 0x000B47B0, 0x00233CD5);  // 00233CD0 call 0x000B47B0
    c.ecx = R32(c.esp + 0x64u);  // 00233CD5 mov ecx, [esp+0x64]
    W32(c.ebx + 0x34u, c.eax);  // 00233CD9 mov [ebx+0x34], eax
    c.eax = R32(c.esp + 0x60u);  // 00233CDC mov eax, [esp+0x60]
    c.edx = c.ebx + 0x40u;  // 00233CE0 lea edx, [ebx+0x40]
    W32(c.edx, c.eax);  // 00233CE3 mov [edx], eax
    c.eax = R32(c.esp + 0x68u);  // 00233CE5 mov eax, [esp+0x68]
    W32(c.edx + 0x4u, c.ecx);  // 00233CE9 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00233CEC mov ecx, [esp+0x6C]
    W32(c.edx + 0x8u, c.eax);  // 00233CF0 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 00233CF3 mov [edx+0x0C], ecx
    c.ecx = 0x10u;  // 00233CF6 mov ecx, 0x10
    c.edi = c.esp + 0xA0u;  // 00233CFB lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00233D02 rep movsd
    c.esi = R32(c.esp + 0x2Cu);  // 00233D04 mov esi, [esp+0x2C]
    c.edx = c.esi;  // 00233D08 mov edx, esi
    c.eax = R32(c.edx);  // 00233D0A mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00233D0C mov ecx, [edx+0x04]
    W32(c.esp + 0x10u, c.eax);  // 00233D0F mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x8u);  // 00233D13 mov eax, [edx+0x08]
    W32(c.esp + 0x18u, c.eax);  // 00233D16 mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 00233D1A mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00233D1E mov ecx, [edx+0x0C]
    c.eax = c.esi + 0x10u;  // 00233D21 lea eax, [esi+0x10]
    c.edx = R32(c.eax);  // 00233D24 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00233D26 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00233D2A mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00233D2D mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00233D31 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00233D34 mov eax, [eax+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 00233D37 mov [esp+0x5C], eax
    c.eax = c.esi + 0x20u;  // 00233D3B lea eax, [esi+0x20]
    W32(c.esp + 0x54u, c.ecx);  // 00233D3E mov [esp+0x54], ecx
    c.ecx = R32(c.eax);  // 00233D42 mov ecx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 00233D44 mov [esp+0x58], edx
    c.edx = R32(c.eax + 0x4u);  // 00233D48 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00233D4B mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00233D4F mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 00233D52 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 00233D56 mov edx, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00233D59 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00233D5D mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00233D61 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00233D66 movaps xmm2, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00233D6B movaps xmm3, [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 00233D70 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00233D73 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00233D77 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00233D7A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00233D7D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00233D81 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00233D84 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00233D87 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00233D8B movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00233D90 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233D93 movaps xmm1, [esp+0xD0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00233D9B addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00233D9E addps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00233DA1 addps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 00233DA4 xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00233DA7 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00233DAD movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00233DB3 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00233DB9 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00233DBF movaps xmm0, [esp+0x10]
    c.ecx = c.esp + 0x7Cu;  // 00233DC4 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00233DC8 push ecx
    c.edx = c.esp + 0x94u;  // 00233DC9 lea edx, [esp+0x94]
    c.eax = c.esp + 0x14u;  // 00233DD0 lea eax, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0xD4u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00233DD4 movaps [esp+0xD4], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233DDC movaps xmm1, [esp+0x64]
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00233DE1 movaps [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00233DE9 movss xmm0, dword ptr [esp+0x20]
    Push(c, c.edx);  // 00233DEF push edx
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00233DF0 movups [eax], xmm1
    Push(c, c.eax);  // 00233DF3 push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00233DF4 movss [esp+0x28], xmm0
    CallAt(c, 0x000BB280, 0x00233DFF);  // 00233DFA call 0x000BB280
    LoadSS(c, 0, R32(0x83EB20u));  // 00233DFF movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x88u);  // 00233E07 divss xmm0, [esp+0x88]
    { uint32_t ea = (uint32_t)(c.esp + 0x9Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233E10 movaps xmm1, [esp+0x9C]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00233E18 movss xmm2, dword ptr [esp+0x28]
    c.esp = c.esp + 0xCu;  // 00233E1E add esp, 0x0C
    Push(c, 0x0u);  // 00233E21 push 0x00
    c.ecx = c.esp + 0x14u;  // 00233E23 lea ecx, [esp+0x14]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00233E27 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00233E2B mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233E2E movaps xmm1, [esp+0x84]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00233E36 movups [ecx], xmm1
    Push(c, 0x0u);  // 00233E39 push 0x00
    Push(c, c.ecx);  // 00233E3B push ecx
    c.edx = c.esp + 0x5Cu;  // 00233E3C lea edx, [esp+0x5C]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00233E40 movss [esp+0x28], xmm2
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 00233E46 movss xmm2, dword ptr [esp+0x68]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00233E4C movups [edx], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00233E4F movss xmm1, dword ptr [esp+0x58]
    c.eax = c.esp + 0x4Cu;  // 00233E55 lea eax, [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00233E59 movups [eax], xmm0
    Push(c, c.edx);  // 00233E5C push edx
    c.eax = c.esp + 0xB0u;  // 00233E5D lea eax, [esp+0xB0]
    Push(c, c.eax);  // 00233E64 push eax
    c.ecx = c.esp + 0x54u;  // 00233E65 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00233E69 push ecx
    c.ecx = R32(c.ebx + 0x34u);  // 00233E6A mov ecx, [ebx+0x34]
    Push(c, 0x3F800000u);  // 00233E6D push 0x3F800000
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 00233E72 movss [esp+0x78], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00233E78 movss [esp+0x68], xmm1
    CallAt(c, 0x000BBEA0, 0x00233E83);  // 00233E7E call 0x000BBEA0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00233E83 movss xmm0, dword ptr [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x989230u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233E89 movaps xmm1, [0x00989230]
    c.ecx = R32(c.ebx + 0x34u);  // 00233E90 mov ecx, [ebx+0x34]
    c.edx = c.esp + 0x10u;  // 00233E93 lea edx, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00233E97 movups [edx], xmm1
    c.eax = c.edx;  // 00233E9A mov eax, edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00233E9C movss [esp+0x1C], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00233EA2 movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00233EA5 movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 00233EAA mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 00233EAE mov eax, [esp+0x14]
    c.ecx = c.ecx + 0xC0u;  // 00233EB2 add ecx, 0xC0
    W32(c.ecx, c.edx);  // 00233EB8 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 00233EBA mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 00233EBE mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00233EC1 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(0x989240u));  // 00233EC5 movss xmm0, dword ptr [0x00989240]
    W32(c.ecx + 0x8u, c.edx);  // 00233ECD mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00233ED0 mov [ecx+0x0C], eax
    c.ecx = R32(c.ebx + 0x34u);  // 00233ED3 mov ecx, [ebx+0x34]
    W32(c.ecx + 0x134u, c.xmm[0].u[0]);  // 00233ED6 movss [ecx+0x134], xmm0
    c.edx = R32(c.ebx + 0x34u);  // 00233EDE mov edx, [ebx+0x34]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 00233EE1 movss xmm0, dword ptr [0x0083EB5C]
    W32(c.edx + 0x138u, c.xmm[0].u[0]);  // 00233EE9 movss [edx+0x138], xmm0
    c.eax = R32(c.ebx + 0x30u);  // 00233EF1 mov eax, [ebx+0x30]
    c.ecx = R32(c.ebx + 0x34u);  // 00233EF4 mov ecx, [ebx+0x34]
    Push(c, c.eax);  // 00233EF7 push eax
    Push(c, c.ecx);  // 00233EF8 push ecx
    CallAt(c, 0x000B4450, 0x00233EFE);  // 00233EF9 call 0x000B4450
    { uint32_t ea = (uint32_t)(c.esp + 0x88u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00233EFE movaps xmm0, [esp+0x88]
    W32(c.eax + 0xCu, c.ebx);  // 00233F06 mov [eax+0x0C], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00233F09 movaps [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00233F0E mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00233F12 mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00233F16 movss xmm0, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0xD8u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 00233F1C movaps xmm6, [esp+0xD8]
    c.edx = c.ebx + 0x10u;  // 00233F24 lea edx, [ebx+0x10]
    W32(c.edx, c.eax);  // 00233F27 mov [edx], eax
    c.eax = R32(c.esp + 0x20u);  // 00233F29 mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 00233F2D mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00233F30 mov ecx, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 00233F34 mov [edx+0x08], eax
    c.eax = R32(c.esp + 0x38u);  // 00233F37 mov eax, [esp+0x38]
    W32(c.edx + 0xCu, c.ecx);  // 00233F3B mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00233F3E mov ecx, [esp+0x3C]
    c.edx = c.ebx + 0x20u;  // 00233F42 lea edx, [ebx+0x20]
    W32(c.edx, c.eax);  // 00233F45 mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 00233F47 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 00233F4B mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00233F4E mov ecx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 00233F52 add esp, 0x08
    c.esi = c.esi + 0x30u;  // 00233F55 add esi, 0x30
    W32(c.edx + 0x8u, c.eax);  // 00233F58 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 00233F5B mov [edx+0x0C], ecx
    W32(c.ebx + 0x120u, c.xmm[0].u[0]);  // 00233F5E movss [ebx+0x120], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA4u);  // 00233F66 mulss xmm0, [0x0083EBA4]
    W32(c.esp + 0x78u, c.esi);  // 00233F6E mov [esp+0x78], esi
    c.ecx = 0xCu;  // 00233F72 mov ecx, 0x0C
    c.esi = c.esp + 0xA0u;  // 00233F77 lea esi, [esp+0xA0]
    c.edi = c.esp + 0xE0u;  // 00233F7E lea edi, [esp+0xE0]
    x86_rep_movs(c, kernel::g_base, 4);  // 00233F85 rep movsd
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00233F87 movaps xmm3, [esp+0xF0]
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00233F8F movaps xmm1, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00233F97 movaps xmm4, [esp+0x100]
    W32(c.ebx + 0x124u, c.xmm[0].u[0]);  // 00233F9F movss [ebx+0x124], xmm0
    c.xmm[0] = c.xmm[1];  // 00233FA7 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[1]; }  // 00233FAA shufps xmm0, xmm3, 0x44
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[3]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[3]; }  // 00233FAE shufps xmm1, xmm3, 0xEE
    c.xmm[2] = c.xmm[0];  // 00233FB2 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 00233FB5 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[4]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00233FB8 shufps xmm2, xmm4, 0x08
    { X86Xmm a = c.xmm[0], b = c.xmm[4]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[3]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00233FBC shufps xmm0, xmm4, 0x5D
    { X86Xmm a = c.xmm[3], b = c.xmm[4]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00233FC0 shufps xmm3, xmm4, 0xA8
    c.ecx = c.esp + 0x110u;  // 00233FC4 lea ecx, [esp+0x110]
    c.eax = c.ebx + 0x54u;  // 00233FCB lea eax, [ebx+0x54]
    W32(c.esp + 0x28u, 0x4u);  // 00233FCE mov dword ptr [esp+0x28], 0x04
loc_00233FD6:
    c.edx = c.ecx;  // 00233FD6 mov edx, ecx
    c.esi = R32(c.edx);  // 00233FD8 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 00233FDA mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 00233FDE mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00233FE1 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 00233FE5 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00233FE8 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00233FEB mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 00233FEF mov [esp+0x18], esi
    c.esi = R32(c.esp + 0x2Cu);  // 00233FF3 mov esi, [esp+0x2C]
    c.edx = c.esi;  // 00233FF7 mov edx, esi
    c.edi = R32(c.edx);  // 00233FF9 mov edi, [edx]
    W32(c.esp + 0x60u, c.edi);  // 00233FFB mov [esp+0x60], edi
    c.edi = R32(c.edx + 0x4u);  // 00233FFF mov edi, [edx+0x04]
    W32(c.esp + 0x64u, c.edi);  // 00234002 mov [esp+0x64], edi
    c.edi = R32(c.edx + 0x8u);  // 00234006 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00234009 mov edx, [edx+0x0C]
    W32(c.esp + 0x6Cu, c.edx);  // 0023400C mov [esp+0x6C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00234010 movaps xmm1, [esp+0x10]
    c.edx = c.esi + 0x10u;  // 00234015 lea edx, [esi+0x10]
    W32(c.esp + 0x68u, c.edi);  // 00234018 mov [esp+0x68], edi
    c.edi = R32(c.edx);  // 0023401C mov edi, [edx]
    W32(c.esp + 0x40u, c.edi);  // 0023401E mov [esp+0x40], edi
    c.edi = R32(c.edx + 0x4u);  // 00234022 mov edi, [edx+0x04]
    W32(c.esp + 0x44u, c.edi);  // 00234025 mov [esp+0x44], edi
    c.edi = R32(c.edx + 0x8u);  // 00234029 mov edi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0023402C mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 0023402F mov [esp+0x4C], edx
    c.edx = c.esi + 0x20u;  // 00234033 lea edx, [esi+0x20]
    c.esi = R32(c.edx);  // 00234036 mov esi, [edx]
    W32(c.esp + 0x50u, c.esi);  // 00234038 mov [esp+0x50], esi
    c.esi = R32(c.edx + 0x4u);  // 0023403C mov esi, [edx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 0023403F mov [esp+0x54], esi
    c.esi = R32(c.edx + 0x8u);  // 00234043 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00234046 mov edx, [edx+0x0C]
    c.xmm[4] = c.xmm[1];  // 00234049 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0023404C shufps xmm4, xmm1, 0xAA
    W32(c.esp + 0x5Cu, c.edx);  // 00234050 mov [esp+0x5C], edx
    c.edx = R32(c.esp + 0x78u);  // 00234054 mov edx, [esp+0x78]
    W32(c.esp + 0x58u, c.esi);  // 00234058 mov [esp+0x58], esi
    c.esi = R32(c.edx);  // 0023405C mov esi, [edx]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0023405E movaps xmm5, [esp+0x50]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00234063 mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 00234066 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00234069 shufps xmm4, xmm1, 0x55
    W32(c.esp + 0x30u, c.esi);  // 0023406D mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 00234071 mov esi, [edx+0x04]
    W32(c.esp + 0x48u, c.edi);  // 00234074 mov [esp+0x48], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 00234078 movaps xmm7, [esp+0x40]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 0023407D mulps xmm7, xmm4
    c.xmm[4] = c.xmm[1];  // 00234080 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00234083 shufps xmm4, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00234087 movaps xmm1, [esp+0x60]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0023408C mulps xmm1, xmm4
    W32(c.esp + 0x34u, c.esi);  // 0023408F mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 00234093 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00234096 mov edx, [edx+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00234099 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.edx);  // 0023409D mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002340A1 movaps xmm4, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 002340A6 addps xmm4, xmm1
    c.xmm[1] = c.xmm[4];  // 002340A9 movaps xmm1, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002340AC addps xmm1, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002340AF addps xmm1, xmm5
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002340B2 subps xmm1, xmm6
    c.xmm[4] = c.xmm[1];  // 002340B5 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002340B8 shufps xmm4, xmm1, 0xAA
    c.xmm[5] = c.xmm[3];  // 002340BC movaps xmm5, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 002340BF mulps xmm5, xmm4
    c.xmm[4] = c.xmm[1];  // 002340C2 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002340C5 shufps xmm4, xmm1, 0x55
    c.xmm[7] = c.xmm[0];  // 002340C9 movaps xmm7, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 002340CC mulps xmm7, xmm4
    c.xmm[4] = c.xmm[1];  // 002340CF movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002340D2 shufps xmm4, xmm1, 0x00
    c.xmm[1] = c.xmm[2];  // 002340D6 movaps xmm1, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002340D9 mulps xmm1, xmm4
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002340DC addps xmm1, xmm7
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 002340DF addps xmm1, xmm5
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002340E2 movups [eax-0x04], xmm1
    LoadSS(c, 1, R32(c.eax));  // 002340E6 movss xmm1, dword ptr [eax]
    c.xmm[5] = X86Xmm{};  // 002340EA xorps xmm5, xmm5
    fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
    LoadSS(c, 4, R32(0x83EB98u));  // 002340F0 movss xmm4, dword ptr [0x0083EB98]
    if (!(fa > fb)) {  // 002340F8 jnbe 0x00234102
        LoadSS(c, 4, R32(0x83ED10u));  // 002340FA movss xmm4, dword ptr [0x0083ED10]
    }
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(0x83EB24u);  // 00234102 mulss xmm4, [0x0083EB24]
    c.edx = R32(c.esp + 0x28u);  // 0023410A mov edx, [esp+0x28]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 0023410E addss xmm4, xmm1
    W32(c.eax, c.xmm[4].u[0]);  // 00234112 movss [eax], xmm4
    c.ecx = c.ecx + 0x10u;  // 00234116 add ecx, 0x10
    c.eax = c.eax + 0x10u;  // 00234119 add eax, 0x10
    c.edx = c.edx - 1u;  // 0023411C dec edx
    ua = c.edx;
    W32(c.esp + 0x28u, c.edx);  // 0023411D mov [esp+0x28], edx
    if (ua != 0) goto loc_00233FD6;  // 00234121 jnz 0x00233FD6
    LoadSS(c, 0, R32(0x83EB34u));  // 00234127 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(0x83EB98u));  // 0023412F movss xmm1, dword ptr [0x0083EB98]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00234137 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 0023413D movss [esp+0x1C], xmm5
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 00234143 movss [esp+0x14], xmm5
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 00234149 movss [esp+0x10], xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0023414F movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00234154 movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00234159 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(0x83EE38u));  // 0023415D movss xmm0, dword ptr [0x0083EE38]
    c.edx = R32(c.esp + 0x14u);  // 00234165 mov edx, [esp+0x14]
    c.eax = c.ebx + 0x90u;  // 00234169 lea eax, [ebx+0x90]
    W32(c.eax, c.ecx);  // 0023416F mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 00234171 mov ecx, [esp+0x18]
    W32(c.ebx + 0x128u, c.xmm[0].u[0]);  // 00234175 movss [ebx+0x128], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0023417D movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax + 0x4u, c.edx);  // 00234185 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00234188 mov edx, [esp+0x1C]
    W32(c.ebx + 0x12Cu, c.xmm[0].u[0]);  // 0023418C movss [ebx+0x12C], xmm0
    LoadSS(c, 0, R32(0x83F154u));  // 00234194 movss xmm0, dword ptr [0x0083F154]
    W32(c.eax + 0x8u, c.ecx);  // 0023419C mov [eax+0x08], ecx
    W32(c.ebx + 0x144u, c.xmm[0].u[0]);  // 0023419F movss [ebx+0x144], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 002341A7 movss xmm0, dword ptr [0x0083EBA8]
    c.edi = Pop(c);  // 002341AF pop edi
    W32(c.eax + 0xCu, c.edx);  // 002341B0 mov [eax+0x0C], edx
    W32(c.ebx + 0x134u, c.xmm[5].u[0]);  // 002341B3 movss [ebx+0x134], xmm5
    W32(c.ebx + 0x138u, c.xmm[5].u[0]);  // 002341BB movss [ebx+0x138], xmm5
    W32(c.ebx + 0x13Cu, c.xmm[5].u[0]);  // 002341C3 movss [ebx+0x13C], xmm5
    W32(c.ebx + 0x140u, c.xmm[5].u[0]);  // 002341CB movss [ebx+0x140], xmm5
    W32(c.ebx + 0x148u, c.xmm[0].u[0]);  // 002341D3 movss [ebx+0x148], xmm0
    W32(c.ebx + 0x14Cu, c.xmm[1].u[0]);  // 002341DB movss [ebx+0x14C], xmm1
    W32(c.ebx + 0x150u, c.xmm[0].u[0]);  // 002341E3 movss [ebx+0x150], xmm0
    c.esi = Pop(c);  // 002341EB pop esi
    c.esp = c.ebp;  // 002341EC mov esp, ebp
    c.ebp = Pop(c);  // 002341EE pop ebp
    return Ret(c);  // 002341EF ret
}

// Ragdoll_GatherCollisionGeometry (0022D7D0): a ragdoll's nearby world triangles (quad tree leaves in its box, sphere tests) and entities with physics (SV_AreaEntities_r), kept for the solver in the pools 0x8FCEE0, 0x8FD3F0 and 0x8FD680
void Ragdoll_GatherCollisionGeometry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0022D7D0 push ebp
    c.ebp = c.esp;  // 0022D7D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022D7D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x104u;  // 0022D7D6 sub esp, 0x104
    Push(c, c.ebx);  // 0022D7DC push ebx
    Push(c, c.esi);  // 0022D7DD push esi
    Push(c, c.edi);  // 0022D7DE push edi
    c.eax = R32(0x95F6B8u);  // 0022D7DF mov eax, [0x0095F6B8]
    c.edx = R32(c.eax + 0x60u);  // 0022D7E4 mov edx, [eax+0x60]
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0022D7E7 movss xmm0, dword ptr [ebp+0x0C]
    c.edx = c.edx + 1u;  // 0022D7EC inc edx
    W32(c.eax + 0x60u, c.edx);  // 0022D7ED mov [eax+0x60], edx
    W32(c.esp + 0x68u, c.eax);  // 0022D7F0 mov [esp+0x68], eax
    c.esi = R32(c.ebp + 0x8u);  // 0022D7F4 mov esi, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022D7F7 movaps xmm2, [esi]
    c.eax = c.esi;  // 0022D7FA mov eax, esi
    c.ecx = R32(c.eax);  // 0022D7FC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0022D7FE mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0022D801 mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022D805 mov ecx, [eax+0x08]
    c.ebx = 0u;  // 0022D808 xor ebx, ebx
    W32(c.esp + 0x24u, c.edx);  // 0022D80A mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0022D80E mov edx, [eax+0x0C]
    c.eax = R32(0x95F4FCu);  // 0022D811 mov eax, [0x0095F4FC]
    W32(c.esp + 0x28u, c.ecx);  // 0022D816 mov [esp+0x28], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0022D81A movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0022D820 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0022D826 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0022D82C movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D832 movaps xmm0, [esp+0x40]
    W32(c.esp + 0x2Cu, c.edx);  // 0022D837 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D83B movaps xmm1, [esp+0x20]
    W32(0x8FCEE4u, c.ebx);  // 0022D840 mov [0x008FCEE4], ebx
    W32(0x8FD3F4u, c.ebx);  // 0022D846 mov [0x008FD3F4], ebx
    W32(0x8FD684u, c.ebx);  // 0022D84C mov [0x008FD684], ebx
    ua = R32(c.eax + 0xCu); ub = c.ebx;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0022D855 subps xmm2, xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022D858 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0022D85B movaps [esp+0x40], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022D860 movaps [esp+0x20], xmm1
    W32(c.esp + 0xCu, c.ebx);  // 0022D865 mov [esp+0x0C], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022DB7F;  // 0022D869 jle 0x0022DB7F
    W32(c.esp + 0x10u, 0x10u);  // 0022D86F mov dword ptr [esp+0x10], 0x10
    goto loc_0022D883;  // 0022D877 jmp 0x0022D883
loc_0022D879:
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D879 movaps xmm1, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022D87E movaps xmm2, [esp+0x40]
loc_0022D883:
    c.ecx = R32(c.esp + 0x10u);  // 0022D883 mov ecx, [esp+0x10]
    c.edi = R32(c.ecx + c.eax * 1);  // 0022D887 mov edi, [ecx+eax*1]
    { uint32_t ea = (uint32_t)(c.edi + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D88A movaps xmm0, [edi+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 0022D88E cmpps xmm0, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 0022D892 movmskps edx, xmm0
    c.edx = c.edx & 0x7u;  // 0022D895 and edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x7u;
    W32(c.esp + 0x6Cu, c.edi);  // 0022D89B mov [esp+0x6C], edi
    if (ua != ub) goto loc_0022DB5B;  // 0022D89F jnz 0x0022DB5B
    { uint32_t ea = (uint32_t)(c.edi + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D8A5 movaps xmm0, [edi+0x50]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 0022D8A9 cmpps xmm2, xmm0, 0x01
    { c.eax = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 0022D8AD movmskps eax, xmm2
    c.eax = c.eax & 0x7u;  // 0022D8B0 and eax, 0x07
    if ((c.eax & 0xFF) != (c.edx & 0xFF)) goto loc_0022DB5B;  // 0022D8B5 jnz 0x0022DB5B
    c.ecx = c.esp + 0x9Cu;  // 0022D8BB lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0022D8C2 push ecx
    c.edx = c.esp + 0x104u;  // 0022D8C3 lea edx, [esp+0x104]
    Push(c, c.edx);  // 0022D8CA push edx
    Push(c, c.esi);  // 0022D8CB push esi
    c.ecx = c.edi;  // 0022D8CC mov ecx, edi
    CallAt(c, 0x000B15C0, 0x0022D8D3);  // 0022D8CE call 0x000B15C0
    c.edx = R32(c.eax);  // 0022D8D3 mov edx, [eax]
    c.ecx = 0u;  // 0022D8D5 xor ecx, ecx
    ua = c.edx; ub = c.ebx;
    W32(c.esp + 0x60u, c.eax);  // 0022D8D9 mov [esp+0x60], eax
    W32(c.esp + 0x1Cu, c.edx);  // 0022D8DD mov [esp+0x1C], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0022D8E1 mov [esp+0x3C], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022DB5B;  // 0022D8E5 jle 0x0022DB5B
    goto loc_0022D8F1;  // 0022D8EB jmp 0x0022D8F1
loc_0022D8ED:
    c.eax = R32(c.esp + 0x60u);  // 0022D8ED mov eax, [esp+0x60]
loc_0022D8F1:
    c.eax = R32(c.eax + 0x4u);  // 0022D8F1 mov eax, [eax+0x04]
    c.ebx = uint32_t(R16(c.eax + c.ecx * 2));  // 0022D8F4 movzx ebx, word ptr [eax+ecx*2]
    c.eax = R32(c.edi + 0x30u);  // 0022D8F8 mov eax, [edi+0x30]
    if (int32_t(c.ebx) < int32_t(c.eax)) {  // 0022D8FD jnl 0x0022D910
        c.eax = R32(c.edi + 0x34u);  // 0022D8FF mov eax, [edi+0x34]
        c.ebx = c.ebx + c.ebx * 4;  // 0022D902 lea ebx, [ebx+ebx*4]
        c.ebx = c.ebx << 4u;  // 0022D905 shl ebx, 0x04
        c.ebx = c.ebx + c.eax;  // 0022D908 add ebx, eax
        W32(c.esp + 0x18u, c.ebx);  // 0022D90A mov [esp+0x18], ebx
        goto loc_0022D91E;  // 0022D90E jmp 0x0022D91E
    }
    c.ebx = c.ebx - c.eax;  // 0022D910 sub ebx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 0022D912 mov eax, [edi+0x3C]
    c.ebx = c.ebx << 6u;  // 0022D915 shl ebx, 0x06
    c.ebx = c.ebx + c.eax;  // 0022D918 add ebx, eax
    W32(c.esp + 0x18u, c.ebx);  // 0022D91A mov [esp+0x18], ebx
loc_0022D91E:
    c.ecx = R32(c.esp + 0x68u);  // 0022D91E mov ecx, [esp+0x68]
    c.eax = R32(c.ecx + 0x60u);  // 0022D922 mov eax, [ecx+0x60]
    if (R32(c.ebx + 0xCu) == c.eax) goto loc_0022DB41;  // 0022D928 jz 0x0022DB41
    if ((R32(c.ebx + 0x8u) & 0x22091u) == 0) goto loc_0022DB41;  // 0022D935 jz 0x0022DB41
    { uint32_t ea = (uint32_t)(c.ebx + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D93B movaps xmm0, [ebx+0x20]
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D93F movaps xmm1, [ebx+0x10]
    W32(c.ebx + 0xCu, c.eax);  // 0022D943 mov [ebx+0x0C], eax
    c.eax = c.ebx + 0x20u;  // 0022D946 lea eax, [ebx+0x20]
    c.edx = c.eax;  // 0022D949 mov edx, eax
    c.ecx = R32(c.edx);  // 0022D94B mov ecx, [edx]
    W32(c.esp + 0x70u, c.ecx);  // 0022D94D mov [esp+0x70], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022D951 mov ecx, [edx+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 0022D954 mov [esp+0x74], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022D958 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022D95B mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 0022D95E mov [esp+0x7C], edx
    W32(c.esp + 0x78u, c.ecx);  // 0022D962 mov [esp+0x78], ecx
    c.ecx = c.ebx + 0x10u;  // 0022D966 lea ecx, [ebx+0x10]
    c.edx = c.ecx;  // 0022D969 mov edx, ecx
    c.esi = R32(c.edx);  // 0022D96B mov esi, [edx]
    W32(c.esp + 0x80u, c.esi);  // 0022D96D mov [esp+0x80], esi
    c.esi = R32(c.edx + 0x4u);  // 0022D974 mov esi, [edx+0x04]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0022D977 subps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) c.xmm[1].u[i] = sse_cmp(c.xmm[1].f[i], v.f[i], 1); }  // 0022D97A cmpps xmm1, [esp+0x20], 0x01
    W32(c.esp + 0x84u, c.esi);  // 0022D980 mov [esp+0x84], esi
    c.esi = R32(c.edx + 0x8u);  // 0022D987 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022D98A mov edx, [edx+0x0C]
    { c.eax = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 0022D98D movmskps eax, xmm1
    c.eax = c.eax & 0x7u;  // 0022D990 and eax, 0x07
    ua = (c.eax & 0xFF); ub = 0x7u;
    W32(c.esp + 0x88u, c.esi);  // 0022D995 mov [esp+0x88], esi
    W32(c.esp + 0x8Cu, c.edx);  // 0022D99C mov [esp+0x8C], edx
    if (ua != ub) goto loc_0022DB41;  // 0022D9A3 jnz 0x0022DB41
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D9A9 movaps xmm0, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022D9AE movaps xmm1, [esp+0x80]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022D9B6 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022D9B9 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 0022D9BE cmpps xmm0, xmm1, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 0022D9C2 movmskps ecx, xmm0
    c.ecx = c.ecx & 0x7u;  // 0022D9C5 and ecx, 0x07
    if ((c.ecx & 0xFF) != (c.eax & 0xFF)) goto loc_0022DB41;  // 0022D9CA jnz 0x0022DB41
    c.edx = R32(c.ebx);  // 0022D9D0 mov edx, [ebx]
    c.ecx = c.ebx;  // 0022D9D2 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x20u), 0x0022D9D7);  // 0022D9D4 call [edx+0x20]
    if (c.eax == 0x9u) {  // 0022D9DA jnz 0x0022DA24
        c.ecx = R32(0x8FCEE4u);  // 0022D9DC mov ecx, [0x008FCEE4]
        c.eax = 0x3Cu;  // 0022D9E2 mov eax, 0x3C
        ua = c.eax; ub = c.ecx;
        c.eax = c.eax - c.ecx;  // 0022D9E7 sub eax, ecx
        if (ua == ub) goto loc_0022DB41;  // 0022D9E9 jz 0x0022DB41
        if (int32_t(c.ecx) >= int32_t(0x3Cu)) {  // 0022D9F2 jl 0x0022DA02
            c.esi = 0u;  // 0022D9F4 xor esi, esi
            CallAt(c, 0x00042460, 0x0022D9FB);  // 0022D9F6 call 0x00042460
            W32(c.esi, c.ebx);  // 0022D9FB mov [esi], ebx
            goto loc_0022DB41;  // 0022D9FD jmp 0x0022DB41
        }
        c.edx = R32(0x8FCEE0u);  // 0022DA02 mov edx, [0x008FCEE0]
        c.eax = c.edx + c.ecx * 4;  // 0022DA08 lea eax, [edx+ecx*4]
        c.ecx = c.ecx + 1u;  // 0022DA0B inc ecx
        ua = c.eax;
        W32(0x8FCEE4u, c.ecx);  // 0022DA0E mov [0x008FCEE4], ecx
        c.esi = c.eax;  // 0022DA14 mov esi, eax
        if (ua == 0) {  // 0022DA16 jnz 0x0022DA1D
            CallAt(c, 0x00042460, 0x0022DA1D);  // 0022DA18 call 0x00042460
        }
        W32(c.esi, c.ebx);  // 0022DA1D mov [esi], ebx
        goto loc_0022DB41;  // 0022DA1F jmp 0x0022DB41
    }
    c.ecx = R32(c.ebx + 0x40u);  // 0022DA24 mov ecx, [ebx+0x40]
    c.eax = 0u;  // 0022DA27 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x5Cu, c.ecx);  // 0022DA2B mov [esp+0x5C], ecx
    W32(c.esp + 0x38u, c.eax);  // 0022DA2F mov [esp+0x38], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022DB41;  // 0022DA33 jle 0x0022DB41
    W32(c.esp + 0x14u, c.eax);  // 0022DA39 mov [esp+0x14], eax
    goto loc_0022DA43;  // 0022DA3D jmp 0x0022DA43
loc_0022DA3F:
    c.ebx = R32(c.esp + 0x18u);  // 0022DA3F mov ebx, [esp+0x18]
loc_0022DA43:
    c.ecx = R32(c.ebx + 0x3Cu);  // 0022DA43 mov ecx, [ebx+0x3C]
    c.eax = R32(c.ecx + c.eax * 4);  // 0022DA46 mov eax, [ecx+eax*4]
    c.ecx = R32(c.ebx + 0x34u);  // 0022DA49 mov ecx, [ebx+0x34]
    c.ebx = R32(c.ebx + 0x44u);  // 0022DA4C mov ebx, [ebx+0x44]
    c.esi = c.eax;  // 0022DA4F mov esi, eax
    c.edi = c.eax;  // 0022DA51 mov edi, eax
    c.esi = c.esi >> 6u;  // 0022DA53 shr esi, 0x06
    c.eax = c.eax >> 12u;  // 0022DA56 shr eax, 0x0C
    c.edi = c.edi & 0x3Fu;  // 0022DA59 and edi, 0x3F
    c.esi = c.esi & 0x3Fu;  // 0022DA5C and esi, 0x3F
    c.eax = c.eax & 0x3Fu;  // 0022DA5F and eax, 0x3F
    c.edi = c.edi << 4u;  // 0022DA62 shl edi, 0x04
    c.esi = c.esi << 4u;  // 0022DA65 shl esi, 0x04
    c.eax = c.eax << 4u;  // 0022DA68 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 0022DA6B add eax, ecx
    c.edi = c.edi + c.ecx;  // 0022DA6D add edi, ecx
    c.esi = c.esi + c.ecx;  // 0022DA6F add esi, ecx
    c.ecx = R32(c.esp + 0x14u);  // 0022DA71 mov ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.ebx + c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022DA75 movaps xmm0, [ebx+ecx*1]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022DA79 mulps xmm0, xmm0
    c.ebx = c.ebx + c.ecx;  // 0022DA7C add ebx, ecx
    c.xmm[1] = c.xmm[0];  // 0022DA7E movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0022DA81 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022DA84 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0022DA88 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0022DA8C addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0022DA90 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022DA94 movaps [esp+0xF0], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0022DA9C movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xF0u);
    W32(c.esp + 0x64u, c.eax);  // 0022DAAC mov [esp+0x64], eax
    if (fa > fb) goto loc_0022DB1D;  // 0022DAB0 jnbe 0x0022DB1D
    c.edx = R32(c.ebp + 0xCu);  // 0022DAB2 mov edx, [ebp+0x0C]
    Push(c, c.eax);  // 0022DAB5 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0022DAB6 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 0022DAB9 push esi
    Push(c, c.edx);  // 0022DABA push edx
    c.edx = c.ebx;  // 0022DABB mov edx, ebx
    c.ecx = c.edi;  // 0022DABD mov ecx, edi
    CallAt(c, 0x002D2410, 0x0022DAC4);  // 0022DABF call 0x002D2410
    c.esp = c.esp + 0xCu;  // 0022DAC4 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0022DB1D;  // 0022DAC9 jz 0x0022DB1D
    c.ecx = R32(0x8FD3F4u);  // 0022DACB mov ecx, [0x008FD3F4]
    c.eax = 0x50u;  // 0022DAD1 mov eax, 0x50
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 0022DAD6 sub eax, ecx
    if (ua == ub) goto loc_0022DB1D;  // 0022DAD8 jz 0x0022DB1D
    if (int32_t(c.ecx) >= int32_t(0x50u)) {  // 0022DADD jl 0x0022DAE9
        W32(c.esp + 0x58u, 0x0u);  // 0022DADF mov dword ptr [esp+0x58], 0x00
        goto loc_0022DB05;  // 0022DAE7 jmp 0x0022DB05
    }
    c.edx = R32(0x8FD3F0u);  // 0022DAE9 mov edx, [0x008FD3F0]
    c.eax = c.ecx;  // 0022DAEF mov eax, ecx
    c.eax = c.eax << 4u;  // 0022DAF1 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 0022DAF4 add eax, edx
    c.ecx = c.ecx + 1u;  // 0022DAF6 inc ecx
    ua = c.eax;
    W32(0x8FD3F4u, c.ecx);  // 0022DAF9 mov [0x008FD3F4], ecx
    W32(c.esp + 0x58u, c.eax);  // 0022DAFF mov [esp+0x58], eax
    if (ua != 0) goto loc_0022DB0A;  // 0022DB03 jnz 0x0022DB0A
loc_0022DB05:
    CallAt(c, 0x00042460, 0x0022DB0A);  // 0022DB05 call 0x00042460
loc_0022DB0A:
    c.eax = R32(c.esp + 0x58u);  // 0022DB0A mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x64u);  // 0022DB0E mov ecx, [esp+0x64]
    W32(c.eax, c.edi);  // 0022DB12 mov [eax], edi
    W32(c.eax + 0x4u, c.esi);  // 0022DB14 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.ecx);  // 0022DB17 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ebx);  // 0022DB1A mov [eax+0x0C], ebx
loc_0022DB1D:
    c.eax = R32(c.esp + 0x38u);  // 0022DB1D mov eax, [esp+0x38]
    c.edx = R32(c.esp + 0x14u);  // 0022DB21 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x5Cu);  // 0022DB25 mov ecx, [esp+0x5C]
    c.eax = c.eax + 1u;  // 0022DB29 inc eax
    c.edx = c.edx + 0x10u;  // 0022DB2A add edx, 0x10
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x38u, c.eax);  // 0022DB2F mov [esp+0x38], eax
    W32(c.esp + 0x14u, c.edx);  // 0022DB33 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022DA3F;  // 0022DB37 jl 0x0022DA3F
    c.edi = R32(c.esp + 0x6Cu);  // 0022DB3D mov edi, [esp+0x6C]
loc_0022DB41:
    c.ecx = R32(c.esp + 0x3Cu);  // 0022DB41 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x1Cu);  // 0022DB45 mov eax, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 0022DB49 inc ecx
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x3Cu, c.ecx);  // 0022DB4C mov [esp+0x3C], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022D8ED;  // 0022DB50 jl 0x0022D8ED
    c.esi = R32(c.ebp + 0x8u);  // 0022DB56 mov esi, [ebp+0x08]
    c.ebx = 0u;  // 0022DB59 xor ebx, ebx
loc_0022DB5B:
    c.ecx = R32(c.esp + 0xCu);  // 0022DB5B mov ecx, [esp+0x0C]
    c.edi = R32(c.esp + 0x10u);  // 0022DB5F mov edi, [esp+0x10]
    c.eax = R32(0x95F4FCu);  // 0022DB63 mov eax, [0x0095F4FC]
    c.edx = R32(c.eax + 0xCu);  // 0022DB68 mov edx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 0022DB6B inc ecx
    c.edi = c.edi + 0x4u;  // 0022DB6C add edi, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0xCu, c.ecx);  // 0022DB71 mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edi);  // 0022DB75 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0022D879;  // 0022DB79 jl 0x0022D879
loc_0022DB7F:
    SetLow8(c.ecx, uint32_t(R8(0x98E8D0u)));  // 0022DB7F mov cl, byte ptr [0x0098E8D0]
    c.eax = 0x1u;  // 0022DB85 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 0022DB8C jnz 0x0022DBA2
        W32(0x98E8D0u, R32(0x98E8D0u) | c.eax);  // 0022DB8E or [0x0098E8D0], eax
        c.ecx = 0x80u;  // 0022DB94 mov ecx, 0x80
        c.eax = 0u;  // 0022DB99 xor eax, eax
        c.edi = 0x98E6D0u;  // 0022DB9B mov edi, 0x98E6D0
        x86_rep_stos(c, kernel::g_base, 4);  // 0022DBA0 rep stosd
    }
    c.ecx = R32(c.esp + 0x44u);  // 0022DBA2 mov ecx, [esp+0x44]
    c.ebx = R32(c.esp + 0x24u);  // 0022DBA6 mov ebx, [esp+0x24]
    c.eax = R32(c.esp + 0x40u);  // 0022DBAA mov eax, [esp+0x40]
    c.edx = R32(c.esp + 0x48u);  // 0022DBAE mov edx, [esp+0x48]
    c.esi = R32(c.esp + 0x4Cu);  // 0022DBB2 mov esi, [esp+0x4C]
    c.edi = R32(c.esp + 0x20u);  // 0022DBB6 mov edi, [esp+0x20]
    W32(0x98E6C4u, c.ebx);  // 0022DBBA mov [0x0098E6C4], ebx
    c.ebx = R32(c.esp + 0x28u);  // 0022DBC0 mov ebx, [esp+0x28]
    W32(0x98E6B4u, c.ecx);  // 0022DBC4 mov [0x0098E6B4], ecx
    W32(c.esp + 0xB4u, c.ecx);  // 0022DBCA mov [esp+0xB4], ecx
    c.ecx = c.esp + 0xA0u;  // 0022DBD1 lea ecx, [esp+0xA0]
    W32(0x98E6B0u, c.eax);  // 0022DBD8 mov [0x0098E6B0], eax
    W32(0x98E6B8u, c.edx);  // 0022DBDD mov [0x0098E6B8], edx
    W32(0x98E6C8u, c.ebx);  // 0022DBE3 mov [0x0098E6C8], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0022DBE9 mov ebx, [esp+0x2C]
    W32(c.esp + 0xB0u, c.eax);  // 0022DBED mov [esp+0xB0], eax
    c.eax = R32(c.esp + 0x28u);  // 0022DBF4 mov eax, [esp+0x28]
    W32(c.esp + 0xB8u, c.edx);  // 0022DBF8 mov [esp+0xB8], edx
    c.edx = R32(c.esp + 0x24u);  // 0022DBFF mov edx, [esp+0x24]
    Push(c, c.ecx);  // 0022DC03 push ecx
    Push(c, 0x935664u);  // 0022DC04 push 0x935664
    W32(0x98E6BCu, c.esi);  // 0022DC09 mov [0x0098E6BC], esi
    W32(0x98E6C0u, c.edi);  // 0022DC0F mov [0x0098E6C0], edi
    W32(0x98E6CCu, c.ebx);  // 0022DC15 mov [0x0098E6CC], ebx
    W32(c.esp + 0xC4u, c.esi);  // 0022DC1B mov [esp+0xC4], esi
    W32(c.esp + 0xC8u, c.edi);  // 0022DC22 mov [esp+0xC8], edi
    W32(c.esp + 0xCCu, c.edx);  // 0022DC29 mov [esp+0xCC], edx
    W32(c.esp + 0xD0u, c.eax);  // 0022DC30 mov [esp+0xD0], eax
    W32(c.esp + 0xD4u, c.ebx);  // 0022DC37 mov [esp+0xD4], ebx
    W32(c.esp + 0xD8u, 0x98E6D0u);  // 0022DC3E mov dword ptr [esp+0xD8], 0x98E6D0
    W32(c.esp + 0xDCu, 0x0u);  // 0022DC49 mov dword ptr [esp+0xDC], 0x00
    W32(c.esp + 0xE0u, 0x80u);  // 0022DC54 mov dword ptr [esp+0xE0], 0x80
    W32(c.esp + 0xE4u, 0x22091u);  // 0022DC5F mov dword ptr [esp+0xE4], 0x22091
    CallAt(c, 0x002C72E0, 0x0022DC6F);  // 0022DC6A call 0x002C72E0
    c.eax = R32(c.esp + 0xDCu);  // 0022DC6F mov eax, [esp+0xDC]
    c.edx = 0u;  // 0022DC76 xor edx, edx
    c.esp = c.esp + 0x8u;  // 0022DC78 add esp, 0x08
    ua = c.eax;
    W32(0x98E6A0u, c.eax);  // 0022DC7D mov [0x0098E6A0], eax
    W32(c.esp + 0xCu, c.edx);  // 0022DC82 mov [esp+0x0C], edx
    if (int32_t(ua) <= 0) goto loc_0022DD39;  // 0022DC86 jle 0x0022DD39
    c.edi = R32(0x8FD684u);  // 0022DC8C mov edi, [0x008FD684]
loc_0022DC92:
    c.ecx = R32(c.edx * 4 + 0x98E6D0u);  // 0022DC92 mov ecx, [edx*4+0x98E6D0]
    c.eax = c.ecx;  // 0022DC99 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0022DC9B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0022DD27;  // 0022DCA5 jnl 0x0022DD27
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0022DCAB mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0022DCB2 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0022DD27;  // 0022DCB7 jnz 0x0022DD27
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0022DCB9 mov esi, [eax*8+0x97A968]
    ua = c.esi;
    W32(c.esp + 0x1Cu, c.esi);  // 0022DCC2 mov [esp+0x1C], esi
    if (ua == 0) goto loc_0022DD27;  // 0022DCC6 jz 0x0022DD27
    if (c.esi == R32(0x95F6F0u)) goto loc_0022DD27;  // 0022DCCE jz 0x0022DD27
    c.eax = R32(c.esi + 0xDCu);  // 0022DCD0 mov eax, [esi+0xDC]
    if (c.eax == 0) goto loc_0022DD27;  // 0022DCD8 jz 0x0022DD27
    if (int32_t(c.edi) >= int32_t(0x8u)) goto loc_0022DD27;  // 0022DCDD jnl 0x0022DD27
    c.edx = R32(0x8FD680u);  // 0022DCDF mov edx, [0x008FD680]
    c.ebx = c.edi + c.edi * 4;  // 0022DCE5 lea ebx, [edi+edi*4]
    c.ebx = c.ebx << 4u;  // 0022DCE8 shl ebx, 0x04
    c.ebx = c.ebx + c.edx;  // 0022DCEB add ebx, edx
    c.edi = c.edi + 1u;  // 0022DCED inc edi
    ua = c.ebx;
    W32(0x8FD684u, c.edi);  // 0022DCF0 mov [0x008FD684], edi
    if (ua == 0) {  // 0022DCF6 jnz 0x0022DCFD
        CallAt(c, 0x00042460, 0x0022DCFD);  // 0022DCF8 call 0x00042460
    }
    c.edx = c.esp + 0xA0u;  // 0022DCFD lea edx, [esp+0xA0]
    Push(c, c.edx);  // 0022DD04 push edx
    Push(c, c.esi);  // 0022DD05 push esi
    CallAt(c, 0x002DE120, 0x0022DD0B);  // 0022DD06 call 0x002DE120
    c.edx = R32(c.esp + 0xCu);  // 0022DD0B mov edx, [esp+0x0C]
    c.esi = c.eax;  // 0022DD0F mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0022DD11 mov eax, [esp+0x1C]
    c.ecx = 0x10u;  // 0022DD15 mov ecx, 0x10
    c.edi = c.ebx;  // 0022DD1A mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 0022DD1C rep movsd
    W32(c.ebx + 0x40u, c.eax);  // 0022DD1E mov [ebx+0x40], eax
    c.edi = R32(0x8FD684u);  // 0022DD21 mov edi, [0x008FD684]
loc_0022DD27:
    c.eax = R32(0x98E6A0u);  // 0022DD27 mov eax, [0x0098E6A0]
    c.edx = c.edx + 1u;  // 0022DD2C inc edx
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0xCu, c.edx);  // 0022DD2F mov [esp+0x0C], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_0022DC92;  // 0022DD33 jl 0x0022DC92
loc_0022DD39:
    c.edi = Pop(c);  // 0022DD39 pop edi
    c.esi = Pop(c);  // 0022DD3A pop esi
    c.ebx = Pop(c);  // 0022DD3B pop ebx
    c.esp = c.ebp;  // 0022DD3C mov esp, ebp
    c.ebp = Pop(c);  // 0022DD3E pop ebp
    return Ret(c);  // 0022DD3F ret
}

// PhysBoxShape_DebugDraw (00226950): (eax a box shape) its eight corners and the lines of its edges and contacts worked out in the box's place; the game's drawing calls are compiled out, so nothing but its own stack is written
void PhysBoxShape_DebugDraw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00226950 push ebp
    c.ebp = c.esp;  // 00226951 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00226953 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x114u;  // 00226956 sub esp, 0x114
    Push(c, c.ebx);  // 0022695C push ebx
    Push(c, c.esi);  // 0022695D push esi
    Push(c, c.edi);  // 0022695E push edi
    c.edi = c.eax;  // 0022695F mov edi, eax
    c.esi = R32(c.edi + 0x34u);  // 00226961 mov esi, [edi+0x34]
    c.edx = 0u;  // 00226964 xor edx, edx
    if (c.esi == c.edx) goto loc_00226E98;  // 00226968 jz 0x00226E98
    c.eax = c.esi;  // 0022696E mov eax, esi
    c.ecx = R32(c.eax);  // 00226970 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00226972 mov [esp+0x60], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00226976 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 00226979 mov [esp+0x64], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022697D mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00226980 mov eax, [eax+0x0C]
    W32(c.esp + 0x68u, c.ecx);  // 00226983 mov [esp+0x68], ecx
    W32(c.esp + 0x6Cu, c.eax);  // 00226987 mov [esp+0x6C], eax
    c.ebx = c.esi + 0x10u;  // 0022698B lea ebx, [esi+0x10]
    c.ecx = c.ebx;  // 0022698E mov ecx, ebx
    c.eax = R32(c.ecx);  // 00226990 mov eax, [ecx]
    W32(c.esp + 0x20u, c.eax);  // 00226992 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x4u);  // 00226996 mov eax, [ecx+0x04]
    W32(c.esp + 0x24u, c.eax);  // 00226999 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x8u);  // 0022699D mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002269A0 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 002269A3 mov [esp+0x28], eax
    LoadSS(c, 1, R32(0x83EB24u));  // 002269A7 movss xmm1, dword ptr [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002269AF movaps xmm3, [esp+0x60]
    W32(c.esp + 0x2Cu, c.ecx);  // 002269B4 mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002269B8 movaps xmm2, [esp+0x20]
    c.eax = c.esi + 0x20u;  // 002269BD lea eax, [esi+0x20]
    c.ecx = R32(c.eax);  // 002269C0 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 002269C2 mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002269C6 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 002269C9 mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002269CD mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002269D0 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 002269D3 mov [esp+0x4C], eax
    c.eax = c.esi + 0x30u;  // 002269D7 lea eax, [esi+0x30]
    W32(c.esp + 0x48u, c.ecx);  // 002269DA mov [esp+0x48], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002269DE movaps xmm4, [esp+0x40]
    W32(c.esp + 0x38u, c.eax);  // 002269E3 mov [esp+0x38], eax
    c.ecx = R32(c.eax);  // 002269E7 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 002269E9 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002269ED mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 002269F0 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002269F4 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002269F7 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 002269FA mov [esp+0x1C], edx
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002269FE shufps xmm1, xmm1, 0x00
    W32(c.esp + 0x58u, c.ecx);  // 00226A02 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.eax);  // 00226A06 mov [esp+0x5C], eax
    c.ebx = c.ebx;  // 00226A0A lea ebx, [ebx]
loc_00226A10:
    c.eax = R32(c.esp + 0x1Cu);  // 00226A10 mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 00226A16 jnz 0x00226A1F
        LoadSS(c, 0, R32(c.edi + 0x40u));  // 00226A18 movss xmm0, dword ptr [edi+0x40]
        goto loc_00226A27;  // 00226A1D jmp 0x00226A27
    }
    c.xmm[0] = X86Xmm{};  // 00226A1F xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x40u);  // 00226A22 subss xmm0, [edi+0x40]
loc_00226A27:
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00226A27 movss [esp+0x20], xmm0
    W32(c.esp + 0x3Cu, 0x0u);  // 00226A2D mov dword ptr [esp+0x3C], 0x00
loc_00226A35:
    c.eax = R32(c.esp + 0x3Cu);  // 00226A35 mov eax, [esp+0x3C]
    if (c.eax == 0) {  // 00226A3B jnz 0x00226A44
        LoadSS(c, 0, R32(c.edi + 0x44u));  // 00226A3D movss xmm0, dword ptr [edi+0x44]
        goto loc_00226A4C;  // 00226A42 jmp 0x00226A4C
    }
    c.xmm[0] = X86Xmm{};  // 00226A44 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x44u);  // 00226A47 subss xmm0, [edi+0x44]
loc_00226A4C:
    c.ecx = c.edx;  // 00226A4C mov ecx, edx
    c.eax = 0u;  // 00226A4E xor eax, eax
    c.ecx = c.ecx << 4u;  // 00226A50 shl ecx, 0x04
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00226A53 movss [esp+0x24], xmm0
    c.ecx = c.esp + c.ecx * 1 + 0xA0u;  // 00226A59 lea ecx, [esp+ecx*1+0xA0]
loc_00226A60:
    if (c.eax == 0) {  // 00226A62 jnz 0x00226A6B
        LoadSS(c, 0, R32(c.edi + 0x48u));  // 00226A64 movss xmm0, dword ptr [edi+0x48]
        goto loc_00226A73;  // 00226A69 jmp 0x00226A73
    }
    c.xmm[0] = X86Xmm{};  // 00226A6B xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x48u);  // 00226A6E subss xmm0, [edi+0x48]
loc_00226A73:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00226A73 movss [esp+0x28], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00226A79 movaps xmm5, [esp+0x20]
    c.xmm[0] = c.xmm[1];  // 00226A7E movaps xmm0, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226A81 mulps xmm0, xmm5
    c.xmm[5] = c.xmm[0];  // 00226A84 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 00226A87 shufps xmm5, xmm0, 0xAA
    c.xmm[6] = c.xmm[4];  // 00226A8B movaps xmm6, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00226A8E mulps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 00226A91 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00226A94 shufps xmm5, xmm0, 0x55
    c.xmm[7] = c.xmm[2];  // 00226A98 movaps xmm7, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00226A9B mulps xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 00226A9E movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 00226AA1 shufps xmm5, xmm0, 0x00
    c.xmm[0] = c.xmm[3];  // 00226AA5 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226AA8 mulps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00226AAB movaps xmm5, [esp+0x50]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 00226AB0 addps xmm5, xmm0
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 00226AB3 addps xmm5, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 00226AB6 addps xmm5, xmm6
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226AB9 movaps [ecx], xmm5
    c.edx = c.edx + 1u;  // 00226ABC inc edx
    c.ecx = c.ecx + 0x10u;  // 00226ABD add ecx, 0x10
    c.eax = c.eax + 1u;  // 00226AC0 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00226A60;  // 00226AC4 jl 0x00226A60
    c.eax = R32(c.esp + 0x3Cu);  // 00226AC6 mov eax, [esp+0x3C]
    c.eax = c.eax + 1u;  // 00226ACA inc eax
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x3Cu, c.eax);  // 00226ACE mov [esp+0x3C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00226A35;  // 00226AD2 jl 0x00226A35
    c.eax = R32(c.esp + 0x1Cu);  // 00226AD8 mov eax, [esp+0x1C]
    c.eax = c.eax + 1u;  // 00226ADC inc eax
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x1Cu, c.eax);  // 00226AE0 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00226A10;  // 00226AE4 jl 0x00226A10
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226AEA movaps xmm0, [esp+0xE0]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00226AF2 movaps xmm1, [esp+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00226AFA movaps xmm2, [esp+0x100]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00226B02 movaps xmm3, [esp+0xC0]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00226B0A movaps xmm4, [esp+0xF0]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 00226B12 movaps xmm5, [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 00226B1A movaps xmm6, [esp+0x110]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 00226B22 movaps xmm7, [esp+0xD0]
    c.edx = c.esp + 0xCu;  // 00226B2A lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226B2E movups [edx], xmm0
    c.eax = c.esp + 0xCu;  // 00226B31 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226B35 movups [eax], xmm1
    c.ecx = c.esp + 0xCu;  // 00226B38 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226B3C movups [ecx], xmm2
    c.edx = c.esp + 0xCu;  // 00226B3F lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226B43 movups [edx], xmm0
    c.eax = c.esp + 0xCu;  // 00226B46 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226B4A movups [eax], xmm3
    c.ecx = c.esp + 0xCu;  // 00226B4D lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226B51 movups [ecx], xmm2
    c.edx = c.esp + 0xCu;  // 00226B54 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226B58 movups [edx], xmm1
    c.eax = c.esp + 0xCu;  // 00226B5B lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226B5F movups [eax], xmm3
    c.ecx = c.esp + 0xCu;  // 00226B62 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226B66 movups [ecx], xmm4
    c.edx = c.esp + 0xCu;  // 00226B69 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226B6D movups [edx], xmm5
    c.eax = c.esp + 0xCu;  // 00226B70 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226B74 movups [eax], xmm6
    c.ecx = c.esp + 0xCu;  // 00226B77 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226B7B movups [ecx], xmm4
    c.edx = c.esp + 0xCu;  // 00226B7E lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226B82 movups [edx], xmm7
    c.eax = c.esp + 0xCu;  // 00226B85 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226B89 movups [eax], xmm6
    c.ecx = c.esp + 0xCu;  // 00226B8C lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226B90 movups [ecx], xmm5
    c.edx = c.esp + 0xCu;  // 00226B93 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226B97 movups [edx], xmm7
    c.eax = c.esp + 0xCu;  // 00226B9A lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226B9E movups [eax], xmm0
    c.ecx = c.esp + 0xCu;  // 00226BA1 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226BA5 movups [ecx], xmm1
    c.edx = c.esp + 0xCu;  // 00226BA8 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226BAC movups [edx], xmm4
    c.eax = c.esp + 0xCu;  // 00226BAF lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226BB3 movups [eax], xmm0
    c.ecx = c.esp + 0xCu;  // 00226BB6 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226BBA movups [ecx], xmm5
    c.edx = c.esp + 0xCu;  // 00226BBD lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226BC1 movups [edx], xmm4
    c.eax = c.esp + 0xCu;  // 00226BC4 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226BC8 movups [eax], xmm1
    c.ecx = c.esp + 0xCu;  // 00226BCB lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226BCF movups [ecx], xmm5
    c.edx = c.esp + 0xCu;  // 00226BD2 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226BD6 movups [edx], xmm2
    c.eax = c.esp + 0xCu;  // 00226BD9 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226BDD movups [eax], xmm3
    c.ecx = c.esp + 0xCu;  // 00226BE0 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226BE4 movups [ecx], xmm6
    c.edx = c.esp + 0xCu;  // 00226BE7 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226BEB movups [edx], xmm2
    c.eax = c.esp + 0xCu;  // 00226BEE lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226BF2 movups [eax], xmm7
    c.ecx = c.esp + 0xCu;  // 00226BF5 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226BF9 movups [ecx], xmm6
    c.edx = c.esp + 0xCu;  // 00226BFC lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226C00 movups [edx], xmm3
    c.eax = c.esp + 0xCu;  // 00226C03 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226C07 movups [eax], xmm7
    c.ecx = c.esp + 0xCu;  // 00226C0A lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226C0E movups [ecx], xmm3
    c.edx = c.esp + 0xCu;  // 00226C11 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226C15 movups [edx], xmm1
    c.eax = c.esp + 0xCu;  // 00226C18 lea eax, [esp+0x0C]
    c.ecx = c.esp + 0xCu;  // 00226C1C lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226C20 movups [eax], xmm7
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[3]; }  // 00226C23 movups [ecx], xmm3
    c.edx = c.esp + 0xCu;  // 00226C26 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226C2A movups [edx], xmm5
    c.eax = c.esp + 0xCu;  // 00226C2D lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00226C31 movups [eax], xmm7
    c.ecx = c.esp + 0xCu;  // 00226C34 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226C38 movups [ecx], xmm1
    c.edx = c.esp + 0xCu;  // 00226C3B lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 00226C3F movups [edx], xmm5
    c.eax = c.esp + 0xCu;  // 00226C42 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226C46 movups [eax], xmm2
    c.ecx = c.esp + 0xCu;  // 00226C49 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226C4D movups [ecx], xmm0
    c.edx = c.esp + 0xCu;  // 00226C50 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226C54 movups [edx], xmm6
    c.eax = c.esp + 0xCu;  // 00226C57 lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226C5B movups [eax], xmm2
    c.ecx = c.esp + 0xCu;  // 00226C5E lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226C62 movups [ecx], xmm4
    c.edx = c.esp + 0xCu;  // 00226C65 lea edx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.edx); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 00226C69 movups [edx], xmm6
    c.eax = c.esp + 0xCu;  // 00226C6C lea eax, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00226C70 movups [eax], xmm0
    c.edx = c.edi + 0x90u;  // 00226C73 lea edx, [edi+0x90]
    c.eax = R32(c.edx);  // 00226C79 mov eax, [edx]
    W32(c.esp + 0x50u, c.eax);  // 00226C7B mov [esp+0x50], eax
    c.ecx = c.esp + 0xCu;  // 00226C7F lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 00226C83 movups [ecx], xmm4
    c.ecx = R32(c.edx + 0x4u);  // 00226C86 mov ecx, [edx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 00226C89 mov eax, [edx+0x08]
    W32(c.esp + 0x54u, c.ecx);  // 00226C8C mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00226C90 mov ecx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 00226C93 mov [esp+0x5C], ecx
    W32(c.esp + 0x58u, c.eax);  // 00226C97 mov [esp+0x58], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226C9B movaps xmm0, [esp+0x50]
    c.edx = c.esi;  // 00226CA0 mov edx, esi
    c.eax = R32(c.edx);  // 00226CA2 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00226CA4 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00226CA7 mov [esp+0x24], ecx
    W32(c.esp + 0x20u, c.eax);  // 00226CAB mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 00226CAF mov eax, [edx+0x08]
    c.ecx = R32(c.edx + 0xCu);  // 00226CB2 mov ecx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00226CB5 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.eax);  // 00226CB9 mov [esp+0x28], eax
    c.edx = c.ebx;  // 00226CBD mov edx, ebx
    c.eax = R32(c.edx);  // 00226CBF mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00226CC1 mov ecx, [edx+0x04]
    W32(c.esp + 0x60u, c.eax);  // 00226CC4 mov [esp+0x60], eax
    c.eax = R32(c.edx + 0x8u);  // 00226CC8 mov eax, [edx+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 00226CCB mov [esp+0x64], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00226CCF mov ecx, [edx+0x0C]
    W32(c.esp + 0x68u, c.eax);  // 00226CD2 mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.ecx);  // 00226CD6 mov [esp+0x6C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00226CDA movaps xmm3, [esp+0x60]
    c.eax = c.esi + 0x20u;  // 00226CDF lea eax, [esi+0x20]
    c.edx = c.eax;  // 00226CE2 mov edx, eax
    c.ecx = R32(c.edx);  // 00226CE4 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00226CE6 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00226CEA mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00226CED mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00226CF1 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00226CF4 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00226CF7 mov [esp+0x48], ecx
    c.ecx = R32(c.esi);  // 00226CFB mov ecx, [esi]
    c.xmm[1] = c.xmm[0];  // 00226CFD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00226D00 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x4Cu, c.edx);  // 00226D04 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00226D08 movaps xmm2, [esp+0x40]
    c.edx = R32(c.esi + 0x4u);  // 00226D0D mov edx, [esi+0x04]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00226D10 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00226D13 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00226D16 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00226D1A mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00226D1D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00226D20 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226D24 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226D29 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 00226D2C movaps xmm4, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 00226D2F addps xmm4, xmm3
    W32(c.esp + 0x20u, c.ecx);  // 00226D32 mov [esp+0x20], ecx
    c.ecx = R32(c.esi + 0x8u);  // 00226D36 mov ecx, [esi+0x08]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a + b; } }  // 00226D39 addps xmm4, xmm2
    W32(c.esp + 0x24u, c.edx);  // 00226D3C mov [esp+0x24], edx
    c.edx = R32(c.esi + 0xCu);  // 00226D40 mov edx, [esi+0x0C]
    LoadSS(c, 1, R32(c.edi + 0x120u));  // 00226D43 movss xmm1, dword ptr [edi+0x120]
    c.xmm[0] = X86Xmm{};  // 00226D4B xorps xmm0, xmm0
    LoadSS(c, 5, R32(c.esp + 0x8Cu));  // 00226D4E movss xmm5, dword ptr [esp+0x8C]
    LoadSS(c, 6, R32(c.esp + 0x9Cu));  // 00226D57 movss xmm6, dword ptr [esp+0x9C]
    LoadSS(c, 7, R32(c.esp + 0x18u));  // 00226D60 movss xmm7, dword ptr [esp+0x18]
    W32(c.esp + 0x28u, c.ecx);  // 00226D66 mov [esp+0x28], ecx
    c.ecx = R32(c.ebx);  // 00226D6A mov ecx, [ebx]
    W32(c.esp + 0x2Cu, c.edx);  // 00226D6C mov [esp+0x2C], edx
    c.edx = R32(c.ebx + 0x4u);  // 00226D70 mov edx, [ebx+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 00226D73 mov [esp+0x60], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 00226D77 mov ecx, [ebx+0x08]
    W32(c.esp + 0x64u, c.edx);  // 00226D7A mov [esp+0x64], edx
    c.edx = R32(c.ebx + 0xCu);  // 00226D7E mov edx, [ebx+0x0C]
    W32(c.esp + 0x68u, c.ecx);  // 00226D81 mov [esp+0x68], ecx
    c.ecx = R32(c.eax);  // 00226D85 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 00226D87 mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x4u);  // 00226D8B mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00226D8E mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00226D92 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 00226D95 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 00226D99 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x38u);  // 00226D9C mov eax, [esp+0x38]
    W32(c.esp + 0x48u, c.ecx);  // 00226DA0 mov [esp+0x48], ecx
    c.ecx = R32(c.eax);  // 00226DA4 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 00226DA6 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 00226DAA mov edx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 00226DAD mov [esp+0x70], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00226DB1 mov ecx, [eax+0x08]
    W32(c.esp + 0x74u, c.edx);  // 00226DB4 mov [esp+0x74], edx
    c.edx = R32(c.eax + 0xCu);  // 00226DB8 mov edx, [eax+0x0C]
    W32(c.esp + 0x78u, c.ecx);  // 00226DBB mov [esp+0x78], ecx
    W32(c.esp + 0x7Cu, c.edx);  // 00226DBF mov [esp+0x7C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00226DC3 subss xmm0, xmm1
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00226DC7 movss [esp+0x38], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00226DCD movss [esp+0x1C], xmm0
    c.ecx = c.edi + 0x134u;  // 00226DD3 lea ecx, [edi+0x134]
    c.eax = c.edi + 0x50u;  // 00226DD9 lea eax, [edi+0x50]
    c.edx = 0x4u;  // 00226DDC mov edx, 0x04
loc_00226DE1:
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00226DE1 movaps xmm2, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00226DE6 movaps xmm3, [esp+0x60]
    c.esi = c.eax;  // 00226DEB mov esi, eax
    c.edi = R32(c.esi);  // 00226DED mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 00226DEF mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 00226DF3 mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00226DF6 mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 00226DFA mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00226DFD mov esi, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.esi);  // 00226E00 mov [esp+0x5C], esi
    W32(c.esp + 0x58u, c.edi);  // 00226E04 mov [esp+0x58], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226E08 movaps xmm0, [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 00226E0D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00226E10 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00226E14 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00226E17 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00226E1A shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00226E1E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00226E21 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00226E24 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00226E28 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226E2D mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00226E30 movaps xmm1, [esp+0x70]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00226E35 addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00226E38 movss xmm0, dword ptr [esp+0x38]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00226E3E addps xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx));  // 00226E41 movss xmm3, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00226E45 subss xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00226E49 addps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 00226E4C movaps xmm2, xmm1
    c.esi = c.esp + 0x80u;  // 00226E4F lea esi, [esp+0x80]
    c.eax = c.eax + 0x10u;  // 00226E56 add eax, 0x10
    c.ecx = c.ecx + 0x4u;  // 00226E59 add ecx, 0x04
    c.edx = c.edx - 1u;  // 00226E5C dec edx
    ua = c.edx;
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00226E5D shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226E61 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 00226E64 addps xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00226E67 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00226E6D subss xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226E71 movups [esi], xmm2
    c.esi = c.esp + 0x90u;  // 00226E74 lea esi, [esp+0x90]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00226E7B shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00226E7F mulps xmm0, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00226E82 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00226E85 movups [esi], xmm1
    c.esi = c.esp + 0xCu;  // 00226E88 lea esi, [esp+0x0C]
    c.xmm[0] = c.xmm[7];  // 00226E8C movaps xmm0, xmm7
    { uint32_t ea = (uint32_t)(c.esi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00226E8F movups [esi], xmm2
    if (ua != 0) goto loc_00226DE1;  // 00226E92 jnz 0x00226DE1
loc_00226E98:
    c.edi = Pop(c);  // 00226E98 pop edi
    c.esi = Pop(c);  // 00226E99 pop esi
    c.ebx = Pop(c);  // 00226E9A pop ebx
    c.esp = c.ebp;  // 00226E9B mov esp, ebp
    c.ebp = Pop(c);  // 00226E9D pop ebp
    return Ret(c);  // 00226E9E ret
}

// Ragdoll_UpdateBoneMatrices (0022C0F0): (the ragdoll; ret 4) each bone's matrix worked out from its parent bone's and its own rest pose, or from the body for a root, and the change since the pose before kept (SIMD)
void Ragdoll_UpdateBoneMatrices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0022C0F0 push ebp
    c.ebp = c.esp;  // 0022C0F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0022C0F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1E4u;  // 0022C0F6 sub esp, 0x1E4
    Push(c, c.ebx);  // 0022C0FC push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0022C0FD mov ebx, [ebp+0x08]
    c.eax = R32(c.ebx + 0x22Cu);  // 0022C100 mov eax, [ebx+0x22C]
    c.ecx = uint32_t(R8(c.eax + 0x2Fu));  // 0022C106 movzx ecx, byte ptr [eax+0x2F]
    c.eax = R32(0x8DFDD4u);  // 0022C10A mov eax, [0x008DFDD4]
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 0022C111 push esi
    Push(c, c.edi);  // 0022C112 push edi
    W32(c.esp + 0x1Cu, c.ecx);  // 0022C113 mov [esp+0x1C], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0022C117 jle 0x0022C11D
        W32(c.esp + 0x1Cu, c.eax);  // 0022C119 mov [esp+0x1C], eax
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0022C11D mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0022C121 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 0022C125 mov [esp+0x20], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_0022C74B;  // 0022C129 jle 0x0022C74B
    c.edi = 0u;  // 0022C12F xor edi, edi
    W32(c.esp + 0x24u, c.edi);  // 0022C131 mov [esp+0x24], edi
    W32(c.esp + 0x18u, c.eax);  // 0022C135 mov [esp+0x18], eax
    goto loc_0022C140;  // 0022C139 jmp 0x0022C140
loc_0022C13B:
    c.ebx = R32(c.ebp + 0x8u);  // 0022C13B mov ebx, [ebp+0x08]
    c.edi = c.edi;  // 0022C13E mov edi, edi
loc_0022C140:
    c.esi = R32(c.ebx + 0x22Cu);  // 0022C140 mov esi, [ebx+0x22C]
    Push(c, c.eax);  // 0022C146 push eax
    Push(c, c.esi);  // 0022C147 push esi
    CallAt(c, 0x0023A2A0, 0x0022C14D);  // 0022C148 call 0x0023A2A0
    c.edx = R32(c.esp + 0x18u);  // 0022C14D mov edx, [esp+0x18]
    c.ecx = R32(0x8DFDD0u);  // 0022C151 mov ecx, [0x008DFDD0]
    c.ecx = c.ecx + c.edx;  // 0022C157 add ecx, edx
    c.edx = R32(c.ecx + 0x54u);  // 0022C159 mov edx, [ecx+0x54]
    ua = c.edx; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x28u, c.ecx);  // 0022C15F mov [esp+0x28], ecx
    if (ua != ub) {  // 0022C163 jz 0x0022C281
        if (c.edx == 0) goto loc_0022C724;  // 0022C16B jz 0x0022C724
        c.esi = R32(c.esi + 0x20u);  // 0022C171 mov esi, [esi+0x20]
        c.eax = c.eax << 6u;  // 0022C174 shl eax, 0x06
        c.eax = c.eax + c.esi * 1 + 0x30u;  // 0022C177 lea eax, [eax+esi*1+0x30]
        c.edx = c.eax;  // 0022C17B mov edx, eax
        c.ebx = R32(c.edx);  // 0022C17D mov ebx, [edx]
        W32(c.esp + 0x110u, c.ebx);  // 0022C17F mov [esp+0x110], ebx
        c.ebx = R32(c.edx + 0x4u);  // 0022C186 mov ebx, [edx+0x04]
        { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C189 movaps xmm0, [ecx+0x30]
        W32(c.esp + 0x114u, c.ebx);  // 0022C18D mov [esp+0x114], ebx
        c.ebx = R32(c.edx + 0x8u);  // 0022C194 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0022C197 mov edx, [edx+0x0C]
        W32(c.esp + 0x11Cu, c.edx);  // 0022C19A mov [esp+0x11C], edx
        c.edx = c.eax + 0x10u;  // 0022C1A1 lea edx, [eax+0x10]
        W32(c.esp + 0x118u, c.ebx);  // 0022C1A4 mov [esp+0x118], ebx
        c.ebx = R32(c.edx);  // 0022C1AB mov ebx, [edx]
        W32(c.esp + 0x50u, c.ebx);  // 0022C1AD mov [esp+0x50], ebx
        c.ebx = R32(c.edx + 0x4u);  // 0022C1B1 mov ebx, [edx+0x04]
        W32(c.esp + 0x54u, c.ebx);  // 0022C1B4 mov [esp+0x54], ebx
        c.ebx = R32(c.edx + 0x8u);  // 0022C1B8 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0022C1BB mov edx, [edx+0x0C]
        W32(c.esp + 0x5Cu, c.edx);  // 0022C1BE mov [esp+0x5C], edx
        c.edx = c.eax + 0x20u;  // 0022C1C2 lea edx, [eax+0x20]
        W32(c.esp + 0x58u, c.ebx);  // 0022C1C5 mov [esp+0x58], ebx
        c.ebx = R32(c.edx);  // 0022C1C9 mov ebx, [edx]
        { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C1CB movaps xmm3, [esp+0x50]
        W32(c.esp + 0xD0u, c.ebx);  // 0022C1D0 mov [esp+0xD0], ebx
        c.ebx = R32(c.edx + 0x4u);  // 0022C1D7 mov ebx, [edx+0x04]
        W32(c.esp + 0xD4u, c.ebx);  // 0022C1DA mov [esp+0xD4], ebx
        c.ebx = R32(c.edx + 0x8u);  // 0022C1E1 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 0022C1E4 mov edx, [edx+0x0C]
        c.eax = c.eax + 0x30u;  // 0022C1E7 add eax, 0x30
        W32(c.esp + 0xDCu, c.edx);  // 0022C1EA mov [esp+0xDC], edx
        c.edx = R32(c.eax);  // 0022C1F1 mov edx, [eax]
        W32(c.esp + 0x70u, c.edx);  // 0022C1F3 mov [esp+0x70], edx
        c.edx = R32(c.eax + 0x4u);  // 0022C1F7 mov edx, [eax+0x04]
        c.xmm[1] = c.xmm[0];  // 0022C1FA movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C1FD shufps xmm1, xmm0, 0xAA
        W32(c.esp + 0xD8u, c.ebx);  // 0022C201 mov [esp+0xD8], ebx
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C208 movaps xmm2, [esp+0xD0]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C210 mulps xmm2, xmm1
        W32(c.esp + 0x74u, c.edx);  // 0022C213 mov [esp+0x74], edx
        c.edx = R32(c.eax + 0x8u);  // 0022C217 mov edx, [eax+0x08]
        c.eax = R32(c.eax + 0xCu);  // 0022C21A mov eax, [eax+0x0C]
        c.xmm[1] = c.xmm[0];  // 0022C21D movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C220 shufps xmm1, xmm0, 0x55
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C224 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 0022C227 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C22A shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C22E movaps xmm0, [esp+0x110]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C236 mulps xmm0, xmm1
        W32(c.esp + 0x78u, c.edx);  // 0022C239 mov [esp+0x78], edx
        W32(c.esp + 0x7Cu, c.eax);  // 0022C23D mov [esp+0x7C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022C241 movaps xmm1, [esp+0x70]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C246 addps xmm1, xmm0
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C249 addps xmm1, xmm3
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C24C addps xmm1, xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x170u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022C24F movaps [esp+0x170], xmm1
        c.edx = R32(c.esp + 0x170u);  // 0022C257 mov edx, [esp+0x170]
        c.eax = R32(c.esp + 0x174u);  // 0022C25E mov eax, [esp+0x174]
        c.ecx = c.esi + c.edi * 1 + 0x60u;  // 0022C265 lea ecx, [esi+edi*1+0x60]
        W32(c.ecx, c.edx);  // 0022C269 mov [ecx], edx
        c.edx = R32(c.esp + 0x178u);  // 0022C26B mov edx, [esp+0x178]
        W32(c.ecx + 0x4u, c.eax);  // 0022C272 mov [ecx+0x04], eax
        c.eax = R32(c.esp + 0x17Cu);  // 0022C275 mov eax, [esp+0x17C]
        goto loc_0022C71E;  // 0022C27C jmp 0x0022C71E
    }
    c.edx = R32(c.ebx + 0x22Cu);  // 0022C281 mov edx, [ebx+0x22C]
    c.edx = R32(c.edx + 0x20u);  // 0022C287 mov edx, [edx+0x20]
    c.edi = c.edx + c.edi * 1 + 0x30u;  // 0022C28A lea edi, [edx+edi*1+0x30]
    c.eax = c.eax << 6u;  // 0022C28E shl eax, 0x06
    c.eax = c.eax + c.edx * 1 + 0x30u;  // 0022C291 lea eax, [eax+edx*1+0x30]
    c.edx = c.ecx;  // 0022C295 mov edx, ecx
    c.esi = R32(c.edx);  // 0022C297 mov esi, [edx]
    W32(c.esp + 0x90u, c.esi);  // 0022C299 mov [esp+0x90], esi
    c.esi = R32(c.edx + 0x4u);  // 0022C2A0 mov esi, [edx+0x04]
    W32(c.esp + 0x94u, c.esi);  // 0022C2A3 mov [esp+0x94], esi
    c.esi = R32(c.edx + 0x8u);  // 0022C2AA mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022C2AD mov edx, [edx+0x0C]
    W32(c.esp + 0x9Cu, c.edx);  // 0022C2B0 mov [esp+0x9C], edx
    c.edx = c.ecx + 0x10u;  // 0022C2B7 lea edx, [ecx+0x10]
    W32(c.esp + 0x98u, c.esi);  // 0022C2BA mov [esp+0x98], esi
    c.esi = R32(c.edx);  // 0022C2C1 mov esi, [edx]
    c.ecx = c.ecx + 0x20u;  // 0022C2C3 add ecx, 0x20
    W32(c.esp + 0x30u, c.esi);  // 0022C2C6 mov [esp+0x30], esi
    c.esi = R32(c.edx + 0x4u);  // 0022C2CA mov esi, [edx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 0022C2CD mov [esp+0x34], esi
    c.esi = R32(c.edx + 0x8u);  // 0022C2D1 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022C2D4 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.edx);  // 0022C2D7 mov [esp+0x3C], edx
    c.edx = R32(c.ecx);  // 0022C2DB mov edx, [ecx]
    W32(c.esp + 0x40u, c.edx);  // 0022C2DD mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 0022C2E1 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0022C2E4 mov [esp+0x44], edx
    c.edx = R32(c.ecx + 0x8u);  // 0022C2E8 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C2EB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0022C2EE mov [esp+0x4C], ecx
    W32(c.esp + 0x48u, c.edx);  // 0022C2F2 mov [esp+0x48], edx
    c.edx = c.eax;  // 0022C2F6 mov edx, eax
    c.ecx = R32(c.edx);  // 0022C2F8 mov ecx, [edx]
    W32(c.esp + 0x1B0u, c.ecx);  // 0022C2FA mov [esp+0x1B0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022C301 mov ecx, [edx+0x04]
    W32(c.esp + 0x1B4u, c.ecx);  // 0022C304 mov [esp+0x1B4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022C30B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022C30E mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C311 movaps xmm0, [esp+0x90]
    W32(c.esp + 0x1B8u, c.ecx);  // 0022C319 mov [esp+0x1B8], ecx
    W32(c.esp + 0x38u, c.esi);  // 0022C320 mov [esp+0x38], esi
    W32(c.esp + 0x1BCu, c.edx);  // 0022C324 mov [esp+0x1BC], edx
    c.edx = c.eax + 0x10u;  // 0022C32B lea edx, [eax+0x10]
    c.ecx = c.edx;  // 0022C32E mov ecx, edx
    c.esi = R32(c.ecx);  // 0022C330 mov esi, [ecx]
    W32(c.esp + 0xB0u, c.esi);  // 0022C332 mov [esp+0xB0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C339 mov esi, [ecx+0x04]
    W32(c.esp + 0xB4u, c.esi);  // 0022C33C mov [esp+0xB4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C343 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C346 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xBCu, c.ecx);  // 0022C349 mov [esp+0xBC], ecx
    W32(c.esp + 0xB8u, c.esi);  // 0022C350 mov [esp+0xB8], esi
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C357 movaps xmm3, [esp+0xB0]
    c.ebx = c.eax + 0x20u;  // 0022C35F lea ebx, [eax+0x20]
    c.ecx = c.ebx;  // 0022C362 mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022C364 mov esi, [ecx]
    W32(c.esp + 0x130u, c.esi);  // 0022C366 mov [esp+0x130], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C36D mov esi, [ecx+0x04]
    W32(c.esp + 0x134u, c.esi);  // 0022C370 mov [esp+0x134], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C377 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C37A mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0022C37D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C380 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x13Cu, c.ecx);  // 0022C384 mov [esp+0x13C], ecx
    W32(c.esp + 0x138u, c.esi);  // 0022C38B mov [esp+0x138], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C392 movaps xmm2, [esp+0x130]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C39A mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C39D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C3A0 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C3A4 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C3A7 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C3AA shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C3AE movaps xmm0, [esp+0x1B0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C3B6 mulps xmm0, xmm1
    c.ecx = c.eax;  // 0022C3B9 mov ecx, eax
    c.esi = R32(c.ecx);  // 0022C3BB mov esi, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C3BD addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C3C0 addps xmm0, xmm2
    W32(c.esp + 0x2Cu, c.edi);  // 0022C3C3 mov [esp+0x2C], edi
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022C3C7 movaps [esp+0xC0], xmm0
    W32(c.esp + 0x190u, c.esi);  // 0022C3CF mov [esp+0x190], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C3D6 mov esi, [ecx+0x04]
    W32(c.esp + 0x194u, c.esi);  // 0022C3D9 mov [esp+0x194], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C3E0 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C3E3 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x19Cu, c.ecx);  // 0022C3E6 mov [esp+0x19C], ecx
    W32(c.esp + 0x198u, c.esi);  // 0022C3ED mov [esp+0x198], esi
    c.ecx = c.edx;  // 0022C3F4 mov ecx, edx
    c.esi = R32(c.ecx);  // 0022C3F6 mov esi, [ecx]
    W32(c.esp + 0xF0u, c.esi);  // 0022C3F8 mov [esp+0xF0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C3FF mov esi, [ecx+0x04]
    W32(c.esp + 0xF4u, c.esi);  // 0022C402 mov [esp+0xF4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C409 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C40C mov ecx, [ecx+0x0C]
    W32(c.esp + 0xFCu, c.ecx);  // 0022C40F mov [esp+0xFC], ecx
    W32(c.esp + 0xF8u, c.esi);  // 0022C416 mov [esp+0xF8], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C41D movaps xmm0, [esp+0x30]
    c.ecx = c.ebx;  // 0022C422 mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022C424 mov esi, [ecx]
    W32(c.esp + 0x150u, c.esi);  // 0022C426 mov [esp+0x150], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C42D mov esi, [ecx+0x04]
    W32(c.esp + 0x154u, c.esi);  // 0022C430 mov [esp+0x154], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C437 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C43A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x15Cu, c.ecx);  // 0022C43D mov [esp+0x15C], ecx
    W32(c.esp + 0x158u, c.esi);  // 0022C444 mov [esp+0x158], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x150u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C44B movaps xmm2, [esp+0x150]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C453 movaps xmm3, [esp+0xF0]
    c.ecx = c.eax;  // 0022C45B mov ecx, eax
    c.esi = R32(c.ecx);  // 0022C45D mov esi, [ecx]
    W32(c.esp + 0xA0u, c.esi);  // 0022C45F mov [esp+0xA0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C466 mov esi, [ecx+0x04]
    W32(c.esp + 0xA4u, c.esi);  // 0022C469 mov [esp+0xA4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C470 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C473 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xACu, c.ecx);  // 0022C476 mov [esp+0xAC], ecx
    W32(c.esp + 0xA8u, c.esi);  // 0022C47D mov [esp+0xA8], esi
    c.ecx = c.edx;  // 0022C484 mov ecx, edx
    c.esi = R32(c.ecx);  // 0022C486 mov esi, [ecx]
    W32(c.esp + 0x80u, c.esi);  // 0022C488 mov [esp+0x80], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C48F mov esi, [ecx+0x04]
    c.xmm[1] = c.xmm[0];  // 0022C492 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C495 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C499 mulps xmm2, xmm1
    W32(c.esp + 0x84u, c.esi);  // 0022C49C mov [esp+0x84], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C4A3 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C4A6 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0022C4A9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C4AC shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C4B0 mulps xmm3, xmm1
    W32(c.esp + 0x8Cu, c.ecx);  // 0022C4B3 mov [esp+0x8C], ecx
    c.xmm[1] = c.xmm[0];  // 0022C4BA movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C4BD shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C4C1 movaps xmm0, [esp+0x190]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C4C9 mulps xmm0, xmm1
    W32(c.esp + 0x88u, c.esi);  // 0022C4CC mov [esp+0x88], esi
    c.ecx = c.ebx;  // 0022C4D3 mov ecx, ebx
    c.esi = R32(c.ecx);  // 0022C4D5 mov esi, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C4D7 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C4DA movaps xmm3, [esp+0x80]
    W32(c.esp + 0x60u, c.esi);  // 0022C4E2 mov [esp+0x60], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C4E6 mov esi, [ecx+0x04]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C4E9 addps xmm0, xmm2
    W32(c.esp + 0x64u, c.esi);  // 0022C4EC mov [esp+0x64], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C4F0 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C4F3 mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022C4F6 movaps [esp+0xE0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C4FE movaps xmm0, [esp+0x40]
    c.xmm[1] = c.xmm[0];  // 0022C503 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C506 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x68u, c.esi);  // 0022C50A mov [esp+0x68], esi
    W32(c.esp + 0x6Cu, c.ecx);  // 0022C50E mov [esp+0x6C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C512 movaps xmm2, [esp+0x60]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C517 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C51A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C51D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C521 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C524 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C527 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C52B movaps xmm0, [esp+0xA0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C533 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C536 addps xmm0, xmm3
    c.ecx = R32(c.esp + 0xC0u);  // 0022C539 mov ecx, [esp+0xC0]
    W32(c.esp + 0x1C0u, c.ecx);  // 0022C540 mov [esp+0x1C0], ecx
    c.ecx = R32(c.esp + 0xC4u);  // 0022C547 mov ecx, [esp+0xC4]
    W32(c.esp + 0x1C4u, c.ecx);  // 0022C54E mov [esp+0x1C4], ecx
    c.ecx = R32(c.esp + 0xC8u);  // 0022C555 mov ecx, [esp+0xC8]
    W32(c.esp + 0x1C8u, c.ecx);  // 0022C55C mov [esp+0x1C8], ecx
    c.ecx = R32(c.esp + 0xCCu);  // 0022C563 mov ecx, [esp+0xCC]
    W32(c.esp + 0x1CCu, c.ecx);  // 0022C56A mov [esp+0x1CC], ecx
    c.ecx = R32(c.esp + 0xE0u);  // 0022C571 mov ecx, [esp+0xE0]
    W32(c.esp + 0x1D0u, c.ecx);  // 0022C578 mov [esp+0x1D0], ecx
    c.ecx = R32(c.esp + 0xE4u);  // 0022C57F mov ecx, [esp+0xE4]
    W32(c.esp + 0x1D4u, c.ecx);  // 0022C586 mov [esp+0x1D4], ecx
    c.ecx = R32(c.esp + 0xE8u);  // 0022C58D mov ecx, [esp+0xE8]
    W32(c.esp + 0x1D8u, c.ecx);  // 0022C594 mov [esp+0x1D8], ecx
    c.ecx = R32(c.esp + 0xECu);  // 0022C59B mov ecx, [esp+0xEC]
    W32(c.esp + 0x1DCu, c.ecx);  // 0022C5A2 mov [esp+0x1DC], ecx
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0022C5A9 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0022C5AC movaps [esp+0x100], xmm0
    c.ecx = R32(c.esp + 0x100u);  // 0022C5B4 mov ecx, [esp+0x100]
    W32(c.esp + 0x1E0u, c.ecx);  // 0022C5BB mov [esp+0x1E0], ecx
    c.ecx = R32(c.esp + 0x104u);  // 0022C5C2 mov ecx, [esp+0x104]
    W32(c.esp + 0x1E4u, c.ecx);  // 0022C5C9 mov [esp+0x1E4], ecx
    c.ecx = R32(c.esp + 0x108u);  // 0022C5D0 mov ecx, [esp+0x108]
    W32(c.esp + 0x1E8u, c.ecx);  // 0022C5D7 mov [esp+0x1E8], ecx
    c.ecx = R32(c.esp + 0x10Cu);  // 0022C5DE mov ecx, [esp+0x10C]
    W32(c.esp + 0x1ECu, c.ecx);  // 0022C5E5 mov [esp+0x1EC], ecx
    c.ecx = 0xCu;  // 0022C5EC mov ecx, 0x0C
    c.esi = c.esp + 0x1C0u;  // 0022C5F1 lea esi, [esp+0x1C0]
    x86_rep_movs(c, kernel::g_base, 4);  // 0022C5F8 rep movsd
    c.ecx = c.eax;  // 0022C5FA mov ecx, eax
    c.esi = R32(c.ecx);  // 0022C5FC mov esi, [ecx]
    W32(c.esp + 0x160u, c.esi);  // 0022C5FE mov [esp+0x160], esi
    c.esi = R32(c.ecx + 0x4u);  // 0022C605 mov esi, [ecx+0x04]
    W32(c.esp + 0x164u, c.esi);  // 0022C608 mov [esp+0x164], esi
    c.esi = R32(c.ecx + 0x8u);  // 0022C60F mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0022C612 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x16Cu, c.ecx);  // 0022C615 mov [esp+0x16C], ecx
    c.ecx = R32(c.edx);  // 0022C61C mov ecx, [edx]
    W32(c.esp + 0x140u, c.ecx);  // 0022C61E mov [esp+0x140], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0022C625 mov ecx, [edx+0x04]
    W32(c.esp + 0x144u, c.ecx);  // 0022C628 mov [esp+0x144], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0022C62F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0022C632 mov edx, [edx+0x0C]
    W32(c.esp + 0x148u, c.ecx);  // 0022C635 mov [esp+0x148], ecx
    c.ecx = R32(c.ebx);  // 0022C63C mov ecx, [ebx]
    W32(c.esp + 0x14Cu, c.edx);  // 0022C63E mov [esp+0x14C], edx
    c.edx = R32(c.ebx + 0x4u);  // 0022C645 mov edx, [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0022C648 movaps xmm3, [esp+0x140]
    W32(c.esp + 0x120u, c.ecx);  // 0022C650 mov [esp+0x120], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 0022C657 mov ecx, [ebx+0x08]
    W32(c.esp + 0x124u, c.edx);  // 0022C65A mov [esp+0x124], edx
    c.edx = R32(c.ebx + 0xCu);  // 0022C661 mov edx, [ebx+0x0C]
    c.eax = c.eax + 0x30u;  // 0022C664 add eax, 0x30
    W32(c.esp + 0x128u, c.ecx);  // 0022C667 mov [esp+0x128], ecx
    c.ecx = R32(c.eax);  // 0022C66E mov ecx, [eax]
    W32(c.esp + 0x12Cu, c.edx);  // 0022C670 mov [esp+0x12C], edx
    c.edx = R32(c.eax + 0x4u);  // 0022C677 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0022C67A movaps xmm2, [esp+0x120]
    W32(c.esp + 0x180u, c.ecx);  // 0022C682 mov [esp+0x180], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0022C689 mov ecx, [eax+0x08]
    W32(c.esp + 0x184u, c.edx);  // 0022C68C mov [esp+0x184], edx
    c.edx = R32(c.eax + 0xCu);  // 0022C693 mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x28u);  // 0022C696 mov eax, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C69A movaps xmm0, [eax+0x30]
    c.xmm[1] = c.xmm[0];  // 0022C69E movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0022C6A1 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0022C6A5 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C6A8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0022C6AB shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0022C6AF mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0022C6B2 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0022C6B5 shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x168u, c.esi);  // 0022C6B9 mov [esp+0x168], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x160u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0022C6C0 movaps xmm0, [esp+0x160]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0022C6C8 mulps xmm0, xmm1
    W32(c.esp + 0x188u, c.ecx);  // 0022C6CB mov [esp+0x188], ecx
    W32(c.esp + 0x18Cu, c.edx);  // 0022C6D2 mov [esp+0x18C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x180u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0022C6D9 movaps xmm1, [esp+0x180]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C6E1 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C6E4 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0022C6E7 addps xmm1, xmm2
    c.ecx = R32(c.esp + 0x2Cu);  // 0022C6EA mov ecx, [esp+0x2C]
    c.edi = R32(c.esp + 0x24u);  // 0022C6EE mov edi, [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0022C6F2 movaps [esp+0x1A0], xmm1
    c.edx = R32(c.esp + 0x1A0u);  // 0022C6FA mov edx, [esp+0x1A0]
    c.eax = R32(c.esp + 0x1A4u);  // 0022C701 mov eax, [esp+0x1A4]
    c.ecx = c.ecx + 0x30u;  // 0022C708 add ecx, 0x30
    W32(c.ecx, c.edx);  // 0022C70B mov [ecx], edx
    c.edx = R32(c.esp + 0x1A8u);  // 0022C70D mov edx, [esp+0x1A8]
    W32(c.ecx + 0x4u, c.eax);  // 0022C714 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1ACu);  // 0022C717 mov eax, [esp+0x1AC]
loc_0022C71E:
    W32(c.ecx + 0x8u, c.edx);  // 0022C71E mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0022C721 mov [ecx+0x0C], eax
loc_0022C724:
    c.eax = R32(c.esp + 0x20u);  // 0022C724 mov eax, [esp+0x20]
    c.esi = R32(c.esp + 0x18u);  // 0022C728 mov esi, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0022C72C mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 0022C730 inc eax
    c.esi = c.esi + 0x60u;  // 0022C731 add esi, 0x60
    c.edi = c.edi + 0x40u;  // 0022C734 add edi, 0x40
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 0022C739 mov [esp+0x20], eax
    W32(c.esp + 0x18u, c.esi);  // 0022C73D mov [esp+0x18], esi
    W32(c.esp + 0x24u, c.edi);  // 0022C741 mov [esp+0x24], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0022C13B;  // 0022C745 jl 0x0022C13B
loc_0022C74B:
    c.edi = Pop(c);  // 0022C74B pop edi
    c.esi = Pop(c);  // 0022C74C pop esi
    c.ebx = Pop(c);  // 0022C74D pop ebx
    c.esp = c.ebp;  // 0022C74E mov esp, ebp
    c.ebp = Pop(c);  // 0022C750 pop ebp
    return Ret(c, 0x4);  // 0022C751 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00233C40) { decomp::VehiclePhys_Init(ctx); }
DECOMP_FUNC(0022D7D0) { decomp::Ragdoll_GatherCollisionGeometry(ctx); }
DECOMP_FUNC(00226950) { decomp::PhysBoxShape_DebugDraw(ctx); }
DECOMP_FUNC(0022C0F0) { decomp::Ragdoll_UpdateBoneMatrices(ctx); }
