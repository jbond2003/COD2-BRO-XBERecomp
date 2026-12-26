// game / actor, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// Path_StartLookahead (00213850): (the path, a point) a path's first lookahead: the distance along its segments, the first corner or the end within reach, kept with Path_SetLookaheadFromPoint or Path_RefreshLookahead
void Path_StartLookahead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.xmm[0] = X86Xmm{};  // 00213850 xorps xmm0, xmm0
    c.esp = c.esp - 0x34u;  // 00213853 sub esp, 0x34
    Push(c, c.esi);  // 00213856 push esi
    c.esi = c.eax;  // 00213857 mov esi, eax
    LoadSS(c, 1, R32(c.esi + 0x3B0u));  // 00213859 movss xmm1, dword ptr [esi+0x3B0]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00213864 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.edi);  // 00213868 push edi
    if (!EvenParity(ua & ub)) {  // 00213869 jp 0x0021387A
        Push(c, 0x0u);  // 0021386B push 0x00
        c.edi = c.ebx;  // 0021386D mov edi, ebx
        CallAt(c, 0x00212780, 0x00213874);  // 0021386F call 0x00212780
        c.edi = Pop(c);  // 00213874 pop edi
        c.esi = Pop(c);  // 00213875 pop esi
        c.esp = c.esp + 0x34u;  // 00213876 add esp, 0x34
        return Ret(c);  // 00213879 ret
    }
    LoadSS(c, 1, R32(c.esi + 0x3D0u));  // 0021387A movss xmm1, dword ptr [esi+0x3D0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 00213882 subss xmm1, [ebx+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00213887 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3B4u));  // 0021388D movss xmm0, dword ptr [esi+0x3B4]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00213895 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x39Cu));  // 0021389B movss xmm0, dword ptr [esi+0x39C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002138A3 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3A0u));  // 002138A9 movss xmm0, dword ptr [esi+0x3A0]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002138B1 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3CCu));  // 002138B7 movss xmm0, dword ptr [esi+0x3CC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 002138BF subss xmm0, [ebx]
    c.xmm[2] = c.xmm[1];  // 002138C3 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002138C6 mulss xmm2, xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002138CA movss [esp+0x30], xmm1
    c.xmm[1] = c.xmm[0];  // 002138D0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002138D3 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002138D7 addss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002138DB movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002138E1 fld [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002138E5 movss [esp+0x2C], xmm0
    CallAt(c, 0x0033ACF4, 0x002138F0);  // 002138EB call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 002138F0 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002138F4 fld [esp+0x20]
    FstpF(c, c.esp + 0x10u);  // 002138F8 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002138FC fld [0x0083EAFC]
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 00213902 movss xmm3, dword ptr [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 00213908 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0021390C fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0021390E fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00213910 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00213914 jnp 0x00213933
        LoadSS(c, 0, R32(0x83EB20u));  // 00213916 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 0021391E divss xmm0, xmm3
        c.xmm[1] = c.xmm[0];  // 00213922 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 00213925 mulss xmm1, [esp+0x2C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0021392B mulss xmm0, [esp+0x30]
        goto loc_0021393F;  // 00213931 jmp 0x0021393F
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00213933 movss xmm0, dword ptr [esp+0x30]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00213939 movss xmm1, dword ptr [esp+0x2C]
loc_0021393F:
    LoadSS(c, 5, R32(c.esp + 0x34u));  // 0021393F movss xmm5, dword ptr [esp+0x34]
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 00213945 movss xmm6, dword ptr [esp+0x38]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x386u)))));  // 0021394B movsx ecx, word ptr [esi+0x386]
    Push(c, c.ebp);  // 00213952 push ebp
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x380u)))));  // 00213953 movsx ebp, word ptr [esi+0x380]
    c.xmm[2] = c.xmm[0];  // 0021395A movaps xmm2, xmm0
    c.xmm[4] = c.xmm[1];  // 0021395D movaps xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00213960 mulss xmm0, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00213964 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00213968 addss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0021396C mulss xmm2, xmm5
    c.ebp = c.ebp - 0x2u;  // 00213970 sub ebp, 0x02
    ua = c.ebp; ub = c.ecx;
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 00213975 mulss xmm4, xmm6
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00213979 movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 0021397F xorps xmm0, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 00213982 subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00213986 mulss xmm2, xmm3
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0021398A movss [esp+0x10], xmm0
    c.eax = 0x1u;  // 00213990 mov eax, 0x01
    if (int32_t(ua) < int32_t(ub)) goto loc_00213DEA;  // 00213995 jl 0x00213DEA
    c.ecx = c.ebp;  // 0021399B mov ecx, ebp
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0021399D imul ecx, ecx, 0x1C
    c.edi = c.ecx + c.esi * 1 + 0xCu;  // 002139A0 lea edi, [ecx+esi*1+0x0C]
    goto loc_002139C0;  // 002139A4 jmp 0x002139C0
loc_002139A6:
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 002139A6 movss xmm2, dword ptr [esp+0x2C]
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 002139AC movss xmm6, dword ptr [esp+0x3C]
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 002139B2 movss xmm5, dword ptr [esp+0x38]
    goto loc_002139C0;  // 002139B8 jmp 0x002139C0
loc_002139C0:
    ua = c.eax;
    LoadSS(c, 3, R32(c.edi - 0xCu));  // 002139C2 movss xmm3, dword ptr [edi-0x0C]
    LoadSS(c, 1, R32(c.edi - 0x8u));  // 002139C7 movss xmm1, dword ptr [edi-0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ebx);  // 002139CC subss xmm3, [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 002139D0 subss xmm1, [ebx+0x04]
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 002139D5 movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002139DB movss [esp+0x34], xmm1
    if (ua == 0) {  // 002139E1 jnz 0x002139EA
        LoadSS(c, 0, R32(c.edi + 0x8u));  // 002139E3 movss xmm0, dword ptr [edi+0x08]
        goto loc_002139F2;  // 002139E8 jmp 0x002139F2
    }
    LoadSS(c, 0, R32(c.esi + 0x3C8u));  // 002139EA movss xmm0, dword ptr [esi+0x3C8]
loc_002139F2:
    LoadSS(c, 4, R32(c.edi + 0x4u));  // 002139F2 movss xmm4, dword ptr [edi+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002139F7 movss [esp+0x14], xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002139FD mulss xmm4, xmm3
    c.xmm[0] = c.xmm[1];  // 00213A01 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi));  // 00213A04 mulss xmm0, [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 00213A08 subss xmm0, xmm4
    LoadSS(c, 4, R32(c.edi + 0x4u));  // 00213A0C movss xmm4, dword ptr [edi+0x04]
    c.xmm[7] = c.xmm[6];  // 00213A11 movaps xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edi));  // 00213A14 mulss xmm7, [edi]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00213A18 mulss xmm4, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[4].f[0];  // 00213A1C subss xmm7, xmm4
    c.xmm[4] = X86Xmm{};  // 00213A20 xorps xmm4, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 00213A23 mulss xmm7, xmm0
    if (c.xmm[7].f[0] > c.xmm[4].f[0]) {  // 00213A2A jbe 0x00213A33
        c.eax = 0x1u;  // 00213A2C mov eax, 0x01
        goto loc_00213A35;  // 00213A31 jmp 0x00213A35
    }
    c.eax = 0u;  // 00213A33 xor eax, eax
loc_00213A35:
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00213A35 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00213A3B mov edx, [esp+0x28]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00213A3F and edx, 0x7FFFFFFF
    ua = c.eax;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00213A47 mulss xmm1, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00213A4B mulss xmm3, xmm6
    W32(c.esp + 0x1Cu, c.edx);  // 00213A4F mov [esp+0x1C], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00213A53 subss xmm1, xmm3
    if (ua != 0) {  // 00213A57 jz 0x00213A69
        c.xmm[0] = c.xmm[1];  // 00213A59 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00213A5C mulss xmm0, xmm2
        if (c.xmm[4].f[0] > c.xmm[0].f[0]) goto loc_00213B66;  // 00213A63 jnbe 0x00213B66
    }
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00213A69 movss xmm2, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 00213A6F movss xmm3, dword ptr [esp+0x20]
    c.xmm[0] = c.xmm[2];  // 00213A75 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00213A78 mulss xmm0, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00213A7E addss xmm0, [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00213A87 movss [esp+0x0C], xmm0
    if (fa >= fb) {  // 00213A8D jb 0x00213A9C
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 00213A92 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00213CD6;  // 00213A96 jp 0x00213CD6
    }
    x87_push(c, double(F(c.esp + 0x34u)));  // 00213A9C fld [esp+0x34]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00213AA0 movss [esp+0x2C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00213AA6 fmul [esp+0x34]
    x87_push(c, double(F(c.esp + 0x30u)));  // 00213AAA fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00213AAE fmul [esp+0x30]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00213AB2 faddp st1, st0
    FstpF(c, c.esp + 0x18u);  // 00213AB4 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00213AB8 fld [esp+0x18]
    CallAt(c, 0x0033ACF4, 0x00213AC1);  // 00213ABC call 0x0033ACF4
    FstpF(c, c.esp + 0x18u);  // 00213AC1 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00213AC5 fld [esp+0x18]
    FstpF(c, c.esp + 0x18u);  // 00213AC9 fstp [esp+0x18]
    x87_push(c, double(F(0x83EAFCu)));  // 00213ACD fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00213AD3 fld [esp+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00213AD7 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00213AD9 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00213ADB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00213ADF jnp 0x00213B00
        LoadSS(c, 0, R32(0x83EB20u));  // 00213AE1 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x18u);  // 00213AE9 divss xmm0, [esp+0x18]
        c.xmm[1] = c.xmm[0];  // 00213AEF movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 00213AF2 mulss xmm1, [esp+0x30]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00213AF8 mulss xmm0, [esp+0x34]
        goto loc_00213B0C;  // 00213AFE jmp 0x00213B0C
    }
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00213B00 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00213B06 movss xmm0, dword ptr [esp+0x34]
loc_00213B0C:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00213B0C mulss xmm0, [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 00213B12 mulss xmm1, [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00213B18 addss xmm0, xmm1
    if (c.xmm[0].f[0] >= F(c.esp + 0x24u)) {  // 00213B21 jb 0x00213B35
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00213B23 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 00213B29 movss xmm0, dword ptr [esp+0x0C]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00213B2F movss [esp+0x10], xmm0
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x386u)))));  // 00213B35 movsx ecx, word ptr [esi+0x386]
    c.ebp = c.ebp - 1u;  // 00213B3C dec ebp
    c.edi = c.edi - 0x1Cu;  // 00213B3D sub edi, 0x1C
    c.eax = 0u;  // 00213B40 xor eax, eax
    if (int32_t(c.ebp) >= int32_t(c.ecx)) goto loc_002139A6;  // 00213B44 jnl 0x002139A6
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00213B4A movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + 0xCu)));  // 00213B55 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00213DEA;  // 00213B59 jnp 0x00213DEA
    c.edi = c.ebx;  // 00213B5F mov edi, ebx
    goto loc_00213DA2;  // 00213B61 jmp 0x00213DA2
loc_00213B66:
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00213B66 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[0] = c.xmm[3];  // 00213B6C movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00213B6F mulss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00213B73 mulss xmm0, [esp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00213B79 subss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00213B7D divss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00213B81 addss xmm0, [esp+0x0C]
    if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) goto loc_00213CC2;  // 00213B8C jnb 0x00213CC2
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x386u)))));  // 00213B92 movsx eax, word ptr [esi+0x386]
    if (int32_t(c.ebp) <= int32_t(c.eax)) goto loc_00213CAA;  // 00213B9B jle 0x00213CAA
    c.edx = c.ebp;  // 00213BA1 mov edx, ebp
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x1Cu));  // 00213BA3 imul edx, edx, 0x1C
    c.eax = c.edx + c.esi * 1 + 0xCu;  // 00213BA6 lea eax, [edx+esi*1+0x0C]
    c.ebx = c.ebx;  // 00213BAA lea ebx, [ebx]
loc_00213BB0:
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x14u));  // 00213BB0 mulss xmm3, [esp+0x14]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0xCu));  // 00213BB6 addss xmm3, [esp+0x0C]
    fa = c.xmm[3].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00213BC1 movss [esp+0x0C], xmm3
    if (fa >= fb) goto loc_00213CAA;  // 00213BC7 jnb 0x00213CAA
    LoadSS(c, 3, R32(c.eax - 0x14u));  // 00213BCD movss xmm3, dword ptr [eax-0x14]
    LoadSS(c, 2, R32(c.eax - 0x28u));  // 00213BD2 movss xmm2, dword ptr [eax-0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 00213BD7 subss xmm2, [ebx]
    LoadSS(c, 7, R32(c.eax - 0x18u));  // 00213BDB movss xmm7, dword ptr [eax-0x18]
    c.eax = c.eax - 0x1Cu;  // 00213BE0 sub eax, 0x1C
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 00213BE3 mulss xmm7, xmm2
    c.xmm[4] = c.xmm[1];  // 00213BE7 movaps xmm4, xmm1
    LoadSS(c, 1, R32(c.eax - 0x8u));  // 00213BEA movss xmm1, dword ptr [eax-0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 00213BEF subss xmm1, [ebx+0x04]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 00213BF4 movss [esp+0x14], xmm3
    LoadSS(c, 3, R32(c.eax));  // 00213BFA movss xmm3, dword ptr [eax]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00213BFE mulss xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 00213C02 subss xmm3, xmm7
    LoadSS(c, 7, R32(c.eax));  // 00213C06 movss xmm7, dword ptr [eax]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 00213C0A mulss xmm7, xmm6
    LoadSS(c, 6, R32(c.eax + 0x4u));  // 00213C0E movss xmm6, dword ptr [eax+0x04]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 00213C13 mulss xmm6, xmm5
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[6].f[0];  // 00213C17 subss xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 00213C1B mulss xmm7, xmm3
    W32(c.esp + 0x2Cu, c.xmm[7].u[0]);  // 00213C1F movss [esp+0x2C], xmm7
    c.xmm[7] = X86Xmm{};  // 00213C25 xorps xmm7, xmm7
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 00213C28 movss xmm6, dword ptr [esp+0x2C]
    c.ebp = c.ebp - 1u;  // 00213C2E dec ebp
    if (c.xmm[6].f[0] > c.xmm[7].f[0]) {  // 00213C32 jbe 0x00213C3B
        c.ecx = 0x1u;  // 00213C34 mov ecx, 0x01
        goto loc_00213C3D;  // 00213C39 jmp 0x00213C3D
    }
    c.ecx = 0u;  // 00213C3B xor ecx, ecx
loc_00213C3D:
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00213C3D movss xmm6, dword ptr [esp+0x3C]
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 00213C43 movss [esp+0x28], xmm3
    c.edx = R32(c.esp + 0x28u);  // 00213C49 mov edx, [esp+0x28]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00213C4D and edx, 0x7FFFFFFF
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.edx);  // 00213C55 mov [esp+0x1C], edx
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 00213C59 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00213C5F mulss xmm1, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 00213C63 mulss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00213C67 subss xmm1, xmm2
    if (ua == 0) goto loc_00213C9B;  // 00213C6B jz 0x00213C9B
    c.xmm[2] = c.xmm[1];  // 00213C6D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 00213C70 mulss xmm2, xmm4
    if (!(c.xmm[7].f[0] > c.xmm[2].f[0])) goto loc_00213C9B;  // 00213C77 jbe 0x00213C9B
    c.xmm[0] = c.xmm[3];  // 00213C79 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00213C7C mulss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00213C80 mulss xmm0, [esp+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00213C86 subss xmm4, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 00213C8A divss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 00213C8E addss xmm0, [esp+0x0C]
    if (c.xmm[0].f[0] >= F(c.esp + 0x20u)) goto loc_00213CC2;  // 00213C99 jnb 0x00213CC2
loc_00213C9B:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x386u)))));  // 00213C9B movsx ecx, word ptr [esi+0x386]
    if (int32_t(c.ebp) > int32_t(c.ecx)) goto loc_00213BB0;  // 00213CA4 jnle 0x00213BB0
loc_00213CAA:
    LoadSS(c, 1, R32(0x830C1Cu));  // 00213CAA movss xmm1, dword ptr [0x00830C1C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00213CB5 jbe 0x00213CBA
        c.xmm[0] = c.xmm[1];  // 00213CB7 movaps xmm0, xmm1
    }
    W32(c.esi + 0x3B4u, c.xmm[0].u[0]);  // 00213CBA movss [esi+0x3B4], xmm0
loc_00213CC2:
    Push(c, 0x1u);  // 00213CC2 push 0x01
    Push(c, 0x0u);  // 00213CC4 push 0x00
    c.eax = c.ebx;  // 00213CC6 mov eax, ebx
    c.ecx = c.esi;  // 00213CC8 mov ecx, esi
    CallAt(c, 0x00212450, 0x00213CCF);  // 00213CCA call 0x00212450
    c.ebp = Pop(c);  // 00213CCF pop ebp
    c.edi = Pop(c);  // 00213CD0 pop edi
    c.esi = Pop(c);  // 00213CD1 pop esi
    c.esp = c.esp + 0x34u;  // 00213CD2 add esp, 0x34
    return Ret(c);  // 00213CD5 ret
loc_00213CD6:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00213CD6 subss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00213CDA divss xmm0, xmm2
    LoadSS(c, 2, R32(c.edi));  // 00213CDE movss xmm2, dword ptr [edi]
    c.xmm[1] = c.xmm[0];  // 00213CE2 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.edi - 0xCu));  // 00213CE5 movss xmm0, dword ptr [edi-0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213CEA mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00213CEE subss xmm0, xmm2
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 00213CF2 movss xmm2, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx);  // 00213CF7 subss xmm0, [ebx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213CFB mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.edi - 0x8u));  // 00213CFF movss xmm1, dword ptr [edi-0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00213D04 subss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 00213D08 subss xmm1, [ebx+0x04]
    c.xmm[2] = c.xmm[1];  // 00213D0D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213D10 mulss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00213D14 movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 00213D1A movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00213D1D mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00213D21 addss xmm2, xmm1
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00213D25 movss [esp+0x20], xmm2
    x87_push(c, double(F(c.esp + 0x20u)));  // 00213D2B fld [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00213D2F movss [esp+0x30], xmm0
    CallAt(c, 0x0033ACF4, 0x00213D3A);  // 00213D35 call 0x0033ACF4
    FstpF(c, c.esp + 0x2Cu);  // 00213D3A fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00213D3E fld [esp+0x2C]
    FstpF(c, c.esp + 0x20u);  // 00213D42 fstp [esp+0x20]
    x87_push(c, double(F(0x83EAFCu)));  // 00213D46 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x20u)));  // 00213D4C fld [esp+0x20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00213D50 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00213D52 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 00213D54 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00213D58 jnp 0x00213D79
        LoadSS(c, 0, R32(0x83EB20u));  // 00213D5A movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 00213D62 divss xmm0, [esp+0x20]
        c.xmm[1] = c.xmm[0];  // 00213D68 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 00213D6B mulss xmm1, [esp+0x30]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00213D71 mulss xmm0, [esp+0x34]
        goto loc_00213D85;  // 00213D77 jmp 0x00213D85
    }
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00213D79 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00213D7F movss xmm0, dword ptr [esp+0x34]
loc_00213D85:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 00213D85 mulss xmm1, [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00213D8B mulss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00213D91 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00213D95 movss xmm1, dword ptr [esp+0x24]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.edi = c.ebx;  // 00213D9E mov edi, ebx
    if (!(fa > fb)) goto loc_00213DEC;  // 00213DA0 jbe 0x00213DEC
loc_00213DA2:
    Push(c, 0x1u);  // 00213DA2 push 0x01
    CallAt(c, 0x00212780, 0x00213DA9);  // 00213DA4 call 0x00212780
    if ((uint32_t(R8(c.esi + 0x3BCu)) & 0x2u) != 0) goto loc_00213DF3;  // 00213DB0 jnz 0x00213DF3
    LoadSS(c, 1, R32(c.esi + 0x3B4u));  // 00213DB2 movss xmm1, dword ptr [esi+0x3B4]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00213DBA movss xmm0, dword ptr [esp+0x10]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00213DF3;  // 00213DC3 jbe 0x00213DF3
    LoadSS(c, 1, R32(0x830C1Cu));  // 00213DC5 movss xmm1, dword ptr [0x00830C1C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00213DD0 jbe 0x00213DDB
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00213DD2 movss [esp+0x10], xmm1
        c.xmm[0] = c.xmm[1];  // 00213DD8 movaps xmm0, xmm1
    }
    c.ebp = Pop(c);  // 00213DDB pop ebp
    c.edi = Pop(c);  // 00213DDC pop edi
    W32(c.esi + 0x3B4u, c.xmm[0].u[0]);  // 00213DDD movss [esi+0x3B4], xmm0
    c.esi = Pop(c);  // 00213DE5 pop esi
    c.esp = c.esp + 0x34u;  // 00213DE6 add esp, 0x34
    return Ret(c);  // 00213DE9 ret
loc_00213DEA:
    c.edi = c.ebx;  // 00213DEA mov edi, ebx
loc_00213DEC:
    Push(c, 0x0u);  // 00213DEC push 0x00
    CallAt(c, 0x00212780, 0x00213DF3);  // 00213DEE call 0x00212780
loc_00213DF3:
    c.ebp = Pop(c);  // 00213DF3 pop ebp
    c.edi = Pop(c);  // 00213DF4 pop edi
    c.esi = Pop(c);  // 00213DF5 pop esi
    c.esp = c.esp + 0x34u;  // 00213DF6 add esp, 0x34
    return Ret(c);  // 00213DF9 ret
}

// ActorMove_CheckGround (0020A8C0): an actor's ground check: a capsule trace down (against the box candidates gathered for the actor, or a plain trace), touched entities, the ground's normal and entity kept, walkable or not (0.7)
void ActorMove_CheckGround(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020A8C0 push ebp
    c.ebp = c.esp;  // 0020A8C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020A8C3 and esp, 0xFFFFFFF0
    c.eax = 0x18A4u;  // 0020A8C6 mov eax, 0x18A4
    CallAt(c, 0x001F0FB0, 0x0020A8D0);  // 0020A8CB call 0x001F0FB0
    c.xmm[4] = X86Xmm{};  // 0020A8D0 xorps xmm4, xmm4
    Push(c, c.ebx);  // 0020A8D3 push ebx
    Push(c, c.esi);  // 0020A8D4 push esi
    c.esi = R32(0x95F450u);  // 0020A8D5 mov esi, [0x0095F450]
    LoadSS(c, 0, R32(c.esi));  // 0020A8DB movss xmm0, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0020A8DF movss xmm1, dword ptr [esi+0x08]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0020A8E4 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0020A8EA movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0020A8EF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esi));  // 0020A8F5 movss xmm0, dword ptr [esi]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020A8F9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0020A8FF movss xmm0, dword ptr [esi+0x04]
    c.edx = 0u;  // 0020A904 xor edx, edx
    fa = c.xmm[4].f[0]; fb = F(c.esi + 0x18u);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020A90A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0020A910 movss xmm0, dword ptr [0x0083EC24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020A918 addss xmm1, xmm0
    Push(c, c.edi);  // 0020A91C push edi
    W32(c.esp + 0x80u, c.edx);  // 0020A91D mov [esp+0x80], edx
    W32(c.esp + 0x84u, c.edx);  // 0020A924 mov [esp+0x84], edx
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0020A92B movss [esp+0x48], xmm1
    if (!(fa >= fb)) goto loc_0020A940;  // 0020A931 jb 0x0020A940
    if (R32(c.esi + 0x20u) == c.edx) goto loc_0020A940;  // 0020A936 jz 0x0020A940
    LoadSS(c, 0, R32(0x83EB00u));  // 0020A938 movss xmm0, dword ptr [0x0083EB00]
loc_0020A940:
    c.ecx = R32(c.esi + 0x44u);  // 0020A940 mov ecx, [esi+0x44]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0020A943 movss xmm1, dword ptr [esi+0x08]
    c.eax = c.ecx;  // 0020A948 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0020A94A and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0020A954 subss xmm1, xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0020A958 movss [esp+0x28], xmm1
    if (int32_t(ua) >= int32_t(ub)) goto loc_0020ABB2;  // 0020A95E jnl 0x0020ABB2
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 0020A964 mov ebx, [eax*8+0x97A96C]
    c.edi = c.ecx;  // 0020A96B mov edi, ecx
    c.edi = c.edi >> 12u;  // 0020A96D shr edi, 0x0C
    if (c.edi != c.ebx) goto loc_0020ABB2;  // 0020A972 jnz 0x0020ABB2
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0020A978 mov ebx, [eax*8+0x97A968]
    if (c.ebx == c.edx) goto loc_0020ABB2;  // 0020A981 jz 0x0020ABB2
    if (R32(c.ebx + 0x450u) == c.edx) goto loc_0020ABB2;  // 0020A98D jz 0x0020ABB2
    if (R32(c.ebx + 0x454u) == c.edx) goto loc_0020ABB2;  // 0020A999 jz 0x0020ABB2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0020A99F movaps xmm2, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020A9A4 movaps xmm0, [esp+0x40]
    c.eax = c.esi + 0x70u;  // 0020A9A9 lea eax, [esi+0x70]
    c.ecx = c.eax;  // 0020A9AC mov ecx, eax
    c.edi = R32(c.ecx);  // 0020A9AE mov edi, [ecx]
    W32(c.esp + 0x30u, c.edi);  // 0020A9B0 mov [esp+0x30], edi
    c.edi = R32(c.ecx + 0x4u);  // 0020A9B4 mov edi, [ecx+0x04]
    W32(c.esp + 0x34u, c.edi);  // 0020A9B7 mov [esp+0x34], edi
    c.edi = R32(c.ecx + 0x8u);  // 0020A9BB mov edi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0020A9BE mov ecx, [ecx+0x0C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0020A9C1 mov [esp+0x3C], ecx
    c.ecx = R32(c.esi + 0x60u);  // 0020A9C5 mov ecx, [esi+0x60]
    W32(c.esp + 0x10u, c.ecx);  // 0020A9C8 mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0x64u);  // 0020A9CC mov ecx, [esi+0x64]
    W32(c.esp + 0x14u, c.ecx);  // 0020A9CF mov [esp+0x14], ecx
    c.ecx = R32(c.esi + 0x68u);  // 0020A9D3 mov ecx, [esi+0x68]
    c.xmm[1] = c.xmm[0];  // 0020A9D6 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 0020A9D9 maxps xmm0, xmm2
    W32(c.esp + 0x18u, c.ecx);  // 0020A9DC mov [esp+0x18], ecx
    c.ecx = R32(c.esi + 0x6Cu);  // 0020A9E0 mov ecx, [esi+0x6C]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 0020A9E3 minps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0020A9E6 movaps xmm2, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0020A9E9 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x1Cu, c.ecx);  // 0020A9F1 mov [esp+0x1C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0020A9F5 movaps xmm5, [esp+0x10]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0020A9FA shufps xmm0, xmm0, 0x00
    W32(c.esp + 0x38u, c.edi);  // 0020A9FE mov [esp+0x38], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020AA02 movaps xmm3, [esp+0x30]
    AddPS(c.xmm[5], c.xmm[3]);  // 0020AA07 addps xmm5, xmm3
    MulPS(c.xmm[5], c.xmm[0]);  // 0020AA0A mulps xmm5, xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020AA0D movaps xmm0, [eax]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0020AA10 subps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020AA13 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0020AA18 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0020AA1E movss xmm3, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 0020AA27 jbe 0x0020AA2C
        c.xmm[0] = c.xmm[3];  // 0020AA29 movaps xmm0, xmm3
    }
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0020AA2C movss [esp+0x18], xmm4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020AA32 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0020AA38 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020AA3E movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020AA44 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020AA49 subps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 0020AA4C movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 0020AA4F mulss xmm3, [0x0083EBA8]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0020AA57 movss [esp+0x18], xmm3
    { uint32_t ea = (uint32_t)(c.ebx + 0x440u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020AA5D movaps xmm3, [ebx+0x440]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0020AA64 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0020AA6A movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020AA70 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020AA76 movaps xmm0, [esp+0x10]
    AddPS(c.xmm[2], c.xmm[0]);  // 0020AA7B addps xmm2, xmm0
    { uint32_t ea = (uint32_t)(0x82E3C0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020AA7E movaps xmm0, [0x0082E3C0]
    c.edi = c.ebx + 0x440u;  // 0020AA85 lea edi, [ebx+0x440]
    c.eax = c.ebx + 0x430u;  // 0020AA8B lea eax, [ebx+0x430]
    c.xmm[4] = c.xmm[2];  // 0020AA91 movaps xmm4, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a - b; } }  // 0020AA94 subps xmm4, xmm3
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0020AA97 movaps xmm3, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 0020AA9A subps xmm3, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 0020AA9D maxps xmm3, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[3].u[i] = sse_cmp(c.xmm[3].f[i], v.f[i], 1); }  // 0020AAA0 cmpps xmm3, xmm0, 0x01
    { c.ecx = (uint32_t)((c.xmm[3].u[0] >> 31) | (c.xmm[3].u[1] >> 31) << 1 | (c.xmm[3].u[2] >> 31) << 2 | (c.xmm[3].u[3] >> 31) << 3); }  // 0020AAA4 movmskps ecx, xmm3
    c.ecx = c.ecx & 0x7u;  // 0020AAA7 and ecx, 0x07
    ua = (c.ecx & 0xFF); ub = 0x7u;
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020AAAD movaps [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020AAB2 movaps [esp+0x10], xmm2
    if (ua != ub) {  // 0020AAB7 jz 0x0020AB1A
        if ((uint32_t(R8(0x98F190u)) & 0x1u) == 0) {  // 0020AAC0 jnz 0x0020AAE4
            c.ecx = R32(0x98F190u);  // 0020AAC2 mov ecx, [0x0098F190]
            LoadSS(c, 0, R32(0x83EC30u));  // 0020AAC8 movss xmm0, dword ptr [0x0083EC30]
            c.ecx = c.ecx | 0x1u;  // 0020AAD0 or ecx, 0x01
            { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0020AAD3 shufps xmm0, xmm0, 0x00
            W32(0x98F190u, c.ecx);  // 0020AAD7 mov [0x0098F190], ecx
            { uint32_t ea = (uint32_t)(0x98F180u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020AADD movaps [0x0098F180], xmm0
        }
        c.edx = R32(c.ebx + 0x454u);  // 0020AAE4 mov edx, [ebx+0x454]
        { uint32_t ea = (uint32_t)(0x98F180u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0020AAEA subps xmm1, [0x0098F180]
        c.ecx = R32(c.ebx + 0x450u);  // 0020AAF1 mov ecx, [ebx+0x450]
        Push(c, c.edx);  // 0020AAF7 push edx
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0020AAF8 movups [eax], xmm1
        { uint32_t ea = (uint32_t)(0x98F180u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020AAFB movaps xmm0, [0x0098F180]
        Push(c, c.ecx);  // 0020AB02 push ecx
        AddPS(c.xmm[2], c.xmm[0]);  // 0020AB03 addps xmm2, xmm0
        Push(c, c.eax);  // 0020AB06 push eax
        { uint32_t ea = (uint32_t)(c.edi); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0020AB07 movups [edi], xmm2
        CallAt(c, 0x002CB0F0, 0x0020AB0F);  // 0020AB0A call 0x002CB0F0
        c.esi = R32(0x95F450u);  // 0020AB0F mov esi, [0x0095F450]
        c.esp = c.esp + 0xCu;  // 0020AB15 add esp, 0x0C
        c.edx = 0u;  // 0020AB18 xor edx, edx
    }
    W32(c.esp + 0x18A4u, c.edx);  // 0020AB1A mov [esp+0x18A4], edx
    W32(c.esp + 0x894u, c.edx);  // 0020AB21 mov [esp+0x894], edx
    c.eax = c.esp + 0x8A0u;  // 0020AB28 lea eax, [esp+0x8A0]
    W32(c.esp + 0x18A0u, c.eax);  // 0020AB2F mov [esp+0x18A0], eax
    c.eax = R32(c.ebx + 0x450u);  // 0020AB36 mov eax, [ebx+0x450]
    c.edx = c.esp + 0x8A0u;  // 0020AB3C lea edx, [esp+0x8A0]
    Push(c, c.edx);  // 0020AB43 push edx
    Push(c, c.eax);  // 0020AB44 push eax
    c.ecx = c.esp + 0x98u;  // 0020AB45 lea ecx, [esp+0x98]
    W32(c.esp + 0x898u, c.ecx);  // 0020AB4C mov [esp+0x898], ecx
    c.ecx = R32(0x98A54Cu);  // 0020AB53 mov ecx, [0x0098A54C]
    Push(c, c.ecx);  // 0020AB59 push ecx
    c.ecx = R32(c.ebx + 0x454u);  // 0020AB5A mov ecx, [ebx+0x454]
    c.edx = c.esp + 0x1Cu;  // 0020AB60 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0020AB64 push edx
    c.eax = c.esp + 0x40u;  // 0020AB65 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0020AB69 push eax
    c.eax = c.esp + 0xA4u;  // 0020AB6A lea eax, [esp+0xA4]
    CallAt(c, 0x002C6630, 0x0020AB76);  // 0020AB71 call 0x002C6630
    c.ecx = R32(0x98A54Cu);  // 0020AB76 mov ecx, [0x0098A54C]
    c.edx = R32(c.esi + 0x44u);  // 0020AB7C mov edx, [esi+0x44]
    Push(c, c.ecx);  // 0020AB7F push ecx
    Push(c, c.edx);  // 0020AB80 push edx
    c.eax = c.esp + 0x3Cu;  // 0020AB81 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0020AB85 push eax
    c.ecx = c.esi + 0x70u;  // 0020AB86 lea ecx, [esi+0x70]
    Push(c, c.ecx);  // 0020AB89 push ecx
    c.esi = c.esi + 0x60u;  // 0020AB8A add esi, 0x60
    Push(c, c.esi);  // 0020AB8D push esi
    c.edx = c.esp + 0x68u;  // 0020AB8E lea edx, [esp+0x68]
    Push(c, c.edx);  // 0020AB92 push edx
    c.eax = c.esp + 0x7Cu;  // 0020AB93 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0020AB97 push eax
    c.ecx = c.esp + 0xC0u;  // 0020AB98 lea ecx, [esp+0xC0]
    Push(c, c.ecx);  // 0020AB9F push ecx
    c.edx = c.esp + 0x8D4u;  // 0020ABA0 lea edx, [esp+0x8D4]
    Push(c, c.edx);  // 0020ABA7 push edx
    CallAt(c, 0x002E95B0, 0x0020ABAD);  // 0020ABA8 call 0x002E95B0
    c.esp = c.esp + 0x38u;  // 0020ABAD add esp, 0x38
    goto loc_0020ABDD;  // 0020ABB0 jmp 0x0020ABDD
loc_0020ABB2:
    c.eax = R32(0x98A54Cu);  // 0020ABB2 mov eax, [0x0098A54C]
    Push(c, c.edx);  // 0020ABB7 push edx
    Push(c, c.edx);  // 0020ABB8 push edx
    Push(c, c.edx);  // 0020ABB9 push edx
    Push(c, c.edx);  // 0020ABBA push edx
    Push(c, 0x1u);  // 0020ABBB push 0x01
    Push(c, c.eax);  // 0020ABBD push eax
    Push(c, c.ecx);  // 0020ABBE push ecx
    c.ecx = c.esp + 0x3Cu;  // 0020ABBF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0020ABC3 push ecx
    c.edx = c.esi + 0x70u;  // 0020ABC4 lea edx, [esi+0x70]
    Push(c, c.edx);  // 0020ABC7 push edx
    c.esi = c.esi + 0x60u;  // 0020ABC8 add esi, 0x60
    c.eax = c.esp + 0x74u;  // 0020ABCB lea eax, [esp+0x74]
    Push(c, c.esi);  // 0020ABCF push esi
    Push(c, c.eax);  // 0020ABD0 push eax
    c.ebx = c.esp + 0x6Cu;  // 0020ABD1 lea ebx, [esp+0x6C]
    CallAt(c, 0x002E9AF0, 0x0020ABDA);  // 0020ABD5 call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 0020ABDA add esp, 0x2C
loc_0020ABDD:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Du)));  // 0020ABDD mov al, byte ptr [esp+0x8D]
    ua = (c.eax & 0xFF);
    c.ecx = 0x10u;  // 0020ABE6 mov ecx, 0x10
    c.esi = c.esp + 0x50u;  // 0020ABEB lea esi, [esp+0x50]
    c.edi = 0x98A4F0u;  // 0020ABEF mov edi, 0x98A4F0
    x86_rep_movs(c, kernel::g_base, 4);  // 0020ABF4 rep movsd
    if (ua == 0) goto loc_0020ACF0;  // 0020ABF6 jz 0x0020ACF0
    if ((R32(c.esp + 0x78u) & 0x2000000u) != 0) {  // 0020AC04 jz 0x0020AC6A
        c.ecx = R32(c.esp + 0x80u);  // 0020AC06 mov ecx, [esp+0x80]
        Push(c, c.ecx);  // 0020AC0D push ecx
        CallAt(c, 0x001FE370, 0x0020AC13);  // 0020AC0E call 0x001FE370
        c.ecx = R32(0x98A54Cu);  // 0020AC13 mov ecx, [0x0098A54C]
        c.eax = R32(0x95F450u);  // 0020AC19 mov eax, [0x0095F450]
        Push(c, 0x0u);  // 0020AC1E push 0x00
        Push(c, 0x0u);  // 0020AC20 push 0x00
        Push(c, 0x0u);  // 0020AC22 push 0x00
        Push(c, 0x0u);  // 0020AC24 push 0x00
        Push(c, 0x1u);  // 0020AC26 push 0x01
        c.ecx = c.ecx & 0xFDFFFFFFu;  // 0020AC28 and ecx, 0xFDFFFFFF
        Push(c, c.ecx);  // 0020AC2E push ecx
        W32(0x98A54Cu, c.ecx);  // 0020AC2F mov [0x0098A54C], ecx
        c.edx = R32(c.eax + 0x44u);  // 0020AC35 mov edx, [eax+0x44]
        Push(c, c.edx);  // 0020AC38 push edx
        c.edx = c.esp + 0x40u;  // 0020AC39 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0020AC3D push edx
        c.ecx = c.eax + 0x70u;  // 0020AC3E lea ecx, [eax+0x70]
        Push(c, c.ecx);  // 0020AC41 push ecx
        c.eax = c.eax + 0x60u;  // 0020AC42 add eax, 0x60
        Push(c, c.eax);  // 0020AC45 push eax
        c.edx = c.esp + 0x7Cu;  // 0020AC46 lea edx, [esp+0x7C]
        Push(c, c.edx);  // 0020AC4A push edx
        c.ebx = c.esp + 0x70u;  // 0020AC4B lea ebx, [esp+0x70]
        CallAt(c, 0x002E9AF0, 0x0020AC54);  // 0020AC4F call 0x002E9AF0
        c.ecx = 0x10u;  // 0020AC54 mov ecx, 0x10
        c.esi = c.esp + 0x80u;  // 0020AC59 lea esi, [esp+0x80]
        c.edi = 0x98A4F0u;  // 0020AC60 mov edi, 0x98A4F0
        c.esp = c.esp + 0x30u;  // 0020AC65 add esp, 0x30
        x86_rep_movs(c, kernel::g_base, 4);  // 0020AC68 rep movsd
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Du)));  // 0020AC6A mov al, byte ptr [esp+0x8D]
    if ((c.eax & 0xFF) == 0) goto loc_0020ACF0;  // 0020AC73 jz 0x0020ACF0
    c.ebx = R32(0x95F450u);  // 0020AC75 mov ebx, [0x0095F450]
    c.ecx = R32(0x98A54Cu);  // 0020AC7B mov ecx, [0x0098A54C]
    c.eax = R32(c.ebx + 0x44u);  // 0020AC81 mov eax, [ebx+0x44]
    Push(c, 0x0u);  // 0020AC84 push 0x00
    Push(c, 0x0u);  // 0020AC86 push 0x00
    Push(c, 0x0u);  // 0020AC88 push 0x00
    Push(c, 0x0u);  // 0020AC8A push 0x00
    Push(c, 0x1u);  // 0020AC8C push 0x01
    Push(c, c.ecx);  // 0020AC8E push ecx
    Push(c, c.eax);  // 0020AC8F push eax
    c.edx = c.esp + 0x3Cu;  // 0020AC90 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0020AC94 push edx
    c.eax = c.ebx + 0x70u;  // 0020AC95 lea eax, [ebx+0x70]
    Push(c, c.eax);  // 0020AC98 push eax
    c.ecx = c.ebx + 0x60u;  // 0020AC99 lea ecx, [ebx+0x60]
    Push(c, c.ecx);  // 0020AC9C push ecx
    c.edx = c.esp + 0x78u;  // 0020AC9D lea edx, [esp+0x78]
    Push(c, c.edx);  // 0020ACA1 push edx
    CallAt(c, 0x002E9AF0, 0x0020ACA7);  // 0020ACA2 call 0x002E9AF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB9u)));  // 0020ACA7 mov al, byte ptr [esp+0xB9]
    c.esp = c.esp + 0x2Cu;  // 0020ACAE add esp, 0x2C
    ua = (c.eax & 0xFF);
    c.ecx = 0x10u;  // 0020ACB3 mov ecx, 0x10
    c.esi = c.esp + 0x50u;  // 0020ACB8 lea esi, [esp+0x50]
    c.edi = 0x98A4F0u;  // 0020ACBC mov edi, 0x98A4F0
    x86_rep_movs(c, kernel::g_base, 4);  // 0020ACC1 rep movsd
    if (ua == 0) goto loc_0020ACF0;  // 0020ACC3 jz 0x0020ACF0
    c.eax = R32(c.esp + 0x80u);  // 0020ACC5 mov eax, [esp+0x80]
    c.ecx = R32(0x95F450u);  // 0020ACCC mov ecx, [0x0095F450]
    W32(c.ecx + 0x20u, c.eax);  // 0020ACD2 mov [ecx+0x20], eax
    W32(0x98A4E8u, 0x0u);  // 0020ACD5 mov dword ptr [0x0098A4E8], 0x00
    W32(0x98A4E4u, 0x1u);  // 0020ACDF mov dword ptr [0x0098A4E4], 0x01
    c.edi = Pop(c);  // 0020ACE9 pop edi
    c.esi = Pop(c);  // 0020ACEA pop esi
    c.ebx = Pop(c);  // 0020ACEB pop ebx
    c.esp = c.ebp;  // 0020ACEC mov esp, ebp
    c.ebp = Pop(c);  // 0020ACEE pop ebp
    return Ret(c);  // 0020ACEF ret
loc_0020ACF0:
    x87_push(c, double(F(c.esp + 0x70u)));  // 0020ACF0 fld [esp+0x70]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0020ACF4 fld [0x0083EB10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020ACFA fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020ACFC fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0020ACFE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020AD02 jp 0x0020AD20
        c.edx = R32(0x95F450u);  // 0020AD04 mov edx, [0x0095F450]
        c.eax = 0u;  // 0020AD0A xor eax, eax
        W32(c.edx + 0x20u, c.eax);  // 0020AD0C mov [edx+0x20], eax
        W32(0x98A4E8u, c.eax);  // 0020AD0F mov [0x0098A4E8], eax
        W32(0x98A4E4u, c.eax);  // 0020AD14 mov [0x0098A4E4], eax
        c.edi = Pop(c);  // 0020AD19 pop edi
        c.esi = Pop(c);  // 0020AD1A pop esi
        c.ebx = Pop(c);  // 0020AD1B pop ebx
        c.esp = c.ebp;  // 0020AD1C mov esp, ebp
        c.ebp = Pop(c);  // 0020AD1E pop ebp
        return Ret(c);  // 0020AD1F ret
    }
    c.ecx = R32(0x95F450u);  // 0020AD20 mov ecx, [0x0095F450]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0020AD26 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[0] = X86Xmm{};  // 0020AD2B xorps xmm0, xmm0
    LoadSS(c, 3, R32(c.esp + 0x68u));  // 0020AD2E movss xmm3, dword ptr [esp+0x68]
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 0020AD34 movss xmm2, dword ptr [esp+0x60]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0020AD3D movss xmm1, dword ptr [esp+0x64]
    if (!(fa > fb)) goto loc_0020AD86;  // 0020AD43 jbe 0x0020AD86
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 0020AD45 movss xmm4, dword ptr [ecx+0x10]
    LoadSS(c, 5, R32(c.ecx + 0x14u));  // 0020AD4A movss xmm5, dword ptr [ecx+0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0020AD4F mulss xmm5, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0020AD53 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0020AD57 addss xmm4, xmm5
    c.xmm[5] = c.xmm[3];  // 0020AD5B movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx + 0x18u));  // 0020AD5E mulss xmm5, [ecx+0x18]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0020AD63 addss xmm4, xmm5
    if (!(c.xmm[4].f[0] > F(0x83EB98u))) goto loc_0020AD86;  // 0020AD6E jbe 0x0020AD86
    c.eax = 0u;  // 0020AD70 xor eax, eax
    W32(c.ecx + 0x20u, c.eax);  // 0020AD72 mov [ecx+0x20], eax
    W32(0x98A4E8u, c.eax);  // 0020AD75 mov [0x0098A4E8], eax
    W32(0x98A4E4u, c.eax);  // 0020AD7A mov [0x0098A4E4], eax
    c.edi = Pop(c);  // 0020AD7F pop edi
    c.esi = Pop(c);  // 0020AD80 pop esi
    c.ebx = Pop(c);  // 0020AD81 pop ebx
    c.esp = c.ebp;  // 0020AD82 mov esp, ebp
    c.ebp = Pop(c);  // 0020AD84 pop ebp
    return Ret(c);  // 0020AD85 ret
loc_0020AD86:
    LoadSS(c, 4, R32(0x83ED28u));  // 0020AD86 movss xmm4, dword ptr [0x0083ED28]
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) {  // 0020AD91 jbe 0x0020AE01
        c.eax = 0u;  // 0020AD93 xor eax, eax
        W32(c.ecx + 0x20u, c.eax);  // 0020AD95 mov [ecx+0x20], eax
        W32(0x98A4E8u, 0x1u);  // 0020AD98 mov dword ptr [0x0098A4E8], 0x01
        W32(0x98A4E4u, c.eax);  // 0020ADA2 mov [0x0098A4E4], eax
        if (R32(c.ecx + 0x10Cu) != c.eax) goto loc_0020AE38;  // 0020ADAD jnz 0x0020AE38
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0020ADB6 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020ADBA jp 0x0020ADC5
            SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0020ADBF lahf
            if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020AE38;  // 0020ADC3 jnp 0x0020AE38
        }
        c.eax = R32(c.esp + 0x80u);  // 0020ADC5 mov eax, [esp+0x80]
        W32(c.ecx + 0x10Cu, c.eax);  // 0020ADCC mov [ecx+0x10C], eax
        c.edx = R32(c.ecx);  // 0020ADD2 mov edx, [ecx]
        W32(c.ecx + 0x110u, c.edx);  // 0020ADD4 mov [ecx+0x110], edx
        c.eax = R32(c.ecx + 0x4u);  // 0020ADDA mov eax, [ecx+0x04]
        W32(c.ecx + 0x114u, c.eax);  // 0020ADDD mov [ecx+0x114], eax
        W32(c.ecx + 0x118u, c.xmm[2].u[0]);  // 0020ADE3 movss [ecx+0x118], xmm2
        W32(c.ecx + 0x11Cu, c.xmm[1].u[0]);  // 0020ADEB movss [ecx+0x11C], xmm1
        W8(c.ecx + 0x120u, uint8_t(0x0u));  // 0020ADF3 mov byte ptr [ecx+0x120], 0x00
        c.edi = Pop(c);  // 0020ADFA pop edi
        c.esi = Pop(c);  // 0020ADFB pop esi
        c.ebx = Pop(c);  // 0020ADFC pop ebx
        c.esp = c.ebp;  // 0020ADFD mov esp, ebp
        c.ebp = Pop(c);  // 0020ADFF pop ebp
        return Ret(c);  // 0020AE00 ret
    }
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0020AE01 movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0020AE06 movss xmm0, dword ptr [esp+0x58]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0020AE0F jbe 0x0020AE16
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0020AE11 movss [ecx+0x08], xmm0
    }
    c.eax = 0x1u;  // 0020AE16 mov eax, 0x01
    W32(0x98A4E8u, c.eax);  // 0020AE1B mov [0x0098A4E8], eax
    W32(0x98A4E4u, c.eax);  // 0020AE20 mov [0x0098A4E4], eax
    c.eax = R32(c.esp + 0x80u);  // 0020AE25 mov eax, [esp+0x80]
    Push(c, c.eax);  // 0020AE2C push eax
    W32(c.ecx + 0x20u, c.eax);  // 0020AE2D mov [ecx+0x20], eax
    CallAt(c, 0x001FE370, 0x0020AE35);  // 0020AE30 call 0x001FE370
    c.esp = c.esp + 0x4u;  // 0020AE35 add esp, 0x04
loc_0020AE38:
    c.edi = Pop(c);  // 0020AE38 pop edi
    c.esi = Pop(c);  // 0020AE39 pop esi
    c.ebx = Pop(c);  // 0020AE3A pop ebx
    c.esp = c.ebp;  // 0020AE3B mov esp, ebp
    c.ebp = Pop(c);  // 0020AE3D pop ebp
    return Ret(c);  // 0020AE3E ret
}

// Actor_UpdateLookAt (002067B0): an actor's head turn: the yaw and pitch from his eyes to what he looks at, limits, the speed of the turn by time, then the four look anims' weights on his tree
void Actor_UpdateLookAt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(c.ebx + 0x204u);  // 002067B0 mov eax, [ebx+0x204]
    c.esp = c.esp - 0x20u;  // 002067B6 sub esp, 0x20
    Push(c, c.ebp);  // 002067B9 push ebp
    c.ebp = 0u;  // 002067BA xor ebp, ebp
    if (c.eax == 0) goto loc_00206DAF;  // 002067BE jz 0x00206DAF
    c.eax = R32(c.ebx + 0x1E8u);  // 002067C4 mov eax, [ebx+0x1E8]
    ua = c.eax;
    c.xmm[1] = X86Xmm{};  // 002067CC xorps xmm1, xmm1
    if (ua == 0) goto loc_002067F3;  // 002067CF jz 0x002067F3
    LoadSS(c, 0, R32(c.ebx + 0x208u));  // 002067D1 movss xmm0, dword ptr [ebx+0x208]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002067DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002067F3;  // 002067E0 jnp 0x002067F3
    LoadSS(c, 0, R32(c.ebx + 0x20Cu));  // 002067E2 movss xmm0, dword ptr [ebx+0x20C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002067ED lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206808;  // 002067F1 jp 0x00206808
loc_002067F3:
    LoadSS(c, 0, R32(c.ebx + 0x1F8u));  // 002067F3 movss xmm0, dword ptr [ebx+0x1F8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002067FE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206DAF;  // 00206802 jnp 0x00206DAF
loc_00206808:
    c.eax = R32(c.ebx + 0x21Cu);  // 00206808 mov eax, [ebx+0x21C]
    ua = c.eax; ub = R32(0x98540Cu);
    c.eax = c.eax - R32(0x98540Cu);  // 0020680E sub eax, [0x0098540C]
    if (int32_t(ua - ub) < 0) {  // 00206814 jns 0x00206818
        c.eax = 0u;  // 00206816 xor eax, eax
    }
    LoadSS(c, 0, R32(c.ebx + 0x20Cu));  // 00206818 movss xmm0, dword ptr [ebx+0x20C]
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00206820 cvtsi2ss xmm2, eax
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebx + 0x224u));  // 00206824 mulss xmm2, [ebx+0x224]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0020682C subss xmm0, xmm2
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00206833 movss [esp+0x04], xmm0
    if (!(fa > fb)) {  // 00206839 jnbe 0x00206848
        LoadSS(c, 1, R32(0x83EB60u));  // 0020683B movss xmm1, dword ptr [0x0083EB60]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0020684E;  // 00206846 jbe 0x0020684E
    }
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00206848 movss [esp+0x04], xmm1
loc_0020684E:
    c.eax = R32(c.ebx + 0x4u);  // 0020684E mov eax, [ebx+0x04]
    Push(c, c.esi);  // 00206851 push esi
    Push(c, c.edi);  // 00206852 push edi
    c.ecx = c.esp + 0x14u;  // 00206853 lea ecx, [esp+0x14]
    CallAt(c, 0x002066E0, 0x0020685C);  // 00206857 call 0x002066E0
    LoadSS(c, 0, R32(c.ebx + 0x1ECu));  // 0020685C movss xmm0, dword ptr [ebx+0x1EC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00206864 subss xmm0, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020686A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1F0u));  // 00206870 movss xmm0, dword ptr [ebx+0x1F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 00206878 subss xmm0, [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0020687E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x1F4u));  // 00206884 movss xmm0, dword ptr [ebx+0x1F4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0020688C subss xmm0, [esp+0x1C]
    c.edi = c.esp + 0x14u;  // 00206892 lea edi, [esp+0x14]
    c.esi = c.esp + 0x20u;  // 00206896 lea esi, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0020689A movss [esp+0x28], xmm0
    CallAt(c, 0x002A0850, 0x002068A5);  // 002068A0 call 0x002A0850
    c.eax = R32(c.ebx + 0x1E8u);  // 002068A5 mov eax, [ebx+0x1E8]
    ua = c.eax;
    c.xmm[7] = X86Xmm{};  // 002068AD xorps xmm7, xmm7
    if (ua == 0) goto loc_00206984;  // 002068B0 jz 0x00206984
    LoadSS(c, 0, R32(c.ebx + 0x208u));  // 002068B6 movss xmm0, dword ptr [ebx+0x208]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 002068C1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206984;  // 002068C5 jnp 0x00206984
    LoadSS(c, 0, R32(c.ebx + 0x20Cu));  // 002068CB movss xmm0, dword ptr [ebx+0x20C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 002068D6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206984;  // 002068DA jnp 0x00206984
    c.eax = R32(c.esp + 0x18u);  // 002068E0 mov eax, [esp+0x18]
    c.ecx = R32(c.ebx);  // 002068E4 mov ecx, [ebx]
    c.edx = R32(c.ecx + 0x154u);  // 002068E6 mov edx, [ecx+0x154]
    Push(c, c.eax);  // 002068EC push eax
    Push(c, c.edx);  // 002068ED push edx
    CallAt(c, 0x002974A0, 0x002068F3);  // 002068EE call 0x002974A0
    c.xmm[1] = X86Xmm{};  // 002068F3 xorps xmm1, xmm1
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002068F6 movss xmm2, dword ptr [esp+0x14]
    c.esp = c.esp + 0x8u;  // 002068FC add esp, 0x08
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002068FF subss xmm1, xmm2
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00206906 movss [esp+0x10], xmm0
    if (!(fa > fb)) goto loc_0020697A;  // 0020690C jbe 0x0020697A
    c.xmm[0] = c.xmm[1];  // 0020690E movaps xmm0, xmm1
loc_00206911:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00206911 movss [esp+0x10], xmm0
loc_00206917:
    c.xmm[7] = X86Xmm{};  // 00206917 xorps xmm7, xmm7
loc_0020691A:
    x87_push(c, double(F(c.esp + 0x10u)));  // 0020691A fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.ebx + 0x1F8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020691E fsub [ebx+0x1F8]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00206924 fst [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00206928 fabs
    x87_push(c, double(F(0x83EB20u)));  // 0020692A fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00206930 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00206932 fstp st0
    if (da > db) goto loc_00206AF6;  // 00206934 jnbe 0x00206AF6
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(c.ebx + 0x1FCu));  // 0020693D movss xmm3, dword ptr [ebx+0x1FC]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00206945 movss xmm2, dword ptr [esp+0x10]
    if (!(fa > fb)) {  // 0020694B jnbe 0x0020695F
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 00206950 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020698F;  // 00206954 jp 0x0020698F
        if (!(c.xmm[7].f[0] > c.xmm[2].f[0])) goto loc_00206A2B;  // 00206959 jbe 0x00206A2B
    }
    LoadSS(c, 6, R32(0x83EB34u));  // 0020695F movss xmm6, dword ptr [0x0083EB34]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00206967 mulss xmm3, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0020696B mulss xmm0, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0020696F mulss xmm2, xmm6
    c.ebp = 0x1u;  // 00206973 mov ebp, 0x01
    goto loc_00206997;  // 00206978 jmp 0x00206997
loc_0020697A:
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00206917;  // 0020697D jbe 0x00206917
    c.xmm[0] = c.xmm[2];  // 0020697F movaps xmm0, xmm2
    goto loc_00206911;  // 00206982 jmp 0x00206911
loc_00206984:
    c.xmm[0] = c.xmm[7];  // 00206984 movaps xmm0, xmm7
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00206987 movss [esp+0x10], xmm0
    goto loc_0020691A;  // 0020698D jmp 0x0020691A
loc_0020698F:
    LoadSS(c, 6, R32(0x83EB34u));  // 0020698F movss xmm6, dword ptr [0x0083EB34]
loc_00206997:
    if (!(c.xmm[7].f[0] > c.xmm[2].f[0])) goto loc_00206A33;  // 0020699A jbe 0x00206A33
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002069A0 movss xmm1, dword ptr [esp+0x30]
    c.xmm[4] = c.xmm[1];  // 002069A6 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EBA8u));  // 002069A9 mulss xmm4, [0x0083EBA8]
    c.xmm[5] = c.xmm[4];  // 002069B1 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002069B4 mulss xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002069B8 mulss xmm5, xmm6
    if (c.xmm[2].f[0] >= c.xmm[5].f[0]) {  // 002069BF jb 0x00206A16
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB98u));  // 002069C1 mulss xmm1, [0x0083EB98]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB20u));  // 002069C9 addss xmm1, [0x0083EB20]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002069D1 mulss xmm1, xmm3
        LoadSS(c, 3, R32(0x83ED10u));  // 002069D5 movss xmm3, dword ptr [0x0083ED10]
        if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 002069E0 jbe 0x002069EA
            c.xmm[1] = c.xmm[3];  // 002069E2 movaps xmm1, xmm3
            goto loc_00206AA1;  // 002069E5 jmp 0x00206AA1
        }
        c.xmm[3] = c.xmm[4];  // 002069EA movaps xmm3, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002069ED mulss xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002069F1 mulss xmm3, xmm6
        if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) goto loc_00206AA1;  // 002069F8 jbe 0x00206AA1
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[4].f[0];  // 002069FE divss xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 00206A02 mulss xmm2, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EBF8u);  // 00206A06 subss xmm2, [0x0083EBF8]
        c.xmm[1] = c.xmm[2];  // 00206A0E movaps xmm1, xmm2
        goto loc_00206AA1;  // 00206A11 jmp 0x00206AA1
    }
    LoadSS(c, 2, R32(c.ebx + 0x200u));  // 00206A16 movss xmm2, dword ptr [ebx+0x200]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00206A1E mulss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 00206A22 subss xmm3, xmm2
    c.xmm[1] = c.xmm[3];  // 00206A26 movaps xmm1, xmm3
    goto loc_00206AA1;  // 00206A29 jmp 0x00206AA1
loc_00206A2B:
    LoadSS(c, 6, R32(0x83EB34u));  // 00206A2B movss xmm6, dword ptr [0x0083EB34]
loc_00206A33:
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 00206A33 movss xmm5, dword ptr [esp+0x30]
    c.xmm[4] = c.xmm[5];  // 00206A39 movaps xmm4, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EBA8u));  // 00206A3C mulss xmm4, [0x0083EBA8]
    c.xmm[1] = c.xmm[4];  // 00206A44 movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00206A47 mulss xmm1, xmm3
    if (c.xmm[1].f[0] >= c.xmm[2].f[0]) {  // 00206A4E jb 0x00206A91
        c.xmm[1] = c.xmm[5];  // 00206A50 movaps xmm1, xmm5
        LoadSS(c, 5, R32(0x83EB98u));  // 00206A53 movss xmm5, dword ptr [0x0083EB98]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00206A5B mulss xmm1, xmm5
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00206A5F mulss xmm1, xmm3
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00206A63 subss xmm3, xmm1
        c.xmm[1] = c.xmm[3];  // 00206A67 movaps xmm1, xmm3
        if (c.xmm[5].f[0] > c.xmm[1].f[0]) {  // 00206A6D jbe 0x00206A74
            c.xmm[1] = c.xmm[5];  // 00206A6F movaps xmm1, xmm5
            goto loc_00206AA1;  // 00206A72 jmp 0x00206AA1
        }
        c.xmm[3] = c.xmm[4];  // 00206A74 movaps xmm3, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00206A77 mulss xmm3, xmm1
        if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_00206AA1;  // 00206A7E jbe 0x00206AA1
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[4].f[0];  // 00206A80 divss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBF8u));  // 00206A84 addss xmm2, [0x0083EBF8]
        c.xmm[1] = c.xmm[2];  // 00206A8C movaps xmm1, xmm2
        goto loc_00206AA1;  // 00206A8F jmp 0x00206AA1
    }
    LoadSS(c, 1, R32(c.ebx + 0x200u));  // 00206A91 movss xmm1, dword ptr [ebx+0x200]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00206A99 mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00206A9D addss xmm1, xmm3
loc_00206AA1:
    LoadSS(c, 2, R32(c.ebx + 0x200u));  // 00206AA1 movss xmm2, dword ptr [ebx+0x200]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83F15Cu));  // 00206AA9 mulss xmm2, [0x0083F15C]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00206AB4 jbe 0x00206AB9
        c.xmm[1] = c.xmm[2];  // 00206AB6 movaps xmm1, xmm2
    }
    if (c.ebp != 0) {  // 00206ABB jz 0x00206AC5
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 00206ABD mulss xmm1, xmm6
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00206AC1 mulss xmm0, xmm6
    }
    fa = c.xmm[0].f[0]; fb = F(c.ebx + 0x1F8u);
    W32(c.ebx + 0x1FCu, c.xmm[1].u[0]);  // 00206ACC movss [ebx+0x1FC], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 00206AD4 mulss xmm1, [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x1F8u));  // 00206ADA addss xmm1, [ebx+0x1F8]
    W32(c.ebx + 0x1F8u, c.xmm[1].u[0]);  // 00206AE2 movss [ebx+0x1F8], xmm1
    if (fa > fb) {  // 00206AEA jbe 0x00206AF1
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        goto loc_00206AF4;  // 00206AEF jmp 0x00206AF4
    }
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
loc_00206AF4:
    if (!(fa >= fb)) goto loc_00206B06;  // 00206AF4 jb 0x00206B06
loc_00206AF6:
    W32(c.ebx + 0x1F8u, c.xmm[0].u[0]);  // 00206AF6 movss [ebx+0x1F8], xmm0
    W32(c.ebx + 0x1FCu, c.xmm[7].u[0]);  // 00206AFE movss [ebx+0x1FC], xmm7
loc_00206B06:
    c.eax = R32(c.ebx);  // 00206B06 mov eax, [ebx]
    CallAt(c, 0x002C9780, 0x00206B0D);  // 00206B08 call 0x002C9780
    c.ecx = R32(0x98540Cu);  // 00206B0D mov ecx, [0x0098540C]
    c.esi = c.eax;  // 00206B13 mov esi, eax
    c.eax = R32(c.ebx + 0x21Cu);  // 00206B15 mov eax, [ebx+0x21C]
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 00206B1B sub eax, ecx
    if (int32_t(ua - ub) < 0) {  // 00206B1D jns 0x00206B21
        c.eax = 0u;  // 00206B1F xor eax, eax
    }
    LoadSS(c, 1, R32(c.ebx + 0x208u));  // 00206B21 movss xmm1, dword ptr [ebx+0x208]
    c.xmm[3] = X86Xmm{};  // 00206B29 xorps xmm3, xmm3
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00206B2C cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x220u));  // 00206B30 mulss xmm0, [ebx+0x220]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00206B38 subss xmm1, xmm0
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) {  // 00206B3F jbe 0x00206B46
        c.xmm[1] = c.xmm[3];  // 00206B41 movaps xmm1, xmm3
        goto loc_00206B56;  // 00206B44 jmp 0x00206B56
    }
    LoadSS(c, 0, R32(0x83EB60u));  // 00206B46 movss xmm0, dword ptr [0x0083EB60]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00206B56;  // 00206B51 jbe 0x00206B56
    c.xmm[1] = c.xmm[0];  // 00206B53 movaps xmm1, xmm0
loc_00206B56:
    LoadSS(c, 0, R32(c.ebx + 0x1F8u));  // 00206B56 movss xmm0, dword ptr [ebx+0x1F8]
    LoadSS(c, 2, R32(0x83EB34u));  // 00206B5E movss xmm2, dword ptr [0x0083EB34]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00206B66 divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00206B6A mulss xmm0, [0x0083EB24]
    LoadSS(c, 1, R32(0x83EB20u));  // 00206B72 movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00206B7D movss [esp+0x0C], xmm0
    if (fa > fb) {  // 00206B83 jbe 0x00206B8D
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00206B85 movss [esp+0x0C], xmm1
        goto loc_00206B98;  // 00206B8B jmp 0x00206B98
    }
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00206B9E;  // 00206B90 jbe 0x00206B9E
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00206B92 movss [esp+0x0C], xmm2
loc_00206B98:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00206B98 movss xmm0, dword ptr [esp+0x0C]
loc_00206B9E:
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00206BA1 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF4u));  // 00206BA7 mulss xmm1, [0x0083EAF4]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00206BAF movss [esp+0x30], xmm1
    if (!(fa > fb)) goto loc_00206C69;  // 00206BB5 jbe 0x00206C69
    c.ecx = uint32_t(R16(c.ebx + 0x218u));  // 00206BBB movzx ecx, word ptr [ebx+0x218]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 00206BC2 mov ax, word ptr [esi+ecx*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 00206BCA jz 0x00206BDF
        c.eax = (c.eax & 0xFFFF);  // 00206BCC movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00206BCF lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 00206BD2 shl eax, 0x04
        LoadSS(c, 2, R32(c.eax + 0x965D14u));  // 00206BD5 movss xmm2, dword ptr [eax+0x965D14]
        goto loc_00206BE2;  // 00206BDD jmp 0x00206BE2
    }
    c.xmm[2] = c.xmm[3];  // 00206BDF movaps xmm2, xmm3
loc_00206BE2:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00206BE5 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00206BE9 movss [esp+0x10], xmm2
    if (EvenParity(ua & ub)) {  // 00206BEF jnp 0x00206C2D
        x87_push(c, double(F(c.esp + 0xCu)));  // 00206BF1 fld [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 00206BF5 mov edx, [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206BF9 fsub [esp+0x10]
        Push(c, 0x0u);  // 00206BFD push 0x00
        Push(c, 0x0u);  // 00206BFF push 0x00
        Push(c, 0x0u);  // 00206C01 push 0x00
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00206C03 fabs
        Push(c, 0x3F800000u);  // 00206C05 push 0x3F800000
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206C0A fdivr [esp+0x40]
        Push(c, c.ecx);  // 00206C0E push ecx
        c.eax = c.ecx;  // 00206C0F mov eax, ecx
        FstpF(c, c.esp);  // 00206C11 fstp [esp]
        Push(c, c.edx);  // 00206C14 push edx
        Push(c, c.esi);  // 00206C15 push esi
        CallAt(c, 0x002CF090, 0x00206C1B);  // 00206C16 call 0x002CF090
        LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00206C1B movss xmm1, dword ptr [esp+0x4C]
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 00206C21 movss xmm0, dword ptr [esp+0x28]
        c.xmm[3] = X86Xmm{};  // 00206C27 xorps xmm3, xmm3
        c.esp = c.esp + 0x1Cu;  // 00206C2A add esp, 0x1C
    }
    c.ecx = uint32_t(R16(c.ebx + 0x214u));  // 00206C2D movzx ecx, word ptr [ebx+0x214]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 00206C34 mov ax, word ptr [esi+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_00206D38;  // 00206C3C jz 0x00206D38
    c.eax = (c.eax & 0xFFFF);  // 00206C42 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 00206C45 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 00206C48 shl eax, 0x04
    LoadSS(c, 2, R32(c.eax + 0x965D14u));  // 00206C4B movss xmm2, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 00206C56 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206D38;  // 00206C5A jnp 0x00206D38
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00206C60 divss xmm1, xmm2
    goto loc_00206D11;  // 00206C64 jmp 0x00206D11
loc_00206C69:
    c.ecx = uint32_t(R16(c.ebx + 0x214u));  // 00206C69 movzx ecx, word ptr [ebx+0x214]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 00206C70 mov ax, word ptr [esi+ecx*2+0x18]
    ua = (c.eax & 0xFFFF);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00206C78 mulss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00206C7C movaps xmm2, xmm0
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 00206C7F movss [esp+0x0C], xmm2
    if (ua != 0) {  // 00206C85 jz 0x00206C9A
        c.eax = (c.eax & 0xFFFF);  // 00206C87 movzx eax, ax
        c.edx = c.eax + c.eax * 2;  // 00206C8A lea edx, [eax+eax*2]
        c.edx = c.edx << 4u;  // 00206C8D shl edx, 0x04
        LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 00206C90 movss xmm0, dword ptr [edx+0x965D14]
        goto loc_00206C9D;  // 00206C98 jmp 0x00206C9D
    }
    c.xmm[0] = c.xmm[3];  // 00206C9A movaps xmm0, xmm3
loc_00206C9D:
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00206CA0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00206CA4 movss [esp+0x10], xmm0
    if (EvenParity(ua & ub)) {  // 00206CAA jnp 0x00206CE2
        x87_push(c, double(F(c.esp + 0xCu)));  // 00206CAC fld [esp+0x0C]
        c.eax = R32(c.esp + 0xCu);  // 00206CB0 mov eax, [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206CB4 fsub [esp+0x10]
        Push(c, 0x0u);  // 00206CB8 push 0x00
        Push(c, 0x0u);  // 00206CBA push 0x00
        Push(c, 0x0u);  // 00206CBC push 0x00
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00206CBE fabs
        Push(c, 0x3F800000u);  // 00206CC0 push 0x3F800000
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206CC5 fdivr [esp+0x40]
        Push(c, c.ecx);  // 00206CC9 push ecx
        FstpF(c, c.esp);  // 00206CCA fstp [esp]
        Push(c, c.eax);  // 00206CCD push eax
        Push(c, c.esi);  // 00206CCE push esi
        c.eax = c.ecx;  // 00206CCF mov eax, ecx
        CallAt(c, 0x002CF090, 0x00206CD6);  // 00206CD1 call 0x002CF090
        LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00206CD6 movss xmm1, dword ptr [esp+0x4C]
        c.xmm[3] = X86Xmm{};  // 00206CDC xorps xmm3, xmm3
        c.esp = c.esp + 0x1Cu;  // 00206CDF add esp, 0x1C
    }
    c.ecx = uint32_t(R16(c.ebx + 0x218u));  // 00206CE2 movzx ecx, word ptr [ebx+0x218]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 00206CE9 mov ax, word ptr [esi+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_00206D32;  // 00206CF1 jz 0x00206D32
    c.eax = (c.eax & 0xFFFF);  // 00206CF3 movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 00206CF6 lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 00206CF9 shl edx, 0x04
    LoadSS(c, 0, R32(c.edx + 0x965D14u));  // 00206CFC movss xmm0, dword ptr [edx+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 00206D07 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00206D32;  // 00206D0B jnp 0x00206D32
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00206D0D divss xmm1, xmm0
loc_00206D11:
    Push(c, 0x0u);  // 00206D11 push 0x00
    Push(c, 0x0u);  // 00206D13 push 0x00
    Push(c, 0x0u);  // 00206D15 push 0x00
    Push(c, 0x3F800000u);  // 00206D17 push 0x3F800000
    Push(c, c.ecx);  // 00206D1C push ecx
    W32(c.esp, c.xmm[1].u[0]);  // 00206D1D movss [esp], xmm1
    Push(c, 0x0u);  // 00206D22 push 0x00
    c.eax = c.ecx;  // 00206D24 mov eax, ecx
    Push(c, c.esi);  // 00206D26 push esi
    CallAt(c, 0x002CF090, 0x00206D2C);  // 00206D27 call 0x002CF090
    c.xmm[3] = X86Xmm{};  // 00206D2C xorps xmm3, xmm3
    c.esp = c.esp + 0x1Cu;  // 00206D2F add esp, 0x1C
loc_00206D32:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00206D32 movss xmm0, dword ptr [esp+0x0C]
loc_00206D38:
    c.ecx = uint32_t(R16(c.ebx + 0x210u));  // 00206D38 movzx ecx, word ptr [ebx+0x210]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 00206D3F mov ax, word ptr [esi+ecx*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 1, R32(0x83EB20u));  // 00206D47 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00206D4F subss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00206D53 movss [esp+0x0C], xmm1
    if (ua != 0) {  // 00206D59 jz 0x00206D6E
        c.eax = (c.eax & 0xFFFF);  // 00206D5B movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 00206D5E lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 00206D61 shl eax, 0x04
        LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 00206D64 movss xmm0, dword ptr [eax+0x965D14]
        goto loc_00206D71;  // 00206D6C jmp 0x00206D71
    }
    c.xmm[0] = c.xmm[3];  // 00206D6E movaps xmm0, xmm3
loc_00206D71:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00206D74 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00206D78 movss [esp+0x10], xmm0
    if (EvenParity(ua & ub)) {  // 00206D7E jnp 0x00206DAD
        x87_push(c, double(F(c.esp + 0xCu)));  // 00206D80 fld [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 00206D84 mov edx, [esp+0x0C]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206D88 fsub [esp+0x10]
        Push(c, 0x0u);  // 00206D8C push 0x00
        Push(c, 0x0u);  // 00206D8E push 0x00
        Push(c, 0x0u);  // 00206D90 push 0x00
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00206D92 fabs
        Push(c, 0x3F800000u);  // 00206D94 push 0x3F800000
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206D99 fdivr [esp+0x40]
        Push(c, c.ecx);  // 00206D9D push ecx
        c.eax = c.ecx;  // 00206D9E mov eax, ecx
        FstpF(c, c.esp);  // 00206DA0 fstp [esp]
        Push(c, c.edx);  // 00206DA3 push edx
        Push(c, c.esi);  // 00206DA4 push esi
        CallAt(c, 0x002CF090, 0x00206DAA);  // 00206DA5 call 0x002CF090
        c.esp = c.esp + 0x1Cu;  // 00206DAA add esp, 0x1C
    }
    c.edi = Pop(c);  // 00206DAD pop edi
    c.esi = Pop(c);  // 00206DAE pop esi
loc_00206DAF:
    c.ebp = Pop(c);  // 00206DAF pop ebp
    c.esp = c.esp + 0x20u;  // 00206DB0 add esp, 0x20
    return Ret(c);  // 00206DB3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00213850) { decomp::Path_StartLookahead(ctx); }
DECOMP_FUNC(0020A8C0) { decomp::ActorMove_CheckGround(ctx); }
DECOMP_FUNC(002067B0) { decomp::Actor_UpdateLookAt(ctx); }
