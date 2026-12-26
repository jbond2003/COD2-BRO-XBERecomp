// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIMenu_OnAccept (0030EF20)
// a menu's selected item (+0x22) accepted: when the item does not take it itself (its vtable +0x24 returns 0), the
// menu's own accept (+0x38) with the index; eax the last call's, else the caller's
void UIMenu_OnAccept(X86Context& c) {
    Push(c, c.esi);  // 0030EF20 push esi
    c.esi = c.ecx;  // 0030EF21 mov esi, ecx
    if (int16_t(uint32_t(R16(c.esi + 0x22u))) < int16_t(0x0u)) goto loc_0030EF49;  // 0030EF28 jl 0x0030EF49
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030EF2A movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0030EF2E mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0030EF31 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 0030EF34 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030EF39);  // 0030EF36 call [edx+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_0030EF49;  // 0030EF3B jnz 0x0030EF49
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030EF3D movsx ecx, word ptr [esi+0x22]
    c.eax = R32(c.esi);  // 0030EF41 mov eax, [esi]
    Push(c, c.ecx);  // 0030EF43 push ecx
    c.ecx = c.esi;  // 0030EF44 mov ecx, esi
    CallAt(c, R32(c.eax + 0x38u), 0x0030EF49);  // 0030EF46 call [eax+0x38]
loc_0030EF49:
    c.esi = Pop(c);  // 0030EF49 pop esi
    return Ret(c, 0x4);  // 0030EF4A ret 0x04
}

// UIMenu_SetItemsLayer (0030EF90)
// every item's layer set (vtable +0x60 with both arguments); eax the count, else the caller's
void UIMenu_SetItemsLayer(X86Context& c) {
    Push(c, c.esi);  // 0030EF90 push esi
    Push(c, c.edi);  // 0030EF91 push edi
    c.edi = c.ecx;  // 0030EF92 mov edi, ecx
    c.esi = 0u;  // 0030EF94 xor esi, esi
    if (int16_t(uint32_t(R16(c.edi + 0x26u))) <= int16_t((c.esi & 0xFFFF))) goto loc_0030EFBE;  // 0030EF9A jle 0x0030EFBE
    Push(c, c.ebx);  // 0030EF9C push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0030EF9D mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0030EFA1 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0030EFA2 mov ebp, [esp+0x14]
loc_0030EFA6:
    c.eax = R32(c.edi + 0x4u);  // 0030EFA6 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + c.esi * 4);  // 0030EFA9 mov ecx, [eax+esi*4]
    c.edx = R32(c.ecx);  // 0030EFAC mov edx, [ecx]
    Push(c, c.ebx);  // 0030EFAE push ebx
    Push(c, c.ebp);  // 0030EFAF push ebp
    CallAt(c, R32(c.edx + 0x60u), 0x0030EFB3);  // 0030EFB0 call [edx+0x60]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x26u)))));  // 0030EFB3 movsx eax, word ptr [edi+0x26]
    c.esi = c.esi + 1u;  // 0030EFB7 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0030EFA6;  // 0030EFBA jl 0x0030EFA6
    c.ebp = Pop(c);  // 0030EFBC pop ebp
    c.ebx = Pop(c);  // 0030EFBD pop ebx
loc_0030EFBE:
    c.edi = Pop(c);  // 0030EFBE pop edi
    c.esi = Pop(c);  // 0030EFBF pop esi
    return Ret(c, 0x8);  // 0030EFC0 ret 0x08
}

// UIMenu_SetItemsScale (0030EFD0)
// every item's scale set (vtable +0x5c); eax the count, else the caller's
void UIMenu_SetItemsScale(X86Context& c) {
    Push(c, c.esi);  // 0030EFD0 push esi
    Push(c, c.edi);  // 0030EFD1 push edi
    c.edi = c.ecx;  // 0030EFD2 mov edi, ecx
    c.esi = 0u;  // 0030EFD4 xor esi, esi
    if (int16_t(uint32_t(R16(c.edi + 0x26u))) <= int16_t((c.esi & 0xFFFF))) goto loc_0030EFF7;  // 0030EFDA jle 0x0030EFF7
    Push(c, c.ebx);  // 0030EFDC push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0030EFDD mov ebx, [esp+0x10]
loc_0030EFE1:
    c.eax = R32(c.edi + 0x4u);  // 0030EFE1 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + c.esi * 4);  // 0030EFE4 mov ecx, [eax+esi*4]
    c.edx = R32(c.ecx);  // 0030EFE7 mov edx, [ecx]
    Push(c, c.ebx);  // 0030EFE9 push ebx
    CallAt(c, R32(c.edx + 0x5Cu), 0x0030EFED);  // 0030EFEA call [edx+0x5C]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x26u)))));  // 0030EFED movsx eax, word ptr [edi+0x26]
    c.esi = c.esi + 1u;  // 0030EFF1 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0030EFE1;  // 0030EFF4 jl 0x0030EFE1
    c.ebx = Pop(c);  // 0030EFF6 pop ebx
loc_0030EFF7:
    c.edi = Pop(c);  // 0030EFF7 pop edi
    c.esi = Pop(c);  // 0030EFF8 pop esi
    return Ret(c, 0x4);  // 0030EFF9 ret 0x04
}

// UIFontTable_SetByName (0030F380)
// a font table's entry for a name (eax) set to a font (esi): the font (+4, 4 bytes an entry) and whether it is
// loaded (+0x3c, a byte an entry); the table in edi. Returns the index (8: no such font, nothing set)
void UIFontTable_SetByName(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0030F380 sub esp, 0x20
    Push(c, 0x1Fu);  // 0030F383 push 0x1F
    Push(c, c.eax);  // 0030F385 push eax
    c.ecx = c.esp + 0x8u;  // 0030F386 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0030F38A push ecx
    CallAt(c, 0x001EED80, 0x0030F390);  // 0030F38B call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0030F390 add esp, 0x0C
    Push(c, 0x1u);  // 0030F393 push 0x01
    c.eax = c.esp + 0x4u;  // 0030F395 lea eax, [esp+0x04]
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 0030F399 mov byte ptr [esp+0x23], 0x00
    CallAt(c, 0x0030F2B0, 0x0030F3A3);  // 0030F39E call 0x0030F2B0
    if (c.eax != 0x8u) {  // 0030F3A6 jz 0x0030F3B5
        SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 0030F3AA setnz dl
        W32(c.edi + c.eax * 4 + 0x4u, c.esi);  // 0030F3AD mov [edi+eax*4+0x04], esi
        W8(c.eax + c.edi * 1 + 0x3Cu, uint8_t((c.edx & 0xFF)));  // 0030F3B1 mov byte ptr [eax+edi*1+0x3C], dl
    }
    c.esp = c.esp + 0x20u;  // 0030F3B5 add esp, 0x20
    return Ret(c);  // 0030F3B8 ret
}

// UIRoot_Dtor (0030F470)
// the UI root: its six screen managers deleted (+0x28, +0x2c, +0x30, +0x20, +0x24, +0x34); eax the last delete's, else
// the caller's
void UIRoot_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0030F470 push esi
    c.esi = c.ecx;  // 0030F471 mov esi, ecx
    c.ecx = R32(c.esi + 0x28u);  // 0030F473 mov ecx, [esi+0x28]
    ua = c.ecx;
    W32(c.esi, 0x82A5F4u);  // 0030F478 mov dword ptr [esi], 0x82A5F4
    if (ua != 0) {  // 0030F47E jz 0x0030F486
        c.eax = R32(c.ecx);  // 0030F480 mov eax, [ecx]
        Push(c, 0x1u);  // 0030F482 push 0x01
        CallAt(c, R32(c.eax), 0x0030F486);  // 0030F484 call [eax]
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 0030F486 mov ecx, [esi+0x2C]
    if (c.ecx != 0) {  // 0030F48B jz 0x0030F493
        c.edx = R32(c.ecx);  // 0030F48D mov edx, [ecx]
        Push(c, 0x1u);  // 0030F48F push 0x01
        CallAt(c, R32(c.edx), 0x0030F493);  // 0030F491 call [edx]
    }
    c.ecx = R32(c.esi + 0x30u);  // 0030F493 mov ecx, [esi+0x30]
    if (c.ecx != 0) {  // 0030F498 jz 0x0030F4A0
        c.eax = R32(c.ecx);  // 0030F49A mov eax, [ecx]
        Push(c, 0x1u);  // 0030F49C push 0x01
        CallAt(c, R32(c.eax), 0x0030F4A0);  // 0030F49E call [eax]
    }
    c.ecx = R32(c.esi + 0x20u);  // 0030F4A0 mov ecx, [esi+0x20]
    if (c.ecx != 0) {  // 0030F4A5 jz 0x0030F4AD
        c.edx = R32(c.ecx);  // 0030F4A7 mov edx, [ecx]
        Push(c, 0x1u);  // 0030F4A9 push 0x01
        CallAt(c, R32(c.edx), 0x0030F4AD);  // 0030F4AB call [edx]
    }
    c.ecx = R32(c.esi + 0x24u);  // 0030F4AD mov ecx, [esi+0x24]
    if (c.ecx != 0) {  // 0030F4B2 jz 0x0030F4BA
        c.eax = R32(c.ecx);  // 0030F4B4 mov eax, [ecx]
        Push(c, 0x1u);  // 0030F4B6 push 0x01
        CallAt(c, R32(c.eax), 0x0030F4BA);  // 0030F4B8 call [eax]
    }
    c.ecx = R32(c.esi + 0x34u);  // 0030F4BA mov ecx, [esi+0x34]
    ua = c.ecx;
    c.esi = Pop(c);  // 0030F4BF pop esi
    if (ua != 0) {  // 0030F4C0 jz 0x0030F4C8
        c.edx = R32(c.ecx);  // 0030F4C2 mov edx, [ecx]
        Push(c, 0x1u);  // 0030F4C4 push 0x01
        CallAt(c, R32(c.edx), 0x0030F4C8);  // 0030F4C6 call [edx]
    }
    return Ret(c);  // 0030F4C8 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0030EF20) { decomp::exact::UIMenu_OnAccept(ctx); }
DECOMP_FUNC(0030EF90) { decomp::exact::UIMenu_SetItemsLayer(ctx); }
DECOMP_FUNC(0030EFD0) { decomp::exact::UIMenu_SetItemsScale(ctx); }
DECOMP_FUNC(0030F380) { decomp::exact::UIFontTable_SetByName(ctx); }
DECOMP_FUNC(0030F470) { decomp::exact::UIRoot_Dtor(ctx); }
