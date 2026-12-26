// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// GameplayMenu_Dtor (00012640)
// panel +0x34, child +0x38
void GameplayMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012640 push esi
    c.esi = c.eax;  // 00012641 mov esi, eax
    Push(c, c.edi);  // 00012643 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012644 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828930u);  // 00012649 mov dword ptr [esi], 0x828930
    if (ua != 0) {  // 0001264F jz 0x0001268D
        c.eax = c.edi;  // 00012651 mov eax, edi
        CallAt(c, 0x00316620, 0x00012658);  // 00012653 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012658 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001265D jz 0x0001266F
            Push(c, c.eax);  // 0001265F push eax
            CallAt(c, 0x000939B0, 0x00012665);  // 00012660 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012665 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012668 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001266F mov eax, [edi]
        if (c.eax != 0) {  // 00012673 jz 0x00012684
            Push(c, c.eax);  // 00012675 push eax
            CallAt(c, 0x000939B0, 0x0001267B);  // 00012676 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001267B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001267E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012684 push edi
        CallAt(c, 0x000428D0, 0x0001268A);  // 00012685 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001268A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001268D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012692 jz 0x0001269A
        c.eax = R32(c.ecx);  // 00012694 mov eax, [ecx]
        Push(c, 0x1u);  // 00012696 push 0x01
        CallAt(c, R32(c.eax), 0x0001269A);  // 00012698 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001269A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000126A5);  // 000126A0 call 0x0032EA00
    c.edi = Pop(c);  // 000126A5 pop edi
    c.esi = Pop(c);  // 000126A6 pop esi
    return Ret(c);  // 000126A7 ret
}

// ControllerConfigMenu_Dtor (00012730)
// panel +0x34, child +0x38
void ControllerConfigMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012730 push esi
    c.esi = c.eax;  // 00012731 mov esi, eax
    Push(c, c.edi);  // 00012733 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012734 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829C48u);  // 00012739 mov dword ptr [esi], 0x829C48
    if (ua != 0) {  // 0001273F jz 0x0001277D
        c.eax = c.edi;  // 00012741 mov eax, edi
        CallAt(c, 0x00316620, 0x00012748);  // 00012743 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012748 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001274D jz 0x0001275F
            Push(c, c.eax);  // 0001274F push eax
            CallAt(c, 0x000939B0, 0x00012755);  // 00012750 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012755 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012758 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001275F mov eax, [edi]
        if (c.eax != 0) {  // 00012763 jz 0x00012774
            Push(c, c.eax);  // 00012765 push eax
            CallAt(c, 0x000939B0, 0x0001276B);  // 00012766 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001276B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001276E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012774 push edi
        CallAt(c, 0x000428D0, 0x0001277A);  // 00012775 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001277A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001277D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012782 jz 0x0001278A
        c.eax = R32(c.ecx);  // 00012784 mov eax, [ecx]
        Push(c, 0x1u);  // 00012786 push 0x01
        CallAt(c, R32(c.eax), 0x0001278A);  // 00012788 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001278A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012795);  // 00012790 call 0x0032EA00
    c.edi = Pop(c);  // 00012795 pop edi
    c.esi = Pop(c);  // 00012796 pop esi
    return Ret(c);  // 00012797 ret
}

// ControllerConfigMenu_Dtor_00012800 (00012800)
// panel +0x34, child +0x38
void ControllerConfigMenu_Dtor_00012800(X86Context& c) {
    Push(c, c.esi);  // 00012800 push esi
    c.esi = c.ecx;  // 00012801 mov esi, ecx
    c.eax = c.esi;  // 00012803 mov eax, esi
    CallAt(c, 0x00012730, 0x0001280A);  // 00012805 call 0x00012730
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001280F jz 0x0001281A
        Push(c, c.esi);  // 00012811 push esi
        CallAt(c, 0x000428D0, 0x00012817);  // 00012812 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012817 add esp, 0x04
    }
    c.eax = c.esi;  // 0001281A mov eax, esi
    c.esi = Pop(c);  // 0001281C pop esi
    return Ret(c, 0x4);  // 0001281D ret 0x04
}

// ScreenMenu_Dtor (00012820)
// panel +0x34, child +0x38
void ScreenMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012820 push esi
    c.esi = c.eax;  // 00012821 mov esi, eax
    Push(c, c.edi);  // 00012823 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012824 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x828B88u);  // 00012829 mov dword ptr [esi], 0x828B88
    if (ua != 0) {  // 0001282F jz 0x0001286D
        c.eax = c.edi;  // 00012831 mov eax, edi
        CallAt(c, 0x00316620, 0x00012838);  // 00012833 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012838 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001283D jz 0x0001284F
            Push(c, c.eax);  // 0001283F push eax
            CallAt(c, 0x000939B0, 0x00012845);  // 00012840 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012845 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012848 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001284F mov eax, [edi]
        if (c.eax != 0) {  // 00012853 jz 0x00012864
            Push(c, c.eax);  // 00012855 push eax
            CallAt(c, 0x000939B0, 0x0001285B);  // 00012856 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001285B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001285E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012864 push edi
        CallAt(c, 0x000428D0, 0x0001286A);  // 00012865 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001286A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001286D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012872 jz 0x0001287A
        c.eax = R32(c.ecx);  // 00012874 mov eax, [ecx]
        Push(c, 0x1u);  // 00012876 push 0x01
        CallAt(c, R32(c.eax), 0x0001287A);  // 00012878 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 0001287A mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012885);  // 00012880 call 0x0032EA00
    c.edi = Pop(c);  // 00012885 pop edi
    c.esi = Pop(c);  // 00012886 pop esi
    return Ret(c);  // 00012887 ret
}

// OptionsMenu_Dtor (00012A80)
// panel +0x34, child +0x38
void OptionsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012A80 push esi
    c.esi = c.eax;  // 00012A81 mov esi, eax
    Push(c, c.edi);  // 00012A83 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012A84 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829348u);  // 00012A89 mov dword ptr [esi], 0x829348
    if (ua != 0) {  // 00012A8F jz 0x00012ACD
        c.eax = c.edi;  // 00012A91 mov eax, edi
        CallAt(c, 0x00316620, 0x00012A98);  // 00012A93 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012A98 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012A9D jz 0x00012AAF
            Push(c, c.eax);  // 00012A9F push eax
            CallAt(c, 0x000939B0, 0x00012AA5);  // 00012AA0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012AA5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012AA8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012AAF mov eax, [edi]
        if (c.eax != 0) {  // 00012AB3 jz 0x00012AC4
            Push(c, c.eax);  // 00012AB5 push eax
            CallAt(c, 0x000939B0, 0x00012ABB);  // 00012AB6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012ABB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012ABE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012AC4 push edi
        CallAt(c, 0x000428D0, 0x00012ACA);  // 00012AC5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012ACA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00012ACD mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012AD2 jz 0x00012ADA
        c.eax = R32(c.ecx);  // 00012AD4 mov eax, [ecx]
        Push(c, 0x1u);  // 00012AD6 push 0x01
        CallAt(c, R32(c.eax), 0x00012ADA);  // 00012AD8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00012ADA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012AE5);  // 00012AE0 call 0x0032EA00
    c.edi = Pop(c);  // 00012AE5 pop edi
    c.esi = Pop(c);  // 00012AE6 pop esi
    return Ret(c);  // 00012AE7 ret
}

// AdvancedOptionsMenu_Dtor (00012C00)
// panel +0x34
void AdvancedOptionsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012C00 push esi
    c.esi = c.eax;  // 00012C01 mov esi, eax
    Push(c, c.edi);  // 00012C03 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012C04 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x82A388u);  // 00012C09 mov dword ptr [esi], 0x82A388
    if (ua != 0) {  // 00012C0F jz 0x00012C4D
        c.eax = c.edi;  // 00012C11 mov eax, edi
        CallAt(c, 0x00316620, 0x00012C18);  // 00012C13 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012C18 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012C1D jz 0x00012C2F
            Push(c, c.eax);  // 00012C1F push eax
            CallAt(c, 0x000939B0, 0x00012C25);  // 00012C20 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012C25 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012C28 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012C2F mov eax, [edi]
        if (c.eax != 0) {  // 00012C33 jz 0x00012C44
            Push(c, c.eax);  // 00012C35 push eax
            CallAt(c, 0x000939B0, 0x00012C3B);  // 00012C36 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012C3B add esp, 0x04
            W32(c.edi, 0x0u);  // 00012C3E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012C44 push edi
        CallAt(c, 0x000428D0, 0x00012C4A);  // 00012C45 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012C4A add esp, 0x04
    }
    W32(c.esi, 0x82A628u);  // 00012C4D mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012C58);  // 00012C53 call 0x0032EA00
    c.edi = Pop(c);  // 00012C58 pop edi
    c.esi = Pop(c);  // 00012C59 pop esi
    return Ret(c);  // 00012C5A ret
}

// AdvancedOptionsMenu_Dtor_00012C80 (00012C80)
// panel +0x34
void AdvancedOptionsMenu_Dtor_00012C80(X86Context& c) {
    Push(c, c.esi);  // 00012C80 push esi
    c.esi = c.ecx;  // 00012C81 mov esi, ecx
    c.eax = c.esi;  // 00012C83 mov eax, esi
    CallAt(c, 0x00012C00, 0x00012C8A);  // 00012C85 call 0x00012C00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012C8F jz 0x00012C9A
        Push(c, c.esi);  // 00012C91 push esi
        CallAt(c, 0x000428D0, 0x00012C97);  // 00012C92 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012C97 add esp, 0x04
    }
    c.eax = c.esi;  // 00012C9A mov eax, esi
    c.esi = Pop(c);  // 00012C9C pop esi
    return Ret(c, 0x4);  // 00012C9D ret 0x04
}

// ControllerConfigMenu_UpdateLabelColors (0030E080)
// the first items' value (their +0x84 into a word on the stack) shown on labels (+0x90): item 0, 1 and 4 onto the
// controller screen's labels +0x3c, +0x40 and +0x44 (the menu in esi)
void ControllerConfigMenu_UpdateLabelColors(X86Context& c) {
    Push(c, c.ecx);  // 0030E080 push ecx
    c.eax = R32(c.esi + 0x4u);  // 0030E081 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030E084 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030E086 mov edx, [ecx]
    c.eax = c.esp;  // 0030E088 lea eax, [esp]
    Push(c, c.eax);  // 0030E08B push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E092);  // 0030E08C call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 0030E092 mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 0030E095 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E097 mov edx, [ecx]
    Push(c, c.eax);  // 0030E099 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E0A0);  // 0030E09A call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E0A0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 0030E0A3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 0030E0A6 mov edx, [ecx]
    c.eax = c.esp;  // 0030E0A8 lea eax, [esp]
    Push(c, c.eax);  // 0030E0AB push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E0B2);  // 0030E0AC call [edx+0x84]
    c.ecx = R32(c.esi + 0x40u);  // 0030E0B2 mov ecx, [esi+0x40]
    c.eax = R32(c.eax);  // 0030E0B5 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E0B7 mov edx, [ecx]
    Push(c, c.eax);  // 0030E0B9 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E0C0);  // 0030E0BA call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 0030E0C0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x10u);  // 0030E0C3 mov ecx, [ecx+0x10]
    c.edx = R32(c.ecx);  // 0030E0C6 mov edx, [ecx]
    c.eax = c.esp;  // 0030E0C8 lea eax, [esp]
    Push(c, c.eax);  // 0030E0CB push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0030E0D2);  // 0030E0CC call [edx+0x84]
    c.ecx = R32(c.esi + 0x44u);  // 0030E0D2 mov ecx, [esi+0x44]
    c.eax = R32(c.eax);  // 0030E0D5 mov eax, [eax]
    c.edx = R32(c.ecx);  // 0030E0D7 mov edx, [ecx]
    Push(c, c.eax);  // 0030E0D9 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0030E0E0);  // 0030E0DA call [edx+0x90]
    c.ecx = Pop(c);  // 0030E0E0 pop ecx
    return Ret(c);  // 0030E0E1 ret
}

// ControllerConfigMenu_UpdateOptionText (0030E2F0)
// a controller option's on or off text (0x82c550 on, 0x82c540 off) by its flag, on its label, then the labels'
// colors (the menu in eax)
void ControllerConfigMenu_UpdateOptionText(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0030E2F0 push esi
    c.esi = c.eax;  // 0030E2F1 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xCDu)));  // 0030E2F3 mov al, byte ptr [esi+0xCD]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0030E2FB mov eax, 0x82C550
    if (ua == 0) {  // 0030E300 jnz 0x0030E307
        c.eax = 0x82C540u;  // 0030E302 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x40u);  // 0030E307 mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 0030E30A mov edx, [ecx]
    Push(c, c.eax);  // 0030E30C push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030E310);  // 0030E30D call [edx+0x6C]
    CallAt(c, 0x0030E080, 0x0030E315);  // 0030E310 call 0x0030E080
    c.esi = Pop(c);  // 0030E315 pop esi
    return Ret(c);  // 0030E316 ret
}

// ControllerConfigMenu_UpdateOptionText_0030E320 (0030E320)
// a controller option's on or off text (0x82c550 on, 0x82c540 off) by its flag, on its label, then the labels'
// colors (the menu in eax)
void ControllerConfigMenu_UpdateOptionText_0030E320(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0030E320 push esi
    c.esi = c.eax;  // 0030E321 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xCCu)));  // 0030E323 mov al, byte ptr [esi+0xCC]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0030E32B mov eax, 0x82C550
    if (ua == 0) {  // 0030E330 jnz 0x0030E337
        c.eax = 0x82C540u;  // 0030E332 mov eax, 0x82C540
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 0030E337 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 0030E33A mov edx, [ecx]
    Push(c, c.eax);  // 0030E33C push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030E340);  // 0030E33D call [edx+0x6C]
    CallAt(c, 0x0030E080, 0x0030E345);  // 0030E340 call 0x0030E080
    c.esi = Pop(c);  // 0030E345 pop esi
    return Ret(c);  // 0030E346 ret
}

// GameplayMenu_RestoreSelection (00339050)
// GameplayMenu_RestoreSelection: the selection restored, the background movie opened, the five gameplay switches
// copied from the settings (+0x7c..+0x80) and shown on or off (the first one only in language 0), the labels coloured
void GameplayMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00339050 push ebx
    Push(c, c.esi);  // 00339051 push esi
    Push(c, c.edi);  // 00339052 push edi
    c.ebx = c.ecx;  // 00339053 mov ebx, ecx
    CallAt(c, 0x00314B20, 0x0033905A);  // 00339055 call 0x00314B20
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0033905A mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_00339097;  // 00339061 jnz 0x00339097
    Push(c, 0x82CACCu);  // 00339063 push 0x82CACC
    CallAt(c, 0x00332030, 0x0033906D);  // 00339068 call 0x00332030
    c.esp = c.esp + 0x4u;  // 0033906D add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00339097;  // 00339072 jz 0x00339097
    c.eax = R32(0x95F458u);  // 00339074 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00339079 push 0x43F00000
    Push(c, 0x44200000u);  // 0033907E push 0x44200000
    Push(c, 0x0u);  // 00339083 push 0x00
    Push(c, 0x0u);  // 00339085 push 0x00
    Push(c, c.eax);  // 00339087 push eax
    CallAt(c, 0x0005DED0, 0x0033908D);  // 00339088 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 0033908D add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00339090 mov byte ptr [0x0095F91A], 0x01
loc_00339097:
    SetLow8(c.ecx, uint32_t(R8(0x8DCE68u)));  // 00339097 mov cl, byte ptr [0x008DCE68]
    W8(c.ebx + 0x7Cu, uint8_t((c.ecx & 0xFF)));  // 0033909D mov byte ptr [ebx+0x7C], cl
    SetLow8(c.edx, uint32_t(R8(0x8DCE6Au)));  // 003390A0 mov dl, byte ptr [0x008DCE6A]
    W8(c.ebx + 0x7Eu, uint8_t((c.edx & 0xFF)));  // 003390A6 mov byte ptr [ebx+0x7E], dl
    SetLow8(c.eax, uint32_t(R8(0x8DCE69u)));  // 003390A9 mov al, byte ptr [0x008DCE69]
    W8(c.ebx + 0x7Du, uint8_t((c.eax & 0xFF)));  // 003390AE mov byte ptr [ebx+0x7D], al
    c.eax = R32(0x8DCE6Cu);  // 003390B1 mov eax, [0x008DCE6C]
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 003390B8 setnz cl
    W8(c.ebx + 0x7Fu, uint8_t((c.ecx & 0xFF)));  // 003390BB mov byte ptr [ebx+0x7F], cl
    SetLow8(c.edx, uint32_t(R8(0x8DCE70u)));  // 003390BE mov dl, byte ptr [0x008DCE70]
    W8(c.ebx + 0x80u, uint8_t((c.edx & 0xFF)));  // 003390C4 mov byte ptr [ebx+0x80], dl
    c.esi = 0u;  // 003390CA xor esi, esi
    c.edi = c.ebx + 0x3Cu;  // 003390CC lea edi, [ebx+0x3C]
loc_003390D0:
    c.eax = R32(0x95F5DCu);  // 003390D0 mov eax, [0x0095F5DC]
    if (c.eax != 0) {  // 003390D7 jz 0x003390DD
        if (c.esi == 0) goto loc_003390F7;  // 003390DB jz 0x003390F7
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + c.esi * 1 + 0x7Cu)));  // 003390DD mov al, byte ptr [ebx+esi*1+0x7C]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 003390E3 mov eax, 0x82C550
    if (ua == 0) {  // 003390E8 jnz 0x003390EF
        c.eax = 0x82C540u;  // 003390EA mov eax, 0x82C540
    }
    c.ecx = R32(c.edi);  // 003390EF mov ecx, [edi]
    c.edx = R32(c.ecx);  // 003390F1 mov edx, [ecx]
    Push(c, c.eax);  // 003390F3 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003390F7);  // 003390F4 call [edx+0x6C]
loc_003390F7:
    c.esi = c.esi + 1u;  // 003390F7 inc esi
    c.edi = c.edi + 0x4u;  // 003390F8 add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x5u)) goto loc_003390D0;  // 003390FE jl 0x003390D0
    CallAt(c, 0x0030E390, 0x00339105);  // 00339100 call 0x0030E390
    c.edi = Pop(c);  // 00339105 pop edi
    c.esi = Pop(c);  // 00339106 pop esi
    c.ebx = Pop(c);  // 00339107 pop ebx
    return Ret(c);  // 00339108 ret
}

// OptionsMenu_RestoreSelection (00339110)
// OptionsMenu_RestoreSelection: the selection restored, the remembered row (+0x3c) selected again (+0x88), the
// background movie opened
void OptionsMenu_RestoreSelection(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00339110 push esi
    c.esi = c.ecx;  // 00339111 mov esi, ecx
    CallAt(c, 0x00314B20, 0x00339118);  // 00339113 call 0x00314B20
    c.ecx = R32(c.esi + 0x3Cu);  // 00339118 mov ecx, [esi+0x3C]
    c.eax = R32(c.esi);  // 0033911B mov eax, [esi]
    Push(c, 0x1u);  // 0033911D push 0x01
    Push(c, c.ecx);  // 0033911F push ecx
    c.ecx = c.esi;  // 00339120 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x00339128);  // 00339122 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00339128 mov al, byte ptr [0x0095F91A]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 0033912F pop esi
    if (ua != 0) goto loc_00339167;  // 00339130 jnz 0x00339167
    Push(c, 0x82CACCu);  // 00339132 push 0x82CACC
    CallAt(c, 0x00332030, 0x0033913C);  // 00339137 call 0x00332030
    c.esp = c.esp + 0x4u;  // 0033913C add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00339167;  // 00339141 jz 0x00339167
    c.edx = R32(0x95F458u);  // 00339143 mov edx, [0x0095F458]
    Push(c, 0x43F00000u);  // 00339149 push 0x43F00000
    Push(c, 0x44200000u);  // 0033914E push 0x44200000
    Push(c, 0x0u);  // 00339153 push 0x00
    Push(c, 0x0u);  // 00339155 push 0x00
    Push(c, c.edx);  // 00339157 push edx
    CallAt(c, 0x0005DED0, 0x0033915D);  // 00339158 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 0033915D add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00339160 mov byte ptr [0x0095F91A], 0x01
loc_00339167:
    return Ret(c);  // 00339167 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00012640) { decomp::exact::GameplayMenu_Dtor(ctx); }
DECOMP_FUNC(00012730) { decomp::exact::ControllerConfigMenu_Dtor(ctx); }
DECOMP_FUNC(00012800) { decomp::exact::ControllerConfigMenu_Dtor_00012800(ctx); }
DECOMP_FUNC(00012820) { decomp::exact::ScreenMenu_Dtor(ctx); }
DECOMP_FUNC(00012A80) { decomp::exact::OptionsMenu_Dtor(ctx); }
DECOMP_FUNC(00012C00) { decomp::exact::AdvancedOptionsMenu_Dtor(ctx); }
DECOMP_FUNC(00012C80) { decomp::exact::AdvancedOptionsMenu_Dtor_00012C80(ctx); }
DECOMP_FUNC(0030E080) { decomp::exact::ControllerConfigMenu_UpdateLabelColors(ctx); }
DECOMP_FUNC(0030E2F0) { decomp::exact::ControllerConfigMenu_UpdateOptionText(ctx); }
DECOMP_FUNC(0030E320) { decomp::exact::ControllerConfigMenu_UpdateOptionText_0030E320(ctx); }
DECOMP_FUNC(00339050) { decomp::exact::GameplayMenu_RestoreSelection(ctx); }
DECOMP_FUNC(00339110) { decomp::exact::OptionsMenu_RestoreSelection(ctx); }
