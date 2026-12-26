// game / actor, agent 3 round 15: a sentient's aim with a random miss and the actor slot freeing (0x206DC0, 0x20E0E0).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n15.h) and autotest.py.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r15(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r15(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r15(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b: ah from the compare's flags (zf 0x40, pf 4, cf 1; bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r15(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r15(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Sentient_AimDirWithRandomMiss (00206DC0): a sentient's (edi) aim direction with a random miss (esi: the aim record,
// its +0x18 and +0x24 vectors read, the direction written at +0): the miss scale (0x8FF048) worked out once from
// 0x98A554; the eye (0x2066E0) to the point, then pushed sideways and up by the game's random (0x8DB488) or rand
// (0x1EFCC0), scaled for an AI (+0x240 of the entity, 0x98A558) or by the client's +0x428 (0x984D08); the result
// normalized
void Sentient_AimDirWithRandomMiss(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(0x8FF048u));  // 00206DC0 movss xmm0, dword ptr [0x008FF048]
    c.esp = c.esp - 0x34u;  // 00206DC8 sub esp, 0x34
    SetHigh8(c.eax, LahfOf_a3_r15(c.xmm[0].f[0], F(0x83EE24u)));  // 00206DD2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.ebx);  // 00206DD6 push ebx
    c.ebx = R32(c.edi);  // 00206DD7 mov ebx, [edi]
    if (!EvenParity_a3_r15(ua & ub)) {  // 00206DD9 jp 0x00206E0A
        x87_push(c, double(F(0x98A554u)));  // 00206DDB fld [0x0098A554]
        { uint32_t ea = (uint32_t)(0x98A554u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206DE1 fmul [0x0098A554]
        { double s = ST_a3_r15(c, 0); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00206DE7 fadd st0, st0
        { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206DE9 fmul [0x0083EC9C]
        FstpF_a3_r15(c, c.esp + 0x4u);  // 00206DEF fstp [esp+0x04]
        x87_push(c, double(F(c.esp + 0x4u)));  // 00206DF3 fld [esp+0x04]
        CallAt(c, 0x0033ACF4, 0x00206DFC);  // 00206DF7 call 0x0033ACF4
        FstpF_a3_r15(c, c.esp + 0x4u);  // 00206DFC fstp [esp+0x04]
        x87_push(c, double(F(c.esp + 0x4u)));  // 00206E00 fld [esp+0x04]
        FstpF_a3_r15(c, 0x8FF048u);  // 00206E04 fstp [0x008FF048]
    }
    c.ecx = c.esp + 0x14u;  // 00206E0A lea ecx, [esp+0x14]
    c.eax = c.edi;  // 00206E0E mov eax, edi
    CallAt(c, 0x002066E0, 0x00206E15);  // 00206E10 call 0x002066E0
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00206E15 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x2Cu);  // 00206E1B subss xmm2, [esi+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00206E20 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x28u);  // 00206E26 subss xmm1, [esi+0x28]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00206E2B movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x24u);  // 00206E31 subss xmm0, [esi+0x24]
    c.xmm[3] = c.xmm[2];  // 00206E36 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00206E39 mulss xmm3, xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00206E3D movss [esp+0x28], xmm2
    c.xmm[2] = c.xmm[1];  // 00206E43 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00206E46 mulss xmm2, xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00206E4A movss [esp+0x24], xmm1
    c.xmm[1] = c.xmm[0];  // 00206E50 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00206E53 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00206E57 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00206E5B addss xmm3, xmm1
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 00206E5F movss [esp+0x04], xmm3
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206E65 fld [esp+0x04]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00206E69 movss [esp+0x20], xmm0
    CallAt(c, 0x0033ACF4, 0x00206E74);  // 00206E6F call 0x0033ACF4
    FstpF_a3_r15(c, c.esp + 0x4u);  // 00206E74 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206E78 fld [esp+0x04]
    FstpF_a3_r15(c, c.esp + 0x4u);  // 00206E7C fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 00206E80 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206E86 fld [esp+0x04]
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 00206E8A fucomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 00206E8C fstp st0
    SetHigh8(c.eax, LahfOf_a3_r15(da, db));  // 00206E8E lahf
    if (EvenParity_a3_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00206E92 jnp 0x00206ED4
        LoadSS(c, 0, R32(0x83EB20u));  // 00206E94 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 00206E9C divss xmm0, [esp+0x04]
        c.xmm[1] = c.xmm[0];  // 00206EA2 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 00206EA5 mulss xmm1, [esp+0x20]
        c.xmm[3] = c.xmm[1];  // 00206EAB movaps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 00206EAE movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 00206EB1 mulss xmm1, [esp+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 00206EB7 mulss xmm0, [esp+0x28]
        c.xmm[4] = c.xmm[1];  // 00206EBD movaps xmm4, xmm1
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 00206EC0 movss [esp+0x20], xmm3
        W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 00206EC6 movss [esp+0x24], xmm4
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00206ECC movss [esp+0x28], xmm0
        goto loc_00206EE6;  // 00206ED2 jmp 0x00206EE6
    }
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 00206ED4 movss xmm3, dword ptr [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00206EDA movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 00206EE0 movss xmm4, dword ptr [esp+0x24]
loc_00206EE6:
    LoadSS(c, 1, R32(c.esi + 0x20u));  // 00206EE6 movss xmm1, dword ptr [esi+0x20]
    LoadSS(c, 2, R32(c.esi + 0x1Cu));  // 00206EEB movss xmm2, dword ptr [esi+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00206EF0 mulss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00206EF4 mulss xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00206EF8 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x18u));  // 00206EFC movss xmm2, dword ptr [esi+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00206F01 mulss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 00206F05 movss xmm0, dword ptr [esi+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00206F0A mulss xmm0, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00206F0E subss xmm2, xmm0
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 00206F12 movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00206F17 mulss xmm0, xmm3
    LoadSS(c, 3, R32(c.esi + 0x18u));  // 00206F1B movss xmm3, dword ptr [esi+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00206F20 mulss xmm3, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00206F24 subss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 00206F28 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00206F2B mulss xmm3, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00206F2F movss [esp+0x34], xmm0
    c.xmm[0] = c.xmm[2];  // 00206F35 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00206F38 mulss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00206F3C addss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 00206F40 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00206F43 mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00206F47 addss xmm3, xmm0
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 00206F4B movss [esp+0x04], xmm3
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206F51 fld [esp+0x04]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00206F55 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00206F5B movss [esp+0x30], xmm2
    CallAt(c, 0x0033ACF4, 0x00206F66);  // 00206F61 call 0x0033ACF4
    FstpF_a3_r15(c, c.esp + 0x4u);  // 00206F66 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206F6A fld [esp+0x04]
    LoadSS(c, 1, R32(0x83EB20u));  // 00206F6E movss xmm1, dword ptr [0x0083EB20]
    FstpF_a3_r15(c, c.esp + 0x4u);  // 00206F76 fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 00206F7A fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00206F80 fld [esp+0x04]
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 00206F84 fucomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 00206F86 fstp st0
    SetHigh8(c.eax, LahfOf_a3_r15(da, db));  // 00206F88 lahf
    if (EvenParity_a3_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00206F8C jnp 0x00206FB7
        c.xmm[7] = c.xmm[1];  // 00206F8E movaps xmm7, xmm1
        c.xmm[7].f[0] = c.xmm[7].f[0] / F(c.esp + 0x4u);  // 00206F91 divss xmm7, [esp+0x04]
        c.xmm[0] = c.xmm[7];  // 00206F97 movaps xmm0, xmm7
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00206F9A mulss xmm0, [esp+0x2C]
        c.xmm[5] = c.xmm[0];  // 00206FA0 movaps xmm5, xmm0
        c.xmm[0] = c.xmm[7];  // 00206FA3 movaps xmm0, xmm7
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00206FA6 mulss xmm0, [esp+0x30]
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x34u));  // 00206FAC mulss xmm7, [esp+0x34]
        c.xmm[6] = c.xmm[0];  // 00206FB2 movaps xmm6, xmm0
        goto loc_00206FC9;  // 00206FB5 jmp 0x00206FC9
    }
    LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 00206FB7 movss xmm5, dword ptr [esp+0x2C]
    LoadSS(c, 7, R32(c.esp + 0x34u));  // 00206FBD movss xmm7, dword ptr [esp+0x34]
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 00206FC3 movss xmm6, dword ptr [esp+0x30]
loc_00206FC9:
    c.eax = R32(c.ebx + 0x23Cu);  // 00206FC9 mov eax, [ebx+0x23C]
    ua = c.eax;
    c.eax = R32(0x8DB488u);  // 00206FD1 mov eax, [0x008DB488]
    c.ebx = Pop(c);  // 00206FD6 pop ebx
    if (ua == 0) goto loc_00207112;  // 00206FD7 jz 0x00207112
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));  // 00206FDD imul eax, eax, 0x10DCD
    c.eax = c.eax + 1u;  // 00206FE3 inc eax
    c.ecx = c.eax;  // 00206FE4 mov ecx, eax
    c.ecx = c.ecx & 0xFFFFu;  // 00206FE6 and ecx, 0xFFFF
    W32(c.esp, c.ecx);  // 00206FEC mov [esp], ecx
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00206FEF fild [esp]
    FstpF_a3_r15(c, c.esp);  // 00206FF2 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00206FF5 fld [esp]
    { uint32_t ea = (uint32_t)(0x83EB40u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00206FF8 fdiv [0x0083EB40]
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 00206FFE fld [0x0083ECB0]
    { double t = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = ST_a3_r15(c, 1); ST_a3_r15(c, 1) = t; }  // 00207004 fxch st1
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 00207006 fcomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 00207008 fstp st0
    if (da > db) {  // 0020700A jbe 0x00207013
        c.ecx = 0x1u;  // 0020700C mov ecx, 0x01
        goto loc_00207016;  // 00207011 jmp 0x00207016
    }
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00207013 or ecx, 0xFFFFFFFF
loc_00207016:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));  // 00207016 imul eax, eax, 0x10DCD
    c.eax = c.eax + 1u;  // 0020701C inc eax
    W32(0x8DB488u, c.eax);  // 0020701D mov [0x008DB488], eax
    c.eax = c.eax & 0xFFFFu;  // 00207022 and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00207027 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB40u);  // 0020702B divss xmm0, [0x0083EB40]
    c.eax = R32(c.edi);  // 00207033 mov eax, [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00207035 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED78u));  // 00207039 mulss xmm0, [0x0083ED78]
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00207041 cvtsi2ss xmm2, ecx
    c.ecx = R32(c.eax + 0x240u);  // 00207045 mov ecx, [eax+0x240]
    ua = c.ecx;
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020704D mulss xmm0, xmm2
    LoadSS(c, 2, R32(0x984D00u));  // 00207051 movss xmm2, dword ptr [0x00984D00]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00207059 addss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 0020705D xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00207060 subss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 00207064 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 00207067 mulss xmm2, [esp+0x1C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 0020706D addss xmm2, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 00207073 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 00207076 mulss xmm3, [esp+0x20]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x14u));  // 0020707C addss xmm3, [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 00207082 mulss xmm1, [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 00207088 addss xmm1, [esp+0x18]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0020708E mulss xmm5, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00207092 mulss xmm6, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 00207096 mulss xmm7, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0020709A addss xmm5, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0020709E addss xmm6, xmm3
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002070A2 addss xmm7, xmm1
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 002070A6 movss [esp+0x10], xmm5
    W32(c.esp + 0x14u, c.xmm[6].u[0]);  // 002070AC movss [esp+0x14], xmm6
    W32(c.esp + 0x18u, c.xmm[7].u[0]);  // 002070B2 movss [esp+0x18], xmm7
    if (ua != 0) {  // 002070B8 jz 0x002070CC
        LoadSS(c, 0, R32(0x98A558u));  // 002070BA movss xmm0, dword ptr [0x0098A558]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x830C1Cu);  // 002070C2 subss xmm0, [0x00830C1C]
        goto loc_002070E6;  // 002070CA jmp 0x002070E6
    }
    c.edx = R32(c.eax + 0x23Cu);  // 002070CC mov edx, [eax+0x23C]
    c.xmm[1].f[0] = float(int32_t(R32(c.edx + 0x428u)));  // 002070D2 cvtsi2ss xmm1, [edx+0x428]
    LoadSS(c, 0, R32(0x984D08u));  // 002070DA movss xmm0, dword ptr [0x00984D08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002070E2 subss xmm0, xmm1
loc_002070E6:
    W32(c.esp, c.xmm[0].u[0]);  // 002070E6 movss [esp], xmm0
    CallAt(c, 0x001EFCC0, 0x002070F0);  // 002070EB call 0x001EFCC0
    LoadSS(c, 0, R32(c.esp));  // 002070F0 movss xmm0, dword ptr [esp]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002070F5 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EBC8u);  // 002070F9 divss xmm1, [0x0083EBC8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F160u));  // 00207101 mulss xmm1, [0x0083F160]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00207109 subss xmm0, xmm1
    goto loc_002071EF;  // 0020710D jmp 0x002071EF
loc_00207112:
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));  // 00207112 imul eax, eax, 0x10DCD
    c.eax = c.eax + 1u;  // 00207118 inc eax
    W32(0x8DB488u, c.eax);  // 00207119 mov [0x008DB488], eax
    c.eax = c.eax & 0xFFFFu;  // 0020711E and eax, 0xFFFF
    W32(c.esp, c.eax);  // 00207123 mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00207126 fild [esp]
    FstpF_a3_r15(c, c.esp);  // 00207129 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0020712C fld [esp]
    { uint32_t ea = (uint32_t)(0x83EB40u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020712F fdiv [0x0083EB40]
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 00207135 fld [0x0083ECB0]
    { double t = ST_a3_r15(c, 0); ST_a3_r15(c, 0) = ST_a3_r15(c, 1); ST_a3_r15(c, 1) = t; }  // 0020713B fxch st1
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 0020713D fcomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 0020713F fstp st0
    if (da > db) {  // 00207141 jbe 0x0020714A
        c.eax = 0x1u;  // 00207143 mov eax, 0x01
        goto loc_0020714D;  // 00207148 jmp 0x0020714D
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0020714A or eax, 0xFFFFFFFF
loc_0020714D:
    LoadSS(c, 2, R32(0x984D00u));  // 0020714D movss xmm2, dword ptr [0x00984D00]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00207155 addss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 00207159 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0020715C subss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 00207160 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x1Cu));  // 00207163 mulss xmm2, [esp+0x1C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 00207169 addss xmm2, [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0020716F cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x8FF048u));  // 00207173 mulss xmm0, [0x008FF048]
    c.xmm[4] = c.xmm[0];  // 0020717B movaps xmm4, xmm0
    c.xmm[3] = c.xmm[1];  // 0020717E movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 00207181 mulss xmm3, [esp+0x20]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x14u));  // 00207187 addss xmm3, [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0020718D mulss xmm1, [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 00207193 addss xmm1, [esp+0x18]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 00207199 mulss xmm4, xmm5
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0020719D addss xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 002071A1 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002071A4 mulss xmm2, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002071A8 mulss xmm0, xmm7
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002071AC addss xmm2, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002071B0 addss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002071B4 movss [esp+0x10], xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002071BA movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002071C0 movss [esp+0x18], xmm0
    CallAt(c, 0x001EFCC0, 0x002071CB);  // 002071C6 call 0x001EFCC0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002071CB cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 002071CF divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 002071D7 mulss xmm0, [0x0083EBA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002071DF subss xmm0, [0x0083EB20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECCCu));  // 002071E7 mulss xmm0, [0x0083ECCC]
loc_002071EF:
    LoadSS(c, 3, R32(c.esi + 0x20u));  // 002071EF movss xmm3, dword ptr [esi+0x20]
    LoadSS(c, 1, R32(c.esi + 0x18u));  // 002071F4 movss xmm1, dword ptr [esi+0x18]
    LoadSS(c, 2, R32(c.esi + 0x1Cu));  // 002071F9 movss xmm2, dword ptr [esi+0x1C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002071FE mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.esp + 0x18u));  // 00207202 addss xmm3, [esp+0x18]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x2Cu);  // 00207208 subss xmm3, [esi+0x2C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0020720D mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x14u));  // 00207211 addss xmm2, [esp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x28u);  // 00207217 subss xmm2, [esi+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020721C mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 00207220 addss xmm1, [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x24u);  // 00207226 subss xmm1, [esi+0x24]
    c.xmm[0] = c.xmm[3];  // 0020722B movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0020722E mulss xmm0, xmm3
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00207232 movss [esp+0x0C], xmm3
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 00207238 movss [esi+0x08], xmm3
    c.xmm[3] = c.xmm[2];  // 0020723D movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00207240 mulss xmm3, xmm2
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00207244 movss [esp+0x08], xmm2
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 0020724A movss [esi+0x04], xmm2
    c.xmm[2] = c.xmm[1];  // 0020724F movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00207252 addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00207256 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020725A addss xmm0, xmm2
    W32(c.esp, c.xmm[0].u[0]);  // 0020725E movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 00207263 fld [esp]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00207266 movss [esp+0x04], xmm1
    W32(c.esi, c.xmm[1].u[0]);  // 0020726C movss [esi], xmm1
    CallAt(c, 0x0033ACF4, 0x00207275);  // 00207270 call 0x0033ACF4
    FstpF_a3_r15(c, c.esp);  // 00207275 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 00207278 fld [esp]
    FstpF_a3_r15(c, c.esp);  // 0020727B fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 0020727E fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00207284 fld [esp]
    da = ST_a3_r15(c, 0); db = ST_a3_r15(c, 1); x87_pop(c);  // 00207287 fucomip st0, st1
    { ST_a3_r15(c, 0) = ST_a3_r15(c, 0); x87_pop(c); }  // 00207289 fstp st0
    SetHigh8(c.eax, LahfOf_a3_r15(da, db));  // 0020728B lahf
    if (EvenParity_a3_r15(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020728F jnp 0x002072CA
        LoadSS(c, 0, R32(0x83EB20u));  // 00207291 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 00207299 divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0020729E movss xmm1, dword ptr [esp+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002072A4 mulss xmm1, xmm0
        W32(c.esi, c.xmm[1].u[0]);  // 002072A8 movss [esi], xmm1
        LoadSS(c, 1, R32(c.esp + 0x8u));  // 002072AC movss xmm1, dword ptr [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002072B2 mulss xmm1, xmm0
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002072B6 movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(c.esp + 0xCu));  // 002072BB movss xmm1, dword ptr [esp+0x0C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002072C1 mulss xmm1, xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002072C5 movss [esi+0x08], xmm1
    }
    c.esp = c.esp + 0x34u;  // 002072CA add esp, 0x34
    return Ret(c);  // 002072CD ret
}

// Actor_ForceFreeSlot (0020E0E0): an actor dropped to free a slot (0x2938F0 while 0x985FE0): from the player's
// (0x24D700) eye (0x2066E0), the farthest actor out of sight (0x1FC0C0/0x1FC060 iteration, 0x209FC0), else the farthest
// behind the view (0x110F0), else the farthest in the actor table (0x985384, 32 entries, linked through +0x1382) or an
// error (0x248AF0); it is freed (0x2B75C0, 0x2BE420)
void Actor_ForceFreeSlot(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0020E0E0 push ebp
    c.ebp = c.esp;  // 0020E0E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020E0E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 0020E0E6 sub esp, 0x44
    c.eax = R32(0x985FE0u);  // 0020E0E9 mov eax, [0x00985FE0]
    ua = c.eax;
    Push(c, c.ebx);  // 0020E0F0 push ebx
    Push(c, c.esi);  // 0020E0F1 push esi
    Push(c, c.edi);  // 0020E0F2 push edi
    if (ua != 0) {  // 0020E0F3 jz 0x0020E104
        Push(c, 0x83D4D0u);  // 0020E0F5 push 0x83D4D0
        Push(c, 0x1u);  // 0020E0FA push 0x01
        CallAt(c, 0x002938F0, 0x0020E101);  // 0020E0FC call 0x002938F0
        c.esp = c.esp + 0x8u;  // 0020E101 add esp, 0x08
    }
    c.eax = R32(0x97A75Cu);  // 0020E104 mov eax, [0x0097A75C]
    Push(c, c.eax);  // 0020E109 push eax
    c.edi = 0x260u;  // 0020E10A mov edi, 0x260
    c.esi = 0x97A8C0u;  // 0020E10F mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x0020E119);  // 0020E114 call 0x0024D700
    c.ebx = c.eax;  // 0020E119 mov ebx, eax
    c.eax = R32(c.ebx + 0x244u);  // 0020E11B mov eax, [ebx+0x244]
    c.ecx = c.esp + 0x24u;  // 0020E121 lea ecx, [esp+0x24]
    CallAt(c, 0x002066E0, 0x0020E12A);  // 0020E125 call 0x002066E0
    c.xmm[0] = X86Xmm{};  // 0020E12A xorps xmm0, xmm0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0020E12D or esi, 0xFFFFFFFF
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020E130 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, 0x0u);  // 0020E136 mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x001FC0C0, 0x0020E143);  // 0020E13E call 0x001FC0C0
    c.edi = c.eax;  // 0020E143 mov edi, eax
    if (c.edi == 0) goto loc_0020E233;  // 0020E147 jz 0x0020E233
    c.ecx = c.ecx;  // 0020E14D lea ecx, [ecx]
loc_0020E150:
    c.eax = R32(c.edi);  // 0020E150 mov eax, [edi]
    if ((uint32_t(R8(c.eax + 0x2A0u)) & 0x4u) != 0) goto loc_0020E213;  // 0020E159 jnz 0x0020E213
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 0020E15F movss xmm2, dword ptr [eax+0x144]
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 0020E167 movss xmm5, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 0020E16D movss xmm1, dword ptr [eax+0x140]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 0020E175 movss xmm3, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0020E17B movss xmm0, dword ptr [eax+0x148]
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 0020E183 movss xmm4, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0020E189 subss xmm2, xmm5
    c.edx = c.eax + 0x140u;  // 0020E18D lea edx, [eax+0x140]
    c.xmm[6] = c.xmm[2];  // 0020E193 movaps xmm6, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0020E196 subss xmm0, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 0020E19A mulss xmm6, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0020E19E subss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0020E1A2 mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 0020E1A6 movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0020E1A9 addss xmm0, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020E1AD mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020E1B1 addss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0020E1BA movss [esp+0x14], xmm0
    if (!(fa > fb)) goto loc_0020E213;  // 0020E1C0 jbe 0x0020E213
    c.eax = R32(c.eax + 0x224u);  // 0020E1C2 mov eax, [eax+0x224]
    c.ecx = R32(c.ebx + 0x224u);  // 0020E1C8 mov ecx, [ebx+0x224]
    Push(c, c.eax);  // 0020E1CE push eax
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 0020E1CF movss [esp+0x40], xmm3
    W32(c.esp + 0x3Cu, c.xmm[4].u[0]);  // 0020E1D5 movss [esp+0x3C], xmm4
    W32(c.esp + 0x38u, c.xmm[5].u[0]);  // 0020E1DB movss [esp+0x38], xmm5
    W32(c.esp + 0x34u, c.xmm[3].u[0]);  // 0020E1E1 movss [esp+0x34], xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020E1E7 movaps xmm0, [esp+0x34]
    Push(c, c.ecx);  // 0020E1EC push ecx
    Push(c, c.edx);  // 0020E1ED push edx
    c.eax = c.esp + 0x4Cu;  // 0020E1EE lea eax, [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020E1F2 movaps [esp+0x4C], xmm0
    CallAt(c, 0x00209FC0, 0x0020E1FC);  // 0020E1F7 call 0x00209FC0
    c.esp = c.esp + 0xCu;  // 0020E1FC add esp, 0x0C
    if (c.eax != 0) goto loc_0020E213;  // 0020E201 jnz 0x0020E213
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0020E203 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020E209 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.edi);  // 0020E20F mov [esp+0x0C], edi
loc_0020E213:
    c.esi = c.esi | 0xFFFFFFFFu;  // 0020E213 or esi, 0xFFFFFFFF
    c.eax = c.edi;  // 0020E216 mov eax, edi
    CallAt(c, 0x001FC060, 0x0020E21D);  // 0020E218 call 0x001FC060
    c.edi = c.eax;  // 0020E21D mov edi, eax
    if (c.edi != 0) goto loc_0020E150;  // 0020E221 jnz 0x0020E150
    c.edi = R32(c.esp + 0xCu);  // 0020E227 mov edi, [esp+0x0C]
    if (c.edi != 0) goto loc_0020E57B;  // 0020E22D jnz 0x0020E57B
loc_0020E233:
    c.esi = R32(c.ebx + 0x23Cu);  // 0020E233 mov esi, [ebx+0x23C]
    LoadSS(c, 0, R32(c.esi + 0xA0u));  // 0020E239 movss xmm0, dword ptr [esi+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0020E241 mulss xmm0, [0x0083EDD8]
    c.esi = c.esi + 0x9Cu;  // 0020E249 add esi, 0x9C
    Push(c, c.ecx);  // 0020E24F push ecx
    c.ecx = c.esp + 0x1Cu;  // 0020E250 lea ecx, [esp+0x1C]
    c.eax = c.esp + 0x20u;  // 0020E254 lea eax, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 0020E258 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0020E262);  // 0020E25D call 0x000110F0
    LoadSS(c, 0, R32(c.esi));  // 0020E262 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 0020E266 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x18u;  // 0020E26E lea ecx, [esp+0x18]
    c.eax = c.esp + 0x24u;  // 0020E272 lea eax, [esp+0x24]
    W32(c.esp, c.xmm[0].u[0]);  // 0020E276 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x0020E280);  // 0020E27B call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0020E280 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 0020E286 movss xmm6, dword ptr [esp+0x20]
    c.xmm[7] = X86Xmm{};  // 0020E28C xorps xmm7, xmm7
    c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.esp + 0x24u);  // 0020E28F subss xmm7, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0020E295 add esp, 0x04
    c.xmm[5] = c.xmm[0];  // 0020E298 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x18u));  // 0020E29B mulss xmm5, [esp+0x18]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0020E2A1 or esi, 0xFFFFFFFF
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0020E2A4 mulss xmm6, xmm0
    CallAt(c, 0x001FC0C0, 0x0020E2AD);  // 0020E2A8 call 0x001FC0C0
    if (c.eax == 0) goto loc_0020E359;  // 0020E2AF jz 0x0020E359
loc_0020E2B5:
    c.ecx = R32(c.eax);  // 0020E2B5 mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2A0u)) & 0x4u) != 0) goto loc_0020E33B;  // 0020E2BE jnz 0x0020E33B
    LoadSS(c, 1, R32(c.ecx + 0x144u));  // 0020E2C0 movss xmm1, dword ptr [ecx+0x144]
    LoadSS(c, 2, R32(c.ecx + 0x148u));  // 0020E2C8 movss xmm2, dword ptr [ecx+0x148]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 0020E2D0 subss xmm1, [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 0020E2D6 subss xmm2, [esp+0x2C]
    LoadSS(c, 0, R32(c.ecx + 0x140u));  // 0020E2DC movss xmm0, dword ptr [ecx+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0020E2E4 subss xmm0, [esp+0x24]
    c.xmm[3] = c.xmm[7];  // 0020E2EA movaps xmm3, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020E2ED mulss xmm3, xmm2
    c.xmm[4] = c.xmm[6];  // 0020E2F1 movaps xmm4, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0020E2F4 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0020E2F8 addss xmm3, xmm4
    c.xmm[4] = c.xmm[5];  // 0020E2FC movaps xmm4, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0020E2FF mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0020E303 addss xmm3, xmm4
    if (c.xmm[3].f[0] >= F(0x83EAFCu)) goto loc_0020E33B;  // 0020E30E jnb 0x0020E33B
    c.xmm[3] = c.xmm[1];  // 0020E310 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0020E313 mulss xmm3, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 0020E317 mulss xmm2, xmm2
    c.xmm[1] = c.xmm[0];  // 0020E31B movaps xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0020E31E addss xmm2, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020E322 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020E326 addss xmm2, xmm1
    if (!(c.xmm[2].f[0] > F(c.esp + 0x10u))) goto loc_0020E33B;  // 0020E32F jbe 0x0020E33B
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0020E331 movss [esp+0x10], xmm2
    W32(c.esp + 0xCu, c.eax);  // 0020E337 mov [esp+0x0C], eax
loc_0020E33B:
    c.esi = c.esi | 0xFFFFFFFFu;  // 0020E33B or esi, 0xFFFFFFFF
    CallAt(c, 0x001FC060, 0x0020E343);  // 0020E33E call 0x001FC060
    if (c.eax != 0) goto loc_0020E2B5;  // 0020E345 jnz 0x0020E2B5
    c.edi = R32(c.esp + 0xCu);  // 0020E34B mov edi, [esp+0x0C]
    if (c.edi != 0) goto loc_0020E57B;  // 0020E351 jnz 0x0020E57B
    goto loc_0020E35D;  // 0020E357 jmp 0x0020E35D
loc_0020E359:
    c.edi = R32(c.esp + 0xCu);  // 0020E359 mov edi, [esp+0x0C]
loc_0020E35D:
    c.edx = 0x985384u;  // 0020E35D mov edx, 0x985384
loc_0020E362:
    c.eax = R32(c.edx);  // 0020E362 mov eax, [edx]
    if (c.eax == 0) goto loc_0020E383;  // 0020E366 jz 0x0020E383
    c.ecx = R32(c.eax + 0x1360u);  // 0020E368 mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0020E383;  // 0020E370 jl 0x0020E383
    c.ecx = R32(c.eax + 0x4u);  // 0020E372 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0020E375 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0020E378 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0020E37D shl esi, cl
    if (c.esi != 0) goto loc_0020E3A0;  // 0020E381 jnz 0x0020E3A0
loc_0020E383:
    c.edx = c.edx + 0x4u;  // 0020E383 add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0020E362;  // 0020E38C jl 0x0020E362
    goto loc_0020E48C;  // 0020E38E jmp 0x0020E48C
loc_0020E3A0:
    c.ecx = R32(c.eax);  // 0020E3A0 mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2A0u)) & 0x4u) != 0) goto loc_0020E43B;  // 0020E3A9 jnz 0x0020E43B
    LoadSS(c, 3, R32(c.ecx + 0x144u));  // 0020E3AF movss xmm3, dword ptr [ecx+0x144]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x28u);  // 0020E3B7 subss xmm3, [esp+0x28]
    LoadSS(c, 4, R32(c.ecx + 0x148u));  // 0020E3BD movss xmm4, dword ptr [ecx+0x148]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x2Cu);  // 0020E3C5 subss xmm4, [esp+0x2C]
    LoadSS(c, 2, R32(c.ecx + 0x140u));  // 0020E3CB movss xmm2, dword ptr [ecx+0x140]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x24u);  // 0020E3D3 subss xmm2, [esp+0x24]
    c.xmm[1] = c.xmm[4];  // 0020E3D9 movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0020E3DC mulss xmm1, xmm4
    c.xmm[0] = c.xmm[3];  // 0020E3E0 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0020E3E3 mulss xmm0, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020E3E7 addss xmm1, xmm0
    c.xmm[0] = c.xmm[2];  // 0020E3EB movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020E3EE mulss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020E3F2 addss xmm1, xmm0
    if (!(c.xmm[1].f[0] > F(c.esp + 0x10u))) goto loc_0020E43B;  // 0020E3FB jbe 0x0020E43B
    c.xmm[0] = c.xmm[7];  // 0020E3FD movaps xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0020E400 mulss xmm0, xmm4
    c.xmm[4] = c.xmm[6];  // 0020E404 movaps xmm4, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0020E407 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0020E40B addss xmm0, xmm4
    c.xmm[3] = c.xmm[5];  // 0020E40F movaps xmm3, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020E412 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0020E416 addss xmm0, xmm3
    c.xmm[2] = c.xmm[0];  // 0020E41A movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0020E41D mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 0020E421 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0020E424 mulss xmm0, [0x0083EB24]
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_0020E43B;  // 0020E42F jnb 0x0020E43B
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0020E431 movss [esp+0x10], xmm1
    W32(c.esp + 0xCu, c.eax);  // 0020E437 mov [esp+0x0C], eax
loc_0020E43B:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x1382u)))));  // 0020E43B movsx eax, word ptr [eax+0x1382]
    c.eax = c.eax + 1u;  // 0020E442 inc eax
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0020E480;  // 0020E446 jnl 0x0020E480
    c.edx = c.eax * 4 + 0x985384u;  // 0020E448 lea edx, [eax*4+0x985384]
loc_0020E450:
    c.eax = R32(c.edx);  // 0020E450 mov eax, [edx]
    if (c.eax == 0) goto loc_0020E475;  // 0020E454 jz 0x0020E475
    c.ecx = R32(c.eax + 0x1360u);  // 0020E456 mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0020E475;  // 0020E45E jl 0x0020E475
    c.ecx = R32(c.eax + 0x4u);  // 0020E460 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0020E463 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0020E466 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0020E46B shl esi, cl
    if (c.esi != 0) goto loc_0020E3A0;  // 0020E46F jnz 0x0020E3A0
loc_0020E475:
    c.edx = c.edx + 0x4u;  // 0020E475 add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0020E450;  // 0020E47E jl 0x0020E450
loc_0020E480:
    c.edi = R32(c.esp + 0xCu);  // 0020E480 mov edi, [esp+0x0C]
    if (c.edi != 0) goto loc_0020E57B;  // 0020E486 jnz 0x0020E57B
loc_0020E48C:
    c.edx = 0x985384u;  // 0020E48C mov edx, 0x985384
loc_0020E491:
    c.eax = R32(c.edx);  // 0020E491 mov eax, [edx]
    if (c.eax == 0) goto loc_0020E4B2;  // 0020E495 jz 0x0020E4B2
    c.ecx = R32(c.eax + 0x1360u);  // 0020E497 mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0020E4B2;  // 0020E49F jl 0x0020E4B2
    c.ecx = R32(c.eax + 0x4u);  // 0020E4A1 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0020E4A4 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0020E4A7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0020E4AC shl esi, cl
    if (c.esi != 0) goto loc_0020E4C2;  // 0020E4B0 jnz 0x0020E4C2
loc_0020E4B2:
    c.edx = c.edx + 0x4u;  // 0020E4B2 add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0020E491;  // 0020E4BB jl 0x0020E491
    goto loc_0020E56E;  // 0020E4BD jmp 0x0020E56E
loc_0020E4C2:
    c.ecx = R32(c.eax);  // 0020E4C2 mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2A0u)) & 0x4u) != 0) goto loc_0020E522;  // 0020E4CB jnz 0x0020E522
    LoadSS(c, 2, R32(c.ecx + 0x144u));  // 0020E4CD movss xmm2, dword ptr [ecx+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 0020E4D5 subss xmm2, [esp+0x28]
    LoadSS(c, 1, R32(c.ecx + 0x140u));  // 0020E4DB movss xmm1, dword ptr [ecx+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 0020E4E3 subss xmm1, [esp+0x24]
    LoadSS(c, 0, R32(c.ecx + 0x148u));  // 0020E4E9 movss xmm0, dword ptr [ecx+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0020E4F1 subss xmm0, [esp+0x2C]
    c.xmm[3] = c.xmm[2];  // 0020E4F7 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0020E4FA mulss xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0020E4FE mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 0020E502 movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0020E505 addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020E509 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0020E50D addss xmm0, xmm2
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_0020E522;  // 0020E516 jb 0x0020E522
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0020E518 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.eax);  // 0020E51E mov [esp+0x0C], eax
loc_0020E522:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x1382u)))));  // 0020E522 movsx eax, word ptr [eax+0x1382]
    c.eax = c.eax + 1u;  // 0020E529 inc eax
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0020E566;  // 0020E52D jnl 0x0020E566
    c.edx = c.eax * 4 + 0x985384u;  // 0020E52F lea edx, [eax*4+0x985384]
loc_0020E536:
    c.eax = R32(c.edx);  // 0020E536 mov eax, [edx]
    if (c.eax == 0) goto loc_0020E55B;  // 0020E53A jz 0x0020E55B
    c.ecx = R32(c.eax + 0x1360u);  // 0020E53C mov ecx, [eax+0x1360]
    if (int32_t(c.ecx) < 0) goto loc_0020E55B;  // 0020E544 jl 0x0020E55B
    c.ecx = R32(c.eax + 0x4u);  // 0020E546 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0020E549 mov ecx, [ecx+0x04]
    c.esi = 0x1u;  // 0020E54C mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0020E551 shl esi, cl
    if (c.esi != 0) goto loc_0020E4C2;  // 0020E555 jnz 0x0020E4C2
loc_0020E55B:
    c.edx = c.edx + 0x4u;  // 0020E55B add edx, 0x04
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0020E536;  // 0020E564 jl 0x0020E536
loc_0020E566:
    c.edi = R32(c.esp + 0xCu);  // 0020E566 mov edi, [esp+0x0C]
    if (c.edi != 0) goto loc_0020E57B;  // 0020E56C jnz 0x0020E57B
loc_0020E56E:
    Push(c, 0x83D480u);  // 0020E56E push 0x83D480
    CallAt(c, 0x00248AF0, 0x0020E578);  // 0020E573 call 0x00248AF0
    c.esp = c.esp + 0x4u;  // 0020E578 add esp, 0x04
loc_0020E57B:
    c.edx = R32(0x97A684u);  // 0020E57B mov edx, [0x0097A684]
    c.esi = R32(c.edi);  // 0020E581 mov esi, [edi]
    Push(c, c.edx);  // 0020E583 push edx
    CallAt(c, 0x002B75C0, 0x0020E589);  // 0020E584 call 0x002B75C0
    c.eax = R32(c.edi);  // 0020E589 mov eax, [edi]
    Push(c, 0x0u);  // 0020E58B push 0x00
    Push(c, c.eax);  // 0020E58D push eax
    CallAt(c, 0x002BE420, 0x0020E593);  // 0020E58E call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0020E593 add esp, 0x08
    c.edi = Pop(c);  // 0020E596 pop edi
    c.esi = Pop(c);  // 0020E597 pop esi
    c.ebx = Pop(c);  // 0020E598 pop ebx
    c.esp = c.ebp;  // 0020E599 mov esp, ebp
    c.ebp = Pop(c);  // 0020E59B pop ebp
    return Ret(c);  // 0020E59C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00206DC0) { decomp::Sentient_AimDirWithRandomMiss(ctx); }
DECOMP_FUNC(0020E0E0) { decomp::Actor_ForceFreeSlot(ctx); }
