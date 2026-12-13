// ui / ui_panel, agent 3 round 20: small functions (0x3165C0, 0x3165F0, 0x316680, 0x318570).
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

// UI_ReadColorBgr (003165C0): (esi the reader, edx the offset) four bytes read and swapped into a color
void UI_ReadColorBgr(X86Context& c) {
    Push(c, c.ecx);  // 003165C0 push ecx
    c.ecx = R32(c.esi);  // 003165C1 mov ecx, [esi]
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.edx * 1 + 0x2u)));  // 003165C3 mov al, byte ptr [ecx+edx*1+0x02]
    W8(c.esp, uint8_t((c.eax & 0xFF)));  // 003165C7 mov byte ptr [esp], al
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.edx * 1 + 0x1u)));  // 003165CA mov al, byte ptr [ecx+edx*1+0x01]
    W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 003165CE mov byte ptr [esp+0x01], al
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.edx * 1)));  // 003165D2 mov al, byte ptr [ecx+edx*1]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 1 + 0x3u)));  // 003165D5 mov dl, byte ptr [ecx+edx*1+0x03]
    W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 003165D9 mov byte ptr [esp+0x02], al
    W8(c.esp + 0x3u, uint8_t((c.edx & 0xFF)));  // 003165DD mov byte ptr [esp+0x03], dl
    c.eax = R32(c.esp);  // 003165E1 mov eax, [esp]
    c.ecx = c.ecx + 0x4u;  // 003165E4 add ecx, 0x04
    W32(c.esi, c.ecx);  // 003165E7 mov [esi], ecx
    W32(c.edi, c.eax);  // 003165E9 mov [edi], eax
    c.eax = c.edi;  // 003165EB mov eax, edi
    c.ecx = Pop(c);  // 003165ED pop ecx
    return Ret(c);  // 003165EE ret
}

// UI_SwapRedBlue (003165F0): (eax the output) the argument stored with its red and blue bytes swapped
void UI_SwapRedBlue(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003165F0 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 003165F4 push esi
    c.edx = c.ecx;  // 003165F5 mov edx, ecx
    c.edx = c.edx >> 16u;  // 003165F7 shr edx, 0x10
    c.esi = c.ecx;  // 003165FA mov esi, ecx
    c.edx = (c.edx & 0xFF);  // 003165FC movzx edx, dl
    c.esi = c.esi & 0xFFu;  // 003165FF and esi, 0xFF
    c.esi = c.esi << 16u;  // 00316605 shl esi, 0x10
    c.edx = c.edx | c.esi;  // 00316608 or edx, esi
    c.ecx = c.ecx & 0xFF00FF00u;  // 0031660A and ecx, 0xFF00FF00
    c.edx = c.edx | c.ecx;  // 00316610 or edx, ecx
    W32(c.eax, c.edx);  // 00316612 mov [eax], edx
    c.esi = Pop(c);  // 00316614 pop esi
    return Ret(c);  // 00316615 ret
}

// UI_QuadInit (00316680): (eax the quad) fields cleared, +0x18 set to -1
void UI_QuadInit(X86Context& c) {
    c.ecx = 0u;  // 00316680 xor ecx, ecx
    W32(c.eax, c.ecx);  // 00316682 mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 00316684 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 00316687 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0031668A mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0031668D mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 00316690 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, 0xFFFFFFFFu);  // 00316693 mov dword ptr [eax+0x18], 0xFFFFFFFF
    W8(c.eax + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 0031669A mov byte ptr [eax+0x1C], cl
    return Ret(c);  // 0031669D ret
}

// UI_PanelItemInit (00318570): (eax the item) the vtable 0x829164 and the fields cleared
void UI_PanelItemInit(X86Context& c) {
    c.ecx = 0u;  // 00318570 xor ecx, ecx
    W32(c.eax, 0x829164u);  // 00318572 mov dword ptr [eax], 0x829164
    W32(c.eax + 0x8u, c.ecx);  // 00318578 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 0031857B mov [eax+0x0C], ecx
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0031857E mov byte ptr [eax+0x04], cl
    return Ret(c);  // 00318581 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(003165C0) { decomp::UI_ReadColorBgr(ctx); }
DECOMP_FUNC(003165F0) { decomp::UI_SwapRedBlue(ctx); }
DECOMP_FUNC(00316680) { decomp::UI_QuadInit(ctx); }
DECOMP_FUNC(00318570) { decomp::UI_PanelItemInit(ctx); }
