// ui / fe_menus, agent 3 round 17: small functions (0x30CFA0, 0x30D010, 0x30D020, 0x30D030, 0x30D050, 0x30D070,
// 0x30D080, 0x30D090, 0x30D0A0, 0x30DE80, 0x30DEF0, 0x30DF60, 0x30DF70, 0x30DF90).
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

// UI_GetMenu18 (0030CFA0): the menu table's word +0x18
void UI_GetMenu18(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030CFA0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030CFA5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x18u);  // 0030CFA8 mov eax, [ecx+0x18]
    return Ret(c);  // 0030CFAB ret
}

// UI_ReturnTrue_30D010 (0030D010): returns true
void UI_ReturnTrue_30D010(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D010 mov al, 0x01
    return Ret(c);  // 0030D012 ret
}

// UI_ReturnTrue_30D020 (0030D020): returns true
void UI_ReturnTrue_30D020(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D020 mov al, 0x01
    return Ret(c);  // 0030D022 ret
}

// UI_ReturnTrue_30D030 (0030D030): returns true
void UI_ReturnTrue_30D030(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D030 mov al, 0x01
    return Ret(c);  // 0030D032 ret
}

// UI_GetCurrentPage (0030D050): the page table's +0x40 when 0x95F8F8 is set, else the menu table's +0x1C
void UI_GetCurrentPage(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030D050 mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 0030D057 jz 0x0030D060
        c.eax = R32(c.eax + 0x4u);  // 0030D059 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 0030D05C mov eax, [eax+0x40]
        return Ret(c);  // 0030D05F ret
    }
    c.ecx = R32(0x95F8FCu);  // 0030D060 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0030D066 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0030D069 mov eax, [edx+0x1C]
    return Ret(c);  // 0030D06C ret
}

// UI_NoOp_30D070 (0030D070): an empty function (ret)
void UI_NoOp_30D070(X86Context& c) {
    return Ret(c);  // 0030D070 ret
}

// UI_NoOp_30D080 (0030D080): an empty function (ret)
void UI_NoOp_30D080(X86Context& c) {
    return Ret(c);  // 0030D080 ret
}

// UI_NoOp_30D090 (0030D090): an empty function (ret)
void UI_NoOp_30D090(X86Context& c) {
    return Ret(c);  // 0030D090 ret
}

// UI_NoOp_30D0A0 (0030D0A0): an empty function (ret)
void UI_NoOp_30D0A0(X86Context& c) {
    return Ret(c);  // 0030D0A0 ret
}

// UI_GetMenu0C (0030DE80): the menu table's word +0xC
void UI_GetMenu0C(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030DE80 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030DE85 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0xCu);  // 0030DE88 mov eax, [ecx+0x0C]
    return Ret(c);  // 0030DE8B ret
}

// UI_GetMenu08 (0030DEF0): the menu table's word +8
void UI_GetMenu08(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0030DEF0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0030DEF5 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 0030DEF8 mov eax, [ecx+0x08]
    return Ret(c);  // 0030DEFB ret
}

// UI_NoOp_30DF60 (0030DF60): an empty function (ret)
void UI_NoOp_30DF60(X86Context& c) {
    return Ret(c);  // 0030DF60 ret
}

// UI_NoOp_30DF70 (0030DF70): an empty function (ret)
void UI_NoOp_30DF70(X86Context& c) {
    return Ret(c);  // 0030DF70 ret
}

// UI_GetPage1C (0030DF90): the current page table's word +0x1C
void UI_GetPage1C(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DF90 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DF95 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x1Cu);  // 0030DF98 mov eax, [ecx+0x1C]
    return Ret(c);  // 0030DF9B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030CFA0) { decomp::UI_GetMenu18(ctx); }
DECOMP_FUNC(0030D010) { decomp::UI_ReturnTrue_30D010(ctx); }
DECOMP_FUNC(0030D020) { decomp::UI_ReturnTrue_30D020(ctx); }
DECOMP_FUNC(0030D030) { decomp::UI_ReturnTrue_30D030(ctx); }
DECOMP_FUNC(0030D050) { decomp::UI_GetCurrentPage(ctx); }
DECOMP_FUNC(0030D070) { decomp::UI_NoOp_30D070(ctx); }
DECOMP_FUNC(0030D080) { decomp::UI_NoOp_30D080(ctx); }
DECOMP_FUNC(0030D090) { decomp::UI_NoOp_30D090(ctx); }
DECOMP_FUNC(0030D0A0) { decomp::UI_NoOp_30D0A0(ctx); }
DECOMP_FUNC(0030DE80) { decomp::UI_GetMenu0C(ctx); }
DECOMP_FUNC(0030DEF0) { decomp::UI_GetMenu08(ctx); }
DECOMP_FUNC(0030DF60) { decomp::UI_NoOp_30DF60(ctx); }
DECOMP_FUNC(0030DF70) { decomp::UI_NoOp_30DF70(ctx); }
DECOMP_FUNC(0030DF90) { decomp::UI_GetPage1C(ctx); }
