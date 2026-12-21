// script / TUNISIA mission section, agent 2 round 46: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_TailJump_4DE070_4E0700 (004E0700): a tail jump to BroLvl_tunisia_WaitOnObject_4DE070 (0x4DE070)
void BroLvl_tunisia_TailJump_4DE070_4E0700(X86Context& c) {
    return Jump(c, 0x004DE070);  // 004E0700 jmp 0x004DE070
}

// BroLvl_tunisia_TailJump_4E8AC0_4E8DE0 (004E8DE0): a tail jump to BroLvl_tunisia_LevelScript_tunisia_InternalMain_RunOn_4E8AC0 (0x4E8AC0)
void BroLvl_tunisia_TailJump_4E8AC0_4E8DE0(X86Context& c) {
    return Jump(c, 0x004E8AC0);  // 004E8DE0 jmp 0x004E8AC0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004E0700) { decomp::BroLvl_tunisia_TailJump_4DE070_4E0700(ctx); }
DECOMP_FUNC(004E8DE0) { decomp::BroLvl_tunisia_TailJump_4E8AC0_4E8DE0(ctx); }
