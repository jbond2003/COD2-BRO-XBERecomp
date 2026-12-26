// qcommon/mem: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000C3840 (000C3840): not in the symbol list
void Func_000C3840(X86Context& c) {
    c.eax = 0x30000u;  // 000C3840 mov eax, 0x30000
    return Ret(c);  // 000C3845 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C3840) { decomp::exact::Func_000C3840(ctx); }
