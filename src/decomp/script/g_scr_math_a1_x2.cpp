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

// PushX87 (00011000)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00011000 fld [esp+0x04]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00011004 fcos
    return Ret(c);  // 00011006 ret
}

// PushX87_00011010 (00011010)
// the answer pushed on the x87 stack, as the game's builtins return it
void PushX87_00011010(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00011010 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00011014 fabs
    return Ret(c);  // 00011016 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011000) { decomp::exact::PushX87(ctx); }
DECOMP_FUNC(00011010) { decomp::exact::PushX87_00011010(ctx); }
