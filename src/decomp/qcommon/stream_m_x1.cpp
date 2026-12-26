// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ZoneGraphBase_ManagerDeletingDtor_25880 (00025880): ZoneGraphBase; as MANAGER_DELETING_DTOR(00025880, 0x00838308) was
void ZoneGraphBase_ManagerDeletingDtor_25880(X86Context& c) {
    Push(c, c.esi);  // 00025880 push esi
    c.esi = c.ecx;  // 00025881 mov esi, ecx
    W32(c.esi, 0x838308u);  // 00025883 mov dword ptr [esi], 0x838308
    CallAt(c, 0x0028D7D0, 0x0002588E);  // 00025889 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00025893 jz 0x0002589E
        Push(c, c.esi);  // 00025895 push esi
        CallAt(c, 0x000428D0, 0x0002589B);  // 00025896 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002589B add esp, 0x04
    }
    c.eax = c.esi;  // 0002589E mov eax, esi
    c.esi = Pop(c);  // 000258A0 pop esi
    return Ret(c, 0x4);  // 000258A1 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00025880) { decomp::exact::ZoneGraphBase_ManagerDeletingDtor_25880(ctx); }
