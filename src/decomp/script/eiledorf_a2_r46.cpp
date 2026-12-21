// script / EILEDORF mission section, agent 2 round 46: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_TailJump_75DEB0_75E540 (0075E540): a tail jump to LevelScript_eilendorf_InternalMain (0x75DEB0)
void BroLvl_eiledorf_TailJump_75DEB0_75E540(X86Context& c) {
    return Jump(c, 0x0075DEB0);  // 0075E540 jmp 0x0075DEB0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0075E540) { decomp::BroLvl_eiledorf_TailJump_75DEB0_75E540(ctx); }
