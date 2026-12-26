// qcommon / qcommon_fs, agent 3 round 16: small functions (0x23C9D0, 0x28C650, 0x293A10, 0x2941D0, 0x294210, 0x2959E0,
// 0x295D30, 0x295D50).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r16(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r16(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r16(c, 0));
    x87_pop(c);
}

// FS_MatrixIsIdentity (0023C9D0): (eax the matrix) the scale and axis checks of a transform
void FS_MatrixIsIdentity(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;  // 0023C9D0 sub esp, 0x10
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 0023C9D3 movss xmm2, dword ptr [eax+0x18]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 0023C9D8 movss xmm1, dword ptr [eax+0x1C]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 0023C9DD movss xmm0, dword ptr [eax+0x14]
    c.xmm[3] = c.xmm[2];  // 0023C9E2 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0023C9E5 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 0023C9E9 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0023C9EC mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 0023C9F0 movss xmm1, dword ptr [eax+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0023C9F5 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0023C9F9 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x24u));  // 0023C9FD movss xmm3, dword ptr [eax+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0023CA02 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax + 0x28u));  // 0023CA06 movss xmm2, dword ptr [eax+0x28]
    c.xmm[4] = c.xmm[3];  // 0023CA0B movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0023CA0E mulss xmm4, xmm3
    c.xmm[3] = c.xmm[2];  // 0023CA12 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0023CA15 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x2Cu));  // 0023CA19 movss xmm2, dword ptr [eax+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 0023CA1E mulss xmm1, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0023CA22 addss xmm1, xmm4
    LoadSS(c, 4, R32(c.eax + 0x30u));  // 0023CA26 movss xmm4, dword ptr [eax+0x30]
    c.xmm[5] = c.xmm[4];  // 0023CA2B movaps xmm5, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0023CA2E addss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(c.eax + 0x34u));  // 0023CA35 movss xmm3, dword ptr [eax+0x34]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0023CA3A mulss xmm5, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 0023CA3E mulss xmm2, xmm2
    c.xmm[4] = c.xmm[3];  // 0023CA42 movaps xmm4, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0023CA45 addss xmm2, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0023CA49 mulss xmm4, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0023CA4D addss xmm2, xmm4
    W32(c.esp, c.xmm[0].u[0]);  // 0023CA51 movss [esp], xmm0
    if (fa > fb) {  // 0023CA56 jbe 0x0023CA60
        c.xmm[0] = c.xmm[1];  // 0023CA58 movaps xmm0, xmm1
        W32(c.esp, c.xmm[0].u[0]);  // 0023CA5B movss [esp], xmm0
    }
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0023CA63 jbe 0x0023CA6A
        W32(c.esp, c.xmm[2].u[0]);  // 0023CA65 movss [esp], xmm2
    }
    x87_push(c, double(F(c.esp)));  // 0023CA6A fld [esp]
    c.ecx = R32(c.eax + 0x54u);  // 0023CA6D mov ecx, [eax+0x54]
    ua = c.ecx;
    { ST_a3_r16(c, 0) = x87_prec(c, std::sqrt(ST_a3_r16(c, 0))); }  // 0023CA72 fsqrt
    FstpF_a3_r16(c, c.esp);  // 0023CA74 fstp [esp]
    if (ua == 0) goto loc_0023CB1E;  // 0023CA77 jz 0x0023CB1E
    c.ecx = R32(c.ecx + 0x38u);  // 0023CA7D mov ecx, [ecx+0x38]
    if (c.ecx != 0) {  // 0023CA82 jz 0x0023CAA3
        LoadSS(c, 6, R32(c.ecx));  // 0023CA84 movss xmm6, dword ptr [ecx]
        LoadSS(c, 5, R32(c.ecx + 0x4u));  // 0023CA88 movss xmm5, dword ptr [ecx+0x04]
        LoadSS(c, 4, R32(c.ecx + 0x8u));  // 0023CA8D movss xmm4, dword ptr [ecx+0x08]
        LoadSS(c, 3, R32(c.ecx + 0x10u));  // 0023CA92 movss xmm3, dword ptr [ecx+0x10]
        LoadSS(c, 2, R32(c.ecx + 0x14u));  // 0023CA97 movss xmm2, dword ptr [ecx+0x14]
        LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0023CA9C movss xmm1, dword ptr [ecx+0x18]
        goto loc_0023CAC7;  // 0023CAA1 jmp 0x0023CAC7
    }
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0023CAA3 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 0023CAA9 movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 0023CAAF movss xmm3, dword ptr [esp+0x04]
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 0023CAB5 movss xmm4, dword ptr [esp+0x0C]
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 0023CABB movss xmm5, dword ptr [esp+0x08]
    LoadSS(c, 6, R32(c.esp + 0x4u));  // 0023CAC1 movss xmm6, dword ptr [esp+0x04]
loc_0023CAC7:
    LoadSS(c, 0, R32(c.esp));  // 0023CAC7 movss xmm0, dword ptr [esp]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0023CACC mulss xmm6, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], F(c.eax + 0x3Cu));  // 0023CAD0 addss xmm6, [eax+0x3C]
    W32(c.esi, c.xmm[6].u[0]);  // 0023CAD5 movss [esi], xmm6
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0023CAD9 mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.eax + 0x40u));  // 0023CADD addss xmm5, [eax+0x40]
    W32(c.esi + 0x4u, c.xmm[5].u[0]);  // 0023CAE2 movss [esi+0x04], xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0023CAE7 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(c.eax + 0x44u));  // 0023CAEB addss xmm4, [eax+0x44]
    W32(c.esi + 0x8u, c.xmm[4].u[0]);  // 0023CAF0 movss [esi+0x08], xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023CAF5 mulss xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.eax + 0x3Cu));  // 0023CAF9 addss xmm3, [eax+0x3C]
    W32(c.edx, c.xmm[3].u[0]);  // 0023CAFE movss [edx], xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0023CB02 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x40u));  // 0023CB06 addss xmm2, [eax+0x40]
    W32(c.edx + 0x4u, c.xmm[2].u[0]);  // 0023CB0B movss [edx+0x04], xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023CB10 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x44u));  // 0023CB14 addss xmm1, [eax+0x44]
    W32(c.edx + 0x8u, c.xmm[1].u[0]);  // 0023CB19 movss [edx+0x08], xmm1
loc_0023CB1E:
    c.esp = c.esp + 0x10u;  // 0023CB1E add esp, 0x10
    return Ret(c);  // 0023CB21 ret
}

// Stream_FindByName (0028C650): (edx the list) the matching entry's +0x74, else -1
void Stream_FindByName(X86Context& c) {
    c.ecx = R32(c.edx + 0x368u);  // 0028C650 mov ecx, [edx+0x368]
    if (c.ecx != 0) {  // 0028C658 jz 0x0028C65E
        c.eax = R32(c.ecx);  // 0028C65A mov eax, [ecx]
        goto loc_0028C660;  // 0028C65C jmp 0x0028C660
    }
    c.eax = 0u;  // 0028C65E xor eax, eax
loc_0028C660:
    c.edx = c.edx + 0x36Cu;  // 0028C660 add edx, 0x36C
    if (c.ecx == c.edx) goto loc_0028C67D;  // 0028C668 jz 0x0028C67D
    if (c.eax == 0) goto loc_0028C67D;  // 0028C66C jz 0x0028C67D
    c.edi = c.edi;  // 0028C66E mov edi, edi
loc_0028C670:
    if (R32(c.ecx + 0x48u) == c.esi) goto loc_0028C681;  // 0028C673 jz 0x0028C681
    c.ecx = c.eax;  // 0028C675 mov ecx, eax
    c.eax = R32(c.eax);  // 0028C677 mov eax, [eax]
    if (c.eax != 0) goto loc_0028C670;  // 0028C67B jnz 0x0028C670
loc_0028C67D:
    c.eax = c.eax | 0xFFFFFFFFu;  // 0028C67D or eax, 0xFFFFFFFF
    return Ret(c);  // 0028C680 ret
loc_0028C681:
    c.eax = R32(c.ecx + 0x74u);  // 0028C681 mov eax, [ecx+0x74]
    return Ret(c);  // 0028C684 ret
}

// Com_MemCmp16 (00293A10): (the blocks, the size) compares blocks 16 bytes at a time
void Com_MemCmp16(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00293A10 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00293A11 mov ebx, [esp+0x10]
    ua = c.ebx; ub = 0x10u;
    Push(c, c.ebp);  // 00293A18 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00293A19 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00293A1D push esi
    Push(c, c.edi);  // 00293A1E push edi
    c.edi = R32(c.esp + 0x18u);  // 00293A1F mov edi, [esp+0x18]
    if (ua < ub) goto loc_00293A71;  // 00293A23 jb 0x00293A71
    c.esi = c.ebx;  // 00293A25 mov esi, ebx
    c.esi = c.esi >> 4u;  // 00293A27 shr esi, 0x04
    c.edx = 0u;  // 00293A2A xor edx, edx
    if (int32_t(c.esi) == 0) goto loc_00293A71;  // 00293A2E jbe 0x00293A71
    c.ecx = c.edi + 0x4u;  // 00293A30 lea ecx, [edi+0x04]
    c.eax = c.ebp + 0xCu;  // 00293A33 lea eax, [ebp+0x0C]
    c.edi = c.edi - c.ebp;  // 00293A36 sub edi, ebp
loc_00293A38:
    c.ebp = R32(c.edi + c.eax * 1);  // 00293A38 mov ebp, [edi+eax*1]
    c.ebx = R32(c.eax);  // 00293A3B mov ebx, [eax]
    c.ebx = c.ebx - c.ebp;  // 00293A3D sub ebx, ebp
    c.ebp = R32(c.eax - 0xCu);  // 00293A3F mov ebp, [eax-0x0C]
    c.ebp = c.ebp - R32(c.ecx - 0x4u);  // 00293A42 sub ebp, [ecx-0x04]
    c.ebx = c.ebx | c.ebp;  // 00293A45 or ebx, ebp
    c.ebp = R32(c.eax - 0x4u);  // 00293A47 mov ebp, [eax-0x04]
    c.ebp = c.ebp - R32(c.ecx + 0x4u);  // 00293A4A sub ebp, [ecx+0x04]
    c.ebx = c.ebx | c.ebp;  // 00293A4D or ebx, ebp
    c.ebp = R32(c.eax - 0x8u);  // 00293A4F mov ebp, [eax-0x08]
    c.ebp = c.ebp - R32(c.ecx);  // 00293A52 sub ebp, [ecx]
    c.ebx = c.ebx | c.ebp;  // 00293A54 or ebx, ebp
    if (c.ebx != 0) goto loc_00293A9D;  // 00293A56 jnz 0x00293A9D
    c.edx = c.edx + 0x4u;  // 00293A58 add edx, 0x04
    c.eax = c.eax + 0x10u;  // 00293A5B add eax, 0x10
    c.ecx = c.ecx + 0x10u;  // 00293A5E add ecx, 0x10
    if (c.edx < c.esi) goto loc_00293A38;  // 00293A63 jb 0x00293A38
    c.edi = R32(c.esp + 0x18u);  // 00293A65 mov edi, [esp+0x18]
    c.ebx = R32(c.esp + 0x1Cu);  // 00293A69 mov ebx, [esp+0x1C]
    c.ebp = R32(c.esp + 0x14u);  // 00293A6D mov ebp, [esp+0x14]
loc_00293A71:
    if (((c.ebx & 0xFF) & 0xFu) == 0) goto loc_00293A93;  // 00293A74 jz 0x00293A93
    c.eax = c.ebx;  // 00293A76 mov eax, ebx
    c.eax = c.eax & 0xFFFFFFF0u;  // 00293A78 and eax, 0xFFFFFFF0
    if (c.eax >= c.ebx) goto loc_00293A93;  // 00293A7D jnb 0x00293A93
    c.esi = c.edi;  // 00293A7F mov esi, edi
    c.ecx = c.eax + c.ebp * 1;  // 00293A81 lea ecx, [eax+ebp*1]
    c.esi = c.esi - c.ebp;  // 00293A84 sub esi, ebp
loc_00293A86:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00293A86 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) != uint32_t(R8(c.ecx + c.esi * 1))) goto loc_00293A9D;  // 00293A8B jnz 0x00293A9D
    c.eax = c.eax + 1u;  // 00293A8D inc eax
    c.ecx = c.ecx + 1u;  // 00293A8E inc ecx
    if (c.eax < c.ebx) goto loc_00293A86;  // 00293A91 jb 0x00293A86
loc_00293A93:
    c.edi = Pop(c);  // 00293A93 pop edi
    c.esi = Pop(c);  // 00293A94 pop esi
    c.ebp = Pop(c);  // 00293A95 pop ebp
    c.eax = 0x1u;  // 00293A96 mov eax, 0x01
    c.ebx = Pop(c);  // 00293A9B pop ebx
    return Ret(c);  // 00293A9C ret
loc_00293A9D:
    c.edi = Pop(c);  // 00293A9D pop edi
    c.esi = Pop(c);  // 00293A9E pop esi
    c.ebp = Pop(c);  // 00293A9F pop ebp
    c.eax = 0u;  // 00293AA0 xor eax, eax
    c.ebx = Pop(c);  // 00293AA2 pop ebx
    return Ret(c);  // 00293AA3 ret
}

// AngleNormalize180Step (002941D0): (xmm0 the angle) brought into -180..180 by steps of 360
void AngleNormalize180Step(X86Context& c) {
    LoadSS(c, 1, R32(0x83EBD0u));  // 002941D0 movss xmm1, dword ptr [0x0083EBD0]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002941EF;  // 002941DB jb 0x002941EF
    LoadSS(c, 2, R32(0x83EBCCu));  // 002941DD movss xmm2, dword ptr [0x0083EBCC]
loc_002941E5:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002941E5 addss xmm0, xmm2
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002941E5;  // 002941EC jnb 0x002941E5
    return Ret(c);  // 002941EE ret
loc_002941EF:
    LoadSS(c, 1, R32(0x83EB60u));  // 002941EF movss xmm1, dword ptr [0x0083EB60]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0029420D;  // 002941FA jbe 0x0029420D
    LoadSS(c, 2, R32(0x83EBCCu));  // 002941FC movss xmm2, dword ptr [0x0083EBCC]
loc_00294204:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00294204 subss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00294204;  // 0029420B jnbe 0x00294204
loc_0029420D:
    return Ret(c);  // 0029420D ret
}

// AngleNormalize360Step (00294210): (xmm0 the angle) brought into 0..360 by steps of 360
void AngleNormalize360Step(X86Context& c) {
    c.xmm[1] = X86Xmm{};  // 00294210 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0029422A;  // 00294216 jbe 0x0029422A
    LoadSS(c, 2, R32(0x83EBCCu));  // 00294218 movss xmm2, dword ptr [0x0083EBCC]
loc_00294220:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00294220 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00294220;  // 00294227 jnbe 0x00294220
    return Ret(c);  // 00294229 ret
loc_0029422A:
    LoadSS(c, 1, R32(0x83EBCCu));  // 0029422A movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_00294240;  // 00294235 jb 0x00294240
loc_00294237:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00294237 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_00294237;  // 0029423E jnb 0x00294237
loc_00294240:
    return Ret(c);  // 00294240 ret
}

// VecsNearlyEqual (002959E0): (eax, edx the vectors, the count) 1 when each pair differs by less than 0x83EBDC, else 0
void VecsNearlyEqual(X86Context& c) {
    LoadSS(c, 1, R32(0x83EBDCu));  // 002959E0 movss xmm1, dword ptr [0x0083EBDC]
    c.ecx = 0u;  // 002959E8 xor ecx, ecx
    c.edx = c.edx - c.eax;  // 002959EA sub edx, eax
    c.esp = c.esp;  // 002959EC lea esp, [esp]
loc_002959F0:
    LoadSS(c, 0, R32(c.eax + c.edx * 1));  // 002959F0 movss xmm0, dword ptr [eax+edx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002959F5 subss xmm0, [eax]
    c.xmm[2] = c.xmm[0];  // 002959F9 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002959FC mulss xmm2, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) {  // 00295A03 jnbe 0x00295A14
        c.ecx = c.ecx + 1u;  // 00295A05 inc ecx
        c.eax = c.eax + 0x4u;  // 00295A06 add eax, 0x04
        if (int32_t(c.ecx) < int32_t(0x3u)) goto loc_002959F0;  // 00295A0C jl 0x002959F0
        c.eax = 0x1u;  // 00295A0E mov eax, 0x01
        return Ret(c);  // 00295A13 ret
    }
    c.eax = 0u;  // 00295A14 xor eax, eax
    return Ret(c);  // 00295A16 ret
}

// Com_LastAlloc (00295D30): the last block in the list at 0x95F578
void Com_LastAlloc(X86Context& c) {
    c.eax = R32(0x95F578u);  // 00295D30 mov eax, [0x0095F578]
    if (c.eax == 0) goto loc_00295D46;  // 00295D37 jz 0x00295D46
    c.esp = c.esp;  // 00295D39 lea esp, [esp]
loc_00295D40:
    c.eax = R32(c.eax);  // 00295D40 mov eax, [eax]
    if (c.eax != 0) goto loc_00295D40;  // 00295D44 jnz 0x00295D40
loc_00295D46:
    return Ret(c);  // 00295D46 ret
}

// Com_InsertAllocSorted (00295D50): (edx the block) linked into the list at 0x95F578 by its +0xC
void Com_InsertAllocSorted(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0xCu);  // 00295D50 mov eax, [edx+0x0C]
    ua = c.eax;
    c.eax = R32(0x95F578u);  // 00295D55 mov eax, [0x0095F578]
    if (ua == 0) goto loc_00295D7E;  // 00295D5A jz 0x00295D7E
    if (c.eax == 0) goto loc_00295D7E;  // 00295D5E jz 0x00295D7E
    if (R32(c.eax) == 0x0u) goto loc_00295D77;  // 00295D63 jz 0x00295D77
    Push(c, c.esi);  // 00295D65 push esi
loc_00295D66:
    c.ecx = R32(c.eax);  // 00295D66 mov ecx, [eax]
    c.esi = R32(c.ecx + 0xCu);  // 00295D68 mov esi, [ecx+0x0C]
    if (c.esi == 0) {  // 00295D6D jnz 0x00295D76
        c.eax = c.ecx;  // 00295D6F mov eax, ecx
        if (R32(c.eax) != 0x0u) goto loc_00295D66;  // 00295D74 jnz 0x00295D66
    }
    c.esi = Pop(c);  // 00295D76 pop esi
loc_00295D77:
    c.ecx = R32(c.eax);  // 00295D77 mov ecx, [eax]
    W32(c.edx, c.ecx);  // 00295D79 mov [edx], ecx
    W32(c.eax, c.edx);  // 00295D7B mov [eax], edx
    return Ret(c);  // 00295D7D ret
loc_00295D7E:
    W32(c.edx, c.eax);  // 00295D7E mov [edx], eax
    W32(0x95F578u, c.edx);  // 00295D80 mov [0x0095F578], edx
    return Ret(c);  // 00295D86 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0023C9D0) { decomp::FS_MatrixIsIdentity(ctx); }
DECOMP_FUNC(0028C650) { decomp::Stream_FindByName(ctx); }
DECOMP_FUNC(00293A10) { decomp::Com_MemCmp16(ctx); }
DECOMP_FUNC(002941D0) { decomp::AngleNormalize180Step(ctx); }
DECOMP_FUNC(00294210) { decomp::AngleNormalize360Step(ctx); }
DECOMP_FUNC(002959E0) { decomp::VecsNearlyEqual(ctx); }
DECOMP_FUNC(00295D30) { decomp::Com_LastAlloc(ctx); }
DECOMP_FUNC(00295D50) { decomp::Com_InsertAllocSorted(ctx); }
