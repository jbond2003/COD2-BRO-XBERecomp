// client/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000D0C20 (000D0C20): not in the symbol list
void Func_000D0C20(X86Context& c) {
    c.eax = c.ecx;  // 000D0C20 mov eax, ecx
    return Ret(c);  // 000D0C22 ret
}

// Func_000D0C30 (000D0C30): not in the symbol list
void Func_000D0C30(X86Context& c) {
    return Ret(c);  // 000D0C30 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000D0C20) { decomp::exact::Func_000D0C20(ctx); }
DECOMP_FUNC(000D0C30) { decomp::exact::Func_000D0C30(ctx); }
