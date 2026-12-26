// qcommon/heap_flag_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Heap_SetFlag_00042450 (00042450)
void Heap_SetFlag_00042450(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00042450 mov al, byte ptr [esp+0x04]
    W8(0x901AECu, uint8_t((c.eax & 0xFF)));  // 00042454 mov byte ptr [0x00901AEC], al
    return Ret(c);  // 00042459 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00042450) { decomp::exact::Heap_SetFlag_00042450(ctx); }
