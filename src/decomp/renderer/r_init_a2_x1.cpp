// renderer/r_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AnimScriptNode_DeletingDtor (0001D880)
// deleting destructors that only put the base back (vtable 0x00832634 and 0x0083261c); this in eax
void AnimScriptNode_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001D880 push esi
    c.esi = c.ecx;  // 0001D881 mov esi, ecx
    W32(c.esi, 0x832634u);  // 0001D883 mov dword ptr [esi], 0x832634
    CallAt(c, 0x0028D7D0, 0x0001D88E);  // 0001D889 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001D893 jz 0x0001D89E
        Push(c, c.esi);  // 0001D895 push esi
        CallAt(c, 0x000428D0, 0x0001D89B);  // 0001D896 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001D89B add esp, 0x04
    }
    c.eax = c.esi;  // 0001D89E mov eax, esi
    c.esi = Pop(c);  // 0001D8A0 pop esi
    return Ret(c, 0x4);  // 0001D8A1 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001D880) { decomp::exact::AnimScriptNode_DeletingDtor(ctx); }
