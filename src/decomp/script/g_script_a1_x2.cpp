// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UseList_CompareScore (00248AA0)
// UseList_CompareScore (a, b): their scores' (+4) difference, truncated to an integer
void UseList_CompareScore(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00248AA0 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00248AA4 movss xmm0, dword ptr [eax+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00248AA9 mov ecx, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 00248AAD subss xmm0, [ecx+0x04]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00248AB2 cvttss2si eax, xmm0
    return Ret(c);  // 00248AB6 ret
}

// GScr_ClearEntFlag4000000 (002B74C0): clears flag 0x4000000 of the handle's entity's +0x2a4.
void GScr_ClearEntFlag4000000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002B74C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002B74C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002B74C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002B74F5;  // 002B74D0 jnl 0x002B74F5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002B74D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002B74D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002B74F5;  // 002B74DE jnz 0x002B74F5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002B74E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002B74F5;  // 002B74E9 jz 0x002B74F5
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFBFFFFFFu);  // 002B74EB and dword ptr [eax+0x2A4], 0xFBFFFFFF
loc_002B74F5:
    return Ret(c);  // 002B74F5 ret
}

// G_ClearEntityReferences (002B7780)
// clears references to the entity: the actors' (0x00985380, 0x84 bytes each up to 0x2940: +8 and +0xc, and +0x4c
// against its +0x244), the 32 clients' of 0x00985384 (+0x7c8 / +0x7cc while +0x1360 is not negative), 0x00985370's
// +0x5f4, the vehicles' (Vehicle_ClearEntityRefs) and the 32 entity numbers at 0x00985e30
void G_ClearEntityReferences(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x985380u);  // 002B7780 mov ecx, [0x00985380]
    Push(c, c.esi);  // 002B7786 push esi
    c.esi = 0u;  // 002B7787 xor esi, esi
    ua = c.ecx; ub = c.esi;
    Push(c, c.edi);  // 002B778B push edi
    if (ua == ub) goto loc_002B77D2;  // 002B778C jz 0x002B77D2
    c.eax = 0u;  // 002B778E xor eax, eax
loc_002B7790:
    if (R32(c.eax + c.ecx * 1 + 0x8u) == c.edx) {  // 002B7794 jnz 0x002B77A0
        W32(c.eax + c.ecx * 1 + 0x8u, c.esi);  // 002B7796 mov [eax+ecx*1+0x08], esi
        c.ecx = R32(0x985380u);  // 002B779A mov ecx, [0x00985380]
    }
    if (R32(c.eax + c.ecx * 1 + 0xCu) == c.edx) {  // 002B77A4 jnz 0x002B77B0
        W32(c.eax + c.ecx * 1 + 0xCu, c.esi);  // 002B77A6 mov [eax+ecx*1+0x0C], esi
        c.ecx = R32(0x985380u);  // 002B77AA mov ecx, [0x00985380]
    }
    c.edi = R32(c.eax + c.ecx * 1 + 0x4Cu);  // 002B77B0 mov edi, [eax+ecx*1+0x4C]
    if (c.edi == R32(c.edx + 0x244u)) {  // 002B77BA jnz 0x002B77C6
        W32(c.eax + c.ecx * 1 + 0x4Cu, c.esi);  // 002B77BC mov [eax+ecx*1+0x4C], esi
        c.ecx = R32(0x985380u);  // 002B77C0 mov ecx, [0x00985380]
    }
    c.eax = c.eax + 0x84u;  // 002B77C6 add eax, 0x84
    if (int32_t(c.eax) < int32_t(0x2940u)) goto loc_002B7790;  // 002B77D0 jl 0x002B7790
loc_002B77D2:
    c.ecx = 0x985388u;  // 002B77D2 mov ecx, 0x985388
loc_002B77D7:
    c.eax = R32(c.ecx - 0x4u);  // 002B77D7 mov eax, [ecx-0x04]
    if (c.eax == c.esi) goto loc_002B77FA;  // 002B77DC jz 0x002B77FA
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.esi)) goto loc_002B77FA;  // 002B77E4 jl 0x002B77FA
    if (R32(c.eax + 0x7CCu) != c.edx) goto loc_002B77FA;  // 002B77EC jnz 0x002B77FA
    W32(c.eax + 0x7C8u, c.esi);  // 002B77EE mov [eax+0x7C8], esi
    W32(c.eax + 0x7CCu, c.esi);  // 002B77F4 mov [eax+0x7CC], esi
loc_002B77FA:
    c.eax = R32(c.ecx);  // 002B77FA mov eax, [ecx]
    if (c.eax == c.esi) goto loc_002B781C;  // 002B77FE jz 0x002B781C
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.esi)) goto loc_002B781C;  // 002B7806 jl 0x002B781C
    if (R32(c.eax + 0x7CCu) != c.edx) goto loc_002B781C;  // 002B780E jnz 0x002B781C
    W32(c.eax + 0x7C8u, c.esi);  // 002B7810 mov [eax+0x7C8], esi
    W32(c.eax + 0x7CCu, c.esi);  // 002B7816 mov [eax+0x7CC], esi
loc_002B781C:
    c.eax = R32(c.ecx + 0x4u);  // 002B781C mov eax, [ecx+0x04]
    if (c.eax == c.esi) goto loc_002B783F;  // 002B7821 jz 0x002B783F
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.esi)) goto loc_002B783F;  // 002B7829 jl 0x002B783F
    if (R32(c.eax + 0x7CCu) != c.edx) goto loc_002B783F;  // 002B7831 jnz 0x002B783F
    W32(c.eax + 0x7C8u, c.esi);  // 002B7833 mov [eax+0x7C8], esi
    W32(c.eax + 0x7CCu, c.esi);  // 002B7839 mov [eax+0x7CC], esi
loc_002B783F:
    c.eax = R32(c.ecx + 0x8u);  // 002B783F mov eax, [ecx+0x08]
    if (c.eax == c.esi) goto loc_002B7862;  // 002B7844 jz 0x002B7862
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.esi)) goto loc_002B7862;  // 002B784C jl 0x002B7862
    if (R32(c.eax + 0x7CCu) != c.edx) goto loc_002B7862;  // 002B7854 jnz 0x002B7862
    W32(c.eax + 0x7C8u, c.esi);  // 002B7856 mov [eax+0x7C8], esi
    W32(c.eax + 0x7CCu, c.esi);  // 002B785C mov [eax+0x7CC], esi
loc_002B7862:
    c.ecx = c.ecx + 0x10u;  // 002B7862 add ecx, 0x10
    if (int32_t(c.ecx) < int32_t(0x985408u)) goto loc_002B77D7;  // 002B786B jl 0x002B77D7
    c.eax = R32(0x985370u);  // 002B7871 mov eax, [0x00985370]
    if (c.eax == c.esi) goto loc_002B7888;  // 002B7878 jz 0x002B7888
    if (R32(c.eax + 0x5F4u) != c.edx) goto loc_002B7888;  // 002B7880 jnz 0x002B7888
    W32(c.eax + 0x5F4u, c.esi);  // 002B7882 mov [eax+0x5F4], esi
loc_002B7888:
    CallAt(c, 0x0024BC00, 0x002B788D);  // 002B7888 call 0x0024BC00
    c.eax = 0u;  // 002B788D xor eax, eax
loc_002B7890:
    c.ecx = R32(c.eax * 4 + 0x985E30u);  // 002B7890 mov ecx, [eax*4+0x985E30]
    if (c.ecx == R32(c.edx + 0x224u)) {  // 002B789D jnz 0x002B78A6
        W32(c.eax * 4 + 0x985E30u, c.esi);  // 002B789F mov [eax*4+0x985E30], esi
    }
    c.eax = c.eax + 1u;  // 002B78A6 inc eax
    if (int32_t(c.eax) < int32_t(0x20u)) goto loc_002B7890;  // 002B78AA jl 0x002B7890
    c.edi = Pop(c);  // 002B78AC pop edi
    c.esi = Pop(c);  // 002B78AD pop esi
    return Ret(c);  // 002B78AE ret
}

// Res_DestructWithCommand_2B89D0 (002B89D0): the command 0x833520 removed (Cmd_RemoveCommand) and the resource (esi)
// destructed (ResourceManager_Destruct) (in: ESI)
void Res_DestructWithCommand_2B89D0(X86Context& c) {
    Push(c, 0x833520u);  // 002B89D0 push 0x833520
    W32(c.esi, 0x832788u);  // 002B89D5 mov dword ptr [esi], 0x832788
    CallAt(c, 0x002B1DC0, 0x002B89E0);  // 002B89DB call 0x002B1DC0
    c.esp = c.esp + 0x4u;  // 002B89E0 add esp, 0x04
    c.ecx = c.esi;  // 002B89E3 mov ecx, esi
    return Jump(c, 0x0028D7D0);  // 002B89E5 jmp 0x0028D7D0
}

// ScrString_FromConfigName (002FD740)
// ScrString_FromConfigName (out string, name): the out string (0x11eb50, ecx the string) made from the entry 0x2984f0
// finds by name in the table at 0x95f5d8: its +0x08 text, or +0x0c when that is empty, or none. Returns the string
void ScrString_FromConfigName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD740 mov eax, [esp+0x08]
    Push(c, c.esi);  // 002FD744 push esi
    Push(c, c.eax);  // 002FD745 push eax
    c.eax = R32(0x95F5D8u);  // 002FD746 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002FD74B xor esi, esi
    CallAt(c, 0x002984F0, 0x002FD752);  // 002FD74D call 0x002984F0
    if (c.eax == 0) goto loc_002FD760;  // 002FD754 jz 0x002FD760
    c.esi = R32(c.eax + 0x8u);  // 002FD756 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_002FD760;  // 002FD75B jnz 0x002FD760
    c.esi = R32(c.eax + 0xCu);  // 002FD75D mov esi, [eax+0x0C]
loc_002FD760:
    Push(c, c.esi);  // 002FD760 push esi
    c.esi = R32(c.esp + 0xCu);  // 002FD761 mov esi, [esp+0x0C]
    c.ecx = c.esi;  // 002FD765 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FD76C);  // 002FD767 call 0x0011EB50
    c.eax = c.esi;  // 002FD76C mov eax, esi
    c.esi = Pop(c);  // 002FD76E pop esi
    return Ret(c);  // 002FD76F ret
}

// ScrList_Call (002FF3C0)
// ScrList_Call (value): 0x29b620 with the list 0x95f5b4 in esi
void ScrList_Call(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FF3C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 002FF3C4 push esi
    c.esi = R32(0x95F5B4u);  // 002FF3C5 mov esi, [0x0095F5B4]
    Push(c, c.eax);  // 002FF3CB push eax
    CallAt(c, 0x0029B620, 0x002FF3D1);  // 002FF3CC call 0x0029B620
    c.esi = Pop(c);  // 002FF3D1 pop esi
    return Ret(c);  // 002FF3D2 ret
}

// HudManager_UpdateFade (00311AB0)
// HudManager_UpdateFade: when +0x60 is above 0x83eb34 and there is a component at +0x3c, its vtable +0x3c (a tail jump)
void HudManager_UpdateFade(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x60u));  // 00311AB0 movss xmm0, dword ptr [ecx+0x60]
    if (!(c.xmm[0].f[0] > F(0x83EB34u))) goto loc_00311ACC;  // 00311ABC jbe 0x00311ACC
    c.eax = R32(c.ecx + 0x3Cu);  // 00311ABE mov eax, [ecx+0x3C]
    if (c.eax == 0) goto loc_00311ACC;  // 00311AC3 jz 0x00311ACC
    c.ecx = c.eax;  // 00311AC5 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311AC7 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x3Cu));  // 00311AC9 jmp [eax+0x3C]
loc_00311ACC:
    return Ret(c);  // 00311ACC ret
}

// InGameScreens_UpdateCurrent (00313D10)
// InGameScreens_UpdateCurrent: the current screen (+0xc, an index into +4)'s vtable +0x28 by a tail jump, when >= 0
void InGameScreens_UpdateCurrent(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00313D10 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) >= 0) {  // 00313D15 jl 0x00313D22
        c.ecx = R32(c.ecx + 0x4u);  // 00313D17 mov ecx, [ecx+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 00313D1A mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 00313D1D mov edx, [ecx]
        return Jump(c, R32(c.edx + 0x28u));  // 00313D1F jmp [edx+0x28]
    }
    return Ret(c);  // 00313D22 ret
}

// Menu_SetDirection (00314AE0)
// a menu's direction input (?, dir): when bit 7 of +0x2a is set and dir is 4, 8, 0x10 or 0x20, the direction is kept
// (+0x32) and the repeat delay +0x1c set from 0x83066c (ret 8)
void Menu_SetDirection(X86Context& c) {
    c.eax = 0u;  // 00314AE0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00314AE2 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00314AE5 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314B14;  // 00314AEA jz 0x00314B14
    c.eax = R32(c.esp + 0x8u);  // 00314AEC mov eax, [esp+0x08]
    if (c.eax == 0x4u) goto loc_00314B04;  // 00314AF3 jz 0x00314B04
    if (c.eax == 0x8u) goto loc_00314B04;  // 00314AF8 jz 0x00314B04
    if (c.eax == 0x10u) goto loc_00314B04;  // 00314AFD jz 0x00314B04
    if (c.eax != 0x20u) goto loc_00314B14;  // 00314B02 jnz 0x00314B14
loc_00314B04:
    LoadSS(c, 0, R32(0x83066Cu));  // 00314B04 movss xmm0, dword ptr [0x0083066C]
    W8(c.ecx + 0x32u, uint8_t((c.eax & 0xFF)));  // 00314B0C mov byte ptr [ecx+0x32], al
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00314B0F movss [ecx+0x1C], xmm0
loc_00314B14:
    return Ret(c, 0x8);  // 00314B14 ret 0x08
}

// PackWordTopByte (00315310)
// a word (a1) with its top byte replaced by a2's low byte, stored to a0 (the word built in a1's slot; ret 0xc)
void PackWordTopByte(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00315310 mov eax, [esp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 00315314 mov cl, byte ptr [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 00315318 mov [esp+0x08], eax
    c.eax = R32(c.esp + 0x4u);  // 0031531C mov eax, [esp+0x04]
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 00315320 mov byte ptr [esp+0x0B], cl
    c.edx = R32(c.esp + 0x8u);  // 00315324 mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 00315328 mov [eax], edx
    return Ret(c, 0xC);  // 0031532A ret 0x0C
}

// UI_SetFont (00315520)
// UI_SetFont (font; esi the text): with a font object (+0x30) whose +0xc is not negative, its vtable +0x10 gets the
// font, +0x4e is set and the text (+0x2c) gets it too when its kind (+0xc) is 7; else +0x4e is cleared and the text
// gets it by a tail jump
void UI_SetFont(X86Context& c) {
    c.ecx = R32(c.esi + 0x30u);  // 00315520 mov ecx, [esi+0x30]
    if (c.ecx == 0) goto loc_00315550;  // 00315525 jz 0x00315550
    c.eax = R32(c.ecx + 0xCu);  // 00315527 mov eax, [ecx+0x0C]
    if (int32_t(c.eax) < 0) goto loc_00315550;  // 0031552C jl 0x00315550
    c.eax = R32(c.ecx);  // 0031552E mov eax, [ecx]
    Push(c, c.edi);  // 00315530 push edi
    c.edi = R32(c.esp + 0x8u);  // 00315531 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00315535 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x00315539);  // 00315536 call [eax+0x10]
    c.ecx = R32(c.esi + 0x2Cu);  // 00315539 mov ecx, [esi+0x2C]
    W8(c.esi + 0x4Eu, uint8_t(0x1u));  // 0031553C mov byte ptr [esi+0x4E], 0x01
    if (R32(c.ecx + 0xCu) == 0x7u) {  // 00315544 jnz 0x0031554C
        c.edx = R32(c.ecx);  // 00315546 mov edx, [ecx]
        Push(c, c.edi);  // 00315548 push edi
        CallAt(c, R32(c.edx + 0x10u), 0x0031554C);  // 00315549 call [edx+0x10]
    }
    c.edi = Pop(c);  // 0031554C pop edi
    return Ret(c, 0x4);  // 0031554D ret 0x04
loc_00315550:
    c.ecx = R32(c.esi + 0x2Cu);  // 00315550 mov ecx, [esi+0x2C]
    W8(c.esi + 0x4Eu, uint8_t(0x0u));  // 00315553 mov byte ptr [esi+0x4E], 0x00
    c.eax = R32(c.ecx);  // 00315557 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x10u));  // 00315559 jmp [eax+0x10]
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00248AA0) { decomp::exact::UseList_CompareScore(ctx); }
DECOMP_FUNC(002B74C0) { decomp::exact::GScr_ClearEntFlag4000000(ctx); }
DECOMP_FUNC(002B7780) { decomp::exact::G_ClearEntityReferences(ctx); }
DECOMP_FUNC(002B89D0) { decomp::exact::Res_DestructWithCommand_2B89D0(ctx); }
DECOMP_FUNC(002FD740) { decomp::exact::ScrString_FromConfigName(ctx); }
DECOMP_FUNC(002FF3C0) { decomp::exact::ScrList_Call(ctx); }
DECOMP_FUNC(00311AB0) { decomp::exact::HudManager_UpdateFade(ctx); }
DECOMP_FUNC(00313D10) { decomp::exact::InGameScreens_UpdateCurrent(ctx); }
DECOMP_FUNC(00314AE0) { decomp::exact::Menu_SetDirection(ctx); }
DECOMP_FUNC(00315310) { decomp::exact::PackWordTopByte(ctx); }
DECOMP_FUNC(00315520) { decomp::exact::UI_SetFont(ctx); }
