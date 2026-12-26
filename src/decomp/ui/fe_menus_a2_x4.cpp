// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FE_BonusCharacterLocks (0031D6B0)
// the bonus characters' locks (+0x60, one byte each of seven): a character past the number seen (the bests' 17th
// value, FE_GetStoredBests into the frame) that refuses selection (its +0x24) is locked. eax the last call's, else the
// frame's address
void FE_BonusCharacterLocks(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 0031D6B0 sub esp, 0x48
    Push(c, c.ebp);  // 0031D6B3 push ebp
    Push(c, c.esi);  // 0031D6B4 push esi
    c.eax = c.esp + 0x8u;  // 0031D6B5 lea eax, [esp+0x08]
    CallAt(c, 0x00312D60, 0x0031D6BE);  // 0031D6B9 call 0x00312D60
    c.ebp = R32(c.esp + 0x48u);  // 0031D6BE mov ebp, [esp+0x48]
    c.esi = 0u;  // 0031D6C2 xor esi, esi
loc_0031D6C4:
    if (int32_t(c.ebp) > int32_t(c.esi)) goto loc_0031D6DE;  // 0031D6C6 jnle 0x0031D6DE
    c.eax = R32(c.edi + 0x4u);  // 0031D6C8 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + c.esi * 4);  // 0031D6CB mov ecx, [eax+esi*4]
    c.edx = R32(c.ecx);  // 0031D6CE mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031D6D3);  // 0031D6D0 call [edx+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_0031D6DE;  // 0031D6D5 jnz 0x0031D6DE
    W8(c.edi + c.esi * 1 + 0x60u, uint8_t(0x1u));  // 0031D6D7 mov byte ptr [edi+esi*1+0x60], 0x01
    goto loc_0031D6E3;  // 0031D6DC jmp 0x0031D6E3
loc_0031D6DE:
    W8(c.edi + c.esi * 1 + 0x60u, uint8_t(0x0u));  // 0031D6DE mov byte ptr [edi+esi*1+0x60], 0x00
loc_0031D6E3:
    c.esi = c.esi + 1u;  // 0031D6E3 inc esi
    if (int32_t(c.esi) < int32_t(0x7u)) goto loc_0031D6C4;  // 0031D6E7 jl 0x0031D6C4
    c.esi = Pop(c);  // 0031D6E9 pop esi
    c.ebp = Pop(c);  // 0031D6EA pop ebp
    c.esp = c.esp + 0x48u;  // 0031D6EB add esp, 0x48
    return Ret(c);  // 0031D6EE ret
}

// LoadSicilyMenu_RestoreSelection (0031E160)
// Sicily's (LoadSicilyMenu_ClearElements, text +0xa8, its missions shown by 0x313120)
void LoadSicilyMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0031E160;
loc_0031E0A0:
    c.ecx = R32(0x8DCE48u);  // 0031E0A0 mov ecx, [0x008DCE48]
    Push(c, c.edi);  // 0031E0A6 push edi
    c.edi = c.eax;  // 0031E0A7 mov edi, eax
    c.eax = 0u;  // 0031E0A9 xor eax, eax
    if (c.ecx == 0x6u) {  // 0031E0AE jnz 0x0031E0BA
        W32(c.edi + 0x3Cu, c.eax);  // 0031E0B0 mov [edi+0x3C], eax
        c.eax = 0x5u;  // 0031E0B3 mov eax, 0x05
        goto loc_0031E0DE;  // 0031E0B8 jmp 0x0031E0DE
    }
    if (c.ecx == 0x7u) {  // 0031E0BD jnz 0x0031E0CD
        W32(c.edi + 0x3Cu, 0x6u);  // 0031E0BF mov dword ptr [edi+0x3C], 0x06
        c.eax = 0xBu;  // 0031E0C6 mov eax, 0x0B
        goto loc_0031E0DE;  // 0031E0CB jmp 0x0031E0DE
    }
    if (c.ecx != 0x8u) goto loc_0031E0DE;  // 0031E0D0 jnz 0x0031E0DE
    W32(c.edi + 0x3Cu, 0xCu);  // 0031E0D2 mov dword ptr [edi+0x3C], 0x0C
    c.eax = 0x12u;  // 0031E0D9 mov eax, 0x12
loc_0031E0DE:
    c.ecx = R32(c.edi + 0x3Cu);  // 0031E0DE mov ecx, [edi+0x3C]
    c.eax = c.eax - c.ecx;  // 0031E0E1 sub eax, ecx
    c.eax = c.eax + 1u;  // 0031E0E3 inc eax
    ua = c.ecx; ub = 0x1u;
    W32(c.edi + 0x40u, c.eax);  // 0031E0E7 mov [edi+0x40], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0031E0EA jl 0x0031E0F8
        Push(c, c.ebx);  // 0031E0EC push ebx
        c.eax = c.ecx - 0x1u;  // 0031E0ED lea eax, [ecx-0x01]
        SetLow8(c.ebx, 0x1u);  // 0031E0F0 mov bl, 0x01
        CallAt(c, 0x00313120, 0x0031E0F7);  // 0031E0F2 call 0x00313120
        c.ebx = Pop(c);  // 0031E0F7 pop ebx
    }
    c.edi = Pop(c);  // 0031E0F8 pop edi
    return Ret(c);  // 0031E0F9 ret
loc_0031E160:
    Push(c, c.ebx);  // 0031E160 push ebx
    c.ebx = c.ecx;  // 0031E161 mov ebx, ecx
    CallAt(c, 0x00314B20, 0x0031E168);  // 0031E163 call 0x00314B20
    c.eax = 0u;  // 0031E168 xor eax, eax
    W8(c.ebx + 0x38u, uint8_t((c.eax & 0xFF)));  // 0031E16A mov byte ptr [ebx+0x38], al
    W32(c.ebx + 0x40u, c.eax);  // 0031E16D mov [ebx+0x40], eax
    W32(c.ebx + 0x3Cu, c.eax);  // 0031E170 mov [ebx+0x3C], eax
    CallAt(c, 0x0030DE20, 0x0031E178);  // 0031E173 call 0x0030DE20
    c.ecx = R32(c.ebx + 0xA8u);  // 0031E178 mov ecx, [ebx+0xA8]
    c.eax = R32(c.ecx);  // 0031E17E mov eax, [ecx]
    Push(c, 0x82BCF4u);  // 0031E180 push 0x82BCF4
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031E188);  // 0031E185 call [eax+0x6C]
    c.eax = c.ebx;  // 0031E188 mov eax, ebx
    c.ebx = Pop(c);  // 0031E18A pop ebx
    goto loc_0031E0A0;  // 0031E18B jmp 0x0031E0A0
}

// LoadAfricaMenu_RestoreSelection (0031E270)
// Africa's (LoadAfricaMenu_ClearElements, text +0x124, shown by 0x313360)
void LoadAfricaMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0031E270;
loc_0031E190:
    c.ecx = R32(0x8DCE48u);  // 0031E190 mov ecx, [0x008DCE48]
    Push(c, c.edi);  // 0031E196 push edi
    c.edi = c.eax;  // 0031E197 mov edi, eax
    c.eax = 0u;  // 0031E199 xor eax, eax
    if (c.ecx == 0x1u) {  // 0031E19E jnz 0x0031E1AA
        W32(c.edi + 0x3Cu, c.eax);  // 0031E1A0 mov [edi+0x3C], eax
        c.eax = 0xCu;  // 0031E1A3 mov eax, 0x0C
        goto loc_0031E1F4;  // 0031E1A8 jmp 0x0031E1F4
    }
    if (c.ecx == 0x2u) {  // 0031E1AD jnz 0x0031E1BD
        W32(c.edi + 0x3Cu, 0xDu);  // 0031E1AF mov dword ptr [edi+0x3C], 0x0D
        c.eax = 0x1Du;  // 0031E1B6 mov eax, 0x1D
        goto loc_0031E1F4;  // 0031E1BB jmp 0x0031E1F4
    }
    if (c.ecx == 0x3u) {  // 0031E1C0 jnz 0x0031E1D0
        W32(c.edi + 0x3Cu, 0x1Eu);  // 0031E1C2 mov dword ptr [edi+0x3C], 0x1E
        c.eax = 0x22u;  // 0031E1C9 mov eax, 0x22
        goto loc_0031E1F4;  // 0031E1CE jmp 0x0031E1F4
    }
    if (c.ecx == 0x4u) {  // 0031E1D3 jnz 0x0031E1E3
        W32(c.edi + 0x3Cu, 0x23u);  // 0031E1D5 mov dword ptr [edi+0x3C], 0x23
        c.eax = 0x26u;  // 0031E1DC mov eax, 0x26
        goto loc_0031E1F4;  // 0031E1E1 jmp 0x0031E1F4
    }
    if (int32_t(c.ecx) < int32_t(0x5u)) goto loc_0031E1F4;  // 0031E1E6 jl 0x0031E1F4
    W32(c.edi + 0x3Cu, 0x27u);  // 0031E1E8 mov dword ptr [edi+0x3C], 0x27
    c.eax = 0x2Fu;  // 0031E1EF mov eax, 0x2F
loc_0031E1F4:
    c.ecx = R32(c.edi + 0x3Cu);  // 0031E1F4 mov ecx, [edi+0x3C]
    c.eax = c.eax - c.ecx;  // 0031E1F7 sub eax, ecx
    c.eax = c.eax + 1u;  // 0031E1F9 inc eax
    ua = c.ecx; ub = 0x1u;
    W32(c.edi + 0x40u, c.eax);  // 0031E1FD mov [edi+0x40], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0031E200 jl 0x0031E20E
        Push(c, c.ebx);  // 0031E202 push ebx
        c.eax = c.ecx - 0x1u;  // 0031E203 lea eax, [ecx-0x01]
        SetLow8(c.ebx, 0x1u);  // 0031E206 mov bl, 0x01
        CallAt(c, 0x00313360, 0x0031E20D);  // 0031E208 call 0x00313360
        c.ebx = Pop(c);  // 0031E20D pop ebx
    }
    c.edi = Pop(c);  // 0031E20E pop edi
    return Ret(c);  // 0031E20F ret
loc_0031E270:
    Push(c, c.ebx);  // 0031E270 push ebx
    c.ebx = c.ecx;  // 0031E271 mov ebx, ecx
    CallAt(c, 0x00314B20, 0x0031E278);  // 0031E273 call 0x00314B20
    c.eax = 0u;  // 0031E278 xor eax, eax
    W8(c.ebx + 0x38u, uint8_t((c.eax & 0xFF)));  // 0031E27A mov byte ptr [ebx+0x38], al
    W32(c.ebx + 0x40u, c.eax);  // 0031E27D mov [ebx+0x40], eax
    W32(c.ebx + 0x3Cu, c.eax);  // 0031E280 mov [ebx+0x3C], eax
    CallAt(c, 0x0030DE90, 0x0031E288);  // 0031E283 call 0x0030DE90
    c.ecx = R32(c.ebx + 0x124u);  // 0031E288 mov ecx, [ebx+0x124]
    c.eax = R32(c.ecx);  // 0031E28E mov eax, [ecx]
    Push(c, 0x82BCF4u);  // 0031E290 push 0x82BCF4
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031E298);  // 0031E295 call [eax+0x6C]
    c.eax = c.ebx;  // 0031E298 mov eax, ebx
    c.ebx = Pop(c);  // 0031E29A pop ebx
    goto loc_0031E190;  // 0031E29B jmp 0x0031E190
}

// PauseMenu_Draw (0031F440)
// the pause menu: its objects +0x38 and +0x3c, the panel, the items
void PauseMenu_Draw(X86Context& c) {
    Push(c, c.esi);  // 0031F440 push esi
    Push(c, c.edi);  // 0031F441 push edi
    c.edi = c.ecx;  // 0031F442 mov edi, ecx
    c.eax = R32(c.edi + 0x38u);  // 0031F444 mov eax, [edi+0x38]
    if (c.eax != 0) {  // 0031F449 jz 0x0031F452
        c.ecx = c.eax;  // 0031F44B mov ecx, eax
        c.eax = R32(c.ecx);  // 0031F44D mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031F452);  // 0031F44F call [eax+0x3C]
    }
    c.eax = R32(c.edi + 0x3Cu);  // 0031F452 mov eax, [edi+0x3C]
    if (c.eax != 0) {  // 0031F457 jz 0x0031F460
        c.ecx = c.eax;  // 0031F459 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031F45B mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031F460);  // 0031F45D call [edx+0x3C]
    }
    c.esi = R32(c.edi + 0x34u);  // 0031F460 mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031F465 jz 0x0031F46C
        CallAt(c, 0x00310010, 0x0031F46C);  // 0031F467 call 0x00310010
    }
    c.ecx = c.edi;  // 0031F46C mov ecx, edi
    c.edi = Pop(c);  // 0031F46E pop edi
    c.esi = Pop(c);  // 0031F46F pop esi
    return Jump(c, 0x00314C30);  // 0031F470 jmp 0x00314C30
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031D6B0) { decomp::exact::FE_BonusCharacterLocks(ctx); }
DECOMP_FUNC(0031E160) { decomp::exact::LoadSicilyMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031E270) { decomp::exact::LoadAfricaMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031F440) { decomp::exact::PauseMenu_Draw(ctx); }
