// renderer/shaders_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000508B0 (000508B0): not in the symbol list
void Func_000508B0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000508B0 sub esp, 0x20
    Push(c, 0x7B665Cu);  // 000508B3 push 0x7B665C
    c.ecx = c.esp + 0x4u;  // 000508B8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x000508C1);  // 000508BC call 0x00011060
    Push(c, 0x508A0u);  // 000508C1 push 0x508A0
    c.eax = c.esp + 0x4u;  // 000508C6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 000508CA push eax
    c.ecx = 0x902AD4u;  // 000508CB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x000508D5);  // 000508D0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 000508D5 add esp, 0x20
    return Ret(c);  // 000508D8 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000508B0) { decomp::exact::Func_000508B0(ctx); }
