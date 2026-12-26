// anim/nal_float4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// NAL_PackedEntropyFloat4_BeginBlock (00080070)
void NAL_PackedEntropyFloat4_BeginBlock(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00080070 sub esp, 0x08
    return Jump(c, 0x00080073);  // 00080070 runs on into 00080073
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00080070) { decomp::exact::NAL_PackedEntropyFloat4_BeginBlock(ctx); }
