// qcommon/heap: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000429E0 (000429E0): not in the symbol list
void Func_000429E0(X86Context& c) {
    c.ecx = R32(0x8FFAC4u);  // 000429E0 mov ecx, [0x008FFAC4]
    c.eax = R32(0x8FFF58u);  // 000429E6 mov eax, [0x008FFF58]
    c.eax = c.eax + c.ecx;  // 000429EB add eax, ecx
    c.eax = c.eax + R32(0x9003ECu);  // 000429ED add eax, [0x009003EC]
    c.eax = c.eax + R32(0x900880u);  // 000429F3 add eax, [0x00900880]
    c.eax = c.eax + R32(0x900D14u);  // 000429F9 add eax, [0x00900D14]
    c.eax = c.eax + R32(0x9011A8u);  // 000429FF add eax, [0x009011A8]
    c.eax = c.eax + R32(0x90163Cu);  // 00042A05 add eax, [0x0090163C]
    c.eax = c.eax + R32(0x901AD0u);  // 00042A0B add eax, [0x00901AD0]
    return Ret(c);  // 00042A11 ret
}

// Func_00042AA0 (00042AA0): not in the symbol list
void Func_00042AA0(X86Context& c) {
    return Ret(c);  // 00042AA0 ret
}

// Func_00042AB0 (00042AB0): not in the symbol list
void Func_00042AB0(X86Context& c) {
    c.eax = 0u;  // 00042AB0 xor eax, eax
    return Ret(c);  // 00042AB2 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000429E0) { decomp::exact::Func_000429E0(ctx); }
DECOMP_FUNC(00042AA0) { decomp::exact::Func_00042AA0(ctx); }
DECOMP_FUNC(00042AB0) { decomp::exact::Func_00042AB0(ctx); }
