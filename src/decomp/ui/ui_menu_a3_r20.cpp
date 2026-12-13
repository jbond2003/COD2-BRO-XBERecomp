// ui / ui_menu, agent 3 round 20: small functions (0x314120, 0x314160, 0x314190, 0x314830, 0x314A70, 0x3153A0,
// 0x3154A0, 0x3200F0, 0x32D1F0, 0x32D320, 0x32E460, 0x32E4C0).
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

// UI_FadeOutHighlight (00314120): (ecx the item) the +0x44 highlight bits cleared and the item faded to 0.5 (method
// 0x78) when it is shown
void UI_FadeOutHighlight(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 00314120 mov al, byte ptr [ecx+0x44]
    c.edx = 0u;  // 00314123 xor edx, edx
    SetLow8(c.edx, (c.eax & 0xFF));  // 00314125 mov dl, al
    c.edx = c.edx >> 2u;  // 00314127 shr edx, 0x02
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0031415D;  // 0031412D jz 0x0031415D
    if (c.esi == 0x4u) {  // 00314132 jnz 0x00314146
        SetLow8(c.eax, (c.eax & 0xFF) & 0xFEu);  // 00314134 and al, 0xFE
        W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 00314136 mov byte ptr [ecx+0x44], al
        c.ecx = R32(c.ecx);  // 00314139 mov ecx, [ecx]
        c.eax = R32(c.ecx);  // 0031413B mov eax, [ecx]
        Push(c, 0x3F000000u);  // 0031413D push 0x3F000000
        CallAt(c, R32(c.eax + 0x78u), 0x00314145);  // 00314142 call [eax+0x78]
        return Ret(c);  // 00314145 ret
    }
    if (c.esi != 0x8u) goto loc_0031415D;  // 00314149 jnz 0x0031415D
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 0031414B and al, 0xFD
    W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 0031414D mov byte ptr [ecx+0x44], al
    c.ecx = R32(c.ecx + 0x4u);  // 00314150 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00314153 mov edx, [ecx]
    Push(c, 0x3F000000u);  // 00314155 push 0x3F000000
    CallAt(c, R32(c.edx + 0x78u), 0x0031415D);  // 0031415A call [edx+0x78]
loc_0031415D:
    return Ret(c);  // 0031415D ret
}

// UI_FadeInSecond (00314160): (ecx the item) bit 2 of +0x44 set and its +4 child faded to 1 (method 0x78) when it is
// shown
void UI_FadeInSecond(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 00314160 mov al, byte ptr [ecx+0x44]
    c.edx = 0u;  // 00314163 xor edx, edx
    SetLow8(c.edx, (c.eax & 0xFF));  // 00314165 mov dl, al
    c.edx = c.edx >> 2u;  // 00314167 shr edx, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 0031416D jz 0x00314181
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);  // 0031416F or al, 0x02
        W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 00314171 mov byte ptr [ecx+0x44], al
        c.ecx = R32(c.ecx + 0x4u);  // 00314174 mov ecx, [ecx+0x04]
        c.eax = R32(c.ecx);  // 00314177 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 00314179 push 0x3F800000
        CallAt(c, R32(c.eax + 0x78u), 0x00314181);  // 0031417E call [eax+0x78]
    }
    return Ret(c);  // 00314181 ret
}

// UI_FadeInFirst (00314190): (ecx the item) bit 1 of +0x44 set and its first child faded to 1 (method 0x78) when it is
// shown
void UI_FadeInFirst(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 00314190 mov al, byte ptr [ecx+0x44]
    c.edx = 0u;  // 00314193 xor edx, edx
    SetLow8(c.edx, (c.eax & 0xFF));  // 00314195 mov dl, al
    c.edx = c.edx >> 2u;  // 00314197 shr edx, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 0031419D jz 0x003141B0
        SetLow8(c.eax, (c.eax & 0xFF) | 0x1u);  // 0031419F or al, 0x01
        W8(c.ecx + 0x44u, uint8_t((c.eax & 0xFF)));  // 003141A1 mov byte ptr [ecx+0x44], al
        c.ecx = R32(c.ecx);  // 003141A4 mov ecx, [ecx]
        c.eax = R32(c.ecx);  // 003141A6 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 003141A8 push 0x3F800000
        CallAt(c, R32(c.eax + 0x78u), 0x003141B0);  // 003141AD call [eax+0x78]
    }
    return Ret(c);  // 003141B0 ret
}

// UI_HandleScrollTable (00314830): (ecx the item) by the +0x32 input byte, method 0xB0 or 0xB4 tail-called through a
// jump table
void UI_HandleScrollTable(X86Context& c) {
    c.eax = 0u;  // 00314830 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00314832 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00314835 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314876;  // 0031483A jz 0x00314876
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x32u)))));  // 0031483C movsx eax, byte ptr [ecx+0x32]
    c.eax = c.eax + 0xFFFFFFFCu;  // 00314840 add eax, 0xFFFFFFFC
    if (c.eax > 0x1Cu) goto loc_00314876;  // 00314846 jnbe 0x00314876
    c.edx = uint32_t(R8(c.eax + 0x31488Cu));  // 00314848 movzx edx, byte ptr [eax+0x31488C]
    switch (R32(c.edx * 4 + 0x314878u)) {  // 0031484F jmp [edx*4+0x314878]
    case 0x314856u: goto loc_00314856;
    case 0x31485Eu: goto loc_0031485E;
    case 0x314866u: goto loc_00314866;
    case 0x31486Eu: goto loc_0031486E;
    case 0x314876u: goto loc_00314876;
    default: return Jump(c, R32(c.edx * 4 + 0x314878u));
    }
loc_00314856:
    c.eax = R32(c.ecx);  // 00314856 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xB0u));  // 00314858 jmp [eax+0xB0]
loc_0031485E:
    c.edx = R32(c.ecx);  // 0031485E mov edx, [ecx]
    return Jump(c, R32(c.edx + 0xB4u));  // 00314860 jmp [edx+0xB4]
loc_00314866:
    c.eax = R32(c.ecx);  // 00314866 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xB8u));  // 00314868 jmp [eax+0xB8]
loc_0031486E:
    c.edx = R32(c.ecx);  // 0031486E mov edx, [ecx]
    return Jump(c, R32(c.edx + 0xBCu));  // 00314870 jmp [edx+0xBC]
loc_00314876:
    return Ret(c);  // 00314876 ret
}

// UI_HandleScroll2 (00314A70): (ecx the item) method 0xB0 or 0xB4 tail-called by the +0x2A and +0x32 input bytes
void UI_HandleScroll2(X86Context& c) {
    c.eax = 0u;  // 00314A70 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 00314A72 mov al, byte ptr [ecx+0x2A]
    c.eax = c.eax >> 7u;  // 00314A75 shr eax, 0x07
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00314A97;  // 00314A7A jz 0x00314A97
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x32u)));  // 00314A7C mov al, byte ptr [ecx+0x32]
    if ((c.eax & 0xFF) == 0x4u) {  // 00314A81 jnz 0x00314A8B
        c.edx = R32(c.ecx);  // 00314A83 mov edx, [ecx]
        return Jump(c, R32(c.edx + 0xB0u));  // 00314A85 jmp [edx+0xB0]
    }
    if ((c.eax & 0xFF) != 0x8u) goto loc_00314A97;  // 00314A8D jnz 0x00314A97
    c.eax = R32(c.ecx);  // 00314A8F mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xB4u));  // 00314A91 jmp [eax+0xB4]
loc_00314A97:
    return Ret(c);  // 00314A97 ret
}

// UI_GetFontGlyph (003153A0): (ret 4) R_FindFont on 0x82D248 and the entry at the argument's index in it; 0 when none
void UI_GetFontGlyph(X86Context& c) {
    Push(c, 0x0u);  // 003153A0 push 0x00
    c.eax = 0x82D248u;  // 003153A2 mov eax, 0x82D248
    CallAt(c, 0x0030F2B0, 0x003153AC);  // 003153A7 call 0x0030F2B0
    if (c.eax == 0x7u) goto loc_003153C1;  // 003153AF jz 0x003153C1
    if (c.eax == 0x8u) goto loc_003153C1;  // 003153B4 jz 0x003153C1
    c.ecx = R32(c.esp + 0x4u);  // 003153B6 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx + c.eax * 4 + 0x4u);  // 003153BA mov eax, [ecx+eax*4+0x04]
    return Ret(c, 0x4);  // 003153BE ret 0x04
loc_003153C1:
    c.eax = 0u;  // 003153C1 xor eax, eax
    return Ret(c, 0x4);  // 003153C3 ret 0x04
}

// UI_UpdateLoadingIcon (003154A0): SCR_UpdateLoadingIcon called with 0
void UI_UpdateLoadingIcon(X86Context& c) {
    Push(c, 0x0u);  // 003154A0 push 0x00
    CallAt(c, 0x002960A0, 0x003154A7);  // 003154A2 call 0x002960A0
    c.ecx = Pop(c);  // 003154A7 pop ecx
    return Ret(c);  // 003154A8 ret
}

// UI_CreateMenuPanel (003200F0): (edi the owner) a 0x64-byte panel allocated (Z_Malloc) and built (0x31A020) into +0x20
void UI_CreateMenuPanel(X86Context& c) {
    Push(c, 0x64u);  // 003200F0 push 0x64
    CallAt(c, 0x00042C10, 0x003200F7);  // 003200F2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 003200F7 add esp, 0x04
    if (c.eax != 0) {  // 003200FC jz 0x0032010B
        Push(c, c.esi);  // 003200FE push esi
        c.esi = c.eax;  // 003200FF mov esi, eax
        CallAt(c, 0x0031A020, 0x00320106);  // 00320101 call 0x0031A020
        c.esi = Pop(c);  // 00320106 pop esi
        W32(c.edi + 0x20u, c.eax);  // 00320107 mov [edi+0x20], eax
        return Ret(c);  // 0032010A ret
    }
    c.eax = 0u;  // 0032010B xor eax, eax
    W32(c.edi + 0x20u, c.eax);  // 0032010D mov [edi+0x20], eax
    return Ret(c);  // 00320110 ret
}

// UI_Call324E40 (0032D1F0): 0x324E40 called with ebx 0
void UI_Call324E40(X86Context& c) {
    Push(c, c.ebx);  // 0032D1F0 push ebx
    Push(c, c.eax);  // 0032D1F1 push eax
    c.ebx = 0u;  // 0032D1F2 xor ebx, ebx
    CallAt(c, 0x00324E40, 0x0032D1F9);  // 0032D1F4 call 0x00324E40
    c.ebx = Pop(c);  // 0032D1F9 pop ebx
    return Ret(c);  // 0032D1FA ret
}

// UI_ResetMenuState (0032D320): (eax the menu) 0x32CF50 on +0x1C and +0x3C0..+0x3C8 cleared
void UI_ResetMenuState(X86Context& c) {
    Push(c, c.esi);  // 0032D320 push esi
    Push(c, c.edi);  // 0032D321 push edi
    c.edi = c.eax;  // 0032D322 mov edi, eax
    c.esi = c.edi + 0x1Cu;  // 0032D324 lea esi, [edi+0x1C]
    CallAt(c, 0x0032CF50, 0x0032D32C);  // 0032D327 call 0x0032CF50
    c.edi = c.edi + 0x3C0u;  // 0032D32C add edi, 0x3C0
    c.eax = 0u;  // 0032D332 xor eax, eax
    W32(c.edi, c.eax);  // 0032D334 mov [edi], eax
    W32(c.edi + 0x4u, c.eax);  // 0032D336 mov [edi+0x04], eax
    W32(c.edi + 0x8u, c.eax);  // 0032D339 mov [edi+0x08], eax
    c.edi = Pop(c);  // 0032D33C pop edi
    c.esi = Pop(c);  // 0032D33D pop esi
    return Ret(c);  // 0032D33E ret
}

// UI_SetZoneString (0032E460): (ret 0xC) the zone found by the name's hash (Zone_FindByHash) and its string assigned
void UI_SetZoneString(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 0032E460 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0032E466 jz 0x0032E46D
        c.eax = c.eax + 0x6u;  // 0032E468 add eax, 0x06
        goto loc_0032E46F;  // 0032E46B jmp 0x0032E46F
    }
    c.eax = 0u;  // 0032E46D xor eax, eax
loc_0032E46F:
    ua = c.eax;
    Push(c, c.esi);  // 0032E471 push esi
    Push(c, c.edi);  // 0032E472 push edi
    c.edi = R32(0x95F5D8u);  // 0032E473 mov edi, [0x0095F5D8]
    c.esi = c.eax;  // 0032E479 mov esi, eax
    if (ua == 0) goto loc_0032E49A;  // 0032E47B jz 0x0032E49A
    CallAt(c, 0x00024440, 0x0032E482);  // 0032E47D call 0x00024440
    Push(c, c.eax);  // 0032E482 push eax
    c.eax = c.edi;  // 0032E483 mov eax, edi
    CallAt(c, 0x002984F0, 0x0032E48A);  // 0032E485 call 0x002984F0
    if (c.eax == 0) goto loc_0032E49A;  // 0032E48C jz 0x0032E49A
    c.esi = R32(c.eax + 0x8u);  // 0032E48E mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032E49A;  // 0032E493 jnz 0x0032E49A
    c.esi = 0x8379B4u;  // 0032E495 mov esi, 0x8379B4
loc_0032E49A:
    c.eax = R32(c.esp + 0xCu);  // 0032E49A mov eax, [esp+0x0C]
    c.ecx = R32(c.eax + 0x20u);  // 0032E49E mov ecx, [eax+0x20]
    c.edx = R32(c.esp + 0x10u);  // 0032E4A1 mov edx, [esp+0x10]
    Push(c, c.esi);  // 0032E4A5 push esi
    c.ecx = c.ecx + c.edx * 4;  // 0032E4A6 lea ecx, [ecx+edx*4]
    CallAt(c, 0x0011DD20, 0x0032E4AE);  // 0032E4A9 call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0032E4AE lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0032E4B7);  // 0032E4B2 call 0x0011D640
    c.edi = Pop(c);  // 0032E4B7 pop edi
    c.esi = Pop(c);  // 0032E4B8 pop esi
    return Ret(c, 0xC);  // 0032E4B9 ret 0x0C
}

// UI_SetZoneText (0032E4C0): (ret 4) the zone found by the name's hash (Zone_FindByHash), its string assigned and given
// to the display
void UI_SetZoneText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032E4C0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0032E4C6 jz 0x0032E4CD
        c.eax = c.eax + 0x6u;  // 0032E4C8 add eax, 0x06
        goto loc_0032E4CF;  // 0032E4CB jmp 0x0032E4CF
    }
    c.eax = 0u;  // 0032E4CD xor eax, eax
loc_0032E4CF:
    ua = c.eax;
    Push(c, c.esi);  // 0032E4D1 push esi
    Push(c, c.edi);  // 0032E4D2 push edi
    c.edi = R32(0x95F5D8u);  // 0032E4D3 mov edi, [0x0095F5D8]
    c.esi = c.eax;  // 0032E4D9 mov esi, eax
    if (ua == 0) goto loc_0032E4FA;  // 0032E4DB jz 0x0032E4FA
    CallAt(c, 0x00024440, 0x0032E4E2);  // 0032E4DD call 0x00024440
    Push(c, c.eax);  // 0032E4E2 push eax
    c.eax = c.edi;  // 0032E4E3 mov eax, edi
    CallAt(c, 0x002984F0, 0x0032E4EA);  // 0032E4E5 call 0x002984F0
    if (c.eax == 0) goto loc_0032E4FA;  // 0032E4EC jz 0x0032E4FA
    c.esi = R32(c.eax + 0x8u);  // 0032E4EE mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032E4FA;  // 0032E4F3 jnz 0x0032E4FA
    c.esi = 0x8379B4u;  // 0032E4F5 mov esi, 0x8379B4
loc_0032E4FA:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x1Cu)))));  // 0032E4FA movsx eax, word ptr [ebx+0x1C]
    c.ecx = R32(c.ebx + 0x20u);  // 0032E4FE mov ecx, [ebx+0x20]
    Push(c, c.esi);  // 0032E501 push esi
    c.ecx = c.ecx + c.eax * 4;  // 0032E502 lea ecx, [ecx+eax*4]
    CallAt(c, 0x0011DD20, 0x0032E50A);  // 0032E505 call 0x0011DD20
    ua = uint32_t(R16(c.ebx + 0x1Cu)); ub = 0x0u;
    c.edi = Pop(c);  // 0032E50F pop edi
    c.esi = Pop(c);  // 0032E510 pop esi
    if (ua != ub) goto loc_0032E52C;  // 0032E511 jnz 0x0032E52C
    c.eax = R32(c.ebx + 0x20u);  // 0032E513 mov eax, [ebx+0x20]
    c.eax = R32(c.eax);  // 0032E516 mov eax, [eax]
    if (c.eax != 0) {  // 0032E51A jz 0x0032E521
        c.eax = c.eax + 0x6u;  // 0032E51C add eax, 0x06
        goto loc_0032E523;  // 0032E51F jmp 0x0032E523
    }
    c.eax = 0u;  // 0032E521 xor eax, eax
loc_0032E523:
    c.ecx = R32(c.ebx + 0x10u);  // 0032E523 mov ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0032E526 mov edx, [ecx]
    Push(c, c.eax);  // 0032E528 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0032E52C);  // 0032E529 call [edx+0x78]
loc_0032E52C:
    W16(c.ebx + 0x1Cu, uint16_t(uint32_t(R16(c.ebx + 0x1Cu)) + 1u));  // 0032E52C inc word ptr [ebx+0x1C]
    c.ecx = c.esp + 0x4u;  // 0032E530 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0032E539);  // 0032E534 call 0x0011D640
    return Ret(c, 0x4);  // 0032E539 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00314120) { decomp::UI_FadeOutHighlight(ctx); }
DECOMP_FUNC(00314160) { decomp::UI_FadeInSecond(ctx); }
DECOMP_FUNC(00314190) { decomp::UI_FadeInFirst(ctx); }
DECOMP_FUNC(00314830) { decomp::UI_HandleScrollTable(ctx); }
DECOMP_FUNC(00314A70) { decomp::UI_HandleScroll2(ctx); }
DECOMP_FUNC(003153A0) { decomp::UI_GetFontGlyph(ctx); }
DECOMP_FUNC(003154A0) { decomp::UI_UpdateLoadingIcon(ctx); }
DECOMP_FUNC(003200F0) { decomp::UI_CreateMenuPanel(ctx); }
DECOMP_FUNC(0032D1F0) { decomp::UI_Call324E40(ctx); }
DECOMP_FUNC(0032D320) { decomp::UI_ResetMenuState(ctx); }
DECOMP_FUNC(0032E460) { decomp::UI_SetZoneString(ctx); }
DECOMP_FUNC(0032E4C0) { decomp::UI_SetZoneText(ctx); }
