// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SP_FreeEntity (0024FDD0)
// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
void SP_FreeEntity(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024FDD0 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0024FDD4 push 0x00
    Push(c, c.eax);  // 0024FDD6 push eax
    CallAt(c, 0x002BE420, 0x0024FDDC);  // 0024FDD7 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0024FDDC add esp, 0x08
    return Ret(c);  // 0024FDDF ret
}

// SP_FreeEntity_0024FDE0 (0024FDE0)
// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
void SP_FreeEntity_0024FDE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024FDE0 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0024FDE4 push 0x00
    Push(c, c.eax);  // 0024FDE6 push eax
    CallAt(c, 0x002BE420, 0x0024FDEC);  // 0024FDE7 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0024FDEC add esp, 0x08
    return Ret(c);  // 0024FDEF ret
}

// SP_FreeEntity_0024FDF0 (0024FDF0)
// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
void SP_FreeEntity_0024FDF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024FDF0 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0024FDF4 push 0x00
    Push(c, c.eax);  // 0024FDF6 push eax
    CallAt(c, 0x002BE420, 0x0024FDFC);  // 0024FDF7 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0024FDFC add esp, 0x08
    return Ret(c);  // 0024FDFF ret
}

// SP_FreeEntity_0024FE00 (0024FE00)
// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
void SP_FreeEntity_0024FE00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0024FE00 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0024FE04 push 0x00
    Push(c, c.eax);  // 0024FE06 push eax
    CallAt(c, 0x002BE420, 0x0024FE0C);  // 0024FE07 call 0x002BE420
    c.esp = c.esp + 0x8u;  // 0024FE0C add esp, 0x08
    return Ret(c);  // 0024FE0F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024FDD0) { decomp::exact::SP_FreeEntity(ctx); }
DECOMP_FUNC(0024FDE0) { decomp::exact::SP_FreeEntity_0024FDE0(ctx); }
DECOMP_FUNC(0024FDF0) { decomp::exact::SP_FreeEntity_0024FDF0(ctx); }
DECOMP_FUNC(0024FE00) { decomp::exact::SP_FreeEntity_0024FE00(ctx); }
