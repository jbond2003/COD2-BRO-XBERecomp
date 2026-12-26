// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIMenuItem_Ctor (00011BA0)
// a menu item made (the item in esi): UIMenuItem's vtable, its text (+0x10, edi) and menu (+4, ecx), the menu's flag
// from its vtable +0xa4 at +0x14, +0x15 and its hidden flag (+0x16) cleared, its four neighbours (+8 .. +0xe)
// -1; its text told (vtable +0x40, 1) when there is one, then its colour updated (+0x94), and whether it owns its
// text (+0x17) set. Returns the item
void UIMenuItem_Ctor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    W32(c.esi, 0x8290C8u);  // 00011BA0 mov dword ptr [esi], 0x8290C8
    W32(c.esi + 0x10u, c.edi);  // 00011BA6 mov [esi+0x10], edi
    W32(c.esi + 0x4u, c.ecx);  // 00011BA9 mov [esi+0x04], ecx
    c.eax = R32(c.ecx);  // 00011BAC mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xA4u), 0x00011BB4);  // 00011BAE call [eax+0xA4]
    c.ecx = 0u;  // 00011BB4 xor ecx, ecx
    W8(c.esi + 0x14u, uint8_t((c.eax & 0xFF)));  // 00011BB6 mov byte ptr [esi+0x14], al
    c.eax = c.eax | 0xFFFFFFFFu;  // 00011BB9 or eax, 0xFFFFFFFF
    ua = c.edi; ub = c.ecx;
    W8(c.esi + 0x15u, uint8_t((c.ecx & 0xFF)));  // 00011BBE mov byte ptr [esi+0x15], cl
    W8(c.esi + 0x16u, uint8_t((c.ecx & 0xFF)));  // 00011BC1 mov byte ptr [esi+0x16], cl
    W16(c.esi + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 00011BC4 mov word ptr [esi+0x08], ax
    W16(c.esi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 00011BC8 mov word ptr [esi+0x0A], ax
    W16(c.esi + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 00011BCC mov word ptr [esi+0x0C], ax
    W16(c.esi + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 00011BD0 mov word ptr [esi+0x0E], ax
    if (ua != ub) {  // 00011BD4 jz 0x00011BDF
        c.edx = R32(c.edi);  // 00011BD6 mov edx, [edi]
        Push(c, 0x1u);  // 00011BD8 push 0x01
        c.ecx = c.edi;  // 00011BDA mov ecx, edi
        CallAt(c, R32(c.edx + 0x40u), 0x00011BDF);  // 00011BDC call [edx+0x40]
    }
    c.eax = R32(c.esi);  // 00011BDF mov eax, [esi]
    c.ecx = c.esi;  // 00011BE1 mov ecx, esi
    CallAt(c, R32(c.eax + 0x94u), 0x00011BE9);  // 00011BE3 call [eax+0x94]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 00011BE9 mov cl, byte ptr [esp+0x04]
    W8(c.esi + 0x17u, uint8_t((c.ecx & 0xFF)));  // 00011BED mov byte ptr [esi+0x17], cl
    c.eax = c.esi;  // 00011BF0 mov eax, esi
    return Ret(c, 0x4);  // 00011BF2 ret 0x04
}

// UIMenuItem_DeletingDtor (00011E70)
// a menu item: its sub-element (+0x10) deleted when it owns it (+0x17)
void UIMenuItem_DeletingDtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00011E70 push esi
    c.esi = c.ecx;  // 00011E71 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x17u)));  // 00011E73 mov al, byte ptr [esi+0x17]
    ua = (c.eax & 0xFF);
    W32(c.esi, 0x8290C8u);  // 00011E78 mov dword ptr [esi], 0x8290C8
    if (ua == 0) goto loc_00011E8D;  // 00011E7E jz 0x00011E8D
    c.ecx = R32(c.esi + 0x10u);  // 00011E80 mov ecx, [esi+0x10]
    if (c.ecx == 0) goto loc_00011E8D;  // 00011E85 jz 0x00011E8D
    c.eax = R32(c.ecx);  // 00011E87 mov eax, [ecx]
    Push(c, 0x1u);  // 00011E89 push 0x01
    CallAt(c, R32(c.eax), 0x00011E8D);  // 00011E8B call [eax]
loc_00011E8D:
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00011E92 jz 0x00011E9D
        Push(c, c.esi);  // 00011E94 push esi
        CallAt(c, 0x000428D0, 0x00011E9A);  // 00011E95 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011E9A add esp, 0x04
    }
    c.eax = c.esi;  // 00011E9D mov eax, esi
    c.esi = Pop(c);  // 00011E9F pop esi
    return Ret(c, 0x4);  // 00011EA0 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011BA0) { decomp::exact::UIMenuItem_Ctor(ctx); }
DECOMP_FUNC(00011E70) { decomp::exact::UIMenuItem_DeletingDtor(ctx); }
