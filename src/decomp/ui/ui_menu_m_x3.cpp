// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00331D70 (00331D70): not in the symbol list
void Func_00331D70(X86Context& c) {
    c.eax = R32(0x95F4CCu);  // 00331D70 mov eax, [0x0095F4CC]
    Push(c, 0x82CBE0u);  // 00331D75 push 0x82CBE0
    CallAt(c, 0x002CE520, 0x00331D7F);  // 00331D7A call 0x002CE520
    return Ret(c);  // 00331D7F ret
}

// Func_00331E70 (00331E70): not in the symbol list
void Func_00331E70(X86Context& c) {
    Push(c, 0x1Cu);  // 00331E70 push 0x1C
    CallAt(c, 0x00042C10, 0x00331E77);  // 00331E72 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00331E77 add esp, 0x04
    if (c.eax != 0) {  // 00331E7C jz 0x00331E88
        Push(c, c.eax);  // 00331E7E push eax
        CallAt(c, 0x00331680, 0x00331E84);  // 00331E7F call 0x00331680
        W32(c.esi + 0x2Cu, c.eax);  // 00331E84 mov [esi+0x2C], eax
        return Ret(c);  // 00331E87 ret
    }
    c.eax = 0u;  // 00331E88 xor eax, eax
    W32(c.esi + 0x2Cu, c.eax);  // 00331E8A mov [esi+0x2C], eax
    return Ret(c);  // 00331E8D ret
}

// Func_003346B0 (003346B0): not in the symbol list
void Func_003346B0(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 003346B0 mov al, 0x01
    return Ret(c);  // 003346B2 ret
}

// Func_003346C0 (003346C0): not in the symbol list
void Func_003346C0(X86Context& c) {
    Push(c, 0x8u);  // 003346C0 push 0x08
    CallAt(c, 0x000D0C90, 0x003346C7);  // 003346C2 call 0x000D0C90
    c.eax = R32(c.esp + 0xCu);  // 003346C7 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 003346CB push eax
    CallAt(c, 0x000D1B40, 0x003346D1);  // 003346CC call 0x000D1B40
    c.ecx = R32(c.esp + 0xCu);  // 003346D1 mov ecx, [esp+0x0C]
    W32(c.ecx, c.eax);  // 003346D5 mov [ecx], eax
    c.esp = c.esp + 0x8u;  // 003346D7 add esp, 0x08
    SetLow8(c.eax, 0x1u);  // 003346DA mov al, 0x01
    return Ret(c, 0x8);  // 003346DC ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00331D70) { decomp::exact::Func_00331D70(ctx); }
DECOMP_FUNC(00331E70) { decomp::exact::Func_00331E70(ctx); }
DECOMP_FUNC(003346B0) { decomp::exact::Func_003346B0(ctx); }
DECOMP_FUNC(003346C0) { decomp::exact::Func_003346C0(ctx); }
