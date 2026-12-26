// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIScreenMgr_DeletingDtor (00011F90)
void UIScreenMgr_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00011F90 push esi
    c.esi = c.ecx;  // 00011F91 mov esi, ecx
    CallAt(c, 0x00314790, 0x00011F98);  // 00011F93 call 0x00314790
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00011F9D jz 0x00011FA8
        Push(c, c.esi);  // 00011F9F push esi
        CallAt(c, 0x000428D0, 0x00011FA5);  // 00011FA0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011FA5 add esp, 0x04
    }
    c.eax = c.esi;  // 00011FA8 mov eax, esi
    c.esi = Pop(c);  // 00011FAA pop esi
    return Ret(c, 0x4);  // 00011FAB ret 0x04
}

// UIRootMenu_Dtor (00012140)
// the root menu: its panel (+0x34) and its child (+0x38) deleted, then a menu's destruction; the menu in eax
void UIRootMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012140 push esi
    c.esi = c.eax;  // 00012141 mov esi, eax
    Push(c, c.edi);  // 00012143 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012144 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829280u);  // 00012149 mov dword ptr [esi], 0x829280
    if (ua != 0) {  // 0001214F jz 0x0001218D
        c.eax = c.edi;  // 00012151 mov eax, edi
        CallAt(c, 0x00316620, 0x00012158);  // 00012153 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012158 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001215D jz 0x0001216F
            Push(c, c.eax);  // 0001215F push eax
            CallAt(c, 0x000939B0, 0x00012165);  // 00012160 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012165 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012168 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001216F mov eax, [edi]
        if (c.eax != 0) {  // 00012173 jz 0x00012184
            Push(c, c.eax);  // 00012175 push eax
            CallAt(c, 0x000939B0, 0x0001217B);  // 00012176 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001217B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001217E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012184 push edi
        CallAt(c, 0x000428D0, 0x0001218A);  // 00012185 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001218A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001218D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012192 jz 0x0001219A
        c.eax = R32(c.ecx);  // 00012194 mov eax, [ecx]
        Push(c, 0x1u);  // 00012196 push 0x01
        CallAt(c, R32(c.eax), 0x0001219A);  // 00012198 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001219A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000121A5);  // 000121A0 call 0x0032EA00
    c.edi = Pop(c);  // 000121A5 pop edi
    c.esi = Pop(c);  // 000121A6 pop esi
    return Ret(c);  // 000121A7 ret
}

// UIRootMenu_DeletingDtor (000121B0)
void UIRootMenu_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000121B0 push esi
    c.esi = c.ecx;  // 000121B1 mov esi, ecx
    c.eax = c.esi;  // 000121B3 mov eax, esi
    CallAt(c, 0x00012140, 0x000121BA);  // 000121B5 call 0x00012140
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000121BF jz 0x000121CA
        Push(c, c.esi);  // 000121C1 push esi
        CallAt(c, 0x000428D0, 0x000121C7);  // 000121C2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000121C7 add esp, 0x04
    }
    c.eax = c.esi;  // 000121CA mov eax, esi
    c.esi = Pop(c);  // 000121CC pop esi
    return Ret(c, 0x4);  // 000121CD ret 0x04
}

// TitleMenu_Dtor (00012220)
// the title menu: its panel (+0x34) deleted, then a menu's destruction; the menu in eax
void TitleMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012220 push esi
    c.esi = c.eax;  // 00012221 mov esi, eax
    Push(c, c.edi);  // 00012223 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012224 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x8297F0u);  // 00012229 mov dword ptr [esi], 0x8297F0
    if (ua != 0) {  // 0001222F jz 0x0001226D
        c.eax = c.edi;  // 00012231 mov eax, edi
        CallAt(c, 0x00316620, 0x00012238);  // 00012233 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012238 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001223D jz 0x0001224F
            Push(c, c.eax);  // 0001223F push eax
            CallAt(c, 0x000939B0, 0x00012245);  // 00012240 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012245 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012248 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001224F mov eax, [edi]
        if (c.eax != 0) {  // 00012253 jz 0x00012264
            Push(c, c.eax);  // 00012255 push eax
            CallAt(c, 0x000939B0, 0x0001225B);  // 00012256 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001225B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001225E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012264 push edi
        CallAt(c, 0x000428D0, 0x0001226A);  // 00012265 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001226A add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 0001226D mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012278);  // 00012273 call 0x0032EA00
    c.edi = Pop(c);  // 00012278 pop edi
    c.esi = Pop(c);  // 00012279 pop esi
    return Ret(c);  // 0001227A ret
}

// TitleMenu_DeletingDtor (00012290)
void TitleMenu_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00012290 push esi
    c.esi = c.ecx;  // 00012291 mov esi, ecx
    c.eax = c.esi;  // 00012293 mov eax, esi
    CallAt(c, 0x00012220, 0x0001229A);  // 00012295 call 0x00012220
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001229F jz 0x000122AA
        Push(c, c.esi);  // 000122A1 push esi
        CallAt(c, 0x000428D0, 0x000122A7);  // 000122A2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000122A7 add esp, 0x04
    }
    c.eax = c.esi;  // 000122AA mov eax, esi
    c.esi = Pop(c);  // 000122AC pop esi
    return Ret(c, 0x4);  // 000122AD ret 0x04
}

// InGameScreens_DeletingDtor (000122B0)
// the in-game screens: a screen manager with its own vtable
void InGameScreens_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000122B0 push esi
    c.esi = c.ecx;  // 000122B1 mov esi, ecx
    W32(c.esi, 0x8286CCu);  // 000122B3 mov dword ptr [esi], 0x8286CC
    CallAt(c, 0x00314790, 0x000122BE);  // 000122B9 call 0x00314790
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000122C3 jz 0x000122CE
        Push(c, c.esi);  // 000122C5 push esi
        CallAt(c, 0x000428D0, 0x000122CB);  // 000122C6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000122CB add esp, 0x04
    }
    c.eax = c.esi;  // 000122CE mov eax, esi
    c.esi = Pop(c);  // 000122D0 pop esi
    return Ret(c, 0x4);  // 000122D1 ret 0x04
}

// UIDialog_DeletingDtor (000122E0)
// a dialog: its two strings (+0x50, +0x4c) released, then a menu's destruction
void UIDialog_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000122E0 push esi
    c.esi = c.ecx;  // 000122E1 mov esi, ecx
    c.ecx = c.esi + 0x50u;  // 000122E3 lea ecx, [esi+0x50]
    W32(c.esi, 0x829D48u);  // 000122E6 mov dword ptr [esi], 0x829D48
    CallAt(c, 0x0011D640, 0x000122F1);  // 000122EC call 0x0011D640
    c.ecx = c.esi + 0x4Cu;  // 000122F1 lea ecx, [esi+0x4C]
    CallAt(c, 0x0011D640, 0x000122F9);  // 000122F4 call 0x0011D640
    W32(c.esi, 0x82A628u);  // 000122F9 mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012304);  // 000122FF call 0x0032EA00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012309 jz 0x00012314
        Push(c, c.esi);  // 0001230B push esi
        CallAt(c, 0x000428D0, 0x00012311);  // 0001230C call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012311 add esp, 0x04
    }
    c.eax = c.esi;  // 00012314 mov eax, esi
    c.esi = Pop(c);  // 00012316 pop esi
    return Ret(c, 0x4);  // 00012317 ret 0x04
}

// UI_DialogSetDefaultButton (00012370)
// the dialog manager's current dialog (+4, the second while +0xc is set): its default button (+0x22) set and its
// layout marked dirty (+0x5a); the manager in eax; returns the dialog
void UI_DialogSetDefaultButton(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.eax + 0xCu);  // 00012370 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00012373 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00012377 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0001237A setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 0001237D mov eax, [edx+ecx*4]
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x4u)));  // 00012380 mov cx, word ptr [esp+0x04]
    W16(c.eax + 0x22u, uint16_t((c.ecx & 0xFFFF)));  // 00012385 mov word ptr [eax+0x22], cx
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00012389 mov byte ptr [eax+0x5A], 0x01
    return Ret(c, 0x4);  // 0001238D ret 0x04
}

// UI_DialogLayoutButtons (00012390)
// the current dialog's buttons laid out (Dialog_LayoutButtons: the flag in al, the dialog in edi); the manager in eax
void UI_DialogLayoutButtons(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.eax + 0xCu);  // 00012390 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00012393 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00012397 mov edx, [eax+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0001239A mov al, byte ptr [esp+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0001239E setnz cl
    Push(c, c.edi);  // 000123A1 push edi
    c.edi = R32(c.edx + c.ecx * 4);  // 000123A2 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x000123AA);  // 000123A5 call 0x0031F4B0
    c.edi = Pop(c);  // 000123AA pop edi
    return Ret(c, 0x4);  // 000123AB ret 0x04
}

// MainMenu_Dtor (00012520)
// the main menu: its panel (+0x38) and its child (+0x34) deleted, then a menu's destruction; the menu in eax
void MainMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012520 push esi
    c.esi = c.eax;  // 00012521 mov esi, eax
    Push(c, c.edi);  // 00012523 push edi
    c.edi = R32(c.esi + 0x38u);  // 00012524 mov edi, [esi+0x38]
    ua = c.edi;
    W32(c.esi, 0x829B80u);  // 00012529 mov dword ptr [esi], 0x829B80
    if (ua != 0) {  // 0001252F jz 0x0001256D
        c.eax = c.edi;  // 00012531 mov eax, edi
        CallAt(c, 0x00316620, 0x00012538);  // 00012533 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012538 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001253D jz 0x0001254F
            Push(c, c.eax);  // 0001253F push eax
            CallAt(c, 0x000939B0, 0x00012545);  // 00012540 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012545 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012548 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001254F mov eax, [edi]
        if (c.eax != 0) {  // 00012553 jz 0x00012564
            Push(c, c.eax);  // 00012555 push eax
            CallAt(c, 0x000939B0, 0x0001255B);  // 00012556 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001255B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001255E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012564 push edi
        CallAt(c, 0x000428D0, 0x0001256A);  // 00012565 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001256A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x34u);  // 0001256D mov ecx, [esi+0x34]
    if (c.ecx != 0) {  // 00012572 jz 0x0001257A
        c.eax = R32(c.ecx);  // 00012574 mov eax, [ecx]
        Push(c, 0x1u);  // 00012576 push 0x01
        CallAt(c, R32(c.eax), 0x0001257A);  // 00012578 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001257A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012585);  // 00012580 call 0x0032EA00
    c.edi = Pop(c);  // 00012585 pop edi
    c.esi = Pop(c);  // 00012586 pop esi
    return Ret(c);  // 00012587 ret
}

// UIScreenMgr_Update (0030EEA0)
// a screen manager's frame: the active screen's update (vtable +0x30, the argument passed on), then the manager's
// own (+0x14); the in-game screens' update is the same code
void UIScreenMgr_Update(X86Context& c) {
    Push(c, c.esi);  // 0030EEA0 push esi
    c.esi = c.ecx;  // 0030EEA1 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0030EEA3 mov eax, [esi+0x0C]
    if (int32_t(c.eax) < 0) goto loc_0030EEC4;  // 0030EEA8 jl 0x0030EEC4
    c.ecx = R32(c.esi + 0x4u);  // 0030EEAA mov ecx, [esi+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) goto loc_0030EEC4;  // 0030EEB1 jz 0x0030EEC4
    c.edx = c.eax;  // 0030EEB3 mov edx, eax
    c.eax = c.ecx;  // 0030EEB5 mov eax, ecx
    c.ecx = R32(c.eax + c.edx * 4);  // 0030EEB7 mov ecx, [eax+edx*4]
    c.eax = R32(c.esp + 0x8u);  // 0030EEBA mov eax, [esp+0x08]
    c.edx = R32(c.ecx);  // 0030EEBE mov edx, [ecx]
    Push(c, c.eax);  // 0030EEC0 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030EEC4);  // 0030EEC1 call [edx+0x30]
loc_0030EEC4:
    c.edx = R32(c.esi);  // 0030EEC4 mov edx, [esi]
    c.ecx = c.esi;  // 0030EEC6 mov ecx, esi
    CallAt(c, R32(c.edx + 0x14u), 0x0030EECB);  // 0030EEC8 call [edx+0x14]
    c.esi = Pop(c);  // 0030EECB pop esi
    return Ret(c, 0x4);  // 0030EECC ret 0x04
}

// UIScreenMgr_LayoutAll (0030EED0)
// the manager's layout (vtable +0x18), then each screen's (+0x1c); eax the count
void UIScreenMgr_LayoutAll(X86Context& c) {
    Push(c, c.esi);  // 0030EED0 push esi
    c.esi = c.ecx;  // 0030EED1 mov esi, ecx
    c.eax = R32(c.esi);  // 0030EED3 mov eax, [esi]
    Push(c, c.edi);  // 0030EED5 push edi
    CallAt(c, R32(c.eax + 0x18u), 0x0030EED9);  // 0030EED6 call [eax+0x18]
    c.eax = R32(c.esi + 0x14u);  // 0030EED9 mov eax, [esi+0x14]
    c.edi = 0u;  // 0030EEDC xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0030EEF5;  // 0030EEE0 jle 0x0030EEF5
loc_0030EEE2:
    c.ecx = R32(c.esi + 0x4u);  // 0030EEE2 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.edi * 4);  // 0030EEE5 mov ecx, [ecx+edi*4]
    c.edx = R32(c.ecx);  // 0030EEE8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x1Cu), 0x0030EEED);  // 0030EEEA call [edx+0x1C]
    c.eax = R32(c.esi + 0x14u);  // 0030EEED mov eax, [esi+0x14]
    c.edi = c.edi + 1u;  // 0030EEF0 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0030EEE2;  // 0030EEF3 jl 0x0030EEE2
loc_0030EEF5:
    c.edi = Pop(c);  // 0030EEF5 pop edi
    c.esi = Pop(c);  // 0030EEF6 pop esi
    return Ret(c);  // 0030EEF7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011F90) { decomp::exact::UIScreenMgr_DeletingDtor(ctx); }
DECOMP_FUNC(00012140) { decomp::exact::UIRootMenu_Dtor(ctx); }
DECOMP_FUNC(000121B0) { decomp::exact::UIRootMenu_DeletingDtor(ctx); }
DECOMP_FUNC(00012220) { decomp::exact::TitleMenu_Dtor(ctx); }
DECOMP_FUNC(00012290) { decomp::exact::TitleMenu_DeletingDtor(ctx); }
DECOMP_FUNC(000122B0) { decomp::exact::InGameScreens_DeletingDtor(ctx); }
DECOMP_FUNC(000122E0) { decomp::exact::UIDialog_DeletingDtor(ctx); }
DECOMP_FUNC(00012370) { decomp::exact::UI_DialogSetDefaultButton(ctx); }
DECOMP_FUNC(00012390) { decomp::exact::UI_DialogLayoutButtons(ctx); }
DECOMP_FUNC(00012520) { decomp::exact::MainMenu_Dtor(ctx); }
DECOMP_FUNC(0030EEA0) { decomp::exact::UIScreenMgr_Update(ctx); }
DECOMP_FUNC(0030EED0) { decomp::exact::UIScreenMgr_LayoutAll(ctx); }
