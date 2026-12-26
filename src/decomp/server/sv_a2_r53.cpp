// server / sv, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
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

// SV_PointTraceToEntity (002E79C0): (a trace, an entity) a line trace clipped to one entity: its bounds first, then its model's bones or its brush model; the trace's fraction, plane, surface and entity number filled in when it hits nearer
void SV_PointTraceToEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002E79C0 push ebp
    c.ebp = c.esp;  // 002E79C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E79C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xF4u;  // 002E79C6 sub esp, 0xF4
    Push(c, c.ebx);  // 002E79CC push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002E79CD mov ebx, [ebp+0x08]
    c.edx = R32(c.ebx + 0x68u);  // 002E79D0 mov edx, [ebx+0x68]
    Push(c, c.esi);  // 002E79D3 push esi
    c.esi = c.eax;  // 002E79D4 mov esi, eax
    c.eax = R32(c.esi + 0x64u);  // 002E79D6 mov eax, [esi+0x64]
    c.esi = c.esi + 0xFFFFFF30u;  // 002E79D9 add esi, 0xFFFFFF30
    Push(c, c.edi);  // 002E79DF push edi
    c.edi = 0u;  // 002E79E0 xor edi, edi
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0xF0u, c.edi);  // 002E79E4 mov [esp+0xF0], edi
    W32(c.esp + 0xF4u, c.edi);  // 002E79EB mov [esp+0xF4], edi
    W32(c.esp + 0xB4u, c.edi);  // 002E79F2 mov [esp+0xB4], edi
    W32(c.esp + 0x4Cu, c.esi);  // 002E79F9 mov [esp+0x4C], esi
    if ((ua & ub) == 0) goto loc_002E80A4;  // 002E79FD jz 0x002E80A4
    c.eax = R32(c.ebx + 0x60u);  // 002E7A03 mov eax, [ebx+0x60]
    if (c.eax == c.edi) goto loc_002E7A33;  // 002E7A08 jz 0x002E7A33
    if (R32(c.esi + 0x224u) == c.eax) goto loc_002E80A4;  // 002E7A10 jz 0x002E80A4
    c.ecx = R32(c.esi + 0x1A0u);  // 002E7A16 mov ecx, [esi+0x1A0]
    if (c.ecx == c.eax) goto loc_002E80A4;  // 002E7A1E jz 0x002E80A4
    c.eax = R32(c.ebx + 0x64u);  // 002E7A24 mov eax, [ebx+0x64]
    if (c.ecx != c.eax) goto loc_002E7A33;  // 002E7A29 jnz 0x002E7A33
    if (c.eax != c.edi) goto loc_002E80A4;  // 002E7A2D jnz 0x002E80A4
loc_002E7A33:
    ua = R32(c.ebx + 0x6Cu); ub = c.edi;
    c.ecx = R32(c.esi + 0x22Cu);  // 002E7A36 mov ecx, [esi+0x22C]
    W32(c.esp + 0x2Cu, c.ecx);  // 002E7A3C mov [esp+0x2C], ecx
    if (ua == ub) goto loc_002E7F32;  // 002E7A40 jz 0x002E7F32
    if (c.ecx == c.edi) goto loc_002E7F32;  // 002E7A48 jz 0x002E7F32
    c.eax = R32(c.esi + 0xD4u);  // 002E7A4E mov eax, [esi+0xD4]
    if (((c.eax & 0xFF) & 0x18u) == 0) goto loc_002E7F32;  // 002E7A56 jz 0x002E7F32
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 002E7A5E jz 0x002E7ABC
        c.edi = c.edx;  // 002E7A60 mov edi, edx
        CallAt(c, 0x0023A560, 0x002E7A67);  // 002E7A62 call 0x0023A560
        if (c.eax == 0) goto loc_002E80A4;  // 002E7A69 jz 0x002E80A4
        LoadSS(c, 0, R32(c.esi + 0x140u));  // 002E7A6F movss xmm0, dword ptr [esi+0x140]
        c.eax = R32(c.esp + 0x2Cu);  // 002E7A77 mov eax, [esp+0x2C]
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002E7A7B movss [esp+0x74], xmm0
        LoadSS(c, 0, R32(c.esi + 0x144u));  // 002E7A81 movss xmm0, dword ptr [esi+0x144]
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002E7A89 movss [esp+0x78], xmm0
        LoadSS(c, 0, R32(c.esi + 0x148u));  // 002E7A8F movss xmm0, dword ptr [esi+0x148]
        Push(c, c.eax);  // 002E7A97 push eax
        c.ecx = c.esp + 0x84u;  // 002E7A98 lea ecx, [esp+0x84]
        c.edx = c.esp + 0x94u;  // 002E7A9F lea edx, [esp+0x94]
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 002E7AA6 movss [esp+0x80], xmm0
        CallAt(c, 0x0023BE90, 0x002E7AB4);  // 002E7AAF call 0x0023BE90
        c.esp = c.esp + 0x4u;  // 002E7AB4 add esp, 0x04
        goto loc_002E7B92;  // 002E7AB7 jmp 0x002E7B92
    }
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 002E7ABC movss xmm0, dword ptr [esi+0x140]
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 002E7AC4 movss xmm1, dword ptr [esi+0x144]
    LoadSS(c, 3, R32(0x960110u));  // 002E7ACC movss xmm3, dword ptr [0x00960110]
    LoadSS(c, 2, R32(c.esi + 0x148u));  // 002E7AD4 movss xmm2, dword ptr [esi+0x148]
    LoadSS(c, 4, R32(c.ebx + 0x40u));  // 002E7ADC movss xmm4, dword ptr [ebx+0x40]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002E7AE1 addss xmm3, xmm0
    W32(c.esp + 0x90u, c.xmm[3].u[0]);  // 002E7AE5 movss [esp+0x90], xmm3
    LoadSS(c, 3, R32(0x960114u));  // 002E7AEE movss xmm3, dword ptr [0x00960114]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002E7AF6 addss xmm3, xmm1
    W32(c.esp + 0x94u, c.xmm[3].u[0]);  // 002E7AFA movss [esp+0x94], xmm3
    LoadSS(c, 3, R32(0x960118u));  // 002E7B03 movss xmm3, dword ptr [0x00960118]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E7B0B addss xmm3, xmm2
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 002E7B0F movss [esp+0x74], xmm0
    W32(c.esp + 0x98u, c.xmm[3].u[0]);  // 002E7B15 movss [esp+0x98], xmm3
    LoadSS(c, 3, R32(0x95FF70u));  // 002E7B1E movss xmm3, dword ptr [0x0095FF70]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002E7B26 addss xmm3, xmm0
    LoadSS(c, 0, R32(0x95FF74u));  // 002E7B2A movss xmm0, dword ptr [0x0095FF74]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E7B32 addss xmm0, xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002E7B36 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x95FF78u));  // 002E7B3F movss xmm0, dword ptr [0x0095FF78]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E7B47 addss xmm0, xmm2
    c.esi = c.ebx + 0x10u;  // 002E7B4B lea esi, [ebx+0x10]
    Push(c, c.ebx);  // 002E7B4E push ebx
    c.edi = c.esp + 0x84u;  // 002E7B4F lea edi, [esp+0x84]
    c.eax = c.esp + 0x94u;  // 002E7B56 lea eax, [esp+0x94]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 002E7B5D movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002E7B63 movss [esp+0x80], xmm2
    W32(c.esp + 0x84u, c.xmm[3].u[0]);  // 002E7B6C movss [esp+0x84], xmm3
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002E7B75 movss [esp+0x8C], xmm0
    CallAt(c, 0x002C0F60, 0x002E7B83);  // 002E7B7E call 0x002C0F60
    c.esp = c.esp + 0x4u;  // 002E7B83 add esp, 0x04
    if (c.eax != 0) goto loc_002E80A4;  // 002E7B88 jnz 0x002E80A4
    c.esi = R32(c.esp + 0x4Cu);  // 002E7B8E mov esi, [esp+0x4C]
loc_002E7B92:
    c.eax = R32(c.esi + 0x224u);  // 002E7B92 mov eax, [esi+0x224]
    c.edx = R32(0x95F50Cu);  // 002E7B98 mov edx, [0x0095F50C]
    Push(c, c.eax);  // 002E7B9E push eax
    Push(c, 0x12u);  // 002E7B9F push 0x12
    CallAt(c, 0x002A84E0, 0x002E7BA6);  // 002E7BA1 call 0x002A84E0
    c.ecx = c.esp + 0x58u;  // 002E7BA6 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 002E7BAA push ecx
    c.eax = c.esi + 0x150u;  // 002E7BAB lea eax, [esi+0x150]
    CallAt(c, 0x002A4610, 0x002E7BB6);  // 002E7BB1 call 0x002A4610
    LoadSS(c, 4, R32(c.esp + 0x84u));  // 002E7BB6 movss xmm4, dword ptr [esp+0x84]
    LoadSS(c, 2, R32(c.ebx + 0x8u));  // 002E7BBF movss xmm2, dword ptr [ebx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x88u);  // 002E7BC4 subss xmm2, [esp+0x88]
    LoadSS(c, 3, R32(c.esp + 0x80u));  // 002E7BCD movss xmm3, dword ptr [esp+0x80]
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 002E7BD6 movss xmm1, dword ptr [ebx+0x04]
    LoadSS(c, 5, R32(c.esp + 0x60u));  // 002E7BDB movss xmm5, dword ptr [esp+0x60]
    LoadSS(c, 0, R32(c.ebx));  // 002E7BE1 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002E7BE5 subss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002E7BE9 subss xmm1, xmm4
    c.xmm[6] = c.xmm[2];  // 002E7BED movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x64u));  // 002E7BF0 mulss xmm6, [esp+0x64]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 002E7BF6 mulss xmm5, xmm1
    c.xmm[7] = c.xmm[0];  // 002E7BFA movaps xmm7, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002E7BFD addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x5Cu));  // 002E7C01 movss xmm5, dword ptr [esp+0x5C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002E7C07 mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002E7C0B addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x6Cu));  // 002E7C0F movss xmm7, dword ptr [esp+0x6C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002E7C15 mulss xmm7, xmm1
    W32(c.esp + 0x3Cu, c.xmm[6].u[0]);  // 002E7C19 movss [esp+0x3C], xmm6
    LoadSS(c, 6, R32(c.esp + 0x70u));  // 002E7C1F movss xmm6, dword ptr [esp+0x70]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002E7C25 mulss xmm6, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002E7C29 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x68u));  // 002E7C2D movss xmm7, dword ptr [esp+0x68]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002E7C33 mulss xmm7, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002E7C37 addss xmm6, xmm7
    W32(c.esp + 0x40u, c.xmm[6].u[0]);  // 002E7C3B movss [esp+0x40], xmm6
    LoadSS(c, 6, R32(c.esp + 0x7Cu));  // 002E7C41 movss xmm6, dword ptr [esp+0x7C]
    c.xmm[7] = c.xmm[6];  // 002E7C47 movaps xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 002E7C4A mulss xmm7, xmm2
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 002E7C4E movss xmm2, dword ptr [esp+0x78]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002E7C54 mulss xmm2, xmm1
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 002E7C58 addss xmm7, xmm2
    LoadSS(c, 2, R32(c.ebx + 0x14u));  // 002E7C5C movss xmm2, dword ptr [ebx+0x14]
    W32(c.esp + 0x18u, c.xmm[7].u[0]);  // 002E7C61 movss [esp+0x18], xmm7
    LoadSS(c, 7, R32(c.esp + 0x74u));  // 002E7C67 movss xmm7, dword ptr [esp+0x74]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002E7C6D subss xmm2, xmm4
    c.xmm[1] = c.xmm[7];  // 002E7C71 movaps xmm1, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E7C74 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E7C78 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E7C7E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ebx + 0x10u));  // 002E7C82 movss xmm1, dword ptr [ebx+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002E7C87 subss xmm1, xmm3
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002E7C8B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 002E7C91 movss xmm0, dword ptr [ebx+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x88u);  // 002E7C96 subss xmm0, [esp+0x88]
    c.xmm[3] = c.xmm[0];  // 002E7C9F movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x64u));  // 002E7CA2 mulss xmm3, [esp+0x64]
    c.xmm[4] = c.xmm[2];  // 002E7CA8 movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x60u));  // 002E7CAB mulss xmm4, [esp+0x60]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E7CB1 addss xmm3, xmm4
    c.xmm[4] = c.xmm[1];  // 002E7CB5 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002E7CB8 mulss xmm4, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E7CBC addss xmm3, xmm4
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002E7CC0 movss [esp+0x1C], xmm3
    c.xmm[3] = c.xmm[0];  // 002E7CC6 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x70u));  // 002E7CC9 mulss xmm3, [esp+0x70]
    c.xmm[4] = c.xmm[2];  // 002E7CCF movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x6Cu));  // 002E7CD2 mulss xmm4, [esp+0x6C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x78u));  // 002E7CD8 mulss xmm2, [esp+0x78]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E7CDE addss xmm3, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002E7CE2 mulss xmm0, xmm6
    c.xmm[4] = c.xmm[1];  // 002E7CE6 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x68u));  // 002E7CE9 mulss xmm4, [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E7CEF addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 002E7CF3 mulss xmm1, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E7CF7 addss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E7CFB addss xmm3, xmm4
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E7CFF movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 002E7D05 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 002E7D08 add esp, 0x0C
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002E7D0B movss [esp+0x14], xmm3
    LoadSS(c, 1, R32(c.ebx + 0x70u));  // 002E7D11 movss xmm1, dword ptr [ebx+0x70]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E7D19 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 002E7D1F jbe 0x002E7D59
        x87_push(c, double(F(c.esp + 0x38u)));  // 002E7D21 fld [esp+0x38]
        { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E7D25 fmul [esp+0x38]
        x87_push(c, double(F(c.esp + 0x34u)));  // 002E7D29 fld [esp+0x34]
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E7D2D fmul [esp+0x34]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002E7D31 faddp st1, st0
        x87_push(c, double(F(c.esp + 0x30u)));  // 002E7D33 fld [esp+0x30]
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E7D37 fmul [esp+0x30]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002E7D3B faddp st1, st0
        FstpF(c, c.esp + 0xCu);  // 002E7D3D fstp [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 002E7D41 fld [esp+0x0C]
        CallAt(c, 0x0033ACF4, 0x002E7D4A);  // 002E7D45 call 0x0033ACF4
        FstpF(c, c.esp + 0xCu);  // 002E7D4A fstp [esp+0x0C]
        x87_push(c, double(F(c.esp + 0xCu)));  // 002E7D4E fld [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.ebx + 0x70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E7D52 fmul [ebx+0x70]
        FstpF(c, c.esp + 0xCu);  // 002E7D55 fstp [esp+0x0C]
    }
    ua = uint32_t(R8(c.esi + 0xD4u)); ub = 0x10u;
    LoadSS(c, 0, R32(c.ebx + 0x40u));  // 002E7D60 movss xmm0, dword ptr [ebx+0x40]
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 002E7D65 movss [esp+0xA0], xmm0
    if ((ua & ub) != 0) {  // 002E7D6E jz 0x002E7DC1
        c.edx = c.esp + 0x30u;  // 002E7D70 lea edx, [esp+0x30]
        Push(c, c.edx);  // 002E7D74 push edx
        c.edi = c.esp + 0x84u;  // 002E7D75 lea edi, [esp+0x84]
        c.eax = c.esp + 0x94u;  // 002E7D7C lea eax, [esp+0x94]
        c.esi = c.esp + 0x14u;  // 002E7D83 lea esi, [esp+0x14]
        c.xmm[4] = c.xmm[0];  // 002E7D87 movaps xmm4, xmm0
        CallAt(c, 0x002C0F60, 0x002E7D8F);  // 002E7D8A call 0x002C0F60
        c.esp = c.esp + 0x4u;  // 002E7D8F add esp, 0x04
        if (c.eax != 0) goto loc_002E80A4;  // 002E7D94 jnz 0x002E80A4
        c.ecx = R32(c.ebx + 0x68u);  // 002E7D9A mov ecx, [ebx+0x68]
        c.eax = c.esp + 0xA0u;  // 002E7D9D lea eax, [esp+0xA0]
        Push(c, c.eax);  // 002E7DA4 push eax
        Push(c, c.ecx);  // 002E7DA5 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 002E7DA6 mov ecx, [esp+0x34]
        c.edx = c.esi;  // 002E7DAA mov edx, esi
        Push(c, c.edx);  // 002E7DAC push edx
        c.eax = c.esp + 0x3Cu;  // 002E7DAD lea eax, [esp+0x3C]
        Push(c, c.eax);  // 002E7DB1 push eax
        Push(c, c.ecx);  // 002E7DB2 push ecx
        CallAt(c, 0x0023DA30, 0x002E7DB8);  // 002E7DB3 call 0x0023DA30
        c.esi = R32(c.esp + 0x60u);  // 002E7DB8 mov esi, [esp+0x60]
        c.esp = c.esp + 0x14u;  // 002E7DBC add esp, 0x14
        goto loc_002E7DE9;  // 002E7DBF jmp 0x002E7DE9
    }
    c.edx = R32(c.esp + 0xCu);  // 002E7DC1 mov edx, [esp+0x0C]
    c.ecx = R32(c.ebx + 0x74u);  // 002E7DC5 mov ecx, [ebx+0x74]
    Push(c, c.edx);  // 002E7DC8 push edx
    c.eax = c.esp + 0xA4u;  // 002E7DC9 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 002E7DD0 push eax
    Push(c, c.ecx);  // 002E7DD1 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 002E7DD2 mov ecx, [esp+0x38]
    c.edx = c.esp + 0x1Cu;  // 002E7DD6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002E7DDA push edx
    c.eax = c.esp + 0x40u;  // 002E7DDB lea eax, [esp+0x40]
    Push(c, c.eax);  // 002E7DDF push eax
    Push(c, c.ecx);  // 002E7DE0 push ecx
    CallAt(c, 0x0023A590, 0x002E7DE6);  // 002E7DE1 call 0x0023A590
    c.esp = c.esp + 0x18u;  // 002E7DE6 add esp, 0x18
loc_002E7DE9:
    LoadSS(c, 5, R32(c.esp + 0xA0u));  // 002E7DE9 movss xmm5, dword ptr [esp+0xA0]
    if (c.xmm[5].f[0] >= F(c.ebx + 0x40u)) {  // 002E7DF6 jb 0x002E7E16
        c.eax = R32(c.esp + 0xBCu);  // 002E7DF8 mov eax, [esp+0xBC]
        SetLow8(c.edx, uint32_t(R8(c.ebx + 0x5Cu)));  // 002E7DFF mov dl, byte ptr [ebx+0x5C]
        SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x5Du)));  // 002E7E02 mov cl, byte ptr [ebx+0x5D]
        SetLow8(c.edx, (c.edx & 0xFF) | ((c.eax >> 8) & 0xFF));  // 002E7E05 or dl, ah
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 002E7E07 or cl, al
        W8(c.ebx + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 002E7E09 mov byte ptr [ebx+0x5C], dl
        W8(c.ebx + 0x5Du, uint8_t((c.ecx & 0xFF)));  // 002E7E0C mov byte ptr [ebx+0x5D], cl
        c.edi = Pop(c);  // 002E7E0F pop edi
        c.esi = Pop(c);  // 002E7E10 pop esi
        c.ebx = Pop(c);  // 002E7E11 pop ebx
        c.esp = c.ebp;  // 002E7E12 mov esp, ebp
        c.ebp = Pop(c);  // 002E7E14 pop ebp
        return Ret(c);  // 002E7E15 ret
    }
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002E7E16 movss xmm0, dword ptr [esp+0xB0]
    LoadSS(c, 4, R32(c.esp + 0xA8u));  // 002E7E1F movss xmm4, dword ptr [esp+0xA8]
    c.edx = R32(c.esp + 0xA4u);  // 002E7E28 mov edx, [esp+0xA4]
    LoadSS(c, 3, R32(c.esp + 0xACu));  // 002E7E2F movss xmm3, dword ptr [esp+0xAC]
    c.ecx = R32(c.esp + 0xB4u);  // 002E7E38 mov ecx, [esp+0xB4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBCu)));  // 002E7E3F mov al, byte ptr [esp+0xBC]
    c.xmm[2] = c.xmm[0];  // 002E7E46 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 002E7E49 mulss xmm2, [esp+0x68]
    c.xmm[1] = c.xmm[4];  // 002E7E4F movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x50u));  // 002E7E52 mulss xmm1, [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E7E58 addss xmm1, xmm2
    W32(c.esp + 0xE4u, c.edx);  // 002E7E5C mov [esp+0xE4], edx
    c.edx = R32(c.esp + 0xB8u);  // 002E7E63 mov edx, [esp+0xB8]
    W32(c.esp + 0xF4u, c.ecx);  // 002E7E6A mov [esp+0xF4], ecx
    c.xmm[2] = c.xmm[3];  // 002E7E71 movaps xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x5Cu));  // 002E7E74 mulss xmm2, [esp+0x5C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002E7E7A addss xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 002E7E7E movaps xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 002E7E81 mulss xmm0, [esp+0x70]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 002E7E87 mulss xmm2, [esp+0x6C]
    c.xmm[6] = c.xmm[3];  // 002E7E8D movaps xmm6, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x64u));  // 002E7E90 mulss xmm3, [esp+0x64]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x60u));  // 002E7E96 mulss xmm6, [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E7E9C addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x58u));  // 002E7EA0 movss xmm3, dword ptr [esp+0x58]
    W32(c.esp + 0xF8u, c.edx);  // 002E7EA6 mov [esp+0xF8], edx
    c.ecx = c.ebx;  // 002E7EAD mov ecx, ebx
    c.edx = R32(c.ecx);  // 002E7EAF mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 002E7EB1 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 002E7EB5 mov edx, [ecx+0x04]
    W32(c.esp + 0xD0u, c.xmm[1].u[0]);  // 002E7EB8 movss [esp+0xD0], xmm1
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E7EC1 movaps xmm1, [ebx+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E7EC5 mulss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E7EC9 addss xmm0, xmm3
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 002E7ECD movss [esp+0xD8], xmm0
    { uint32_t ea = (uint32_t)(c.ebx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002E7ED6 movaps xmm0, [ebx]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 002E7ED9 subps xmm1, xmm0
    W32(c.esp + 0x14u, c.edx);  // 002E7EDC mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 002E7EE0 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002E7EE3 mov ecx, [ecx+0x0C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002E7EE6 addss xmm2, xmm6
    LoadSS(c, 6, R32(c.esp + 0x54u));  // 002E7EEA movss xmm6, dword ptr [esp+0x54]
    c.xmm[0].u[0] = c.xmm[5].u[0];  // 002E7EF0 movss xmm0, xmm5
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002E7EF4 shufps xmm0, xmm0, 0x00
    MulPS(c.xmm[0], c.xmm[1]);  // 002E7EF8 mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.edx);  // 002E7EFB mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002E7EFF mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E7F03 movaps xmm1, [esp+0x10]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 002E7F08 mulss xmm6, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002E7F0C addss xmm2, xmm6
    AddPS(c.xmm[1], c.xmm[0]);  // 002E7F10 addps xmm1, xmm0
    W32(c.esp + 0xE0u, c.xmm[5].u[0]);  // 002E7F13 movss [esp+0xE0], xmm5
    W32(c.esp + 0xD4u, c.xmm[2].u[0]);  // 002E7F1C movss [esp+0xD4], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E7F25 movaps [esp+0xC0], xmm1
    goto loc_002E8058;  // 002E7F2D jmp 0x002E8058
loc_002E7F32:
    c.ecx = c.esi;  // 002E7F32 mov ecx, esi
    CallAt(c, 0x002CF830, 0x002E7F39);  // 002E7F34 call 0x002CF830
    c.ecx = R32(0x82E29Cu);  // 002E7F39 mov ecx, [0x0082E29C]
    c.edx = R32(0x82E298u);  // 002E7F3F mov edx, [0x0082E298]
    W32(c.esp + 0xCu, c.eax);  // 002E7F45 mov [esp+0x0C], eax
    if (R32(c.esi + 0xDCu) != c.edi) {  // 002E7F4F jz 0x002E7F59
        c.eax = c.esi + 0x150u;  // 002E7F51 lea eax, [esi+0x150]
        goto loc_002E7F77;  // 002E7F57 jmp 0x002E7F77
    }
    c.eax = R32(0x82E290u);  // 002E7F59 mov eax, [0x0082E290]
    W32(c.esp + 0x10u, c.eax);  // 002E7F5E mov [esp+0x10], eax
    c.eax = R32(0x82E294u);  // 002E7F62 mov eax, [0x0082E294]
    W32(c.esp + 0x14u, c.eax);  // 002E7F67 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.edx);  // 002E7F6B mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 002E7F6F mov [esp+0x1C], ecx
    c.eax = c.esp + 0x10u;  // 002E7F73 lea eax, [esp+0x10]
loc_002E7F77:
    c.edi = R32(c.eax);  // 002E7F77 mov edi, [eax]
    LoadSS(c, 0, R32(c.ebx + 0x40u));  // 002E7F79 movss xmm0, dword ptr [ebx+0x40]
    W32(c.esp + 0x90u, c.edi);  // 002E7F7E mov [esp+0x90], edi
    c.edi = R32(c.eax + 0x4u);  // 002E7F85 mov edi, [eax+0x04]
    W32(c.esp + 0x94u, c.edi);  // 002E7F88 mov [esp+0x94], edi
    c.edi = R32(c.eax + 0x8u);  // 002E7F8F mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002E7F92 mov eax, [eax+0x0C]
    Push(c, 0x0u);  // 002E7F95 push 0x00
    W32(c.esp + 0x90u, c.ecx);  // 002E7F97 mov [esp+0x90], ecx
    W32(c.esp + 0x20u, c.ecx);  // 002E7F9E mov [esp+0x20], ecx
    W32(c.esp + 0x8Cu, c.edx);  // 002E7FA2 mov [esp+0x8C], edx
    W32(c.esp + 0x1Cu, c.edx);  // 002E7FA9 mov [esp+0x1C], edx
    c.edx = R32(c.ebx + 0x68u);  // 002E7FAD mov edx, [ebx+0x68]
    c.ecx = c.esp + 0x94u;  // 002E7FB0 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 002E7FB7 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 002E7FB8 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 002E7FBC push edx
    Push(c, c.ecx);  // 002E7FBD push ecx
    c.edx = c.esp + 0x20u;  // 002E7FBE lea edx, [esp+0x20]
    Push(c, c.edx);  // 002E7FC2 push edx
    c.ecx = c.ebx + 0x10u;  // 002E7FC3 lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 002E7FC6 push ecx
    W32(c.esp + 0xB4u, c.eax);  // 002E7FC7 mov [esp+0xB4], eax
    c.eax = R32(0x82E294u);  // 002E7FCE mov eax, [0x0082E294]
    W32(c.esp + 0xB0u, c.edi);  // 002E7FD3 mov [esp+0xB0], edi
    c.edi = R32(0x82E290u);  // 002E7FDA mov edi, [0x0082E290]
    c.edx = c.esp + 0xD8u;  // 002E7FE0 lea edx, [esp+0xD8]
    W32(c.esp + 0x9Cu, c.eax);  // 002E7FE7 mov [esp+0x9C], eax
    W32(c.esp + 0x2Cu, c.eax);  // 002E7FEE mov [esp+0x2C], eax
    Push(c, c.ebx);  // 002E7FF2 push ebx
    c.eax = c.esi + 0x140u;  // 002E7FF3 lea eax, [esi+0x140]
    Push(c, c.edx);  // 002E7FF9 push edx
    c.ecx = c.esp + 0xA0u;  // 002E7FFA lea ecx, [esp+0xA0]
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 002E8001 movss [esp+0x100], xmm0
    W32(c.esp + 0xA0u, c.edi);  // 002E800A mov [esp+0xA0], edi
    W32(c.esp + 0x30u, c.edi);  // 002E8011 mov [esp+0x30], edi
    CallAt(c, 0x002E70C0, 0x002E801A);  // 002E8015 call 0x002E70C0
    LoadSS(c, 0, R32(c.esp + 0x100u));  // 002E801A movss xmm0, dword ptr [esp+0x100]
    c.esp = c.esp + 0x20u;  // 002E8023 add esp, 0x20
    if (c.xmm[0].f[0] >= F(c.ebx + 0x40u)) {  // 002E802A jb 0x002E8051
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xFCu)));  // 002E802C mov al, byte ptr [esp+0xFC]
        SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x5Cu)));  // 002E8033 mov cl, byte ptr [ebx+0x5C]
        SetLow8(c.ecx, (c.ecx & 0xFF) | (c.eax & 0xFF));  // 002E8036 or cl, al
        SetLow8(c.eax, uint32_t(R8(c.ebx + 0x5Du)));  // 002E8038 mov al, byte ptr [ebx+0x5D]
        W8(c.ebx + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 002E803B mov byte ptr [ebx+0x5C], cl
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFDu)));  // 002E803E mov cl, byte ptr [esp+0xFD]
        SetLow8(c.eax, (c.eax & 0xFF) | (c.ecx & 0xFF));  // 002E8045 or al, cl
        W8(c.ebx + 0x5Du, uint8_t((c.eax & 0xFF)));  // 002E8047 mov byte ptr [ebx+0x5D], al
        c.edi = Pop(c);  // 002E804A pop edi
        c.esi = Pop(c);  // 002E804B pop esi
        c.ebx = Pop(c);  // 002E804C pop ebx
        c.esp = c.ebp;  // 002E804D mov esp, ebp
        c.ebp = Pop(c);  // 002E804F pop ebp
        return Ret(c);  // 002E8050 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFDu)));  // 002E8051 mov al, byte ptr [esp+0xFD]
loc_002E8058:
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0x5Du)));  // 002E8058 mov cl, byte ptr [ebx+0x5D]
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x5Cu)));  // 002E805B mov dl, byte ptr [ebx+0x5C]
    SetLow8(c.eax, (c.eax & 0xFF) | (c.ecx & 0xFF));  // 002E805E or al, cl
    c.ecx = R32(c.esi + 0x134u);  // 002E8060 mov ecx, [esi+0x134]
    W8(c.esp + 0xFDu, uint8_t((c.eax & 0xFF)));  // 002E8066 mov byte ptr [esp+0xFD], al
    c.eax = R32(c.esi + 0x224u);  // 002E806D mov eax, [esi+0x224]
    W32(c.esp + 0xE8u, c.ecx);  // 002E8073 mov [esp+0xE8], ecx
    c.edi = c.ebx + 0x20u;  // 002E807A lea edi, [ebx+0x20]
    c.ecx = 0x10u;  // 002E807D mov ecx, 0x10
    c.esi = c.esp + 0xC0u;  // 002E8082 lea esi, [esp+0xC0]
    W8(c.esp + 0xFCu, uint8_t((c.edx & 0xFF)));  // 002E8089 mov byte ptr [esp+0xFC], dl
    W32(c.esp + 0xF0u, c.eax);  // 002E8090 mov [esp+0xF0], eax
    W32(c.esp + 0xECu, 0x0u);  // 002E8097 mov dword ptr [esp+0xEC], 0x00
    x86_rep_movs(c, kernel::g_base, 4);  // 002E80A2 rep movsd
loc_002E80A4:
    c.edi = Pop(c);  // 002E80A4 pop edi
    c.esi = Pop(c);  // 002E80A5 pop esi
    c.ebx = Pop(c);  // 002E80A6 pop ebx
    c.esp = c.ebp;  // 002E80A7 mov esp, ebp
    c.ebp = Pop(c);  // 002E80A9 pop ebp
    return Ret(c);  // 002E80AA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002E79C0) { decomp::SV_PointTraceToEntity(ctx); }
