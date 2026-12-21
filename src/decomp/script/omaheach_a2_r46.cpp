// script / OMAHEACH mission section, agent 2 round 46: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaheach_TailJump_6CFEA0_6D0390 (006D0390): a tail jump to BroLvl_omaha_beach_LevelScript_omaha_beach_InternalMain_WaitLoop_6CFEA0 (0x6CFEA0)
void BroLvl_omaheach_TailJump_6CFEA0_6D0390(X86Context& c) {
    return Jump(c, 0x006CFEA0);  // 006D0390 jmp 0x006CFEA0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D0390) { decomp::BroLvl_omaheach_TailJump_6CFEA0_6D0390(ctx); }
