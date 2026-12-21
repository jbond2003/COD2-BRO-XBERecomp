// script / GELA mission section, agent 2 round 46: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_Event8Apc_Message_5B81C0 (005B81C0): a piece of BroLvl_gela_Event8Apc (+0x130); the message "Ambient rangers move down the street." sent; the texts Ambient rangers move down the street.; calls ScrCall_SendGameMessageBoldCStr_GELA; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_Event8Apc_Message, 0x005C4720, of GELA)
void BroLvl_gela_Event8Apc_Message_5B81C0(X86Context& c) {
    W32(c.esp + 0x4u, 0x40800000u);  // 005B81C0 mov dword ptr [esp+0x04], 0x40800000
    return Jump(c, 0x0011E4F0);  // 005B81C8 jmp 0x0011E4F0
}

// BroLvl_gela_TailJump_6010A0_601CF0 (00601CF0): a tail jump to 0x6010A0
void BroLvl_gela_TailJump_6010A0_601CF0(X86Context& c) {
    return Jump(c, 0x006010A0);  // 00601CF0 jmp 0x006010A0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B81C0) { decomp::BroLvl_gela_Event8Apc_Message_5B81C0(ctx); }
DECOMP_FUNC(00601CF0) { decomp::BroLvl_gela_TailJump_6010A0_601CF0(ctx); }
