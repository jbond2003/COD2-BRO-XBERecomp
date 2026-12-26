// qcommon/sys_time: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Sys_ReadTimeStamp (001FDA70)
void Sys_ReadTimeStamp(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001FDA70 sub esp, 0x08
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 001FDA73 rdtsc
    W32(c.esp + 0x4u, c.eax);  // 001FDA75 mov [esp+0x04], eax
    W32(c.esp, c.edx);  // 001FDA79 mov [esp], edx
    c.eax = R32(c.esp);  // 001FDA7C mov eax, [esp]
    c.eax = R32(c.esp + 0x4u);  // 001FDA7F mov eax, [esp+0x04]
    c.ecx = 0u;  // 001FDA83 xor ecx, ecx
    c.eax = c.eax | c.ecx;  // 001FDA85 or eax, ecx
    c.esp = c.esp + 0x8u;  // 001FDA87 add esp, 0x08
    return Ret(c);  // 001FDA8A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(001FDA70) { decomp::exact::Sys_ReadTimeStamp(ctx); }
