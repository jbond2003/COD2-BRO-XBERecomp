// ui / fe_main, agent 3 round 18: small functions (0x2932E0, 0x2AC3E0).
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

// UI_AddListener (002932E0): (edi the item, esi the list; ret 4) the item's +0x1C called and the item added when there
// is room
void UI_AddListener(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002932E0 mov ecx, [esp+0x04]
    c.eax = R32(c.edi);  // 002932E4 mov eax, [edi]
    Push(c, c.ecx);  // 002932E6 push ecx
    c.ecx = c.edi;  // 002932E7 mov ecx, edi
    CallAt(c, R32(c.eax + 0x1Cu), 0x002932EC);  // 002932E9 call [eax+0x1C]
    c.eax = R32(c.esi + 0x804u);  // 002932EC mov eax, [esi+0x804]
    if (int32_t(c.eax) < int32_t(0x40u)) {  // 002932F5 jnl 0x00293304
        W32(c.esi + c.eax * 4 + 0x808u, c.edi);  // 002932F7 mov [esi+eax*4+0x808], edi
        W32(c.esi + 0x804u, R32(c.esi + 0x804u) + 1u);  // 002932FE inc [esi+0x804]
    }
    return Ret(c, 0x4);  // 00293304 ret 0x04
}

// UI_GetScreenSize (002AC3E0): the screen size from the import at 0x9284FC saved in 0x964CD0
void UI_GetScreenSize(X86Context& c) {
    Push(c, c.ecx);  // 002AC3E0 push ecx
    c.eax = c.esp;  // 002AC3E1 lea eax, [esp]
    Push(c, c.eax);  // 002AC3E4 push eax
    Push(c, c.ecx);  // 002AC3E5 push ecx
    CallAt(c, R32(0x9284FCu), 0x002AC3EC);  // 002AC3E6 call [0x009284FC]
    c.edx = R32(c.esp + 0x8u);  // 002AC3EC mov edx, [esp+0x08]
    W32(0x964CD0u, c.edx);  // 002AC3F0 mov [0x00964CD0], edx
    c.esp = c.esp + 0xCu;  // 002AC3F6 add esp, 0x0C
    return Ret(c);  // 002AC3F9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002932E0) { decomp::UI_AddListener(ctx); }
DECOMP_FUNC(002AC3E0) { decomp::UI_GetScreenSize(ctx); }
