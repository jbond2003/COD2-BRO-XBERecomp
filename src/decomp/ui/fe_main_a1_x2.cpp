// ui/fe_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// ScriptString_InitEmpty (00011270)
// a script string (ecx) made empty (ScriptString_Init with 0)
void ScriptString_InitEmpty(X86Context& c) {
    Push(c, 0x0u);  // 00011270 push 0x00
    CallAt(c, 0x0011D5D0, 0x00011277);  // 00011272 call 0x0011D5D0
    return Ret(c);  // 00011277 ret
}

// UIElement_SetDepth (000112F0)
// an element's depth (+8)
void UIElement_SetDepth(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000112F0 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 000112F6 movss [ecx+0x08], xmm0
    return Ret(c, 0x4);  // 000112FB ret 0x04
}

// UIElement_GetDepth (00011300)
// UIElement_GetDepth: +8 on the x87 stack
void UIElement_GetDepth(X86Context& c) {
    x87_push(c, double(F(c.ecx + 0x8u)));  // 00011300 fld [ecx+0x08]
    return Ret(c);  // 00011303 ret
}

// UIElement_IsFlag4 (00011330)
// UIElement_IsFlag4: bit 2 of +0x10
void UIElement_IsFlag4(X86Context& c) {
    c.eax = 0u;  // 00011330 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00011332 mov al, byte ptr [ecx+0x10]
    c.eax = c.eax >> 2u;  // 00011335 shr eax, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00011338 and al, 0x01
    return Ret(c);  // 0001133A ret
}

// UIElement_SetFlag4 (00011340)
// UIElement_SetFlag4 (ecx the element; on, popped): bit 2 of +0x10 set or cleared
void UIElement_SetFlag4(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00011340 mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00011346 mov al, byte ptr [ecx+0x10]
    if (ua != 0) {  // 00011349 jz 0x00011353
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 0001134B or al, 0x04
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0001134D mov byte ptr [ecx+0x10], al
        return Ret(c, 0x4);  // 00011350 ret 0x04
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFBu);  // 00011353 and al, 0xFB
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00011355 mov byte ptr [ecx+0x10], al
    return Ret(c, 0x4);  // 00011358 ret 0x04
}

// UIElement_SetFlag2 (00011380)
// UIElement_SetFlag2 (on): vtable +0xdc with (2, on)
void UIElement_SetFlag2(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00011380 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 00011384 mov eax, [ecx]
    Push(c, c.edx);  // 00011386 push edx
    Push(c, 0x2u);  // 00011387 push 0x02
    CallAt(c, R32(c.eax + 0xDCu), 0x0001138F);  // 00011389 call [eax+0xDC]
    return Ret(c, 0x4);  // 0001138F ret 0x04
}

// UIElement_IsFlag2 (000113A0)
// UIElement_IsFlag2: vtable +0xd8 with 2
void UIElement_IsFlag2(X86Context& c) {
    c.eax = R32(c.ecx);  // 000113A0 mov eax, [ecx]
    Push(c, 0x2u);  // 000113A2 push 0x02
    CallAt(c, R32(c.eax + 0xD8u), 0x000113AA);  // 000113A4 call [eax+0xD8]
    return Ret(c);  // 000113AA ret
}

// UIElement_Set18 (000113C0)
// a word at +0x18 set (ret 4); eax the value
void UIElement_Set18(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000113C0 mov eax, [esp+0x04]
    W32(c.ecx + 0x18u, c.eax);  // 000113C4 mov [ecx+0x18], eax
    return Ret(c, 0x4);  // 000113C7 ret 0x04
}

// UITextBase_SetScale (000113F0)
// a text's scale (+0x38) set to (x, y, 0); eax the third word (0)
void UITextBase_SetScale(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000113F0 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000113F3 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000113F9 movss [esp], xmm0
    c.eax = R32(c.esp);  // 000113FE mov eax, [esp]
    c.ecx = c.ecx + 0x38u;  // 00011401 add ecx, 0x38
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00011404 movss [esp+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 0001140A xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x4u);  // 0001140D mov edx, [esp+0x04]
    W32(c.ecx, c.eax);  // 00011411 mov [ecx], eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00011413 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 00011419 mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0001141D mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00011420 mov [ecx+0x08], eax
    c.esp = c.esp + 0xCu;  // 00011423 add esp, 0x0C
    return Ret(c, 0x4);  // 00011426 ret 0x04
}

// UITextBase_SetScale_00011430 (00011430)
// a text's scale (+0x38) set to (x, y, 0); eax the third word (0)
void UITextBase_SetScale_00011430(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00011430 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00011433 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00011439 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0001143E movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.esp);  // 00011444 mov eax, [esp]
    c.ecx = c.ecx + 0x38u;  // 00011447 add ecx, 0x38
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0001144A movss [esp+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 00011450 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x4u);  // 00011453 mov edx, [esp+0x04]
    W32(c.ecx, c.eax);  // 00011457 mov [ecx], eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00011459 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0001145F mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00011463 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00011466 mov [ecx+0x08], eax
    c.esp = c.esp + 0xCu;  // 00011469 add esp, 0x0C
    return Ret(c, 0x8);  // 0001146C ret 0x08
}

// UITextBase_AssignString (000114B0)
// UITextBase_SetName / UITextBase_SetText: the script string at off set from a C string (a tail jump)
void UITextBase_AssignString(X86Context& c) {
    c.ecx = c.ecx + 0x54u;  // 000114B0 add ecx, 0x54
    return Jump(c, 0x0011DD20);  // 000114B3 jmp 0x0011DD20
}

// UITextBase_AssignString_00011530 (00011530)
// UITextBase_SetName / UITextBase_SetText: the script string at off set from a C string (a tail jump)
void UITextBase_AssignString_00011530(X86Context& c) {
    c.ecx = c.ecx + 0x1Cu;  // 00011530 add ecx, 0x1C
    return Jump(c, 0x0011DD20);  // 00011533 jmp 0x0011DD20
}

// UITextBase_SetPosition (00011540)
// a text's position (+0x2c) set to (x, y, 0); eax the third word (0)
void UITextBase_SetPosition(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00011540 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00011543 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00011549 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0001154E movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.esp);  // 00011554 mov eax, [esp]
    c.ecx = c.ecx + 0x2Cu;  // 00011557 add ecx, 0x2C
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0001155A movss [esp+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 00011560 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x4u);  // 00011563 mov edx, [esp+0x04]
    W32(c.ecx, c.eax);  // 00011567 mov [ecx], eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00011569 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0001156F mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00011573 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00011576 mov [ecx+0x08], eax
    c.esp = c.esp + 0xCu;  // 00011579 add esp, 0x0C
    return Ret(c, 0x8);  // 0001157C ret 0x08
}

// SetFloatField (00011580)
// a float at off set from the argument (movss through xmm0; ret 4)
void SetFloatField(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00011580 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 00011586 movss [ecx+0x2C], xmm0
    return Ret(c, 0x4);  // 0001158B ret 0x04
}

// UITextBase_SetAlpha (000115A0)
// UITextBase_SetAlpha (alpha): alpha * 255 (x87, the game's precision) truncated by _ftol into the byte +0x53
void UITextBase_SetAlpha(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 000115A0 fld [esp+0x04]
    Push(c, c.esi);  // 000115A4 push esi
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000115A5 fmul [0x0083EB8C]
    c.esi = c.ecx;  // 000115AB mov esi, ecx
    CallAt(c, 0x001F0BF4, 0x000115B2);  // 000115AD call 0x001F0BF4
    W8(c.esi + 0x53u, uint8_t((c.eax & 0xFF)));  // 000115B2 mov byte ptr [esi+0x53], al
    c.esi = Pop(c);  // 000115B5 pop esi
    return Ret(c, 0x4);  // 000115B6 ret 0x04
}

// SetWordField (000115C0)
// a word set at off (ret 4); eax the value
void SetWordField(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000115C0 mov eax, [esp+0x04]
    W32(c.ecx + 0x58u, c.eax);  // 000115C4 mov [ecx+0x58], eax
    return Ret(c, 0x4);  // 000115C7 ret 0x04
}

// UITextBase_CopyString (000115D0)
// a copy of a text's name (+0x54) or text (+0x1c) into out; returns out
void UITextBase_CopyString(X86Context& c) {
    Push(c, c.esi);  // 000115D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000115D1 mov esi, [esp+0x08]
    c.ecx = c.ecx + 0x54u;  // 000115D5 add ecx, 0x54
    Push(c, c.ecx);  // 000115D8 push ecx
    c.ecx = c.esi;  // 000115D9 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x000115E0);  // 000115DB call 0x0011D5E0
    c.eax = c.esi;  // 000115E0 mov eax, esi
    c.esi = Pop(c);  // 000115E2 pop esi
    return Ret(c, 0x4);  // 000115E3 ret 0x04
}

// UITextBase_CopyString_000115F0 (000115F0)
// a copy of a text's name (+0x54) or text (+0x1c) into out; returns out
void UITextBase_CopyString_000115F0(X86Context& c) {
    Push(c, c.esi);  // 000115F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000115F1 mov esi, [esp+0x08]
    c.ecx = c.ecx + 0x1Cu;  // 000115F5 add ecx, 0x1C
    Push(c, c.ecx);  // 000115F8 push ecx
    c.ecx = c.esi;  // 000115F9 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00011600);  // 000115FB call 0x0011D5E0
    c.eax = c.esi;  // 00011600 mov eax, esi
    c.esi = Pop(c);  // 00011602 pop esi
    return Ret(c, 0x4);  // 00011603 ret 0x04
}

// GetFloatField (00011610)
// a float field on the x87 stack
void GetFloatField(X86Context& c) {
    x87_push(c, double(F(c.ecx + 0x38u)));  // 00011610 fld [ecx+0x38]
    return Ret(c);  // 00011613 ret
}

// GetWordField (00011640)
// a word field in eax
void GetWordField(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 00011640 mov eax, [ecx+0x18]
    return Ret(c);  // 00011643 ret
}

// UITextBase_GetColor (00011650)
// UITextBase_GetColor (out): the word +0x50 into out (ecx ends the color)
void UITextBase_GetColor(X86Context& c) {
    c.ecx = R32(c.ecx + 0x50u);  // 00011650 mov ecx, [ecx+0x50]
    c.eax = R32(c.esp + 0x4u);  // 00011653 mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 00011657 mov [eax], ecx
    return Ret(c, 0x4);  // 00011659 ret 0x04
}

// GetFloatField_00011690 (00011690)
// a float field on the x87 stack
void GetFloatField_00011690(X86Context& c) {
    x87_push(c, double(F(c.ecx + 0x2Cu)));  // 00011690 fld [ecx+0x2C]
    return Ret(c);  // 00011693 ret
}

// UITextBase_HasFlags (000116A0)
// UITextBase_HasFlags (bits): the sign-extended flag byte +0x5c tested against bits; al 1 when any is set
void UITextBase_HasFlags(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x5Cu)))));  // 000116A0 movsx eax, byte ptr [ecx+0x5C]
    SetLow8(c.eax, ((R32(c.esp + 0x4u) & c.eax) != 0) ? 1u : 0u);  // 000116A8 setnz al
    return Ret(c, 0x4);  // 000116AB ret 0x04
}

// Flags_Set (000116B0)
// Flags_Set (ecx the object; bits, on; popped): the bits of +0x5c set or cleared
void Flags_Set(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 000116B0 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) != 0) {  // 000116B6 jz 0x000116C7
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 000116B8 mov dl, byte ptr [ecx+0x5C]
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 000116BB mov al, byte ptr [esp+0x04]
        SetLow8(c.edx, (c.edx & 0xFF) | (c.eax & 0xFF));  // 000116BF or dl, al
        W8(c.ecx + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 000116C1 mov byte ptr [ecx+0x5C], dl
        return Ret(c, 0x8);  // 000116C4 ret 0x08
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4u)));  // 000116C7 mov dl, byte ptr [esp+0x04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5Cu)));  // 000116CB mov al, byte ptr [ecx+0x5C]
    SetLow8(c.edx, ~(c.edx & 0xFF));  // 000116CE not dl
    SetLow8(c.eax, (c.eax & 0xFF) & (c.edx & 0xFF));  // 000116D0 and al, dl
    W8(c.ecx + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 000116D2 mov byte ptr [ecx+0x5C], al
    return Ret(c, 0x8);  // 000116D5 ret 0x08
}

// UITextBase_DeletingDtor (00011700)
// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
void UITextBase_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00011700 push esi
    c.esi = c.ecx;  // 00011701 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 00011703 mov eax, [esi+0x14]
    ua = c.eax;
    W32(c.esi, 0x8298B8u);  // 00011708 mov dword ptr [esi], 0x8298B8
    if (ua != 0) {  // 0001170E jz 0x00011720
        Push(c, c.eax);  // 00011710 push eax
        CallAt(c, 0x000428D0, 0x00011716);  // 00011711 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011716 add esp, 0x04
        W32(c.esi + 0x14u, 0x0u);  // 00011719 mov dword ptr [esi+0x14], 0x00
    }
    c.ecx = c.esi + 0x54u;  // 00011720 lea ecx, [esi+0x54]
    CallAt(c, 0x0011D640, 0x00011728);  // 00011723 call 0x0011D640
    c.ecx = c.esi + 0x1Cu;  // 00011728 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011D640, 0x00011730);  // 0001172B call 0x0011D640
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x829244u);  // 00011735 mov dword ptr [esi], 0x829244
    if ((ua & ub) != 0) {  // 0001173B jz 0x00011746
        Push(c, c.esi);  // 0001173D push esi
        CallAt(c, 0x000428D0, 0x00011743);  // 0001173E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011743 add esp, 0x04
    }
    c.eax = c.esi;  // 00011746 mov eax, esi
    c.esi = Pop(c);  // 00011748 pop esi
    return Ret(c, 0x4);  // 00011749 ret 0x04
}

// Handle_Clear (00011750)
// a pair of words (a handle) cleared; eax the object
void Handle_Clear(X86Context& c) {
    c.eax = c.ecx;  // 00011750 mov eax, ecx
    W16(c.eax, uint16_t(0x0u));  // 00011752 mov word ptr [eax], 0x00
    W16(c.eax + 0x2u, uint16_t(0x0u));  // 00011757 mov word ptr [eax+0x02], 0x00
    return Ret(c);  // 0001175D ret
}

// GetWordField_00011760 (00011760)
// a word field in eax
void GetWordField_00011760(X86Context& c) {
    c.eax = R32(c.ecx + 0x78u);  // 00011760 mov eax, [ecx+0x78]
    return Ret(c);  // 00011763 ret
}

// UIText_SetAlign (000117E0)
// a text's horizontal (mask 0x30: bits 0x10, 0x20) or vertical (mask 0xc0: bits 0x40, 0x80) alignment: the mask's
// flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when it is one of the two, then the
// lines laid out (UITextBase's, then the layout); eax the layout's
void UIText_SetAlign(X86Context& c) {
    Push(c, c.esi);  // 000117E0 push esi
    c.esi = c.ecx;  // 000117E1 mov esi, ecx
    c.eax = R32(c.esi);  // 000117E3 mov eax, [esi]
    Push(c, 0x0u);  // 000117E5 push 0x00
    Push(c, 0xC0u);  // 000117E7 push 0xC0
    CallAt(c, R32(c.eax + 0xDCu), 0x000117F2);  // 000117EC call [eax+0xDC]
    c.eax = R32(c.esp + 0x8u);  // 000117F2 mov eax, [esp+0x08]
    if (c.eax != 0x40u) {  // 000117F9 jz 0x00011802
        if (c.eax != 0x80u) goto loc_0001180F;  // 00011800 jnz 0x0001180F
    }
    c.edx = R32(c.esi);  // 00011802 mov edx, [esi]
    Push(c, 0x1u);  // 00011804 push 0x01
    Push(c, c.eax);  // 00011806 push eax
    c.ecx = c.esi;  // 00011807 mov ecx, esi
    CallAt(c, R32(c.edx + 0xDCu), 0x0001180F);  // 00011809 call [edx+0xDC]
loc_0001180F:
    CallAt(c, 0x003202E0, 0x00011814);  // 0001180F call 0x003202E0
    c.esi = Pop(c);  // 00011814 pop esi
    return Ret(c, 0x4);  // 00011815 ret 0x04
}

// UIText_SetScale (00011820)
// a text's scale (+0x38) set to (x, y, 0), then its lines laid out; eax the layout's
void UIText_SetScale(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00011820 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00011823 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00011829 movss [esp], xmm0
    c.edx = R32(c.esp);  // 0001182E mov edx, [esp]
    c.eax = c.ecx + 0x38u;  // 00011831 lea eax, [ecx+0x38]
    W32(c.eax, c.edx);  // 00011834 mov [eax], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00011836 movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 0001183C mov edx, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 00011840 xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.edx);  // 00011843 mov [eax+0x04], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00011846 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0001184C mov edx, [esp+0x08]
    Push(c, c.esi);  // 00011850 push esi
    c.esi = c.ecx;  // 00011851 mov esi, ecx
    W32(c.eax + 0x8u, c.edx);  // 00011853 mov [eax+0x08], edx
    CallAt(c, 0x003202E0, 0x0001185B);  // 00011856 call 0x003202E0
    c.esi = Pop(c);  // 0001185B pop esi
    c.esp = c.esp + 0xCu;  // 0001185C add esp, 0x0C
    return Ret(c, 0x4);  // 0001185F ret 0x04
}

// UIText_SetScale_00011870 (00011870)
// a text's scale (+0x38) set to (x, y, 0), then its lines laid out; eax the layout's
void UIText_SetScale_00011870(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00011870 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00011873 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00011879 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0001187E movss xmm0, dword ptr [esp+0x14]
    c.edx = R32(c.esp);  // 00011884 mov edx, [esp]
    c.eax = c.ecx + 0x38u;  // 00011887 lea eax, [ecx+0x38]
    W32(c.eax, c.edx);  // 0001188A mov [eax], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0001188C movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 00011892 mov edx, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 00011896 xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.edx);  // 00011899 mov [eax+0x04], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0001189C movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 000118A2 mov edx, [esp+0x08]
    Push(c, c.esi);  // 000118A6 push esi
    c.esi = c.ecx;  // 000118A7 mov esi, ecx
    W32(c.eax + 0x8u, c.edx);  // 000118A9 mov [eax+0x08], edx
    CallAt(c, 0x003202E0, 0x000118B1);  // 000118AC call 0x003202E0
    c.esi = Pop(c);  // 000118B1 pop esi
    c.esp = c.esp + 0xCu;  // 000118B2 add esp, 0x0C
    return Ret(c, 0x8);  // 000118B5 ret 0x08
}

// SetFloatField_000118C0 (000118C0)
// a float at off set from the argument (movss through xmm0; ret 4)
void SetFloatField_000118C0(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000118C0 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x64u, c.xmm[0].u[0]);  // 000118C6 movss [ecx+0x64], xmm0
    return Ret(c, 0x4);  // 000118CB ret 0x04
}

// Loader_Load (00025CF0)
// Loader_Load (ecx the loader; name, popped): the loader's source (+4) loads the name (its vtable +8); when there is
// no source or it fails, the name goes to 0x28e610 with the zone list 0x95f630 (the name argument's low byte cleared
// first, as the game does)
void Loader_Load(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025CF0 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 00025CF5 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00025CF6 mov ebx, [esp+0x08]
    if (ua != 0) {  // 00025CFA jz 0x00025D08
        c.ecx = c.eax;  // 00025CFC mov ecx, eax
        c.eax = R32(c.ecx);  // 00025CFE mov eax, [ecx]
        Push(c, c.ebx);  // 00025D00 push ebx
        CallAt(c, R32(c.eax + 0x8u), 0x00025D04);  // 00025D01 call [eax+0x08]
        if (c.eax != 0) goto loc_00025D1E;  // 00025D06 jnz 0x00025D1E
    }
    c.edx = R32(0x95F630u);  // 00025D08 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025D0E mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025D13 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025D17 push ecx
    Push(c, c.edx);  // 00025D18 push edx
    CallAt(c, 0x0028E610, 0x00025D1E);  // 00025D19 call 0x0028E610
loc_00025D1E:
    c.ebx = Pop(c);  // 00025D1E pop ebx
    return Ret(c, 0x4);  // 00025D1F ret 0x04
}

// UI_SetItemFlag8 (00296A60): bit 3 of the item's (+0x8D20) +0x20C set or cleared by cl (in: EAX, ECX)
void UI_SetItemFlag8(X86Context& c) {
    c.eax = R32(c.eax + 0x8D20u);  // 00296A60 mov eax, [eax+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 00296A66 add eax, 0x20C
    if ((c.ecx & 0xFF) != 0) {  // 00296A6D jz 0x00296A73
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x8u));  // 00296A6F or byte ptr [eax], 0x08
        return Ret(c);  // 00296A72 ret
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) & 0xF7u));  // 00296A73 and byte ptr [eax], 0xF7
    return Ret(c);  // 00296A76 ret
}

// Profile_ScrCall (002FEF80)
// Profile_ScrCall (value in eax): 0x32ced0 with the profile (0x95f8f0) in esi
void Profile_ScrCall(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FEF80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 002FEF84 push esi
    c.esi = R32(0x95F8F0u);  // 002FEF85 mov esi, [0x0095F8F0]
    CallAt(c, 0x0032CED0, 0x002FEF90);  // 002FEF8B call 0x0032CED0
    c.esi = Pop(c);  // 002FEF90 pop esi
    return Ret(c);  // 002FEF91 ret
}

// FE_SaveSlotsUpdateText (00312690)
// FE_SaveSlotsUpdateText (esi the save slots menu): with no device (+0x36) all four slot items show the "no device"
// text 0x82ada0 (their +0x30 method); else each slot item (+4: four items) shows "empty" (0x82ad90) when its slot is
// free (the slot's flag +0x6c, 12 bytes apart) or its name (+0x64, by its +0x34 method); the help text (+0x40, its
// +0x6c method) is 0x82c37c in mode +0x4c or on a free slot under the selection (+0x22), else 0x82b10c
void FE_SaveSlotsUpdateText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x36u)));  // 00312690 mov al, byte ptr [esi+0x36]
    if ((c.eax & 0xFF) == 0) goto loc_003126BA;  // 00312695 jz 0x003126BA
    Push(c, c.edi);  // 00312697 push edi
    c.edi = 0u;  // 00312698 xor edi, edi
    // 0031269A lea ebx, [ebx] (filler)
loc_003126A0:
    c.eax = R32(c.esi + 0x4u);  // 003126A0 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 003126A3 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 003126A6 mov edx, [ecx]
    Push(c, 0x82ADA0u);  // 003126A8 push 0x82ADA0
    CallAt(c, R32(c.edx + 0x30u), 0x003126B0);  // 003126AD call [edx+0x30]
    c.edi = c.edi + 0x4u;  // 003126B0 add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x10u)) goto loc_003126A0;  // 003126B6 jl 0x003126A0
    c.edi = Pop(c);  // 003126B8 pop edi
    return Ret(c);  // 003126B9 ret
loc_003126BA:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x6Cu)));  // 003126BA mov al, byte ptr [esi+0x6C]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esi + 0x4u);  // 003126BF mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 003126C2 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 003126C4 mov edx, [ecx]
    if (ua != 0) {  // 003126C6 jz 0x003126D2
        Push(c, 0x82AD90u);  // 003126C8 push 0x82AD90
        CallAt(c, R32(c.edx + 0x30u), 0x003126D0);  // 003126CD call [edx+0x30]
        goto loc_003126D9;  // 003126D0 jmp 0x003126D9
    }
    c.eax = R32(c.esi + 0x64u);  // 003126D2 mov eax, [esi+0x64]
    Push(c, c.eax);  // 003126D5 push eax
    CallAt(c, R32(c.edx + 0x34u), 0x003126D9);  // 003126D6 call [edx+0x34]
loc_003126D9:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x78u)));  // 003126D9 mov al, byte ptr [esi+0x78]
    if ((c.eax & 0xFF) != 0) {  // 003126DE jz 0x003126F2
        c.ecx = R32(c.esi + 0x4u);  // 003126E0 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x4u);  // 003126E3 mov ecx, [ecx+0x04]
        c.edx = R32(c.ecx);  // 003126E6 mov edx, [ecx]
        Push(c, 0x82AD90u);  // 003126E8 push 0x82AD90
        CallAt(c, R32(c.edx + 0x30u), 0x003126F0);  // 003126ED call [edx+0x30]
        goto loc_00312701;  // 003126F0 jmp 0x00312701
    }
    c.eax = R32(c.esi + 0x4u);  // 003126F2 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 003126F5 mov ecx, [eax+0x04]
    c.eax = R32(c.esi + 0x70u);  // 003126F8 mov eax, [esi+0x70]
    c.edx = R32(c.ecx);  // 003126FB mov edx, [ecx]
    Push(c, c.eax);  // 003126FD push eax
    CallAt(c, R32(c.edx + 0x34u), 0x00312701);  // 003126FE call [edx+0x34]
loc_00312701:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x84u)));  // 00312701 mov al, byte ptr [esi+0x84]
    if ((c.eax & 0xFF) != 0) {  // 00312709 jz 0x0031271D
        c.ecx = R32(c.esi + 0x4u);  // 0031270B mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0031270E mov ecx, [ecx+0x08]
        c.edx = R32(c.ecx);  // 00312711 mov edx, [ecx]
        Push(c, 0x82AD90u);  // 00312713 push 0x82AD90
        CallAt(c, R32(c.edx + 0x30u), 0x0031271B);  // 00312718 call [edx+0x30]
        goto loc_0031272C;  // 0031271B jmp 0x0031272C
    }
    c.eax = R32(c.esi + 0x4u);  // 0031271D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00312720 mov ecx, [eax+0x08]
    c.eax = R32(c.esi + 0x7Cu);  // 00312723 mov eax, [esi+0x7C]
    c.edx = R32(c.ecx);  // 00312726 mov edx, [ecx]
    Push(c, c.eax);  // 00312728 push eax
    CallAt(c, R32(c.edx + 0x34u), 0x0031272C);  // 00312729 call [edx+0x34]
loc_0031272C:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x90u)));  // 0031272C mov al, byte ptr [esi+0x90]
    if ((c.eax & 0xFF) != 0) {  // 00312734 jz 0x00312748
        c.ecx = R32(c.esi + 0x4u);  // 00312736 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0xCu);  // 00312739 mov ecx, [ecx+0x0C]
        c.edx = R32(c.ecx);  // 0031273C mov edx, [ecx]
        Push(c, 0x82AD90u);  // 0031273E push 0x82AD90
        CallAt(c, R32(c.edx + 0x30u), 0x00312746);  // 00312743 call [edx+0x30]
        goto loc_0031275A;  // 00312746 jmp 0x0031275A
    }
    c.eax = R32(c.esi + 0x4u);  // 00312748 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0031274B mov ecx, [eax+0x0C]
    c.eax = R32(c.esi + 0x88u);  // 0031274E mov eax, [esi+0x88]
    c.edx = R32(c.ecx);  // 00312754 mov edx, [ecx]
    Push(c, c.eax);  // 00312756 push eax
    CallAt(c, R32(c.edx + 0x34u), 0x0031275A);  // 00312757 call [edx+0x34]
loc_0031275A:
    c.eax = R32(c.esi + 0x4Cu);  // 0031275A mov eax, [esi+0x4C]
    if (c.eax == 0) goto loc_0031276F;  // 0031275F jz 0x0031276F
    c.ecx = R32(c.esi + 0x40u);  // 00312761 mov ecx, [esi+0x40]
loc_00312764:
    c.edx = R32(c.ecx);  // 00312764 mov edx, [ecx]
    Push(c, 0x82C37Cu);  // 00312766 push 0x82C37C
    CallAt(c, R32(c.edx + 0x6Cu), 0x0031276E);  // 0031276B call [edx+0x6C]
    return Ret(c);  // 0031276E ret
loc_0031276F:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031276F movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 0x9u;  // 00312773 add eax, 0x09
    c.eax = c.eax + c.eax * 2;  // 00312776 lea eax, [eax+eax*2]
    ua = uint32_t(R8(c.esi + c.eax * 4)); ub = 0x1u;
    c.ecx = R32(c.esi + 0x40u);  // 0031277D mov ecx, [esi+0x40]
    if (ua == ub) goto loc_00312764;  // 00312780 jz 0x00312764
    c.eax = R32(c.ecx);  // 00312782 mov eax, [ecx]
    Push(c, 0x82B10Cu);  // 00312784 push 0x82B10C
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031278C);  // 00312789 call [eax+0x6C]
    return Ret(c);  // 0031278C ret
}

// UIMenu_Init (00315210)
// UIMenu_Init: a menu (vtable 0x0082a628) with room for count items (a cleared table of pointers), its owner, size,
// a word (+0x28) and flags (less 0x200); no selection (+0x22 and +0x24 -1), +0x14 0x1c, +0x31 on; +0x33 the owner's
// +0x24 method's answer (0 without an owner)
void UIMenu_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00315210 push ebx
    Push(c, c.ebp);  // 00315211 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00315212 mov ebp, [esp+0x1C]
    c.eax = c.edi * 4;  // 00315216 lea eax, [edi*4]
    W32(c.esi, 0x82A628u);  // 0031521D mov dword ptr [esi], 0x82A628
    c.ebx = 0u;  // 00315223 xor ebx, ebx
    Push(c, c.eax);  // 00315225 push eax
    W32(c.esi + 0x2Cu, c.ebx);  // 00315226 mov [esi+0x2C], ebx
    CallAt(c, 0x00042C30, 0x0031522E);  // 00315229 call 0x00042C30
    W32(c.esi + 0x4u, c.eax);  // 0031522E mov [esi+0x04], eax
    c.esp = c.esp + 0x4u;  // 00315231 add esp, 0x04
    c.eax = 0u;  // 00315234 xor eax, eax
    if (int32_t(c.edi) <= int32_t(c.ebx)) goto loc_0031524B;  // 00315238 jle 0x0031524B
    // 0031523A lea ebx, [ebx] (filler)
loc_00315240:
    c.ecx = R32(c.esi + 0x4u);  // 00315240 mov ecx, [esi+0x04]
    W32(c.ecx + c.eax * 4, c.ebx);  // 00315243 mov [ecx+eax*4], ebx
    c.eax = c.eax + 1u;  // 00315246 inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00315240;  // 00315249 jl 0x00315240
loc_0031524B:
    c.edx = R32(c.esp + 0x10u);  // 0031524B mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0031524F mov ecx, [esp+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 00315253 mov [esi+0x0C], edx
    c.edx = R32(c.esp + 0x14u);  // 00315256 mov edx, [esp+0x14]
    c.eax = c.eax | 0xFFFFFFFFu;  // 0031525A or eax, 0xFFFFFFFF
    c.ebp = c.ebp & 0xFFFFFDFFu;  // 0031525D and ebp, 0xFFFFFDFF
    ua = c.ecx; ub = c.ebx;
    W32(c.esi + 0x10u, c.edx);  // 00315265 mov [esi+0x10], edx
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x18u)));  // 00315268 mov dx, word ptr [esp+0x18]
    W16(c.esi + 0x20u, uint16_t((c.ebx & 0xFFFF)));  // 0031526D mov word ptr [esi+0x20], bx
    W16(c.esi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 00315271 mov word ptr [esi+0x22], ax
    W32(c.esi + 0x8u, c.ecx);  // 00315275 mov [esi+0x08], ecx
    W16(c.esi + 0x2Au, uint16_t((c.ebp & 0xFFFF)));  // 00315278 mov word ptr [esi+0x2A], bp
    W16(c.esi + 0x26u, uint16_t((c.edi & 0xFFFF)));  // 0031527C mov word ptr [esi+0x26], di
    W32(c.esi + 0x14u, 0x1Cu);  // 00315280 mov dword ptr [esi+0x14], 0x1C
    W32(c.esi + 0x18u, c.ebx);  // 00315287 mov [esi+0x18], ebx
    W16(c.esi + 0x28u, uint16_t((c.edx & 0xFFFF)));  // 0031528A mov word ptr [esi+0x28], dx
    W16(c.esi + 0x24u, uint16_t((c.eax & 0xFFFF)));  // 0031528E mov word ptr [esi+0x24], ax
    W8(c.esi + 0x31u, uint8_t(0x1u));  // 00315292 mov byte ptr [esi+0x31], 0x01
    W8(c.esi + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00315296 mov byte ptr [esi+0x30], bl
    if (ua != ub) {  // 00315299 jz 0x003152AA
        c.eax = R32(c.ecx);  // 0031529B mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x24u), 0x003152A0);  // 0031529D call [eax+0x24]
        c.ebp = Pop(c);  // 003152A0 pop ebp
        W8(c.esi + 0x33u, uint8_t((c.eax & 0xFF)));  // 003152A1 mov byte ptr [esi+0x33], al
        c.eax = c.esi;  // 003152A4 mov eax, esi
        c.ebx = Pop(c);  // 003152A6 pop ebx
        return Ret(c, 0x14);  // 003152A7 ret 0x14
    }
    c.ebp = Pop(c);  // 003152AA pop ebp
    W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 003152AB mov byte ptr [esi+0x33], bl
    c.eax = c.esi;  // 003152AE mov eax, esi
    c.ebx = Pop(c);  // 003152B0 pop ebx
    return Ret(c, 0x14);  // 003152B1 ret 0x14
}

// UITextLine_SetColor (003159A0)
// UITextLine_SetColor (color): +0x50 set, bit 3 of the flags (+0x5c) cleared and bit 0 set (ret 4)
void UITextLine_SetColor(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003159A0 mov eax, [esp+0x04]
    W32(c.ecx + 0x50u, c.eax);  // 003159A4 mov [ecx+0x50], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 003159A7 mov dl, byte ptr [ecx+0x5C]
    SetLow8(c.edx, (c.edx & 0xFF) & 0xF7u);  // 003159AA and dl, 0xF7
    SetLow8(c.edx, (c.edx & 0xFF) | 0x1u);  // 003159AD or dl, 0x01
    W8(c.ecx + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 003159B0 mov byte ptr [ecx+0x5C], dl
    return Ret(c, 0x4);  // 003159B3 ret 0x04
}

// UIText_Init (00315B10)
// UIText_Init: a text element set up in place (vtable 0x8298B8): its strings (+0x1c the text from text, +0x54 empty),
// its id (+0x18), position (+0x2c, +0x30), scales (+0x38.. from scale, the others 0x922EB8), font flags (+0x50),
// its style (+0x5c: the two flag bytes and 4, 1 more with +0x53), alpha 1, layer 4; a fade (+0x24 vtable, the time
// clamped to 0..0x83EB9C plus seconds * 1000, by 0x83EC68) unless the style is 8 (then +8 the raw time)
void UIText_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00315B10 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EB20u));  // 00315B13 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 00315B1B push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x34u)));  // 00315B1C mov bl, byte ptr [esp+0x34]
    Push(c, c.ebp);  // 00315B20 push ebp
    Push(c, c.edi);  // 00315B21 push edi
    c.edi = c.esi + 0x1Cu;  // 00315B22 lea edi, [esi+0x1C]
    Push(c, 0x0u);  // 00315B25 push 0x00
    c.ecx = c.edi;  // 00315B27 mov ecx, edi
    W8(c.esi + 0x10u, uint8_t(0x4u));  // 00315B29 mov byte ptr [esi+0x10], 0x04
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00315B2D movss [esi+0x04], xmm0
    W32(c.esi, 0x8298B8u);  // 00315B32 mov dword ptr [esi], 0x8298B8
    CallAt(c, 0x0011D5D0, 0x00315B3D);  // 00315B38 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 00315B3D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00315B45 movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 00315B4A movss [esi+0x24], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 00315B4F movss [esi+0x28], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 00315B54 movss [esi+0x2C], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 00315B59 movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00315B5E movss [esi+0x34], xmm0
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00315B63 movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 00315B68 movss [esi+0x3C], xmm0
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 00315B6D movss [esi+0x40], xmm0
    c.ebp = c.esi + 0x54u;  // 00315B72 lea ebp, [esi+0x54]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00315B75 movss [esi+0x44], xmm0
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 00315B7A movss [esi+0x48], xmm0
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 00315B7F movss [esi+0x4C], xmm0
    Push(c, 0x0u);  // 00315B84 push 0x00
    c.ecx = c.ebp;  // 00315B86 mov ecx, ebp
    W32(c.esi + 0x50u, 0x0u);  // 00315B88 mov dword ptr [esi+0x50], 0x00
    CallAt(c, 0x0011D5D0, 0x00315B94);  // 00315B8F call 0x0011D5D0
    c.ecx = R32(c.esp + 0x20u);  // 00315B94 mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00315B98 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 00315B9C push ecx
    c.ecx = c.edi;  // 00315B9D mov ecx, edi
    W32(c.esi + 0x18u, c.eax);  // 00315B9F mov [esi+0x18], eax
    CallAt(c, 0x0011DD20, 0x00315BA7);  // 00315BA2 call 0x0011DD20
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00315BA7 movss xmm0, dword ptr [esp+0x24]
    c.xmm[1] = X86Xmm{};  // 00315BAD xorps xmm1, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00315BB0 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00315BB6 movss xmm0, dword ptr [esp+0x28]
    c.edx = R32(c.esp + 0xCu);  // 00315BBC mov edx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00315BC0 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 00315BC6 mov eax, [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x2Cu)));  // 00315BCA cvtsi2ss xmm0, [esp+0x2C]
    W32(c.esi + 0x2Cu, c.edx);  // 00315BD0 mov [esi+0x2C], edx
    W32(c.esi + 0x30u, c.eax);  // 00315BD3 mov [esi+0x30], eax
    c.eax = R32(c.esp + 0x30u);  // 00315BD6 mov eax, [esp+0x30]
    ua = c.eax; ub = 0x8u;
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00315BDD movss [esp+0x14], xmm1
    c.ecx = R32(c.esp + 0x14u);  // 00315BE3 mov ecx, [esp+0x14]
    W32(c.esi + 0x34u, c.ecx);  // 00315BE7 mov [esi+0x34], ecx
    if (ua == ub) goto loc_00315C29;  // 00315BEA jz 0x00315C29
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 00315BEF jnbe 0x00315BFE
        LoadSS(c, 1, R32(0x83EB9Cu));  // 00315BF1 movss xmm1, dword ptr [0x0083EB9C]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00315C01;  // 00315BFC jbe 0x00315C01
    }
    c.xmm[0] = c.xmm[1];  // 00315BFE movaps xmm0, xmm1
loc_00315C01:
    c.edx = R32(c.esi);  // 00315C01 mov edx, [esi]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00315C03 imul eax, eax, 0x3E8
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00315C09 cvtsi2ss xmm1, eax
    Push(c, c.ecx);  // 00315C0D push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00315C0E addss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EC68u));  // 00315C12 mulss xmm1, [0x0083EC68]
    c.ecx = c.esi;  // 00315C1A mov ecx, esi
    W32(c.esp, c.xmm[1].u[0]);  // 00315C1C movss [esp], xmm1
    CallAt(c, R32(c.edx + 0x24u), 0x00315C24);  // 00315C21 call [edx+0x24]
    c.xmm[1] = X86Xmm{};  // 00315C24 xorps xmm1, xmm1
    goto loc_00315C2E;  // 00315C27 jmp 0x00315C2E
loc_00315C29:
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00315C29 movss [esi+0x08], xmm0
loc_00315C2E:
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00315C2E movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00315C34 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 00315C3A mov eax, [esp+0x0C]
    W32(c.esi + 0x38u, c.eax);  // 00315C3E mov [esi+0x38], eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00315C41 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00315C47 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00315C4B movss [esp+0x14], xmm1
    c.edx = R32(c.esp + 0x14u);  // 00315C51 mov edx, [esp+0x14]
    W32(c.esi + 0x3Cu, c.ecx);  // 00315C55 mov [esi+0x3C], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00315C58 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 00315C5E mov eax, [esp+0x0C]
    W32(c.esi + 0x44u, c.eax);  // 00315C62 mov [esi+0x44], eax
    c.eax = R32(c.esp + 0x40u);  // 00315C65 mov eax, [esp+0x40]
    W32(c.esi + 0x40u, c.edx);  // 00315C69 mov [esi+0x40], edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00315C6C movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00315C72 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00315C76 movss [esp+0x14], xmm1
    c.edx = R32(c.esp + 0x14u);  // 00315C7C mov edx, [esp+0x14]
    W32(c.esi + 0x48u, c.ecx);  // 00315C80 mov [esi+0x48], ecx
    W32(c.esi + 0x58u, 0xFFFFFFFFu);  // 00315C83 mov dword ptr [esi+0x58], 0xFFFFFFFF
    W32(c.esi + 0x4Cu, c.edx);  // 00315C8A mov [esi+0x4C], edx
    Push(c, 0x82DFEBu);  // 00315C8D push 0x82DFEB
    c.ecx = c.ebp;  // 00315C92 mov ecx, ebp
    W32(c.esi + 0x50u, c.eax);  // 00315C94 mov [esi+0x50], eax
    CallAt(c, 0x0011DD20, 0x00315C9C);  // 00315C97 call 0x0011DD20
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 00315C9C mov al, byte ptr [esp+0x38]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x53u)));  // 00315CA0 mov cl, byte ptr [esi+0x53]
    SetLow8(c.ebx, (c.ebx & 0xFF) | (c.eax & 0xFF));  // 00315CA3 or bl, al
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00315CA5 mov al, bl
    c.edi = Pop(c);  // 00315CA7 pop edi
    SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 00315CA8 or al, 0x04
    ua = (c.ecx & 0xFF);
    c.ebp = Pop(c);  // 00315CAC pop ebp
    W32(c.esi + 0x14u, 0x0u);  // 00315CAD mov dword ptr [esi+0x14], 0x00
    W8(c.esi + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 00315CB4 mov byte ptr [esi+0x5C], al
    c.ebx = Pop(c);  // 00315CB7 pop ebx
    if (ua != 0) {  // 00315CB8 jz 0x00315CBF
        SetLow8(c.eax, (c.eax & 0xFF) | 0x1u);  // 00315CBA or al, 0x01
        W8(c.esi + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 00315CBC mov byte ptr [esi+0x5C], al
    }
    c.eax = c.esi;  // 00315CBF mov eax, esi
    c.esp = c.esp + 0xCu;  // 00315CC1 add esp, 0x0C
    return Ret(c, 0x28);  // 00315CC4 ret 0x28
}

// UIElement_UpdateFade (00315E70)
// an element's fade (the element in ecx, dt on the stack), when it is shown (vtable +0x30): fading in (flag 0x10 of
// +0x10) its fade (+4) goes up by dt / its time (+0xc), at 1 (0x83eb20) held there and the fade flags (0x30) cleared;
// fading out (0x20) it goes down, at 0 held there and flags 0x34 cleared. eax the show test's with its low byte the
// flags as left
void UIElement_UpdateFade(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 00315E70 push esi
    c.esi = c.ecx;  // 00315E71 mov esi, ecx
    c.eax = R32(c.esi);  // 00315E73 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x30u), 0x00315E78);  // 00315E75 call [eax+0x30]
    if ((c.eax & 0xFF) == 0) goto loc_00315EEF;  // 00315E7A jz 0x00315EEF
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 00315E7C mov al, byte ptr [esi+0x10]
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00315E7F movsx ecx, al
    c.edx = c.ecx;  // 00315E82 mov edx, ecx
    c.edx = c.edx >> 4u;  // 00315E84 shr edx, 0x04
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00315E8A jz 0x00315EBC
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 00315E8C movss xmm0, dword ptr [esp+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0xCu);  // 00315E92 divss xmm0, [esi+0x0C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 00315E97 addss xmm0, [esi+0x04]
        LoadSS(c, 1, R32(0x83EB20u));  // 00315E9C movss xmm1, dword ptr [0x0083EB20]
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00315EA7 movss [esi+0x04], xmm0
        if (!(fa >= fb)) goto loc_00315EEF;  // 00315EAC jb 0x00315EEF
        SetLow8(c.eax, (c.eax & 0xFF) & 0xCFu);  // 00315EAE and al, 0xCF
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 00315EB0 movss [esi+0x04], xmm1
        W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315EB5 mov byte ptr [esi+0x10], al
        c.esi = Pop(c);  // 00315EB8 pop esi
        return Ret(c, 0x4);  // 00315EB9 ret 0x04
    }
    c.ecx = c.ecx >> 5u;  // 00315EBC shr ecx, 0x05
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_00315EEF;  // 00315EC2 jz 0x00315EEF
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00315EC4 movss xmm1, dword ptr [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esi + 0xCu);  // 00315ECA divss xmm1, [esi+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00315ECF movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00315ED4 subss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 00315ED8 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00315EDE movss [esi+0x04], xmm0
    if (!(fa >= fb)) goto loc_00315EEF;  // 00315EE3 jb 0x00315EEF
    SetLow8(c.eax, (c.eax & 0xFF) & 0xCBu);  // 00315EE5 and al, 0xCB
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 00315EE7 movss [esi+0x04], xmm1
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315EEC mov byte ptr [esi+0x10], al
loc_00315EEF:
    c.esi = Pop(c);  // 00315EEF pop esi
    return Ret(c, 0x4);  // 00315EF0 ret 0x04
}

// UIPicture_SetDepth (003169C0)
// a picture's depth (+8) and every quad's
void UIPicture_SetDepth(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 003169C0 movss xmm0, dword ptr [esp+0x04]
    Push(c, c.esi);  // 003169C6 push esi
    Push(c, c.edi);  // 003169C7 push edi
    c.edi = c.ecx;  // 003169C8 mov edi, ecx
    c.eax = R32(c.edi + 0x28u);  // 003169CA mov eax, [edi+0x28]
    c.esi = 0u;  // 003169CD xor esi, esi
    ua = c.eax;
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 003169D1 movss [edi+0x08], xmm0
    if (int32_t(ua) == 0) goto loc_003169FC;  // 003169D6 jbe 0x003169FC
    Push(c, c.ebx);  // 003169D8 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 003169D9 mov ebx, [esp+0x10]
    // 003169DD lea ecx, [ecx] (filler)
loc_003169E0:
    c.eax = R32(c.edi + 0x20u);  // 003169E0 mov eax, [edi+0x20]
    c.ecx = R32(c.eax + c.esi * 4);  // 003169E3 mov ecx, [eax+esi*4]
    c.ecx = c.ecx + 0x40u;  // 003169E6 add ecx, 0x40
    Push(c, c.ebx);  // 003169E9 push ebx
    Push(c, c.ecx);  // 003169EA push ecx
    CallAt(c, 0x0005DF20, 0x003169F0);  // 003169EB call 0x0005DF20
    c.eax = R32(c.edi + 0x28u);  // 003169F0 mov eax, [edi+0x28]
    c.esp = c.esp + 0x8u;  // 003169F3 add esp, 0x08
    c.esi = c.esi + 1u;  // 003169F6 inc esi
    if (c.esi < c.eax) goto loc_003169E0;  // 003169F9 jb 0x003169E0
    c.ebx = Pop(c);  // 003169FB pop ebx
loc_003169FC:
    c.edi = Pop(c);  // 003169FC pop edi
    c.esi = Pop(c);  // 003169FD pop esi
    return Ret(c, 0x4);  // 003169FE ret 0x04
}

// UIPicture_ForEachQuad (00316A10)
// every quad of a picture (+0x20, count +0x28) given the same value through set (depth, flags or texture); eax the
// count
void UIPicture_ForEachQuad(X86Context& c) {
    Push(c, c.esi);  // 00316A10 push esi
    Push(c, c.edi);  // 00316A11 push edi
    c.edi = c.ecx;  // 00316A12 mov edi, ecx
    c.eax = R32(c.edi + 0x28u);  // 00316A14 mov eax, [edi+0x28]
    c.esi = 0u;  // 00316A17 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00316A3E;  // 00316A1B jbe 0x00316A3E
    Push(c, c.ebx);  // 00316A1D push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00316A1E mov ebx, [esp+0x10]
loc_00316A22:
    c.eax = R32(c.edi + 0x20u);  // 00316A22 mov eax, [edi+0x20]
    c.ecx = R32(c.eax + c.esi * 4);  // 00316A25 mov ecx, [eax+esi*4]
    c.ecx = c.ecx + 0x40u;  // 00316A28 add ecx, 0x40
    Push(c, c.ebx);  // 00316A2B push ebx
    Push(c, c.ecx);  // 00316A2C push ecx
    CallAt(c, 0x0005DE30, 0x00316A32);  // 00316A2D call 0x0005DE30
    c.eax = R32(c.edi + 0x28u);  // 00316A32 mov eax, [edi+0x28]
    c.esp = c.esp + 0x8u;  // 00316A35 add esp, 0x08
    c.esi = c.esi + 1u;  // 00316A38 inc esi
    if (c.esi < c.eax) goto loc_00316A22;  // 00316A3B jb 0x00316A22
    c.ebx = Pop(c);  // 00316A3D pop ebx
loc_00316A3E:
    c.edi = Pop(c);  // 00316A3E pop edi
    c.esi = Pop(c);  // 00316A3F pop esi
    return Ret(c, 0x4);  // 00316A40 ret 0x04
}

// UIPicture_ForEachQuad_00316A50 (00316A50)
// every quad of a picture (+0x20, count +0x28) given the same value through set (depth, flags or texture); eax the
// count
void UIPicture_ForEachQuad_00316A50(X86Context& c) {
    Push(c, c.esi);  // 00316A50 push esi
    Push(c, c.edi);  // 00316A51 push edi
    c.edi = c.ecx;  // 00316A52 mov edi, ecx
    c.eax = R32(c.edi + 0x28u);  // 00316A54 mov eax, [edi+0x28]
    c.esi = 0u;  // 00316A57 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00316A7E;  // 00316A5B jbe 0x00316A7E
    Push(c, c.ebx);  // 00316A5D push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00316A5E mov ebx, [esp+0x10]
loc_00316A62:
    c.eax = R32(c.edi + 0x20u);  // 00316A62 mov eax, [edi+0x20]
    c.ecx = R32(c.eax + c.esi * 4);  // 00316A65 mov ecx, [eax+esi*4]
    c.ecx = c.ecx + 0x40u;  // 00316A68 add ecx, 0x40
    Push(c, c.ebx);  // 00316A6B push ebx
    Push(c, c.ecx);  // 00316A6C push ecx
    CallAt(c, 0x0005DE20, 0x00316A72);  // 00316A6D call 0x0005DE20
    c.eax = R32(c.edi + 0x28u);  // 00316A72 mov eax, [edi+0x28]
    c.esp = c.esp + 0x8u;  // 00316A75 add esp, 0x08
    c.esi = c.esi + 1u;  // 00316A78 inc esi
    if (c.esi < c.eax) goto loc_00316A62;  // 00316A7B jb 0x00316A62
    c.ebx = Pop(c);  // 00316A7D pop ebx
loc_00316A7E:
    c.edi = Pop(c);  // 00316A7E pop edi
    c.esi = Pop(c);  // 00316A7F pop esi
    return Ret(c, 0x4);  // 00316A80 ret 0x04
}

// Color_Modulate (00316E20)
// two colours multiplied byte by byte (each a * b / 255) into out (ecx); returns out
void Color_Modulate(X86Context& c) {
    c.eax = uint32_t(R8(c.esp + 0x4u));  // 00316E20 movzx eax, byte ptr [esp+0x04]
    Push(c, c.ebx);  // 00316E25 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00316E26 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00316E2A push esi
    c.esi = (c.ebx & 0xFF);  // 00316E2B movzx esi, bl
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.eax));  // 00316E2E imul esi, eax
    c.eax = 0x80808081u;  // 00316E31 mov eax, 0x80808081
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00316E36 imul esi
    c.edx = c.edx + c.esi;  // 00316E38 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 00316E3A sar edx, 0x07
    c.eax = c.edx;  // 00316E3D mov eax, edx
    c.eax = c.eax >> 31u;  // 00316E3F shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00316E42 add eax, edx
    c.edx = R32(c.esp + 0xCu);  // 00316E44 mov edx, [esp+0x0C]
    c.edx = c.edx >> 8u;  // 00316E48 shr edx, 0x08
    c.edx = (c.edx & 0xFF);  // 00316E4B movzx edx, dl
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 00316E4E mov byte ptr [ecx], al
    c.esi = ((c.ebx >> 8) & 0xFF);  // 00316E50 movzx esi, bh
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.edx));  // 00316E53 imul esi, edx
    c.ebx = R32(c.esp + 0xCu);  // 00316E56 mov ebx, [esp+0x0C]
    c.eax = 0x80808081u;  // 00316E5A mov eax, 0x80808081
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00316E5F imul esi
    c.edx = c.edx + c.esi;  // 00316E61 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 00316E63 sar edx, 0x07
    c.eax = c.edx;  // 00316E66 mov eax, edx
    c.eax = c.eax >> 31u;  // 00316E68 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00316E6B add eax, edx
    c.edx = R32(c.esp + 0x10u);  // 00316E6D mov edx, [esp+0x10]
    c.edx = c.edx >> 16u;  // 00316E71 shr edx, 0x10
    c.edx = (c.edx & 0xFF);  // 00316E74 movzx edx, dl
    c.ebx = c.ebx >> 16u;  // 00316E77 shr ebx, 0x10
    c.esi = (c.ebx & 0xFF);  // 00316E7A movzx esi, bl
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.edx));  // 00316E7D imul esi, edx
    W8(c.ecx + 0x1u, uint8_t((c.eax & 0xFF)));  // 00316E80 mov byte ptr [ecx+0x01], al
    c.eax = 0x80808081u;  // 00316E83 mov eax, 0x80808081
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00316E88 imul esi
    c.edx = c.edx + c.esi;  // 00316E8A add edx, esi
    c.esi = uint32_t(R8(c.esp + 0x13u));  // 00316E8C movzx esi, byte ptr [esp+0x13]
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 00316E91 sar edx, 0x07
    c.eax = c.edx;  // 00316E94 mov eax, edx
    c.eax = c.eax >> 31u;  // 00316E96 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00316E99 add eax, edx
    c.edx = ((c.ebx >> 8) & 0xFF);  // 00316E9B movzx edx, bh
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.edx));  // 00316E9E imul esi, edx
    W8(c.ecx + 0x2u, uint8_t((c.eax & 0xFF)));  // 00316EA1 mov byte ptr [ecx+0x02], al
    c.eax = 0x80808081u;  // 00316EA4 mov eax, 0x80808081
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00316EA9 imul esi
    c.edx = c.edx + c.esi;  // 00316EAB add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 00316EAD sar edx, 0x07
    c.eax = c.edx;  // 00316EB0 mov eax, edx
    c.eax = c.eax >> 31u;  // 00316EB2 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00316EB5 add eax, edx
    c.esi = Pop(c);  // 00316EB7 pop esi
    W8(c.ecx + 0x3u, uint8_t((c.eax & 0xFF)));  // 00316EB8 mov byte ptr [ecx+0x03], al
    c.eax = c.ecx;  // 00316EBB mov eax, ecx
    c.ebx = Pop(c);  // 00316EBD pop ebx
    return Ret(c);  // 00316EBE ret
}

// UIPicture_Dtor (00316EC0)
// UIPicture's destructor (the picture in edi): the first quad's texture (+0xa0) released, every quad freed and the
// vector cut to 0, its block (+0x2c) freed, its name (+0x3c) released, the vector's storage freed; eax that free's, or 0
void UIPicture_Dtor(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x20u);  // 00316EC0 mov eax, [edi+0x20]
    Push(c, c.esi);  // 00316EC3 push esi
    c.esi = c.edi + 0x20u;  // 00316EC4 lea esi, [edi+0x20]
    W32(c.edi, 0x82A2C0u);  // 00316EC7 mov dword ptr [edi], 0x82A2C0
    c.ecx = R32(c.eax);  // 00316ECD mov ecx, [eax]
    c.eax = R32(c.ecx + 0xA0u);  // 00316ECF mov eax, [ecx+0xA0]
    if (c.eax != 0) {  // 00316ED7 jz 0x00316EE2
        Push(c, c.eax);  // 00316ED9 push eax
        CallAt(c, 0x00063630, 0x00316EDF);  // 00316EDA call 0x00063630
        c.esp = c.esp + 0x4u;  // 00316EDF add esp, 0x04
    }
    c.eax = R32(c.edi + 0x28u);  // 00316EE2 mov eax, [edi+0x28]
    Push(c, c.ebx);  // 00316EE5 push ebx
    c.ebx = 0u;  // 00316EE6 xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_00316F06;  // 00316EEA jle 0x00316F06
    // 00316EEC lea esp, [esp] (filler)
loc_00316EF0:
    c.edx = R32(c.esi);  // 00316EF0 mov edx, [esi]
    c.eax = R32(c.edx + c.ebx * 4);  // 00316EF2 mov eax, [edx+ebx*4]
    Push(c, c.eax);  // 00316EF5 push eax
    CallAt(c, 0x000428D0, 0x00316EFB);  // 00316EF6 call 0x000428D0
    c.eax = R32(c.edi + 0x28u);  // 00316EFB mov eax, [edi+0x28]
    c.esp = c.esp + 0x4u;  // 00316EFE add esp, 0x04
    c.ebx = c.ebx + 1u;  // 00316F01 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00316EF0;  // 00316F04 jl 0x00316EF0
loc_00316F06:
    c.ebx = 0u;  // 00316F06 xor ebx, ebx
    CallAt(c, 0x00013970, 0x00316F0D);  // 00316F08 call 0x00013970
    c.ecx = R32(c.edi + 0x2Cu);  // 00316F0D mov ecx, [edi+0x2C]
    Push(c, c.ecx);  // 00316F10 push ecx
    CallAt(c, 0x000428D0, 0x00316F16);  // 00316F11 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00316F16 add esp, 0x04
    c.ecx = c.edi + 0x3Cu;  // 00316F19 lea ecx, [edi+0x3C]
    CallAt(c, 0x0011D640, 0x00316F21);  // 00316F1C call 0x0011D640
    c.eax = R32(c.esi);  // 00316F21 mov eax, [esi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00316F25 pop ebx
    if (ua != 0) {  // 00316F26 jz 0x00316F37
        Push(c, c.eax);  // 00316F28 push eax
        CallAt(c, 0x000939B0, 0x00316F2E);  // 00316F29 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00316F2E add esp, 0x04
        W32(c.esi, 0x0u);  // 00316F31 mov dword ptr [esi], 0x00
    }
    W32(c.edi, 0x829244u);  // 00316F37 mov dword ptr [edi], 0x829244
    c.esi = Pop(c);  // 00316F3D pop esi
    return Ret(c);  // 00316F3E ret
}

// UIPicture_Init (00317050)
// a picture made (the picture in esi): its fade (+4) 1 (0x83eb20), flags (+0x10) 4, UIPicture's vtable, its quads'
// vector (+0x20) empty, its block (+0x2c) none, its name (+0x3c) made and set to the given one, its position (+0x14)
// the constant at 0x922eb8 and then (0, 0, 0), +0x30 0 and its scale (+0x34, +0x38) 1. Returns the picture
void UIPicture_Init(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00317050 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EB20u));  // 00317053 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0031705B movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00317060 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00317068 push ebx
    W8(c.esi + 0x10u, uint8_t(0x4u));  // 00317069 mov byte ptr [esi+0x10], 0x04
    W32(c.esi, 0x82A2C0u);  // 0031706D mov dword ptr [esi], 0x82A2C0
    Push(c, c.edi);  // 00317073 push edi
    c.ebx = 0u;  // 00317074 xor ebx, ebx
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00317076 movss [esi+0x14], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 0031707B movss [esi+0x18], xmm0
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00317080 movss [esi+0x1C], xmm0
    c.edi = c.esi + 0x3Cu;  // 00317085 lea edi, [esi+0x3C]
    Push(c, c.ebx);  // 00317088 push ebx
    c.ecx = c.edi;  // 00317089 mov ecx, edi
    W32(c.esi + 0x20u, c.ebx);  // 0031708B mov [esi+0x20], ebx
    W32(c.esi + 0x24u, c.ebx);  // 0031708E mov [esi+0x24], ebx
    W32(c.esi + 0x28u, c.ebx);  // 00317091 mov [esi+0x28], ebx
    CallAt(c, 0x0011D5D0, 0x00317099);  // 00317094 call 0x0011D5D0
    c.eax = R32(c.esp + 0x18u);  // 00317099 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0031709D push eax
    c.ecx = c.edi;  // 0031709E mov ecx, edi
    CallAt(c, 0x0011DD20, 0x003170A5);  // 003170A0 call 0x0011DD20
    c.xmm[0] = X86Xmm{};  // 003170A5 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 003170A8 movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003170B0 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 003170B6 mov ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003170BA movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 003170C0 mov edx, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003170C4 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 003170CA mov eax, [esp+0x10]
    W32(c.esi + 0x14u, c.ecx);  // 003170CE mov [esi+0x14], ecx
    W32(c.esi + 0x18u, c.edx);  // 003170D1 mov [esi+0x18], edx
    c.edi = Pop(c);  // 003170D4 pop edi
    W32(c.esi + 0x2Cu, c.ebx);  // 003170D5 mov [esi+0x2C], ebx
    W32(c.esi + 0x1Cu, c.eax);  // 003170D8 mov [esi+0x1C], eax
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 003170DB movss [esi+0x30], xmm0
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 003170E0 movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[1].u[0]);  // 003170E5 movss [esi+0x38], xmm1
    c.eax = c.esi;  // 003170EA mov eax, esi
    c.ebx = Pop(c);  // 003170EC pop ebx
    c.esp = c.esp + 0xCu;  // 003170ED add esp, 0x0C
    return Ret(c, 0x4);  // 003170F0 ret 0x04
}

// FE_DifficultyMenu_Init (00338D70)
// FE_DifficultyMenu_Init (thiscall: the difficulty menu): its three difficulty pictures (named by 0x82b24c with 0..2
// in the game's 12-byte frame, found in the panel +0x34 by 0x321650) hidden (their +0x34 method with 0; the
// panel's element list searched for each, -1 when it is not there, as the game does), the menu refreshed (0x314b20),
// the background movie opened once (0x332030 of 0x82cacc, then its quad 0x95f458 set full screen by 0x5ded0 and
// 0x95f91a set), +0x50 1, the first difficulty shown (0x325d60 of 1) and selected (+0x22 1)
void FE_DifficultyMenu_Init(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00338D70 sub esp, 0x0C
    Push(c, c.ebx);  // 00338D73 push ebx
    Push(c, c.edi);  // 00338D74 push edi
    c.edi = c.ecx;  // 00338D75 mov edi, ecx
    c.ebx = 0u;  // 00338D77 xor ebx, ebx
    Push(c, c.esi);  // 00338D79 push esi
    // 00338D7A lea ebx, [ebx] (filler)
loc_00338D80:
    Push(c, c.ebx);  // 00338D80 push ebx
    c.eax = c.esp + 0x10u;  // 00338D81 lea eax, [esp+0x10]
    Push(c, 0x82B24Cu);  // 00338D85 push 0x82B24C
    Push(c, c.eax);  // 00338D8A push eax
    CallAt(c, 0x001EE901, 0x00338D90);  // 00338D8B call 0x001EE901
    c.esi = R32(c.edi + 0x34u);  // 00338D90 mov esi, [edi+0x34]
    c.esp = c.esp + 0xCu;  // 00338D93 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00338D96 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00338D9A push ecx
    c.eax = c.esi;  // 00338D9B mov eax, esi
    CallAt(c, 0x00321650, 0x00338DA2);  // 00338D9D call 0x00321650
    c.edx = R32(c.esi);  // 00338DA2 mov edx, [esi]
    c.esi = R32(c.esi + 0x8u);  // 00338DA4 mov esi, [esi+0x08]
    c.ecx = c.edx;  // 00338DA7 mov ecx, edx
    c.esi = c.edx + c.esi * 4;  // 00338DA9 lea esi, [edx+esi*4]
    if (c.ecx == c.esi) goto loc_00338DBB;  // 00338DAE jz 0x00338DBB
loc_00338DB0:
    if (c.eax == R32(c.ecx)) goto loc_00338E2A;  // 00338DB2 jz 0x00338E2A
    c.ecx = c.ecx + 0x4u;  // 00338DB4 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_00338DB0;  // 00338DB9 jnz 0x00338DB0
loc_00338DBB:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00338DBB or ecx, 0xFFFFFFFF
loc_00338DBE:
    c.ecx = R32(c.edx + c.ecx * 4);  // 00338DBE mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx);  // 00338DC1 mov edx, [ecx]
    Push(c, 0x0u);  // 00338DC3 push 0x00
    CallAt(c, R32(c.edx + 0x34u), 0x00338DC8);  // 00338DC5 call [edx+0x34]
    c.ebx = c.ebx + 1u;  // 00338DC8 inc ebx
    if (int32_t(c.ebx) < int32_t(0x3u)) goto loc_00338D80;  // 00338DCC jl 0x00338D80
    c.ecx = c.edi;  // 00338DCE mov ecx, edi
    CallAt(c, 0x00314B20, 0x00338DD5);  // 00338DD0 call 0x00314B20
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00338DD5 mov al, byte ptr [0x0095F91A]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 00338DDC pop esi
    c.ebx = 0x1u;  // 00338DDD mov ebx, 0x01
    if (ua != 0) goto loc_00338E17;  // 00338DE2 jnz 0x00338E17
    Push(c, 0x82CACCu);  // 00338DE4 push 0x82CACC
    CallAt(c, 0x00332030, 0x00338DEE);  // 00338DE9 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00338DEE add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00338E17;  // 00338DF3 jz 0x00338E17
    c.eax = R32(0x95F458u);  // 00338DF5 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00338DFA push 0x43F00000
    Push(c, 0x44200000u);  // 00338DFF push 0x44200000
    Push(c, 0x0u);  // 00338E04 push 0x00
    Push(c, 0x0u);  // 00338E06 push 0x00
    Push(c, c.eax);  // 00338E08 push eax
    CallAt(c, 0x0005DED0, 0x00338E0E);  // 00338E09 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00338E0E add esp, 0x14
    W8(0x95F91Au, uint8_t((c.ebx & 0xFF)));  // 00338E11 mov byte ptr [0x0095F91A], bl
loc_00338E17:
    Push(c, c.ebx);  // 00338E17 push ebx
    W32(c.edi + 0x50u, c.ebx);  // 00338E18 mov [edi+0x50], ebx
    CallAt(c, 0x00325D60, 0x00338E20);  // 00338E1B call 0x00325D60
    W16(c.edi + 0x22u, uint16_t((c.ebx & 0xFFFF)));  // 00338E20 mov word ptr [edi+0x22], bx
    c.edi = Pop(c);  // 00338E24 pop edi
    c.ebx = Pop(c);  // 00338E25 pop ebx
    c.esp = c.esp + 0xCu;  // 00338E26 add esp, 0x0C
    return Ret(c);  // 00338E29 ret
loc_00338E2A:
    c.ecx = c.ecx - c.edx;  // 00338E2A sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00338E2C sar ecx, 0x02
    goto loc_00338DBE;  // 00338E2F jmp 0x00338DBE
}

// FE_LoadPanel (003393F0)
// FE_LoadPanel (the name and the panel file's data): a panel made (0x60 bytes: cleared, +0x18 -1), the file's
// elements loaded into it (Panel_Load), and the panel registered by its name (0x32a910: eax the panel, edx the name;
// the panel list 0x95f8d0)
void FE_LoadPanel(X86Context& c) {
    Push(c, c.ebx);  // 003393F0 push ebx
    Push(c, c.esi);  // 003393F1 push esi
    Push(c, c.edi);  // 003393F2 push edi
    Push(c, 0x60u);  // 003393F3 push 0x60
    CallAt(c, 0x00042C10, 0x003393FA);  // 003393F5 call 0x00042C10
    c.ecx = 0u;  // 003393FA xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 003393FC add esp, 0x04
    if (c.eax != c.ecx) {  // 00339401 jz 0x00339422
        W32(c.eax, c.ecx);  // 00339403 mov [eax], ecx
        W32(c.eax + 0x4u, c.ecx);  // 00339405 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 00339408 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 0033940B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 0033940E mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ecx);  // 00339411 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, 0xFFFFFFFFu);  // 00339414 mov dword ptr [eax+0x18], 0xFFFFFFFF
        W8(c.eax + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 0033941B mov byte ptr [eax+0x1C], cl
        c.edi = c.eax;  // 0033941E mov edi, eax
        goto loc_00339424;  // 00339420 jmp 0x00339424
    }
    c.edi = 0u;  // 00339422 xor edi, edi
loc_00339424:
    c.ebx = R32(c.esp + 0x10u);  // 00339424 mov ebx, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 00339428 mov esi, [esp+0x14]
    Push(c, c.ebx);  // 0033942C push ebx
    CallAt(c, 0x00337380, 0x00339432);  // 0033942D call 0x00337380
    Push(c, 0x95F8D0u);  // 00339432 push 0x95F8D0
    c.eax = c.edi;  // 00339437 mov eax, edi
    c.edx = c.ebx;  // 00339439 mov edx, ebx
    CallAt(c, 0x0032A910, 0x00339440);  // 0033943B call 0x0032A910
    c.edi = Pop(c);  // 00339440 pop edi
    c.esi = Pop(c);  // 00339441 pop esi
    c.ebx = Pop(c);  // 00339442 pop ebx
    return Ret(c);  // 00339443 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011270) { decomp::exact::ScriptString_InitEmpty(ctx); }
DECOMP_FUNC(000112F0) { decomp::exact::UIElement_SetDepth(ctx); }
DECOMP_FUNC(00011300) { decomp::exact::UIElement_GetDepth(ctx); }
DECOMP_FUNC(00011330) { decomp::exact::UIElement_IsFlag4(ctx); }
DECOMP_FUNC(00011340) { decomp::exact::UIElement_SetFlag4(ctx); }
DECOMP_FUNC(00011380) { decomp::exact::UIElement_SetFlag2(ctx); }
DECOMP_FUNC(000113A0) { decomp::exact::UIElement_IsFlag2(ctx); }
DECOMP_FUNC(000113C0) { decomp::exact::UIElement_Set18(ctx); }
DECOMP_FUNC(000113F0) { decomp::exact::UITextBase_SetScale(ctx); }
DECOMP_FUNC(00011430) { decomp::exact::UITextBase_SetScale_00011430(ctx); }
DECOMP_FUNC(000114B0) { decomp::exact::UITextBase_AssignString(ctx); }
DECOMP_FUNC(00011530) { decomp::exact::UITextBase_AssignString_00011530(ctx); }
DECOMP_FUNC(00011540) { decomp::exact::UITextBase_SetPosition(ctx); }
DECOMP_FUNC(00011580) { decomp::exact::SetFloatField(ctx); }
DECOMP_FUNC(000115A0) { decomp::exact::UITextBase_SetAlpha(ctx); }
DECOMP_FUNC(000115C0) { decomp::exact::SetWordField(ctx); }
DECOMP_FUNC(000115D0) { decomp::exact::UITextBase_CopyString(ctx); }
DECOMP_FUNC(000115F0) { decomp::exact::UITextBase_CopyString_000115F0(ctx); }
DECOMP_FUNC(00011610) { decomp::exact::GetFloatField(ctx); }
DECOMP_FUNC(00011640) { decomp::exact::GetWordField(ctx); }
DECOMP_FUNC(00011650) { decomp::exact::UITextBase_GetColor(ctx); }
DECOMP_FUNC(00011690) { decomp::exact::GetFloatField_00011690(ctx); }
DECOMP_FUNC(000116A0) { decomp::exact::UITextBase_HasFlags(ctx); }
DECOMP_FUNC(000116B0) { decomp::exact::Flags_Set(ctx); }
DECOMP_FUNC(00011700) { decomp::exact::UITextBase_DeletingDtor(ctx); }
DECOMP_FUNC(00011750) { decomp::exact::Handle_Clear(ctx); }
DECOMP_FUNC(00011760) { decomp::exact::GetWordField_00011760(ctx); }
DECOMP_FUNC(000117E0) { decomp::exact::UIText_SetAlign(ctx); }
DECOMP_FUNC(00011820) { decomp::exact::UIText_SetScale(ctx); }
DECOMP_FUNC(00011870) { decomp::exact::UIText_SetScale_00011870(ctx); }
DECOMP_FUNC(000118C0) { decomp::exact::SetFloatField_000118C0(ctx); }
DECOMP_FUNC(00025CF0) { decomp::exact::Loader_Load(ctx); }
DECOMP_FUNC(00296A60) { decomp::exact::UI_SetItemFlag8(ctx); }
DECOMP_FUNC(002FEF80) { decomp::exact::Profile_ScrCall(ctx); }
DECOMP_FUNC(00312690) { decomp::exact::FE_SaveSlotsUpdateText(ctx); }
DECOMP_FUNC(00315210) { decomp::exact::UIMenu_Init(ctx); }
DECOMP_FUNC(003159A0) { decomp::exact::UITextLine_SetColor(ctx); }
DECOMP_FUNC(00315B10) { decomp::exact::UIText_Init(ctx); }
DECOMP_FUNC(00315E70) { decomp::exact::UIElement_UpdateFade(ctx); }
DECOMP_FUNC(003169C0) { decomp::exact::UIPicture_SetDepth(ctx); }
DECOMP_FUNC(00316A10) { decomp::exact::UIPicture_ForEachQuad(ctx); }
DECOMP_FUNC(00316A50) { decomp::exact::UIPicture_ForEachQuad_00316A50(ctx); }
DECOMP_FUNC(00316E20) { decomp::exact::Color_Modulate(ctx); }
DECOMP_FUNC(00316EC0) { decomp::exact::UIPicture_Dtor(ctx); }
DECOMP_FUNC(00317050) { decomp::exact::UIPicture_Init(ctx); }
DECOMP_FUNC(00338D70) { decomp::exact::FE_DifficultyMenu_Init(ctx); }
DECOMP_FUNC(003393F0) { decomp::exact::FE_LoadPanel(ctx); }
