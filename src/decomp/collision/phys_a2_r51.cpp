// collision / phys, agent 2 round 51: a physics island's solver step (0xC1D60 with its contact loop at 0xC1ED0, which the
// recompiler keeps as functions of its own)
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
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

// PhysIsland_Step (000C1D60): (ecx the island, the step record; ret 4) one solver step: bodies' velocities integrated, warm starts of the joint rows (+0x2CC), body corrections (+0x2D8), contact rows (+0x2E4) and friction contacts (+0x2F0), the solver iterations (0xBCCC0), the impulses kept for the next step, the second iterations, then positions integrated and the sleep flag 8 of every body set when all may sleep
void PhysIsland_Step(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000C1D60 push ebp
    c.ebp = c.esp;  // 000C1D61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000C1D63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000C1D66 sub esp, 0x14
    Push(c, c.ebx);  // 000C1D69 push ebx
    c.ebx = c.ecx;  // 000C1D6A mov ebx, ecx
    Push(c, c.esi);  // 000C1D6C push esi
    c.esi = R32(c.ebx + 0x2C0u);  // 000C1D6D mov esi, [ebx+0x2C0]
    ua = c.esi;
    Push(c, c.edi);  // 000C1D75 push edi
    c.edi = R32(c.ebp + 0x8u);  // 000C1D76 mov edi, [ebp+0x08]
    W32(c.esp + 0xCu, c.ebx);  // 000C1D79 mov [esp+0x0C], ebx
    if (ua == 0) goto loc_000C1DDE;  // 000C1D7D jz 0x000C1DDE
loc_000C1D80:
    c.eax = R32(c.edi + 0x18u);  // 000C1D80 mov eax, [edi+0x18]
    c.ecx = R32(c.esi + 0x34u);  // 000C1D83 mov ecx, [esi+0x34]
    Push(c, c.eax);  // 000C1D86 push eax
    Push(c, c.ecx);  // 000C1D87 push ecx
    CallAt(c, 0x000C0B90, 0x000C1D8D);  // 000C1D88 call 0x000C0B90
    c.eax = R32(0x7CE0C0u);  // 000C1D8D mov eax, [0x007CE0C0]
    c.edx = c.esi + 0x10u;  // 000C1D92 lea edx, [esi+0x10]
    W32(c.edx, c.eax);  // 000C1D95 mov [edx], eax
    c.ecx = R32(0x7CE0C4u);  // 000C1D97 mov ecx, [0x007CE0C4]
    W32(c.edx + 0x4u, c.ecx);  // 000C1D9D mov [edx+0x04], ecx
    c.eax = R32(0x7CE0C8u);  // 000C1DA0 mov eax, [0x007CE0C8]
    W32(c.edx + 0x8u, c.eax);  // 000C1DA5 mov [edx+0x08], eax
    c.ecx = R32(0x7CE0CCu);  // 000C1DA8 mov ecx, [0x007CE0CC]
    W32(c.edx + 0xCu, c.ecx);  // 000C1DAE mov [edx+0x0C], ecx
    c.eax = R32(0x7CE0C0u);  // 000C1DB1 mov eax, [0x007CE0C0]
    c.edx = c.esi + 0x20u;  // 000C1DB6 lea edx, [esi+0x20]
    W32(c.edx, c.eax);  // 000C1DB9 mov [edx], eax
    c.ecx = R32(0x7CE0C4u);  // 000C1DBB mov ecx, [0x007CE0C4]
    W32(c.edx + 0x4u, c.ecx);  // 000C1DC1 mov [edx+0x04], ecx
    c.eax = R32(0x7CE0C8u);  // 000C1DC4 mov eax, [0x007CE0C8]
    W32(c.edx + 0x8u, c.eax);  // 000C1DC9 mov [edx+0x08], eax
    c.ecx = R32(0x7CE0CCu);  // 000C1DCC mov ecx, [0x007CE0CC]
    W32(c.edx + 0xCu, c.ecx);  // 000C1DD2 mov [edx+0x0C], ecx
    c.esi = R32(c.esi);  // 000C1DD5 mov esi, [esi]
    c.esp = c.esp + 0x8u;  // 000C1DD7 add esp, 0x08
    if (c.esi != 0) goto loc_000C1D80;  // 000C1DDC jnz 0x000C1D80
loc_000C1DDE:
    c.esi = R32(c.ebx + 0x2CCu);  // 000C1DDE mov esi, [ebx+0x2CC]
    if (c.esi == 0) goto loc_000C1E9A;  // 000C1DE6 jz 0x000C1E9A
loc_000C1DF0:
    LoadSS(c, 4, R32(c.edi + 0x18u));  // 000C1DF0 movss xmm4, dword ptr [edi+0x18]
    c.ebx = R32(c.edi);  // 000C1DF5 mov ebx, [edi]
    c.ecx = c.esi;  // 000C1DF7 mov ecx, esi
    CallAt(c, 0x000BC770, 0x000C1DFE);  // 000C1DF9 call 0x000BC770
    { uint32_t ea = (uint32_t)(c.esi + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C1DFE fsubr [esi+0x78]
    c.eax = R32(c.esi + 0x9Cu);  // 000C1E01 mov eax, [esi+0x9C]
    FstpF(c, c.esi + 0x78u);  // 000C1E07 fstp [esi+0x78]
    c.ecx = R32(c.eax);  // 000C1E0A mov ecx, [eax]
    if (c.ecx == c.ebx) {  // 000C1E0E jnz 0x000C1E1A
        c.ecx = R32(0x90A85Cu);  // 000C1E10 mov ecx, [0x0090A85C]
        if (c.ecx == 0) goto loc_000C1E22;  // 000C1E18 jz 0x000C1E22
    }
    c.xmm[0] = X86Xmm{};  // 000C1E1A xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C1E1D movss [eax+0x04], xmm0
loc_000C1E22:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000C1E22 movss xmm0, dword ptr [eax+0x04]
    c.eax = R32(c.esi + 0x8Cu);  // 000C1E27 mov eax, [esi+0x8C]
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.ecx = c.esi + 0x68u;  // 000C1E2F lea ecx, [esi+0x68]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C1E32 mulss xmm0, xmm4
    W32(c.ecx, c.xmm[0].u[0]);  // 000C1E36 movss [ecx], xmm0
    if ((ua & ub) != 0) {  // 000C1E3A jz 0x000C1E55
        c.edx = R32(c.esi + 0x90u);  // 000C1E3C mov edx, [esi+0x90]
        x87_push(c, double(F(c.edx + 0x68u)));  // 000C1E42 fld [edx+0x68]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000C1E45 fabs
        { uint32_t ea = (uint32_t)(c.esi + 0x88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C1E47 fmul [esi+0x88]
        { uint32_t ea = (uint32_t)(c.esi + 0x64u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C1E4D fst [esi+0x64]
        { ST(c, 0) = -ST(c, 0); }  // 000C1E50 fchs
        FstpF(c, c.esi + 0x60u);  // 000C1E52 fstp [esi+0x60]
    }
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000C1E55 movss xmm1, dword ptr [esi+0x60]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 000C1E5D jbe 0x000C1E67
        c.eax = c.eax | 0x2u;  // 000C1E5F or eax, 0x02
        c.xmm[0] = c.xmm[1];  // 000C1E62 movaps xmm0, xmm1
        goto loc_000C1E7A;  // 000C1E65 jmp 0x000C1E7A
    }
    if (c.xmm[0].f[0] > F(c.esi + 0x64u)) {  // 000C1E6B jbe 0x000C1E77
        LoadSS(c, 0, R32(c.esi + 0x64u));  // 000C1E6D movss xmm0, dword ptr [esi+0x64]
        c.eax = c.eax | 0x2u;  // 000C1E72 or eax, 0x02
        goto loc_000C1E7A;  // 000C1E75 jmp 0x000C1E7A
    }
    c.eax = c.eax & 0xFFFFFFFDu;  // 000C1E77 and eax, 0xFFFFFFFD
loc_000C1E7A:
    W32(c.ecx, c.xmm[0].u[0]);  // 000C1E7A movss [ecx], xmm0
    Push(c, c.ecx);  // 000C1E7E push ecx
    c.ecx = c.esi;  // 000C1E7F mov ecx, esi
    W32(c.esi + 0x8Cu, c.eax);  // 000C1E81 mov [esi+0x8C], eax
    CallAt(c, 0x000BF960, 0x000C1E8C);  // 000C1E87 call 0x000BF960
    c.esi = R32(c.esi);  // 000C1E8C mov esi, [esi]
    if (c.esi != 0) goto loc_000C1DF0;  // 000C1E90 jnz 0x000C1DF0
    c.ebx = R32(c.esp + 0xCu);  // 000C1E96 mov ebx, [esp+0x0C]
loc_000C1E9A:
    c.esi = R32(c.ebx + 0x2D8u);  // 000C1E9A mov esi, [ebx+0x2D8]
    if (c.esi == 0) goto loc_000C1EB8;  // 000C1EA2 jz 0x000C1EB8
loc_000C1EA4:
    c.eax = R32(c.edi + 0x18u);  // 000C1EA4 mov eax, [edi+0x18]
    c.ecx = R32(c.edi);  // 000C1EA7 mov ecx, [edi]
    Push(c, c.eax);  // 000C1EA9 push eax
    Push(c, c.ecx);  // 000C1EAA push ecx
    c.ecx = c.esi;  // 000C1EAB mov ecx, esi
    CallAt(c, 0x000BFD60, 0x000C1EB2);  // 000C1EAD call 0x000BFD60
    c.esi = R32(c.esi);  // 000C1EB2 mov esi, [esi]
    if (c.esi != 0) goto loc_000C1EA4;  // 000C1EB6 jnz 0x000C1EA4
loc_000C1EB8:
    c.esi = R32(c.ebx + 0x2E4u);  // 000C1EB8 mov esi, [ebx+0x2E4]
    if (c.esi == 0) goto loc_000C1F92;  // 000C1EC0 jz 0x000C1F92
loc_000C1ED0:
    c.eax = R32(c.esi + 0x90u);  // 000C1ED0 mov eax, [esi+0x90]
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 000C1ED8 movss xmm1, dword ptr [edi+0x18]
    c.ecx = R32(c.edi);  // 000C1EDD mov ecx, [edi]
    if (c.eax == 0) goto loc_000C1EEB;  // 000C1EDF jz 0x000C1EEB
    c.eax = R32(c.eax + 0x34u);  // 000C1EE1 mov eax, [eax+0x34]
    c.eax = c.eax + 0xE0u;  // 000C1EE4 add eax, 0xE0
    goto loc_000C1EEE;  // 000C1EE9 jmp 0x000C1EEE
loc_000C1EEB:
    c.eax = c.esi + 0x50u;  // 000C1EEB lea eax, [esi+0x50]
loc_000C1EEE:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C1EEE movaps xmm2, [eax]
    c.edx = R32(c.esi + 0x8Cu);  // 000C1EF1 mov edx, [esi+0x8C]
    c.eax = R32(c.edx + 0x34u);  // 000C1EF7 mov eax, [edx+0x34]
    { uint32_t ea = (uint32_t)(c.eax + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000C1EFA movaps xmm0, [eax+0xE0]
    c.eax = R32(c.esi + 0x94u);  // 000C1F01 mov eax, [esi+0x94]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 000C1F07 subps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000C1F0A movaps xmm2, [esi+0x10]
    MulPS(c.xmm[0], c.xmm[2]);  // 000C1F0E mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 000C1F11 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000C1F14 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000C1F17 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000C1F1B shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C1F1F addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C1F23 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000C1F27 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x78u));  // 000C1F2C movss xmm0, dword ptr [esi+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 000C1F31 subss xmm0, [esp+0x10]
    W32(c.esi + 0x78u, c.xmm[0].u[0]);  // 000C1F37 movss [esi+0x78], xmm0
    if (R32(c.eax) == c.ecx) {  // 000C1F3E jnz 0x000C1F4A
        c.ecx = R32(0x90A85Cu);  // 000C1F40 mov ecx, [0x0090A85C]
        if (c.ecx == 0) goto loc_000C1F52;  // 000C1F48 jz 0x000C1F52
    }
    c.xmm[0] = X86Xmm{};  // 000C1F4A xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C1F4D movss [eax+0x04], xmm0
loc_000C1F52:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 000C1F52 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C1F57 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000C1F5B movss xmm1, dword ptr [esi+0x60]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = c.esi + 0x68u;  // 000C1F63 lea eax, [esi+0x68]
    W32(c.eax, c.xmm[0].u[0]);  // 000C1F66 movss [eax], xmm0
    if (fa > fb) {  // 000C1F6A jbe 0x000C1F71
        c.xmm[0] = c.xmm[1];  // 000C1F6C movaps xmm0, xmm1
        goto loc_000C1F7C;  // 000C1F6F jmp 0x000C1F7C
    }
    if (!(c.xmm[0].f[0] > F(c.esi + 0x64u))) goto loc_000C1F7C;  // 000C1F75 jbe 0x000C1F7C
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 000C1F77 movss xmm0, dword ptr [esi+0x64]
loc_000C1F7C:
    Push(c, c.eax);  // 000C1F7C push eax
    c.ecx = c.esi;  // 000C1F7D mov ecx, esi
    W32(c.eax, c.xmm[0].u[0]);  // 000C1F7F movss [eax], xmm0
    CallAt(c, 0x000BFF80, 0x000C1F88);  // 000C1F83 call 0x000BFF80
    c.esi = R32(c.esi);  // 000C1F88 mov esi, [esi]
    if (c.esi != 0) goto loc_000C1ED0;  // 000C1F8C jnz 0x000C1ED0
loc_000C1F92:
    c.esi = R32(c.ebx + 0x2F0u);  // 000C1F92 mov esi, [ebx+0x2F0]
    if (c.esi == 0) goto loc_000C1FB4;  // 000C1F9A jz 0x000C1FB4
loc_000C1FA0:
    c.ecx = R32(c.edi + 0x18u);  // 000C1FA0 mov ecx, [edi+0x18]
    c.edx = R32(c.edi);  // 000C1FA3 mov edx, [edi]
    Push(c, c.ecx);  // 000C1FA5 push ecx
    Push(c, c.edx);  // 000C1FA6 push edx
    c.ecx = c.esi;  // 000C1FA7 mov ecx, esi
    CallAt(c, 0x000C02C0, 0x000C1FAE);  // 000C1FA9 call 0x000C02C0
    c.esi = R32(c.esi);  // 000C1FAE mov esi, [esi]
    if (c.esi != 0) goto loc_000C1FA0;  // 000C1FB2 jnz 0x000C1FA0
loc_000C1FB4:
    c.eax = R32(c.ebx + 0x1Cu);  // 000C1FB4 mov eax, [ebx+0x1C]
    c.ecx = R32(c.edi + 0xCu);  // 000C1FB7 mov ecx, [edi+0x0C]
    c.edx = R32(c.edi + 0x8u);  // 000C1FBA mov edx, [edi+0x08]
    Push(c, c.eax);  // 000C1FBD push eax
    Push(c, c.ecx);  // 000C1FBE push ecx
    Push(c, c.edx);  // 000C1FBF push edx
    c.ecx = c.ebx;  // 000C1FC0 mov ecx, ebx
    CallAt(c, 0x000BCCC0, 0x000C1FC7);  // 000C1FC2 call 0x000BCCC0
    c.eax = R32(c.ebx + 0x2CCu);  // 000C1FC7 mov eax, [ebx+0x2CC]
    if (c.eax == 0) goto loc_000C2000;  // 000C1FCF jz 0x000C2000
loc_000C1FD1:
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 000C1FD1 movss xmm0, dword ptr [eax+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x18u);  // 000C1FD6 divss xmm0, [edi+0x18]
    c.edx = R32(c.edi + 0x4u);  // 000C1FDB mov edx, [edi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 000C1FDE mov ecx, [eax+0x9C]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 000C1FE4 movss [ecx+0x04], xmm0
    W32(c.ecx, c.edx);  // 000C1FE9 mov [ecx], edx
    LoadSS(c, 0, R32(c.eax + 0x7Cu));  // 000C1FEB movss xmm0, dword ptr [eax+0x7C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x78u));  // 000C1FF0 addss xmm0, [eax+0x78]
    W32(c.eax + 0x78u, c.xmm[0].u[0]);  // 000C1FF5 movss [eax+0x78], xmm0
    c.eax = R32(c.eax);  // 000C1FFA mov eax, [eax]
    if (c.eax != 0) goto loc_000C1FD1;  // 000C1FFE jnz 0x000C1FD1
loc_000C2000:
    c.esi = R32(c.ebx + 0x2D8u);  // 000C2000 mov esi, [ebx+0x2D8]
    if (c.esi == 0) goto loc_000C2025;  // 000C2008 jz 0x000C2025
loc_000C2010:
    c.eax = R32(c.edi + 0x18u);  // 000C2010 mov eax, [edi+0x18]
    c.ecx = R32(c.edi + 0x4u);  // 000C2013 mov ecx, [edi+0x04]
    Push(c, c.eax);  // 000C2016 push eax
    Push(c, c.ecx);  // 000C2017 push ecx
    c.ecx = c.esi;  // 000C2018 mov ecx, esi
    CallAt(c, 0x000C13E0, 0x000C201F);  // 000C201A call 0x000C13E0
    c.esi = R32(c.esi);  // 000C201F mov esi, [esi]
    if (c.esi != 0) goto loc_000C2010;  // 000C2023 jnz 0x000C2010
loc_000C2025:
    c.eax = R32(c.ebx + 0x2E4u);  // 000C2025 mov eax, [ebx+0x2E4]
    if (c.eax == 0) goto loc_000C205F;  // 000C202D jz 0x000C205F
loc_000C2030:
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 000C2030 movss xmm0, dword ptr [eax+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x18u);  // 000C2035 divss xmm0, [edi+0x18]
    c.edx = R32(c.edi + 0x4u);  // 000C203A mov edx, [edi+0x04]
    c.ecx = R32(c.eax + 0x94u);  // 000C203D mov ecx, [eax+0x94]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 000C2043 movss [ecx+0x04], xmm0
    W32(c.ecx, c.edx);  // 000C2048 mov [ecx], edx
    LoadSS(c, 0, R32(c.eax + 0x7Cu));  // 000C204A movss xmm0, dword ptr [eax+0x7C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x78u));  // 000C204F addss xmm0, [eax+0x78]
    W32(c.eax + 0x78u, c.xmm[0].u[0]);  // 000C2054 movss [eax+0x78], xmm0
    c.eax = R32(c.eax);  // 000C2059 mov eax, [eax]
    if (c.eax != 0) goto loc_000C2030;  // 000C205D jnz 0x000C2030
loc_000C205F:
    c.eax = R32(c.ebx + 0x2F0u);  // 000C205F mov eax, [ebx+0x2F0]
    if (c.eax == 0) goto loc_000C2125;  // 000C2067 jz 0x000C2125
    LoadSS(c, 2, R32(0x83EB20u));  // 000C206D movss xmm2, dword ptr [0x0083EB20]
loc_000C2080:
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 000C2080 movss xmm1, dword ptr [edi+0x18]
    c.edx = R32(c.edi + 0x4u);  // 000C2085 mov edx, [edi+0x04]
    c.ecx = R32(c.eax + 0xACu);  // 000C2088 mov ecx, [eax+0xAC]
    c.xmm[0] = c.xmm[2];  // 000C208E movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C2091 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x78u));  // 000C2095 movss xmm1, dword ptr [eax+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C209A mulss xmm1, xmm0
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 000C209E movss [ecx+0x04], xmm1
    W32(c.ecx, c.edx);  // 000C20A3 mov [ecx], edx
    LoadSS(c, 1, R32(c.eax + 0x8Cu));  // 000C20A5 movss xmm1, dword ptr [eax+0x8C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x88u));  // 000C20AD addss xmm1, [eax+0x88]
    W32(c.eax + 0x88u, c.xmm[1].u[0]);  // 000C20B5 movss [eax+0x88], xmm1
    c.ecx = R32(c.eax + 0xB0u);  // 000C20BD mov ecx, [eax+0xB0]
    if (c.ecx == 0) goto loc_000C211B;  // 000C20C5 jz 0x000C211B
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 000C20C7 movss xmm1, dword ptr [ecx+0x68]
    c.esi = R32(c.ecx + 0x9Cu);  // 000C20CC mov esi, [ecx+0x9C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C20D2 mulss xmm1, xmm0
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 000C20D6 movss [esi+0x04], xmm1
    W32(c.esi, c.edx);  // 000C20DB mov [esi], edx
    LoadSS(c, 1, R32(c.ecx + 0x7Cu));  // 000C20DD movss xmm1, dword ptr [ecx+0x7C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0x78u));  // 000C20E2 addss xmm1, [ecx+0x78]
    W32(c.ecx + 0x78u, c.xmm[1].u[0]);  // 000C20E7 movss [ecx+0x78], xmm1
    c.ecx = R32(c.eax + 0xB4u);  // 000C20EC mov ecx, [eax+0xB4]
    if (c.ecx == 0) goto loc_000C211B;  // 000C20F4 jz 0x000C211B
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 000C20F6 movss xmm1, dword ptr [ecx+0x68]
    c.esi = R32(c.ecx + 0x9Cu);  // 000C20FB mov esi, [ecx+0x9C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C2101 mulss xmm1, xmm0
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 000C2105 movss [esi+0x04], xmm1
    W32(c.esi, c.edx);  // 000C210A mov [esi], edx
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 000C210C movss xmm0, dword ptr [ecx+0x7C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x78u));  // 000C2111 addss xmm0, [ecx+0x78]
    W32(c.ecx + 0x78u, c.xmm[0].u[0]);  // 000C2116 movss [ecx+0x78], xmm0
loc_000C211B:
    c.eax = R32(c.eax);  // 000C211B mov eax, [eax]
    if (c.eax != 0) goto loc_000C2080;  // 000C211F jnz 0x000C2080
loc_000C2125:
    c.edx = R32(0x90A860u);  // 000C2125 mov edx, [0x0090A860]
    LoadSS(c, 0, R32(0x90A858u));  // 000C212B movss xmm0, dword ptr [0x0090A858]
    W32(0x90A864u, c.edx);  // 000C2133 mov [0x0090A864], edx
    W32(0x90A86Cu, c.xmm[0].u[0]);  // 000C2139 movss [0x0090A86C], xmm0
    c.eax = R32(c.ebx + 0x28u);  // 000C2141 mov eax, [ebx+0x28]
    c.ecx = R32(c.edi + 0x14u);  // 000C2144 mov ecx, [edi+0x14]
    c.edx = R32(c.edi + 0x10u);  // 000C2147 mov edx, [edi+0x10]
    Push(c, c.eax);  // 000C214A push eax
    Push(c, c.ecx);  // 000C214B push ecx
    Push(c, c.edx);  // 000C214C push edx
    c.ecx = c.ebx;  // 000C214D mov ecx, ebx
    CallAt(c, 0x000BCCC0, 0x000C2154);  // 000C214F call 0x000BCCC0
    c.eax = R32(c.esp + 0xCu);  // 000C2154 mov eax, [esp+0x0C]
    c.esi = R32(c.eax + 0x2C0u);  // 000C2158 mov esi, [eax+0x2C0]
    ua = c.esi;
    c.ebx = 0x1u;  // 000C2160 mov ebx, 0x01
    if (ua == 0) goto loc_000C21BC;  // 000C2165 jz 0x000C21BC
loc_000C2167:
    c.eax = R32(c.esi + 0x34u);  // 000C2167 mov eax, [esi+0x34]
    c.ecx = c.esi + 0x20u;  // 000C216A lea ecx, [esi+0x20]
    Push(c, c.ecx);  // 000C216D push ecx
    c.edx = c.esi + 0x10u;  // 000C216E lea edx, [esi+0x10]
    Push(c, c.edx);  // 000C2171 push edx
    Push(c, c.eax);  // 000C2172 push eax
    CallAt(c, 0x000BF720, 0x000C2178);  // 000C2173 call 0x000BF720
    c.ecx = R32(c.edi + 0x18u);  // 000C2178 mov ecx, [edi+0x18]
    c.edx = R32(c.esi + 0x34u);  // 000C217B mov edx, [esi+0x34]
    Push(c, c.ecx);  // 000C217E push ecx
    Push(c, c.edx);  // 000C217F push edx
    CallAt(c, 0x000C1B30, 0x000C2185);  // 000C2180 call 0x000C1B30
    c.eax = R32(c.edi + 0x18u);  // 000C2185 mov eax, [edi+0x18]
    c.ecx = R32(c.esp + 0x20u);  // 000C2188 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx + 0x2Cu);  // 000C218C mov edx, [ecx+0x2C]
    Push(c, c.eax);  // 000C218F push eax
    c.eax = R32(c.esi + 0x34u);  // 000C2190 mov eax, [esi+0x34]
    Push(c, c.edx);  // 000C2193 push edx
    Push(c, c.eax);  // 000C2194 push eax
    CallAt(c, 0x000BF330, 0x000C219A);  // 000C2195 call 0x000BF330
    c.esp = c.esp + 0x20u;  // 000C219A add esp, 0x20
    if (c.ebx == 0) goto loc_000C21B4;  // 000C219F jz 0x000C21B4
    c.ecx = R32(c.esi + 0x34u);  // 000C21A1 mov ecx, [esi+0x34]
    if ((uint32_t(R8(c.ecx + 0x144u)) & 0x4u) == 0) goto loc_000C21B4;  // 000C21AB jz 0x000C21B4
    c.ebx = 0x1u;  // 000C21AD mov ebx, 0x01
    goto loc_000C21B6;  // 000C21B2 jmp 0x000C21B6
loc_000C21B4:
    c.ebx = 0u;  // 000C21B4 xor ebx, ebx
loc_000C21B6:
    c.esi = R32(c.esi);  // 000C21B6 mov esi, [esi]
    if (c.esi != 0) goto loc_000C2167;  // 000C21BA jnz 0x000C2167
loc_000C21BC:
    c.edx = R32(c.esp + 0xCu);  // 000C21BC mov edx, [esp+0x0C]
    c.ecx = R32(c.edx + 0x2C0u);  // 000C21C0 mov ecx, [edx+0x2C0]
    if (c.ecx == 0) goto loc_000C21F3;  // 000C21C8 jz 0x000C21F3
    c.esi = 0x8u;  // 000C21CA mov esi, 0x08
    c.edx = 0xFFFFFFF7u;  // 000C21CF mov edx, 0xFFFFFFF7
loc_000C21D4:
    ua = c.ebx;
    c.eax = R32(c.ecx + 0x34u);  // 000C21D6 mov eax, [ecx+0x34]
    c.edi = R32(c.eax + 0x144u);  // 000C21D9 mov edi, [eax+0x144]
    if (ua != 0) {  // 000C21DF jz 0x000C21E5
        c.edi = c.edi | c.esi;  // 000C21E1 or edi, esi
        goto loc_000C21E7;  // 000C21E3 jmp 0x000C21E7
    }
    c.edi = c.edi & c.edx;  // 000C21E5 and edi, edx
loc_000C21E7:
    W32(c.eax + 0x144u, c.edi);  // 000C21E7 mov [eax+0x144], edi
    c.ecx = R32(c.ecx);  // 000C21ED mov ecx, [ecx]
    if (c.ecx != 0) goto loc_000C21D4;  // 000C21F1 jnz 0x000C21D4
loc_000C21F3:
    c.eax = R32(0x90A860u);  // 000C21F3 mov eax, [0x0090A860]
    LoadSS(c, 0, R32(0x90A858u));  // 000C21F8 movss xmm0, dword ptr [0x0090A858]
    c.edi = Pop(c);  // 000C2200 pop edi
    c.esi = Pop(c);  // 000C2201 pop esi
    W32(0x90A868u, c.eax);  // 000C2202 mov [0x0090A868], eax
    W32(0x90A870u, c.xmm[0].u[0]);  // 000C2207 movss [0x0090A870], xmm0
    c.ebx = Pop(c);  // 000C220F pop ebx
    c.esp = c.ebp;  // 000C2210 mov esp, ebp
    c.ebp = Pop(c);  // 000C2212 pop ebp
    return Ret(c, 0x4);  // 000C2213 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000C1D60) { decomp::PhysIsland_Step(ctx); }
