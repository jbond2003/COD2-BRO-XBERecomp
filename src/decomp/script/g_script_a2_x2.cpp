// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// G_SetMovedir (002D70A0)
// the move direction of the angles: straight up (0x008feefc) and down (0x008feee4) angles give their fixed
// directions, others the forward vector of pitch and yaw (cos p cos y, cos p sin y, -sin p); the angles then cleared.
// The sines and cosines land in the game's own stack places.
void G_SetMovedir(X86Context& c) {
    LoadSS(c, 0, R32(c.esi));  // 002D70A0 movss xmm0, dword ptr [esi]
    c.esp = c.esp - 0x10u;  // 002D70A4 sub esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEEFCu)));  // 002D70AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7113;  // 002D70B2 jp 0x002D7113
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002D70B4 movss xmm0, dword ptr [esi+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEF00u)));  // 002D70C0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7113;  // 002D70C4 jp 0x002D7113
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002D70C6 movss xmm0, dword ptr [esi+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEF04u)));  // 002D70D2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7113;  // 002D70D6 jp 0x002D7113
    LoadSS(c, 0, R32(0x8FEEF0u));  // 002D70D8 movss xmm0, dword ptr [0x008FEEF0]
    c.xmm[3] = X86Xmm{};  // 002D70E0 xorps xmm3, xmm3
    W32(c.edi, c.xmm[0].u[0]);  // 002D70E3 movss [edi], xmm0
    LoadSS(c, 0, R32(0x8FEEF4u));  // 002D70E7 movss xmm0, dword ptr [0x008FEEF4]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002D70EF movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(0x8FEEF8u));  // 002D70F4 movss xmm0, dword ptr [0x008FEEF8]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002D70FC movss [edi+0x08], xmm0
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 002D7101 movss [esi+0x08], xmm3
    W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 002D7106 movss [esi+0x04], xmm3
    W32(c.esi, c.xmm[3].u[0]);  // 002D710B movss [esi], xmm3
    c.esp = c.esp + 0x10u;  // 002D710F add esp, 0x10
    return Ret(c);  // 002D7112 ret
loc_002D7113:
    LoadSS(c, 0, R32(c.esi));  // 002D7113 movss xmm0, dword ptr [esi]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEEE4u)));  // 002D711E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7183;  // 002D7122 jp 0x002D7183
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002D7124 movss xmm0, dword ptr [esi+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEEE8u)));  // 002D7130 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7183;  // 002D7134 jp 0x002D7183
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002D7136 movss xmm0, dword ptr [esi+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x8FEEECu)));  // 002D7142 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002D7183;  // 002D7146 jp 0x002D7183
    LoadSS(c, 0, R32(0x8FEED8u));  // 002D7148 movss xmm0, dword ptr [0x008FEED8]
    c.xmm[3] = X86Xmm{};  // 002D7150 xorps xmm3, xmm3
    W32(c.edi, c.xmm[0].u[0]);  // 002D7153 movss [edi], xmm0
    LoadSS(c, 0, R32(0x8FEEDCu));  // 002D7157 movss xmm0, dword ptr [0x008FEEDC]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002D715F movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(0x8FEEE0u));  // 002D7164 movss xmm0, dword ptr [0x008FEEE0]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002D716C movss [edi+0x08], xmm0
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 002D7171 movss [esi+0x08], xmm3
    W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 002D7176 movss [esi+0x04], xmm3
    W32(c.esi, c.xmm[3].u[0]);  // 002D717B movss [esi], xmm3
    c.esp = c.esp + 0x10u;  // 002D717F add esp, 0x10
    return Ret(c);  // 002D7182 ret
loc_002D7183:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002D7183 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002D7188 mulss xmm0, [0x0083EDD8]
    Push(c, c.ecx);  // 002D7190 push ecx
    c.ecx = c.esp + 0x8u;  // 002D7191 lea ecx, [esp+0x08]
    c.eax = c.esp + 0xCu;  // 002D7195 lea eax, [esp+0x0C]
    W32(c.esp, c.xmm[0].u[0]);  // 002D7199 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002D71A3);  // 002D719E call 0x000110F0
    LoadSS(c, 0, R32(c.esi));  // 002D71A3 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002D71A7 mulss xmm0, [0x0083EDD8]
    c.ecx = c.esp + 0x4u;  // 002D71AF lea ecx, [esp+0x04]
    c.eax = c.esp + 0x10u;  // 002D71B3 lea eax, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 002D71B7 movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x002D71C1);  // 002D71BC call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002D71C1 movss xmm0, dword ptr [esp+0x04]
    c.xmm[3] = X86Xmm{};  // 002D71C7 xorps xmm3, xmm3
    c.xmm[1] = c.xmm[0];  // 002D71CA movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 002D71CD mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002D71D3 mulss xmm0, [esp+0x0C]
    W32(c.edi, c.xmm[1].u[0]);  // 002D71D9 movss [edi], xmm1
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002D71DD movss [edi+0x04], xmm0
    c.xmm[2] = c.xmm[3];  // 002D71E2 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x10u);  // 002D71E5 subss xmm2, [esp+0x10]
    W32(c.edi + 0x8u, c.xmm[2].u[0]);  // 002D71EB movss [edi+0x08], xmm2
    W32(c.esi + 0x8u, c.xmm[3].u[0]);  // 002D71F0 movss [esi+0x08], xmm3
    W32(c.esi + 0x4u, c.xmm[3].u[0]);  // 002D71F5 movss [esi+0x04], xmm3
    c.esp = c.esp + 0x4u;  // 002D71FA add esp, 0x04
    W32(c.esi, c.xmm[3].u[0]);  // 002D71FD movss [esi], xmm3
    c.esp = c.esp + 0x10u;  // 002D7201 add esp, 0x10
    return Ret(c);  // 002D7204 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D70A0) { decomp::exact::G_SetMovedir(ctx); }
