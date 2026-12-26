// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Shader_GetName (00047E80)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName(X86Context& c) {
    Push(c, c.esi);  // 00047E80 push esi
    c.esi = R32(c.esp + 0x8u);  // 00047E81 mov esi, [esp+0x08]
    Push(c, 0x7B4410u);  // 00047E85 push 0x7B4410
    c.ecx = c.esi;  // 00047E8A mov ecx, esi
    CallAt(c, 0x00011060, 0x00047E91);  // 00047E8C call 0x00011060
    c.eax = c.esi;  // 00047E91 mov eax, esi
    c.esi = Pop(c);  // 00047E93 pop esi
    return Ret(c, 0x4);  // 00047E94 ret 0x04
}

// Shader_GetName_000485C0 (000485C0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_000485C0(X86Context& c) {
    Push(c, c.esi);  // 000485C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000485C1 mov esi, [esp+0x08]
    Push(c, 0x7B46ECu);  // 000485C5 push 0x7B46EC
    c.ecx = c.esi;  // 000485CA mov ecx, esi
    CallAt(c, 0x00011060, 0x000485D1);  // 000485CC call 0x00011060
    c.eax = c.esi;  // 000485D1 mov eax, esi
    c.esi = Pop(c);  // 000485D3 pop esi
    return Ret(c, 0x4);  // 000485D4 ret 0x04
}

// Shader_GetName_000490D0 (000490D0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_000490D0(X86Context& c) {
    Push(c, c.esi);  // 000490D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000490D1 mov esi, [esp+0x08]
    Push(c, 0x7B49B4u);  // 000490D5 push 0x7B49B4
    c.ecx = c.esi;  // 000490DA mov ecx, esi
    CallAt(c, 0x00011060, 0x000490E1);  // 000490DC call 0x00011060
    c.eax = c.esi;  // 000490E1 mov eax, esi
    c.esi = Pop(c);  // 000490E3 pop esi
    return Ret(c, 0x4);  // 000490E4 ret 0x04
}

// cdGlass_AddToList (00049150)
// glass: as the blended classes, but nothing while the scene draws into the glass's own target (0x0095f6c8)
void cdGlass_AddToList(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x90259Cu);  // 00049150 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x2F8u);  // 00049155 mov ecx, [eax+0x2F8]
    if (c.ecx == R32(0x95F6C8u)) goto loc_000491D5;  // 00049161 jz 0x000491D5
    if ((uint32_t(R8(0x901E8Cu)) & 0x40u) != 0) goto loc_000491D5;  // 0004916A jnz 0x000491D5
    c.eax = R32(0x9025A8u);  // 0004916C mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 00049171 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00049174 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.edx = c.eax + 0x18u;  // 00049177 lea edx, [eax+0x18]
    Push(c, c.esi);  // 0004917A push esi
    W32(0x9025A8u, c.edx);  // 0004917B mov [0x009025A8], edx
    if (ua != 0) {  // 00049181 jz 0x000491A2
        c.ecx = R32(c.esp + 0x8u);  // 00049183 mov ecx, [esp+0x08]
        c.edx = R32(c.esp + 0xCu);  // 00049187 mov edx, [esp+0x0C]
        W32(c.eax + 0xCu, c.ecx);  // 0004918B mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x10u);  // 0004918E mov ecx, [esp+0x10]
        W32(c.eax + 0x10u, c.edx);  // 00049192 mov [eax+0x10], edx
        W32(c.eax, 0x7B49BCu);  // 00049195 mov dword ptr [eax], 0x7B49BC
        W32(c.eax + 0x14u, c.ecx);  // 0004919B mov [eax+0x14], ecx
        c.esi = c.eax;  // 0004919E mov esi, eax
        goto loc_000491A4;  // 000491A0 jmp 0x000491A4
    }
    c.esi = 0u;  // 000491A2 xor esi, esi
loc_000491A4:
    c.ecx = c.esi;  // 000491A4 mov ecx, esi
    CallAt(c, 0x00046DF0, 0x000491AB);  // 000491A6 call 0x00046DF0
    FstpF(c, c.esi + 0x8u);  // 000491AB fstp [esi+0x08]
    c.edx = R32(0x90259Cu);  // 000491AE mov edx, [0x0090259C]
    c.eax = R32(c.edx + 0x308u);  // 000491B4 mov eax, [edx+0x308]
    W32(c.esi + 0x4u, c.eax);  // 000491BA mov [esi+0x04], eax
    c.ecx = R32(0x90259Cu);  // 000491BD mov ecx, [0x0090259C]
    W32(c.ecx + 0x308u, c.esi);  // 000491C3 mov [ecx+0x308], esi
    c.eax = R32(0x90259Cu);  // 000491C9 mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 000491CE inc [eax+0x310]
    c.esi = Pop(c);  // 000491D4 pop esi
loc_000491D5:
    return Ret(c, 0xC);  // 000491D5 ret 0x0C
}

// cdSimpleAlpha_PulseColor (00049CD0)
// cdSimpleAlpha_PulseColor: a colour (ecx) pulsed by a sine (the time in xmm1, times the rate and 0x0083edac, through
// the game's SSE sine polynomial): p = (sin + 1) / 2; the rgb blended toward white by 1 - v (v from `rgb_lo` to
// `rgb_hi` by p, clamped to 0..1) and the alpha scaled by w (from `a_lo` to `a_hi`, clamped), into `out` (eax)
void cdSimpleAlpha_PulseColor(X86Context& c) {
    Push(c, c.ebp);  // 00049CD0 push ebp
    c.ebp = c.esp;  // 00049CD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00049CD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00049CD6 sub esp, 0x10
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebp + 0x18u));  // 00049CD9 mulss xmm1, [ebp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EDACu));  // 00049CDE mulss xmm1, [0x0083EDAC]
    c.xmm[0] = M128(0x7B4A10u);  // 00049CE6 movaps xmm0, [0x007B4A10]
    c.xmm[3] = M128(0x898220u);  // 00049CED movaps xmm3, [0x00898220]
    c.xmm[5] = M128(0x7B4BB0u);  // 00049CF4 movaps xmm5, [0x007B4BB0]
    c.xmm[2] = c.xmm[0];  // 00049CFB movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00049CFE shufps xmm1, xmm1, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 00049D02 andnps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00049D05 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00049D08 xorps xmm1, xmm2
    c.xmm[2] = M128(0x7B4B40u);  // 00049D0B movaps xmm2, [0x007B4B40]
    MulPs(c.xmm[1], c.xmm[2]);  // 00049D12 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 00049D15 movaps xmm2, xmm1
    SubPs(c.xmm[2], c.xmm[3]);  // 00049D18 subps xmm2, xmm3
    AddPs(c.xmm[2], c.xmm[3]);  // 00049D1B addps xmm2, xmm3
    c.xmm[3] = M128(0x7B4B50u);  // 00049D1E movaps xmm3, [0x007B4B50]
    SubPs(c.xmm[2], c.xmm[1]);  // 00049D25 subps xmm2, xmm1
    c.xmm[1] = M128(0x7B4B60u);  // 00049D28 movaps xmm1, [0x007B4B60]
    SubPs(c.xmm[2], c.xmm[3]);  // 00049D2F subps xmm2, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 00049D32 andnps xmm0, xmm2
    SubPs(c.xmm[0], c.xmm[1]);  // 00049D35 subps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 00049D38 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[0]);  // 00049D3B mulps xmm2, xmm0
    c.xmm[3] = c.xmm[2];  // 00049D3E movaps xmm3, xmm2
    MulPs(c.xmm[3], c.xmm[2]);  // 00049D41 mulps xmm3, xmm2
    c.xmm[1] = c.xmm[0];  // 00049D44 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[2]);  // 00049D47 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 00049D4A movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[3]);  // 00049D4D mulps xmm2, xmm3
    c.xmm[4] = c.xmm[2];  // 00049D50 movaps xmm4, xmm2
    MulPs(c.xmm[4], c.xmm[3]);  // 00049D53 mulps xmm4, xmm3
    MulPs(c.xmm[4], c.xmm[5]);  // 00049D56 mulps xmm4, xmm5
    c.xmm[5] = M128(0x7B4BA0u);  // 00049D59 movaps xmm5, [0x007B4BA0]
    c.xmm[6] = c.xmm[1];  // 00049D60 movaps xmm6, xmm1
    MulPs(c.xmm[6], c.xmm[3]);  // 00049D63 mulps xmm6, xmm3
    c.xmm[3] = M128(0x7B4B90u);  // 00049D66 movaps xmm3, [0x007B4B90]
    MulPs(c.xmm[2], c.xmm[3]);  // 00049D6D mulps xmm2, xmm3
    LoadSS(c, 3, R32(0x7B4C68u));  // 00049D70 movss xmm3, dword ptr [0x007B4C68]
    MulPs(c.xmm[6], c.xmm[5]);  // 00049D78 mulps xmm6, xmm5
    AddPs(c.xmm[4], c.xmm[6]);  // 00049D7B addps xmm4, xmm6
    AddPs(c.xmm[4], c.xmm[2]);  // 00049D7E addps xmm4, xmm2
    c.xmm[2] = M128(0x7B4B80u);  // 00049D81 movaps xmm2, [0x007B4B80]
    MulPs(c.xmm[1], c.xmm[2]);  // 00049D88 mulps xmm1, xmm2
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 00049D8B movss xmm2, dword ptr [ebp+0x08]
    AddPs(c.xmm[4], c.xmm[1]);  // 00049D90 addps xmm4, xmm1
    c.xmm[1] = M128(0x7B4B70u);  // 00049D93 movaps xmm1, [0x007B4B70]
    MulPs(c.xmm[0], c.xmm[1]);  // 00049D9A mulps xmm0, xmm1
    AddPs(c.xmm[4], c.xmm[0]);  // 00049D9D addps xmm4, xmm0
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 00049DA0 movss xmm0, dword ptr [ebp+0x0C]
    M128(c.esp) = c.xmm[4];  // 00049DA5 movaps [esp], xmm4
    LoadSS(c, 1, R32(c.esp));  // 00049DA9 movss xmm1, dword ptr [esp]
    c.xmm[4] = X86Xmm{};  // 00049DAE xorps xmm4, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00049DB1 addss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 00049DB5 mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00049DBD subss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00049DC1 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00049DC5 addss xmm0, xmm2
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 00049DCC jbe 0x00049DD3
        c.xmm[0] = c.xmm[4];  // 00049DCE movaps xmm0, xmm4
        goto loc_00049DDB;  // 00049DD1 jmp 0x00049DDB
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00049DDB;  // 00049DD6 jbe 0x00049DDB
    c.xmm[0] = c.xmm[3];  // 00049DD8 movaps xmm0, xmm3
loc_00049DDB:
    c.xmm[5] = M128(c.ecx);  // 00049DDB movaps xmm5, [ecx]
    LoadSS(c, 6, R32(c.ebp + 0x10u));  // 00049DDE movss xmm6, dword ptr [ebp+0x10]
    c.xmm[2] = c.xmm[3];  // 00049DE3 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00049DE6 subss xmm2, xmm0
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00049DEA movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00049DEE shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[5]);  // 00049DF2 mulps xmm0, xmm5
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 00049DF5 shufps xmm2, xmm2, 0x00
    AddPs(c.xmm[0], c.xmm[2]);  // 00049DF9 addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00049DFC movaps xmm2, xmm0
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 00049DFF movss xmm0, dword ptr [ebp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 00049E04 subss xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00049E08 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 00049E0C addss xmm0, xmm6
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 00049E13 jbe 0x00049E1A
        c.xmm[0] = c.xmm[4];  // 00049E15 movaps xmm0, xmm4
        goto loc_00049E22;  // 00049E18 jmp 0x00049E22
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_00049E22;  // 00049E1D jbe 0x00049E22
    c.xmm[0] = c.xmm[3];  // 00049E1F movaps xmm0, xmm3
loc_00049E22:
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00049E22 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00049E26 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[2];  // 00049E2A movaps xmm1, xmm2
    MulPs(c.xmm[0], c.xmm[5]);  // 00049E2D mulps xmm0, xmm5
    ShufPs(c.xmm[1], c.xmm[0], 0xFAu);  // 00049E30 shufps xmm1, xmm0, 0xFA
    ShufPs(c.xmm[2], c.xmm[1], 0x84u);  // 00049E34 shufps xmm2, xmm1, 0x84
    M128(c.eax) = c.xmm[2];  // 00049E38 movaps [eax], xmm2
    c.esp = c.ebp;  // 00049E3B mov esp, ebp
    c.ebp = Pop(c);  // 00049E3D pop ebp
    return Ret(c);  // 00049E3E ret
}

// Shader_AddTranslucent (0004A7E0)
// the blended classes (simple alpha, propeller): sorted by depth on the translucent list
void Shader_AddTranslucent(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Eu)) & 0x1u) != 0) goto loc_0004A851;  // 0004A7E7 jnz 0x0004A851
    c.eax = R32(0x9025A8u);  // 0004A7E9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004A7EE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004A7F1 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004A7F4 lea ecx, [eax+0x18]
    Push(c, c.esi);  // 0004A7F7 push esi
    W32(0x9025A8u, c.ecx);  // 0004A7F8 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004A7FE jz 0x0004A81F
        c.edx = R32(c.esp + 0x8u);  // 0004A800 mov edx, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 0004A804 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0004A808 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x10u);  // 0004A80B mov edx, [esp+0x10]
        W32(c.eax + 0x10u, c.ecx);  // 0004A80F mov [eax+0x10], ecx
        W32(c.eax, 0x7B4C70u);  // 0004A812 mov dword ptr [eax], 0x7B4C70
        W32(c.eax + 0x14u, c.edx);  // 0004A818 mov [eax+0x14], edx
        c.esi = c.eax;  // 0004A81B mov esi, eax
        goto loc_0004A821;  // 0004A81D jmp 0x0004A821
    }
    c.esi = 0u;  // 0004A81F xor esi, esi
loc_0004A821:
    c.ecx = c.esi;  // 0004A821 mov ecx, esi
    CallAt(c, 0x00046DF0, 0x0004A828);  // 0004A823 call 0x00046DF0
    FstpF(c, c.esi + 0x8u);  // 0004A828 fstp [esi+0x08]
    c.eax = R32(0x90259Cu);  // 0004A82B mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x308u);  // 0004A830 mov ecx, [eax+0x308]
    W32(c.esi + 0x4u, c.ecx);  // 0004A836 mov [esi+0x04], ecx
    c.edx = R32(0x90259Cu);  // 0004A839 mov edx, [0x0090259C]
    W32(c.edx + 0x308u, c.esi);  // 0004A83F mov [edx+0x308], esi
    c.eax = R32(0x90259Cu);  // 0004A845 mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 0004A84A inc [eax+0x310]
    c.esi = Pop(c);  // 0004A850 pop esi
loc_0004A851:
    return Ret(c, 0xC);  // 0004A851 ret 0x0C
}

// Shader_InitPixelShaders (0004A8E0)
// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders(X86Context& c) {
    Push(c, c.esi);  // 0004A8E0 push esi
    Push(c, c.edi);  // 0004A8E1 push edi
    c.esi = 0u;  // 0004A8E2 xor esi, esi
    c.edi = 0x2u;  // 0004A8E4 mov edi, 0x02
    // 0004A8E9 lea esp, [esp] (filler)
loc_0004A8F0:
    c.eax = R32(c.esi + 0x89ADC8u);  // 0004A8F0 mov eax, [esi+0x89ADC8]
    Push(c, c.eax);  // 0004A8F6 push eax
    c.ecx = c.esi + 0x902010u;  // 0004A8F7 lea ecx, [esi+0x902010]
    Push(c, c.ecx);  // 0004A8FD push ecx
    CallAt(c, 0x00076210, 0x0004A903);  // 0004A8FE call 0x00076210
    c.esp = c.esp + 0x8u;  // 0004A903 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 0004A906 add esi, 0x04
    c.edi = c.edi - 1u;  // 0004A909 dec edi
    if (c.edi != 0) goto loc_0004A8F0;  // 0004A90A jnz 0x0004A8F0
    c.edi = Pop(c);  // 0004A90C pop edi
    c.esi = Pop(c);  // 0004A90D pop esi
    return Ret(c);  // 0004A90E ret
}

// Shader_GetName_0004A940 (0004A940)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_0004A940(X86Context& c) {
    Push(c, c.esi);  // 0004A940 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004A941 mov esi, [esp+0x08]
    Push(c, 0x7B4C9Cu);  // 0004A945 push 0x7B4C9C
    c.ecx = c.esi;  // 0004A94A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004A951);  // 0004A94C call 0x00011060
    c.eax = c.esi;  // 0004A951 mov eax, esi
    c.esi = Pop(c);  // 0004A953 pop esi
    return Ret(c, 0x4);  // 0004A954 ret 0x04
}

// Shader_AddTranslucent_0004B000 (0004B000)
// the blended classes (simple alpha, propeller): sorted by depth on the translucent list
void Shader_AddTranslucent_0004B000(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x40u) != 0) goto loc_0004B071;  // 0004B007 jnz 0x0004B071
    c.eax = R32(0x9025A8u);  // 0004B009 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004B00E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004B011 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004B014 lea ecx, [eax+0x18]
    Push(c, c.esi);  // 0004B017 push esi
    W32(0x9025A8u, c.ecx);  // 0004B018 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004B01E jz 0x0004B03F
        c.edx = R32(c.esp + 0x8u);  // 0004B020 mov edx, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 0004B024 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, c.edx);  // 0004B028 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x10u);  // 0004B02B mov edx, [esp+0x10]
        W32(c.eax + 0x10u, c.ecx);  // 0004B02F mov [eax+0x10], ecx
        W32(c.eax, 0x7B4F50u);  // 0004B032 mov dword ptr [eax], 0x7B4F50
        W32(c.eax + 0x14u, c.edx);  // 0004B038 mov [eax+0x14], edx
        c.esi = c.eax;  // 0004B03B mov esi, eax
        goto loc_0004B041;  // 0004B03D jmp 0x0004B041
    }
    c.esi = 0u;  // 0004B03F xor esi, esi
loc_0004B041:
    c.ecx = c.esi;  // 0004B041 mov ecx, esi
    CallAt(c, 0x00046DF0, 0x0004B048);  // 0004B043 call 0x00046DF0
    FstpF(c, c.esi + 0x8u);  // 0004B048 fstp [esi+0x08]
    c.eax = R32(0x90259Cu);  // 0004B04B mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x308u);  // 0004B050 mov ecx, [eax+0x308]
    W32(c.esi + 0x4u, c.ecx);  // 0004B056 mov [esi+0x04], ecx
    c.edx = R32(0x90259Cu);  // 0004B059 mov edx, [0x0090259C]
    W32(c.edx + 0x308u, c.esi);  // 0004B05F mov [edx+0x308], esi
    c.eax = R32(0x90259Cu);  // 0004B065 mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 0004B06A inc [eax+0x310]
    c.esi = Pop(c);  // 0004B070 pop esi
loc_0004B071:
    return Ret(c, 0xC);  // 0004B071 ret 0x0C
}

// Shader_GetName_0004B0C0 (0004B0C0)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_0004B0C0(X86Context& c) {
    Push(c, c.esi);  // 0004B0C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004B0C1 mov esi, [esp+0x08]
    Push(c, 0x7B4F7Cu);  // 0004B0C5 push 0x7B4F7C
    c.ecx = c.esi;  // 0004B0CA mov ecx, esi
    CallAt(c, 0x00011060, 0x0004B0D1);  // 0004B0CC call 0x00011060
    c.eax = c.esi;  // 0004B0D1 mov eax, esi
    c.esi = Pop(c);  // 0004B0D3 pop esi
    return Ret(c, 0x4);  // 0004B0D4 ret 0x04
}

// Shader_AddOpaqueByClass (0004B420)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Cu)) & 0x10u) != 0) goto loc_0004B496;  // 0004B427 jnz 0x0004B496
    c.eax = R32(0x9025A8u);  // 0004B429 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004B42E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004B431 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004B434 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004B437 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004B43D jz 0x0004B45C
        c.edx = R32(c.esp + 0x4u);  // 0004B43F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004B443 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004B447 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004B44A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004B44E mov [eax+0x10], ecx
        W32(c.eax, 0x7B5220u);  // 0004B451 mov dword ptr [eax], 0x7B5220
        W32(c.eax + 0x14u, c.edx);  // 0004B457 mov [eax+0x14], edx
        goto loc_0004B45E;  // 0004B45A jmp 0x0004B45E
    }
    c.eax = 0u;  // 0004B45C xor eax, eax
loc_0004B45E:
    c.ecx = R32(0x901F00u);  // 0004B45E mov ecx, [0x00901F00]
    c.edx = R32(c.ecx + 0x8u);  // 0004B464 mov edx, [ecx+0x08]
    c.edx = c.edx | 0x80000000u;  // 0004B467 or edx, 0x80000000
    W32(c.eax + 0x8u, c.edx);  // 0004B46D mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004B470 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004B476 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004B47C mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004B47F mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004B485 mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004B48B mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004B490 inc [eax+0x30C]
loc_0004B496:
    return Ret(c, 0xC);  // 0004B496 ret 0x0C
}

// Shader_GetName_0004B880 (0004B880)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName_0004B880(X86Context& c) {
    Push(c, c.esi);  // 0004B880 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004B881 mov esi, [esp+0x08]
    Push(c, 0x7B524Cu);  // 0004B885 push 0x7B524C
    c.ecx = c.esi;  // 0004B88A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004B891);  // 0004B88C call 0x00011060
    c.eax = c.esi;  // 0004B891 mov eax, esi
    c.esi = Pop(c);  // 0004B893 pop esi
    return Ret(c, 0x4);  // 0004B894 ret 0x04
}

// Shader_AddOpaqueByClass_0004BBC0 (0004BBC0)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass_0004BBC0(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Cu)) & 0x4u) != 0) goto loc_0004BC30;  // 0004BBC7 jnz 0x0004BC30
    c.eax = R32(0x9025A8u);  // 0004BBC9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004BBCE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004BBD1 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004BBD4 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004BBD7 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004BBDD jz 0x0004BBFC
        c.edx = R32(c.esp + 0x4u);  // 0004BBDF mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004BBE3 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004BBE7 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004BBEA mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004BBEE mov [eax+0x10], ecx
        W32(c.eax, 0x7B54F0u);  // 0004BBF1 mov dword ptr [eax], 0x7B54F0
        W32(c.eax + 0x14u, c.edx);  // 0004BBF7 mov [eax+0x14], edx
        goto loc_0004BBFE;  // 0004BBFA jmp 0x0004BBFE
    }
    c.eax = 0u;  // 0004BBFC xor eax, eax
loc_0004BBFE:
    c.ecx = R32(0x901F08u);  // 0004BBFE mov ecx, [0x00901F08]
    c.edx = R32(c.ecx + 0x8u);  // 0004BC04 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004BC07 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004BC0A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004BC10 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004BC16 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004BC19 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004BC1F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004BC25 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004BC2A inc [eax+0x30C]
loc_0004BC30:
    return Ret(c, 0xC);  // 0004BC30 ret 0x0C
}

// nglSkipList_RandomLevel (00093C30)
// a skip list's random level (its random bits at `bits`, the pairs left in them at `left`): one level more for each
// pair of zero bits taken from the bottom, new bits (rand 0x1efcc0, 7 pairs) when they run out; at most 15
void nglSkipList_RandomLevel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00093C30 push ebx
    Push(c, c.esi);  // 00093C31 push esi
    c.esi = c.ecx;  // 00093C32 mov esi, ecx
    c.ebx = 0u;  // 00093C34 xor ebx, ebx
    Push(c, c.edi);  // 00093C36 push edi
loc_00093C37:
    c.eax = R32(c.esi + 0xCu);  // 00093C37 mov eax, [esi+0x0C]
    c.edi = c.eax;  // 00093C3A mov edi, eax
    c.edi = c.edi & 0x3u;  // 00093C3C and edi, 0x03
    if (c.edi == 0) {  // 00093C3F jnz 0x00093C42
        c.ebx = c.ebx + 1u;  // 00093C41 inc ebx
    }
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00093C42 sar eax, 0x02
    W32(c.esi + 0xCu, c.eax);  // 00093C45 mov [esi+0x0C], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - 1u);  // 00093C48 dec [esi+0x08]
    if (R32(c.esi + 0x8u) == 0) {  // 00093C4B jnz 0x00093C5C
        CallAt(c, 0x001EFCC0, 0x00093C52);  // 00093C4D call 0x001EFCC0
        W32(c.esi + 0xCu, c.eax);  // 00093C52 mov [esi+0x0C], eax
        W32(c.esi + 0x8u, 0x7u);  // 00093C55 mov dword ptr [esi+0x08], 0x07
    }
    if (c.edi == 0) goto loc_00093C37;  // 00093C5E jz 0x00093C37
    ua = c.ebx; ub = 0xFu;
    c.edi = Pop(c);  // 00093C63 pop edi
    c.eax = 0xFu;  // 00093C64 mov eax, 0x0F
    if (int32_t(ua) <= int32_t(ub)) {  // 00093C69 jnle 0x00093C6D
        c.eax = c.ebx;  // 00093C6B mov eax, ebx
    }
    c.esi = Pop(c);  // 00093C6D pop esi
    c.ebx = Pop(c);  // 00093C6E pop ebx
    return Ret(c);  // 00093C6F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00047E80) { decomp::exact::Shader_GetName(ctx); }
DECOMP_FUNC(000485C0) { decomp::exact::Shader_GetName_000485C0(ctx); }
DECOMP_FUNC(000490D0) { decomp::exact::Shader_GetName_000490D0(ctx); }
DECOMP_FUNC(00049150) { decomp::exact::cdGlass_AddToList(ctx); }
DECOMP_FUNC(00049CD0) { decomp::exact::cdSimpleAlpha_PulseColor(ctx); }
DECOMP_FUNC(0004A7E0) { decomp::exact::Shader_AddTranslucent(ctx); }
DECOMP_FUNC(0004A8E0) { decomp::exact::Shader_InitPixelShaders(ctx); }
DECOMP_FUNC(0004A940) { decomp::exact::Shader_GetName_0004A940(ctx); }
DECOMP_FUNC(0004B000) { decomp::exact::Shader_AddTranslucent_0004B000(ctx); }
DECOMP_FUNC(0004B0C0) { decomp::exact::Shader_GetName_0004B0C0(ctx); }
DECOMP_FUNC(0004B420) { decomp::exact::Shader_AddOpaqueByClass(ctx); }
DECOMP_FUNC(0004B880) { decomp::exact::Shader_GetName_0004B880(ctx); }
DECOMP_FUNC(0004BBC0) { decomp::exact::Shader_AddOpaqueByClass_0004BBC0(ctx); }
DECOMP_FUNC(00093C30) { decomp::exact::nglSkipList_RandomLevel(ctx); }
