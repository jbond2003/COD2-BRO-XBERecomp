// game/bg_pmove: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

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

// PM_SetMovementDir (002CE160)
// the legs' turn from the view (ps +0x78, -90..90): on a ladder (ps +0x2c 1, outside a scripted view) from ps
// +0x450, mantling (0x10) from the velocity's yaw plus 0x0083eb60, as a short angle (0x0083ebd8, 0x0083ebd4);
// else when moving (pm +0x18 or +0x19 set) on the ground (ps +0x60), more than frametime times 0x0083ece8 since
// pml's last origin (0x00960004), the move's yaw from the view (AngleSubtract), turned round 180 for a backward
// move (pm +0x18 below 0); else 0
void PM_SetMovementDir(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x92EFF4u);  // 002CE160 mov eax, [0x0092EFF4]
    c.esp = c.esp - 0x1Cu;  // 002CE165 sub esp, 0x1C
    Push(c, c.ebp);  // 002CE168 push ebp
    c.ebp = R32(c.eax);  // 002CE169 mov ebp, [eax]
    c.ecx = R32(c.ebp + 0x2Cu);  // 002CE16B mov ecx, [ebp+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002CE1B5;  // 002CE171 jz 0x002CE1B5
    if ((R32(c.ebp + 0xC0u) & 0x106000u) != 0) goto loc_002CE1B5;  // 002CE17D jnz 0x002CE1B5
    LoadSS(c, 0, R32(c.ebp + 0x450u));  // 002CE17F movss xmm0, dword ptr [ebp+0x450]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0xA0u);  // 002CE187 subss xmm0, [ebp+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002CE18F mulss xmm0, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002CE197 cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFFFu;  // 002CE19B and eax, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002CE1A0 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002CE1A4 mulss xmm0, [0x0083EBD4]
    goto loc_002CE1F7;  // 002CE1B3 jmp 0x002CE1F7
loc_002CE1B5:
    if (((c.ecx & 0xFF) & 0x10u) == 0) goto loc_002CE22F;  // 002CE1B8 jz 0x002CE22F
    c.ecx = c.ebp + 0x64u;  // 002CE1BA lea ecx, [ebp+0x64]
    CallAt(c, 0x002A1830, 0x002CE1C2);  // 002CE1BD call 0x002A1830
    LoadSS(c, 1, R32(0x83EB60u));  // 002CE1C2 movss xmm1, dword ptr [0x0083EB60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CE1CA addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0xA0u);  // 002CE1CE subss xmm0, [ebp+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002CE1D6 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002CE1DE cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002CE1E2 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002CE1E8 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002CE1EC mulss xmm0, [0x0083EBD4]
loc_002CE1F7:
    if (!(c.xmm[0].f[0] > F(0x83EB60u))) goto loc_002CE201;  // comiss xmm0, [0x0083EB60]; 002CE1F7 jbe 0x002CE201
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 002CE1F9 subss xmm0, [0x0083EBCC]
loc_002CE201:
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002CE201 cvttss2si ecx, xmm0
    c.eax = c.ecx;  // 002CE205 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002CE207 cdq
    c.eax = c.eax ^ c.edx;  // 002CE208 xor eax, edx
    c.eax = c.eax - c.edx;  // 002CE20A sub eax, edx
    if (int32_t(c.eax) > int32_t(0x5Au)) {  // 002CE20F jle 0x002CE224
        c.edx = 0u;  // 002CE211 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 002CE215 setle dl
        c.edx = c.edx - 1u;  // 002CE218 dec edx
        c.edx = c.edx & 0xB4u;  // 002CE219 and edx, 0xB4
        c.edx = c.edx + 0xFFFFFFA6u;  // 002CE21F add edx, 0xFFFFFFA6
        c.ecx = c.edx;  // 002CE222 mov ecx, edx
    }
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002CE224 movsx eax, cl
    W32(c.ebp + 0x78u, c.eax);  // 002CE227 mov [ebp+0x78], eax
    c.ebp = Pop(c);  // 002CE22A pop ebp
    c.esp = c.esp + 0x1Cu;  // 002CE22B add esp, 0x1C
    return Ret(c);  // 002CE22E ret
loc_002CE22F:
    LoadSS(c, 0, R32(c.ebp));  // 002CE22F movss xmm0, dword ptr [ebp]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x960004u);  // 002CE234 subss xmm0, [0x00960004]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002CE23C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 002CE242 movss xmm0, dword ptr [ebp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x960008u);  // 002CE247 subss xmm0, [0x00960008]
    Push(c, c.ebx);  // 002CE24F push ebx
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x18u)));  // 002CE250 mov bl, byte ptr [eax+0x18]
    ua = (c.ebx & 0xFF);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CE255 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002CE25B movss xmm0, dword ptr [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x96000Cu);  // 002CE260 subss xmm0, [0x0096000C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CE268 movss [esp+0x14], xmm0
    if (ua == 0) {  // 002CE26E jnz 0x002CE27B
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x19u)));  // 002CE270 mov cl, byte ptr [eax+0x19]
        if ((c.ecx & 0xFF) == 0) goto loc_002CE363;  // 002CE275 jz 0x002CE363
    }
    c.eax = R32(c.ebp + 0x60u);  // 002CE27B mov eax, [ebp+0x60]
    if (c.eax == 0) goto loc_002CE363;  // 002CE280 jz 0x002CE363
    x87_push(c, double(F(c.esp + 0x14u)));  // 002CE286 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE28A fmul [esp+0x14]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002CE28E fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE292 fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002CE296 faddp st1, st0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002CE298 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE29C fmul [esp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002CE2A0 faddp st1, st0
    FstpF(c, c.esp + 0x8u);  // 002CE2A2 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002CE2A6 fld [esp+0x08]
    CallAt(c, 0x0033ACF4, 0x002CE2AF);  // 002CE2AA call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002CE2AF fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002CE2B3 fld [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 002CE2B7 fstp [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 002CE2BB fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002CE2C1 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002CE2C5 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002CE2C7 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002CE2C9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CE363;  // 002CE2CD jnp 0x002CE363
    LoadSS(c, 0, R32(0x95FFA4u));  // 002CE2D3 movss xmm0, dword ptr [0x0095FFA4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECE8u));  // 002CE2DB mulss xmm0, [0x0083ECE8]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002CE2E3 movss xmm1, dword ptr [esp+0x08]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002CE363;  // 002CE2EC jbe 0x002CE363
    Push(c, c.esi);  // 002CE2EE push esi
    Push(c, c.edi);  // 002CE2EF push edi
    c.edi = c.esp + 0x20u;  // 002CE2F0 lea edi, [esp+0x20]
    c.esi = c.esp + 0x14u;  // 002CE2F4 lea esi, [esp+0x14]
    CallAt(c, 0x002975C0, 0x002CE2FD);  // 002CE2F8 call 0x002975C0
    c.esi = c.edi;  // 002CE2FD mov esi, edi
    CallAt(c, 0x002A0850, 0x002CE304);  // 002CE2FF call 0x002A0850
    c.ecx = R32(c.ebp + 0xA0u);  // 002CE304 mov ecx, [ebp+0xA0]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002CE30A movss xmm0, dword ptr [esp+0x24]
    Push(c, c.ecx);  // 002CE310 push ecx
    CallAt(c, 0x0029A020, 0x002CE316);  // 002CE311 call 0x0029A020
    c.esp = c.esp + 0x4u;  // 002CE316 add esp, 0x04
    ua = (c.ebx & 0xFF);
    c.edi = Pop(c);  // 002CE31B pop edi
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002CE31C cvttss2si ecx, xmm0
    c.esi = Pop(c);  // 002CE320 pop esi
    if (int8_t(ua) < 0) {  // 002CE321 jnl 0x002CE338
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002CE323 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB60u));  // 002CE327 addss xmm0, [0x0083EB60]
        CallAt(c, 0x00297470, 0x002CE334);  // 002CE32F call 0x00297470
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002CE334 cvttss2si ecx, xmm0
    }
    c.eax = c.ecx;  // 002CE338 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002CE33A cdq
    c.eax = c.eax ^ c.edx;  // 002CE33B xor eax, edx
    c.eax = c.eax - c.edx;  // 002CE33D sub eax, edx
    if (int32_t(c.eax) > int32_t(0x5Au)) {  // 002CE342 jle 0x002CE357
        c.edx = 0u;  // 002CE344 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) <= 0) ? 1u : 0u);  // 002CE348 setle dl
        c.edx = c.edx - 1u;  // 002CE34B dec edx
        c.edx = c.edx & 0xB4u;  // 002CE34C and edx, 0xB4
        c.edx = c.edx + 0xFFFFFFA6u;  // 002CE352 add edx, 0xFFFFFFA6
        c.ecx = c.edx;  // 002CE355 mov ecx, edx
    }
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002CE357 movsx eax, cl
    c.ebx = Pop(c);  // 002CE35A pop ebx
    W32(c.ebp + 0x78u, c.eax);  // 002CE35B mov [ebp+0x78], eax
    c.ebp = Pop(c);  // 002CE35E pop ebp
    c.esp = c.esp + 0x1Cu;  // 002CE35F add esp, 0x1C
    return Ret(c);  // 002CE362 ret
loc_002CE363:
    c.ebx = Pop(c);  // 002CE363 pop ebx
    W32(c.ebp + 0x78u, 0x0u);  // 002CE364 mov dword ptr [ebp+0x78], 0x00
    c.ebp = Pop(c);  // 002CE36B pop ebp
    c.esp = c.esp + 0x1Cu;  // 002CE36C add esp, 0x1C
    return Ret(c);  // 002CE36F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002CE160) { decomp::exact::PM_SetMovementDir(ctx); }
