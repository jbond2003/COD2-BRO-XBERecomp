// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000A6E20 (000A6E20): not in the symbol list
void Func_000A6E20(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A6E20 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A6E26 jnz 0x000A6E2D
        return Jump(c, 0x003E7440);  // 000A6E28 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A6E2D shl eax, 0x02
    Push(c, c.eax);  // 000A6E30 push eax
    CallAt(c, 0x003E7490, 0x000A6E36);  // 000A6E31 call 0x003E7490
    return Ret(c);  // 000A6E36 ret
}

// Func_000A8360 (000A8360): not in the symbol list
void Func_000A8360(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A8360 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A8366 jnz 0x000A836D
        return Jump(c, 0x003E7440);  // 000A8368 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A836D shl eax, 0x02
    Push(c, c.eax);  // 000A8370 push eax
    CallAt(c, 0x003E7490, 0x000A8376);  // 000A8371 call 0x003E7490
    return Ret(c);  // 000A8376 ret
}

// Func_000A8D80 (000A8D80): not in the symbol list
void Func_000A8D80(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A8D80 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A8D86 jnz 0x000A8D8D
        return Jump(c, 0x003E7440);  // 000A8D88 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A8D8D shl eax, 0x02
    Push(c, c.eax);  // 000A8D90 push eax
    CallAt(c, 0x003E7490, 0x000A8D96);  // 000A8D91 call 0x003E7490
    return Ret(c);  // 000A8D96 ret
}

// Func_000A9880 (000A9880): not in the symbol list
void Func_000A9880(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000A9880 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000A9886 jnz 0x000A988D
        return Jump(c, 0x003E7440);  // 000A9888 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000A988D shl eax, 0x02
    Push(c, c.eax);  // 000A9890 push eax
    CallAt(c, 0x003E7490, 0x000A9896);  // 000A9891 call 0x003E7490
    return Ret(c);  // 000A9896 ret
}

// Func_000AA350 (000AA350): not in the symbol list
void Func_000AA350(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000AA350 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000AA356 jnz 0x000AA35D
        return Jump(c, 0x003E7440);  // 000AA358 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000AA35D shl eax, 0x02
    Push(c, c.eax);  // 000AA360 push eax
    CallAt(c, 0x003E7490, 0x000AA366);  // 000AA361 call 0x003E7490
    return Ret(c);  // 000AA366 ret
}

// Func_000AAE60 (000AAE60): not in the symbol list
void Func_000AAE60(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000AAE60 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000AAE66 jnz 0x000AAE6D
        return Jump(c, 0x003E7440);  // 000AAE68 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000AAE6D shl eax, 0x02
    Push(c, c.eax);  // 000AAE70 push eax
    CallAt(c, 0x003E7490, 0x000AAE76);  // 000AAE71 call 0x003E7490
    return Ret(c);  // 000AAE76 ret
}

// Func_000AB8C0 (000AB8C0): not in the symbol list
void Func_000AB8C0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000AB8C0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000AB8C6 jnz 0x000AB8CD
        return Jump(c, 0x003E7440);  // 000AB8C8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000AB8CD shl eax, 0x02
    Push(c, c.eax);  // 000AB8D0 push eax
    CallAt(c, 0x003E7490, 0x000AB8D6);  // 000AB8D1 call 0x003E7490
    return Ret(c);  // 000AB8D6 ret
}

// Func_000AC380 (000AC380): not in the symbol list
void Func_000AC380(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000AC380 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000AC386 jnz 0x000AC38D
        return Jump(c, 0x003E7440);  // 000AC388 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000AC38D shl eax, 0x02
    Push(c, c.eax);  // 000AC390 push eax
    CallAt(c, 0x003E7490, 0x000AC396);  // 000AC391 call 0x003E7490
    return Ret(c);  // 000AC396 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000A6E20) { decomp::exact::Func_000A6E20(ctx); }
DECOMP_FUNC(000A8360) { decomp::exact::Func_000A8360(ctx); }
DECOMP_FUNC(000A8D80) { decomp::exact::Func_000A8D80(ctx); }
DECOMP_FUNC(000A9880) { decomp::exact::Func_000A9880(ctx); }
DECOMP_FUNC(000AA350) { decomp::exact::Func_000AA350(ctx); }
DECOMP_FUNC(000AAE60) { decomp::exact::Func_000AAE60(ctx); }
DECOMP_FUNC(000AB8C0) { decomp::exact::Func_000AB8C0(ctx); }
DECOMP_FUNC(000AC380) { decomp::exact::Func_000AC380(ctx); }
