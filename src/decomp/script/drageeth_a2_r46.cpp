// script / DRAGEETH mission section, agent 2 round 46: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_TailJump_7A7360_7A81B0 (007A81B0): a tail jump to LevelScript_dragons_teeth_InternalMain (0x7A7360)
void BroLvl_drageeth_TailJump_7A7360_7A81B0(X86Context& c) {
    return Jump(c, 0x007A7360);  // 007A81B0 jmp 0x007A7360
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007A81B0) { decomp::BroLvl_drageeth_TailJump_7A7360_7A81B0(ctx); }
