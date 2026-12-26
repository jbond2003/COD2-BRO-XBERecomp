// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// DialogMgr_OnButtonUp (0031F770)
// DialogMgr_OnButtonUp (thiscall; the button and the pad on the stack, ret 8): the current dialog (+0xc, when
// there is one) told first (+0x84, the pad first); then, while the contents (+0x1c) are scrolling (+0x44 bit 2), the up (4) or
// down (8) button stops that direction (bits 0 and 1) and its arrow's alpha (+0 for up, +4 for down) set to 0.5
void DialogMgr_OnButtonUp(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0031F770 push esi
    c.esi = c.ecx;  // 0031F771 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0031F773 mov eax, [esi+0x0C]
    ua = c.eax;
    Push(c, c.edi);  // 0031F778 push edi
    c.edi = R32(c.esp + 0xCu);  // 0031F779 mov edi, [esp+0x0C]
    if (int32_t(ua) < 0) goto loc_0031F79D;  // 0031F77D jl 0x0031F79D
    c.ecx = R32(c.esi + 0x4u);  // 0031F77F mov ecx, [esi+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) goto loc_0031F79D;  // 0031F786 jz 0x0031F79D
    c.edx = c.eax;  // 0031F788 mov edx, eax
    c.eax = c.ecx;  // 0031F78A mov eax, ecx
    c.ecx = R32(c.eax + c.edx * 4);  // 0031F78C mov ecx, [eax+edx*4]
    c.eax = R32(c.esp + 0x10u);  // 0031F78F mov eax, [esp+0x10]
    c.edx = R32(c.ecx);  // 0031F793 mov edx, [ecx]
    Push(c, c.edi);  // 0031F795 push edi
    Push(c, c.eax);  // 0031F796 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x0031F79D);  // 0031F797 call [edx+0x84]
loc_0031F79D:
    c.esi = R32(c.esi + 0x1Cu);  // 0031F79D mov esi, [esi+0x1C]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 0031F7A0 mov al, byte ptr [esi+0x44]
    c.ecx = 0u;  // 0031F7A3 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0031F7A5 mov cl, al
    c.ecx = c.ecx >> 2u;  // 0031F7A7 shr ecx, 0x02
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0031F7E1;  // 0031F7AD jz 0x0031F7E1
    if (c.edi == 0x4u) {  // 0031F7B2 jnz 0x0031F7CA
        c.ecx = R32(c.esi);  // 0031F7B4 mov ecx, [esi]
        SetLow8(c.eax, (c.eax & 0xFF) & 0xFEu);  // 0031F7B6 and al, 0xFE
        W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F7B8 mov byte ptr [esi+0x44], al
        c.edx = R32(c.ecx);  // 0031F7BB mov edx, [ecx]
        Push(c, 0x3F000000u);  // 0031F7BD push 0x3F000000
        CallAt(c, R32(c.edx + 0x78u), 0x0031F7C5);  // 0031F7C2 call [edx+0x78]
        c.edi = Pop(c);  // 0031F7C5 pop edi
        c.esi = Pop(c);  // 0031F7C6 pop esi
        return Ret(c, 0x8);  // 0031F7C7 ret 0x08
    }
    if (c.edi != 0x8u) goto loc_0031F7E1;  // 0031F7CD jnz 0x0031F7E1
    c.ecx = R32(c.esi + 0x4u);  // 0031F7CF mov ecx, [esi+0x04]
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 0031F7D2 and al, 0xFD
    W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031F7D4 mov byte ptr [esi+0x44], al
    c.eax = R32(c.ecx);  // 0031F7D7 mov eax, [ecx]
    Push(c, 0x3F000000u);  // 0031F7D9 push 0x3F000000
    CallAt(c, R32(c.eax + 0x78u), 0x0031F7E1);  // 0031F7DE call [eax+0x78]
loc_0031F7E1:
    c.edi = Pop(c);  // 0031F7E1 pop edi
    c.esi = Pop(c);  // 0031F7E2 pop esi
    return Ret(c, 0x8);  // 0031F7E3 ret 0x08
}

// UIFontTable_AcquireFont (00320120)
// a font of the UI's font names (0x95f7e8, 32 bytes a name; the index in edi) loaded into a font table (+4, 4 bytes
// a font): the name hashed into a fixed string in the game's frame (0x20 below the return address), its texture
// looked up (nglFindTexture), then hashed again and the font found with a reference (nglFindFontAddRef); the calls
// at the game's depth. eax the font
void UIFontTable_AcquireFont(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00320120 sub esp, 0x20
    c.eax = c.edi;  // 00320123 mov eax, edi
    Push(c, c.esi);  // 00320125 push esi
    c.eax = c.eax << 5u;  // 00320126 shl eax, 0x05
    c.esi = c.eax + 0x95F7E8u;  // 00320129 lea esi, [eax+0x95F7E8]
    Push(c, c.esi);  // 0032012F push esi
    c.ecx = c.esp + 0x8u;  // 00320130 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x00320139);  // 00320134 call 0x00011060
    c.ecx = c.esp + 0x4u;  // 00320139 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0032013D push ecx
    CallAt(c, 0x00063530, 0x00320143);  // 0032013E call 0x00063530
    c.esp = c.esp + 0x4u;  // 00320143 add esp, 0x04
    Push(c, c.esi);  // 00320146 push esi
    c.ecx = c.esp + 0x8u;  // 00320147 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x00320150);  // 0032014B call 0x00011060
    c.edx = c.esp + 0x4u;  // 00320150 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00320154 push edx
    CallAt(c, 0x000658C0, 0x0032015A);  // 00320155 call 0x000658C0
    c.ecx = R32(c.esp + 0x2Cu);  // 0032015A mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0032015E add esp, 0x04
    W32(c.ecx + c.edi * 4 + 0x4u, c.eax);  // 00320161 mov [ecx+edi*4+0x04], eax
    c.esi = Pop(c);  // 00320165 pop esi
    c.esp = c.esp + 0x20u;  // 00320166 add esp, 0x20
    return Ret(c, 0x4);  // 00320169 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031F770) { decomp::exact::DialogMgr_OnButtonUp(ctx); }
DECOMP_FUNC(00320120) { decomp::exact::UIFontTable_AcquireFont(ctx); }
