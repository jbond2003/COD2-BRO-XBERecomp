// game / g_main, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// G_MoverPush (0026B960): (a mover, its move and turn) the entities the mover touches or carries found, moved and turned with it; one that is stuck is put back or hurt, and when it blocks the mover all are put back
void G_MoverPush(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0026B960 push ebp
    c.ebp = c.esp;  // 0026B961 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026B963 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xA4u;  // 0026B966 sub esp, 0xA4
    c.xmm[5] = X86Xmm{};  // 0026B96C xorps xmm5, xmm5
    Push(c, c.ebx);  // 0026B96F push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0026B970 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0026B973 push esi
    c.esi = c.eax;  // 0026B974 mov esi, eax
    c.eax = R32(c.ebp + 0x10u);  // 0026B976 mov eax, [ebp+0x10]
    W32(c.eax, 0x0u);  // 0026B979 mov dword ptr [eax], 0x00
    LoadSS(c, 0, R32(c.esi + 0x150u));  // 0026B97F movss xmm0, dword ptr [esi+0x150]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B98A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.edi);  // 0026B98E push edi
    if (EvenParity(ua & ub)) goto loc_0026BAA8;  // 0026B98F jp 0x0026BAA8
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 0026B995 movss xmm0, dword ptr [esi+0x154]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B9A0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026BAA8;  // 0026B9A4 jp 0x0026BAA8
    LoadSS(c, 0, R32(c.esi + 0x158u));  // 0026B9AA movss xmm0, dword ptr [esi+0x158]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B9B5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026BAA8;  // 0026B9B9 jp 0x0026BAA8
    c.edi = R32(c.ebp + 0xCu);  // 0026B9BF mov edi, [ebp+0x0C]
    LoadSS(c, 0, R32(c.edi));  // 0026B9C2 movss xmm0, dword ptr [edi]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B9C9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026BAAB;  // 0026B9CD jp 0x0026BAAB
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0026B9D3 movss xmm0, dword ptr [edi+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B9DB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026BAAB;  // 0026B9DF jp 0x0026BAAB
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0026B9E5 movss xmm0, dword ptr [edi+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 0026B9ED lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026BAAB;  // 0026B9F1 jp 0x0026BAAB
    LoadSS(c, 0, R32(c.ebx));  // 0026B9F7 movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x100u));  // 0026B9FB addss xmm0, [esi+0x100]
    LoadSS(c, 1, R32(c.esi + 0x100u));  // 0026BA03 movss xmm1, dword ptr [esi+0x100]
    LoadSS(c, 2, R32(c.esi + 0x104u));  // 0026BA0B movss xmm2, dword ptr [esi+0x104]
    LoadSS(c, 3, R32(c.esi + 0x108u));  // 0026BA13 movss xmm3, dword ptr [esi+0x108]
    LoadSS(c, 4, R32(c.esi + 0x118u));  // 0026BA1B movss xmm4, dword ptr [esi+0x118]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0026BA23 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi + 0x110u));  // 0026BA29 movss xmm0, dword ptr [esi+0x110]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx));  // 0026BA31 addss xmm0, [ebx]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0026BA35 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0026BA3B movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x104u));  // 0026BA40 addss xmm0, [esi+0x104]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0026BA48 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0026BA4E movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x114u));  // 0026BA53 addss xmm0, [esi+0x114]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0026BA5B movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esi + 0x108u));  // 0026BA61 movss xmm0, dword ptr [esi+0x108]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 0026BA69 addss xmm0, [ebx+0x08]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0026BA6E movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0026BA74 movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x118u));  // 0026BA79 addss xmm0, [esi+0x118]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0026BA81 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(c.esi + 0x110u));  // 0026BA87 movss xmm0, dword ptr [esi+0x110]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026BA8F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x114u));  // 0026BA95 movss xmm0, dword ptr [esi+0x114]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0026BA9D movss [esp+0x14], xmm0
    goto loc_0026BB78;  // 0026BAA3 jmp 0x0026BB78
loc_0026BAA8:
    c.edi = R32(c.ebp + 0xCu);  // 0026BAA8 mov edi, [ebp+0x0C]
loc_0026BAAB:
    c.eax = c.esi + 0xF0u;  // 0026BAAB lea eax, [esi+0xF0]
    c.ecx = c.esi + 0xE0u;  // 0026BAB1 lea ecx, [esi+0xE0]
    CallAt(c, 0x00299F00, 0x0026BABC);  // 0026BAB7 call 0x00299F00
    FstpF(c, c.esp + 0xCu);  // 0026BABC fstp [esp+0x0C]
    x87_push(c, double(F(c.ebx)));  // 0026BAC0 fld [ebx]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0026BAC2 movss xmm0, dword ptr [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esi + 0x140u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BAC8 fadd [esi+0x140]
    LoadSS(c, 1, R32(c.esi + 0x140u));  // 0026BACE movss xmm1, dword ptr [esi+0x140]
    LoadSS(c, 2, R32(c.ebx));  // 0026BAD6 movss xmm2, dword ptr [ebx]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 0026BADA movss xmm3, dword ptr [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BADF fadd [esp+0x0C]
    c.xmm[5] = X86Xmm{};  // 0026BAE3 xorps xmm5, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0026BAE6 subss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0026BAEA addss xmm2, xmm1
    FstpF(c, c.esp + 0x50u);  // 0026BAEE fstp [esp+0x50]
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0026BAF2 movss [esp+0x40], xmm2
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026BAF8 fld [esp+0x0C]
    LoadSS(c, 2, R32(c.esi + 0x144u));  // 0026BAFC movss xmm2, dword ptr [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esi + 0x140u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BB04 fadd [esi+0x140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0026BB0A subss xmm2, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0026BB0E addss xmm3, xmm2
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 0026BB12 movss [esp+0x44], xmm3
    LoadSS(c, 3, R32(c.esi + 0x148u));  // 0026BB18 movss xmm3, dword ptr [esi+0x148]
    FstpF(c, c.esp + 0x10u);  // 0026BB20 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026BB24 fld [esp+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0026BB28 subss xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BB2C fadd [ebx+0x04]
    c.xmm[4] = c.xmm[3];  // 0026BB2F movaps xmm4, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ebx + 0x8u));  // 0026BB32 addss xmm4, [ebx+0x08]
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 0026BB37 movss [esp+0x48], xmm4
    { uint32_t ea = (uint32_t)(c.esi + 0x144u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BB3D fadd [esi+0x144]
    LoadSS(c, 4, R32(c.esi + 0x148u));  // 0026BB43 movss xmm4, dword ptr [esi+0x148]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.ebx + 0x8u));  // 0026BB4B addss xmm4, [ebx+0x08]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0026BB50 addss xmm4, xmm0
    FstpF(c, c.esp + 0x54u);  // 0026BB54 fstp [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 0026BB58 movss [esp+0x58], xmm4
    x87_push(c, double(F(c.esp + 0xCu)));  // 0026BB5E fld [esp+0x0C]
    LoadSS(c, 4, R32(c.esi + 0x148u));  // 0026BB62 movss xmm4, dword ptr [esi+0x148]
    { uint32_t ea = (uint32_t)(c.esi + 0x144u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026BB6A fadd [esi+0x144]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0026BB70 addss xmm4, xmm0
    FstpF(c, c.esp + 0x14u);  // 0026BB74 fstp [esp+0x14]
loc_0026BB78:
    LoadSS(c, 0, R32(c.ebx));  // 0026BB78 movss xmm0, dword ptr [ebx]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0026BB7F movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0026BB85 movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0026BB8B movss [esp+0x28], xmm3
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0026BB91 movss [esp+0x18], xmm4
    if (fa > fb) {  // 0026BB97 jbe 0x0026BBA7
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0026BB99 addss xmm0, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0026BB9F movss [esp+0x10], xmm0
        goto loc_0026BBB1;  // 0026BBA5 jmp 0x0026BBB1
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026BBA7 addss xmm0, xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026BBAB movss [esp+0x20], xmm0
loc_0026BBB1:
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0026BBB1 movss xmm0, dword ptr [ebx+0x04]
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) {  // 0026BBB9 jbe 0x0026BBC9
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0026BBBB addss xmm0, [esp+0x14]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0026BBC1 movss [esp+0x14], xmm0
        goto loc_0026BBD3;  // 0026BBC7 jmp 0x0026BBD3
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026BBC9 addss xmm0, xmm2
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026BBCD movss [esp+0x24], xmm0
loc_0026BBD3:
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0026BBD3 movss xmm0, dword ptr [ebx+0x08]
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) {  // 0026BBDB jbe 0x0026BBE9
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0026BBDD addss xmm4, xmm0
        W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0026BBE1 movss [esp+0x18], xmm4
        goto loc_0026BBF4;  // 0026BBE7 jmp 0x0026BBF4
    }
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.ebx + 0x8u));  // 0026BBE9 addss xmm3, [ebx+0x08]
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 0026BBEE movss [esp+0x28], xmm3
loc_0026BBF4:
    c.eax = c.esi + 0xD0u;  // 0026BBF4 lea eax, [esi+0xD0]
    W32(c.eax, 0x0u);  // 0026BBFA mov dword ptr [eax], 0x00
    CallAt(c, 0x002AACB0, 0x0026BC05);  // 0026BC00 call 0x002AACB0
    c.ecx = R32(c.esp + 0x20u);  // 0026BC05 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0026BC09 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0026BC0D mov eax, [esp+0x28]
    W32(c.esp + 0x70u, c.ecx);  // 0026BC11 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0026BC15 mov ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, c.ecx);  // 0026BC19 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0026BC1D mov ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.edx);  // 0026BC21 mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x10u);  // 0026BC25 mov edx, [esp+0x10]
    W32(c.esp + 0x78u, c.eax);  // 0026BC29 mov [esp+0x78], eax
    c.eax = R32(c.esp + 0x14u);  // 0026BC2D mov eax, [esp+0x14]
    W32(c.esp + 0x88u, c.ecx);  // 0026BC31 mov [esp+0x88], ecx
    c.ecx = c.esp + 0x60u;  // 0026BC38 lea ecx, [esp+0x60]
    W32(c.esp + 0x80u, c.edx);  // 0026BC3C mov [esp+0x80], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0026BC43 mov edx, [esp+0x1C]
    W32(c.esp + 0x84u, c.eax);  // 0026BC47 mov [esp+0x84], eax
    c.eax = R32(c.ebp + 0x14u);  // 0026BC4E mov eax, [ebp+0x14]
    Push(c, c.ecx);  // 0026BC51 push ecx
    Push(c, 0x935664u);  // 0026BC52 push 0x935664
    W32(c.esp + 0x94u, c.edx);  // 0026BC57 mov [esp+0x94], edx
    W32(c.esp + 0x98u, c.eax);  // 0026BC5E mov [esp+0x98], eax
    W32(c.esp + 0x9Cu, 0x0u);  // 0026BC65 mov dword ptr [esp+0x9C], 0x00
    W32(c.esp + 0xA0u, 0x540u);  // 0026BC70 mov dword ptr [esp+0xA0], 0x540
    W32(c.esp + 0xA4u, 0x600C180u);  // 0026BC7B mov dword ptr [esp+0xA4], 0x600C180
    CallAt(c, 0x002C72E0, 0x0026BC8B);  // 0026BC86 call 0x002C72E0
    LoadSS(c, 0, R32(c.ebx));  // 0026BC8B movss xmm0, dword ptr [ebx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x140u));  // 0026BC8F addss xmm0, [esi+0x140]
    W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 0026BC97 movss [esi+0x140], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0026BC9F movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x144u));  // 0026BCA4 addss xmm0, [esi+0x144]
    W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 0026BCAC movss [esi+0x144], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 0026BCB4 movss xmm0, dword ptr [esi+0x148]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 0026BCBC addss xmm0, [ebx+0x08]
    W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 0026BCC1 movss [esi+0x148], xmm0
    LoadSS(c, 0, R32(c.edi));  // 0026BCC9 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x150u));  // 0026BCCD addss xmm0, [esi+0x150]
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 0026BCD5 movss [esi+0x150], xmm0
    LoadSS(c, 0, R32(c.esi + 0x154u));  // 0026BCDD movss xmm0, dword ptr [esi+0x154]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x4u));  // 0026BCE5 addss xmm0, [edi+0x04]
    W32(c.esi + 0x154u, c.xmm[0].u[0]);  // 0026BCEA movss [esi+0x154], xmm0
    LoadSS(c, 0, R32(c.esi + 0x158u));  // 0026BCF2 movss xmm0, dword ptr [esi+0x158]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x8u));  // 0026BCFA addss xmm0, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0026BCFF add esp, 0x08
    c.edi = c.esi;  // 0026BD02 mov edi, esi
    W32(c.esi + 0x158u, c.xmm[0].u[0]);  // 0026BD04 movss [esi+0x158], xmm0
    CallAt(c, 0x002D7FE0, 0x0026BD11);  // 0026BD0C call 0x002D7FE0
    c.eax = R32(c.esp + 0x94u);  // 0026BD11 mov eax, [esp+0x94]
    c.edi = 0u;  // 0026BD18 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.edi);  // 0026BD1C mov [esp+0x0C], edi
    if (int32_t(ua) <= int32_t(ub)) goto loc_0026BE17;  // 0026BD20 jle 0x0026BE17
loc_0026BD26:
    c.edx = R32(c.ebp + 0x14u);  // 0026BD26 mov edx, [ebp+0x14]
    c.edx = R32(c.edx + c.edi * 4);  // 0026BD29 mov edx, [edx+edi*4]
    c.ecx = c.edx;  // 0026BD2C mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 0026BD2E and ecx, 0xFFF
    c.eax = 0u;  // 0026BD34 xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_0026BD51;  // 0026BD3C jnl 0x0026BD51
    c.edx = c.edx >> 12u;  // 0026BD3E shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_0026BD51;  // 0026BD48 jnz 0x0026BD51
    c.eax = R32(c.ecx * 8 + 0x97A968u);  // 0026BD4A mov eax, [ecx*8+0x97A968]
loc_0026BD51:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0026BD51 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0x3u) goto loc_0026BD7A;  // 0026BD56 jz 0x0026BD7A
    if ((c.ecx & 0xFF) == 0x2u) goto loc_0026BD7A;  // 0026BD5B jz 0x0026BD7A
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0026BD7A;  // 0026BD60 jz 0x0026BD7A
    if ((c.ecx & 0xFF) == 0xBu) goto loc_0026BD7A;  // 0026BD65 jz 0x0026BD7A
    if ((c.ecx & 0xFF) == 0xDu) goto loc_0026BD7A;  // 0026BD6A jz 0x0026BD7A
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x294u)));  // 0026BD6C mov cl, byte ptr [eax+0x294]
    if ((c.ecx & 0xFF) == 0) goto loc_0026BE07;  // 0026BD74 jz 0x0026BE07
loc_0026BD7A:
    c.ecx = R32(c.eax + 0xCu);  // 0026BD7A mov ecx, [eax+0x0C]
    if (c.ecx != R32(c.esi + 0x224u)) {  // 0026BD83 jz 0x0026BDF2
        LoadSS(c, 0, R32(c.eax + 0x100u));  // 0026BD85 movss xmm0, dword ptr [eax+0x100]
        if (c.xmm[0].f[0] >= F(c.esp + 0x50u)) goto loc_0026BE07;  // 0026BD92 jnb 0x0026BE07
        LoadSS(c, 0, R32(c.eax + 0x104u));  // 0026BD94 movss xmm0, dword ptr [eax+0x104]
        if (c.xmm[0].f[0] >= F(c.esp + 0x54u)) goto loc_0026BE07;  // 0026BDA1 jnb 0x0026BE07
        LoadSS(c, 0, R32(c.eax + 0x108u));  // 0026BDA3 movss xmm0, dword ptr [eax+0x108]
        if (c.xmm[0].f[0] >= F(c.esp + 0x58u)) goto loc_0026BE07;  // 0026BDB0 jnb 0x0026BE07
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 0026BDB2 movss xmm0, dword ptr [esp+0x40]
        if (c.xmm[0].f[0] >= F(c.eax + 0x110u)) goto loc_0026BE07;  // 0026BDBF jnb 0x0026BE07
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 0026BDC1 movss xmm0, dword ptr [esp+0x44]
        if (c.xmm[0].f[0] >= F(c.eax + 0x114u)) goto loc_0026BE07;  // 0026BDCE jnb 0x0026BE07
        LoadSS(c, 0, R32(c.esp + 0x48u));  // 0026BDD0 movss xmm0, dword ptr [esp+0x48]
        if (c.xmm[0].f[0] >= F(c.eax + 0x118u)) goto loc_0026BE07;  // 0026BDDD jnb 0x0026BE07
        c.edx = c.eax + 0x140u;  // 0026BDDF lea edx, [eax+0x140]
        Push(c, c.edx);  // 0026BDE5 push edx
        CallAt(c, 0x00262BE0, 0x0026BDEB);  // 0026BDE6 call 0x00262BE0
        c.esp = c.esp + 0x4u;  // 0026BDEB add esp, 0x04
        if (c.eax != c.esi) goto loc_0026BE07;  // 0026BDF0 jnz 0x0026BE07
    }
    c.eax = R32(c.ebp + 0x14u);  // 0026BDF2 mov eax, [ebp+0x14]
    c.ecx = R32(c.eax + c.edi * 4);  // 0026BDF5 mov ecx, [eax+edi*4]
    c.eax = R32(c.esp + 0xCu);  // 0026BDF8 mov eax, [esp+0x0C]
    c.edx = R32(c.ebp + 0x18u);  // 0026BDFC mov edx, [ebp+0x18]
    W32(c.edx + c.eax * 4, c.ecx);  // 0026BDFF mov [edx+eax*4], ecx
    c.eax = c.eax + 1u;  // 0026BE02 inc eax
    W32(c.esp + 0xCu, c.eax);  // 0026BE03 mov [esp+0x0C], eax
loc_0026BE07:
    c.eax = R32(c.esp + 0x94u);  // 0026BE07 mov eax, [esp+0x94]
    c.edi = c.edi + 1u;  // 0026BE0E inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0026BD26;  // 0026BE11 jl 0x0026BD26
loc_0026BE17:
    c.eax = R32(c.esp + 0xCu);  // 0026BE17 mov eax, [esp+0x0C]
    c.edi = 0u;  // 0026BE1B xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0026BE64;  // 0026BE1F jle 0x0026BE64
loc_0026BE21:
    c.eax = R32(c.ebp + 0x18u);  // 0026BE21 mov eax, [ebp+0x18]
    c.ecx = R32(c.eax + c.edi * 4);  // 0026BE24 mov ecx, [eax+edi*4]
    c.eax = c.ecx;  // 0026BE27 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026BE29 and eax, 0xFFF
    c.edx = 0u;  // 0026BE2E xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026BE4A;  // 0026BE35 jnl 0x0026BE4A
    c.ecx = c.ecx >> 12u;  // 0026BE37 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0026BE4A;  // 0026BE41 jnz 0x0026BE4A
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0026BE43 mov edx, [eax*8+0x97A968]
loc_0026BE4A:
    c.eax = c.edx + 0xD0u;  // 0026BE4A lea eax, [edx+0xD0]
    W32(c.eax, 0x0u);  // 0026BE50 mov dword ptr [eax], 0x00
    CallAt(c, 0x002AACB0, 0x0026BE5B);  // 0026BE56 call 0x002AACB0
    c.eax = R32(c.esp + 0xCu);  // 0026BE5B mov eax, [esp+0x0C]
    c.edi = c.edi + 1u;  // 0026BE5F inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0026BE21;  // 0026BE62 jl 0x0026BE21
loc_0026BE64:
    c.eax = R32(c.esp + 0xCu);  // 0026BE64 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0x0u);  // 0026BE6A mov dword ptr [esp+0x3C], 0x00
    if (int32_t(ua) <= 0) goto loc_0026BFA8;  // 0026BE72 jle 0x0026BFA8
    goto loc_0026BE80;  // 0026BE78 jmp 0x0026BE80
loc_0026BE80:
    c.ecx = R32(c.ebp + 0x18u);  // 0026BE80 mov ecx, [ebp+0x18]
    c.edx = R32(c.esp + 0x3Cu);  // 0026BE83 mov edx, [esp+0x3C]
    c.ecx = R32(c.ecx + c.edx * 4);  // 0026BE87 mov ecx, [ecx+edx*4]
    c.eax = c.ecx;  // 0026BE8A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026BE8C and eax, 0xFFF
    c.edi = 0u;  // 0026BE91 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026BEAF;  // 0026BE98 jnl 0x0026BEAF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0026BE9A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026BEA1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0026BEAF;  // 0026BEA6 jnz 0x0026BEAF
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0026BEA8 mov edi, [eax*8+0x97A968]
loc_0026BEAF:
    c.eax = R32(0x95BEF8u);  // 0026BEAF mov eax, [0x0095BEF8]
    W32(c.eax, c.edi);  // 0026BEB4 mov [eax], edi
    c.ecx = R32(c.edi + 0x140u);  // 0026BEB6 mov ecx, [edi+0x140]
    W32(c.eax + 0x4u, c.ecx);  // 0026BEBC mov [eax+0x04], ecx
    c.edx = R32(c.edi + 0x144u);  // 0026BEBF mov edx, [edi+0x144]
    W32(c.eax + 0x8u, c.edx);  // 0026BEC5 mov [eax+0x08], edx
    c.ecx = R32(c.edi + 0x148u);  // 0026BEC8 mov ecx, [edi+0x148]
    W32(c.eax + 0xCu, c.ecx);  // 0026BECE mov [eax+0x0C], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 0026BED1 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ecx + 0x4u);  // 0026BED4 mov edx, [ecx+0x04]
    W32(c.eax + 0x10u, c.edx);  // 0026BED7 mov [eax+0x10], edx
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0026BEDA movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 0026BEDF movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0026BEE3 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 0026BEE9 movss xmm1, dword ptr [ecx+0x04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0026BEEE movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0026BEF4 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0026BEFA movss xmm1, dword ptr [ebx+0x08]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026BEFF movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026BF05 movaps xmm0, [esp+0x20]
    c.eax = c.esp + 0x40u;  // 0026BF0A lea eax, [esp+0x40]
    Push(c, c.eax);  // 0026BF0E push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026BF0F movaps [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.ebx));  // 0026BF14 movss xmm0, dword ptr [ebx]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0026BF18 movss [esp+0x1C], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 0026BF1E movss xmm1, dword ptr [ebx+0x04]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0026BF23 movss [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0026BF29 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0026BF2F movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0026BF35 movaps xmm0, [esp+0x14]
    Push(c, c.esi);  // 0026BF3A push esi
    Push(c, c.edi);  // 0026BF3B push edi
    c.eax = c.esp + 0x5Cu;  // 0026BF3C lea eax, [esp+0x5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0026BF40 movaps [esp+0x5C], xmm0
    CallAt(c, 0x00267020, 0x0026BF4A);  // 0026BF45 call 0x00267020
    c.esp = c.esp + 0xCu;  // 0026BF4A add esp, 0x0C
    if (c.eax != 0) goto loc_0026BF8E;  // 0026BF4F jnz 0x0026BF8E
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0026BF51 mov al, byte ptr [edi]
    if ((c.eax & 0xFF) == 0x2u) goto loc_0026BF8E;  // 0026BF55 jz 0x0026BF8E
    if ((c.eax & 0xFF) == 0xDu) goto loc_0026BF8E;  // 0026BF59 jz 0x0026BF8E
    c.ecx = R32(c.esi + 0x14u);  // 0026BF5B mov ecx, [esi+0x14]
    c.eax = 0x4u;  // 0026BF5E mov eax, 0x04
    if (c.ecx != c.eax) {  // 0026BF65 jz 0x0026BF70
        if (R32(c.esi + 0x38u) != c.eax) goto loc_0026BFF7;  // 0026BF6A jnz 0x0026BFF7
    }
    Push(c, 0xFFFFFFFFu);  // 0026BF70 push 0xFFFFFFFF
    Push(c, 0x0u);  // 0026BF72 push 0x00
    Push(c, 0x10u);  // 0026BF74 push 0x10
    Push(c, 0x0u);  // 0026BF76 push 0x00
    Push(c, 0x1869Fu);  // 0026BF78 push 0x1869F
    Push(c, 0x0u);  // 0026BF7D push 0x00
    Push(c, c.esi);  // 0026BF7F push esi
    Push(c, c.esi);  // 0026BF80 push esi
    Push(c, c.edi);  // 0026BF81 push edi
    c.eax = 0u;  // 0026BF82 xor eax, eax
    CallAt(c, 0x00250340, 0x0026BF89);  // 0026BF84 call 0x00250340
    c.esp = c.esp + 0x24u;  // 0026BF89 add esp, 0x24
    goto loc_0026BF93;  // 0026BF8C jmp 0x0026BF93
loc_0026BF8E:
    CallAt(c, 0x002D7FE0, 0x0026BF93);  // 0026BF8E call 0x002D7FE0
loc_0026BF93:
    c.eax = R32(c.esp + 0x3Cu);  // 0026BF93 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0xCu);  // 0026BF97 mov ecx, [esp+0x0C]
    c.eax = c.eax + 1u;  // 0026BF9B inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x3Cu, c.eax);  // 0026BF9E mov [esp+0x3C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0026BE80;  // 0026BFA2 jl 0x0026BE80
loc_0026BFA8:
    c.eax = R32(c.esp + 0xCu);  // 0026BFA8 mov eax, [esp+0x0C]
    c.esi = 0u;  // 0026BFAC xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0026BFEB;  // 0026BFB0 jle 0x0026BFEB
loc_0026BFB2:
    c.edx = R32(c.ebp + 0x18u);  // 0026BFB2 mov edx, [ebp+0x18]
    c.ecx = R32(c.edx + c.esi * 4);  // 0026BFB5 mov ecx, [edx+esi*4]
    c.eax = c.ecx;  // 0026BFB8 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0026BFBA and eax, 0xFFF
    c.edi = 0u;  // 0026BFBF xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026BFDD;  // 0026BFC6 jnl 0x0026BFDD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0026BFC8 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0026BFCF shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0026BFDD;  // 0026BFD4 jnz 0x0026BFDD
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 0026BFD6 mov edi, [eax*8+0x97A968]
loc_0026BFDD:
    CallAt(c, 0x002D7FE0, 0x0026BFE2);  // 0026BFDD call 0x002D7FE0
    c.eax = R32(c.esp + 0xCu);  // 0026BFE2 mov eax, [esp+0x0C]
    c.esi = c.esi + 1u;  // 0026BFE6 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0026BFB2;  // 0026BFE9 jl 0x0026BFB2
loc_0026BFEB:
    c.eax = 0x1u;  // 0026BFEB mov eax, 0x01
    c.edi = Pop(c);  // 0026BFF0 pop edi
    c.esi = Pop(c);  // 0026BFF1 pop esi
    c.ebx = Pop(c);  // 0026BFF2 pop ebx
    c.esp = c.ebp;  // 0026BFF3 mov esp, ebp
    c.ebp = Pop(c);  // 0026BFF5 pop ebp
    return Ret(c);  // 0026BFF6 ret
loc_0026BFF7:
    c.ecx = R32(c.ebp + 0x10u);  // 0026BFF7 mov ecx, [ebp+0x10]
    W32(c.ecx, c.edi);  // 0026BFFA mov [ecx], edi
    c.edi = Pop(c);  // 0026BFFC pop edi
    c.esi = Pop(c);  // 0026BFFD pop esi
    c.eax = 0u;  // 0026BFFE xor eax, eax
    c.ebx = Pop(c);  // 0026C000 pop ebx
    c.esp = c.ebp;  // 0026C001 mov esp, ebp
    c.ebp = Pop(c);  // 0026C003 pop ebp
    return Ret(c);  // 0026C004 ret
}

// G_MissileImpact (00273200): (a missile, its trace) what a missile does where it hits: bounce, damage to the entity with its hit mark, the impact event with the surface, blast damage, and the missile stopped and linked
void G_MissileImpact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 00273200 push ebp
    c.ebp = c.esp;  // 00273201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00273203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 00273206 sub esp, 0x64
    Push(c, c.ebx);  // 00273209 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0027320A mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebx + 0x30u);  // 0027320D mov ecx, [ebx+0x30]
    Push(c, c.esi);  // 00273210 push esi
    Push(c, c.edi);  // 00273211 push edi
    c.edi = c.eax;  // 00273212 mov edi, eax
    c.eax = c.ecx;  // 00273214 mov eax, ecx
    c.edx = 0u;  // 00273216 xor edx, edx
    c.eax = c.eax & 0xFFFu;  // 00273218 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x24u, c.edx);  // 00273222 mov [esp+0x24], edx
    W32(c.esp + 0x1Cu, c.edx);  // 00273226 mov [esp+0x1C], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00273245;  // 0027322A jnl 0x00273245
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0027322C mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00273233 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00273245;  // 00273238 jnz 0x00273245
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0027323A mov eax, [eax*8+0x97A968]
    W32(c.esp + 0x1Cu, c.eax);  // 00273241 mov [esp+0x1C], eax
loc_00273245:
    c.esi = R32(c.edi + 0x1A0u);  // 00273245 mov esi, [edi+0x1A0]
    c.eax = c.esi;  // 0027324B mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0027324D and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x18u, c.edx);  // 00273257 mov [esp+0x18], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002732E8;  // 0027325B jnl 0x002732E8
    c.ecx = c.esi;  // 00273261 mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 00273263 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_002732E8;  // 0027326D jnz 0x002732E8
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0027326F mov ecx, [eax*8+0x97A968]
    if (c.ecx == 0) goto loc_002732E8;  // 00273278 jz 0x002732E8
    c.eax = c.esi;  // 0027327A mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0027327C and eax, 0xFFF
    c.ecx = 0u;  // 00273281 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027329F;  // 00273288 jnl 0x0027329F
    c.edx = c.esi;  // 0027328A mov edx, esi
    c.edx = c.edx >> 12u;  // 0027328C shr edx, 0x0C
    if (c.edx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0027329F;  // 00273296 jnz 0x0027329F
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 00273298 mov ecx, [eax*8+0x97A968]
loc_0027329F:
    ua = uint32_t(R8(c.ecx)); ub = 0xAu;
    W32(c.esp + 0x18u, c.ecx);  // 002732A2 mov [esp+0x18], ecx
    if (ua != ub) goto loc_002732E4;  // 002732A6 jnz 0x002732E4
    c.edx = R32(c.ecx + 0x1A0u);  // 002732A8 mov edx, [ecx+0x1A0]
    c.eax = c.ecx + 0x1A0u;  // 002732AE lea eax, [ecx+0x1A0]
    c.ecx = c.edx;  // 002732B4 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 002732B6 and ecx, 0xFFF
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002732E4;  // 002732C2 jnl 0x002732E4
    c.edx = c.edx >> 12u;  // 002732C4 shr edx, 0x0C
    if (c.edx != R32(c.ecx * 8 + 0x97A96Cu)) goto loc_002732E4;  // 002732CE jnz 0x002732E4
    c.edx = R32(c.ecx * 8 + 0x97A968u);  // 002732D0 mov edx, [ecx*8+0x97A968]
    if (c.edx == 0) goto loc_002732E4;  // 002732D9 jz 0x002732E4
    CallAt(c, 0x00013860, 0x002732E0);  // 002732DB call 0x00013860
    W32(c.esp + 0x18u, c.eax);  // 002732E0 mov [esp+0x18], eax
loc_002732E4:
    c.edx = R32(c.esp + 0x18u);  // 002732E4 mov edx, [esp+0x18]
loc_002732E8:
    c.eax = uint32_t(R8(c.edi + 0x3u));  // 002732E8 movzx eax, byte ptr [edi+0x03]
    c.ecx = R32(0x95F4D8u);  // 002732EC mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002732F2 mov eax, [ecx+eax*4]
    W32(c.esp + 0x20u, c.eax);  // 002732F5 mov [esp+0x20], eax
    if (R32(c.edi + 0x368u) == 0x3u) goto loc_0027333E;  // 00273300 jz 0x0027333E
    if (c.edx == 0) goto loc_0027333E;  // 00273304 jz 0x0027333E
    c.eax = c.esi;  // 00273306 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 00273308 and eax, 0xFFF
    c.ecx = 0u;  // 0027330D xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00273329;  // 00273314 jnl 0x00273329
    c.esi = c.esi >> 12u;  // 00273316 shr esi, 0x0C
    if (c.esi != R32(c.eax * 8 + 0x97A96Cu)) goto loc_00273329;  // 00273320 jnz 0x00273329
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 00273322 mov ecx, [eax*8+0x97A968]
loc_00273329:
    Push(c, 0x0u);  // 00273329 push 0x00
    Push(c, c.ebx);  // 0027332B push ebx
    c.edx = c.edx + 0x20u;  // 0027332C add edx, 0x20
    Push(c, c.edx);  // 0027332F push edx
    Push(c, 0x0u);  // 00273330 push 0x00
    Push(c, 0x11u);  // 00273332 push 0x11
    Push(c, c.ecx);  // 00273334 push ecx
    CallAt(c, 0x00204390, 0x0027333A);  // 00273335 call 0x00204390
    c.edx = R32(c.esp + 0x18u);  // 0027333A mov edx, [esp+0x18]
loc_0027333E:
    c.esi = R32(c.esp + 0x1Cu);  // 0027333E mov esi, [esp+0x1C]
    if (c.esi != 0) {  // 00273344 jz 0x00273350
        c.eax = R32(c.esi + 0x29Cu);  // 00273346 mov eax, [esi+0x29C]
        if (c.eax != 0) goto loc_002733AC;  // 0027334E jnz 0x002733AC
    }
    if ((R32(c.edi + 0x10u) & 0x3000000u) == 0) goto loc_002733AC;  // 00273357 jz 0x002733AC
    c.eax = c.ebx;  // 00273359 mov eax, ebx
    CallAt(c, 0x00272F20, 0x00273360);  // 0027335B call 0x00272F20
    if (c.eax == 0) goto loc_00273392;  // 00273362 jz 0x00273392
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x3Du)));  // 00273364 mov al, byte ptr [ebx+0x3D]
    if ((c.eax & 0xFF) != 0) goto loc_00273392;  // 00273369 jnz 0x00273392
    c.esi = c.ebx + 0x10u;  // 0027336B lea esi, [ebx+0x10]
    CallAt(c, 0x00295B80, 0x00273373);  // 0027336E call 0x00295B80
    c.ecx = (c.eax & 0xFF);  // 00273373 movzx ecx, al
    Push(c, c.ecx);  // 00273376 push ecx
    Push(c, 0xB6u);  // 00273377 push 0xB6
    c.eax = c.edi;  // 0027337C mov eax, edi
    CallAt(c, 0x002A80B0, 0x00273383);  // 0027337E call 0x002A80B0
    c.edx = R32(c.ebx + 0x24u);  // 00273383 mov edx, [ebx+0x24]
    c.edx = uint32_t(int32_t(c.edx) >> 20u);  // 00273386 sar edx, 0x14
    c.esp = c.esp + 0x8u;  // 00273389 add esp, 0x08
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1Fu);  // 0027338C and dl, 0x1F
    W8(c.edi + 0x5u, uint8_t((c.edx & 0xFF)));  // 0027338F mov byte ptr [edi+0x05], dl
loc_00273392:
    c.eax = R32(c.esp + 0x20u);  // 00273392 mov eax, [esp+0x20]
    c.ecx = R32(c.eax + 0x748u);  // 00273396 mov ecx, [eax+0x748]
    if (c.ecx == 0) goto loc_0027377A;  // 0027339E jz 0x0027377A
    c.edx = R32(c.esp + 0x18u);  // 002733A4 mov edx, [esp+0x18]
    c.esi = R32(c.esp + 0x1Cu);  // 002733A8 mov esi, [esp+0x1C]
loc_002733AC:
    if (c.esi == 0) goto loc_002734BD;  // 002733AE jz 0x002734BD
    c.eax = R32(c.esi + 0x29Cu);  // 002733B4 mov eax, [esi+0x29C]
    if (c.eax == 0) goto loc_002734BD;  // 002733BC jz 0x002734BD
    c.eax = R32(c.edi + 0x358u);  // 002733C2 mov eax, [edi+0x358]
    if (c.eax == 0) goto loc_002734A1;  // 002733CA jz 0x002734A1
    ua = c.edx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002733D2 cvtsi2ss xmm0, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002733D6 movss [esp+0x2C], xmm0
    if (ua != 0) {  // 002733DC jz 0x002733E2
        c.eax = c.edx;  // 002733DE mov eax, edx
        goto loc_002733F1;  // 002733E0 jmp 0x002733F1
    }
    c.eax = c.edi + 0x1A0u;  // 002733E2 lea eax, [edi+0x1A0]
    CallAt(c, 0x00013860, 0x002733ED);  // 002733E8 call 0x00013860
    c.esi = R32(c.esp + 0x1Cu);  // 002733ED mov esi, [esp+0x1C]
loc_002733F1:
    c.ecx = c.eax;  // 002733F1 mov ecx, eax
    c.eax = c.esi;  // 002733F3 mov eax, esi
    CallAt(c, 0x00247AD0, 0x002733FA);  // 002733F5 call 0x00247AD0
    if (c.eax != 0) {  // 002733FC jz 0x00273406
        W32(c.esp + 0x24u, 0x1u);  // 002733FE mov dword ptr [esp+0x24], 0x01
    }
    c.edx = R32(0x98540Cu);  // 00273406 mov edx, [0x0098540C]
    c.ecx = c.edi + 0x14u;  // 0027340C lea ecx, [edi+0x14]
    Push(c, c.ecx);  // 0027340F push ecx
    c.ecx = c.esp + 0x34u;  // 00273410 lea ecx, [esp+0x34]
    CallAt(c, 0x002B6710, 0x00273419);  // 00273414 call 0x002B6710
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00273419 fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027341D fmul [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00273421 add esp, 0x04
    x87_push(c, double(F(c.esp + 0x34u)));  // 00273424 fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00273428 fmul [esp+0x34]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0027342C faddp st1, st0
    x87_push(c, double(F(c.esp + 0x30u)));  // 0027342E fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00273432 fmul [esp+0x30]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00273436 faddp st1, st0
    FstpF(c, c.esp + 0x28u);  // 00273438 fstp [esp+0x28]
    x87_push(c, double(F(c.esp + 0x28u)));  // 0027343C fld [esp+0x28]
    CallAt(c, 0x0033ACF4, 0x00273445);  // 00273440 call 0x0033ACF4
    FstpF(c, c.esp + 0x28u);  // 00273445 fstp [esp+0x28]
    x87_push(c, double(F(c.esp + 0x28u)));  // 00273449 fld [esp+0x28]
    x87_push(c, double(F(0x83EAFCu)));  // 0027344D fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00273453 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00273455 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00273457 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027345B jp 0x0027346B
        LoadSS(c, 0, R32(0x83EB20u));  // 0027345D movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00273465 movss [esp+0x38], xmm0
    }
    c.edx = R32(c.edi + 0x368u);  // 0027346B mov edx, [edi+0x368]
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x2Cu)));  // 00273471 cvttss2si eax, [esp+0x2C]
    Push(c, 0xFFFFFFFFu);  // 00273477 push 0xFFFFFFFF
    Push(c, 0x0u);  // 00273479 push 0x00
    Push(c, c.edx);  // 0027347B push edx
    c.edx = R32(c.esp + 0x24u);  // 0027347C mov edx, [esp+0x24]
    Push(c, 0x0u);  // 00273480 push 0x00
    Push(c, c.eax);  // 00273482 push eax
    c.ecx = c.esp + 0x44u;  // 00273483 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00273487 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00273488 mov ecx, [esp+0x34]
    Push(c, c.edx);  // 0027348C push edx
    Push(c, c.edi);  // 0027348D push edi
    c.eax = c.edi + 0x140u;  // 0027348E lea eax, [edi+0x140]
    Push(c, c.ecx);  // 00273494 push ecx
    CallAt(c, 0x00250340, 0x0027349A);  // 00273495 call 0x00250340
    c.edx = R32(c.esp + 0x3Cu);  // 0027349A mov edx, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 0027349E add esp, 0x24
loc_002734A1:
    c.eax = R32(c.esp + 0x20u);  // 002734A1 mov eax, [esp+0x20]
    c.ecx = R32(c.eax + 0x748u);  // 002734A5 mov ecx, [eax+0x748]
    if (c.ecx != 0) goto loc_002734BD;  // 002734AD jnz 0x002734BD
    c.eax = c.ebx;  // 002734AF mov eax, ebx
    CallAt(c, 0x00272F20, 0x002734B6);  // 002734B1 call 0x00272F20
    c.edi = Pop(c);  // 002734B6 pop edi
    c.esi = Pop(c);  // 002734B7 pop esi
    c.ebx = Pop(c);  // 002734B8 pop ebx
    c.esp = c.ebp;  // 002734B9 mov esp, ebp
    c.ebp = Pop(c);  // 002734BB pop ebp
    return Ret(c);  // 002734BC ret
loc_002734BD:
    c.eax = R32(c.edi + 0x358u);  // 002734BD mov eax, [edi+0x358]
    if (c.eax != 0) {  // 002734C5 jz 0x002734ED
        if (c.edx == 0) {  // 002734C9 jnz 0x002734D4
            c.ecx = R32(0x95F534u);  // 002734CB mov ecx, [0x0095F534]
            c.edx = R32(c.ecx + 0x8u);  // 002734D1 mov edx, [ecx+0x08]
        }
        c.ecx = R32(c.edi + 0x368u);  // 002734D4 mov ecx, [edi+0x368]
        Push(c, c.ecx);  // 002734DA push ecx
        Push(c, c.eax);  // 002734DB push eax
        Push(c, c.ebx);  // 002734DC push ebx
        c.eax = c.edi + 0x140u;  // 002734DD lea eax, [edi+0x140]
        Push(c, c.eax);  // 002734E3 push eax
        Push(c, c.edx);  // 002734E4 push edx
        CallAt(c, 0x0025D960, 0x002734EA);  // 002734E5 call 0x0025D960
        c.esp = c.esp + 0x14u;  // 002734EA add esp, 0x14
    }
    c.eax = R32(c.esp + 0x24u);  // 002734ED mov eax, [esp+0x24]
    if (c.eax == 0) {  // 002734F3 jnz 0x00273504
        c.eax = R32(c.ebx + 0x34u);  // 002734F5 mov eax, [ebx+0x34]
        ua = c.eax;
        W32(c.esp + 0x24u, 0x0u);  // 002734FA mov dword ptr [esp+0x24], 0x00
        if (ua == 0) goto loc_0027350C;  // 00273502 jz 0x0027350C
    }
    W32(c.esp + 0x24u, 0x1u);  // 00273504 mov dword ptr [esp+0x24], 0x01
loc_0027350C:
    c.xmm[2] = X86Xmm{};  // 0027350C xorps xmm2, xmm2
    c.ecx = c.ebx + 0x10u;  // 0027350F lea ecx, [ebx+0x10]
    if (c.ecx == 0) {  // 00273514 jnz 0x0027351A
        SetLow8(c.eax, 0u);  // 00273516 xor al, al
        goto loc_00273569;  // 00273518 jmp 0x00273569
    }
    SetLow8(c.edx, 0u);  // 0027351A xor dl, dl
    c.xmm[1] = c.xmm[2];  // 0027351C movaps xmm1, xmm2
    SetLow8(c.eax, 0u);  // 0027351F xor al, al
    c.esi = 0x8D52DCu;  // 00273521 mov esi, 0x8D52DC
    goto loc_00273530;  // 00273526 jmp 0x00273530
loc_00273530:
    LoadSS(c, 0, R32(c.esi - 0x4u));  // 00273530 movss xmm0, dword ptr [esi-0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 00273535 mulss xmm0, [ecx]
    LoadSS(c, 3, R32(c.esi + 0x4u));  // 00273539 movss xmm3, dword ptr [esi+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x8u));  // 0027353E mulss xmm3, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00273543 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esi));  // 00273547 movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ecx + 0x4u));  // 0027354B mulss xmm3, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00273550 addss xmm0, xmm3
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00273557 jbe 0x0027355E
        c.xmm[1] = c.xmm[0];  // 00273559 movaps xmm1, xmm0
        SetLow8(c.edx, (c.eax & 0xFF));  // 0027355C mov dl, al
    }
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 0027355E inc al
    c.esi = c.esi + 0xCu;  // 00273560 add esi, 0x0C
    if ((c.eax & 0xFF) < 0xA2u) goto loc_00273530;  // 00273565 jb 0x00273530
    SetLow8(c.eax, (c.edx & 0xFF));  // 00273567 mov al, dl
loc_00273569:
    c.ecx = (c.eax & 0xFF);  // 00273569 movzx ecx, al
    Push(c, c.ecx);  // 0027356C push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0027356D mov ecx, [esp+0x28]
    c.edx = 0u;  // 00273571 xor edx, edx
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00273575 setnz dl
    c.eax = c.edi;  // 00273578 mov eax, edi
    c.edx = c.edx + 0xBAu;  // 0027357A add edx, 0xBA
    Push(c, c.edx);  // 00273580 push edx
    CallAt(c, 0x002A80B0, 0x00273586);  // 00273581 call 0x002A80B0
    c.eax = R32(c.esp + 0x28u);  // 00273586 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x73Cu)));  // 0027358A mov cl, byte ptr [eax+0x73C]
    W8(c.edi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 00273590 mov byte ptr [edi+0x05], cl
    c.edx = R32(c.ebx + 0x24u);  // 00273593 mov edx, [ebx+0x24]
    c.edx = uint32_t(int32_t(c.edx) >> 20u);  // 00273596 sar edx, 0x14
    W8(c.edi, uint8_t(0x0u));  // 00273599 mov byte ptr [edi], 0x00
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1Fu);  // 0027359C and dl, 0x1F
    W8(c.edi + 0x2u, uint8_t((c.edx & 0xFF)));  // 0027359F mov byte ptr [edi+0x02], dl
    W32(c.edi + 0x1A4u, R32(c.edi + 0x1A4u) | 0x1u);  // 002735A2 or dword ptr [edi+0x1A4], 0x01
    c.eax = uint32_t(sse_cvtt(F(c.ebx)));  // 002735A9 cvttss2si eax, [ebx]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002735AD cvtsi2ss xmm0, eax
    W32(c.ebx, c.xmm[0].u[0]);  // 002735B1 movss [ebx], xmm0
    c.ecx = uint32_t(sse_cvtt(F(c.ebx + 0x4u)));  // 002735B5 cvttss2si ecx, [ebx+0x04]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002735BA cvtsi2ss xmm0, ecx
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002735BE movss [ebx+0x04], xmm0
    c.edx = uint32_t(sse_cvtt(F(c.ebx + 0x8u)));  // 002735C3 cvttss2si edx, [ebx+0x08]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002735C8 cvtsi2ss xmm0, edx
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002735CC movss [ebx+0x08], xmm0
    c.eax = R32(c.ebx);  // 002735D1 mov eax, [ebx]
    W32(c.edi + 0x20u, c.eax);  // 002735D3 mov [edi+0x20], eax
    c.ecx = R32(c.ebx + 0x4u);  // 002735D6 mov ecx, [ebx+0x04]
    W32(c.edi + 0x24u, c.ecx);  // 002735D9 mov [edi+0x24], ecx
    c.edx = R32(c.ebx + 0x8u);  // 002735DC mov edx, [ebx+0x08]
    W32(c.edi + 0x28u, c.edx);  // 002735DF mov [edi+0x28], edx
    W32(c.edi + 0x34u, c.xmm[2].u[0]);  // 002735E2 movss [edi+0x34], xmm2
    W32(c.edi + 0x30u, c.xmm[2].u[0]);  // 002735E7 movss [edi+0x30], xmm2
    W32(c.edi + 0x2Cu, c.xmm[2].u[0]);  // 002735EC movss [edi+0x2C], xmm2
    c.eax = 0u;  // 002735F1 xor eax, eax
    W32(c.edi + 0x14u, c.eax);  // 002735F3 mov [edi+0x14], eax
    W32(c.edi + 0x18u, c.eax);  // 002735F6 mov [edi+0x18], eax
    W32(c.edi + 0x1Cu, c.eax);  // 002735F9 mov [edi+0x1C], eax
    c.ecx = R32(c.ebx);  // 002735FC mov ecx, [ebx]
    W32(c.edi + 0x140u, c.ecx);  // 002735FE mov [edi+0x140], ecx
    c.edx = R32(c.ebx + 0x4u);  // 00273604 mov edx, [ebx+0x04]
    W32(c.edi + 0x144u, c.edx);  // 00273607 mov [edi+0x144], edx
    c.ecx = R32(c.ebx + 0x8u);  // 0027360D mov ecx, [ebx+0x08]
    W32(c.edi + 0x148u, c.ecx);  // 00273610 mov [edi+0x148], ecx
    c.ecx = c.ebx;  // 00273616 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00273618 mov esi, [ecx]
    c.edx = c.edi + 0x60u;  // 0027361A lea edx, [edi+0x60]
    W32(c.edx, c.esi);  // 0027361D mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0027361F mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00273622 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 00273625 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 00273628 mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 0027362B mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0027362E mov [edx+0x0C], ecx
    c.ecx = R32(c.edi + 0x35Cu);  // 00273631 mov ecx, [edi+0x35C]
    c.esp = c.esp + 0x8u;  // 00273637 add esp, 0x08
    if (c.ecx == c.eax) goto loc_00273775;  // 0027363C jz 0x00273775
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00273642 movaps xmm0, [ebx+0x10]
    LoadSS(c, 1, R32(0x83100Cu));  // 00273646 movss xmm1, dword ptr [0x0083100C]
    c.esi = R32(0x82E29Cu);  // 0027364E mov esi, [0x0082E29C]
    c.edx = c.ebx;  // 00273654 mov edx, ebx
    c.eax = R32(c.edx);  // 00273656 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00273658 mov ecx, [edx+0x04]
    W32(c.esp + 0x50u, c.eax);  // 0027365B mov [esp+0x50], eax
    c.eax = R32(c.edx + 0x8u);  // 0027365F mov eax, [edx+0x08]
    Push(c, 0x0u);  // 00273662 push 0x00
    W32(c.esp + 0x58u, c.ecx);  // 00273664 mov [esp+0x58], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00273668 mov ecx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 0027366B mov [esp+0x5C], eax
    c.eax = R32(c.edx);  // 0027366F mov eax, [edx]
    Push(c, 0x0u);  // 00273671 push 0x00
    W32(c.esp + 0x64u, c.ecx);  // 00273673 mov [esp+0x64], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00273677 mov ecx, [edx+0x04]
    W32(c.esp + 0x38u, c.eax);  // 0027367A mov [esp+0x38], eax
    c.eax = R32(c.edx + 0x8u);  // 0027367E mov eax, [edx+0x08]
    Push(c, 0x0u);  // 00273681 push 0x00
    W32(c.esp + 0x40u, c.ecx);  // 00273683 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00273687 mov ecx, [edx+0x0C]
    c.edx = R32(0x82E298u);  // 0027368A mov edx, [0x0082E298]
    Push(c, 0x0u);  // 00273690 push 0x00
    W32(c.esp + 0x48u, c.eax);  // 00273692 mov [esp+0x48], eax
    c.eax = R32(0x82E290u);  // 00273696 mov eax, [0x0082E290]
    W32(c.esp + 0x4Cu, c.ecx);  // 0027369B mov [esp+0x4C], ecx
    c.ecx = R32(0x82E294u);  // 0027369F mov ecx, [0x0082E294]
    Push(c, 0x0u);  // 002736A5 push 0x00
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002736A7 shufps xmm1, xmm1, 0x00
    MulPS(c.xmm[0], c.xmm[1]);  // 002736AB mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002736AE movaps xmm1, [esp+0x44]
    Push(c, 0x11u);  // 002736B3 push 0x11
    W32(c.esp + 0x48u, c.eax);  // 002736B5 mov [esp+0x48], eax
    W32(c.esp + 0x58u, c.eax);  // 002736B9 mov [esp+0x58], eax
    c.eax = R32(c.edi + 0x224u);  // 002736BD mov eax, [edi+0x224]
    Push(c, c.eax);  // 002736C3 push eax
    W32(c.esp + 0x54u, c.edx);  // 002736C4 mov [esp+0x54], edx
    W32(c.esp + 0x64u, c.edx);  // 002736C8 mov [esp+0x64], edx
    c.edx = c.esp + 0x7Cu;  // 002736CC lea edx, [esp+0x7C]
    Push(c, c.edx);  // 002736D0 push edx
    c.eax = c.esp + 0x50u;  // 002736D1 lea eax, [esp+0x50]
    W32(c.esp + 0x54u, c.ecx);  // 002736D5 mov [esp+0x54], ecx
    W32(c.esp + 0x64u, c.ecx);  // 002736D9 mov [esp+0x64], ecx
    Push(c, c.eax);  // 002736DD push eax
    c.ecx = c.esp + 0x64u;  // 002736DE lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 002736E2 push ecx
    Push(c, c.ebx);  // 002736E3 push ebx
    AddPS(c.xmm[0], c.xmm[1]);  // 002736E4 addps xmm0, xmm1
    c.ebx = c.esp + 0x7Cu;  // 002736E7 lea ebx, [esp+0x7C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002736EB movaps [esp+0x8C], xmm0
    W32(c.esp + 0x68u, c.esi);  // 002736F3 mov [esp+0x68], esi
    W32(c.esp + 0x78u, c.esi);  // 002736F7 mov [esp+0x78], esi
    CallAt(c, 0x002E9AF0, 0x00273700);  // 002736FB call 0x002E9AF0
    c.ecx = R32(c.edi + 0x2B0u);  // 00273700 mov ecx, [edi+0x2B0]
    c.eax = c.ecx;  // 00273706 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00273708 and eax, 0xFFF
    c.esp = c.esp + 0x2Cu;  // 0027370D add esp, 0x2C
    c.edx = 0u;  // 00273710 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027372E;  // 00273717 jnl 0x0027372E
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00273719 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00273720 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0027372E;  // 00273725 jnz 0x0027372E
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00273727 mov edx, [eax*8+0x97A968]
loc_0027372E:
    c.eax = R32(c.edi + 0x36Cu);  // 0027372E mov eax, [edi+0x36C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00273734 mov ecx, [esp+0x1C]
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x364u)));  // 00273738 cvtsi2ss xmm0, [edi+0x364]
    Push(c, c.eax);  // 00273740 push eax
    Push(c, c.ecx);  // 00273741 push ecx
    c.esp = c.esp - 0xCu;  // 00273742 sub esp, 0x0C
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00273745 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x360u)));  // 0027374B cvtsi2ss xmm0, [edi+0x360]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00273753 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x35Cu)));  // 00273759 cvtsi2ss xmm0, [edi+0x35C]
    W32(c.esp, c.xmm[0].u[0]);  // 00273761 movss [esp], xmm0
    Push(c, c.edx);  // 00273766 push edx
    c.edx = c.esp + 0x78u;  // 00273767 lea edx, [esp+0x78]
    Push(c, c.edi);  // 0027376B push edi
    Push(c, c.edx);  // 0027376C push edx
    CallAt(c, 0x00268E60, 0x00273772);  // 0027376D call 0x00268E60
    c.esp = c.esp + 0x20u;  // 00273772 add esp, 0x20
loc_00273775:
    CallAt(c, 0x002D7FE0, 0x0027377A);  // 00273775 call 0x002D7FE0
loc_0027377A:
    c.edi = Pop(c);  // 0027377A pop edi
    c.esi = Pop(c);  // 0027377B pop esi
    c.ebx = Pop(c);  // 0027377C pop ebx
    c.esp = c.ebp;  // 0027377D mov esp, ebp
    c.ebp = Pop(c);  // 0027377F pop ebp
    return Ret(c);  // 00273780 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0026B960) { decomp::G_MoverPush(ctx); }
DECOMP_FUNC(00273200) { decomp::G_MissileImpact(ctx); }
