// script / g_script, agent 3 round 19: small functions (0x30D240, 0x30D2B0, 0x30E760, 0x30E7C0, 0x30E840, 0x30E8A0,
// 0x30E940, 0x30E9A0, 0x30E9D0, 0x30F0E0, 0x30F150, 0x30F170, 0x313D30, 0x313D50, 0x313D70, 0x313D90).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FE_MenuBackOrQuit (0030D240): 0x95F91A cleared and the menu manager sent 1 or 2 by the current menu's +0x3C/+0x5C
// state; returns 1
void FE_MenuBackOrQuit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F8F8u);  // 0030D240 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx + 0x4u);  // 0030D246 mov eax, [ecx+0x04]
    c.edx = R32(c.eax + 0x3Cu);  // 0030D249 mov edx, [eax+0x3C]
    ua = R32(c.edx + 0x4Cu); ub = 0x3u;
    W8(0x95F91Au, uint8_t(0x0u));  // 0030D250 mov byte ptr [0x0095F91A], 0x00
    if (ua == ub) {  // 0030D257 jnz 0x0030D263
        c.eax = R32(c.ecx);  // 0030D259 mov eax, [ecx]
        Push(c, 0x1u);  // 0030D25B push 0x01
        CallAt(c, R32(c.eax + 0xCu), 0x0030D260);  // 0030D25D call [eax+0x0C]
        SetLow8(c.eax, 0x1u);  // 0030D260 mov al, 0x01
        return Ret(c);  // 0030D262 ret
    }
    c.edx = R32(c.ecx + 0x4u);  // 0030D263 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x3Cu);  // 0030D266 mov eax, [edx+0x3C]
    c.edx = R32(c.eax + 0x5Cu);  // 0030D269 mov edx, [eax+0x5C]
    if (c.edx != 0) {  // 0030D26E jz 0x0030D27A
        c.edx = R32(c.ecx);  // 0030D270 mov edx, [ecx]
        Push(c, 0x1u);  // 0030D272 push 0x01
        CallAt(c, R32(c.edx + 0xCu), 0x0030D277);  // 0030D274 call [edx+0x0C]
        SetLow8(c.eax, 0x1u);  // 0030D277 mov al, 0x01
        return Ret(c);  // 0030D279 ret
    }
    c.eax = R32(c.ecx);  // 0030D27A mov eax, [ecx]
    Push(c, 0x2u);  // 0030D27C push 0x02
    CallAt(c, R32(c.eax + 0xCu), 0x0030D281);  // 0030D27E call [eax+0x0C]
    SetLow8(c.eax, 0x1u);  // 0030D281 mov al, 0x01
    return Ret(c);  // 0030D283 ret
}

// FE_ResumeScriptMenu (0030D2B0): the menu manager's current menu +0x48 cleared and its method 0x40 called; returns 0
void FE_ResumeScriptMenu(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030D2B0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030D2B5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0030D2B8 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x0u);  // 0030D2BB mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8F8u);  // 0030D2C2 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030D2C7 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x3Cu);  // 0030D2CA mov ecx, [ecx+0x3C]
    c.edx = R32(c.ecx);  // 0030D2CD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x40u), 0x0030D2D2);  // 0030D2CF call [edx+0x40]
    SetLow8(c.eax, 0u);  // 0030D2D2 xor al, al
    return Ret(c);  // 0030D2D4 ret
}

// Scr_CallHandler44 (0030E760): (ret 4) the object's +0x44 handler called when set
void Scr_CallHandler44(X86Context& c) {
    c.eax = R32(c.ecx + 0x44u);  // 0030E760 mov eax, [ecx+0x44]
    if (c.eax != 0) {  // 0030E765 jz 0x0030E769
        CallAt(c, c.eax, 0x0030E769);  // 0030E767 call eax
    }
    return Ret(c, 0x4);  // 0030E769 ret 0x04
}

// Scr_FreeChildren (0030E7C0): (esi the object) +0x30 cleared and the +0x10, +0x14 and +0x24 children destroyed; +0x10
// and +0x14 cleared
void Scr_FreeChildren(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x10u);  // 0030E7C0 mov ecx, [esi+0x10]
    Push(c, c.edi);  // 0030E7C3 push edi
    c.edi = 0u;  // 0030E7C4 xor edi, edi
    ua = c.ecx; ub = c.edi;
    W32(c.esi + 0x30u, c.edi);  // 0030E7C8 mov [esi+0x30], edi
    if (ua != ub) {  // 0030E7CB jz 0x0030E7D3
        c.eax = R32(c.ecx);  // 0030E7CD mov eax, [ecx]
        Push(c, 0x1u);  // 0030E7CF push 0x01
        CallAt(c, R32(c.eax), 0x0030E7D3);  // 0030E7D1 call [eax]
    }
    c.ecx = R32(c.esi + 0x14u);  // 0030E7D3 mov ecx, [esi+0x14]
    if (c.ecx != c.edi) {  // 0030E7D8 jz 0x0030E7E0
        c.edx = R32(c.ecx);  // 0030E7DA mov edx, [ecx]
        Push(c, 0x1u);  // 0030E7DC push 0x01
        CallAt(c, R32(c.edx), 0x0030E7E0);  // 0030E7DE call [edx]
    }
    c.ecx = R32(c.esi + 0x24u);  // 0030E7E0 mov ecx, [esi+0x24]
    if (c.ecx != c.edi) {  // 0030E7E5 jz 0x0030E7ED
        c.eax = R32(c.ecx);  // 0030E7E7 mov eax, [ecx]
        Push(c, 0x1u);  // 0030E7E9 push 0x01
        CallAt(c, R32(c.eax), 0x0030E7ED);  // 0030E7EB call [eax]
    }
    W32(c.esi + 0x10u, c.edi);  // 0030E7ED mov [esi+0x10], edi
    W32(c.esi + 0x14u, c.edi);  // 0030E7F0 mov [esi+0x14], edi
    c.edi = Pop(c);  // 0030E7F3 pop edi
    return Ret(c);  // 0030E7F4 ret
}

// Scr_BroadcastToFour (0030E840): (edi the four objects; ret 4) method 0x34 of each called with the argument
void Scr_BroadcastToFour(X86Context& c) {
    c.ecx = R32(c.edi);  // 0030E840 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 0030E842 mov eax, [ecx]
    Push(c, c.esi);  // 0030E844 push esi
    c.esi = R32(c.esp + 0x8u);  // 0030E845 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0030E849 push esi
    CallAt(c, R32(c.eax + 0x34u), 0x0030E84D);  // 0030E84A call [eax+0x34]
    c.ecx = R32(c.edi + 0x4u);  // 0030E84D mov ecx, [edi+0x04]
    c.edx = R32(c.ecx);  // 0030E850 mov edx, [ecx]
    Push(c, c.esi);  // 0030E852 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x0030E856);  // 0030E853 call [edx+0x34]
    c.ecx = R32(c.edi + 0x8u);  // 0030E856 mov ecx, [edi+0x08]
    c.eax = R32(c.ecx);  // 0030E859 mov eax, [ecx]
    Push(c, c.esi);  // 0030E85B push esi
    CallAt(c, R32(c.eax + 0x34u), 0x0030E85F);  // 0030E85C call [eax+0x34]
    c.ecx = R32(c.edi + 0xCu);  // 0030E85F mov ecx, [edi+0x0C]
    c.edx = R32(c.ecx);  // 0030E862 mov edx, [ecx]
    Push(c, c.esi);  // 0030E864 push esi
    CallAt(c, R32(c.edx + 0x34u), 0x0030E868);  // 0030E865 call [edx+0x34]
    c.esi = Pop(c);  // 0030E868 pop esi
    return Ret(c, 0x4);  // 0030E869 ret 0x04
}

// Scr_CountLines (0030E8A0): (esi the object) the +0x2C and +0x28 children's counts (method 0xC4) added, plus one when
// the second is positive
void Scr_CountLines(X86Context& c) {
    c.ecx = R32(c.esi + 0x2Cu);  // 0030E8A0 mov ecx, [esi+0x2C]
    c.eax = R32(c.ecx);  // 0030E8A3 mov eax, [ecx]
    Push(c, c.ebx);  // 0030E8A5 push ebx
    Push(c, c.edi);  // 0030E8A6 push edi
    CallAt(c, R32(c.eax + 0xC4u), 0x0030E8AD);  // 0030E8A7 call [eax+0xC4]
    c.ecx = R32(c.esi + 0x28u);  // 0030E8AD mov ecx, [esi+0x28]
    c.edx = R32(c.ecx);  // 0030E8B0 mov edx, [ecx]
    c.edi = c.eax;  // 0030E8B2 mov edi, eax
    c.ebx = 0u;  // 0030E8B4 xor ebx, ebx
    CallAt(c, R32(c.edx + 0xC4u), 0x0030E8BC);  // 0030E8B6 call [edx+0xC4]
    if (int32_t(c.eax) > 0) {  // 0030E8BE jle 0x0030E8D1
        c.ecx = R32(c.esi + 0x28u);  // 0030E8C0 mov ecx, [esi+0x28]
        c.eax = R32(c.ecx);  // 0030E8C3 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xC4u), 0x0030E8CB);  // 0030E8C5 call [eax+0xC4]
        c.eax = c.eax + 1u;  // 0030E8CB inc eax
        c.eax = c.eax + c.edi;  // 0030E8CC add eax, edi
        c.edi = Pop(c);  // 0030E8CE pop edi
        c.ebx = Pop(c);  // 0030E8CF pop ebx
        return Ret(c);  // 0030E8D0 ret
    }
    c.eax = c.ebx + c.edi * 1;  // 0030E8D1 lea eax, [ebx+edi*1]
    c.edi = Pop(c);  // 0030E8D4 pop edi
    c.ebx = Pop(c);  // 0030E8D5 pop ebx
    return Ret(c);  // 0030E8D6 ret
}

// Scr_MenuAdvance (0030E940): the menu sent 0 or 1 by the 0x95EE01, 0x8DD1CE and 0x95EE09 flags
void Scr_MenuAdvance(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95EE01u)));  // 0030E940 mov al, byte ptr [0x0095EE01]
    if ((c.eax & 0xFF) == 0) {  // 0030E947 jnz 0x0030E979
        SetLow8(c.eax, uint32_t(R8(0x8DD1CEu)));  // 0030E949 mov al, byte ptr [0x008DD1CE]
        if ((c.eax & 0xFF) != 0) {  // 0030E950 jz 0x0030E961
            c.eax = R32(c.ecx);  // 0030E952 mov eax, [ecx]
            Push(c, 0x0u);  // 0030E954 push 0x00
            CallAt(c, R32(c.eax + 0xCu), 0x0030E959);  // 0030E956 call [eax+0x0C]
            W8(0x8DD1CEu, uint8_t(0x0u));  // 0030E959 mov byte ptr [0x008DD1CE], 0x00
            return Ret(c);  // 0030E960 ret
        }
        SetLow8(c.eax, uint32_t(R8(0x95EE09u)));  // 0030E961 mov al, byte ptr [0x0095EE09]
        if ((c.eax & 0xFF) == 0) {  // 0030E968 jnz 0x0030E972
            c.edx = R32(c.ecx);  // 0030E96A mov edx, [ecx]
            Push(c, 0x0u);  // 0030E96C push 0x00
            CallAt(c, R32(c.edx + 0xCu), 0x0030E971);  // 0030E96E call [edx+0x0C]
            return Ret(c);  // 0030E971 ret
        }
        c.eax = R32(c.ecx);  // 0030E972 mov eax, [ecx]
        Push(c, 0x1u);  // 0030E974 push 0x01
        CallAt(c, R32(c.eax + 0xCu), 0x0030E979);  // 0030E976 call [eax+0x0C]
    }
    return Ret(c);  // 0030E979 ret
}

// Scr_SetSlotString (0030E9A0): (esi the object, ecx the slot) 0x11DD20 into slot +0x38 and +0x34 set
void Scr_SetSlotString(X86Context& c) {
    Push(c, c.eax);  // 0030E9A0 push eax
    c.ecx = c.esi + c.ecx * 4 + 0x38u;  // 0030E9A1 lea ecx, [esi+ecx*4+0x38]
    CallAt(c, 0x0011DD20, 0x0030E9AA);  // 0030E9A5 call 0x0011DD20
    W8(c.esi + 0x34u, uint8_t(0x1u));  // 0030E9AA mov byte ptr [esi+0x34], 0x01
    return Ret(c);  // 0030E9AE ret
}

// Scr_AddString (0030E9D0): (esi the list; ret 4) the string added at the next slot (0x11D600) and its index returned;
// -1 when full
void Scr_AddString(X86Context& c) {
    c.eax = R32(c.esi + 0xCu);  // 0030E9D0 mov eax, [esi+0x0C]
    if (c.eax < 0x3u) {  // 0030E9D6 jnb 0x0030E9F1
        c.ecx = c.esi + c.eax * 4 + 0x10u;  // 0030E9D8 lea ecx, [esi+eax*4+0x10]
        c.eax = c.eax + 1u;  // 0030E9DC inc eax
        W32(c.esi + 0xCu, c.eax);  // 0030E9DD mov [esi+0x0C], eax
        c.eax = R32(c.esp + 0x4u);  // 0030E9E0 mov eax, [esp+0x04]
        Push(c, c.eax);  // 0030E9E4 push eax
        CallAt(c, 0x0011D600, 0x0030E9EA);  // 0030E9E5 call 0x0011D600
        c.eax = R32(c.esi + 0xCu);  // 0030E9EA mov eax, [esi+0x0C]
        c.eax = c.eax - 1u;  // 0030E9ED dec eax
        return Ret(c, 0x4);  // 0030E9EE ret 0x04
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030E9F1 or eax, 0xFFFFFFFF
    return Ret(c, 0x4);  // 0030E9F4 ret 0x04
}

// Scr_InitWidget (0030F0E0): (esi the widget, edi the parent) fields reset, +0x14 from method 0xA4, the parent's method
// 0x40 called and method tail-called
void Scr_InitWidget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(c.esi + 0x10u, c.edi);  // 0030F0E0 mov [esi+0x10], edi
    W32(c.esi + 0x4u, c.ecx);  // 0030F0E3 mov [esi+0x04], ecx
    c.eax = R32(c.ecx);  // 0030F0E6 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xA4u), 0x0030F0EE);  // 0030F0E8 call [eax+0xA4]
    c.ecx = 0u;  // 0030F0EE xor ecx, ecx
    W8(c.esi + 0x14u, uint8_t((c.eax & 0xFF)));  // 0030F0F0 mov byte ptr [esi+0x14], al
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030F0F3 or eax, 0xFFFFFFFF
    ua = c.edi; ub = c.ecx;
    W8(c.esi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 0030F0F8 mov byte ptr [esi+0x15], cl
    W8(c.esi + 0x16u, uint8_t((c.ecx & 0xFF)));  // 0030F0FB mov byte ptr [esi+0x16], cl
    W16(c.esi + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 0030F0FE mov word ptr [esi+0x08], ax
    W16(c.esi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0030F102 mov word ptr [esi+0x0A], ax
    W16(c.esi + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0030F106 mov word ptr [esi+0x0C], ax
    W16(c.esi + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 0030F10A mov word ptr [esi+0x0E], ax
    if (ua != ub) {  // 0030F10E jz 0x0030F119
        c.edx = R32(c.edi);  // 0030F110 mov edx, [edi]
        Push(c, 0x1u);  // 0030F112 push 0x01
        c.ecx = c.edi;  // 0030F114 mov ecx, edi
        CallAt(c, R32(c.edx + 0x40u), 0x0030F119);  // 0030F116 call [edx+0x40]
    }
    c.eax = R32(c.esi);  // 0030F119 mov eax, [esi]
    c.ecx = c.esi;  // 0030F11B mov ecx, esi
    return Jump(c, R32(c.eax + 0x94u));  // 0030F11D jmp [eax+0x94]
}

// Scr_DestroyChild2C (0030F150): (esi the object) its +0x2C child destroyed and cleared
void Scr_DestroyChild2C(X86Context& c) {
    c.ecx = R32(c.esi + 0x2Cu);  // 0030F150 mov ecx, [esi+0x2C]
    if (c.ecx != 0) {  // 0030F155 jz 0x0030F15D
        c.eax = R32(c.ecx);  // 0030F157 mov eax, [ecx]
        Push(c, 0x1u);  // 0030F159 push 0x01
        CallAt(c, R32(c.eax), 0x0030F15D);  // 0030F15B call [eax]
    }
    W32(c.esi + 0x2Cu, 0x0u);  // 0030F15D mov dword ptr [esi+0x2C], 0x00
    return Ret(c);  // 0030F164 ret
}

// Scr_DestroyChild28 (0030F170): (esi the object) its +0x28 child destroyed and cleared
void Scr_DestroyChild28(X86Context& c) {
    c.ecx = R32(c.esi + 0x28u);  // 0030F170 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 0030F175 jz 0x0030F17D
        c.eax = R32(c.ecx);  // 0030F177 mov eax, [ecx]
        Push(c, 0x1u);  // 0030F179 push 0x01
        CallAt(c, R32(c.eax), 0x0030F17D);  // 0030F17B call [eax]
    }
    W32(c.esi + 0x28u, 0x0u);  // 0030F17D mov dword ptr [esi+0x28], 0x00
    return Ret(c);  // 0030F184 ret
}

// Scr_CallB4Unless58 (00313D30): (ret 4) method 0xB4 called when +0x58 is clear
void Scr_CallB4Unless58(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x58u)));  // 00313D30 mov al, byte ptr [ecx+0x58]
    if ((c.eax & 0xFF) == 0) {  // 00313D35 jnz 0x00313D3F
        c.eax = R32(c.ecx);  // 00313D37 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xB4u), 0x00313D3F);  // 00313D39 call [eax+0xB4]
    }
    return Ret(c, 0x4);  // 00313D3F ret 0x04
}

// Scr_CallB0Unless58 (00313D50): (ret 4) method 0xB0 called when +0x58 is clear
void Scr_CallB0Unless58(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x58u)));  // 00313D50 mov al, byte ptr [ecx+0x58]
    if ((c.eax & 0xFF) == 0) {  // 00313D55 jnz 0x00313D5F
        c.eax = R32(c.ecx);  // 00313D57 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xB0u), 0x00313D5F);  // 00313D59 call [eax+0xB0]
    }
    return Ret(c, 0x4);  // 00313D5F ret 0x04
}

// Scr_CallB4If58 (00313D70): (ret 4) method 0xB4 called when +0x58 is set and the argument positive
void Scr_CallB4If58(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x58u)));  // 00313D70 mov al, byte ptr [ecx+0x58]
    if ((c.eax & 0xFF) == 0) goto loc_00313D85;  // 00313D75 jz 0x00313D85
    if (int32_t(R32(c.ecx + 0x34u)) <= int32_t(0x1u)) goto loc_00313D85;  // 00313D7B jle 0x00313D85
    c.eax = R32(c.ecx);  // 00313D7D mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB4u), 0x00313D85);  // 00313D7F call [eax+0xB4]
loc_00313D85:
    return Ret(c, 0x4);  // 00313D85 ret 0x04
}

// Scr_CallB0If58 (00313D90): (ret 4) method 0xB0 called when +0x58 is set and the argument positive
void Scr_CallB0If58(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x58u)));  // 00313D90 mov al, byte ptr [ecx+0x58]
    if ((c.eax & 0xFF) == 0) goto loc_00313DA5;  // 00313D95 jz 0x00313DA5
    if (int32_t(R32(c.ecx + 0x34u)) <= int32_t(0x1u)) goto loc_00313DA5;  // 00313D9B jle 0x00313DA5
    c.eax = R32(c.ecx);  // 00313D9D mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB0u), 0x00313DA5);  // 00313D9F call [eax+0xB0]
loc_00313DA5:
    return Ret(c, 0x4);  // 00313DA5 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030D240) { decomp::FE_MenuBackOrQuit(ctx); }
DECOMP_FUNC(0030D2B0) { decomp::FE_ResumeScriptMenu(ctx); }
DECOMP_FUNC(0030E760) { decomp::Scr_CallHandler44(ctx); }
DECOMP_FUNC(0030E7C0) { decomp::Scr_FreeChildren(ctx); }
DECOMP_FUNC(0030E840) { decomp::Scr_BroadcastToFour(ctx); }
DECOMP_FUNC(0030E8A0) { decomp::Scr_CountLines(ctx); }
DECOMP_FUNC(0030E940) { decomp::Scr_MenuAdvance(ctx); }
DECOMP_FUNC(0030E9A0) { decomp::Scr_SetSlotString(ctx); }
DECOMP_FUNC(0030E9D0) { decomp::Scr_AddString(ctx); }
DECOMP_FUNC(0030F0E0) { decomp::Scr_InitWidget(ctx); }
DECOMP_FUNC(0030F150) { decomp::Scr_DestroyChild2C(ctx); }
DECOMP_FUNC(0030F170) { decomp::Scr_DestroyChild28(ctx); }
DECOMP_FUNC(00313D30) { decomp::Scr_CallB4Unless58(ctx); }
DECOMP_FUNC(00313D50) { decomp::Scr_CallB0Unless58(ctx); }
DECOMP_FUNC(00313D70) { decomp::Scr_CallB4If58(ctx); }
DECOMP_FUNC(00313D90) { decomp::Scr_CallB0If58(ctx); }
