// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// HudCompIconCount_SetWidescreen (00317550)
// an icon with a count for a wide screen or not: both pictures (+8, +0xc) about the centre x, when it has +0xc
void HudCompIconCount_SetWidescreen(X86Context& c) {
    Push(c, c.esi);  // 00317550 push esi
    c.esi = c.ecx;  // 00317551 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00317553 mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 00317558 jz 0x0031757D
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0031755A movss xmm3, dword ptr [esp+0x0C]
        c.edx = R32(c.esi + 0x8u);  // 00317560 mov edx, [esi+0x08]
        Push(c, c.ebx);  // 00317563 push ebx
        SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 00317564 mov bl, byte ptr [esp+0x0C]
        SetLow8(c.eax, (c.ebx & 0xFF));  // 00317568 mov al, bl
        c.xmm[0] = c.xmm[3];  // 0031756A movaps xmm0, xmm3
        CallAt(c, 0x003166A0, 0x00317572);  // 0031756D call 0x003166A0
        c.edx = R32(c.esi + 0xCu);  // 00317572 mov edx, [esi+0x0C]
        SetLow8(c.eax, (c.ebx & 0xFF));  // 00317575 mov al, bl
        CallAt(c, 0x003166A0, 0x0031757C);  // 00317577 call 0x003166A0
        c.ebx = Pop(c);  // 0031757C pop ebx
    }
    c.esi = Pop(c);  // 0031757D pop esi
    return Ret(c, 0x8);  // 0031757E ret 0x08
}

// HudManager_SetComponentColor (00317AC0)
// a HUD component's colour (the manager's components from +8, the component's SetColor, virtual +0x70) from the
// four colours green, green-yellow (0x7d blue), cyan and blue by index; an index out of 0..3 takes blue. eax: as the
// component's SetColor leaves it (the component, 0, without one)
void HudManager_SetComponentColor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00317AC0 sub esp, 0x10
    SetLow8(c.eax, 0xFFu);  // 00317AC3 mov al, 0xFF
    c.ecx = 0u;  // 00317AC5 xor ecx, ecx
    W8(c.esp + 0x1u, uint8_t((c.eax & 0xFF)));  // 00317AC7 mov byte ptr [esp+0x01], al
    W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00317ACB mov byte ptr [esp+0x03], al
    W8(c.esp + 0x5u, uint8_t((c.eax & 0xFF)));  // 00317ACF mov byte ptr [esp+0x05], al
    W8(c.esp + 0x7u, uint8_t((c.eax & 0xFF)));  // 00317AD3 mov byte ptr [esp+0x07], al
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 00317AD7 mov byte ptr [esp+0x09], al
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00317ADB mov byte ptr [esp+0x0A], al
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00317ADF mov byte ptr [esp+0x0B], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00317AE3 mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00317AE7 mov byte ptr [esp+0x0F], al
    c.eax = R32(c.esi + c.edx * 4 + 0x8u);  // 00317AEB mov eax, [esi+edx*4+0x08]
    ua = c.eax; ub = c.ecx;
    W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00317AF1 mov byte ptr [esp], cl
    W8(c.esp + 0x2u, uint8_t((c.ecx & 0xFF)));  // 00317AF4 mov byte ptr [esp+0x02], cl
    W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00317AF8 mov byte ptr [esp+0x04], cl
    W8(c.esp + 0x6u, uint8_t(0x7Du));  // 00317AFC mov byte ptr [esp+0x06], 0x7D
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00317B01 mov byte ptr [esp+0x08], cl
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00317B05 mov byte ptr [esp+0x0C], cl
    W8(c.esp + 0xDu, uint8_t((c.ecx & 0xFF)));  // 00317B09 mov byte ptr [esp+0x0D], cl
    if (ua == ub) goto loc_00317B35;  // 00317B0D jz 0x00317B35
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00317B27;  // 00317B11 jl 0x00317B27
    if (int32_t(c.edi) > int32_t(0x3u)) goto loc_00317B27;  // 00317B16 jnle 0x00317B27
    c.edx = R32(c.esp + c.edi * 4);  // 00317B18 mov edx, [esp+edi*4]
    c.ecx = c.eax;  // 00317B1B mov ecx, eax
    c.eax = R32(c.ecx);  // 00317B1D mov eax, [ecx]
    Push(c, c.edx);  // 00317B1F push edx
    CallAt(c, R32(c.eax + 0x70u), 0x00317B23);  // 00317B20 call [eax+0x70]
    c.esp = c.esp + 0x10u;  // 00317B23 add esp, 0x10
    return Ret(c);  // 00317B26 ret
loc_00317B27:
    c.ecx = R32(c.esi + c.edx * 4 + 0x8u);  // 00317B27 mov ecx, [esi+edx*4+0x08]
    c.edx = R32(c.esp + 0xCu);  // 00317B2B mov edx, [esp+0x0C]
    c.eax = R32(c.ecx);  // 00317B2F mov eax, [ecx]
    Push(c, c.edx);  // 00317B31 push edx
    CallAt(c, R32(c.eax + 0x70u), 0x00317B35);  // 00317B32 call [eax+0x70]
loc_00317B35:
    c.esp = c.esp + 0x10u;  // 00317B35 add esp, 0x10
    return Ret(c);  // 00317B38 ret
}

// HudCompCompass_PlaceMarker (00337810)
// a compass marker (+0 x, +4 y, +8 alpha, +0xc shown) placed for a distance and an angle in degrees: the distance
// clamped between the far (0x00949080) and near (0x00947cd0) cvars gives the alpha (1 at near to 0x009486f0 at
// far), clamped between near and the inner cvar (0x00949620) the radius (0x0094ab20 to 1, times 0x0094bc08 and
// 0x0083f020); the marker sits about the frame's centre along the angle, x scaled by 0.75 (0x0083eb58) in
// widescreen (0x00948f64), a scale the game keeps in the angle's argument slot (angle_slot, when there is one).
// With pulse set, the pulse is updated from its start time. The cvars are read as truncated integers
void HudCompCompass_PlaceMarker(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = uint32_t(sse_cvtt(F(0x949080u)));  // 00337810 cvttss2si eax, [0x00949080]
    c.ecx = uint32_t(sse_cvtt(F(0x947CD0u)));  // 00337818 cvttss2si ecx, [0x00947CD0]
    c.edx = uint32_t(sse_cvtt(F(0x949620u)));  // 00337820 cvttss2si edx, [0x00949620]
    c.esp = c.esp - 0x10u;  // 00337828 sub esp, 0x10
    Push(c, c.ebp);  // 0033782B push ebp
    c.ebp = uint32_t(sse_cvtt(F(0x94AB20u)));  // 0033782C cvttss2si ebp, [0x0094AB20]
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00337834 cvtsi2ss xmm2, eax
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.edi);  // 0033783B push edi
    c.edi = uint32_t(sse_cvtt(F(0x9486F0u)));  // 0033783C cvttss2si edi, [0x009486F0]
    c.xmm[1] = c.xmm[0];  // 00337844 movaps xmm1, xmm0
    if (!(fa > fb)) {  // 00337847 jnbe 0x00337852
        c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00337849 cvtsi2ss xmm2, ecx
        if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_00337855;  // 00337850 jbe 0x00337855
    }
    c.xmm[1] = c.xmm[2];  // 00337852 movaps xmm1, xmm2
loc_00337855:
    c.xmm[4] = X86Xmm{};  // 00337855 xorps xmm4, xmm4
    c.eax = c.eax - c.ecx;  // 00337858 sub eax, ecx
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0033785A cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 00337861 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00337865 jnp 0x00337893
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 00337867 cvtsi2ss xmm3, ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0033786B subss xmm1, xmm3
        LoadSS(c, 3, R32(0x83EB20u));  // 0033786F movss xmm3, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 00337877 divss xmm1, xmm2
        c.xmm[2].f[0] = float(int32_t(c.edi));  // 0033787B cvtsi2ss xmm2, edi
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0033787F subss xmm2, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00337883 mulss xmm1, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00337887 addss xmm1, xmm3
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0033788B movss [esp+0x0C], xmm1
        goto loc_003378A1;  // 00337891 jmp 0x003378A1
    }
    LoadSS(c, 3, R32(0x83EB20u));  // 00337893 movss xmm3, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 0033789B movss [esp+0x0C], xmm4
loc_003378A1:
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 003378A1 cvtsi2ss xmm1, ecx
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 003378A8 jnbe 0x003378B3
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 003378AA cvtsi2ss xmm1, edx
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_003378B6;  // 003378B1 jbe 0x003378B6
    }
    c.xmm[0] = c.xmm[1];  // 003378B3 movaps xmm0, xmm1
loc_003378B6:
    c.ecx = c.ecx - c.edx;  // 003378B6 sub ecx, edx
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 003378B8 cvtsi2ss xmm2, ecx
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 003378BF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 003378C3 movss [esp+0x08], xmm4
    if (EvenParity(ua & ub)) {  // 003378C9 jnp 0x003378FD
        c.xmm[1].f[0] = float(int32_t(c.ebp));  // 003378CB cvtsi2ss xmm1, ebp
        c.xmm[4].f[0] = float(int32_t(c.edx));  // 003378CF cvtsi2ss xmm4, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 003378D3 subss xmm0, xmm4
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 003378D7 divss xmm0, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 003378DB subss xmm3, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 003378DF mulss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 003378E3 addss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x94BC08u));  // 003378E7 mulss xmm0, [0x0094BC08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F020u));  // 003378EF mulss xmm0, [0x0083F020]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003378F7 movss [esp+0x08], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 003378FD movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED00u));  // 00337903 mulss xmm0, [0x0083ED00]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECFCu));  // 0033790B mulss xmm0, [0x0083ECFC]
    Push(c, c.ecx);  // 00337913 push ecx
    c.ecx = c.esp + 0x18u;  // 00337914 lea ecx, [esp+0x18]
    c.eax = c.esp + 0x14u;  // 00337918 lea eax, [esp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 0033791C movss [esp], xmm0
    CallAt(c, 0x000110F0, 0x00337926);  // 00337921 call 0x000110F0
    c.eax = R32(0x948F64u);  // 00337926 mov eax, [0x00948F64]
    LoadSS(c, 0, R32(0x83EB58u));  // 0033792B movss xmm0, dword ptr [0x0083EB58]
    c.esp = c.esp + 0x4u;  // 00337933 add esp, 0x04
    ua = c.eax;
    c.edi = Pop(c);  // 00337938 pop edi
    c.ebp = Pop(c);  // 00337939 pop ebp
    if (ua == 0) {  // 0033793A jnz 0x00337944
        LoadSS(c, 0, R32(0x83EB20u));  // 0033793C movss xmm0, dword ptr [0x0083EB20]
    }
    c.ecx = R32(c.ebx + 0x10u);  // 00337944 mov ecx, [ebx+0x10]
    c.eax = R32(c.ecx);  // 00337947 mov eax, [ecx]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00337949 movss [esp+0x14], xmm0
    CallAt(c, R32(c.eax + 0x9Cu), 0x00337955);  // 0033794F call [eax+0x9C]
    x87_push(c, double(F(c.esp + 0x14u)));  // 00337955 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337959 fmul [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0033795D fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00337960 fsubp st1, st0
    FstpF(c, c.esi);  // 00337962 fstp [esi]
    c.ecx = R32(c.ebx + 0x10u);  // 00337964 mov ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 00337967 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xA0u), 0x0033796F);  // 00337969 call [edx+0xA0]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0033796F fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337973 fmul [esp]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00337976 mov al, byte ptr [esp+0x1C]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0033797C movss xmm0, dword ptr [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00337982 fsubp st1, st0
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00337984 movss [esi+0x08], xmm0
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 00337989 mov byte ptr [esi+0x0C], 0x01
    FstpF(c, c.esi + 0x4u);  // 0033798D fstp [esi+0x04]
    if (ua != 0) {  // 00337990 jz 0x0033799F
        LoadSS(c, 2, R32(c.esp + 0x18u));  // 00337992 movss xmm2, dword ptr [esp+0x18]
        c.ecx = c.esi;  // 00337998 mov ecx, esi
        CallAt(c, 0x003111A0, 0x0033799F);  // 0033799A call 0x003111A0
    }
    c.esp = c.esp + 0x10u;  // 0033799F add esp, 0x10
    return Ret(c, 0xC);  // 003379A2 ret 0x0C
}

// HudCompCompass_UpdateObjectives (003379B0)
// the compass's objective markers (this +0x1210, 0x1c bytes each): each active objective (0x009730c8, 16 of 0x98
// bytes: state 4, a position not all zero) but the one hidden (+0x13d0 on, +0x13d2 its index) is placed by its yaw
// from the view origin (0x00972bb0) less the compass's reference yaw (this +0x38 with 0x00948db4 set, else the
// view's 0x00972bf4), in 1/65536 turns, and its flat distance (through __CIsqrt), pulsing from its start time
// (+0x10); +0x19 set when it lies above (height past 0x0094aa00), +0x1a when below (under 0x00948660)
void HudCompCompass_UpdateObjectives(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 003379B0 sub esp, 0x20
    Push(c, c.ebx);  // 003379B3 push ebx
    Push(c, c.ebp);  // 003379B4 push ebp
    Push(c, c.esi);  // 003379B5 push esi
    c.ebx = c.eax;  // 003379B6 mov ebx, eax
    Push(c, c.edi);  // 003379B8 push edi
    W32(c.esp + 0x10u, 0x0u);  // 003379B9 mov dword ptr [esp+0x10], 0x00
    c.edi = 0x9730D0u;  // 003379C1 mov edi, 0x9730D0
    c.ebp = c.ebx + 0x122Au;  // 003379C6 lea ebp, [ebx+0x122A]
    // 003379CC lea esp, [esp] (filler)
loc_003379D0:
    W8(c.ebp - 0xEu, uint8_t(0x0u));  // 003379D0 mov byte ptr [ebp-0x0E], 0x00
    if (R32(c.edi - 0x8u) != 0x4u) goto loc_00337B47;  // 003379D8 jnz 0x00337B47
    if (uint32_t(R16(c.ebx + 0x13D0u)) != 0x0u) {  // 003379E6 jz 0x003379F9
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x13D2u)))));  // 003379E8 movsx eax, word ptr [ebx+0x13D2]
        if (c.eax == R32(c.esp + 0x10u)) goto loc_00337B47;  // 003379F3 jz 0x00337B47
    }
    LoadSS(c, 0, R32(c.edi - 0x4u));  // 003379F9 movss xmm0, dword ptr [edi-0x04]
    c.xmm[1] = X86Xmm{};  // 003379FE xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00337A04 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00337A29;  // 00337A08 jp 0x00337A29
    LoadSS(c, 0, R32(c.edi));  // 00337A0A movss xmm0, dword ptr [edi]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00337A11 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00337A29;  // 00337A15 jp 0x00337A29
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00337A17 movss xmm0, dword ptr [edi+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00337A1F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00337B47;  // 00337A23 jnp 0x00337B47
loc_00337A29:
    LoadSS(c, 0, R32(c.edi - 0x4u));  // 00337A29 movss xmm0, dword ptr [edi-0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB0u);  // 00337A2E subss xmm0, [0x00972BB0]
    c.eax = R32(0x948DB4u);  // 00337A36 mov eax, [0x00948DB4]
    ua = c.eax;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00337A3D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.edi));  // 00337A43 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB4u);  // 00337A47 subss xmm0, [0x00972BB4]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00337A4F movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00337A55 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x972BB8u);  // 00337A5A subss xmm0, [0x00972BB8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00337A62 movss [esp+0x20], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00337A68 movss [esp+0x2C], xmm1
    if (ua != 0) {  // 00337A6E jz 0x00337A77
        LoadSS(c, 0, R32(c.ebx + 0x38u));  // 00337A70 movss xmm0, dword ptr [ebx+0x38]
        goto loc_00337A7F;  // 00337A75 jmp 0x00337A7F
    }
    LoadSS(c, 0, R32(0x972BF4u));  // 00337A77 movss xmm0, dword ptr [0x00972BF4]
loc_00337A7F:
    c.ecx = c.esp + 0x24u;  // 00337A7F lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00337A83 movss [esp+0x14], xmm0
    CallAt(c, 0x002A1830, 0x00337A8E);  // 00337A89 call 0x002A1830
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00337A8E subss xmm0, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 00337A94 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00337A9C cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 00337AA0 and ecx, 0xFFFF
    W32(c.esp + 0x18u, c.ecx);  // 00337AA6 mov [esp+0x18], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00337AAA fild [esp+0x18]
    FstpF(c, c.esp + 0x18u);  // 00337AAE fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00337AB2 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EBD4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337AB6 fmul [0x0083EBD4]
    FstpF(c, c.esp + 0x1Cu);  // 00337ABC fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x28u)));  // 00337AC0 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337AC4 fmul [esp+0x28]
    x87_push(c, double(F(c.esp + 0x24u)));  // 00337AC8 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337ACC fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00337AD0 faddp st1, st0
    x87_push(c, double(F(0x83EAFCu)));  // 00337AD2 fld [0x0083EAFC]
    { uint32_t ea = (uint32_t)(0x83EAFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00337AD8 fmul [0x0083EAFC]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00337ADE faddp st1, st0
    FstpF(c, c.esp + 0x18u);  // 00337AE0 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00337AE4 fld [esp+0x18]
    CallAt(c, 0x0033ACF4, 0x00337AED);  // 00337AE8 call 0x0033ACF4
    FstpF(c, c.esp + 0x18u);  // 00337AED fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00337AF1 fld [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 00337AF5 cvtsi2ss xmm0, [edi+0x08]
    c.edx = R32(c.esp + 0x1Cu);  // 00337AFA mov edx, [esp+0x1C]
    Push(c, 0x1u);  // 00337AFE push 0x01
    Push(c, c.ecx);  // 00337B00 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00337B01 movss [esp], xmm0
    FstpF(c, c.esp + 0x20u);  // 00337B06 fstp [esp+0x20]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00337B0A movss xmm0, dword ptr [esp+0x20]
    Push(c, c.edx);  // 00337B10 push edx
    c.esi = c.ebp - 0x1Au;  // 00337B11 lea esi, [ebp-0x1A]
    CallAt(c, 0x00337810, 0x00337B19);  // 00337B14 call 0x00337810
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00337B19 movss xmm0, dword ptr [esp+0x20]
    W8(c.ebp - 0x1u, uint8_t(0x0u));  // 00337B1F mov byte ptr [ebp-0x01], 0x00
    W8(c.ebp, uint8_t(0x0u));  // 00337B23 mov byte ptr [ebp], 0x00
    if (c.xmm[0].f[0] > F(0x94AA00u)) {  // 00337B2E jbe 0x00337B36
        W8(c.ebp - 0x1u, uint8_t(0x1u));  // 00337B30 mov byte ptr [ebp-0x01], 0x01
        goto loc_00337B47;  // 00337B34 jmp 0x00337B47
    }
    LoadSS(c, 1, R32(0x948660u));  // 00337B36 movss xmm1, dword ptr [0x00948660]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00337B47;  // 00337B41 jbe 0x00337B47
    W8(c.ebp, uint8_t(0x1u));  // 00337B43 mov byte ptr [ebp], 0x01
loc_00337B47:
    c.esi = R32(c.esp + 0x10u);  // 00337B47 mov esi, [esp+0x10]
    c.esi = c.esi + 1u;  // 00337B4B inc esi
    c.edi = c.edi + 0x98u;  // 00337B4C add edi, 0x98
    c.ebp = c.ebp + 0x1Cu;  // 00337B52 add ebp, 0x1C
    ua = c.edi; ub = 0x973A50u;
    W32(c.esp + 0x10u, c.esi);  // 00337B5B mov [esp+0x10], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_003379D0;  // 00337B5F jl 0x003379D0
    c.edi = Pop(c);  // 00337B65 pop edi
    c.esi = Pop(c);  // 00337B66 pop esi
    c.ebp = Pop(c);  // 00337B67 pop ebp
    c.ebx = Pop(c);  // 00337B68 pop ebx
    c.esp = c.esp + 0x20u;  // 00337B69 add esp, 0x20
    return Ret(c);  // 00337B6C ret
}

// HudCompCompass_Update (00339C30)
// the compass's update: unless only the objectives show (+0x3c), the needle (0x3180a0, esi), the actors' markers
// (0x339830, eax), the firing enemies' (0x337b70, the compass on the stack; while 0x94d7d4 == 1) and the tanks'
// (0x339450, eax); then the objectives' (0x3379b0, eax)
void HudCompCompass_Update(X86Context& c) {
    Push(c, c.esi);  // 00339C30 push esi
    c.esi = c.ecx;  // 00339C31 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00339C33 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00339C38 jz 0x00339C6A
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 00339C3A mov al, byte ptr [esi+0x3C]
        if ((c.eax & 0xFF) == 0) {  // 00339C3F jnz 0x00339C63
            CallAt(c, 0x003180A0, 0x00339C46);  // 00339C41 call 0x003180A0
            c.eax = c.esi;  // 00339C46 mov eax, esi
            CallAt(c, 0x00339830, 0x00339C4D);  // 00339C48 call 0x00339830
            if (R32(0x94D7D4u) == 0x1u) {  // 00339C54 jnz 0x00339C5C
                Push(c, c.esi);  // 00339C56 push esi
                CallAt(c, 0x00337B70, 0x00339C5C);  // 00339C57 call 0x00337B70
            }
            c.eax = c.esi;  // 00339C5C mov eax, esi
            CallAt(c, 0x00339450, 0x00339C63);  // 00339C5E call 0x00339450
        }
        c.eax = c.esi;  // 00339C63 mov eax, esi
        CallAt(c, 0x003379B0, 0x00339C6A);  // 00339C65 call 0x003379B0
    }
    c.esi = Pop(c);  // 00339C6A pop esi
    return Ret(c, 0x4);  // 00339C6B ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00317550) { decomp::exact::HudCompIconCount_SetWidescreen(ctx); }
DECOMP_FUNC(00317AC0) { decomp::exact::HudManager_SetComponentColor(ctx); }
DECOMP_FUNC(00337810) { decomp::exact::HudCompCompass_PlaceMarker(ctx); }
DECOMP_FUNC(003379B0) { decomp::exact::HudCompCompass_UpdateObjectives(ctx); }
DECOMP_FUNC(00339C30) { decomp::exact::HudCompCompass_Update(ctx); }
