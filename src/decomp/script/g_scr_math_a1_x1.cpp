// script/g_scr_math: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// PushX87 (00011020)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00011020 fld [esp+0x04]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 00011024 fsin
    return Ret(c);  // 00011026 ret
}

// PushX87_00011030 (00011030)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00011030(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00011030 fld [esp+0x04]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 00011034 fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00011036 fstp st0
    return Ret(c);  // 00011038 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011020) { decomp::exact::PushX87(ctx); }
DECOMP_FUNC(00011030) { decomp::exact::PushX87_00011030(ctx); }
