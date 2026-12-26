// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// BonusMaterialsMenu_Dtor (00012F80)
// panel +0x34, child +0x38
void BonusMaterialsMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012F80 push esi
    c.esi = c.eax;  // 00012F81 mov esi, eax
    Push(c, c.edi);  // 00012F83 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012F84 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x82A708u);  // 00012F89 mov dword ptr [esi], 0x82A708
    if (ua != 0) {  // 00012F8F jz 0x00012FCD
        c.eax = c.edi;  // 00012F91 mov eax, edi
        CallAt(c, 0x00316620, 0x00012F98);  // 00012F93 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012F98 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 00012F9D jz 0x00012FAF
            Push(c, c.eax);  // 00012F9F push eax
            CallAt(c, 0x000939B0, 0x00012FA5);  // 00012FA0 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012FA5 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012FA8 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 00012FAF mov eax, [edi]
        if (c.eax != 0) {  // 00012FB3 jz 0x00012FC4
            Push(c, c.eax);  // 00012FB5 push eax
            CallAt(c, 0x000939B0, 0x00012FBB);  // 00012FB6 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012FBB add esp, 0x04
            W32(c.edi, 0x0u);  // 00012FBE mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012FC4 push edi
        CallAt(c, 0x000428D0, 0x00012FCA);  // 00012FC5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012FCA add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 00012FCD mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00012FD2 jz 0x00012FDA
        c.eax = R32(c.ecx);  // 00012FD4 mov eax, [ecx]
        Push(c, 0x1u);  // 00012FD6 push 0x01
        CallAt(c, R32(c.eax), 0x00012FDA);  // 00012FD8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 00012FDA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x00012FE5);  // 00012FE0 call 0x0032EA00
    c.edi = Pop(c);  // 00012FE5 pop edi
    c.esi = Pop(c);  // 00012FE6 pop esi
    return Ret(c);  // 00012FE7 ret
}

// Func_00012FF0 (00012FF0)
// its select method (vtable entry): the menu in ecx, the item on the stack (ret 4)
void Func_00012FF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00012FF0 mov eax, [esp+0x04]
    CallAt(c, 0x00335730, 0x00012FF9);  // 00012FF4 call 0x00335730
    return Ret(c, 0x4);  // 00012FF9 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00012F80) { decomp::exact::BonusMaterialsMenu_Dtor(ctx); }
DECOMP_FUNC(00012FF0) { decomp::exact::Func_00012FF0(ctx); }
