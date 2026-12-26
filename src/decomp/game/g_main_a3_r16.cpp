// game / g_main, agent 3 round 16: small functions (0x2253E0, 0x248930, 0x2489C0, 0x248A40, 0x249C70, 0x24ADF0,
// 0x24AE40, 0x24CB70, 0x24CBA0, 0x24CFD0, 0x24D050).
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

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r16(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r16(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// G_HasPhysBody (002253E0): (eax a key) true when a body in the list at 0x8FCCF0 matches
void G_HasPhysBody(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x8FCDE4u);  // 002253E0 mov ecx, [0x008FCDE4]
    c.eax = 0x8FCCF0u;  // 002253E6 mov eax, 0x8FCCF0
    c.ecx = c.ecx * 4 + 0x8FCCF0u;  // 002253EB lea ecx, [ecx*4+0x8FCCF0]
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 002253F4 push esi
    if (ua == ub) goto loc_00225405;  // 002253F5 jz 0x00225405
loc_002253F7:
    c.esi = R32(c.eax);  // 002253F7 mov esi, [eax]
    if (R32(c.esi + 0x4u) == c.edx) goto loc_00225409;  // 002253FC jz 0x00225409
    c.eax = c.eax + 0x4u;  // 002253FE add eax, 0x04
    if (c.ecx != c.eax) goto loc_002253F7;  // 00225403 jnz 0x002253F7
loc_00225405:
    SetLow8(c.eax, 0u);  // 00225405 xor al, al
    c.esi = Pop(c);  // 00225407 pop esi
    return Ret(c);  // 00225408 ret
loc_00225409:
    SetLow8(c.eax, 0x1u);  // 00225409 mov al, 0x01
    c.esi = Pop(c);  // 0022540B pop esi
    return Ret(c);  // 0022540C ret
}

// G_TransposeAxis (00248930): (eax the axis, ecx the out) a 3x3 matrix transposed
void G_TransposeAxis(X86Context& c) {
    c.eax = c.eax + 0x18u;  // 00248930 add eax, 0x18
    c.ecx = c.ecx + 0x8u;  // 00248933 add ecx, 0x08
    c.edx = 0x3u;  // 00248936 mov edx, 0x03
    Push(c, c.esi);  // 0024893B push esi
    c.esp = c.esp;  // 0024893C lea esp, [esp]
loc_00248940:
    c.esi = R32(c.eax - 0x18u);  // 00248940 mov esi, [eax-0x18]
    W32(c.ecx - 0x8u, c.esi);  // 00248943 mov [ecx-0x08], esi
    c.esi = R32(c.eax - 0xCu);  // 00248946 mov esi, [eax-0x0C]
    W32(c.ecx - 0x4u, c.esi);  // 00248949 mov [ecx-0x04], esi
    c.esi = R32(c.eax);  // 0024894C mov esi, [eax]
    W32(c.ecx, c.esi);  // 0024894E mov [ecx], esi
    c.eax = c.eax + 0x4u;  // 00248950 add eax, 0x04
    c.ecx = c.ecx + 0xCu;  // 00248953 add ecx, 0x0C
    c.edx = c.edx - 1u;  // 00248956 dec edx
    if (c.edx != 0) goto loc_00248940;  // 00248957 jnz 0x00248940
    c.esi = Pop(c);  // 00248959 pop esi
    return Ret(c);  // 0024895A ret
}

// G_ClearEntityNames (002489C0): the names of the entities (0x84 bytes from 0x94D8E8) cleared and 0x985380 set to the
// first
void G_ClearEntityNames(X86Context& c) {
    c.eax = 0x94D8E8u;  // 002489C0 mov eax, 0x94D8E8
    goto loc_002489D0;  // 002489C5 jmp 0x002489D0
loc_002489D0:
    W8(c.eax, uint8_t(0x0u));  // 002489D0 mov byte ptr [eax], 0x00
    c.eax = c.eax + 0x84u;  // 002489D3 add eax, 0x84
    if (int32_t(c.eax) < int32_t(0x950228u)) goto loc_002489D0;  // 002489DD jl 0x002489D0
    W32(0x985380u, 0x94D8E8u);  // 002489DF mov dword ptr [0x00985380], 0x94D8E8
    return Ret(c);  // 002489E9 ret
}

// G_ClearEntityLinks (00248A40): the +0x74 word of each 0x84-byte entity from 0x94D95C cleared
void G_ClearEntityLinks(X86Context& c) {
    c.eax = 0x94D95Cu;  // 00248A40 mov eax, 0x94D95C
    goto loc_00248A50;  // 00248A45 jmp 0x00248A50
loc_00248A50:
    W32(c.eax, 0x0u);  // 00248A50 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x84u;  // 00248A56 add eax, 0x84
    if (int32_t(c.eax) < int32_t(0x95029Cu)) goto loc_00248A50;  // 00248A60 jl 0x00248A50
    return Ret(c);  // 00248A62 ret
}

// G_FindEntityIndex (00249C70): (eax the number) its index in the table at 0x985420
void G_FindEntityIndex(X86Context& c) {
    c.ecx = R32(0x985420u);  // 00249C70 mov ecx, [0x00985420]
    c.eax = 0u;  // 00249C76 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_00249C90;  // 00249C7A jle 0x00249C90
    c.edx = R32(0x9883A0u);  // 00249C7C mov edx, [0x009883A0]
loc_00249C82:
    if (c.edx == R32(c.eax * 8 + 0x985424u)) goto loc_00249C90;  // 00249C89 jz 0x00249C90
    c.eax = c.eax + 1u;  // 00249C8B inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00249C82;  // 00249C8E jl 0x00249C82
loc_00249C90:
    return Ret(c);  // 00249C90 ret
}

// G_IsPlayerInLevel (0024ADF0): (ecx the entity) 0 without a client, 1 for a bot, else whether the player's controller
// (0x95F4D8) has +0x6CC clear
void G_IsPlayerInLevel(X86Context& c) {
    c.eax = R32(c.ecx + 0x23Cu);  // 0024ADF0 mov eax, [ecx+0x23C]
    if (c.eax != 0) goto loc_0024ADFD;  // 0024ADF8 jnz 0x0024ADFD
loc_0024ADFA:
    c.eax = 0u;  // 0024ADFA xor eax, eax
    return Ret(c);  // 0024ADFC ret
loc_0024ADFD:
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3u)));  // 0024ADFD mov dl, byte ptr [ecx+0x03]
    if ((c.edx & 0xFF) == 0) {  // 0024AE02 jnz 0x0024AE0A
        c.eax = 0x1u;  // 0024AE04 mov eax, 0x01
        return Ret(c);  // 0024AE09 ret
    }
    if (R32(c.eax + 0x84u) == 0x5u) goto loc_0024ADFA;  // 0024AE11 jz 0x0024ADFA
    c.eax = uint32_t(R8(c.eax + 0x52Au));  // 0024AE13 movzx eax, byte ptr [eax+0x52A]
    c.ecx = R32(0x95F4D8u);  // 0024AE1A mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 0024AE20 mov edx, [ecx+eax*4]
    c.ecx = R32(c.edx + 0x6CCu);  // 0024AE23 mov ecx, [edx+0x6CC]
    c.eax = 0u;  // 0024AE29 xor eax, eax
    SetLow8(c.eax, (c.ecx == 0) ? 1u : 0u);  // 0024AE2D setz al
    return Ret(c);  // 0024AE30 ret
}

// G_ApproachAngles (0024AE40): (ecx the angles, edx the targets, xmm3 the step; the scale) each of the three angles
// moved toward its target by the step, wrapped
void G_ApproachAngles(X86Context& c) {
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x4u));  // 0024AE40 mulss xmm3, [esp+0x04]
    c.xmm[2] = X86Xmm{};  // 0024AE46 xorps xmm2, xmm2
    LoadSS(c, 1, R32(0x83EBCCu));  // 0024AE49 movss xmm1, dword ptr [0x0083EBCC]
    Push(c, c.esi);  // 0024AE51 push esi
    c.edx = c.edx - c.ecx;  // 0024AE52 sub edx, ecx
    c.esi = 0x3u;  // 0024AE54 mov esi, 0x03
    c.esp = c.esp;  // 0024AE59 lea esp, [esp]
loc_0024AE60:
    LoadSS(c, 0, R32(c.ecx));  // 0024AE60 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf_a3_r16(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0024AE67 lahf
    if (!EvenParity_a3_r16(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0024AF04;  // 0024AE6B jnp 0x0024AF04
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_0024AEB5;  // 0024AE74 jbe 0x0024AEB5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0024AE76 subss xmm0, xmm3
    W32(c.ecx, c.xmm[0].u[0]);  // 0024AE7A movss [ecx], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + c.ecx * 1));  // 0024AE7E addss xmm0, [edx+ecx*1]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0024AEA0;  // 0024AE86 jbe 0x0024AEA0
    goto loc_0024AE90;  // 0024AE88 jmp 0x0024AE90
loc_0024AE90:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0024AE90 addss xmm0, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_0024AE90;  // 0024AE97 jnbe 0x0024AE90
    W32(c.edx + c.ecx * 1, c.xmm[0].u[0]);  // 0024AE99 movss [edx+ecx*1], xmm0
    goto loc_0024AF04;  // 0024AE9E jmp 0x0024AF04
loc_0024AEA0:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0024AEAE;  // 0024AEA3 jb 0x0024AEAE
loc_0024AEA5:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0024AEA5 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_0024AEA5;  // 0024AEAC jnb 0x0024AEA5
loc_0024AEAE:
    W32(c.edx + c.ecx * 1, c.xmm[0].u[0]);  // 0024AEAE movss [edx+ecx*1], xmm0
    goto loc_0024AF04;  // 0024AEB3 jmp 0x0024AF04
loc_0024AEB5:
    c.xmm[0] = c.xmm[2];  // 0024AEB5 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0024AEB8 subss xmm0, xmm3
    if (!(c.xmm[0].f[0] > F(c.ecx))) goto loc_0024AF00;  // 0024AEBF jbe 0x0024AF00
    c.xmm[0] = c.xmm[3];  // 0024AEC1 movaps xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx));  // 0024AEC4 addss xmm0, [ecx]
    W32(c.ecx, c.xmm[0].u[0]);  // 0024AEC8 movss [ecx], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edx + c.ecx * 1));  // 0024AECC addss xmm0, [edx+ecx*1]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0024AEE6;  // 0024AED4 jbe 0x0024AEE6
loc_0024AED6:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0024AED6 addss xmm0, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_0024AED6;  // 0024AEDD jnbe 0x0024AED6
    W32(c.edx + c.ecx * 1, c.xmm[0].u[0]);  // 0024AEDF movss [edx+ecx*1], xmm0
    goto loc_0024AF04;  // 0024AEE4 jmp 0x0024AF04
loc_0024AEE6:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0024AEF9;  // 0024AEE9 jb 0x0024AEF9
    goto loc_0024AEF0;  // 0024AEEB jmp 0x0024AEF0
loc_0024AEF0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0024AEF0 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_0024AEF0;  // 0024AEF7 jnb 0x0024AEF0
loc_0024AEF9:
    W32(c.edx + c.ecx * 1, c.xmm[0].u[0]);  // 0024AEF9 movss [edx+ecx*1], xmm0
    goto loc_0024AF04;  // 0024AEFE jmp 0x0024AF04
loc_0024AF00:
    W32(c.ecx, c.xmm[2].u[0]);  // 0024AF00 movss [ecx], xmm2
loc_0024AF04:
    c.ecx = c.ecx + 0x4u;  // 0024AF04 add ecx, 0x04
    c.esi = c.esi - 1u;  // 0024AF07 dec esi
    if (c.esi != 0) goto loc_0024AE60;  // 0024AF08 jnz 0x0024AE60
    c.esi = Pop(c);  // 0024AF0E pop esi
    return Ret(c);  // 0024AF0F ret
}

// G_ClearHudElems (0024CB70): the first word of each 0x1C-byte record from 0x9881C8 cleared
void G_ClearHudElems(X86Context& c) {
    c.eax = 0x9881C8u;  // 0024CB70 mov eax, 0x9881C8
    goto loc_0024CB80;  // 0024CB75 jmp 0x0024CB80
loc_0024CB80:
    W32(c.eax, 0x0u);  // 0024CB80 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x1Cu;  // 0024CB86 add eax, 0x1C
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_0024CB80;  // 0024CB8E jl 0x0024CB80
    return Ret(c);  // 0024CB90 ret
}

// G_ClearHudElems2 (0024CBA0): the first word of each 0x1C-byte record from 0x9881C8 cleared (a second copy)
void G_ClearHudElems2(X86Context& c) {
    c.eax = 0x9881C8u;  // 0024CBA0 mov eax, 0x9881C8
    goto loc_0024CBB0;  // 0024CBA5 jmp 0x0024CBB0
loc_0024CBB0:
    W32(c.eax, 0x0u);  // 0024CBB0 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x1Cu;  // 0024CBB6 add eax, 0x1C
    if (int32_t(c.eax) < int32_t(0x988388u)) goto loc_0024CBB0;  // 0024CBBE jl 0x0024CBB0
    return Ret(c);  // 0024CBC0 ret
}

// G_FindFreeHudSlot (0024CFD0): (the outs) the first used/free slot pair found in the HUD tables at 0x985E30
void G_FindFreeHudSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0024CFD0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 0024CFD4 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 0024CFD8 push ebx
    Push(c, c.ebp);  // 0024CFD9 push ebp
    Push(c, c.esi);  // 0024CFDA push esi
    W32(c.eax, 0x0u);  // 0024CFDB mov dword ptr [eax], 0x00
    Push(c, c.edi);  // 0024CFE1 push edi
    W32(c.ecx, 0x0u);  // 0024CFE2 mov dword ptr [ecx], 0x00
    c.ebp = 0u;  // 0024CFE8 xor ebp, ebp
    c.ebx = 0x985E30u;  // 0024CFEA mov ebx, 0x985E30
loc_0024CFF0:
    c.edi = 0u;  // 0024CFF0 xor edi, edi
    c.edx = c.ebx;  // 0024CFF2 mov edx, ebx
loc_0024CFF4:
    c.ecx = R32(c.edx);  // 0024CFF4 mov ecx, [edx]
    c.eax = c.ecx;  // 0024CFF6 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0024CFF8 and eax, 0xFFF
    c.esi = 0u;  // 0024CFFD xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024D019;  // 0024D004 jnl 0x0024D019
    c.ecx = c.ecx >> 12u;  // 0024D006 shr ecx, 0x0C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0024D019;  // 0024D010 jnz 0x0024D019
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0024D012 mov esi, [eax*8+0x97A968]
loc_0024D019:
    if (c.esi != R32(c.esp + 0x14u)) {  // 0024D01D jz 0x0024D03C
        c.edi = c.edi + 1u;  // 0024D01F inc edi
        c.edx = c.edx + 0x4u;  // 0024D020 add edx, 0x04
        if (int32_t(c.edi) < int32_t(0x20u)) goto loc_0024CFF4;  // 0024D026 jl 0x0024CFF4
        c.ebx = c.ebx + 0x80u;  // 0024D028 add ebx, 0x80
        c.ebp = c.ebp + 1u;  // 0024D02E inc ebp
        if (int32_t(c.ebx) < int32_t(0x985EB0u)) goto loc_0024CFF0;  // 0024D035 jl 0x0024CFF0
        c.edi = Pop(c);  // 0024D037 pop edi
        c.esi = Pop(c);  // 0024D038 pop esi
        c.ebp = Pop(c);  // 0024D039 pop ebp
        c.ebx = Pop(c);  // 0024D03A pop ebx
        return Ret(c);  // 0024D03B ret
    }
    c.edx = R32(c.esp + 0x18u);  // 0024D03C mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 0024D040 mov eax, [esp+0x1C]
    W32(c.edx, c.ebp);  // 0024D044 mov [edx], ebp
    W32(c.eax, c.edi);  // 0024D046 mov [eax], edi
    c.edi = Pop(c);  // 0024D048 pop edi
    c.esi = Pop(c);  // 0024D049 pop esi
    c.ebp = Pop(c);  // 0024D04A pop ebp
    c.ebx = Pop(c);  // 0024D04B pop ebx
    return Ret(c);  // 0024D04C ret
}

// G_AllocObjective (0024D050): the first free 0x7C-byte objective from 0x94CC88 set up with defaults and returned, else
// 0
void G_AllocObjective(X86Context& c) {
    c.ecx = 0u;  // 0024D050 xor ecx, ecx
    c.edx = 0u;  // 0024D052 xor edx, edx
    c.eax = 0u;  // 0024D054 xor eax, eax
loc_0024D056:
    if (R32(c.eax + 0x94CC88u) != c.ecx) {  // 0024D05C jz 0x0024D06C
        c.eax = c.eax + 0x7Cu;  // 0024D05E add eax, 0x7C
        c.edx = c.edx + 1u;  // 0024D061 inc edx
        if (c.eax < 0x7C0u) goto loc_0024D056;  // 0024D067 jb 0x0024D056
        c.eax = 0u;  // 0024D069 xor eax, eax
        return Ret(c);  // 0024D06B ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0024D06C movss xmm0, dword ptr [0x0083EB20]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x7Cu));  // 0024D074 imul edx, edx, 0x7C
    c.eax = c.edx + 0x94CC88u;  // 0024D077 lea eax, [edx+0x94CC88]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 0024D07D movss [eax+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 0024D082 xorps xmm0, xmm0
    W32(c.eax, 0x1u);  // 0024D085 mov dword ptr [eax], 0x01
    W32(c.eax + 0x4u, c.ecx);  // 0024D08B mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0024D08E mov [eax+0x08], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0024D091 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0024D094 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 0024D097 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, 0xFFFFFFFFu);  // 0024D09A mov dword ptr [eax+0x1C], 0xFFFFFFFF
    W32(c.eax + 0x20u, c.ecx);  // 0024D0A1 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0024D0A4 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 0024D0A7 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 0024D0AA mov [eax+0x2C], ecx
    W32(c.eax + 0x6Cu, c.xmm[0].u[0]);  // 0024D0AD movss [eax+0x6C], xmm0
    W32(c.eax + 0x30u, c.ecx);  // 0024D0B2 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 0024D0B5 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 0024D0B8 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 0024D0BB mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 0024D0BE mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.ecx);  // 0024D0C1 mov [eax+0x44], ecx
    W32(c.eax + 0x48u, c.ecx);  // 0024D0C4 mov [eax+0x48], ecx
    W32(c.eax + 0x5Cu, c.ecx);  // 0024D0C7 mov [eax+0x5C], ecx
    W32(c.eax + 0x60u, c.ecx);  // 0024D0CA mov [eax+0x60], ecx
    W32(c.eax + 0x64u, c.xmm[0].u[0]);  // 0024D0CD movss [eax+0x64], xmm0
    W32(c.eax + 0x68u, c.ecx);  // 0024D0D2 mov [eax+0x68], ecx
    return Ret(c);  // 0024D0D5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002253E0) { decomp::G_HasPhysBody(ctx); }
DECOMP_FUNC(00248930) { decomp::G_TransposeAxis(ctx); }
DECOMP_FUNC(002489C0) { decomp::G_ClearEntityNames(ctx); }
DECOMP_FUNC(00248A40) { decomp::G_ClearEntityLinks(ctx); }
DECOMP_FUNC(00249C70) { decomp::G_FindEntityIndex(ctx); }
DECOMP_FUNC(0024ADF0) { decomp::G_IsPlayerInLevel(ctx); }
DECOMP_FUNC(0024AE40) { decomp::G_ApproachAngles(ctx); }
DECOMP_FUNC(0024CB70) { decomp::G_ClearHudElems(ctx); }
DECOMP_FUNC(0024CBA0) { decomp::G_ClearHudElems2(ctx); }
DECOMP_FUNC(0024CFD0) { decomp::G_FindFreeHudSlot(ctx); }
DECOMP_FUNC(0024D050) { decomp::G_AllocObjective(ctx); }
