// effects/param_set: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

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

// ParamSet_TestCondition (00299310)
// whether a parameter's value (eax: the set's list, edx: the id) meets a value (ecx: its address) by the node's type
// (0x299498/0x299484) and its comparison (the subtype; integers 0x2994a4, floats 0x2994c8): equal, less, greater and
// so on, a plain equality, or strings equal (strcmp, or stricmp 0x1f1443 for subtype 9). eax as the code leaves it,
// the answer in al
void ParamSet_TestCondition(X86Context& c) {
    uint32_t ua = 0;
    c.edx = uint32_t(R8(c.eax + c.edx * 1 + 0x110u));  // 00299310 movzx edx, byte ptr [eax+edx*1+0x110]
    c.eax = R32(c.eax + c.edx * 4 + 0x10u);  // 00299318 mov eax, [eax+edx*4+0x10]
    c.edx = uint32_t(R8(c.eax + 0x1u));  // 0029931C movzx edx, byte ptr [eax+0x01]
    Push(c, c.esi);  // 00299320 push esi
    c.esi = uint32_t(R8(c.eax));  // 00299321 movzx esi, byte ptr [eax]
    if (c.esi > 0xBu) goto loc_0029947B;  // 00299327 jnbe 0x0029947B
    c.esi = uint32_t(R8(c.esi + 0x299498u));  // 0029932D movzx esi, byte ptr [esi+0x299498]
    switch (R32(c.esi * 4 + 0x299484u)) {  // 00299334 jmp [esi*4+0x299484]
    case 0x29933Bu: goto loc_0029933B;
    case 0x299387u: goto loc_00299387;
    case 0x299417u: goto loc_00299417;
    case 0x299407u: goto loc_00299407;
    case 0x29947Bu: goto loc_0029947B;
    default: return Jump(c, R32(c.esi * 4 + 0x299484u));
    }
loc_0029933B:
    if (c.edx > 0x8u) goto loc_00299480;  // 0029933E jnbe 0x00299480
    switch (R32(c.edx * 4 + 0x2994A4u)) {  // 00299344 jmp [edx*4+0x2994A4]
    case 0x29934Bu: goto loc_0029934B;
    case 0x299480u: goto loc_00299480;
    case 0x29935Fu: goto loc_0029935F;
    case 0x299355u: goto loc_00299355;
    case 0x299373u: goto loc_00299373;
    case 0x299369u: goto loc_00299369;
    case 0x29937Du: goto loc_0029937D;
    default: return Jump(c, R32(c.edx * 4 + 0x2994A4u));
    }
loc_0029934B:
    c.eax = R32(c.eax + 0x4u);  // 0029934B mov eax, [eax+0x04]
    SetLow8(c.eax, (c.eax == R32(c.ecx)) ? 1u : 0u);  // 00299350 setz al
    c.esi = Pop(c);  // 00299353 pop esi
    return Ret(c);  // 00299354 ret
loc_00299355:
    c.edx = R32(c.eax + 0x4u);  // 00299355 mov edx, [eax+0x04]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(R32(c.ecx))) ? 1u : 0u);  // 0029935A setl al
    c.esi = Pop(c);  // 0029935D pop esi
    return Ret(c);  // 0029935E ret
loc_0029935F:
    c.eax = R32(c.eax + 0x4u);  // 0029935F mov eax, [eax+0x04]
    SetLow8(c.eax, (int32_t(c.eax) > int32_t(R32(c.ecx))) ? 1u : 0u);  // 00299364 setnle al
    c.esi = Pop(c);  // 00299367 pop esi
    return Ret(c);  // 00299368 ret
loc_00299369:
    c.edx = R32(c.eax + 0x4u);  // 00299369 mov edx, [eax+0x04]
    SetLow8(c.eax, (int32_t(c.edx) <= int32_t(R32(c.ecx))) ? 1u : 0u);  // 0029936E setle al
    c.esi = Pop(c);  // 00299371 pop esi
    return Ret(c);  // 00299372 ret
loc_00299373:
    c.eax = R32(c.eax + 0x4u);  // 00299373 mov eax, [eax+0x04]
    SetLow8(c.eax, (int32_t(c.eax) >= int32_t(R32(c.ecx))) ? 1u : 0u);  // 00299378 setnl al
    c.esi = Pop(c);  // 0029937B pop esi
    return Ret(c);  // 0029937C ret
loc_0029937D:
    c.edx = R32(c.eax + 0x4u);  // 0029937D mov edx, [eax+0x04]
    SetLow8(c.eax, (c.edx != R32(c.ecx)) ? 1u : 0u);  // 00299382 setnz al
    c.esi = Pop(c);  // 00299385 pop esi
    return Ret(c);  // 00299386 ret
loc_00299387:
    if (c.edx > 0x8u) goto loc_00299480;  // 0029938A jnbe 0x00299480
    switch (R32(c.edx * 4 + 0x2994C8u)) {  // 00299390 jmp [edx*4+0x2994C8]
    case 0x299397u: goto loc_00299397;
    case 0x299480u: goto loc_00299480;
    case 0x2993BFu: goto loc_002993BF;
    case 0x2993ADu: goto loc_002993AD;
    case 0x2993E3u: goto loc_002993E3;
    case 0x2993D1u: goto loc_002993D1;
    case 0x2993F5u: goto loc_002993F5;
    default: return Jump(c, R32(c.edx * 4 + 0x2994C8u));
    }
loc_00299397:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00299397 movss xmm0, dword ptr [eax+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ecx)));  // 0029939F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00299480;  // 002993A3 jp 0x00299480
    SetLow8(c.eax, 0x1u);  // 002993A9 mov al, 0x01
    c.esi = Pop(c);  // 002993AB pop esi
    return Ret(c);  // 002993AC ret
loc_002993AD:
    LoadSS(c, 0, R32(c.ecx));  // 002993AD movss xmm0, dword ptr [ecx]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x4u))) goto loc_00299480;  // 002993B5 jbe 0x00299480
    SetLow8(c.eax, 0x1u);  // 002993BB mov al, 0x01
    c.esi = Pop(c);  // 002993BD pop esi
    return Ret(c);  // 002993BE ret
loc_002993BF:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002993BF movss xmm0, dword ptr [eax+0x04]
    if (!(c.xmm[0].f[0] > F(c.ecx))) goto loc_00299480;  // 002993C7 jbe 0x00299480
    SetLow8(c.eax, 0x1u);  // 002993CD mov al, 0x01
    c.esi = Pop(c);  // 002993CF pop esi
    return Ret(c);  // 002993D0 ret
loc_002993D1:
    LoadSS(c, 0, R32(c.ecx));  // 002993D1 movss xmm0, dword ptr [ecx]
    if (!(c.xmm[0].f[0] >= F(c.eax + 0x4u))) goto loc_00299480;  // 002993D9 jb 0x00299480
    SetLow8(c.eax, 0x1u);  // 002993DF mov al, 0x01
    c.esi = Pop(c);  // 002993E1 pop esi
    return Ret(c);  // 002993E2 ret
loc_002993E3:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002993E3 movss xmm0, dword ptr [eax+0x04]
    if (!(c.xmm[0].f[0] >= F(c.ecx))) goto loc_00299480;  // 002993EB jb 0x00299480
    SetLow8(c.eax, 0x1u);  // 002993F1 mov al, 0x01
    c.esi = Pop(c);  // 002993F3 pop esi
    return Ret(c);  // 002993F4 ret
loc_002993F5:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002993F5 movss xmm0, dword ptr [eax+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ecx)));  // 002993FD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00299480;  // 00299401 jnp 0x00299480
    SetLow8(c.eax, 0x1u);  // 00299403 mov al, 0x01
    c.esi = Pop(c);  // 00299405 pop esi
    return Ret(c);  // 00299406 ret
loc_00299407:
    if (c.edx != 0) goto loc_00299480;  // 00299409 jnz 0x00299480
    c.edx = R32(c.eax + 0x4u);  // 0029940B mov edx, [eax+0x04]
    c.ecx = R32(c.ecx);  // 0029940E mov ecx, [ecx]
    SetLow8(c.eax, (c.edx == c.ecx) ? 1u : 0u);  // 00299412 setz al
    c.esi = Pop(c);  // 00299415 pop esi
    return Ret(c);  // 00299416 ret
loc_00299417:
    c.eax = c.eax + 0x4u;  // 00299417 add eax, 0x04
    if (c.edx != 0) {  // 0029941C jz 0x00299437
        if (c.edx != 0x9u) goto loc_00299480;  // 00299421 jnz 0x00299480
        c.ecx = R32(c.ecx);  // 00299423 mov ecx, [ecx]
        Push(c, c.ecx);  // 00299425 push ecx
        Push(c, c.eax);  // 00299426 push eax
        CallAt(c, 0x001F1443, 0x0029942C);  // 00299427 call 0x001F1443
        c.esp = c.esp + 0x8u;  // 0029942C add esp, 0x08
        c.eax = 0u - c.eax;  // 0029942F neg eax
        SetLow8(c.eax, c.eax != 0 ? 0xFFu : 0u);  // 00299431 sbb al, al
        SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 00299433 inc al
        c.esi = Pop(c);  // 00299435 pop esi
        return Ret(c);  // 00299436 ret
    }
    c.esi = R32(c.ecx);  // 00299437 mov esi, [ecx]
    Push(c, c.ebx);  // 00299439 push ebx
    // 0029943A lea ebx, [ebx] (filler)
loc_00299440:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00299440 mov dl, byte ptr [eax]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 00299442 mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 00299444 mov cl, dl
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029946E;  // 00299448 jnz 0x0029946E
    if ((c.ecx & 0xFF) != 0) {  // 0029944C jz 0x00299464
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 0029944E mov dl, byte ptr [eax+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 00299451 mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00299454 mov cl, dl
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0029946E;  // 00299458 jnz 0x0029946E
        c.eax = c.eax + 0x2u;  // 0029945A add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0029945D add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00299440;  // 00299462 jnz 0x00299440
    }
    c.eax = 0u;  // 00299464 xor eax, eax
    ua = c.eax;
    c.ebx = Pop(c);  // 00299468 pop ebx
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 00299469 setz al
    c.esi = Pop(c);  // 0029946C pop esi
    return Ret(c);  // 0029946D ret
loc_0029946E:
    c.eax = (c.edx & 0xFF) < (c.ebx & 0xFF) ? 0xFFFFFFFFu : 0u;  // 0029946E sbb eax, eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 1u;  // 00299470 sbb eax, 0xFFFFFFFF
    ua = c.eax;
    c.ebx = Pop(c);  // 00299475 pop ebx
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 00299476 setz al
    c.esi = Pop(c);  // 00299479 pop esi
    return Ret(c);  // 0029947A ret
loc_0029947B:
    CallAt(c, 0x00042460, 0x00299480);  // 0029947B call 0x00042460
loc_00299480:
    SetLow8(c.eax, 0u);  // 00299480 xor al, al
    c.esi = Pop(c);  // 00299482 pop esi
    return Ret(c);  // 00299483 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00299310) { decomp::exact::ParamSet_TestCondition(ctx); }
