// ui / fe_main, agent 1 round 18: two small screen methods, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// UIScreen_SetField14 (000241C0): (ecx the screen; value, ret 4) +0x14 set
void UIScreen_SetField14(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000241C0 mov eax, [esp+0x04]
    W32(c.ecx + 0x14u, c.eax);  // 000241C4 mov [ecx+0x14], eax
    return Ret(c, 0x4);  // 000241C7 ret 0x04
}

// ReturnTrue_24220 (00024220): al 1 (a shared vtable entry of UI texts and others)
void ReturnTrue_24220(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 00024220 mov al, 0x01
    return Ret(c);  // 00024222 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000241C0) { decomp::UIScreen_SetField14(ctx); }
DECOMP_FUNC(00024220) { decomp::ReturnTrue_24220(ctx); }
