// script / g_script, agent 3 round 20: small functions (0x3145F0, 0x314610, 0x314630, 0x314690, 0x3146C0, 0x315330,
// 0x318730, 0x319880, 0x319AA0, 0x319AD0, 0x319B20, 0x31FB30, 0x31FB90, 0x31FBC0, 0x3212D0, 0x324720, 0x324E10,
// 0x32C150).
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

// Scr_GetItemField8 (003145F0): (eax the list) the current item's +8 field (index +0x50 into +0x18); 0 when out of
// range
void Scr_GetItemField8(X86Context& c) {
    c.ecx = R32(c.eax + 0x50u);  // 003145F0 mov ecx, [eax+0x50]
    if (c.ecx < R32(c.eax + 0x20u)) {  // 003145F6 jnb 0x00314602
        c.eax = R32(c.eax + 0x18u);  // 003145F8 mov eax, [eax+0x18]
        c.ecx = R32(c.eax + c.ecx * 4);  // 003145FB mov ecx, [eax+ecx*4]
        c.eax = R32(c.ecx + 0x8u);  // 003145FE mov eax, [ecx+0x08]
        return Ret(c);  // 00314601 ret
    }
    c.eax = 0u;  // 00314602 xor eax, eax
    return Ret(c);  // 00314604 ret
}

// Scr_GetItemField0 (00314610): (eax the list) the current item's first field (index +0x50 into +0x18); -1 when out of
// range
void Scr_GetItemField0(X86Context& c) {
    c.ecx = R32(c.eax + 0x50u);  // 00314610 mov ecx, [eax+0x50]
    if (c.ecx < R32(c.eax + 0x20u)) {  // 00314616 jnb 0x00314621
        c.eax = R32(c.eax + 0x18u);  // 00314618 mov eax, [eax+0x18]
        c.ecx = R32(c.eax + c.ecx * 4);  // 0031461B mov ecx, [eax+ecx*4]
        c.eax = R32(c.ecx);  // 0031461E mov eax, [ecx]
        return Ret(c);  // 00314620 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00314621 or eax, 0xFFFFFFFF
    return Ret(c);  // 00314624 ret
}

// Scr_FreeLastItems (00314630): (edi the list) the items from the end released (three strings each,
// ScriptString_Release) and freed (Z_Free)
void Scr_FreeLastItems(X86Context& c) {
    c.eax = R32(c.edi + 0x20u);  // 00314630 mov eax, [edi+0x20]
    c.ecx = 0u;  // 00314633 xor ecx, ecx
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_00314689;  // 00314637 jle 0x00314689
    Push(c, c.ebx);  // 00314639 push ebx
    Push(c, c.ebp);  // 0031463A push ebp
    Push(c, c.esi);  // 0031463B push esi
    c.esp = c.esp;  // 0031463C lea esp, [esp]
loc_00314640:
    c.eax = R32(c.edi + 0x20u);  // 00314640 mov eax, [edi+0x20]
    c.edx = R32(c.edi + 0x18u);  // 00314643 mov edx, [edi+0x18]
    c.ebp = R32(c.edx + c.eax * 4 - 0x4u);  // 00314646 mov ebp, [edx+eax*4-0x04]
    if (c.ebp == c.ecx) goto loc_00314676;  // 0031464C jz 0x00314676
    c.esi = c.ebp + 0x1Cu;  // 0031464E lea esi, [ebp+0x1C]
    c.ebx = 0x3u;  // 00314651 mov ebx, 0x03
loc_00314656:
    c.esi = c.esi - 0x4u;  // 00314656 sub esi, 0x04
    c.ecx = c.esi;  // 00314659 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00314660);  // 0031465B call 0x0011D640
    c.ebx = c.ebx - 1u;  // 00314660 dec ebx
    if (c.ebx != 0) goto loc_00314656;  // 00314661 jnz 0x00314656
    c.ecx = c.ebp + 0x4u;  // 00314663 lea ecx, [ebp+0x04]
    CallAt(c, 0x0011D640, 0x0031466B);  // 00314666 call 0x0011D640
    Push(c, c.ebp);  // 0031466B push ebp
    CallAt(c, 0x000428D0, 0x00314671);  // 0031466C call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00314671 add esp, 0x04
    c.ecx = 0u;  // 00314674 xor ecx, ecx
loc_00314676:
    c.eax = R32(c.edi + 0x20u);  // 00314676 mov eax, [edi+0x20]
    if (c.eax != c.ecx) {  // 0031467B jz 0x00314681
        c.eax = c.eax - 1u;  // 0031467D dec eax
        W32(c.edi + 0x20u, c.eax);  // 0031467E mov [edi+0x20], eax
    }
    if (int32_t(R32(c.edi + 0x20u)) > int32_t(c.ecx)) goto loc_00314640;  // 00314684 jnle 0x00314640
    c.esi = Pop(c);  // 00314686 pop esi
    c.ebp = Pop(c);  // 00314687 pop ebp
    c.ebx = Pop(c);  // 00314688 pop ebx
loc_00314689:
    W32(c.edi + 0x4Cu, c.ecx);  // 00314689 mov [edi+0x4C], ecx
    W32(c.edi + 0x50u, c.ecx);  // 0031468C mov [edi+0x50], ecx
    return Ret(c);  // 0031468F ret
}

// Scr_AddItemString (00314690): (eax the list, edx the item; ret 4) the string added to the item's next slot
// (ScriptString_Assign); its index, or -1 when full
void Scr_AddItemString(X86Context& c) {
    c.ecx = R32(c.eax + 0x18u);  // 00314690 mov ecx, [eax+0x18]
    Push(c, c.esi);  // 00314693 push esi
    c.esi = R32(c.ecx + c.edx * 4);  // 00314694 mov esi, [ecx+edx*4]
    c.eax = R32(c.esi + 0xCu);  // 00314697 mov eax, [esi+0x0C]
    if (c.eax < 0x3u) {  // 0031469D jnb 0x003146B9
        c.ecx = c.esi + c.eax * 4 + 0x10u;  // 0031469F lea ecx, [esi+eax*4+0x10]
        c.eax = c.eax + 1u;  // 003146A3 inc eax
        W32(c.esi + 0xCu, c.eax);  // 003146A4 mov [esi+0x0C], eax
        c.eax = R32(c.esp + 0x8u);  // 003146A7 mov eax, [esp+0x08]
        Push(c, c.eax);  // 003146AB push eax
        CallAt(c, 0x0011D600, 0x003146B1);  // 003146AC call 0x0011D600
        c.eax = R32(c.esi + 0xCu);  // 003146B1 mov eax, [esi+0x0C]
        c.eax = c.eax - 1u;  // 003146B4 dec eax
        c.esi = Pop(c);  // 003146B5 pop esi
        return Ret(c, 0x4);  // 003146B6 ret 0x04
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 003146B9 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 003146BC pop esi
    return Ret(c, 0x4);  // 003146BD ret 0x04
}

// UI_MenuItemInit (003146C0): (esi the item, edx the parent; ret 4) UIMenuItem_Ctor, the vtable and fields set, a
// 16-byte block allocated and the name string set
void UI_MenuItemInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 003146C0 push ebp
    Push(c, c.esi);  // 003146C1 push esi
    Push(c, c.edi);  // 003146C2 push edi
    c.ebp = 0u;  // 003146C3 xor ebp, ebp
    c.esi = c.eax;  // 003146C5 mov esi, eax
    Push(c, c.ebp);  // 003146C7 push ebp
    c.edi = c.edx;  // 003146C8 mov edi, edx
    CallAt(c, 0x00011BA0, 0x003146CF);  // 003146CA call 0x00011BA0
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 003146CF mov ax, word ptr [esp+0x10]
    W16(c.esi + 0x1Eu, uint16_t((c.eax & 0xFFFF)));  // 003146D4 mov word ptr [esi+0x1E], ax
    W32(c.esi, 0x829680u);  // 003146D8 mov dword ptr [esi], 0x829680
    W16(c.esi + 0x18u, uint16_t((c.ebp & 0xFFFF)));  // 003146DE mov word ptr [esi+0x18], bp
    W16(c.esi + 0x1Au, uint16_t((c.ebp & 0xFFFF)));  // 003146E2 mov word ptr [esi+0x1A], bp
    W16(c.esi + 0x1Cu, uint16_t((c.ebp & 0xFFFF)));  // 003146E6 mov word ptr [esi+0x1C], bp
    W32(c.esi + 0x20u, c.ebp);  // 003146EA mov [esi+0x20], ebp
    W32(c.esi + 0x24u, c.ebp);  // 003146ED mov [esi+0x24], ebp
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1Eu)))));  // 003146F0 movsx edi, word ptr [esi+0x1E]
    c.ecx = c.edi * 4 + 0x4u;  // 003146F4 lea ecx, [edi*4+0x04]
    Push(c, c.ecx);  // 003146FB push ecx
    W8(c.esi + 0x28u, uint8_t(0x1u));  // 003146FC mov byte ptr [esi+0x28], 0x01
    CallAt(c, 0x00042C30, 0x00314705);  // 00314700 call 0x00042C30
    c.esp = c.esp + 0x4u;  // 00314705 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0031473E;  // 0031470A jz 0x0031473E
    c.eax = c.eax + 0x4u;  // 0031470C add eax, 0x04
    W32(c.eax - 0x4u, c.edi);  // 0031470F mov [eax-0x04], edi
    c.edi = c.edi - 1u;  // 00314712 dec edi
    ua = c.edi; ub = c.ebp;
    Push(c, c.ebx);  // 00314715 push ebx
    W32(c.esp + 0x14u, c.eax);  // 00314716 mov [esp+0x14], eax
    c.ebx = c.eax;  // 0031471A mov ebx, eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00314732;  // 0031471C jl 0x00314732
    c.edi = c.edi + 1u;  // 0031471E inc edi
loc_00314720:
    Push(c, c.ebp);  // 00314720 push ebp
    c.ecx = c.ebx;  // 00314721 mov ecx, ebx
    CallAt(c, 0x0011D5D0, 0x00314728);  // 00314723 call 0x0011D5D0
    c.ebx = c.ebx + 0x4u;  // 00314728 add ebx, 0x04
    c.edi = c.edi - 1u;  // 0031472B dec edi
    if (c.edi != 0) goto loc_00314720;  // 0031472C jnz 0x00314720
    c.eax = R32(c.esp + 0x14u);  // 0031472E mov eax, [esp+0x14]
loc_00314732:
    c.ebx = Pop(c);  // 00314732 pop ebx
    W32(c.esi + 0x20u, c.eax);  // 00314733 mov [esi+0x20], eax
    c.edi = Pop(c);  // 00314736 pop edi
    c.eax = c.esi;  // 00314737 mov eax, esi
    c.esi = Pop(c);  // 00314739 pop esi
    c.ebp = Pop(c);  // 0031473A pop ebp
    return Ret(c, 0x4);  // 0031473B ret 0x04
loc_0031473E:
    c.edi = Pop(c);  // 0031473E pop edi
    W32(c.esi + 0x20u, c.ebp);  // 0031473F mov [esi+0x20], ebp
    c.eax = c.esi;  // 00314742 mov eax, esi
    c.esi = Pop(c);  // 00314744 pop esi
    c.ebp = Pop(c);  // 00314745 pop ebp
    return Ret(c, 0x4);  // 00314746 ret 0x04
}

// Scr_GetColorEntry (00315330): (al the index, edx and the stack the outputs) three words of the 0x95FD30 table copied
// out and its byte returned
void Scr_GetColorEntry(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00315330 movsx eax, al
    c.eax = c.eax << 4u;  // 00315333 shl eax, 0x04
    c.ecx = R32(c.eax + 0x95FD30u);  // 00315336 mov ecx, [eax+0x95FD30]
    W32(c.edx, c.ecx);  // 0031533C mov [edx], ecx
    c.ecx = R32(c.eax + 0x95FD34u);  // 0031533E mov ecx, [eax+0x95FD34]
    c.edx = R32(c.esp + 0x4u);  // 00315344 mov edx, [esp+0x04]
    W32(c.edx, c.ecx);  // 00315348 mov [edx], ecx
    c.ecx = R32(c.eax + 0x95FD38u);  // 0031534A mov ecx, [eax+0x95FD38]
    c.edx = R32(c.esp + 0x8u);  // 00315350 mov edx, [esp+0x08]
    W32(c.edx, c.ecx);  // 00315354 mov [edx], ecx
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x95FD3Cu)));  // 00315356 mov al, byte ptr [eax+0x95FD3C]
    return Ret(c);  // 0031535C ret
}

// Scr_WidgetInit (00318730): (eax the widget) the vtable 0x82A6EC and the fields cleared
void Scr_WidgetInit(X86Context& c) {
    c.ecx = 0u;  // 00318730 xor ecx, ecx
    W32(c.eax, 0x82A6ECu);  // 00318732 mov dword ptr [eax], 0x82A6EC
    W32(c.eax + 0x8u, c.ecx);  // 00318738 mov [eax+0x08], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0031873B mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0031873E mov [eax+0x14], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00318741 mov [eax+0x0C], ecx
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00318744 mov byte ptr [eax+0x04], cl
    return Ret(c);  // 00318747 ret
}

// Scr_MeterInit (00319880): (eax the meter) the vtable 0x8290A8, enabled, the fields and floats cleared
void Scr_MeterInit(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00319880 xorps xmm0, xmm0
    c.ecx = 0u;  // 00319883 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00319885 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x8290A8u);  // 00319889 mov dword ptr [eax], 0x8290A8
    W32(c.eax + 0x8u, c.ecx);  // 0031988F mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00319892 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00319895 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00319898 mov [eax+0x14], ecx
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 0031989B movss [eax+0x1C], xmm0
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 003198A0 movss [eax+0x18], xmm0
    W8(c.eax + 0x20u, uint8_t((c.ecx & 0xFF)));  // 003198A5 mov byte ptr [eax+0x20], cl
    return Ret(c);  // 003198A8 ret
}

// Scr_PanelInit (00319AA0): (eax the panel) the vtable 0x82A5A0, enabled, the fields cleared and the index -1
void Scr_PanelInit(X86Context& c) {
    c.ecx = 0u;  // 00319AA0 xor ecx, ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00319AA2 mov byte ptr [eax+0x04], 0x01
    W32(c.eax, 0x82A5A0u);  // 00319AA6 mov dword ptr [eax], 0x82A5A0
    W32(c.eax + 0x8u, c.ecx);  // 00319AAC mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00319AAF mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00319AB2 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00319AB5 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00319AB8 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00319ABB mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00319ABE mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00319AC1 mov [eax+0x24], ecx
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00319AC4 or ecx, 0xFFFFFFFF
    W32(c.eax + 0x28u, c.ecx);  // 00319AC7 mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 00319ACA mov [eax+0x2C], ecx
    return Ret(c);  // 00319ACD ret
}

// Scr_PanelClear (00319AD0): (eax the panel) the +0x24, +0x20 and +0x1C children's fields cleared
void Scr_PanelClear(X86Context& c) {
    c.edx = R32(c.eax + 0x24u);  // 00319AD0 mov edx, [eax+0x24]
    c.ecx = 0u;  // 00319AD3 xor ecx, ecx
    W32(c.edx + 0x8u, c.ecx);  // 00319AD5 mov [edx+0x08], ecx
    c.edx = R32(c.eax + 0x20u);  // 00319AD8 mov edx, [eax+0x20]
    W32(c.edx + 0x8u, c.ecx);  // 00319ADB mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.ecx);  // 00319ADE mov [edx+0x0C], ecx
    c.eax = R32(c.eax + 0x1Cu);  // 00319AE1 mov eax, [eax+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 00319AE4 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 00319AE7 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 00319AEA mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00319AED mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00319AF0 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00319AF3 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00319AF6 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 00319AF9 mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 00319AFC mov [eax+0x28], ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 00319AFF mov [eax+0x2C], ecx
    W32(c.eax + 0x30u, c.ecx);  // 00319B02 mov [eax+0x30], ecx
    W32(c.eax + 0x34u, c.ecx);  // 00319B05 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00319B08 mov [eax+0x38], ecx
    W32(c.eax + 0x3Cu, c.ecx);  // 00319B0B mov [eax+0x3C], ecx
    W32(c.eax + 0x40u, c.ecx);  // 00319B0E mov [eax+0x40], ecx
    return Ret(c);  // 00319B11 ret
}

// Scr_PanelRefresh (00319B20): (esi the panel) 0x3175B0 on its +0x20 child and the +0x1C child's method 4 tail-called
void Scr_PanelRefresh(X86Context& c) {
    Push(c, c.edi);  // 00319B20 push edi
    c.edi = R32(c.esi + 0x20u);  // 00319B21 mov edi, [esi+0x20]
    CallAt(c, 0x003175B0, 0x00319B29);  // 00319B24 call 0x003175B0
    c.ecx = R32(c.esi + 0x1Cu);  // 00319B29 mov ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 00319B2C mov eax, [ecx]
    c.edi = Pop(c);  // 00319B2E pop edi
    return Jump(c, R32(c.eax + 0x4u));  // 00319B2F jmp [eax+0x04]
}

// Scr_AddChildItem (0031FB30): (ebx the parent; ret 8) a 0x1C-byte item allocated (Z_Malloc), built and pushed on two
// lists (PtrVector_PushBack)
void Scr_AddChildItem(X86Context& c) {
    Push(c, c.esi);  // 0031FB30 push esi
    Push(c, c.edi);  // 0031FB31 push edi
    c.edi = R32(c.ebx + 0x20u);  // 0031FB32 mov edi, [ebx+0x20]
    Push(c, 0x1Cu);  // 0031FB35 push 0x1C
    CallAt(c, 0x00042C10, 0x0031FB3C);  // 0031FB37 call 0x00042C10
    c.esi = c.eax;  // 0031FB3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0031FB3E add esp, 0x04
    if (c.esi != 0) {  // 0031FB43 jz 0x0031FB6D
        c.eax = R32(c.esp + 0x10u);  // 0031FB45 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 0031FB49 mov ecx, [esp+0x0C]
        Push(c, c.eax);  // 0031FB4D push eax
        c.eax = c.edi;  // 0031FB4E mov eax, edi
        CallAt(c, 0x000136E0, 0x0031FB55);  // 0031FB50 call 0x000136E0
        c.ecx = c.esp + 0x10u;  // 0031FB55 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0031FB59 push ecx
        c.esi = c.ebx + 0x18u;  // 0031FB5A lea esi, [ebx+0x18]
        W32(c.esp + 0x14u, c.eax);  // 0031FB5D mov [esp+0x14], eax
        CallAt(c, 0x000138C0, 0x0031FB66);  // 0031FB61 call 0x000138C0
        c.eax = c.edi;  // 0031FB66 mov eax, edi
        c.edi = Pop(c);  // 0031FB68 pop edi
        c.esi = Pop(c);  // 0031FB69 pop esi
        return Ret(c, 0x8);  // 0031FB6A ret 0x08
    }
    c.ecx = c.esp + 0x10u;  // 0031FB6D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0031FB71 push ecx
    c.esi = c.ebx + 0x18u;  // 0031FB72 lea esi, [ebx+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 0031FB75 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x000138C0, 0x0031FB82);  // 0031FB7D call 0x000138C0
    c.eax = c.edi;  // 0031FB82 mov eax, edi
    c.edi = Pop(c);  // 0031FB84 pop edi
    c.esi = Pop(c);  // 0031FB85 pop esi
    return Ret(c, 0x8);  // 0031FB86 ret 0x08
}

// Scr_SelectItem (0031FB90): (ecx the list, ax the index) +0x18 set and the item's text (or none) given to +0x10
// (method 0x78)
void Scr_SelectItem(X86Context& c) {
    c.edx = R32(c.ecx + 0x20u);  // 0031FB90 mov edx, [ecx+0x20]
    W16(c.ecx + 0x18u, uint16_t((c.eax & 0xFFFF)));  // 0031FB93 mov word ptr [ecx+0x18], ax
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031FB97 movsx eax, ax
    c.eax = c.edx + c.eax * 4;  // 0031FB9A lea eax, [edx+eax*4]
    c.eax = R32(c.eax);  // 0031FB9D mov eax, [eax]
    if (c.eax != 0) {  // 0031FBA1 jz 0x0031FBB0
        c.ecx = R32(c.ecx + 0x10u);  // 0031FBA3 mov ecx, [ecx+0x10]
        c.edx = R32(c.ecx);  // 0031FBA6 mov edx, [ecx]
        c.eax = c.eax + 0x6u;  // 0031FBA8 add eax, 0x06
        Push(c, c.eax);  // 0031FBAB push eax
        CallAt(c, R32(c.edx + 0x78u), 0x0031FBAF);  // 0031FBAC call [edx+0x78]
        return Ret(c);  // 0031FBAF ret
    }
    c.ecx = R32(c.ecx + 0x10u);  // 0031FBB0 mov ecx, [ecx+0x10]
    c.edx = R32(c.ecx);  // 0031FBB3 mov edx, [ecx]
    c.eax = 0u;  // 0031FBB5 xor eax, eax
    Push(c, c.eax);  // 0031FBB7 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0031FBBB);  // 0031FBB8 call [edx+0x78]
    return Ret(c);  // 0031FBBB ret
}

// Scr_SetItemText (0031FBC0): (esi the list) the current item's string assigned and its text given to the display when
// it changed
void Scr_SetItemText(X86Context& c) {
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1Cu)))));  // 0031FBC0 movsx ecx, word ptr [esi+0x1C]
    c.edx = R32(c.esi + 0x20u);  // 0031FBC4 mov edx, [esi+0x20]
    c.eax = c.esp + 0x4u;  // 0031FBC7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0031FBCB push eax
    c.ecx = c.edx + c.ecx * 4;  // 0031FBCC lea ecx, [edx+ecx*4]
    CallAt(c, 0x0011D600, 0x0031FBD4);  // 0031FBCF call 0x0011D600
    if (uint32_t(R16(c.esi + 0x1Cu)) != 0x0u) goto loc_0031FBF4;  // 0031FBD9 jnz 0x0031FBF4
    c.eax = R32(c.esi + 0x20u);  // 0031FBDB mov eax, [esi+0x20]
    c.eax = R32(c.eax);  // 0031FBDE mov eax, [eax]
    if (c.eax != 0) {  // 0031FBE2 jz 0x0031FBE9
        c.eax = c.eax + 0x6u;  // 0031FBE4 add eax, 0x06
        goto loc_0031FBEB;  // 0031FBE7 jmp 0x0031FBEB
    }
    c.eax = 0u;  // 0031FBE9 xor eax, eax
loc_0031FBEB:
    c.ecx = R32(c.esi + 0x10u);  // 0031FBEB mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 0031FBEE mov edx, [ecx]
    Push(c, c.eax);  // 0031FBF0 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0031FBF4);  // 0031FBF1 call [edx+0x78]
loc_0031FBF4:
    W16(c.esi + 0x1Cu, uint16_t(uint32_t(R16(c.esi + 0x1Cu)) + 1u));  // 0031FBF4 inc word ptr [esi+0x1C]
    c.ecx = c.esp + 0x4u;  // 0031FBF8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0031FC01);  // 0031FBFC call 0x0011D640
    return Ret(c, 0x4);  // 0031FC01 ret 0x04
}

// Scr_NotifyIfLoaded (003212D0): 0x316320 called with 1 when 0x95F454 is set
void Scr_NotifyIfLoaded(X86Context& c) {
    c.eax = R32(0x95F454u);  // 003212D0 mov eax, [0x0095F454]
    if (c.eax != 0) {  // 003212D7 jz 0x003212E1
        Push(c, 0x1u);  // 003212D9 push 0x01
        CallAt(c, 0x00316320, 0x003212E0);  // 003212DB call 0x00316320
        c.ecx = Pop(c);  // 003212E0 pop ecx
    }
    return Ret(c);  // 003212E1 ret
}

// Scr_RefreshIfOpen (00324720): (ecx the object) 0x323870 on its +0x44 when +0x18 is set
void Scr_RefreshIfOpen(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 00324720 mov eax, [ecx+0x18]
    if (c.eax != 0) {  // 00324725 jz 0x00324730
        c.ecx = R32(c.ecx + 0x44u);  // 00324727 mov ecx, [ecx+0x44]
        Push(c, c.ecx);  // 0032472A push ecx
        CallAt(c, 0x00323870, 0x00324730);  // 0032472B call 0x00323870
    }
    return Ret(c);  // 00324730 ret
}

// Scr_FindOrCreateItem (0032C150): (ebx the list; ret 4) 0x321650 by name, created with 0x320170 when absent
void Scr_FindOrCreateItem(X86Context& c) {
    Push(c, c.ebx);  // 0032C150 push ebx
    Push(c, c.ebp);  // 0032C151 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0032C152 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0032C156 push esi
    c.ebx = c.eax;  // 0032C157 mov ebx, eax
    Push(c, c.edi);  // 0032C159 push edi
    Push(c, c.ebx);  // 0032C15A push ebx
    c.eax = c.ebp;  // 0032C15B mov eax, ebp
    CallAt(c, 0x00321650, 0x0032C162);  // 0032C15D call 0x00321650
    c.edi = 0x95F8D0u;  // 0032C162 mov edi, 0x95F8D0
    c.esi = c.eax;  // 0032C167 mov esi, eax
    CallAt(c, 0x00320170, 0x0032C16E);  // 0032C169 call 0x00320170
    if (c.esi != c.eax) {  // 0032C170 jz 0x0032C17B
        c.edi = Pop(c);  // 0032C172 pop edi
        c.eax = c.esi;  // 0032C173 mov eax, esi
        c.esi = Pop(c);  // 0032C175 pop esi
        c.ebp = Pop(c);  // 0032C176 pop ebp
        c.ebx = Pop(c);  // 0032C177 pop ebx
        return Ret(c, 0x4);  // 0032C178 ret 0x04
    }
    Push(c, c.ebp);  // 0032C17B push ebp
    CallAt(c, 0x003215C0, 0x0032C181);  // 0032C17C call 0x003215C0
    c.edi = Pop(c);  // 0032C181 pop edi
    c.esi = Pop(c);  // 0032C182 pop esi
    c.ebp = Pop(c);  // 0032C183 pop ebp
    c.ebx = Pop(c);  // 0032C184 pop ebx
    return Ret(c, 0x4);  // 0032C185 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003145F0) { decomp::Scr_GetItemField8(ctx); }
DECOMP_FUNC(00314610) { decomp::Scr_GetItemField0(ctx); }
DECOMP_FUNC(00314630) { decomp::Scr_FreeLastItems(ctx); }
DECOMP_FUNC(00314690) { decomp::Scr_AddItemString(ctx); }
DECOMP_FUNC(003146C0) { decomp::UI_MenuItemInit(ctx); }
DECOMP_FUNC(00315330) { decomp::Scr_GetColorEntry(ctx); }
DECOMP_FUNC(00318730) { decomp::Scr_WidgetInit(ctx); }
DECOMP_FUNC(00319880) { decomp::Scr_MeterInit(ctx); }
DECOMP_FUNC(00319AA0) { decomp::Scr_PanelInit(ctx); }
DECOMP_FUNC(00319AD0) { decomp::Scr_PanelClear(ctx); }
DECOMP_FUNC(00319B20) { decomp::Scr_PanelRefresh(ctx); }
DECOMP_FUNC(0031FB30) { decomp::Scr_AddChildItem(ctx); }
DECOMP_FUNC(0031FB90) { decomp::Scr_SelectItem(ctx); }
DECOMP_FUNC(0031FBC0) { decomp::Scr_SetItemText(ctx); }
DECOMP_FUNC(003212D0) { decomp::Scr_NotifyIfLoaded(ctx); }
DECOMP_FUNC(00324720) { decomp::Scr_RefreshIfOpen(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// FE_SaveBufferPrepare (00324E10): (esi the save) +0x11E4 cleared and +0x11BC allocated from +0x11DC (Heap_Alloc16)
// when needed
static void FE_SaveBufferPrepare(X86Context& c) {
    uint32_t ua = 0;
    if ((c.eax & 0xFF) != 0) goto loc_00324E3A;  // 00324E12 jnz 0x00324E3A
    c.eax = R32(c.esi + 0x11BCu);  // 00324E14 mov eax, [esi+0x11BC]
    ua = c.eax;
    W8(c.esi + 0x11E4u, uint8_t(0x0u));  // 00324E1C mov byte ptr [esi+0x11E4], 0x00
    if (ua != 0) goto loc_00324E3A;  // 00324E23 jnz 0x00324E3A
    c.eax = R32(c.esi + 0x11DCu);  // 00324E25 mov eax, [esi+0x11DC]
    Push(c, c.eax);  // 00324E2B push eax
    CallAt(c, 0x00042C30, 0x00324E31);  // 00324E2C call 0x00042C30
    c.esp = c.esp + 0x4u;  // 00324E31 add esp, 0x04
    W32(c.esi + 0x11BCu, c.eax);  // 00324E34 mov [esi+0x11BC], eax
loc_00324E3A:
    return Ret(c);  // 00324E3A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00324E10) { decomp::exact::FE_SaveBufferPrepare(ctx); }
DECOMP_FUNC(0032C150) { decomp::Scr_FindOrCreateItem(ctx); }
