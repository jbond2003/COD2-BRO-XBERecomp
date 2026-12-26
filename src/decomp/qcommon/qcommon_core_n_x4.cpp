// qcommon/qcommon_core_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// DlgManager_ManagerDeletingDtor_242C0 (000242C0): DlgManager; as MANAGER_DELETING_DTOR(000242C0, 0x00837728) was
void DlgManager_ManagerDeletingDtor_242C0(X86Context& c) {
    Push(c, c.esi);  // 000242C0 push esi
    c.esi = c.ecx;  // 000242C1 mov esi, ecx
    W32(c.esi, 0x837728u);  // 000242C3 mov dword ptr [esi], 0x837728
    CallAt(c, 0x0028D7D0, 0x000242CE);  // 000242C9 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000242D3 jz 0x000242DE
        Push(c, c.esi);  // 000242D5 push esi
        CallAt(c, 0x000428D0, 0x000242DB);  // 000242D6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000242DB add esp, 0x04
    }
    c.eax = c.esi;  // 000242DE mov eax, esi
    c.esi = Pop(c);  // 000242E0 pop esi
    return Ret(c, 0x4);  // 000242E1 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000242C0) { decomp::exact::DlgManager_ManagerDeletingDtor_242C0(ctx); }
