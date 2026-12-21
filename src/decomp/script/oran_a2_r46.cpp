// script / ORAN mission section, agent 2 round 46: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_TailJump_4AF520_4AF630 (004AF630): a tail jump to LevelScript_oran_InternalMain (0x4AF520)
void BroLvl_oran_TailJump_4AF520_4AF630(X86Context& c) {
    return Jump(c, 0x004AF520);  // 004AF630 jmp 0x004AF520
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004AF630) { decomp::BroLvl_oran_TailJump_4AF520_4AF630(ctx); }
