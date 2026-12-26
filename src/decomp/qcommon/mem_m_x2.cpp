// qcommon/mem: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Mem_AlignedFree (000C3830)
void Mem_AlignedFree(X86Context& c) {
    return Jump(c, 0x000939B0);  // 000C3830 jmp 0x000939B0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C3830) { decomp::exact::Mem_AlignedFree(ctx); }
