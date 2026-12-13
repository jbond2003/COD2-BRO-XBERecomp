// ui / fe_options, agent 3 round 17: small functions (0x30E350, 0x30E3E0, 0x30E3F0, 0x30E460, 0x30E470, 0x30E4A0,
// 0x30E4B0, 0x30E5F0, 0x30E620, 0x30E630, 0x30E690).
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

// UI_GetPage14 (0030E350): the current page table's word +0x14
void UI_GetPage14(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E350 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E355 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x14u);  // 0030E358 mov eax, [ecx+0x14]
    return Ret(c);  // 0030E35B ret
}

// UI_GetPage10 (0030E3E0): the current page table's word +0x10
void UI_GetPage10(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E3E0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E3E5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x10u);  // 0030E3E8 mov eax, [ecx+0x10]
    return Ret(c);  // 0030E3EB ret
}

// UI_PageSignal3b (0030E3F0): the page's +0xC called with 3 (a second copy)
void UI_PageSignal3b(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 0030E3F0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0030E3F6 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x3u);  // 0030E3F8 mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.eax + 0xCu));  // 0030E400 jmp [eax+0x0C]
}

// UI_GetPage0C (0030E460): the current page table's word +0xC
void UI_GetPage0C(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E460 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E465 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0xCu);  // 0030E468 mov eax, [ecx+0x0C]
    return Ret(c);  // 0030E46B ret
}

// UI_OptionsSignal1 (0030E470): (ecx the menu) unless +0x44 is set, +0x3C cleared and the owner's +0xC called with 1
void UI_OptionsSignal1(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44u)));  // 0030E470 mov al, byte ptr [ecx+0x44]
    if ((c.eax & 0xFF) == 0) {  // 0030E475 jnz 0x0030E48E
        W32(c.ecx + 0x3Cu, 0x0u);  // 0030E477 mov dword ptr [ecx+0x3C], 0x00
        c.ecx = R32(c.ecx + 0x8u);  // 0030E47E mov ecx, [ecx+0x08]
        c.eax = R32(c.ecx);  // 0030E481 mov eax, [ecx]
        W32(c.esp + 0x4u, 0x1u);  // 0030E483 mov dword ptr [esp+0x04], 0x01
        return Jump(c, R32(c.eax + 0xCu));  // 0030E48B jmp [eax+0x0C]
    }
    return Ret(c, 0x4);  // 0030E48E ret 0x04
}

// UI_GetPage08 (0030E4A0): the current page table's word +8
void UI_GetPage08(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E4A0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E4A5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 0030E4A8 mov eax, [ecx+0x08]
    return Ret(c);  // 0030E4AB ret
}

// UI_GetPage04 (0030E4B0): the current page table's word +4
void UI_GetPage04(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030E4B0 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030E4B5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x4u);  // 0030E4B8 mov eax, [ecx+0x04]
    return Ret(c);  // 0030E4BB ret
}

// UI_SetToggleText (0030E5F0): (ecx the menu, edx the items; the value; ret 4) the item's text set (+0x6C) to 0x82C550
// or 0x82C540 by the value
void UI_SetToggleText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F5DCu);  // 0030E5F0 mov eax, [0x0095F5DC]
    if (c.eax != 0) {  // 0030E5F7 jz 0x0030E5FE
        if (c.ecx == 0x4u) goto loc_0030E61D;  // 0030E5FC jz 0x0030E61D
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 0030E5FE mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    c.eax = 0x82C550u;  // 0030E604 mov eax, 0x82C550
    if (ua == 0) {  // 0030E609 jnz 0x0030E610
        c.eax = 0x82C540u;  // 0030E60B mov eax, 0x82C540
    }
    c.ecx = R32(c.edx + c.ecx * 4 + 0x38u);  // 0030E610 mov ecx, [edx+ecx*4+0x38]
    c.edx = R32(c.ecx);  // 0030E614 mov edx, [ecx]
    W32(c.esp + 0x4u, c.eax);  // 0030E616 mov [esp+0x04], eax
    return Jump(c, R32(c.edx + 0x6Cu));  // 0030E61A jmp [edx+0x6C]
loc_0030E61D:
    return Ret(c, 0x4);  // 0030E61D ret 0x04
}

// UI_GetMenu04 (0030E620): the menu table's word +4
void UI_GetMenu04(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030E620 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030E625 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x4u);  // 0030E628 mov eax, [ecx+0x04]
    return Ret(c);  // 0030E62B ret
}

// UI_MenuSignal0 (0030E630): the menu (0x95F8FC)'s +0xC called with 0
void UI_MenuSignal0(X86Context& c) {
    c.ecx = R32(0x95F8FCu);  // 0030E630 mov ecx, [0x0095F8FC]
    c.eax = R32(c.ecx);  // 0030E636 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x0u);  // 0030E638 mov dword ptr [esp+0x04], 0x00
    return Jump(c, R32(c.eax + 0xCu));  // 0030E640 jmp [eax+0x0C]
}

// UI_GetMenu00 (0030E690): the menu table's first word
void UI_GetMenu00(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030E690 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030E695 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx);  // 0030E698 mov eax, [ecx]
    return Ret(c);  // 0030E69A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030E350) { decomp::UI_GetPage14(ctx); }
DECOMP_FUNC(0030E3E0) { decomp::UI_GetPage10(ctx); }
DECOMP_FUNC(0030E3F0) { decomp::UI_PageSignal3b(ctx); }
DECOMP_FUNC(0030E460) { decomp::UI_GetPage0C(ctx); }
DECOMP_FUNC(0030E470) { decomp::UI_OptionsSignal1(ctx); }
DECOMP_FUNC(0030E4A0) { decomp::UI_GetPage08(ctx); }
DECOMP_FUNC(0030E4B0) { decomp::UI_GetPage04(ctx); }
DECOMP_FUNC(0030E5F0) { decomp::UI_SetToggleText(ctx); }
DECOMP_FUNC(0030E620) { decomp::UI_GetMenu04(ctx); }
DECOMP_FUNC(0030E630) { decomp::UI_MenuSignal0(ctx); }
DECOMP_FUNC(0030E690) { decomp::UI_GetMenu00(ctx); }
