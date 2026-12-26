// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// UIRoot_DeletingDtor (00013670)
void UIRoot_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00013670 push esi
    c.esi = c.ecx;  // 00013671 mov esi, ecx
    CallAt(c, 0x0030F470, 0x00013678);  // 00013673 call 0x0030F470
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001367D jz 0x00013688
        Push(c, c.esi);  // 0001367F push esi
        CallAt(c, 0x000428D0, 0x00013685);  // 00013680 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013685 add esp, 0x04
    }
    c.eax = c.esi;  // 00013688 mov eax, esi
    c.esi = Pop(c);  // 0001368A pop esi
    return Ret(c, 0x4);  // 0001368B ret 0x04
}

// UIOptionItem_DeletingDtor (000136C0)
void UIOptionItem_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000136C0 push esi
    c.esi = c.ecx;  // 000136C1 mov esi, ecx
    Push(c, c.esi);  // 000136C3 push esi
    CallAt(c, 0x0032E5E0, 0x000136C9);  // 000136C4 call 0x0032E5E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000136CE jz 0x000136D9
        Push(c, c.esi);  // 000136D0 push esi
        CallAt(c, 0x000428D0, 0x000136D6);  // 000136D1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000136D6 add esp, 0x04
    }
    c.eax = c.esi;  // 000136D9 mov eax, esi
    c.esi = Pop(c);  // 000136DB pop esi
    return Ret(c, 0x4);  // 000136DC ret 0x04
}

// DialogMgr_DeletingDtor (000137A0)
void DialogMgr_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000137A0 push esi
    c.esi = c.ecx;  // 000137A1 mov esi, ecx
    CallAt(c, 0x0032DF40, 0x000137A8);  // 000137A3 call 0x0032DF40
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000137AD jz 0x000137B8
        Push(c, c.esi);  // 000137AF push esi
        CallAt(c, 0x000428D0, 0x000137B5);  // 000137B0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000137B5 add esp, 0x04
    }
    c.eax = c.esi;  // 000137B8 mov eax, esi
    c.esi = Pop(c);  // 000137BA pop esi
    return Ret(c, 0x4);  // 000137BB ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00013670) { decomp::exact::UIRoot_DeletingDtor(ctx); }
DECOMP_FUNC(000136C0) { decomp::exact::UIOptionItem_DeletingDtor(ctx); }
DECOMP_FUNC(000137A0) { decomp::exact::DialogMgr_DeletingDtor(ctx); }
