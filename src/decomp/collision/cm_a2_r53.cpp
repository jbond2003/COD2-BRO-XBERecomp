// collision / cm, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// PathNode_AdjustBadPlaceArc (002D0DB0): (an arc shaped bad place, a team mask, a step of +1 or -1) every path node link that enters the arc gets its count for these teams moved by the step
void PathNode_AdjustBadPlaceArc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x84u;  // 002D0DB0 sub esp, 0x84
    Push(c, c.ebp);  // 002D0DB6 push ebp
    c.ebp = R32(c.esp + 0x90u);  // 002D0DB7 mov ebp, [esp+0x90]
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002D0DBE movss xmm0, dword ptr [ebp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002D0DC3 mulss xmm0, [0x0083EDD8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002D0DCB movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 002D0DD1 mov eax, [esp+0x04]
    Push(c, c.esi);  // 002D0DD5 push esi
    Push(c, c.eax);  // 002D0DD6 push eax
    c.ecx = c.esp + 0xCu;  // 002D0DD7 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x18u;  // 002D0DDB lea eax, [esp+0x18]
    CallAt(c, 0x000110F0, 0x002D0DE4);  // 002D0DDF call 0x000110F0
    c.xmm[0] = X86Xmm{};  // 002D0DE4 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 002D0DE7 subss xmm0, [esp+0x0C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002D0DED movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 002D0DF3 movss xmm0, dword ptr [ebp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002D0DF8 mulss xmm0, [0x0083EDD8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D0E00 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 002D0E06 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002D0E0A push ecx
    c.ecx = c.esp + 0x10u;  // 002D0E0B lea ecx, [esp+0x10]
    c.eax = c.esp + 0x28u;  // 002D0E0F lea eax, [esp+0x28]
    CallAt(c, 0x000110F0, 0x002D0E18);  // 002D0E13 call 0x000110F0
    c.xmm[1] = X86Xmm{};  // 002D0E18 xorps xmm1, xmm1
    LoadSS(c, 4, R32(c.ebp));  // 002D0E1B movss xmm4, dword ptr [ebp]
    c.xmm[0] = c.xmm[1];  // 002D0E20 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 002D0E23 subss xmm0, [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002D0E29 mulss xmm4, xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002D0E2D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.ebp));  // 002D0E33 movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002D0E38 mulss xmm0, [esp+0x28]
    c.xmm[2] = c.xmm[1];  // 002D0E3E movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x10u);  // 002D0E41 subss xmm2, [esp+0x10]
    W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 002D0E47 movss [esp+0x80], xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebp + 0x4u));  // 002D0E50 mulss xmm2, [ebp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002D0E55 addss xmm0, xmm2
    c.xmm[3] = c.xmm[1];  // 002D0E59 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x3Cu);  // 002D0E5C subss xmm3, [esp+0x3C]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002D0E62 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 002D0E6B movss xmm0, dword ptr [ebp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x14u);  // 002D0E70 subss xmm0, [ebp+0x14]
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 002D0E75 movss [esp+0x3C], xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.ebp + 0x4u));  // 002D0E7B mulss xmm3, [ebp+0x04]
    c.esp = c.esp + 0x8u;  // 002D0E80 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002D0E86 addss xmm4, xmm3
    W32(c.esp + 0x38u, c.xmm[4].u[0]);  // 002D0E8A movss [esp+0x38], xmm4
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D0E90 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 002D0E96 jbe 0x002D0EA6
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002D0E98 addss xmm0, [0x0083EBCC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D0EA0 movss [esp+0x0C], xmm0
    }
    LoadSS(c, 1, R32(0x83EB60u));  // 002D0EA6 movss xmm1, dword ptr [0x0083EB60]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x2Cu, 0x1u);  // 002D0EB1 mov dword ptr [esp+0x2C], 0x01
    if (!(fa > fb)) {  // 002D0EB9 jnbe 0x002D0EC3
        W32(c.esp + 0x2Cu, 0x0u);  // 002D0EBB mov dword ptr [esp+0x2C], 0x00
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002D0EC3 mulss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebp + 0x14u));  // 002D0ECB addss xmm0, [ebp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002D0ED0 mulss xmm0, [0x0083EDD8]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002D0ED8 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 002D0EDE mov edx, [esp+0x08]
    Push(c, c.edx);  // 002D0EE2 push edx
    c.ecx = c.esp + 0x18u;  // 002D0EE3 lea ecx, [esp+0x18]
    c.eax = c.esp + 0x1Cu;  // 002D0EE7 lea eax, [esp+0x1C]
    CallAt(c, 0x000110F0, 0x002D0EF0);  // 002D0EEB call 0x000110F0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002D0EF0 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0EF4 fmul [0x0083ECF0]
    c.esp = c.esp + 0x4u;  // 002D0EFA add esp, 0x04
    CallAt(c, 0x0033AE60, 0x002D0F02);  // 002D0EFD call 0x0033AE60
    FstpF(c, c.esp + 0x8u);  // 002D0F02 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002D0F06 fld [esp+0x08]
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 002D0F0A movss xmm0, dword ptr [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F0F fdiv [esp+0x0C]
    c.edx = R32(c.esp + 0x90u);  // 002D0F13 mov edx, [esp+0x90]
    c.eax = R32(c.edx + 0x194u);  // 002D0F1A mov eax, [edx+0x194]
    c.ecx = R32(c.eax + 0xCu);  // 002D0F20 mov ecx, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 002D0F23 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D0F26 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 002D0F2A movss xmm0, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002D0F2F mulss xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002D0F33 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 002D0F39 movss xmm0, dword ptr [ebp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECF4u));  // 002D0F3E addss xmm0, [0x0083ECF4]
    c.xmm[2] = c.xmm[0];  // 002D0F46 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002D0F49 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 002D0F4D movss xmm0, dword ptr [ebp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 002D0F52 addss xmm0, [0x0083EBE8]
    c.esi = 0u;  // 002D0F5A xor esi, esi
    ua = c.ecx; ub = c.esi;
    c.xmm[3] = c.xmm[0];  // 002D0F5E movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002D0F61 mulss xmm3, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 002D0F65 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 002D0F6B movss [esp+0x4C], xmm2
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 002D0F71 movss [esp+0x5C], xmm3
    { uint32_t ea = (uint32_t)(0x83F00Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F77 fmul [0x0083F00C]
    { uint32_t ea = (uint32_t)(c.ebp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F7D fmul [ebp+0x0C]
    FstpF(c, c.esp + 0x10u);  // 002D0F80 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002D0F84 fld [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 002D0F88 mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F8C fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ebp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F90 fadd [ebp]
    FstpF(c, c.esp + 0x60u);  // 002D0F93 fstp [esp+0x60]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002D0F97 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F9B fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ebp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002D0F9F fadd [ebp+0x04]
    FstpF(c, c.esp + 0x64u);  // 002D0FA2 fstp [esp+0x64]
    if (int32_t(ua) <= int32_t(ub)) goto loc_002D144A;  // 002D0FA6 jle 0x002D144A
    Push(c, c.ebx);  // 002D0FAC push ebx
    c.ecx = c.edx + 0x8u;  // 002D0FAD lea ecx, [edx+0x08]
    Push(c, c.edi);  // 002D0FB0 push edi
    W32(c.esp + 0x10u, c.ecx);  // 002D0FB1 mov [esp+0x10], ecx
loc_002D0FB5:
    c.eax = R32(c.ecx);  // 002D0FB5 mov eax, [ecx]
    if (c.eax == c.esi) goto loc_002D1427;  // 002D0FB9 jz 0x002D1427
    c.eax = R32(c.eax + 0x4u);  // 002D0FBF mov eax, [eax+0x04]
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_002D1427;  // 002D0FC4 jle 0x002D1427
    W32(c.esp + 0x18u, c.esi);  // 002D0FCA mov [esp+0x18], esi
    W32(c.esp + 0x20u, c.eax);  // 002D0FCE mov [esp+0x20], eax
    goto loc_002D0FD6;  // 002D0FD2 jmp 0x002D0FD6
loc_002D0FD4:
    c.esi = 0u;  // 002D0FD4 xor esi, esi
loc_002D0FD6:
    c.edx = R32(c.ecx);  // 002D0FD6 mov edx, [ecx]
    c.edi = R32(c.edx + 0x10u);  // 002D0FD8 mov edi, [edx+0x10]
    c.eax = R32(c.esp + 0x18u);  // 002D0FDB mov eax, [esp+0x18]
    LoadSS(c, 0, R32(c.edi + c.eax * 1 + 0x44u));  // 002D0FDF movss xmm0, dword ptr [edi+eax*1+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 002D0FE5 subss xmm0, [ebp]
    LoadSS(c, 6, R32(c.edi + c.eax * 1 + 0x48u));  // 002D0FEA movss xmm6, dword ptr [edi+eax*1+0x48]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.ebp + 0x4u);  // 002D0FF0 subss xmm6, [ebp+0x04]
    LoadSS(c, 5, R32(c.edi + c.eax * 1 + 0x4Cu));  // 002D0FF5 movss xmm5, dword ptr [edi+eax*1+0x4C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.ebp + 0x8u);  // 002D0FFB subss xmm5, [ebp+0x08]
    c.edi = c.edi + c.eax;  // 002D1000 add edi, eax
    W32(c.esp + 0x48u, c.xmm[6].u[0]);  // 002D1002 movss [esp+0x48], xmm6
    c.xmm[1] = c.xmm[0];  // 002D1008 movaps xmm1, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[6].f[0]);  // 002D100B mulss xmm6, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D100F mulss xmm1, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 002D1013 addss xmm6, xmm1
    fa = c.xmm[6].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002D101A movss [esp+0x44], xmm0
    W32(c.esp + 0x4Cu, c.xmm[5].u[0]);  // 002D1020 movss [esp+0x4C], xmm5
    W32(c.esp + 0x78u, c.xmm[6].u[0]);  // 002D1026 movss [esp+0x78], xmm6
    if (fa >= fb) goto loc_002D1401;  // 002D102C jnb 0x002D1401
    c.xmm[0] = c.xmm[5];  // 002D1032 movaps xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D1035 mulss xmm0, xmm5
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002D1401;  // 002D103C jnb 0x002D1401
    ua = uint32_t(R16(c.edi + 0x62u)); ub = (c.esi & 0xFFFF);
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 002D1046 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x48u);  // 002D104C subss xmm1, [edi+0x48]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002D1051 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x44u);  // 002D1057 subss xmm0, [edi+0x44]
    c.xmm[4] = c.xmm[1];  // 002D105C movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002D105F mulss xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1063 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D1066 mulss xmm1, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002D106A addss xmm4, xmm1
    W32(c.esp + 0x58u, c.xmm[4].u[0]);  // 002D106E movss [esp+0x58], xmm4
    W32(c.esp + 0x2Cu, c.esi);  // 002D1074 mov [esp+0x2C], esi
    if (int16_t(ua) <= int16_t(ub)) goto loc_002D1401;  // 002D1078 jle 0x002D1401
    W32(c.esp + 0x14u, c.esi);  // 002D107E mov [esp+0x14], esi
    goto loc_002D10A0;  // 002D1082 jmp 0x002D10A0
loc_002D1084:
    LoadSS(c, 4, R32(c.esp + 0x58u));  // 002D1084 movss xmm4, dword ptr [esp+0x58]
    LoadSS(c, 6, R32(c.esp + 0x78u));  // 002D108A movss xmm6, dword ptr [esp+0x78]
    LoadSS(c, 5, R32(c.esp + 0x4Cu));  // 002D1090 movss xmm5, dword ptr [esp+0x4C]
    goto loc_002D10A0;  // 002D1096 jmp 0x002D10A0
loc_002D10A0:
    c.ebx = R32(c.edi + 0x64u);  // 002D10A0 mov ebx, [edi+0x64]
    c.edx = R32(c.esp + 0x14u);  // 002D10A3 mov edx, [esp+0x14]
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edx * 1)));  // 002D10A7 mov ax, word ptr [ebx+edx*1]
    c.ebx = c.ebx + c.edx;  // 002D10AB add ebx, edx
    if ((c.eax & 0xFFFF) != 0) {  // 002D10B0 jz 0x002D10B8
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002D10BC;  // 002D10B6 jnz 0x002D10BC
    }
    c.esi = 0u;  // 002D10B8 xor esi, esi
    goto loc_002D10EB;  // 002D10BA jmp 0x002D10EB
loc_002D10BC:
    c.edx = R32(c.esp + 0x98u);  // 002D10BC mov edx, [esp+0x98]
    c.ecx = 0u;  // 002D10C3 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002D10C5 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002D10C8 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002D10CC dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002D10CD movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 002D10D0 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 002D10D6 jnz 0x002D10DC
        c.esi = 0u;  // 002D10D8 xor esi, esi
        goto loc_002D10EB;  // 002D10DA jmp 0x002D10EB
    }
    c.edx = R32(c.ecx + 0x10u);  // 002D10DC mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002D10DF and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002D10E4 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 002D10E7 add eax, edx
    c.esi = c.eax;  // 002D10E9 mov esi, eax
loc_002D10EB:
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002D10EB movss xmm1, dword ptr [esi+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebp + 0x4u);  // 002D10F0 subss xmm1, [ebp+0x04]
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002D10F5 movss xmm0, dword ptr [esi+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp);  // 002D10FA subss xmm0, [ebp]
    LoadSS(c, 3, R32(c.esi + 0x4Cu));  // 002D10FF movss xmm3, dword ptr [esi+0x4C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ebp + 0x8u);  // 002D1104 subss xmm3, [ebp+0x08]
    c.xmm[2] = c.xmm[1];  // 002D1109 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D110C mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1110 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D1113 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002D1117 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x44u);  // 002D111D subss xmm0, [esi+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D1122 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 002D1126 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x48u);  // 002D112C subss xmm1, [esi+0x48]
    c.xmm[7] = c.xmm[1];  // 002D1131 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002D1134 mulss xmm7, xmm1
    c.xmm[1] = c.xmm[0];  // 002D1138 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D113B mulss xmm1, xmm0
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002D113F addss xmm7, xmm1
    if (c.xmm[7].f[0] > c.xmm[4].f[0]) goto loc_002D13D1;  // 002D1146 jnbe 0x002D13D1
    if (c.xmm[5].f[0] >= F(c.ebp + 0x10u)) {  // 002D1150 jb 0x002D1161
        if (c.xmm[3].f[0] >= F(c.ebp + 0x10u)) goto loc_002D13D1;  // 002D1156 jnb 0x002D13D1
        c.xmm[4] = X86Xmm{};  // 002D115C xorps xmm4, xmm4
        goto loc_002D117A;  // 002D115F jmp 0x002D117A
    }
    c.xmm[4] = X86Xmm{};  // 002D1161 xorps xmm4, xmm4
    c.xmm[0] = c.xmm[4];  // 002D1164 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x10u);  // 002D1167 subss xmm0, [ebp+0x10]
    if (!(c.xmm[0].f[0] >= c.xmm[5].f[0])) goto loc_002D117A;  // 002D116F jb 0x002D117A
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_002D13D1;  // 002D1174 jnb 0x002D13D1
loc_002D117A:
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 002D117A movss xmm3, dword ptr [esp+0x50]
    if (!(c.xmm[6].f[0] > c.xmm[3].f[0])) goto loc_002D12BD;  // 002D1183 jbe 0x002D12BD
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_002D12BD;  // 002D118C jbe 0x002D12BD
    LoadSS(c, 2, R32(c.esi + 0x4Cu));  // 002D1192 movss xmm2, dword ptr [esi+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x4Cu);  // 002D1197 subss xmm2, [edi+0x4C]
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002D119C movss xmm0, dword ptr [esi+0x44]
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002D11A1 movss xmm1, dword ptr [esi+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x44u);  // 002D11A6 subss xmm0, [edi+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x48u);  // 002D11AB subss xmm1, [edi+0x48]
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 002D11B0 movss [esp+0x90], xmm2
    c.xmm[5] = c.xmm[1];  // 002D11B9 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x48u));  // 002D11BC mulss xmm5, [esp+0x48]
    c.xmm[2] = c.xmm[0];  // 002D11C2 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 002D11C5 mulss xmm2, [esp+0x44]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 002D11CB addss xmm5, xmm2
    c.xmm[2] = c.xmm[4];  // 002D11CF movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 002D11D2 subss xmm2, xmm5
    fa = c.xmm[4].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 002D11D9 movss [esp+0x5C], xmm2
    if (fa >= fb) goto loc_002D13D1;  // 002D11DF jnb 0x002D13D1
    c.xmm[5] = c.xmm[0];  // 002D11E5 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002D11E8 mulss xmm5, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002D11EC mulss xmm1, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002D11F0 addss xmm1, xmm5
    c.xmm[0] = c.xmm[6];  // 002D11F4 movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002D11F7 subss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 002D11FB mulss xmm2, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D11FF mulss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002D1203 subss xmm2, xmm0
    fa = c.xmm[4].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 002D120A movss [esp+0x74], xmm1
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 002D1210 movss [esp+0x60], xmm2
    if (fa >= fb) goto loc_002D13D1;  // 002D1216 jnb 0x002D13D1
    x87_push(c, double(F(c.esp + 0x60u)));  // 002D121C fld [esp+0x60]
    CallAt(c, 0x0033ACF4, 0x002D1225);  // 002D1220 call 0x0033ACF4
    FstpF(c, c.esp + 0x24u);  // 002D1225 fstp [esp+0x24]
    x87_push(c, double(F(c.esp + 0x24u)));  // 002D1229 fld [esp+0x24]
    LoadSS(c, 3, R32(c.esp + 0x5Cu));  // 002D122D movss xmm3, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x74u));  // 002D1233 movss xmm2, dword ptr [esp+0x74]
    LoadSS(c, 4, R32(0x83EB20u));  // 002D1239 movss xmm4, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0x24u);  // 002D1241 fstp [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002D1245 movss xmm1, dword ptr [esp+0x24]
    c.xmm[0] = c.xmm[3];  // 002D124B movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002D124E subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002D1252 divss xmm0, xmm2
    if (c.xmm[0].f[0] >= c.xmm[4].f[0]) goto loc_002D13D1;  // 002D1259 jnb 0x002D13D1
    LoadSS(c, 5, R32(c.esp + 0x90u));  // 002D125F movss xmm5, dword ptr [esp+0x90]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002D1268 mulss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 002D126C addss xmm0, [esp+0x4C]
    c.xmm[6] = c.xmm[0];  // 002D1272 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002D1275 mulss xmm6, xmm0
    if (!(c.xmm[6].f[0] > F(c.esp + 0x30u))) goto loc_002D12BA;  // 002D127E jbe 0x002D12BA
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002D1280 addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002D1284 divss xmm1, xmm2
    if (c.xmm[1].f[0] >= c.xmm[4].f[0]) goto loc_002D13D1;  // 002D128B jnb 0x002D13D1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002D1291 mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x4Cu));  // 002D1295 addss xmm1, [esp+0x4C]
    c.xmm[2] = c.xmm[1];  // 002D129B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002D129E mulss xmm2, xmm1
    if (!(c.xmm[2].f[0] > F(c.esp + 0x30u))) goto loc_002D12BA;  // 002D12A7 jbe 0x002D12BA
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002D12A9 mulss xmm1, xmm0
    if (c.xmm[1].f[0] >= F(0x83EAFCu)) goto loc_002D13D1;  // 002D12B4 jnb 0x002D13D1
loc_002D12BA:
    c.xmm[4] = X86Xmm{};  // 002D12BA xorps xmm4, xmm4
loc_002D12BD:
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 002D12BD movss xmm0, dword ptr [ebp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002D12C5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002D12C9 jp 0x002D12E1
        LoadSS(c, 0, R32(c.ebp + 0x18u));  // 002D12CB movss xmm0, dword ptr [ebp+0x18]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EBCCu)));  // 002D12D7 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D1397;  // 002D12DB jnp 0x002D1397
    }
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 002D12E1 movss xmm6, dword ptr [esp+0x3C]
    LoadSS(c, 3, R32(c.esp + 0x38u));  // 002D12E7 movss xmm3, dword ptr [esp+0x38]
    LoadSS(c, 5, R32(c.esp + 0x80u));  // 002D12ED movss xmm5, dword ptr [esp+0x80]
    c.eax = R32(c.esp + 0x34u);  // 002D12F6 mov eax, [esp+0x34]
    ua = c.eax;
    LoadSS(c, 7, R32(c.esp + 0x40u));  // 002D12FC movss xmm7, dword ptr [esp+0x40]
    c.xmm[1] = c.xmm[3];  // 002D1302 movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x44u));  // 002D1305 mulss xmm1, [edi+0x44]
    c.xmm[0] = c.xmm[6];  // 002D130A movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x48u));  // 002D130D mulss xmm0, [edi+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002D1312 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002D1316 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x44u));  // 002D131C mulss xmm1, [edi+0x44]
    c.xmm[2] = c.xmm[5];  // 002D1321 movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.edi + 0x48u));  // 002D1324 mulss xmm2, [edi+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002D1329 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x48u));  // 002D132D movss xmm2, dword ptr [esi+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x84u);  // 002D1332 subss xmm1, [esp+0x84]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002D133B mulss xmm2, xmm6
    LoadSS(c, 6, R32(c.esi + 0x44u));  // 002D133F movss xmm6, dword ptr [esi+0x44]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002D1344 mulss xmm6, xmm3
    LoadSS(c, 3, R32(c.esi + 0x48u));  // 002D1348 movss xmm3, dword ptr [esi+0x48]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002D134D mulss xmm3, xmm5
    LoadSS(c, 5, R32(c.esi + 0x44u));  // 002D1351 movss xmm5, dword ptr [esi+0x44]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x28u));  // 002D1356 mulss xmm5, [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002D135C addss xmm2, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002D1360 addss xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x84u);  // 002D1364 subss xmm3, [esp+0x84]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002D136D subss xmm0, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 002D1371 subss xmm2, xmm7
    if (ua != 0) {  // 002D1375 jz 0x002D1383
        if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_002D138D;  // 002D137A jbe 0x002D138D
        if (c.xmm[4].f[0] > c.xmm[2].f[0]) goto loc_002D13D1;  // 002D137F jnbe 0x002D13D1
        goto loc_002D138D;  // 002D1381 jmp 0x002D138D
    }
    if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_002D1397;  // 002D1386 jbe 0x002D1397
    if (!(c.xmm[4].f[0] > c.xmm[2].f[0])) goto loc_002D1397;  // 002D138B jbe 0x002D1397
loc_002D138D:
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_002D1397;  // 002D1390 jbe 0x002D1397
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) goto loc_002D13D1;  // 002D1395 jnbe 0x002D13D1
loc_002D1397:
    c.ecx = 0u;  // 002D1397 xor ecx, ecx
    c.esp = c.esp;  // 002D1399 lea esp, [esp]
loc_002D13A0:
    c.edx = R32(c.esp + 0xA0u);  // 002D13A0 mov edx, [esp+0xA0]
    c.eax = 0x1u;  // 002D13A7 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002D13AC shl eax, cl
    if ((c.edx & c.eax) != 0) {  // 002D13B0 jz 0x002D13CB
        c.eax = uint32_t(R8(c.ecx + c.ebx * 1 + 0x4u));  // 002D13B2 movzx eax, byte ptr [ecx+ebx*1+0x04]
        c.eax = c.eax + R32(c.esp + 0xA4u);  // 002D13B7 add eax, [esp+0xA4]
        if (int32_t(c.eax) < 0) goto loc_002D13D1;  // 002D13BE js 0x002D13D1
        if (int32_t(c.eax) > int32_t(0xFFu)) goto loc_002D13D1;  // 002D13C5 jnle 0x002D13D1
        W8(c.ecx + c.ebx * 1 + 0x4u, uint8_t((c.eax & 0xFF)));  // 002D13C7 mov byte ptr [ecx+ebx*1+0x04], al
    }
    c.ecx = c.ecx + 1u;  // 002D13CB inc ecx
    if (c.ecx < 0x4u) goto loc_002D13A0;  // 002D13CF jb 0x002D13A0
loc_002D13D1:
    c.eax = R32(c.esp + 0x2Cu);  // 002D13D1 mov eax, [esp+0x2C]
    c.esi = R32(c.esp + 0x14u);  // 002D13D5 mov esi, [esp+0x14]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x62u)))));  // 002D13D9 movsx ecx, word ptr [edi+0x62]
    c.eax = c.eax + 1u;  // 002D13DD inc eax
    c.esi = c.esi + 0xCu;  // 002D13DE add esi, 0x0C
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.eax);  // 002D13E3 mov [esp+0x2C], eax
    W32(c.esp + 0x14u, c.esi);  // 002D13E7 mov [esp+0x14], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_002D1084;  // 002D13EB jl 0x002D1084
    LoadSS(c, 3, R32(c.esp + 0x64u));  // 002D13F1 movss xmm3, dword ptr [esp+0x64]
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 002D13F7 movss xmm2, dword ptr [esp+0x54]
    c.ecx = R32(c.esp + 0x10u);  // 002D13FD mov ecx, [esp+0x10]
loc_002D1401:
    c.edx = R32(c.esp + 0x18u);  // 002D1401 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x20u);  // 002D1405 mov eax, [esp+0x20]
    c.edx = c.edx + 0x80u;  // 002D1409 add edx, 0x80
    c.eax = c.eax - 1u;  // 002D140F dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.edx);  // 002D1410 mov [esp+0x18], edx
    W32(c.esp + 0x20u, c.eax);  // 002D1414 mov [esp+0x20], eax
    if (ua != 0) goto loc_002D0FD4;  // 002D1418 jnz 0x002D0FD4
    c.edx = R32(c.esp + 0x98u);  // 002D141E mov edx, [esp+0x98]
    c.esi = 0u;  // 002D1425 xor esi, esi
loc_002D1427:
    c.eax = R32(c.esp + 0x1Cu);  // 002D1427 mov eax, [esp+0x1C]
    c.edi = R32(c.edx + 0x194u);  // 002D142B mov edi, [edx+0x194]
    c.ebx = R32(c.edi + 0xCu);  // 002D1431 mov ebx, [edi+0x0C]
    c.eax = c.eax + 1u;  // 002D1434 inc eax
    c.ecx = c.ecx + 0x4u;  // 002D1435 add ecx, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.eax);  // 002D143A mov [esp+0x1C], eax
    W32(c.esp + 0x10u, c.ecx);  // 002D143E mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002D0FB5;  // 002D1442 jl 0x002D0FB5
    c.edi = Pop(c);  // 002D1448 pop edi
    c.ebx = Pop(c);  // 002D1449 pop ebx
loc_002D144A:
    c.esi = Pop(c);  // 002D144A pop esi
    c.ebp = Pop(c);  // 002D144B pop ebp
    c.esp = c.esp + 0x84u;  // 002D144C add esp, 0x84
    return Ret(c, 0x10);  // 002D1452 ret 0x10
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002D0DB0) { decomp::PathNode_AdjustBadPlaceArc(ctx); }
