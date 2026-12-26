// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SV_GameRestartFrame (002A86E0)
// SV_GameRestartFrame: the game module told of a restart (VM_Call 8 with arg and 0x00964cd0) under the in-game-call
// flag, then asked for its restart state (VM_Call 0x13, kept at 0x0092f094 and returned). The game's second call
// finds the first call's arguments still on the stack after its own
void SV_GameRestartFrame(X86Context& c) {
    uint32_t ua = 0;
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002A86E0 inc [0x0093FC28]
    ua = R32(0x93FC28u);
    c.eax = 0x1u;  // 002A86E6 mov eax, 0x01
    if (ua == 0) {  // 002A86EB jnz 0x002A86F2
        W32(0x93FC28u, c.eax);  // 002A86ED mov [0x0093FC28], eax
    }
    c.edx = R32(0x95F50Cu);  // 002A86F2 mov edx, [0x0095F50C]
    W32(0x95F510u, c.eax);  // 002A86F8 mov [0x0095F510], eax
    c.eax = R32(0x964CD0u);  // 002A86FD mov eax, [0x00964CD0]
    Push(c, c.eax);  // 002A8702 push eax
    Push(c, c.ecx);  // 002A8703 push ecx
    Push(c, 0x8u);  // 002A8704 push 0x08
    CallAt(c, 0x002A84E0, 0x002A870B);  // 002A8706 call 0x002A84E0
    c.edx = R32(0x95F50Cu);  // 002A870B mov edx, [0x0095F50C]
    Push(c, 0x13u);  // 002A8711 push 0x13
    W32(0x95F510u, 0x0u);  // 002A8713 mov dword ptr [0x0095F510], 0x00
    CallAt(c, 0x002A84E0, 0x002A8722);  // 002A871D call 0x002A84E0
    c.esp = c.esp + 0x10u;  // 002A8722 add esp, 0x10
    W32(0x92F094u, c.eax);  // 002A8725 mov [0x0092F094], eax
    return Ret(c);  // 002A872A ret
}

// SV_RunGameFrame (002F2E40)
// SV_RunGameFrame: the game module's frame (G_RunFrame 0x00274660) run for time with the in-game-call flag set; eax
// as G_RunFrame leaves it
void SV_RunGameFrame(X86Context& c) {
    uint32_t ua = 0;
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002F2E40 inc [0x0093FC28]
    ua = R32(0x93FC28u);
    c.eax = 0x1u;  // 002F2E46 mov eax, 0x01
    if (ua == 0) {  // 002F2E4B jnz 0x002F2E52
        W32(0x93FC28u, c.eax);  // 002F2E4D mov [0x0093FC28], eax
    }
    W32(0x95F510u, c.eax);  // 002F2E52 mov [0x0095F510], eax
    c.eax = R32(c.esp + 0x4u);  // 002F2E57 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002F2E5B push eax
    CallAt(c, 0x00274660, 0x002F2E61);  // 002F2E5C call 0x00274660
    c.esp = c.esp + 0x4u;  // 002F2E61 add esp, 0x04
    W32(0x95F510u, 0x0u);  // 002F2E64 mov dword ptr [0x0095F510], 0x00
    return Ret(c);  // 002F2E6E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002A86E0) { decomp::exact::SV_GameRestartFrame(ctx); }
DECOMP_FUNC(002F2E40) { decomp::exact::SV_RunGameFrame(ctx); }
