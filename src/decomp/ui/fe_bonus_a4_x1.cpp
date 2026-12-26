// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusConceptsMenu_Dtor (00330A40)
// panel +0x34, child +0x38
void BonusConceptsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00330A40 push esi
    c.esi = c.eax;  // 00330A41 mov esi, eax
    Push(c, c.edi);  // 00330A43 push edi
    c.edi = R32(c.esi + 0x34u);  // 00330A44 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828F98u);  // 00330A49 mov dword ptr [esi], 0x828F98
    if (ua != 0) {  // 00330A4F jz 0x00330A8D
        c.eax = c.edi;  // 00330A51 mov eax, edi
        CallAt(c, 0x00316620, 0x00330A58);  // 00330A53 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00330A58 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00330A5D jz 0x00330A6F
            Push(c, c.eax);  // 00330A5F push eax
            CallAt(c, 0x000939B0, 0x00330A65);  // 00330A60 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330A65 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00330A68 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00330A6F mov eax, [edi]
        if (c.eax != 0) {  // 00330A73 jz 0x00330A84
            Push(c, c.eax);  // 00330A75 push eax
            CallAt(c, 0x000939B0, 0x00330A7B);  // 00330A76 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330A7B add esp, 0x04
            W32(c.edi, 0x0u);  // 00330A7E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00330A84 push edi
        CallAt(c, 0x000428D0, 0x00330A8A);  // 00330A85 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00330A8A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00330A8D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00330A92 jz 0x00330A9A
        c.eax = R32(c.ecx);  // 00330A94 mov eax, [ecx]
        Push(c, 0x1u);  // 00330A96 push 0x01
        CallAt(c, R32(c.eax), 0x00330A9A);  // 00330A98 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00330A9A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00330AA5);  // 00330AA0 call 0x0032EA00
    c.edi = Pop(c);  // 00330AA5 pop edi
    c.esi = Pop(c);  // 00330AA6 pop esi
    return Ret(c);  // 00330AA7 ret
}

// BonusVehiclesMenu_Dtor (00330B30)
// panel +0x34, child +0x38, child +0x44
void BonusVehiclesMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00330B30 push esi
    c.esi = c.eax;  // 00330B31 mov esi, eax
    Push(c, c.edi);  // 00330B33 push edi
    c.edi = R32(c.esi + 0x34u);  // 00330B34 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829AB8u);  // 00330B39 mov dword ptr [esi], 0x829AB8
    if (ua != 0) {  // 00330B3F jz 0x00330B7D
        c.eax = c.edi;  // 00330B41 mov eax, edi
        CallAt(c, 0x00316620, 0x00330B48);  // 00330B43 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00330B48 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00330B4D jz 0x00330B5F
            Push(c, c.eax);  // 00330B4F push eax
            CallAt(c, 0x000939B0, 0x00330B55);  // 00330B50 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330B55 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00330B58 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00330B5F mov eax, [edi]
        if (c.eax != 0) {  // 00330B63 jz 0x00330B74
            Push(c, c.eax);  // 00330B65 push eax
            CallAt(c, 0x000939B0, 0x00330B6B);  // 00330B66 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330B6B add esp, 0x04
            W32(c.edi, 0x0u);  // 00330B6E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00330B74 push edi
        CallAt(c, 0x000428D0, 0x00330B7A);  // 00330B75 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00330B7A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00330B7D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00330B82 jz 0x00330B8A
        c.eax = R32(c.ecx);  // 00330B84 mov eax, [ecx]
        Push(c, 0x1u);  // 00330B86 push 0x01
        CallAt(c, R32(c.eax), 0x00330B8A);  // 00330B88 call [eax]
    }
    c.ecx = R32(c.esi + 0x44u);  // 00330B8A mov ecx, [esi+0x44]
    if (c.ecx != 0) {  // 00330B8F jz 0x00330B97
        c.edx = R32(c.ecx);  // 00330B91 mov edx, [ecx]
        Push(c, 0x1u);  // 00330B93 push 0x01
        CallAt(c, R32(c.edx), 0x00330B97);  // 00330B95 call [edx]
    }
    W32(c.esi, 0x82A628u);  // 00330B97 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00330BA2);  // 00330B9D call 0x0032EA00
    c.edi = Pop(c);  // 00330BA2 pop edi
    c.esi = Pop(c);  // 00330BA3 pop esi
    return Ret(c);  // 00330BA4 ret
}

// BonusCharactersMenu_Dtor (00330CD0)
// panel +0x34, child +0x38, child +0x6C, child +0x70
void BonusCharactersMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00330CD0 push esi
    c.esi = c.eax;  // 00330CD1 mov esi, eax
    Push(c, c.edi);  // 00330CD3 push edi
    c.edi = R32(c.esi + 0x34u);  // 00330CD4 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829728u);  // 00330CD9 mov dword ptr [esi], 0x829728
    if (ua != 0) {  // 00330CDF jz 0x00330D1D
        c.eax = c.edi;  // 00330CE1 mov eax, edi
        CallAt(c, 0x00316620, 0x00330CE8);  // 00330CE3 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00330CE8 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00330CED jz 0x00330CFF
            Push(c, c.eax);  // 00330CEF push eax
            CallAt(c, 0x000939B0, 0x00330CF5);  // 00330CF0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330CF5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00330CF8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00330CFF mov eax, [edi]
        if (c.eax != 0) {  // 00330D03 jz 0x00330D14
            Push(c, c.eax);  // 00330D05 push eax
            CallAt(c, 0x000939B0, 0x00330D0B);  // 00330D06 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00330D0B add esp, 0x04
            W32(c.edi, 0x0u);  // 00330D0E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00330D14 push edi
        CallAt(c, 0x000428D0, 0x00330D1A);  // 00330D15 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00330D1A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00330D1D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00330D22 jz 0x00330D2A
        c.eax = R32(c.ecx);  // 00330D24 mov eax, [ecx]
        Push(c, 0x1u);  // 00330D26 push 0x01
        CallAt(c, R32(c.eax), 0x00330D2A);  // 00330D28 call [eax]
    }
    c.ecx = R32(c.esi + 0x6Cu);  // 00330D2A mov ecx, [esi+0x6C]
    if (c.ecx != 0) {  // 00330D2F jz 0x00330D37
        c.edx = R32(c.ecx);  // 00330D31 mov edx, [ecx]
        Push(c, 0x1u);  // 00330D33 push 0x01
        CallAt(c, R32(c.edx), 0x00330D37);  // 00330D35 call [edx]
    }
    c.ecx = R32(c.esi + 0x70u);  // 00330D37 mov ecx, [esi+0x70]
    if (c.ecx != 0) {  // 00330D3C jz 0x00330D44
        c.eax = R32(c.ecx);  // 00330D3E mov eax, [ecx]
        Push(c, 0x1u);  // 00330D40 push 0x01
        CallAt(c, R32(c.eax), 0x00330D44);  // 00330D42 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00330D44 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00330D4F);  // 00330D4A call 0x0032EA00
    c.edi = Pop(c);  // 00330D4F pop edi
    c.esi = Pop(c);  // 00330D50 pop esi
    return Ret(c);  // 00330D51 ret
}

// BonusMaterialsMenu_HandleSelect (00335730)
// BonusMaterialsMenu_HandleSelect (thiscall, the item in eax): unless the screen is busy (+0x3c), the selection
// (+0x22) kept in +0x80; items 0 and 1 play the selected movie (0x335640, the menu in edi), items 2 to 5 open the
// front end's screens 9 to 12 (0x95f8f8 +0xc). eax the call's, else as the tests leave it
void BonusMaterialsMenu_HandleSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00335730 push edi
    c.edi = c.ecx;  // 00335731 mov edi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x3Cu)));  // 00335733 mov cl, byte ptr [edi+0x3C]
    if ((c.ecx & 0xFF) != 0) goto loc_00335791;  // 00335738 jnz 0x00335791
    ua = c.eax; ub = 0x5u;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 0033573D movsx ecx, word ptr [edi+0x22]
    W32(c.edi + 0x80u, c.ecx);  // 00335741 mov [edi+0x80], ecx
    if (ua > ub) goto loc_00335791;  // 00335747 jnbe 0x00335791
    switch (R32(c.eax * 4 + 0x335794u)) {  // 00335749 jmp [eax*4+0x335794]
    case 0x335750u: goto loc_00335750;
    case 0x335757u: goto loc_00335757;
    case 0x335766u: goto loc_00335766;
    case 0x335775u: goto loc_00335775;
    case 0x335784u: goto loc_00335784;
    default: return Jump(c, R32(c.eax * 4 + 0x335794u));
    }
loc_00335750:
    CallAt(c, 0x00335640, 0x00335755);  // 00335750 call 0x00335640
    c.edi = Pop(c);  // 00335755 pop edi
    return Ret(c);  // 00335756 ret
loc_00335757:
    c.ecx = R32(0x95F8F8u);  // 00335757 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0033575D mov edx, [ecx]
    Push(c, 0x9u);  // 0033575F push 0x09
    CallAt(c, R32(c.edx + 0xCu), 0x00335764);  // 00335761 call [edx+0x0C]
    c.edi = Pop(c);  // 00335764 pop edi
    return Ret(c);  // 00335765 ret
loc_00335766:
    c.ecx = R32(0x95F8F8u);  // 00335766 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0033576C mov eax, [ecx]
    Push(c, 0xAu);  // 0033576E push 0x0A
    CallAt(c, R32(c.eax + 0xCu), 0x00335773);  // 00335770 call [eax+0x0C]
    c.edi = Pop(c);  // 00335773 pop edi
    return Ret(c);  // 00335774 ret
loc_00335775:
    c.ecx = R32(0x95F8F8u);  // 00335775 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 0033577B mov edx, [ecx]
    Push(c, 0xBu);  // 0033577D push 0x0B
    CallAt(c, R32(c.edx + 0xCu), 0x00335782);  // 0033577F call [edx+0x0C]
    c.edi = Pop(c);  // 00335782 pop edi
    return Ret(c);  // 00335783 ret
loc_00335784:
    c.ecx = R32(0x95F8F8u);  // 00335784 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0033578A mov eax, [ecx]
    Push(c, 0xCu);  // 0033578C push 0x0C
    CallAt(c, R32(c.eax + 0xCu), 0x00335791);  // 0033578E call [eax+0x0C]
loc_00335791:
    c.edi = Pop(c);  // 00335791 pop edi
    return Ret(c);  // 00335792 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00330A40) { decomp::exact::BonusConceptsMenu_Dtor(ctx); }
DECOMP_FUNC(00330B30) { decomp::exact::BonusVehiclesMenu_Dtor(ctx); }
DECOMP_FUNC(00330CD0) { decomp::exact::BonusCharactersMenu_Dtor(ctx); }
DECOMP_FUNC(00335730) { decomp::exact::BonusMaterialsMenu_HandleSelect(ctx); }
