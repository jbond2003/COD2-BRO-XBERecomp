// ui / fe_profile, agent 3 round 17: small functions (0x30DA60, 0x30DA70, 0x30DA80, 0x30DA90).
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

// UI_GetPage38 (0030DA60): the current page table's word +0x38
void UI_GetPage38(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DA60 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DA65 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x38u);  // 0030DA68 mov eax, [ecx+0x38]
    return Ret(c);  // 0030DA6B ret
}

// UI_ProfileSignal0 (0030DA70): (ecx the menu) its owner's (+8) +0xC called with 0
void UI_ProfileSignal0(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8u);  // 0030DA70 mov ecx, [ecx+0x08]
    c.eax = R32(c.ecx);  // 0030DA73 mov eax, [ecx]
    W32(c.esp + 0x4u, 0x0u);  // 0030DA75 mov dword ptr [esp+0x04], 0x00
    return Jump(c, R32(c.eax + 0xCu));  // 0030DA7D jmp [eax+0x0C]
}

// UI_NoOp_30DA80 (0030DA80): an empty function (ret)
void UI_NoOp_30DA80(X86Context& c) {
    return Ret(c);  // 0030DA80 ret
}

// UI_GetPage34 (0030DA90): the current page table's word +0x34
void UI_GetPage34(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 0030DA90 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0030DA95 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x34u);  // 0030DA98 mov eax, [ecx+0x34]
    return Ret(c);  // 0030DA9B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030DA60) { decomp::UI_GetPage38(ctx); }
DECOMP_FUNC(0030DA70) { decomp::UI_ProfileSignal0(ctx); }
DECOMP_FUNC(0030DA80) { decomp::UI_NoOp_30DA80(ctx); }
DECOMP_FUNC(0030DA90) { decomp::UI_GetPage34(ctx); }
