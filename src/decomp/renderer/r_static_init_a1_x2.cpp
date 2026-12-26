// renderer/r_static_init: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// SetVec4 (003769E0)
// a vector of four 32-bit lanes stored at `va`, and left in an xmm register as the game's code leaves it
void SetVec4(X86Context& c) {
    Push(c, c.ebp);  // 003769E0 push ebp
    c.ebp = c.esp;  // 003769E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003769E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003769E6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 003769E9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 003769EC movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003769F4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003769FA movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376A00 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00376A06 movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 00376A0B movaps xmm0, [esp]
    M128(0x9717E0u) = c.xmm[0];  // 00376A0F movaps [0x009717E0], xmm0
    c.esp = c.ebp;  // 00376A16 mov esp, ebp
    c.ebp = Pop(c);  // 00376A18 pop ebp
    return Ret(c);  // 00376A19 ret
}

// SetVec4_003785E0 (003785E0)
// a vector of four 32-bit lanes stored at `va`, and left in an xmm register as the game's code leaves it
void SetVec4_003785E0(X86Context& c) {
    Push(c, c.ebp);  // 003785E0 push ebp
    c.ebp = c.esp;  // 003785E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003785E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003785E6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 003785E9 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003785EC movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003785F2 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 003785F8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00378600 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00378606 movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 0037860B movaps xmm0, [esp]
    M128(0x903C70u) = c.xmm[0];  // 0037860F movaps [0x00903C70], xmm0
    c.esp = c.ebp;  // 00378616 mov esp, ebp
    c.ebp = Pop(c);  // 00378618 pop ebp
    return Ret(c);  // 00378619 ret
}

// SetVec4_00378D40 (00378D40)
// a vector of four 32-bit lanes stored at `va`, and left in an xmm register as the game's code leaves it
void SetVec4_00378D40(X86Context& c) {
    Push(c, c.ebp);  // 00378D40 push ebp
    c.ebp = c.esp;  // 00378D41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00378D43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00378D46 sub esp, 0x10
    LoadSS(c, 0, R32(0x7C5000u));  // 00378D49 movss xmm0, dword ptr [0x007C5000]
    c.xmm[1] = M128(0x7C52D0u);  // 00378D51 movaps xmm1, [0x007C52D0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00378D58 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00378D5E movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00378D64 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00378D6A movss [esp], xmm0
    c.xmm[0] = M128(c.esp);  // 00378D6F movaps xmm0, [esp]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00378D73 xorps xmm1, xmm0
    M128(0x909EE0u) = c.xmm[0];  // 00378D76 movaps [0x00909EE0], xmm0
    M128(0x909EF0u) = c.xmm[1];  // 00378D7D movaps [0x00909EF0], xmm1
    c.esp = c.ebp;  // 00378D84 mov esp, ebp
    c.ebp = Pop(c);  // 00378D86 pop ebp
    return Ret(c);  // 00378D87 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003769E0) { decomp::exact::SetVec4(ctx); }
DECOMP_FUNC(003785E0) { decomp::exact::SetVec4_003785E0(ctx); }
DECOMP_FUNC(00378D40) { decomp::exact::SetVec4_00378D40(ctx); }
