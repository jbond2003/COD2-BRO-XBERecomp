// effects/param_set: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00042980 (00042980): not in the symbol list
void Func_00042980(X86Context& c) {
    return Ret(c);  // 00042980 ret
}

// Func_00042990 (00042990): not in the symbol list
void Func_00042990(X86Context& c) {
    return Ret(c);  // 00042990 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00042980) { decomp::exact::Func_00042980(ctx); }
DECOMP_FUNC(00042990) { decomp::exact::Func_00042990(ctx); }
