// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// MemStream_Destroy (000555F0)
// MemStream_Destroy: the memory stream's vtable, its data freed when it owns it, then the base vtable. eax's low byte
// the ownership flag (eax the data, or Z_Free's eax, when it owns data)
void MemStream_Destroy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000555F0 push esi
    c.esi = c.ecx;  // 000555F1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 000555F3 mov al, byte ptr [esi+0x10]
    ua = (c.eax & 0xFF);
    W32(c.esi, 0x7BAD98u);  // 000555F8 mov dword ptr [esi], 0x7BAD98
    if (ua == 0) goto loc_00055610;  // 000555FE jz 0x00055610
    c.eax = R32(c.esi + 0x4u);  // 00055600 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00055610;  // 00055605 jz 0x00055610
    Push(c, c.eax);  // 00055607 push eax
    CallAt(c, 0x000428D0, 0x0005560D);  // 00055608 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0005560D add esp, 0x04
loc_00055610:
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x7BAD80u);  // 00055615 mov dword ptr [esi], 0x7BAD80
    if ((ua & ub) != 0) {  // 0005561B jz 0x00055626
        Push(c, c.esi);  // 0005561D push esi
        CallAt(c, 0x000428D0, 0x00055623);  // 0005561E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00055623 add esp, 0x04
    }
    c.eax = c.esi;  // 00055626 mov eax, esi
    c.esi = Pop(c);  // 00055628 pop esi
    return Ret(c, 0x4);  // 00055629 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000555F0) { decomp::exact::MemStream_Destroy(ctx); }
