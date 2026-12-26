// game/g_vehicle: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// G_EntityWeaponRecordFlag (00248E10)
// G_EntityWeaponRecordFlag: for an entity of type 2, 1 when its weapon record (+0x3b0, one of the 0x34-byte records
// from 0x0096bd10) has +0x24 equal to 1; the index found by the game's division by 0x34. ecx and edx as it leaves them
void G_EntityWeaponRecordFlag(X86Context& c) {
    if (uint32_t(R8(c.eax)) == 0x2u) {  // 00248E13 jnz 0x00248E46
        c.ecx = R32(c.eax + 0x3B0u);  // 00248E15 mov ecx, [eax+0x3B0]
        c.ecx = c.ecx - 0x96BD10u;  // 00248E1B sub ecx, 0x96BD10
        c.eax = 0x4EC4EC4Fu;  // 00248E21 mov eax, 0x4EC4EC4F
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00248E26 imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 00248E28 sar edx, 0x04
        c.eax = c.edx;  // 00248E2B mov eax, edx
        c.eax = c.eax >> 31u;  // 00248E2D shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 00248E30 add eax, edx
        c.ecx = c.eax;  // 00248E32 mov ecx, eax
        c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 00248E34 imul ecx, ecx, 0x34
        c.edx = R32(c.ecx + 0x96BD34u);  // 00248E37 mov edx, [ecx+0x96BD34]
        c.eax = 0x1u;  // 00248E3D mov eax, 0x01
        if (c.edx == c.eax) goto loc_00248E48;  // 00248E44 jz 0x00248E48
    }
    c.eax = 0u;  // 00248E46 xor eax, eax
loc_00248E48:
    return Ret(c);  // 00248E48 ret
}

// Vehicle_FreeDefs (00249E70)
// frees the vehicle defs (Z_Free) and clears their count
void Vehicle_FreeDefs(X86Context& c) {
    Push(c, c.esi);  // 00249E70 push esi
    c.esi = 0u;  // 00249E71 xor esi, esi
    if (int16_t(uint32_t(R16(0x95E228u))) <= int16_t((c.esi & 0xFFFF))) goto loc_00249E9C;  // 00249E7A jle 0x00249E9C
    // 00249E7C lea esp, [esp] (filler)
loc_00249E80:
    c.eax = R32(c.esi * 4 + 0x950A28u);  // 00249E80 mov eax, [esi*4+0x950A28]
    Push(c, c.eax);  // 00249E87 push eax
    CallAt(c, 0x000428D0, 0x00249E8D);  // 00249E88 call 0x000428D0
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(0x95E228u)))));  // 00249E8D movsx ecx, word ptr [0x0095E228]
    c.esp = c.esp + 0x4u;  // 00249E94 add esp, 0x04
    c.esi = c.esi + 1u;  // 00249E97 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00249E80;  // 00249E9A jl 0x00249E80
loc_00249E9C:
    W16(0x95E228u, uint16_t(0x0u));  // 00249E9C mov word ptr [0x0095E228], 0x00
    c.esi = Pop(c);  // 00249EA5 pop esi
    return Ret(c);  // 00249EA6 ret
}

// Vehicle_ApproachAtRate (00249F60)
// Vehicle_ApproachAtRate: the value in xmm0 moved toward the goal in xmm3 by the rate (stack 0) times the frame
// time (0x008ddaa0); xmm0 left alone when the difference is within 0.001 or the step is the longer. xmm1 and xmm2
// as the game leaves them
void Vehicle_ApproachAtRate(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x8u;  // 00249F60 sub esp, 0x08
    c.xmm[2] = X86Xmm{};  // 00249F63 xorps xmm2, xmm2
    c.xmm[1] = c.xmm[0];  // 00249F66 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00249F69 subss xmm1, xmm3
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00249F70 movss [esp+0x04], xmm1
    if (fa > fb) {  // 00249F76 jbe 0x00249F88
        LoadSS(c, 2, R32(0x8DDAA0u));  // 00249F78 movss xmm2, dword ptr [0x008DDAA0]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xCu));  // 00249F80 mulss xmm2, [esp+0x0C]
        goto loc_00249F9A;  // 00249F86 jmp 0x00249F9A
    }
    LoadSS(c, 1, R32(0x8DDAA0u));  // 00249F88 movss xmm1, dword ptr [0x008DDAA0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 00249F90 mulss xmm1, [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00249F96 subss xmm2, xmm1
loc_00249F9A:
    x87_push(c, double(F(c.esp + 0x4u)));  // 00249F9A fld [esp+0x04]
    W32(c.esp, c.xmm[2].u[0]);  // 00249F9E movss [esp], xmm2
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00249FA3 fabs
    x87_push(c, double(F(0x83EB88u)));  // 00249FA5 fld [0x0083EB88]
    { double v = ST(c, 1); x87_push(c, v); }  // 00249FAB fld st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00249FAD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249FAF fstp st0
    if (da > db) {  // 00249FB1 jbe 0x00249FC9
        x87_push(c, double(F(c.esp)));  // 00249FB3 fld [esp]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00249FB6 fabs
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00249FB8 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249FBA fstp st0
        if (da > db) goto loc_00249FCB;  // 00249FBC jnbe 0x00249FCB
        c.xmm[0] = c.xmm[2];  // 00249FBE movaps xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00249FC1 addss xmm0, xmm3
        c.esp = c.esp + 0x8u;  // 00249FC5 add esp, 0x08
        return Ret(c);  // 00249FC8 ret
    }
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00249FC9 fstp st0
loc_00249FCB:
    c.esp = c.esp + 0x8u;  // 00249FCB add esp, 0x08
    return Ret(c);  // 00249FCE ret
}

// Vehicle_CountActive (002FD650)
// how many vehicle slots are in use (+0x170)
void Vehicle_CountActive(X86Context& c) {
    c.edx = uint32_t(R16(0x986000u));  // 002FD650 movzx edx, word ptr [0x00986000]
    c.eax = 0u;  // 002FD657 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002FD67F;  // 002FD65B jle 0x002FD67F
    c.ecx = R32(0x95F694u);  // 002FD65D mov ecx, [0x0095F694]
    c.ecx = c.ecx + 0x170u;  // 002FD663 add ecx, 0x170
    // 002FD669 lea esp, [esp] (filler)
loc_002FD670:
    if (R32(c.ecx) != 0x0u) {  // 002FD673 jz 0x002FD676
        c.eax = c.eax + 1u;  // 002FD675 inc eax
    }
    c.ecx = c.ecx + 0x340u;  // 002FD676 add ecx, 0x340
    c.edx = c.edx - 1u;  // 002FD67C dec edx
    if (c.edx != 0) goto loc_002FD670;  // 002FD67D jnz 0x002FD670
loc_002FD67F:
    return Ret(c);  // 002FD67F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00248E10) { decomp::exact::G_EntityWeaponRecordFlag(ctx); }
DECOMP_FUNC(00249E70) { decomp::exact::Vehicle_FreeDefs(ctx); }
DECOMP_FUNC(00249F60) { decomp::exact::Vehicle_ApproachAtRate(ctx); }
DECOMP_FUNC(002FD650) { decomp::exact::Vehicle_CountActive(ctx); }
