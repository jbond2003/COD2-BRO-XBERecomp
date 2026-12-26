// renderer/r_static_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// StaticInit_NalConfig (00379DE0)
// the NAL config's pointer (0x008bb124) set to its defaults (0x0083760c)
void StaticInit_NalConfig(X86Context& c) {
    W32(0x8BB124u, 0x83760Cu);  // 00379DE0 mov dword ptr [0x008BB124], 0x83760C
    return Ret(c);  // 00379DEA ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00379DE0) { decomp::exact::StaticInit_NalConfig(ctx); }
