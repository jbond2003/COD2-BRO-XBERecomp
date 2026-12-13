// qcommon / qcommon_fs, agent 3 round 21: small functions (0x2B1370, 0x2B1390, 0x30C370).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// NET_AdrMatch (002B1370): (two addresses on the stack) 1 when NET_CompareAdr finds them equal
void NET_AdrMatch(X86Context& c) {
    c.edx = c.esp + 0x18u;  // 002B1370 lea edx, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 002B1374 lea eax, [esp+0x04]
    CallAt(c, 0x002AA260, 0x002B137D);  // 002B1378 call 0x002AA260
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 002B137D neg eax; sbb eax, eax
    c.eax = c.eax + 1u;  // 002B1381 inc eax
    return Ret(c);  // 002B1382 ret
}

// NET_BaseAdrMatch (002B1390): (two addresses on the stack) 1 when NET_CompareBaseAdr finds them equal
void NET_BaseAdrMatch(X86Context& c) {
    c.edx = c.esp + 0x18u;  // 002B1390 lea edx, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 002B1394 lea eax, [esp+0x04]
    CallAt(c, 0x002AA3D0, 0x002B139D);  // 002B1398 call 0x002AA3D0
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 002B139D neg eax; sbb eax, eax
    c.eax = c.eax + 1u;  // 002B13A1 inc eax
    return Ret(c);  // 002B13A2 ret
}

// Save_IsNoDevice (0030C370): 1 when Save_GetFreeSpace returns -11
void Save_IsNoDevice(X86Context& c) {
    c.eax = c.esp - 0x20u;  // 0030C370 lea eax, [esp-0x20]
    c.esp = c.esp - 0x20u;  // 0030C374 sub esp, 0x20
    Push(c, c.eax);  // 0030C377 push eax
    CallAt(c, 0x000D1B40, 0x0030C37D);  // 0030C378 call 0x000D1B40
    c.eax = c.eax - 0xFFFFFFF5u;  // 0030C37D sub eax, 0xFFFFFFF5
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0030C380 neg eax; sbb eax, eax
    c.eax = c.eax + 1u;  // 0030C384 inc eax
    c.esp = c.esp + 0x24u;  // 0030C385 add esp, 0x24
    return Ret(c);  // 0030C388 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002B1370) { decomp::NET_AdrMatch(ctx); }
DECOMP_FUNC(002B1390) { decomp::NET_BaseAdrMatch(ctx); }
DECOMP_FUNC(0030C370) { decomp::Save_IsNoDevice(ctx); }
