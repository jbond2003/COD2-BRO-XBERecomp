// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// DObj_SetLod (0001D0F0)
// DObj_SetLod: the object's (edi) level of detail (+0x90) set to lod (esi) when its first model has that level, the
// nearest lower one it has otherwise, then the nearest higher one; the model's own last level when its first part's
// table says so. eax, ecx and edx as the game leaves them
void DObj_SetLod(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.edi + 0x38u);  // 0001D0F0 mov edx, [edi+0x38]
    if (c.edx == 0) goto loc_0001D1A7;  // 0001D0F5 jz 0x0001D1A7
    c.eax = c.edx + 0x24u;  // 0001D0FB lea eax, [edx+0x24]
    Push(c, c.ebx);  // 0001D0FE push ebx
    c.ebx = R32(c.eax);  // 0001D0FF mov ebx, [eax]
    c.ecx = 0u;  // 0001D101 xor ecx, ecx
    if (c.ebx != 0) goto loc_0001D112;  // 0001D105 jnz 0x0001D112
loc_0001D107:
    c.ebx = R32(c.eax + 0x4u);  // 0001D107 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0001D10A add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0001D10D inc ecx
    if (c.ebx == 0) goto loc_0001D107;  // 0001D110 jz 0x0001D107
loc_0001D112:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 0001D112 mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 0001D116 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 0001D119 mov eax, [ecx+0x38]
    if (c.eax == 0) goto loc_0001D13A;  // 0001D11E jz 0x0001D13A
    c.ecx = R32(c.eax);  // 0001D120 mov ecx, [eax]
    if (c.ecx != R32(0x903FDCu)) goto loc_0001D13A;  // 0001D128 jnz 0x0001D13A
    c.eax = R32(c.eax + 0x60u);  // 0001D12A mov eax, [eax+0x60]
    c.eax = c.eax - 1u;  // 0001D12D dec eax
    if (c.esi != c.eax) goto loc_0001D13A;  // 0001D130 jnz 0x0001D13A
loc_0001D132:
    W32(c.edi + 0x90u, c.esi);  // 0001D132 mov [edi+0x90], esi
    c.ebx = Pop(c);  // 0001D138 pop ebx
    return Ret(c);  // 0001D139 ret
loc_0001D13A:
    ua = c.esi; ub = 0x5u;
    W32(c.edi + 0x90u, 0xFFFFFFFFu);  // 0001D13D mov dword ptr [edi+0x90], 0xFFFFFFFF
    if (int32_t(ua) < int32_t(ub)) {  // 0001D147 jnl 0x0001D151
        c.eax = R32(c.edx + c.esi * 4 + 0x24u);  // 0001D149 mov eax, [edx+esi*4+0x24]
        if (c.eax != 0) goto loc_0001D132;  // 0001D14F jnz 0x0001D132
    }
    c.eax = c.esi - 0x1u;  // 0001D151 lea eax, [esi-0x01]
    if (int32_t(c.eax) < 0) goto loc_0001D17E;  // 0001D156 jl 0x0001D17E
    c.ecx = c.edx + c.eax * 4 + 0x24u;  // 0001D158 lea ecx, [edx+eax*4+0x24]
    // 0001D15C lea esp, [esp] (filler)
loc_0001D160:
    if (int32_t(c.eax) < int32_t(0x5u)) {  // 0001D163 jnl 0x0001D16A
        if (R32(c.ecx) != 0x0u) goto loc_0001D174;  // 0001D168 jnz 0x0001D174
    }
    c.eax = c.eax - 1u;  // 0001D16A dec eax
    c.ecx = c.ecx - 0x4u;  // 0001D16B sub ecx, 0x04
    if (int32_t(c.eax) >= 0) goto loc_0001D160;  // 0001D170 jnl 0x0001D160
    goto loc_0001D17E;  // 0001D172 jmp 0x0001D17E
loc_0001D174:
    ua = c.eax;
    W32(c.edi + 0x90u, c.eax);  // 0001D176 mov [edi+0x90], eax
    if (int32_t(ua) >= 0) goto loc_0001D1A6;  // 0001D17C jnl 0x0001D1A6
loc_0001D17E:
    c.eax = c.esi + 0x1u;  // 0001D17E lea eax, [esi+0x01]
    if (int32_t(c.eax) >= int32_t(0x5u)) goto loc_0001D1A6;  // 0001D184 jnl 0x0001D1A6
    c.ecx = c.edx + c.eax * 4 + 0x24u;  // 0001D186 lea ecx, [edx+eax*4+0x24]
    // 0001D18A lea ebx, [ebx] (filler)
loc_0001D190:
    if (R32(c.ecx) == 0x0u) {  // 0001D193 jnz 0x0001D1A0
        c.eax = c.eax + 1u;  // 0001D195 inc eax
        c.ecx = c.ecx + 0x4u;  // 0001D196 add ecx, 0x04
        if (int32_t(c.eax) < int32_t(0x5u)) goto loc_0001D190;  // 0001D19C jl 0x0001D190
        c.ebx = Pop(c);  // 0001D19E pop ebx
        return Ret(c);  // 0001D19F ret
    }
    W32(c.edi + 0x90u, c.eax);  // 0001D1A0 mov [edi+0x90], eax
loc_0001D1A6:
    c.ebx = Pop(c);  // 0001D1A6 pop ebx
loc_0001D1A7:
    return Ret(c);  // 0001D1A7 ret
}

// DObj_SetMinLod (00029490)
// DObj_SetMinLod (level in eax, object in edx): the object's lowest level (+0x98) to that level when its model
// (+0x38) has it, else the nearest above, else the nearest below, else -1. eax as the game leaves it
void DObj_SetMinLod(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00029490 push esi
    c.esi = c.eax;  // 00029491 mov esi, eax
    ua = c.esi; ub = 0x5u;
    W32(c.edx + 0x98u, 0xFFFFFFFFu);  // 00029496 mov dword ptr [edx+0x98], 0xFFFFFFFF
    if (int32_t(ua) >= int32_t(ub)) goto loc_000294B5;  // 000294A0 jnl 0x000294B5
    c.eax = R32(c.edx + 0x38u);  // 000294A2 mov eax, [edx+0x38]
    c.ecx = R32(c.eax + c.esi * 4 + 0x24u);  // 000294A5 mov ecx, [eax+esi*4+0x24]
    if (c.ecx == 0) goto loc_000294B5;  // 000294AB jz 0x000294B5
    W32(c.edx + 0x98u, c.esi);  // 000294AD mov [edx+0x98], esi
    c.esi = Pop(c);  // 000294B3 pop esi
    return Ret(c);  // 000294B4 ret
loc_000294B5:
    c.ecx = c.esi + 0x1u;  // 000294B5 lea ecx, [esi+0x01]
    ua = c.ecx; ub = 0x5u;
    Push(c, c.edi);  // 000294BB push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000294DC;  // 000294BC jnl 0x000294DC
    c.eax = c.ecx * 4 + 0x24u;  // 000294BE lea eax, [ecx*4+0x24]
    if (int32_t(c.eax) >= int32_t(0x38u)) goto loc_000294D3;  // 000294C8 jnl 0x000294D3
loc_000294CA:
    c.edi = R32(c.edx + 0x38u);  // 000294CA mov edi, [edx+0x38]
    if (R32(c.eax + c.edi * 1) != 0x0u) goto loc_00029509;  // 000294D1 jnz 0x00029509
loc_000294D3:
    c.eax = c.eax + 0x4u;  // 000294D3 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 000294D6 inc ecx
    if (int32_t(c.eax) < int32_t(0x38u)) goto loc_000294CA;  // 000294DA jl 0x000294CA
loc_000294DC:
    c.eax = c.esi - 0x1u;  // 000294DC lea eax, [esi-0x01]
    if (int32_t(c.eax) < 0) goto loc_00029518;  // 000294E1 jl 0x00029518
    c.ecx = c.eax * 4 + 0x24u;  // 000294E3 lea ecx, [eax*4+0x24]
    // 000294EA lea ebx, [ebx] (filler)
loc_000294F0:
    if (int32_t(c.eax) < int32_t(0x5u)) {  // 000294F3 jnl 0x000294FE
        c.esi = R32(c.edx + 0x38u);  // 000294F5 mov esi, [edx+0x38]
        if (R32(c.ecx + c.esi * 1) != 0x0u) goto loc_00029512;  // 000294FC jnz 0x00029512
    }
    c.eax = c.eax - 1u;  // 000294FE dec eax
    c.ecx = c.ecx - 0x4u;  // 000294FF sub ecx, 0x04
    if (int32_t(c.eax) >= 0) goto loc_000294F0;  // 00029504 jnl 0x000294F0
    c.edi = Pop(c);  // 00029506 pop edi
    c.esi = Pop(c);  // 00029507 pop esi
    return Ret(c);  // 00029508 ret
loc_00029509:
    c.edi = Pop(c);  // 00029509 pop edi
    W32(c.edx + 0x98u, c.ecx);  // 0002950A mov [edx+0x98], ecx
    c.esi = Pop(c);  // 00029510 pop esi
    return Ret(c);  // 00029511 ret
loc_00029512:
    W32(c.edx + 0x98u, c.eax);  // 00029512 mov [edx+0x98], eax
loc_00029518:
    c.edi = Pop(c);  // 00029518 pop edi
    c.esi = Pop(c);  // 00029519 pop esi
    return Ret(c);  // 0002951A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001D0F0) { decomp::exact::DObj_SetLod(ctx); }
DECOMP_FUNC(00029490) { decomp::exact::DObj_SetMinLod(ctx); }
