// anim/xanim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// AnimTree_HasActiveLeaf_r (002AEE60)
// AnimTree_HasActiveLeaf_r (cdecl: tree info, node): AL 1 when the node's anim has a weight other than 0 and it is a
// leaf or one of its children has one. eax from the game's lahf, node and calls; xmm0 the last weight read
void AnimTree_HasActiveLeaf_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x8u);  // 002AEE60 mov edx, [esp+0x08]
    Push(c, c.ebp);  // 002AEE64 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002AEE65 mov ebp, [esp+0x08]
    SetLow16(c.eax, uint32_t(R16(c.ebp + c.edx * 2 + 0x18u)));  // 002AEE69 mov ax, word ptr [ebp+edx*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 002AEE71 jz 0x002AEE91
        c.eax = (c.eax & 0xFFFF);  // 002AEE73 movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 002AEE76 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 002AEE79 shl eax, 0x04
        LoadSS(c, 0, R32(c.eax + 0x965D14u));  // 002AEE7C movss xmm0, dword ptr [eax+0x965D14]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002AEE8B lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AEE95;  // 002AEE8F jp 0x002AEE95
    }
    SetLow8(c.eax, 0u);  // 002AEE91 xor al, al
    c.ebp = Pop(c);  // 002AEE93 pop ebp
    return Ret(c);  // 002AEE94 ret
loc_002AEE95:
    c.ecx = R32(c.ebp + 0x8u);  // 002AEE95 mov ecx, [ebp+0x08]
    c.ecx = c.ecx + 0x4u;  // 002AEE98 add ecx, 0x04
    Push(c, c.esi);  // 002AEE9B push esi
    ua = c.edx; ub = R32(c.ecx);
    c.eax = c.edx;  // 002AEE9E mov eax, edx
    if (ua >= ub) {  // 002AEEA0 jb 0x002AEEA4
        c.eax = 0u;  // 002AEEA2 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002AEEA4 mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEEA7 imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002AEEAA add eax, edx
    Push(c, c.ebx);  // 002AEEAC push ebx
    c.ebx = c.eax;  // 002AEEAD mov ebx, eax
    Push(c, c.edi);  // 002AEEAF push edi
    c.edi = uint32_t(R16(c.ebx + 0x20u));  // 002AEEB0 movzx edi, word ptr [ebx+0x20]
    if (c.edi == 0) goto loc_002AEEE0;  // 002AEEB6 jz 0x002AEEE0
    c.esi = 0u;  // 002AEEB8 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002AEED9;  // 002AEEBC jle 0x002AEED9
    // 002AEEBE mov edi, edi (filler)
loc_002AEEC0:
    c.ecx = uint32_t(R16(c.ebx + 0x36u));  // 002AEEC0 movzx ecx, word ptr [ebx+0x36]
    c.ecx = c.ecx + c.esi;  // 002AEEC4 add ecx, esi
    Push(c, c.ecx);  // 002AEEC6 push ecx
    Push(c, c.ebp);  // 002AEEC7 push ebp
    CallAt(c, 0x002AEE60, 0x002AEECD);  // 002AEEC8 call 0x002AEE60
    c.esp = c.esp + 0x8u;  // 002AEECD add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002AEEE0;  // 002AEED2 jnz 0x002AEEE0
    c.esi = c.esi + 1u;  // 002AEED4 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002AEEC0;  // 002AEED7 jl 0x002AEEC0
loc_002AEED9:
    c.edi = Pop(c);  // 002AEED9 pop edi
    c.ebx = Pop(c);  // 002AEEDA pop ebx
    c.esi = Pop(c);  // 002AEEDB pop esi
    SetLow8(c.eax, 0u);  // 002AEEDC xor al, al
    c.ebp = Pop(c);  // 002AEEDE pop ebp
    return Ret(c);  // 002AEEDF ret
loc_002AEEE0:
    c.edi = Pop(c);  // 002AEEE0 pop edi
    c.ebx = Pop(c);  // 002AEEE1 pop ebx
    c.esi = Pop(c);  // 002AEEE2 pop esi
    SetLow8(c.eax, 0x1u);  // 002AEEE3 mov al, 0x01
    c.ebp = Pop(c);  // 002AEEE5 pop ebp
    return Ret(c);  // 002AEEE6 ret
}

// AnimTree_GetAvgFrequency_r (002AF0A0)
// AnimTree_GetAvgFrequency_r (cdecl: node; the tree info at 0x928588): xmm0 the node's frequency: for a leaf 1 over
// its anim data's length (+0x38; 0 for length 0, 1 without data), else the children's frequencies times their rates
// (+0x28) weighted by their weights (+0x24) over the weights' sum (kept in the node's argument slot), 0 for no
// weight. eax as the game's lahf and calls leave it
void AnimTree_GetAvgFrequency_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = R32(0x928588u);  // 002AF0A0 mov ecx, [0x00928588]
    c.ecx = R32(c.ecx + 0x8u);  // 002AF0A6 mov ecx, [ecx+0x08]
    c.eax = R32(c.esp + 0x4u);  // 002AF0A9 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 002AF0AD mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002AF0B0 add ecx, 0x04
    c.esp = c.esp - 0x10u;  // 002AF0B3 sub esp, 0x10
    if (c.eax >= c.edx) {  // 002AF0B8 jb 0x002AF0BC
        c.eax = 0u;  // 002AF0BA xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002AF0BC mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AF0BF imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002AF0C2 add eax, edx
    Push(c, c.ebx);  // 002AF0C4 push ebx
    c.ebx = c.eax;  // 002AF0C5 mov ebx, eax
    Push(c, c.ebp);  // 002AF0C7 push ebp
    c.ebp = uint32_t(R16(c.ebx + 0x20u));  // 002AF0C8 movzx ebp, word ptr [ebx+0x20]
    if (c.ebp == 0) {  // 002AF0CE jnz 0x002AF10C
        c.ebx = R32(c.ebx + 0x24u);  // 002AF0D0 mov ebx, [ebx+0x24]
        if (c.ebx != 0) {  // 002AF0D5 jz 0x002AF0FE
            LoadSS(c, 1, R32(c.ebx + 0x38u));  // 002AF0D7 movss xmm1, dword ptr [ebx+0x38]
            c.xmm[0] = X86Xmm{};  // 002AF0DC xorps xmm0, xmm0
            SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AF0E2 lahf
            if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AF1EF;  // 002AF0E6 jnp 0x002AF1EF
            LoadSS(c, 0, R32(0x83EB20u));  // 002AF0EC movss xmm0, dword ptr [0x0083EB20]
            c.ebp = Pop(c);  // 002AF0F4 pop ebp
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002AF0F5 divss xmm0, xmm1
            c.ebx = Pop(c);  // 002AF0F9 pop ebx
            c.esp = c.esp + 0x10u;  // 002AF0FA add esp, 0x10
            return Ret(c);  // 002AF0FD ret
        }
        LoadSS(c, 0, R32(0x83EB20u));  // 002AF0FE movss xmm0, dword ptr [0x0083EB20]
        c.ebp = Pop(c);  // 002AF106 pop ebp
        c.ebx = Pop(c);  // 002AF107 pop ebx
        c.esp = c.esp + 0x10u;  // 002AF108 add esp, 0x10
        return Ret(c);  // 002AF10B ret
    }
    c.xmm[0] = X86Xmm{};  // 002AF10C xorps xmm0, xmm0
    Push(c, c.edi);  // 002AF10F push edi
    c.edi = 0u;  // 002AF110 xor edi, edi
    ua = c.ebp;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002AF114 movss [esp+0x20], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002AF11A movss [esp+0x0C], xmm0
    if (int32_t(ua) <= 0) goto loc_002AF1EE;  // 002AF120 jle 0x002AF1EE
    Push(c, c.esi);  // 002AF126 push esi
    goto loc_002AF130;  // 002AF127 jmp 0x002AF130
loc_002AF130:
    c.edx = uint32_t(R16(c.ebx + 0x36u));  // 002AF130 movzx edx, word ptr [ebx+0x36]
    c.eax = R32(0x928588u);  // 002AF134 mov eax, [0x00928588]
    c.ecx = c.edx + c.edi * 1;  // 002AF139 lea ecx, [edx+edi*1]
    SetLow16(c.eax, uint32_t(R16(c.eax + c.ecx * 2 + 0x18u)));  // 002AF13C mov ax, word ptr [eax+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002AF1CB;  // 002AF144 jz 0x002AF1CB
    c.eax = (c.eax & 0xFFFF);  // 002AF14A movzx eax, ax
    c.esi = c.eax + c.eax * 2;  // 002AF14D lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002AF150 shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002AF153 add esi, 0x965CF0
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 002AF159 movss xmm1, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AF161 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002AF165 movss [esp+0x1C], xmm1
    if (!EvenParity(ua & ub)) goto loc_002AF1CB;  // 002AF16B jnp 0x002AF1CB
    Push(c, c.ecx);  // 002AF16D push ecx
    CallAt(c, 0x002AF0A0, 0x002AF173);  // 002AF16E call 0x002AF0A0
    x87_push(c, double(F(0x83EAFCu)));  // 002AF173 fld [0x0083EAFC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002AF179 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 002AF17F mov ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 002AF183 mov [esp+0x18], ecx
    x87_push(c, double(F(c.esp + 0x18u)));  // 002AF187 fld [esp+0x18]
    c.esp = c.esp + 0x4u;  // 002AF18B add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002AF18E fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002AF190 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002AF192 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002AF196 jnp 0x002AF1C8
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002AF198 movss xmm0, dword ptr [esp+0x1C]
        c.xmm[1] = c.xmm[0];  // 002AF19E movaps xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002AF1A1 addss xmm1, [esp+0x24]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002AF1A7 movss [esp+0x24], xmm1
        LoadSS(c, 1, R32(c.esi + 0x28u));  // 002AF1AD movss xmm1, dword ptr [esi+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002AF1B2 mulss xmm1, [esp+0x14]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AF1B8 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 002AF1BC addss xmm1, [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002AF1C2 movss [esp+0x10], xmm1
    }
    c.xmm[0] = X86Xmm{};  // 002AF1C8 xorps xmm0, xmm0
loc_002AF1CB:
    c.edi = c.edi + 1u;  // 002AF1CB inc edi
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_002AF130;  // 002AF1CE jl 0x002AF130
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002AF1D4 movss xmm1, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AF1DD lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = Pop(c);  // 002AF1E1 pop esi
    if (!EvenParity(ua & ub)) goto loc_002AF1EE;  // 002AF1E2 jnp 0x002AF1EE
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002AF1E4 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002AF1EA divss xmm0, xmm1
loc_002AF1EE:
    c.edi = Pop(c);  // 002AF1EE pop edi
loc_002AF1EF:
    c.ebp = Pop(c);  // 002AF1EF pop ebp
    c.ebx = Pop(c);  // 002AF1F0 pop ebx
    c.esp = c.esp + 0x10u;  // 002AF1F1 add esp, 0x10
    return Ret(c);  // 002AF1F4 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002AEE60) { decomp::exact::AnimTree_HasActiveLeaf_r(ctx); }
DECOMP_FUNC(002AF0A0) { decomp::exact::AnimTree_GetAvgFrequency_r(ctx); }
