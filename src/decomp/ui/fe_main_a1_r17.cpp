// ui / fe_main, agent 1 round 17: the front end's small methods (element, text, picture and menu item accessors,
// the menu items' forwards to their element, and the menus' select and back handlers), drafted by
// tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the instruction it
// comes from): the same registers, pushes and return addresses as the game. Named from their vtables and callees.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// UIElement_SetFlagBit1 (000112C0): (ecx the element; on, ret 4) bit 1 of the flag byte +0x10 set or cleared
void UIElement_SetFlagBit1(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 000112C0 mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 000112C6 mov al, byte ptr [ecx+0x10]
    if (ua != 0) {  // 000112C9 jz 0x000112D3
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);  // 000112CB or al, 0x02
        W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 000112CD mov byte ptr [ecx+0x10], al
        return Ret(c, 0x4);  // 000112D0 ret 0x04
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 000112D3 and al, 0xFD
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 000112D5 mov byte ptr [ecx+0x10], al
    return Ret(c, 0x4);  // 000112D8 ret 0x04
}

// UIElement_ClearFlagBit0 (000112E0): (ecx the element) bit 0 of the flag byte +0x10 cleared
void UIElement_ClearFlagBit0(X86Context& c) {
    W8(c.ecx + 0x10u, uint8_t(uint32_t(R8(c.ecx + 0x10u)) & 0xFEu));  // 000112E0 and byte ptr [ecx+0x10], 0xFE
    return Ret(c);  // 000112E4 ret
}

// UIElement_HasFlagBit4Or5 (00011310): (ecx the element) 1 when bit 4 or bit 5 of the sign-extended flag byte +0x10 is set, else 0
void UIElement_HasFlagBit4Or5(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x10u)))));  // 00011310 movsx eax, byte ptr [ecx+0x10]
    c.ecx = c.eax;  // 00011314 mov ecx, eax
    c.ecx = c.ecx >> 4u;  // 00011316 shr ecx, 0x04
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_00011328;  // 0001131C jnz 0x00011328
    c.eax = c.eax >> 5u;  // 0001131E shr eax, 0x05
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_00011328;  // 00011323 jnz 0x00011328
    c.eax = 0u;  // 00011325 xor eax, eax
    return Ret(c);  // 00011327 ret
loc_00011328:
    c.eax = 0x1u;  // 00011328 mov eax, 0x01
    return Ret(c);  // 0001132D ret
}

// UIElement_BaseDeletingDtor (00011360): (ecx the element; flags, ret 4) the vtable set back to UIElement's (0x829244) and, with bit 0 of flags, the element freed (Z_Free); returns the element
void UIElement_BaseDeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00011365 push esi
    c.esi = c.ecx;  // 00011366 mov esi, ecx
    W32(c.esi, 0x829244u);  // 00011368 mov dword ptr [esi], 0x829244
    if ((ua & ub) != 0) {  // 0001136E jz 0x00011379
        Push(c, c.esi);  // 00011370 push esi
        CallAt(c, 0x000428D0, 0x00011376);  // 00011371 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011376 add esp, 0x04
    }
    c.eax = c.esi;  // 00011379 mov eax, esi
    c.esi = Pop(c);  // 0001137B pop esi
    return Ret(c, 0x4);  // 0001137C ret 0x04
}

// ReturnFalse_113B0 (000113B0): al 0 (a shared vtable entry of UI elements and particle components)
void ReturnFalse_113B0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 000113B0 xor al, al
    return Ret(c);  // 000113B2 ret
}

// UITextBase_SetFlagBit2 (000113D0): (ecx the text; on, ret 4) bit 2 of the flag byte +0x5C set or cleared
void UITextBase_SetFlagBit2(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 000113D0 mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5Cu)));  // 000113D6 mov al, byte ptr [ecx+0x5C]
    if (ua != 0) {  // 000113D9 jz 0x000113E3
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 000113DB or al, 0x04
        W8(c.ecx + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 000113DD mov byte ptr [ecx+0x5C], al
        return Ret(c, 0x4);  // 000113E0 ret 0x04
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFBu);  // 000113E3 and al, 0xFB
    W8(c.ecx + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 000113E5 mov byte ptr [ecx+0x5C], al
    return Ret(c, 0x4);  // 000113E8 ret 0x04
}

// UITextBase_SetOffset (00011470): (ecx the text; x, y floats, ret 8) the offset vector +0x44 set to (x, y, 0)
void UITextBase_SetOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00011470 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00011473 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00011479 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0001147E movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.esp);  // 00011484 mov eax, [esp]
    c.ecx = c.ecx + 0x44u;  // 00011487 add ecx, 0x44
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0001148A movss [esp+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 00011490 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x4u);  // 00011493 mov edx, [esp+0x04]
    W32(c.ecx, c.eax);  // 00011497 mov [ecx], eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00011499 movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 0001149F mov eax, [esp+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 000114A3 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 000114A6 mov [ecx+0x08], eax
    c.esp = c.esp + 0xCu;  // 000114A9 add esp, 0x0C
    return Ret(c, 0x8);  // 000114AC ret 0x08
}

// UITextBase_MoveBy (000114F0): (ecx the text; dx, dy, dz floats, ret 0xC) each added to the position vector +0x20, +0x24, +0x28
void UITextBase_MoveBy(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 000114F0 movss xmm0, dword ptr [ecx+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 000114F5 addss xmm0, [esp+0x04]
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 000114FB movss [ecx+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00011500 movss xmm0, dword ptr [esp+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x24u));  // 00011506 addss xmm0, [ecx+0x24]
    W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 0001150B movss [ecx+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00011510 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x28u));  // 00011516 addss xmm0, [ecx+0x28]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 0001151B movss [ecx+0x28], xmm0
    return Ret(c, 0xC);  // 00011520 ret 0x0C
}

// UITextBase_SetField30 (00011590): (ecx the text; a float, ret 4) +0x30 set
void UITextBase_SetField30(X86Context& c) {
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00011590 movss xmm0, dword ptr [esp+0x04]
    W32(c.ecx + 0x30u, c.xmm[0].u[0]);  // 00011596 movss [ecx+0x30], xmm0
    return Ret(c, 0x4);  // 0001159B ret 0x04
}

// UITextBase_GetField3C (00011620): (ecx the text) the float +0x3C on st0
void UITextBase_GetField3C(X86Context& c) {
    x87_push(c, double(F(c.ecx + 0x3Cu)));  // 00011620 fld [ecx+0x3C]
    return Ret(c);  // 00011623 ret
}

// UITextBase_GetFlagBit2 (00011630): (ecx the text) bit 2 of the flag byte +0x5C (eax 0 or 1)
void UITextBase_GetFlagBit2(X86Context& c) {
    c.eax = 0u;  // 00011630 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5Cu)));  // 00011632 mov al, byte ptr [ecx+0x5C]
    c.eax = c.eax >> 2u;  // 00011635 shr eax, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 00011638 and al, 0x01
    return Ret(c);  // 0001163A ret
}

// UITextBase_GetFlags (00011660): (ecx the text) the flag byte +0x5C sign-extended
void UITextBase_GetFlags(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x5Cu)))));  // 00011660 movsx eax, byte ptr [ecx+0x5C]
    return Ret(c);  // 00011664 ret
}

// UITextBase_GetFlags30 (00011670): (ecx the text) bits 4 and 5 of the flag byte +0x5C
void UITextBase_GetFlags30(X86Context& c) {
    c.eax = 0u;  // 00011670 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5Cu)));  // 00011672 mov al, byte ptr [ecx+0x5C]
    c.eax = c.eax & 0x30u;  // 00011675 and eax, 0x30
    return Ret(c);  // 00011678 ret
}

// UITextBase_GetFlagsC0 (00011680): (ecx the text) bits 6 and 7 of the flag byte +0x5C
void UITextBase_GetFlagsC0(X86Context& c) {
    c.eax = 0u;  // 00011680 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x5Cu)));  // 00011682 mov al, byte ptr [ecx+0x5C]
    c.eax = c.eax & 0xC0u;  // 00011685 and eax, 0xC0
    return Ret(c);  // 0001168A ret
}

// UITextBase_GetZeroVector (000116E0): (out, ret 4) the three floats at out set to 0
void UITextBase_GetZeroVector(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000116E0 mov eax, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 000116E4 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 000116E7 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000116EB movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000116F0 movss [eax+0x08], xmm0
    return Ret(c, 0x4);  // 000116F5 ret 0x04
}

// UIText_GetLineCapacity (00011770): (ecx the text) its line count +0x7C (UIText_AllocLines)
void UIText_GetLineCapacity(X86Context& c) {
    c.eax = R32(c.ecx + 0x7Cu);  // 00011770 mov eax, [ecx+0x7C]
    return Ret(c);  // 00011773 ret
}

// UIText_GetField74 (00011780): (ecx the text) +0x74
void UIText_GetField74(X86Context& c) {
    c.eax = R32(c.ecx + 0x74u);  // 00011780 mov eax, [ecx+0x74]
    return Ret(c);  // 00011783 ret
}

// UIText_CallE4All (00011790): (ecx the text) its vtable +0xE4 with -1
void UIText_CallE4All(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011790 mov eax, [ecx]
    Push(c, 0xFFFFFFFFu);  // 00011792 push 0xFFFFFFFF
    CallAt(c, R32(c.eax + 0xE4u), 0x0001179A);  // 00011794 call [eax+0xE4]
    return Ret(c);  // 0001179A ret
}

// UIText_SetField60 (000118D0): (ecx the text; value, ret 4) +0x60 set
void UIText_SetField60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000118D0 mov eax, [esp+0x04]
    W32(c.ecx + 0x60u, c.eax);  // 000118D4 mov [ecx+0x60], eax
    return Ret(c, 0x4);  // 000118D7 ret 0x04
}

// UIText_SetField74 (000118E0): (ecx the text; value, ret 4) +0x74 set
void UIText_SetField74(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000118E0 mov eax, [esp+0x04]
    W32(c.ecx + 0x74u, c.eax);  // 000118E4 mov [ecx+0x74], eax
    return Ret(c, 0x4);  // 000118E7 ret 0x04
}

// UIText_GetSize (000118F0): (ecx the text; out a, out b, ret 8) +0x2C and +0x30 written out
void UIText_GetSize(X86Context& c) {
    c.eax = R32(c.ecx + 0x2Cu);  // 000118F0 mov eax, [ecx+0x2C]
    c.edx = R32(c.esp + 0x4u);  // 000118F3 mov edx, [esp+0x04]
    W32(c.edx, c.eax);  // 000118F7 mov [edx], eax
    c.eax = R32(c.ecx + 0x30u);  // 000118F9 mov eax, [ecx+0x30]
    c.ecx = R32(c.esp + 0x8u);  // 000118FC mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 00011900 mov [ecx], eax
    return Ret(c, 0x8);  // 00011902 ret 0x08
}

// UIText_SetByte96 (00011910): (ecx the text; value, ret 4) the byte +0x96 set
void UIText_SetByte96(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00011910 mov al, byte ptr [esp+0x04]
    W8(c.ecx + 0x96u, uint8_t((c.eax & 0xFF)));  // 00011914 mov byte ptr [ecx+0x96], al
    return Ret(c, 0x4);  // 0001191A ret 0x04
}

// UIElement_SetRectAtPos (00011960): (ecx the element; a, b, c, ret 0xC) its vtable +0x50 with its position (+0x14, +0x18), a, b and c
void UIElement_SetRectAtPos(X86Context& c) {
    c.edx = R32(c.esp + 0xCu);  // 00011960 mov edx, [esp+0x0C]
    c.eax = R32(c.ecx);  // 00011964 mov eax, [ecx]
    Push(c, c.edx);  // 00011966 push edx
    c.edx = R32(c.esp + 0xCu);  // 00011967 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0001196B push edx
    c.edx = R32(c.esp + 0xCu);  // 0001196C mov edx, [esp+0x0C]
    Push(c, c.edx);  // 00011970 push edx
    c.edx = R32(c.ecx + 0x18u);  // 00011971 mov edx, [ecx+0x18]
    Push(c, c.edx);  // 00011974 push edx
    c.edx = R32(c.ecx + 0x14u);  // 00011975 mov edx, [ecx+0x14]
    Push(c, c.edx);  // 00011978 push edx
    CallAt(c, R32(c.eax + 0x50u), 0x0001197C);  // 00011979 call [eax+0x50]
    return Ret(c, 0xC);  // 0001197C ret 0x0C
}

// UIElement_SetRectSquare (00011980): (ecx the element; a, b, c, d, ret 0x10) its vtable +0x50 with a, b, c, c and d
void UIElement_SetRectSquare(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00011980 mov eax, [esp+0x10]
    c.edx = R32(c.ecx);  // 00011984 mov edx, [ecx]
    Push(c, c.eax);  // 00011986 push eax
    c.eax = R32(c.esp + 0x10u);  // 00011987 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0001198B push eax
    Push(c, c.eax);  // 0001198C push eax
    c.eax = R32(c.esp + 0x14u);  // 0001198D mov eax, [esp+0x14]
    Push(c, c.eax);  // 00011991 push eax
    c.eax = R32(c.esp + 0x14u);  // 00011992 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00011996 push eax
    CallAt(c, R32(c.edx + 0x50u), 0x0001199A);  // 00011997 call [edx+0x50]
    return Ret(c, 0x10);  // 0001199A ret 0x10
}

// UIElement_SetScaleUniform (000119A0): (ecx the element; s, ret 4) its vtable +0x60 with s and s
void UIElement_SetScaleUniform(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000119A0 mov eax, [esp+0x04]
    c.edx = R32(c.ecx);  // 000119A4 mov edx, [ecx]
    Push(c, c.eax);  // 000119A6 push eax
    Push(c, c.eax);  // 000119A7 push eax
    CallAt(c, R32(c.edx + 0x60u), 0x000119AB);  // 000119A8 call [edx+0x60]
    return Ret(c, 0x4);  // 000119AB ret 0x04
}

// UIPicture_SetQuadUVs (000119B0): (ecx the picture; quad index, u array, v array, ret 0xC) the quad (+0x20)[index] given the uvs (UIQuad_SetVertexUVs, eax u, ecx v)
void UIPicture_SetQuadUVs(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 000119B0 mov eax, [ecx+0x20]
    c.ecx = R32(c.esp + 0x4u);  // 000119B3 mov ecx, [esp+0x04]
    c.edx = R32(c.eax + c.ecx * 4);  // 000119B7 mov edx, [eax+ecx*4]
    c.ecx = R32(c.esp + 0xCu);  // 000119BA mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 000119BE mov eax, [esp+0x08]
    Push(c, c.edx);  // 000119C2 push edx
    CallAt(c, 0x00310520, 0x000119C8);  // 000119C3 call 0x00310520
    return Ret(c, 0xC);  // 000119C8 ret 0x0C
}

// UIElement_GetPosition (00011A00): (ecx the element; out x, out y, ret 8) +0x14 and +0x18 written out
void UIElement_GetPosition(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00011A00 mov eax, [ecx+0x14]
    c.edx = R32(c.esp + 0x4u);  // 00011A03 mov edx, [esp+0x04]
    W32(c.edx, c.eax);  // 00011A07 mov [edx], eax
    c.eax = R32(c.ecx + 0x18u);  // 00011A09 mov eax, [ecx+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 00011A0C mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 00011A10 mov [ecx], eax
    return Ret(c, 0x8);  // 00011A12 ret 0x08
}

// UIPicture_GetFirstQuadA0 (00011A40): (ecx the picture) the first quad's (+0x20)[0] +0xA0
void UIPicture_GetFirstQuadA0(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 00011A40 mov eax, [ecx+0x20]
    c.ecx = R32(c.eax);  // 00011A43 mov ecx, [eax]
    c.eax = R32(c.ecx + 0xA0u);  // 00011A45 mov eax, [ecx+0xA0]
    return Ret(c);  // 00011A4B ret
}

// UIPictureEx_CopyFrom (00011AF0): (ecx the picture; the source, ret 4) UIPicture_CopyFrom, then the vector +0x40 copied too
void UIPictureEx_CopyFrom(X86Context& c) {
    Push(c, c.esi);  // 00011AF0 push esi
    Push(c, c.edi);  // 00011AF1 push edi
    c.edi = R32(c.esp + 0xCu);  // 00011AF2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00011AF6 push edi
    c.esi = c.ecx;  // 00011AF7 mov esi, ecx
    CallAt(c, 0x00316F40, 0x00011AFE);  // 00011AF9 call 0x00316F40
    c.edi = c.edi + 0x40u;  // 00011AFE add edi, 0x40
    c.eax = R32(c.edi);  // 00011B01 mov eax, [edi]
    c.esi = c.esi + 0x40u;  // 00011B03 add esi, 0x40
    W32(c.esi, c.eax);  // 00011B06 mov [esi], eax
    c.ecx = R32(c.edi + 0x4u);  // 00011B08 mov ecx, [edi+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 00011B0B mov [esi+0x04], ecx
    c.edx = R32(c.edi + 0x8u);  // 00011B0E mov edx, [edi+0x08]
    c.edi = Pop(c);  // 00011B11 pop edi
    W32(c.esi + 0x8u, c.edx);  // 00011B12 mov [esi+0x08], edx
    c.esi = Pop(c);  // 00011B15 pop esi
    return Ret(c, 0x4);  // 00011B16 ret 0x04
}

// UIPictureEx_SetVec40 (00011B20): (ecx the picture; x, y, z, ret 0xC) the vector +0x40 set
void UIPictureEx_SetVec40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00011B20 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 00011B24 mov edx, [esp+0x08]
    c.ecx = c.ecx + 0x40u;  // 00011B28 add ecx, 0x40
    W32(c.ecx, c.eax);  // 00011B2B mov [ecx], eax
    c.eax = R32(c.esp + 0xCu);  // 00011B2D mov eax, [esp+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 00011B31 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00011B34 mov [ecx+0x08], eax
    return Ret(c, 0xC);  // 00011B37 ret 0x0C
}

// UIPictureEx_GetVec40 (00011B40): (ecx the picture; out, ret 4) the vector +0x40 copied to out
void UIPictureEx_GetVec40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00011B40 mov eax, [esp+0x04]
    c.ecx = c.ecx + 0x40u;  // 00011B44 add ecx, 0x40
    Push(c, c.esi);  // 00011B47 push esi
    c.esi = R32(c.ecx);  // 00011B48 mov esi, [ecx]
    c.edx = c.eax;  // 00011B4A mov edx, eax
    W32(c.edx, c.esi);  // 00011B4C mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00011B4E mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00011B51 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00011B54 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00011B57 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00011B5A pop esi
    return Ret(c, 0x4);  // 00011B5B ret 0x04
}

// UIMenuItem_ElementCallE0 (00011C20): (ecx the item) its element's (+0x10) vtable +0xE0 with 0
void UIMenuItem_ElementCallE0(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011C20 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011C23 mov eax, [ecx]
    Push(c, 0x0u);  // 00011C25 push 0x00
    CallAt(c, R32(c.eax + 0xE0u), 0x00011C2D);  // 00011C27 call [eax+0xE0]
    return Ret(c);  // 00011C2D ret
}

// UIMenuItem_Forward34 (00011C30): (ecx the item) jumps to its element's (+0x10) vtable +0x34 with the same arguments
void UIMenuItem_Forward34(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011C30 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011C33 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x34u));  // 00011C35 jmp [eax+0x34]
}

// UIMenuItem_Forward20 (00011C50): (ecx the item) jumps to its element's (+0x10) vtable +0x20
void UIMenuItem_Forward20(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011C50 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011C53 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x20u));  // 00011C55 jmp [eax+0x20]
}

// UIMenuItem_SetText (00011C80): (ecx the item; a script string, ret 4) its element's (+0x10) vtable +0x78 with the string's text (+6) or 0, then the string released (ScriptString_Release)
void UIMenuItem_SetText(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00011C80 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 00011C86 jz 0x00011CA0
        c.ecx = R32(c.ecx + 0x10u);  // 00011C88 mov ecx, [ecx+0x10]
        c.edx = R32(c.ecx);  // 00011C8B mov edx, [ecx]
        c.eax = c.eax + 0x6u;  // 00011C8D add eax, 0x06
        Push(c, c.eax);  // 00011C90 push eax
        CallAt(c, R32(c.edx + 0x78u), 0x00011C94);  // 00011C91 call [edx+0x78]
        c.ecx = c.esp + 0x4u;  // 00011C94 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00011C9D);  // 00011C98 call 0x0011D640
        return Ret(c, 0x4);  // 00011C9D ret 0x04
    }
    c.ecx = R32(c.ecx + 0x10u);  // 00011CA0 mov ecx, [ecx+0x10]
    c.edx = R32(c.ecx);  // 00011CA3 mov edx, [ecx]
    c.eax = 0u;  // 00011CA5 xor eax, eax
    Push(c, c.eax);  // 00011CA7 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x00011CAB);  // 00011CA8 call [edx+0x78]
    c.ecx = c.esp + 0x4u;  // 00011CAB lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x00011CB4);  // 00011CAF call 0x0011D640
    return Ret(c, 0x4);  // 00011CB4 ret 0x04
}

// UIMenuItem_ForwardEC (00011CD0): (ecx the item; three words, ret 0xC) its element's (+0x10) vtable +0xEC with a copy of the three words
void UIMenuItem_ForwardEC(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011CD0 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011CD3 mov eax, [ecx]
    Push(c, c.esi);  // 00011CD5 push esi
    c.esi = R32(c.esp + 0x8u);  // 00011CD6 mov esi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00011CDA sub esp, 0x0C
    c.edx = c.esp;  // 00011CDD mov edx, esp
    W32(c.edx, c.esi);  // 00011CDF mov [edx], esi
    c.esi = R32(c.esp + 0x18u);  // 00011CE1 mov esi, [esp+0x18]
    W32(c.edx + 0x4u, c.esi);  // 00011CE5 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x1Cu);  // 00011CE8 mov esi, [esp+0x1C]
    W32(c.edx + 0x8u, c.esi);  // 00011CEC mov [edx+0x08], esi
    CallAt(c, R32(c.eax + 0xECu), 0x00011CF5);  // 00011CEF call [eax+0xEC]
    c.esi = Pop(c);  // 00011CF5 pop esi
    return Ret(c, 0xC);  // 00011CF6 ret 0x0C
}

// UIMenuItem_Forward4C (00011D00): (ecx the item) jumps to its element's (+0x10) vtable +0x4C
void UIMenuItem_Forward4C(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D00 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D03 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x4Cu));  // 00011D05 jmp [eax+0x4C]
}

// UIMenuItem_Forward50 (00011D10): (ecx the item) jumps to its element's (+0x10) vtable +0x50
void UIMenuItem_Forward50(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D10 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D13 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x50u));  // 00011D15 jmp [eax+0x50]
}

// UIMenuItem_ForwardE4 (00011D20): (ecx the item) jumps to its element's (+0x10) vtable +0xE4
void UIMenuItem_ForwardE4(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D20 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D23 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xE4u));  // 00011D25 jmp [eax+0xE4]
}

// UIMenuItem_ForwardF0 (00011D40): (ecx the item) jumps to its element's (+0x10) vtable +0xF0
void UIMenuItem_ForwardF0(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D40 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D43 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xF0u));  // 00011D45 jmp [eax+0xF0]
}

// UIMenuItem_ForwardF4 (00011D50): (ecx the item) jumps to its element's (+0x10) vtable +0xF4
void UIMenuItem_ForwardF4(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D50 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D53 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xF4u));  // 00011D55 jmp [eax+0xF4]
}

// UIMenuItem_Forward1C (00011D90): (ecx the item) jumps to its element's (+0x10) vtable +0x1C
void UIMenuItem_Forward1C(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011D90 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011D93 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x1Cu));  // 00011D95 jmp [eax+0x1C]
}

// UIMenuItem_ForwardA0 (00011DA0): (ecx the item; out, ret 4) its element's (+0x10) vtable +0xA0 with out; returns out
void UIMenuItem_ForwardA0(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011DA0 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011DA3 mov eax, [ecx]
    Push(c, c.esi);  // 00011DA5 push esi
    c.esi = R32(c.esp + 0x8u);  // 00011DA6 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00011DAA push esi
    CallAt(c, R32(c.eax + 0xA0u), 0x00011DB1);  // 00011DAB call [eax+0xA0]
    c.eax = c.esi;  // 00011DB1 mov eax, esi
    c.esi = Pop(c);  // 00011DB3 pop esi
    return Ret(c, 0x4);  // 00011DB4 ret 0x04
}

// UIMenuItem_ForwardD0 (00011DC0): (ecx the item) jumps to its element's (+0x10) vtable +0xD0
void UIMenuItem_ForwardD0(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011DC0 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011DC3 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xD0u));  // 00011DC5 jmp [eax+0xD0]
}

// UIMenuItem_ForwardC4 (00011DF0): (ecx the item) jumps to its element's (+0x10) vtable +0xC4
void UIMenuItem_ForwardC4(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011DF0 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011DF3 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xC4u));  // 00011DF5 jmp [eax+0xC4]
}

// UIMenuItem_ForwardA8 (00011E10): (ecx the item) jumps to its element's (+0x10) vtable +0xA8
void UIMenuItem_ForwardA8(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011E10 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011E13 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0xA8u));  // 00011E15 jmp [eax+0xA8]
}

// UIMenuItem_GetByte14 (00011E20): (ecx the item) the byte +0x14 in al
void UIMenuItem_GetByte14(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 00011E20 mov al, byte ptr [ecx+0x14]
    return Ret(c);  // 00011E23 ret
}

// UIMenuItem_Forward28 (00011E50): (ecx the item) jumps to its element's (+0x10) vtable +0x28
void UIMenuItem_Forward28(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011E50 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011E53 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x28u));  // 00011E55 jmp [eax+0x28]
}

// UIMenuItem_Forward118 (00011E60): (ecx the item) jumps to its element's (+0x10) vtable +0x118
void UIMenuItem_Forward118(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10u);  // 00011E60 mov ecx, [ecx+0x10]
    c.eax = R32(c.ecx);  // 00011E63 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x118u));  // 00011E65 jmp [eax+0x118]
}

// UIScreen_SetByte31 (00011EB0): (ecx the screen; value, ret 4) the byte +0x31 set
void UIScreen_SetByte31(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00011EB0 mov al, byte ptr [esp+0x04]
    W8(c.ecx + 0x31u, uint8_t((c.eax & 0xFF)));  // 00011EB4 mov byte ptr [ecx+0x31], al
    return Ret(c, 0x4);  // 00011EB7 ret 0x04
}

// UIScreen_Call24Zero (00011ED0): (ecx the screen) its vtable +0x24 with 0
void UIScreen_Call24Zero(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011ED0 mov eax, [ecx]
    Push(c, 0x0u);  // 00011ED2 push 0x00
    CallAt(c, R32(c.eax + 0x24u), 0x00011ED7);  // 00011ED4 call [eax+0x24]
    return Ret(c);  // 00011ED7 ret
}

// UIScreen_CallB0 (00011EF0): (ecx the screen; one argument, ret 4) its vtable +0xB0 called (nothing pushed)
void UIScreen_CallB0(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011EF0 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB0u), 0x00011EF8);  // 00011EF2 call [eax+0xB0]
    return Ret(c, 0x4);  // 00011EF8 ret 0x04
}

// UIScreen_CallB4 (00011F00): (ecx the screen; one argument, ret 4) its vtable +0xB4 called (nothing pushed)
void UIScreen_CallB4(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011F00 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB4u), 0x00011F08);  // 00011F02 call [eax+0xB4]
    return Ret(c, 0x4);  // 00011F08 ret 0x04
}

// UIScreen_GetShort2A (00011F40): (ecx the screen) the short +0x2A sign-extended
void UIScreen_GetShort2A(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x2Au)))));  // 00011F40 movsx eax, word ptr [ecx+0x2A]
    return Ret(c);  // 00011F44 ret
}

// UIScreen_CallB8 (00011F50): (ecx the screen; one argument, ret 4) its vtable +0xB8 called (nothing pushed)
void UIScreen_CallB8(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011F50 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB8u), 0x00011F58);  // 00011F52 call [eax+0xB8]
    return Ret(c, 0x4);  // 00011F58 ret 0x04
}

// UIScreen_CallBC (00011F60): (ecx the screen; one argument, ret 4) its vtable +0xBC called (nothing pushed)
void UIScreen_CallBC(X86Context& c) {
    c.eax = R32(c.ecx);  // 00011F60 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xBCu), 0x00011F68);  // 00011F62 call [eax+0xBC]
    return Ret(c, 0x4);  // 00011F68 ret 0x04
}

// UIToggle_SelectPrev (000126F0): (ecx the menu; ret 4) UIToggle_OnSelect (esi the menu) with 0
void UIToggle_SelectPrev(X86Context& c) {
    Push(c, c.esi);  // 000126F0 push esi
    Push(c, 0x0u);  // 000126F1 push 0x00
    c.esi = c.ecx;  // 000126F3 mov esi, ecx
    CallAt(c, 0x003139F0, 0x000126FA);  // 000126F5 call 0x003139F0
    c.esi = Pop(c);  // 000126FA pop esi
    return Ret(c, 0x4);  // 000126FB ret 0x04
}

// UIToggle_SelectNext (00012700): (ecx the menu; ret 4) UIToggle_OnSelect (esi the menu) with 1
void UIToggle_SelectNext(X86Context& c) {
    Push(c, c.esi);  // 00012700 push esi
    Push(c, 0x1u);  // 00012701 push 0x01
    c.esi = c.ecx;  // 00012703 mov esi, ecx
    CallAt(c, 0x003139F0, 0x0001270A);  // 00012705 call 0x003139F0
    c.esi = Pop(c);  // 0001270A pop esi
    return Ret(c, 0x4);  // 0001270B ret 0x04
}

// ControllerConfigMenu_ChangeValuePrev (000127A0): (ecx the menu; ret 4) ControllerConfigMenu_ChangeValue (esi the menu) with bl 0
void ControllerConfigMenu_ChangeValuePrev(X86Context& c) {
    Push(c, c.ebx);  // 000127A0 push ebx
    Push(c, c.esi);  // 000127A1 push esi
    SetLow8(c.ebx, 0u);  // 000127A2 xor bl, bl
    c.esi = c.ecx;  // 000127A4 mov esi, ecx
    CallAt(c, 0x00335FE0, 0x000127AB);  // 000127A6 call 0x00335FE0
    c.esi = Pop(c);  // 000127AB pop esi
    c.ebx = Pop(c);  // 000127AC pop ebx
    return Ret(c, 0x4);  // 000127AD ret 0x04
}

// ControllerConfigMenu_ChangeValueNext (000127B0): (ecx the menu; ret 4) ControllerConfigMenu_ChangeValue (esi the menu) with bl 1
void ControllerConfigMenu_ChangeValueNext(X86Context& c) {
    Push(c, c.ebx);  // 000127B0 push ebx
    Push(c, c.esi);  // 000127B1 push esi
    SetLow8(c.ebx, 0x1u);  // 000127B2 mov bl, 0x01
    c.esi = c.ecx;  // 000127B4 mov esi, ecx
    CallAt(c, 0x00335FE0, 0x000127BB);  // 000127B6 call 0x00335FE0
    c.esi = Pop(c);  // 000127BB pop esi
    c.ebx = Pop(c);  // 000127BC pop ebx
    return Ret(c, 0x4);  // 000127BD ret 0x04
}

// UIMenu_StepB0AndApply (00012890): (ecx the menu; ret 4) its vtable +0xB0, then the value of its source (+4, through its vtable +0x84) given to the item +0x3C (its vtable +0x90)
void UIMenu_StepB0AndApply(X86Context& c) {
    Push(c, c.ecx);  // 00012890 push ecx
    Push(c, c.esi);  // 00012891 push esi
    c.esi = c.ecx;  // 00012892 mov esi, ecx
    c.eax = R32(c.esi);  // 00012894 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xB0u), 0x0001289C);  // 00012896 call [eax+0xB0]
    c.ecx = R32(c.esi + 0x4u);  // 0001289C mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 0001289F mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 000128A1 mov edx, [ecx]
    c.eax = c.esp + 0x4u;  // 000128A3 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000128A7 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x000128AE);  // 000128A8 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 000128AE mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 000128B1 mov eax, [eax]
    c.edx = R32(c.ecx);  // 000128B3 mov edx, [ecx]
    Push(c, c.eax);  // 000128B5 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x000128BC);  // 000128B6 call [edx+0x90]
    c.esi = Pop(c);  // 000128BC pop esi
    c.ecx = Pop(c);  // 000128BD pop ecx
    return Ret(c, 0x4);  // 000128BE ret 0x04
}

// UIMenu_StepB4AndApply (000128D0): (ecx the menu; ret 4) as UIMenu_StepB0AndApply with its vtable +0xB4
void UIMenu_StepB4AndApply(X86Context& c) {
    Push(c, c.ecx);  // 000128D0 push ecx
    Push(c, c.esi);  // 000128D1 push esi
    c.esi = c.ecx;  // 000128D2 mov esi, ecx
    c.eax = R32(c.esi);  // 000128D4 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xB4u), 0x000128DC);  // 000128D6 call [eax+0xB4]
    c.ecx = R32(c.esi + 0x4u);  // 000128DC mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 000128DF mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 000128E1 mov edx, [ecx]
    c.eax = c.esp + 0x4u;  // 000128E3 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000128E7 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x000128EE);  // 000128E8 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 000128EE mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 000128F1 mov eax, [eax]
    c.edx = R32(c.ecx);  // 000128F3 mov edx, [ecx]
    Push(c, c.eax);  // 000128F5 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x000128FC);  // 000128F6 call [edx+0x90]
    c.esi = Pop(c);  // 000128FC pop esi
    c.ecx = Pop(c);  // 000128FD pop ecx
    return Ret(c, 0x4);  // 000128FE ret 0x04
}

// FE_AspectOptionPrev (00012910): (ecx the menu; ret 4) FE_AspectOptionToggle (esi the menu) with 0
void FE_AspectOptionPrev(X86Context& c) {
    Push(c, c.esi);  // 00012910 push esi
    Push(c, 0x0u);  // 00012911 push 0x00
    c.esi = c.ecx;  // 00012913 mov esi, ecx
    CallAt(c, 0x00313900, 0x0001291A);  // 00012915 call 0x00313900
    c.esi = Pop(c);  // 0001291A pop esi
    return Ret(c, 0x4);  // 0001291B ret 0x04
}

// FE_AspectOptionNext (00012920): (ecx the menu; ret 4) FE_AspectOptionToggle (esi the menu) with 1
void FE_AspectOptionNext(X86Context& c) {
    Push(c, c.esi);  // 00012920 push esi
    Push(c, 0x1u);  // 00012921 push 0x01
    c.esi = c.ecx;  // 00012923 mov esi, ecx
    CallAt(c, 0x00313900, 0x0001292A);  // 00012925 call 0x00313900
    c.esi = Pop(c);  // 0001292A pop esi
    return Ret(c, 0x4);  // 0001292B ret 0x04
}

// UIMenu_ShowScreenForChoice (00012AF0): (ecx the menu; choice, ret 4) the choice kept (+0x3C); choice 0, 1, 2 shows screen 4, 5 or 7 through the manager (+8, its vtable +0xC, jumped to); others nothing
void UIMenu_ShowScreenForChoice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00012AF0 mov eax, [esp+0x04]
    W32(c.ecx + 0x3Cu, c.eax);  // 00012AF4 mov [ecx+0x3C], eax
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00012AF7 sub eax, 0x00
    if (ua != ub) {  // 00012AFA jz 0x00012B22
        c.eax = c.eax - 1u;  // 00012AFC dec eax
        if (c.eax != 0) {  // 00012AFD jz 0x00012B12
            c.eax = c.eax - 1u;  // 00012AFF dec eax
            if (c.eax != 0) goto loc_00012B32;  // 00012B00 jnz 0x00012B32
            c.ecx = R32(c.ecx + 0x8u);  // 00012B02 mov ecx, [ecx+0x08]
            c.eax = R32(c.ecx);  // 00012B05 mov eax, [ecx]
            W32(c.esp + 0x4u, 0x7u);  // 00012B07 mov dword ptr [esp+0x04], 0x07
            return Jump(c, R32(c.eax + 0xCu));  // 00012B0F jmp [eax+0x0C]
        }
        c.ecx = R32(c.ecx + 0x8u);  // 00012B12 mov ecx, [ecx+0x08]
        c.edx = R32(c.ecx);  // 00012B15 mov edx, [ecx]
        W32(c.esp + 0x4u, 0x5u);  // 00012B17 mov dword ptr [esp+0x04], 0x05
        return Jump(c, R32(c.edx + 0xCu));  // 00012B1F jmp [edx+0x0C]
    }
    c.ecx = R32(c.ecx + 0x8u);  // 00012B22 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 00012B25 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x4u);  // 00012B27 mov dword ptr [esp+0x04], 0x04
    return Jump(c, R32(c.eax + 0xCu));  // 00012B2F jmp [eax+0x0C]
loc_00012B32:
    return Ret(c, 0x4);  // 00012B32 ret 0x04
}

// UIMenu_ShowScreen1ClearChoice (00012B40): (ecx the menu; ret 4) the choice +0x3C cleared and screen 1 shown through the manager (+8, its vtable +0xC, jumped to)
void UIMenu_ShowScreen1ClearChoice(X86Context& c) {
    W32(c.ecx + 0x3Cu, 0x0u);  // 00012B40 mov dword ptr [ecx+0x3C], 0x00
    c.ecx = R32(c.ecx + 0x8u);  // 00012B47 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 00012B4A mov eax, [ecx]
    W32(c.esp + 0x4u, 0x1u);  // 00012B4C mov dword ptr [esp+0x04], 0x01
    return Jump(c, R32(c.eax + 0xCu));  // 00012B54 jmp [eax+0x0C]
}

// AdvancedOptionsMenu_TogglePrev (00012C60): (ecx the menu; ret 4) AdvancedOptionsMenu_ToggleSelected (eax the menu) with bl 0
void AdvancedOptionsMenu_TogglePrev(X86Context& c) {
    Push(c, c.ebx);  // 00012C60 push ebx
    c.eax = c.ecx;  // 00012C61 mov eax, ecx
    SetLow8(c.ebx, 0u);  // 00012C63 xor bl, bl
    CallAt(c, 0x0031F050, 0x00012C6A);  // 00012C65 call 0x0031F050
    c.ebx = Pop(c);  // 00012C6A pop ebx
    return Ret(c, 0x4);  // 00012C6B ret 0x04
}

// AdvancedOptionsMenu_ToggleNext (00012C70): (ecx the menu; ret 4) AdvancedOptionsMenu_ToggleSelected (eax the menu) with bl 1
void AdvancedOptionsMenu_ToggleNext(X86Context& c) {
    Push(c, c.ebx);  // 00012C70 push ebx
    c.eax = c.ecx;  // 00012C71 mov eax, ecx
    SetLow8(c.ebx, 0x1u);  // 00012C73 mov bl, 0x01
    CallAt(c, 0x0031F050, 0x00012C7A);  // 00012C75 call 0x0031F050
    c.ebx = Pop(c);  // 00012C7A pop ebx
    return Ret(c, 0x4);  // 00012C7B ret 0x04
}

// UIMenu_BackOrSelectLevel (00012F20): (ecx the menu; ret 4) with +0x4C set, screen 2 shown through the manager (+8); else its +0x48 stored in the front end's (0x95F8F8) level record (+4, +0x44, +0x1AC) and screen 0x11 shown
void UIMenu_BackOrSelectLevel(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x4Cu)));  // 00012F20 mov al, byte ptr [ecx+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 00012F25 jz 0x00012F37
        c.ecx = R32(c.ecx + 0x8u);  // 00012F27 mov ecx, [ecx+0x08]
        c.eax = R32(c.ecx);  // 00012F2A mov eax, [ecx]
        W32(c.esp + 0x4u, 0x2u);  // 00012F2C mov dword ptr [esp+0x04], 0x02
        return Jump(c, R32(c.eax + 0xCu));  // 00012F34 jmp [eax+0x0C]
    }
    c.edx = R32(0x95F8F8u);  // 00012F37 mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 00012F3D mov eax, [edx+0x04]
    c.edx = R32(c.eax + 0x44u);  // 00012F40 mov edx, [eax+0x44]
    c.eax = R32(c.ecx + 0x48u);  // 00012F43 mov eax, [ecx+0x48]
    W32(c.edx + 0x1ACu, c.eax);  // 00012F46 mov [edx+0x1AC], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00012F4C mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 00012F4F mov edx, [ecx]
    W32(c.esp + 0x4u, 0x11u);  // 00012F51 mov dword ptr [esp+0x04], 0x11
    return Jump(c, R32(c.edx + 0xCu));  // 00012F59 jmp [edx+0x0C]
}

// UIMenu_ShowScreen1Unless3C (00013000): (ecx the menu; ret 4) unless +0x3C is set, screen 1 shown through the manager (+8, its vtable +0xC, jumped to)
void UIMenu_ShowScreen1Unless3C(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x3Cu)));  // 00013000 mov al, byte ptr [ecx+0x3C]
    if ((c.eax & 0xFF) == 0) {  // 00013005 jnz 0x00013017
        c.ecx = R32(c.ecx + 0x8u);  // 00013007 mov ecx, [ecx+0x08]
        c.eax = R32(c.ecx);  // 0001300A mov eax, [ecx]
        W32(c.esp + 0x4u, 0x1u);  // 0001300C mov dword ptr [esp+0x04], 0x01
        return Jump(c, R32(c.eax + 0xCu));  // 00013014 jmp [eax+0x0C]
    }
    return Ret(c, 0x4);  // 00013017 ret 0x04
}

// UIMenu_ShowScreen8 (00013040): (ecx the menu; ret 4) screen 8 shown through the manager (+8, its vtable +0xC, jumped to)
void UIMenu_ShowScreen8(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8u);  // 00013040 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 00013043 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x8u);  // 00013045 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.eax + 0xCu));  // 0001304D jmp [eax+0x0C]
}

// FE_CheckLoadStorageFalse (00013300): FE_CheckLoadStorage, then al 0
void FE_CheckLoadStorageFalse(X86Context& c) {
    CallAt(c, 0x00334B10, 0x00013305);  // 00013300 call 0x00334B10
    SetLow8(c.eax, 0u);  // 00013305 xor al, al
    return Ret(c);  // 00013307 ret
}

// SpecialMaterialsMenu_Select (00013550): (ecx the menu; item, ret 4) SpecialMaterialsMenu_HandleSelect with eax the item
void SpecialMaterialsMenu_Select(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00013550 mov eax, [esp+0x04]
    CallAt(c, 0x003330F0, 0x00013559);  // 00013554 call 0x003330F0
    return Ret(c, 0x4);  // 00013559 ret 0x04
}

// BonusViewer_BackOrClose (00013600): (ecx the menu; ret 4) with +0x40 set, BonusViewer_Close (esi the menu); else screen 0x12 shown through the manager (+8, its vtable +0xC, jumped to)
void BonusViewer_BackOrClose(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x40u)));  // 00013600 mov al, byte ptr [ecx+0x40]
    if ((c.eax & 0xFF) != 0) {  // 00013605 jz 0x00013613
        Push(c, c.esi);  // 00013607 push esi
        c.esi = c.ecx;  // 00013608 mov esi, ecx
        CallAt(c, 0x0031A6B0, 0x0001360F);  // 0001360A call 0x0031A6B0
        c.esi = Pop(c);  // 0001360F pop esi
        return Ret(c, 0x4);  // 00013610 ret 0x04
    }
    c.ecx = R32(c.ecx + 0x8u);  // 00013613 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 00013616 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x12u);  // 00013618 mov dword ptr [esp+0x04], 0x12
    return Jump(c, R32(c.eax + 0xCu));  // 00013620 jmp [eax+0x0C]
}

// UIMenuEntry_Construct (000136E0): (esi the entry, eax its first word; a name, b, ret 4) +0 eax, +4 a copy of the name (ScriptString_Copy), +8 b, +0xC 0, and the three strings +0x10..+0x18 made empty (ScriptString_FromRep with 0); returns the entry
void UIMenuEntry_Construct(X86Context& c) {
    Push(c, c.ebx);  // 000136E0 push ebx
    Push(c, c.edi);  // 000136E1 push edi
    Push(c, c.ecx);  // 000136E2 push ecx
    c.ecx = c.esi + 0x4u;  // 000136E3 lea ecx, [esi+0x04]
    W32(c.esi, c.eax);  // 000136E6 mov [esi], eax
    CallAt(c, 0x0011D5E0, 0x000136ED);  // 000136E8 call 0x0011D5E0
    c.edx = R32(c.esp + 0xCu);  // 000136ED mov edx, [esp+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 000136F1 mov [esi+0x08], edx
    W32(c.esi + 0xCu, 0x0u);  // 000136F4 mov dword ptr [esi+0x0C], 0x00
    c.edi = c.esi + 0x10u;  // 000136FB lea edi, [esi+0x10]
    c.ebx = 0x3u;  // 000136FE mov ebx, 0x03
loc_00013703:
    Push(c, 0x0u);  // 00013703 push 0x00
    c.ecx = c.edi;  // 00013705 mov ecx, edi
    CallAt(c, 0x0011D5D0, 0x0001370C);  // 00013707 call 0x0011D5D0
    c.edi = c.edi + 0x4u;  // 0001370C add edi, 0x04
    c.ebx = c.ebx - 1u;  // 0001370F dec ebx
    if (c.ebx != 0) goto loc_00013703;  // 00013710 jnz 0x00013703
    c.edi = Pop(c);  // 00013712 pop edi
    c.eax = c.esi;  // 00013713 mov eax, esi
    c.ebx = Pop(c);  // 00013715 pop ebx
    return Ret(c, 0x4);  // 00013716 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000112C0) { decomp::UIElement_SetFlagBit1(ctx); }
DECOMP_FUNC(000112E0) { decomp::UIElement_ClearFlagBit0(ctx); }
DECOMP_FUNC(00011310) { decomp::UIElement_HasFlagBit4Or5(ctx); }
DECOMP_FUNC(00011360) { decomp::UIElement_BaseDeletingDtor(ctx); }
DECOMP_FUNC(000113B0) { decomp::ReturnFalse_113B0(ctx); }
DECOMP_FUNC(000113D0) { decomp::UITextBase_SetFlagBit2(ctx); }
DECOMP_FUNC(00011470) { decomp::UITextBase_SetOffset(ctx); }
DECOMP_FUNC(000114F0) { decomp::UITextBase_MoveBy(ctx); }
DECOMP_FUNC(00011590) { decomp::UITextBase_SetField30(ctx); }
DECOMP_FUNC(00011620) { decomp::UITextBase_GetField3C(ctx); }
DECOMP_FUNC(00011630) { decomp::UITextBase_GetFlagBit2(ctx); }
DECOMP_FUNC(00011660) { decomp::UITextBase_GetFlags(ctx); }
DECOMP_FUNC(00011670) { decomp::UITextBase_GetFlags30(ctx); }
DECOMP_FUNC(00011680) { decomp::UITextBase_GetFlagsC0(ctx); }
DECOMP_FUNC(000116E0) { decomp::UITextBase_GetZeroVector(ctx); }
DECOMP_FUNC(00011770) { decomp::UIText_GetLineCapacity(ctx); }
DECOMP_FUNC(00011780) { decomp::UIText_GetField74(ctx); }
DECOMP_FUNC(00011790) { decomp::UIText_CallE4All(ctx); }
DECOMP_FUNC(000118D0) { decomp::UIText_SetField60(ctx); }
DECOMP_FUNC(000118E0) { decomp::UIText_SetField74(ctx); }
DECOMP_FUNC(000118F0) { decomp::UIText_GetSize(ctx); }
DECOMP_FUNC(00011910) { decomp::UIText_SetByte96(ctx); }
DECOMP_FUNC(00011960) { decomp::UIElement_SetRectAtPos(ctx); }
DECOMP_FUNC(00011980) { decomp::UIElement_SetRectSquare(ctx); }
DECOMP_FUNC(000119A0) { decomp::UIElement_SetScaleUniform(ctx); }
DECOMP_FUNC(000119B0) { decomp::UIPicture_SetQuadUVs(ctx); }
DECOMP_FUNC(00011A00) { decomp::UIElement_GetPosition(ctx); }
DECOMP_FUNC(00011A40) { decomp::UIPicture_GetFirstQuadA0(ctx); }
DECOMP_FUNC(00011AF0) { decomp::UIPictureEx_CopyFrom(ctx); }
DECOMP_FUNC(00011B20) { decomp::UIPictureEx_SetVec40(ctx); }
DECOMP_FUNC(00011B40) { decomp::UIPictureEx_GetVec40(ctx); }
DECOMP_FUNC(00011C20) { decomp::UIMenuItem_ElementCallE0(ctx); }
DECOMP_FUNC(00011C30) { decomp::UIMenuItem_Forward34(ctx); }
DECOMP_FUNC(00011C50) { decomp::UIMenuItem_Forward20(ctx); }
DECOMP_FUNC(00011C80) { decomp::UIMenuItem_SetText(ctx); }
DECOMP_FUNC(00011CD0) { decomp::UIMenuItem_ForwardEC(ctx); }
DECOMP_FUNC(00011D00) { decomp::UIMenuItem_Forward4C(ctx); }
DECOMP_FUNC(00011D10) { decomp::UIMenuItem_Forward50(ctx); }
DECOMP_FUNC(00011D20) { decomp::UIMenuItem_ForwardE4(ctx); }
DECOMP_FUNC(00011D40) { decomp::UIMenuItem_ForwardF0(ctx); }
DECOMP_FUNC(00011D50) { decomp::UIMenuItem_ForwardF4(ctx); }
DECOMP_FUNC(00011D90) { decomp::UIMenuItem_Forward1C(ctx); }
DECOMP_FUNC(00011DA0) { decomp::UIMenuItem_ForwardA0(ctx); }
DECOMP_FUNC(00011DC0) { decomp::UIMenuItem_ForwardD0(ctx); }
DECOMP_FUNC(00011DF0) { decomp::UIMenuItem_ForwardC4(ctx); }
DECOMP_FUNC(00011E10) { decomp::UIMenuItem_ForwardA8(ctx); }
DECOMP_FUNC(00011E20) { decomp::UIMenuItem_GetByte14(ctx); }
DECOMP_FUNC(00011E50) { decomp::UIMenuItem_Forward28(ctx); }
DECOMP_FUNC(00011E60) { decomp::UIMenuItem_Forward118(ctx); }
DECOMP_FUNC(00011EB0) { decomp::UIScreen_SetByte31(ctx); }
DECOMP_FUNC(00011ED0) { decomp::UIScreen_Call24Zero(ctx); }
DECOMP_FUNC(00011EF0) { decomp::UIScreen_CallB0(ctx); }
DECOMP_FUNC(00011F00) { decomp::UIScreen_CallB4(ctx); }
DECOMP_FUNC(00011F40) { decomp::UIScreen_GetShort2A(ctx); }
DECOMP_FUNC(00011F50) { decomp::UIScreen_CallB8(ctx); }
DECOMP_FUNC(00011F60) { decomp::UIScreen_CallBC(ctx); }
DECOMP_FUNC(000126F0) { decomp::UIToggle_SelectPrev(ctx); }
DECOMP_FUNC(00012700) { decomp::UIToggle_SelectNext(ctx); }
DECOMP_FUNC(000127A0) { decomp::ControllerConfigMenu_ChangeValuePrev(ctx); }
DECOMP_FUNC(000127B0) { decomp::ControllerConfigMenu_ChangeValueNext(ctx); }
DECOMP_FUNC(00012890) { decomp::UIMenu_StepB0AndApply(ctx); }
DECOMP_FUNC(000128D0) { decomp::UIMenu_StepB4AndApply(ctx); }
DECOMP_FUNC(00012910) { decomp::FE_AspectOptionPrev(ctx); }
DECOMP_FUNC(00012920) { decomp::FE_AspectOptionNext(ctx); }
DECOMP_FUNC(00012AF0) { decomp::UIMenu_ShowScreenForChoice(ctx); }
DECOMP_FUNC(00012B40) { decomp::UIMenu_ShowScreen1ClearChoice(ctx); }
DECOMP_FUNC(00012C60) { decomp::AdvancedOptionsMenu_TogglePrev(ctx); }
DECOMP_FUNC(00012C70) { decomp::AdvancedOptionsMenu_ToggleNext(ctx); }
DECOMP_FUNC(00012F20) { decomp::UIMenu_BackOrSelectLevel(ctx); }
DECOMP_FUNC(00013000) { decomp::UIMenu_ShowScreen1Unless3C(ctx); }
DECOMP_FUNC(00013040) { decomp::UIMenu_ShowScreen8(ctx); }
DECOMP_FUNC(00013300) { decomp::FE_CheckLoadStorageFalse(ctx); }
DECOMP_FUNC(00013550) { decomp::SpecialMaterialsMenu_Select(ctx); }
DECOMP_FUNC(00013600) { decomp::BonusViewer_BackOrClose(ctx); }
DECOMP_FUNC(000136E0) { decomp::UIMenuEntry_Construct(ctx); }
