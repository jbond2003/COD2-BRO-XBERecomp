// game/bg_misc: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// BG_ChooseWeaponSlot (002B52B0)
// the slot a picked up weapon goes to: weapons without +0xa0 take none; slot types 1 and 2 (the game's jump table)
// the preferred primary slot when it is free, else the first primary slot that is free or holds a weapon that takes a
// slot, else 0; the others their type's slot unless a weapon there takes no slot
void BG_ChooseWeaponSlot(X86Context& c) {
    Push(c, c.edi);  // 002B52B0 push edi
    c.edi = R32(0x95F4D8u);  // 002B52B1 mov edi, [0x0095F4D8]
    c.ecx = R32(c.edi + c.ecx * 4);  // 002B52B7 mov ecx, [edi+ecx*4]
    c.edx = R32(c.ecx + 0xA0u);  // 002B52BA mov edx, [ecx+0xA0]
    if (c.edx == 0) goto loc_002B5367;  // 002B52C2 jz 0x002B5367
    c.ecx = R32(c.ecx + 0x9Cu);  // 002B52C8 mov ecx, [ecx+0x9C]
    c.edx = c.ecx - 0x1u;  // 002B52CE lea edx, [ecx-0x01]
    if (c.edx > 0x5u) goto loc_002B5367;  // 002B52D4 jnbe 0x002B5367
    switch (R32(c.edx * 4 + 0x2B536Cu)) {  // 002B52DA jmp [edx*4+0x2B536C]
    case 0x2B52E1u: goto loc_002B52E1;
    case 0x2B5348u: goto loc_002B5348;
    default: return Jump(c, R32(c.edx * 4 + 0x2B536Cu));
    }
loc_002B52E1:
    if (c.eax != 0x1u) {  // 002B52E4 jz 0x002B52EB
        if (c.eax != 0x2u) goto loc_002B5306;  // 002B52E9 jnz 0x002B5306
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x3F8u)));  // 002B52EB mov cl, byte ptr [esi+eax*1+0x3F8]
    if ((c.ecx & 0xFF) == 0) goto loc_002B5369;  // 002B52F4 jz 0x002B5369
    c.edx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002B52F6 movsx edx, cl
    c.ecx = R32(c.edi + c.edx * 4);  // 002B52F9 mov ecx, [edi+edx*4]
    c.edx = R32(c.ecx + 0xA0u);  // 002B52FC mov edx, [ecx+0xA0]
    if (c.edx != 0) goto loc_002B5369;  // 002B5304 jnz 0x002B5369
loc_002B5306:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3F9u)));  // 002B5306 mov al, byte ptr [esi+0x3F9]
    if ((c.eax & 0xFF) != 0) {  // 002B530E jz 0x002B5320
        c.edx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B5310 movsx edx, al
        c.eax = R32(c.edi + c.edx * 4);  // 002B5313 mov eax, [edi+edx*4]
        c.ecx = R32(c.eax + 0xA0u);  // 002B5316 mov ecx, [eax+0xA0]
        if (c.ecx == 0) goto loc_002B5327;  // 002B531E jz 0x002B5327
    }
    c.eax = 0x1u;  // 002B5320 mov eax, 0x01
    c.edi = Pop(c);  // 002B5325 pop edi
    return Ret(c);  // 002B5326 ret
loc_002B5327:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3FAu)));  // 002B5327 mov al, byte ptr [esi+0x3FA]
    if ((c.eax & 0xFF) != 0) {  // 002B532F jz 0x002B5341
        c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B5331 movsx ecx, al
        c.edx = R32(c.edi + c.ecx * 4);  // 002B5334 mov edx, [edi+ecx*4]
        c.eax = R32(c.edx + 0xA0u);  // 002B5337 mov eax, [edx+0xA0]
        if (c.eax == 0) goto loc_002B5367;  // 002B533F jz 0x002B5367
    }
    c.eax = 0x2u;  // 002B5341 mov eax, 0x02
    c.edi = Pop(c);  // 002B5346 pop edi
    return Ret(c);  // 002B5347 ret
loc_002B5348:
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)));  // 002B5348 mov dl, byte ptr [ecx+esi*1+0x3F8]
    if ((c.edx & 0xFF) != 0) {  // 002B5351 jz 0x002B5363
        c.eax = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 002B5353 movsx eax, dl
        c.edx = R32(c.edi + c.eax * 4);  // 002B5356 mov edx, [edi+eax*4]
        c.eax = R32(c.edx + 0xA0u);  // 002B5359 mov eax, [edx+0xA0]
        if (c.eax == 0) goto loc_002B5367;  // 002B5361 jz 0x002B5367
    }
    c.eax = c.ecx;  // 002B5363 mov eax, ecx
    c.edi = Pop(c);  // 002B5365 pop edi
    return Ret(c);  // 002B5366 ret
loc_002B5367:
    c.eax = 0u;  // 002B5367 xor eax, eax
loc_002B5369:
    c.edi = Pop(c);  // 002B5369 pop edi
    return Ret(c);  // 002B536A ret
}

// PM_StartLegsAnim (002AC7E0)
// the legs animation (+0x4ec, its toggle bit 0x200 flipped each time) unless the player is dead (+0x24 from 4) or
// pm +0xa is clear; anim 0 above the +0x88 limit becomes 0x17; in mode 5 (0x00960020 -> +0x94) it is stored as is
void PM_StartLegsAnim(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x92EFF4u);  // 002AC7E0 mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002AC7E6 mov eax, [edx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002AC83D;  // 002AC7EC jnl 0x002AC83D
    Push(c, c.ebx);  // 002AC7EE push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0xAu)));  // 002AC7EF mov bl, byte ptr [edx+0x0A]
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 002AC7F4 pop ebx
    if (ua == 0) goto loc_002AC83D;  // 002AC7F5 jz 0x002AC83D
    c.edx = R32(0x960020u);  // 002AC7F7 mov edx, [0x00960020]
    if (R32(c.edx + 0x94u) == 0x5u) {  // 002AC804 jnz 0x002AC80D
        W32(c.eax + 0x4ECu, c.ecx);  // 002AC806 mov [eax+0x4EC], ecx
        return Ret(c);  // 002AC80C ret
    }
    if (c.ecx != 0) goto loc_002AC827;  // 002AC80F jnz 0x002AC827
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002AC811 movss xmm0, dword ptr [eax+0x88]
    if (!(c.xmm[0].f[0] > F(0x83EC18u))) goto loc_002AC827;  // 002AC820 jbe 0x002AC827
    c.ecx = 0x17u;  // 002AC822 mov ecx, 0x17
loc_002AC827:
    c.edx = R32(c.eax + 0x4ECu);  // 002AC827 mov edx, [eax+0x4EC]
    c.edx = ~c.edx;  // 002AC82D not edx
    c.edx = c.edx & 0x200u;  // 002AC82F and edx, 0x200
    c.edx = c.edx | c.ecx;  // 002AC835 or edx, ecx
    W32(c.eax + 0x4ECu, c.edx);  // 002AC837 mov [eax+0x4EC], edx
loc_002AC83D:
    return Ret(c);  // 002AC83D ret
}

// BG_GetWeaponSpread (002B4D80)
// the weapon's spread for the player's stance: weapon def +0x64c standing, +0x650 crouched, +0x654 prone (aiming down
// the sights: +0x7b8, +0x7bc, +0x7c0) by pm_flags (+0x2c bits 1 prone, 2 crouched); while the view height (+0xac) moves
// to its target (+0xb4) since +0xb0, blended from the old stance's value: 400 ms into prone or, without +0xb8, into
// crouch, else 200 ms, the fraction kept from 0 to 1
void BG_GetWeaponSpread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F4D8u);  // 002B4D80 mov eax, [0x0095F4D8]
    Push(c, c.ebx);  // 002B4D85 push ebx
    Push(c, c.ebp);  // 002B4D86 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002B4D87 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002B4D8B push esi
    c.esi = R32(c.eax + c.edx * 4);  // 002B4D8C mov esi, [eax+edx*4]
    c.edx = R32(c.ecx + 0xB4u);  // 002B4D8F mov edx, [ecx+0xB4]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002B4D95 cvtsi2ss xmm0, edx
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.ecx + 0xACu)));  // 002B4DA0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B4F28;  // 002B4DA4 jnp 0x002B4F28
    c.ebx = R32(c.ecx + 0xB0u);  // 002B4DAA mov ebx, [ecx+0xB0]
    if (c.ebx == 0) goto loc_002B4F28;  // 002B4DB2 jz 0x002B4F28
    Push(c, c.edi);  // 002B4DB8 push edi
    c.edi = R32(c.ecx + 0x420u);  // 002B4DB9 mov edi, [ecx+0x420]
    if (c.edx == c.edi) {  // 002B4DC1 jnz 0x002B4DCA
        c.eax = 0x190u;  // 002B4DC3 mov eax, 0x190
        goto loc_002B4DED;  // 002B4DC8 jmp 0x002B4DED
    }
    if (c.edx == R32(c.ecx + 0x424u)) {  // 002B4DD0 jnz 0x002B4DE8
        c.eax = R32(c.ecx + 0xB8u);  // 002B4DD2 mov eax, [ecx+0xB8]
        c.eax = 0u - c.eax;  // 002B4DD8 neg eax
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002B4DDA sbb eax, eax
        c.eax = c.eax & 0xFFFFFF38u;  // 002B4DDC and eax, 0xFFFFFF38
        c.eax = c.eax + 0x190u;  // 002B4DE1 add eax, 0x190
        goto loc_002B4DED;  // 002B4DE6 jmp 0x002B4DED
    }
    c.eax = 0xC8u;  // 002B4DE8 mov eax, 0xC8
loc_002B4DED:
    c.ebp = c.ebp - c.ebx;  // 002B4DED sub ebp, ebx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002B4DEF cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 002B4DF3 cvtsi2ss xmm1, ebp
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002B4DF7 divss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 002B4DFB xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002B4E01 jnbe 0x002B4E10
        LoadSS(c, 0, R32(0x83EB20u));  // 002B4E03 movss xmm0, dword ptr [0x0083EB20]
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002B4E13;  // 002B4E0E jbe 0x002B4E13
    }
    c.xmm[1] = c.xmm[0];  // 002B4E10 movaps xmm1, xmm0
loc_002B4E13:
    c.eax = R32(c.esp + 0x18u);  // 002B4E13 mov eax, [esp+0x18]
    if (c.eax != 0) goto loc_002B4E96;  // 002B4E19 jnz 0x002B4E96
    if (c.edx != c.edi) goto loc_002B4E40;  // 002B4E1D jnz 0x002B4E40
    LoadSS(c, 0, R32(c.esi + 0x654u));  // 002B4E1F movss xmm0, dword ptr [esi+0x654]
loc_002B4E27:
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x650u);  // 002B4E27 subss xmm0, [esi+0x650]
    c.edi = Pop(c);  // 002B4E2F pop edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4E30 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x650u));  // 002B4E34 addss xmm0, [esi+0x650]
    c.esi = Pop(c);  // 002B4E3C pop esi
    c.ebp = Pop(c);  // 002B4E3D pop ebp
    c.ebx = Pop(c);  // 002B4E3E pop ebx
    return Ret(c);  // 002B4E3F ret
loc_002B4E40:
    if (c.edx == R32(c.ecx + 0x428u)) {  // 002B4E46 jnz 0x002B4E52
        LoadSS(c, 0, R32(c.esi + 0x64Cu));  // 002B4E48 movss xmm0, dword ptr [esi+0x64C]
        goto loc_002B4E27;  // 002B4E50 jmp 0x002B4E27
    }
    c.eax = R32(c.ecx + 0xB8u);  // 002B4E52 mov eax, [ecx+0xB8]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esi + 0x650u));  // 002B4E5A movss xmm0, dword ptr [esi+0x650]
    if (ua != 0) {  // 002B4E62 jz 0x002B4E7D
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x64Cu);  // 002B4E64 subss xmm0, [esi+0x64C]
        c.edi = Pop(c);  // 002B4E6C pop edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4E6D mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x64Cu));  // 002B4E71 addss xmm0, [esi+0x64C]
        c.esi = Pop(c);  // 002B4E79 pop esi
        c.ebp = Pop(c);  // 002B4E7A pop ebp
        c.ebx = Pop(c);  // 002B4E7B pop ebx
        return Ret(c);  // 002B4E7C ret
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x654u);  // 002B4E7D subss xmm0, [esi+0x654]
    c.edi = Pop(c);  // 002B4E85 pop edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4E86 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x654u));  // 002B4E8A addss xmm0, [esi+0x654]
    c.esi = Pop(c);  // 002B4E92 pop esi
    c.ebp = Pop(c);  // 002B4E93 pop ebp
    c.ebx = Pop(c);  // 002B4E94 pop ebx
    return Ret(c);  // 002B4E95 ret
loc_002B4E96:
    if (c.edx == c.edi) {  // 002B4E98 jnz 0x002B4EBB
        LoadSS(c, 0, R32(c.esi + 0x7C0u));  // 002B4E9A movss xmm0, dword ptr [esi+0x7C0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x7BCu);  // 002B4EA2 subss xmm0, [esi+0x7BC]
        c.edi = Pop(c);  // 002B4EAA pop edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4EAB mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x7BCu));  // 002B4EAF addss xmm0, [esi+0x7BC]
        c.esi = Pop(c);  // 002B4EB7 pop esi
        c.ebp = Pop(c);  // 002B4EB8 pop ebp
        c.ebx = Pop(c);  // 002B4EB9 pop ebx
        return Ret(c);  // 002B4EBA ret
    }
    if (c.edx == R32(c.ecx + 0x428u)) {  // 002B4EC1 jnz 0x002B4EE4
        LoadSS(c, 0, R32(c.esi + 0x7B8u));  // 002B4EC3 movss xmm0, dword ptr [esi+0x7B8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x7BCu);  // 002B4ECB subss xmm0, [esi+0x7BC]
        c.edi = Pop(c);  // 002B4ED3 pop edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4ED4 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x7BCu));  // 002B4ED8 addss xmm0, [esi+0x7BC]
        c.esi = Pop(c);  // 002B4EE0 pop esi
        c.ebp = Pop(c);  // 002B4EE1 pop ebp
        c.ebx = Pop(c);  // 002B4EE2 pop ebx
        return Ret(c);  // 002B4EE3 ret
    }
    c.eax = R32(c.ecx + 0xB8u);  // 002B4EE4 mov eax, [ecx+0xB8]
    ua = c.eax;
    LoadSS(c, 0, R32(c.esi + 0x7BCu));  // 002B4EEC movss xmm0, dword ptr [esi+0x7BC]
    if (ua != 0) {  // 002B4EF4 jz 0x002B4F0F
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x7B8u);  // 002B4EF6 subss xmm0, [esi+0x7B8]
        c.edi = Pop(c);  // 002B4EFE pop edi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4EFF mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x7B8u));  // 002B4F03 addss xmm0, [esi+0x7B8]
        c.esi = Pop(c);  // 002B4F0B pop esi
        c.ebp = Pop(c);  // 002B4F0C pop ebp
        c.ebx = Pop(c);  // 002B4F0D pop ebx
        return Ret(c);  // 002B4F0E ret
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x7C0u);  // 002B4F0F subss xmm0, [esi+0x7C0]
    c.edi = Pop(c);  // 002B4F17 pop edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4F18 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x7C0u));  // 002B4F1C addss xmm0, [esi+0x7C0]
    c.esi = Pop(c);  // 002B4F24 pop esi
    c.ebp = Pop(c);  // 002B4F25 pop ebp
    c.ebx = Pop(c);  // 002B4F26 pop ebx
    return Ret(c);  // 002B4F27 ret
loc_002B4F28:
    c.eax = R32(c.esp + 0x14u);  // 002B4F28 mov eax, [esp+0x14]
    ua = c.eax;
    c.ecx = R32(c.ecx + 0x2Cu);  // 002B4F2E mov ecx, [ecx+0x2C]
    if (ua == 0) {  // 002B4F31 jnz 0x002B4F61
        if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002B4F36 jz 0x002B4F44
            LoadSS(c, 0, R32(c.esi + 0x654u));  // 002B4F38 movss xmm0, dword ptr [esi+0x654]
            c.esi = Pop(c);  // 002B4F40 pop esi
            c.ebp = Pop(c);  // 002B4F41 pop ebp
            c.ebx = Pop(c);  // 002B4F42 pop ebx
            return Ret(c);  // 002B4F43 ret
        }
        if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 002B4F47 jz 0x002B4F55
            LoadSS(c, 0, R32(c.esi + 0x650u));  // 002B4F49 movss xmm0, dword ptr [esi+0x650]
            c.esi = Pop(c);  // 002B4F51 pop esi
            c.ebp = Pop(c);  // 002B4F52 pop ebp
            c.ebx = Pop(c);  // 002B4F53 pop ebx
            return Ret(c);  // 002B4F54 ret
        }
        LoadSS(c, 0, R32(c.esi + 0x64Cu));  // 002B4F55 movss xmm0, dword ptr [esi+0x64C]
        c.esi = Pop(c);  // 002B4F5D pop esi
        c.ebp = Pop(c);  // 002B4F5E pop ebp
        c.ebx = Pop(c);  // 002B4F5F pop ebx
        return Ret(c);  // 002B4F60 ret
    }
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002B4F64 jz 0x002B4F72
        LoadSS(c, 0, R32(c.esi + 0x7C0u));  // 002B4F66 movss xmm0, dword ptr [esi+0x7C0]
        c.esi = Pop(c);  // 002B4F6E pop esi
        c.ebp = Pop(c);  // 002B4F6F pop ebp
        c.ebx = Pop(c);  // 002B4F70 pop ebx
        return Ret(c);  // 002B4F71 ret
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 002B4F75 jz 0x002B4F83
        LoadSS(c, 0, R32(c.esi + 0x7BCu));  // 002B4F77 movss xmm0, dword ptr [esi+0x7BC]
        c.esi = Pop(c);  // 002B4F7F pop esi
        c.ebp = Pop(c);  // 002B4F80 pop ebp
        c.ebx = Pop(c);  // 002B4F81 pop ebx
        return Ret(c);  // 002B4F82 ret
    }
    LoadSS(c, 0, R32(c.esi + 0x7B8u));  // 002B4F83 movss xmm0, dword ptr [esi+0x7B8]
    c.esi = Pop(c);  // 002B4F8B pop esi
    c.ebp = Pop(c);  // 002B4F8C pop ebp
    c.ebx = Pop(c);  // 002B4F8D pop ebx
    return Ret(c);  // 002B4F8E ret
}

// BG_AmmoRoomForWeapon (002B5120)
// how much more ammo the player state can take for the weapon: room in its ammo slot (+0x598, max 0x00929818) or,
// with +0x6ec set, its clip slot (+0x5a0, max 0x00935338); for shared ammo (+0x5b0 from 0, max 0x00934a68) the
// group's maximum less each distinct slot of the group's weapons the player has (bits +0x3f0). The game marks the
// slots it has counted in two tables of 0x5c on its stack; the game's data has no slot past them.
void BG_AmmoRoomForWeapon(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B5120 push ebp
    c.ebp = c.esp;  // 002B5121 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002B5123 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x2F0u;  // 002B5126 sub esp, 0x2F0
    Push(c, c.esi);  // 002B512C push esi
    c.esi = R32(0x95F4D8u);  // 002B512D mov esi, [0x0095F4D8]
    c.edx = R32(c.esi + c.eax * 4);  // 002B5133 mov edx, [esi+eax*4]
    c.ecx = R32(c.edx + 0x598u);  // 002B5136 mov ecx, [edx+0x598]
    c.eax = R32(c.edx + 0x5A0u);  // 002B513C mov eax, [edx+0x5A0]
    Push(c, c.edi);  // 002B5142 push edi
    W32(c.esp + 0xCu, c.ecx);  // 002B5143 mov [esp+0x0C], ecx
    W32(c.esp + 0x14u, c.eax);  // 002B5147 mov [esp+0x14], eax
    c.eax = 0u;  // 002B514B xor eax, eax
    c.ecx = 0x5Cu;  // 002B514D mov ecx, 0x5C
    c.edi = c.esp + 0x188u;  // 002B5152 lea edi, [esp+0x188]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B5159 rep stosd
    c.ecx = 0x5Cu;  // 002B515B mov ecx, 0x5C
    c.edi = c.esp + 0x18u;  // 002B5160 lea edi, [esp+0x18]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B5164 rep stosd
    c.eax = R32(c.edx + 0x5B0u);  // 002B5166 mov eax, [edx+0x5B0]
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002B516E mov [esp+0x10], eax
    if (int32_t(ua) < 0) goto loc_002B5230;  // 002B5172 jl 0x002B5230
    c.ecx = R32(0x95F4D4u);  // 002B5178 mov ecx, [0x0095F4D4]
    c.eax = R32(c.eax * 4 + 0x934A68u);  // 002B517E mov eax, [eax*4+0x934A68]
    c.edx = 0x1u;  // 002B5185 mov edx, 0x01
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002B5264;  // 002B518C jl 0x002B5264
loc_002B5192:
    c.ecx = c.edx;  // 002B5192 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002B5194 and ecx, 0x1F
    c.edi = 0x1u;  // 002B5197 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002B519C shl edi, cl
    c.ecx = c.edx;  // 002B519E mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B51A0 sar ecx, 0x05
    if ((R32(c.ebx + c.ecx * 4 + 0x3F0u) & c.edi) == 0) goto loc_002B521B;  // 002B51AA jz 0x002B521B
    c.ecx = R32(c.esi + c.edx * 4);  // 002B51AC mov ecx, [esi+edx*4]
    c.edi = R32(c.esp + 0x10u);  // 002B51AF mov edi, [esp+0x10]
    if (R32(c.ecx + 0x5B0u) != c.edi) goto loc_002B521B;  // 002B51B9 jnz 0x002B521B
    c.edi = R32(c.ecx + 0x6ECu);  // 002B51BB mov edi, [ecx+0x6EC]
    if (c.edi != 0) {  // 002B51C3 jz 0x002B51ED
        c.ecx = R32(c.ecx + 0x5A0u);  // 002B51C5 mov ecx, [ecx+0x5A0]
        c.edi = R32(c.esp + c.ecx * 4 + 0x18u);  // 002B51CB mov edi, [esp+ecx*4+0x18]
        if (c.edi != 0) goto loc_002B521B;  // 002B51D1 jnz 0x002B521B
        c.ecx = R32(c.esi + c.edx * 4);  // 002B51D3 mov ecx, [esi+edx*4]
        c.ecx = R32(c.ecx + 0x5A0u);  // 002B51D6 mov ecx, [ecx+0x5A0]
        c.edi = R32(c.ebx + c.ecx * 4 + 0x280u);  // 002B51DC mov edi, [ebx+ecx*4+0x280]
        W32(c.esp + c.ecx * 4 + 0x18u, 0x1u);  // 002B51E3 mov dword ptr [esp+ecx*4+0x18], 0x01
        goto loc_002B5219;  // 002B51EB jmp 0x002B5219
    }
    c.ecx = R32(c.ecx + 0x598u);  // 002B51ED mov ecx, [ecx+0x598]
    c.edi = R32(c.esp + c.ecx * 4 + 0x188u);  // 002B51F3 mov edi, [esp+ecx*4+0x188]
    if (c.edi != 0) goto loc_002B521B;  // 002B51FC jnz 0x002B521B
    c.ecx = R32(c.esi + c.edx * 4);  // 002B51FE mov ecx, [esi+edx*4]
    c.ecx = R32(c.ecx + 0x598u);  // 002B5201 mov ecx, [ecx+0x598]
    c.edi = R32(c.ebx + c.ecx * 4 + 0x110u);  // 002B5207 mov edi, [ebx+ecx*4+0x110]
    W32(c.esp + c.ecx * 4 + 0x188u, 0x1u);  // 002B520E mov dword ptr [esp+ecx*4+0x188], 0x01
loc_002B5219:
    c.eax = c.eax - c.edi;  // 002B5219 sub eax, edi
loc_002B521B:
    c.ecx = R32(0x95F4D4u);  // 002B521B mov ecx, [0x0095F4D4]
    c.edx = c.edx + 1u;  // 002B5221 inc edx
    if (int32_t(c.edx) <= int32_t(c.ecx)) goto loc_002B5192;  // 002B5224 jle 0x002B5192
    c.edi = Pop(c);  // 002B522A pop edi
    c.esi = Pop(c);  // 002B522B pop esi
    c.esp = c.ebp;  // 002B522C mov esp, ebp
    c.ebp = Pop(c);  // 002B522E pop ebp
    return Ret(c);  // 002B522F ret
loc_002B5230:
    c.eax = R32(c.edx + 0x6ECu);  // 002B5230 mov eax, [edx+0x6EC]
    if (c.eax != 0) {  // 002B5238 jz 0x002B5252
        c.ecx = R32(c.esp + 0x14u);  // 002B523A mov ecx, [esp+0x14]
        c.eax = R32(c.ecx * 4 + 0x935338u);  // 002B523E mov eax, [ecx*4+0x935338]
        c.eax = c.eax - R32(c.ebx + c.ecx * 4 + 0x280u);  // 002B5245 sub eax, [ebx+ecx*4+0x280]
        c.edi = Pop(c);  // 002B524C pop edi
        c.esi = Pop(c);  // 002B524D pop esi
        c.esp = c.ebp;  // 002B524E mov esp, ebp
        c.ebp = Pop(c);  // 002B5250 pop ebp
        return Ret(c);  // 002B5251 ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 002B5252 mov ecx, [esp+0x0C]
    c.eax = R32(c.ecx * 4 + 0x929818u);  // 002B5256 mov eax, [ecx*4+0x929818]
    c.eax = c.eax - R32(c.ebx + c.ecx * 4 + 0x110u);  // 002B525D sub eax, [ebx+ecx*4+0x110]
loc_002B5264:
    c.edi = Pop(c);  // 002B5264 pop edi
    c.esi = Pop(c);  // 002B5265 pop esi
    c.esp = c.ebp;  // 002B5266 mov esp, ebp
    c.ebp = Pop(c);  // 002B5268 pop ebp
    return Ret(c);  // 002B5269 ret
}

// BG_GetWeaponSlot (002B5400)
// the inventory slot (bytes +0x3f8 + slot) that holds the weapon, or with follow set one of its alternate weapons
// (+0x718 chain), by the weapon's slot type (+0x9c: the game's jump table sends types 1 and 2 to slots 1 and 2);
// 0 when the player does not have it
void BG_GetWeaponSlot(X86Context& c) {
    Push(c, c.ebp);  // 002B5400 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002B5401 mov ebp, [esp+0x08]
    c.ecx = c.ebp;  // 002B5405 mov ecx, ebp
    c.ecx = c.ecx & 0x1Fu;  // 002B5407 and ecx, 0x1F
    c.eax = 0x1u;  // 002B540A mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002B540F shl eax, cl
    c.ecx = c.ebp;  // 002B5411 mov ecx, ebp
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B5413 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) {  // 002B541D jnz 0x002B5423
        c.eax = 0u;  // 002B541F xor eax, eax
        c.ebp = Pop(c);  // 002B5421 pop ebp
        return Ret(c);  // 002B5422 ret
    }
    Push(c, c.ebx);  // 002B5423 push ebx
    c.ebx = R32(0x95F4D8u);  // 002B5424 mov ebx, [0x0095F4D8]
    c.ecx = c.ebp;  // 002B542A mov ecx, ebp
    Push(c, c.esi);  // 002B542C push esi
    // 002B542D lea ecx, [ecx] (filler)
loc_002B5430:
    c.esi = R32(c.ebx + c.ecx * 4);  // 002B5430 mov esi, [ebx+ecx*4]
    c.eax = R32(c.esi + 0x9Cu);  // 002B5433 mov eax, [esi+0x9C]
    c.edx = c.eax - 0x1u;  // 002B5439 lea edx, [eax-0x01]
    if (c.edx > 0x5u) goto loc_002B548B;  // 002B543F jnbe 0x002B548B
    switch (R32(c.edx * 4 + 0x2B54A4u)) {  // 002B5441 jmp [edx*4+0x2B54A4]
    case 0x2B5448u: goto loc_002B5448;
    case 0x2B5467u: goto loc_002B5467;
    default: return Jump(c, R32(c.edx * 4 + 0x2B54A4u));
    }
loc_002B5448:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3F9u)))));  // 002B5448 movsx edx, byte ptr [edi+0x3F9]
    if (c.edx == c.ecx) goto loc_002B5491;  // 002B5451 jz 0x002B5491
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + 0x3FAu)))));  // 002B5453 movsx eax, byte ptr [edi+0x3FA]
    if (c.eax != c.ecx) goto loc_002B5473;  // 002B545C jnz 0x002B5473
    c.esi = Pop(c);  // 002B545E pop esi
    c.ebx = Pop(c);  // 002B545F pop ebx
    c.eax = 0x2u;  // 002B5460 mov eax, 0x02
    c.ebp = Pop(c);  // 002B5465 pop ebp
    return Ret(c);  // 002B5466 ret
loc_002B5467:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.edi * 1 + 0x3F8u)))));  // 002B5467 movsx edx, byte ptr [eax+edi*1+0x3F8]
    if (c.edx == c.ecx) goto loc_002B549A;  // 002B5471 jz 0x002B549A
loc_002B5473:
    c.eax = R32(c.esp + 0x14u);  // 002B5473 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_002B5487;  // 002B5479 jz 0x002B5487
    c.esi = R32(c.esi + 0x718u);  // 002B547B mov esi, [esi+0x718]
    if (c.esi == 0) goto loc_002B5487;  // 002B5483 jz 0x002B5487
    c.ecx = c.esi;  // 002B5485 mov ecx, esi
loc_002B5487:
    if (c.ecx != c.ebp) goto loc_002B5430;  // 002B5489 jnz 0x002B5430
loc_002B548B:
    c.esi = Pop(c);  // 002B548B pop esi
    c.ebx = Pop(c);  // 002B548C pop ebx
    c.eax = 0u;  // 002B548D xor eax, eax
    c.ebp = Pop(c);  // 002B548F pop ebp
    return Ret(c);  // 002B5490 ret
loc_002B5491:
    c.esi = Pop(c);  // 002B5491 pop esi
    c.ebx = Pop(c);  // 002B5492 pop ebx
    c.eax = 0x1u;  // 002B5493 mov eax, 0x01
    c.ebp = Pop(c);  // 002B5498 pop ebp
    return Ret(c);  // 002B5499 ret
loc_002B549A:
    c.eax = R32(c.esi + 0x9Cu);  // 002B549A mov eax, [esi+0x9C]
    c.esi = Pop(c);  // 002B54A0 pop esi
    c.ebx = Pop(c);  // 002B54A1 pop ebx
    c.ebp = Pop(c);  // 002B54A2 pop ebp
    return Ret(c);  // 002B54A3 ret
}

// PM_CmdScale (002B62F0)
// the move scale of a usercmd: speed (+0x50) * the largest of |forward|, |right|, |up| / (127 * |move|) on the x87,
// times the stance's speed scale (+0x430; +0x438 or +0x434 when the vertical move +0x4c is 0 and pm_flags bit 7 is
// clear), and more for pm types 2 and 3; 0 for no move
void PM_CmdScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002B62F0 sub esp, 0x08
    Push(c, c.esi);  // 002B62F3 push esi
    c.esi = c.eax;  // 002B62F4 mov esi, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x14u)))));  // 002B62F6 movsx eax, byte ptr [esi+0x14]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002B62FA cdq
    c.ecx = c.eax;  // 002B62FB mov ecx, eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x15u)))));  // 002B62FD movsx eax, byte ptr [esi+0x15]
    c.ecx = c.ecx ^ c.edx;  // 002B6301 xor ecx, edx
    c.ecx = c.ecx - c.edx;  // 002B6303 sub ecx, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002B6305 cdq
    c.eax = c.eax ^ c.edx;  // 002B6306 xor eax, edx
    c.eax = c.eax - c.edx;  // 002B6308 sub eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 002B630C mov [esp+0x04], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002B6310 jle 0x002B6318
        c.ecx = c.eax;  // 002B6312 mov ecx, eax
        W32(c.esp + 0x4u, c.ecx);  // 002B6314 mov [esp+0x04], ecx
    }
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x16u)))));  // 002B6318 movsx eax, byte ptr [esi+0x16]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002B631C cdq
    c.eax = c.eax ^ c.edx;  // 002B631D xor eax, edx
    c.eax = c.eax - c.edx;  // 002B631F sub eax, edx
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 002B6323 jle 0x002B632B
        c.ecx = c.eax;  // 002B6325 mov ecx, eax
        W32(c.esp + 0x4u, c.ecx);  // 002B6327 mov [esp+0x04], ecx
    }
    if (c.ecx == 0) {  // 002B632D jnz 0x002B6337
        c.xmm[0] = X86Xmm{};  // 002B632F xorps xmm0, xmm0
        c.esi = Pop(c);  // 002B6332 pop esi
        c.esp = c.esp + 0x8u;  // 002B6333 add esp, 0x08
        return Ret(c);  // 002B6336 ret
    }
    c.eax = R32(0x92EFF4u);  // 002B6337 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002B633C mov ecx, [eax]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x16u)))));  // 002B633E movsx eax, byte ptr [esi+0x16]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x15u)))));  // 002B6342 movsx edx, byte ptr [esi+0x15]
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x14u)))));  // 002B6346 movsx esi, byte ptr [esi+0x14]
    W32(c.esp + 0x8u, c.esi);  // 002B634A mov [esp+0x08], esi
    c.esi = c.edx;  // 002B634E mov esi, edx
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.edx));  // 002B6350 imul esi, edx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B6353 fild [esp+0x08]
    { uint32_t ea = (uint32_t)(c.ecx + 0x50u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B6357 fild [ecx+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002B635A fimul [esp+0x04]
    c.edx = c.eax;  // 002B635E mov edx, eax
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.eax));  // 002B6360 imul edx, eax
    W32(c.esp + 0x8u, c.esi);  // 002B6363 mov [esp+0x08], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B6367 fild [esp+0x08]
    W32(c.esp + 0x8u, c.edx);  // 002B636B mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x2Cu);  // 002B636F mov edx, [ecx+0x2C]
    ua = (c.edx & 0xFF);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 002B6374 fiadd [esp+0x08]
    { double v = ST(c, 2); x87_push(c, v); }  // 002B6378 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002B637A fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B637C faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002B637E fsqrt
    { ST(c, 2) = ST(c, 0); x87_pop(c); }  // 002B6380 fstp st2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002B6382 fxch st1
    { uint32_t ea = (uint32_t)(0x83ED88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6384 fmul [0x0083ED88]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002B638A fdivp st1, st0
    FstpF(c, c.esp + 0x4u);  // 002B638C fstp [esp+0x04]
    if (int8_t(ua) < 0) goto loc_002B63C0;  // 002B6390 js 0x002B63C0
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 002B6392 movss xmm0, dword ptr [ecx+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002B639E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B63C0;  // 002B63A2 jp 0x002B63C0
    if ((c.edx & 0x10000u) != 0) {  // 002B63AA jz 0x002B63B6
        LoadSS(c, 0, R32(c.ecx + 0x438u));  // 002B63AC movss xmm0, dword ptr [ecx+0x438]
        goto loc_002B63C8;  // 002B63B4 jmp 0x002B63C8
    }
    LoadSS(c, 0, R32(c.ecx + 0x434u));  // 002B63B6 movss xmm0, dword ptr [ecx+0x434]
    goto loc_002B63C8;  // 002B63BE jmp 0x002B63C8
loc_002B63C0:
    LoadSS(c, 0, R32(c.ecx + 0x430u));  // 002B63C0 movss xmm0, dword ptr [ecx+0x430]
loc_002B63C8:
    c.ecx = R32(c.ecx + 0x24u);  // 002B63C8 mov ecx, [ecx+0x24]
    ua = c.ecx; ub = 0x2u;
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 002B63CE mulss xmm0, [esp+0x04]
    if (ua == ub) {  // 002B63D4 jnz 0x002B63DE
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC9Cu));  // 002B63D6 mulss xmm0, [0x0083EC9C]
    }
    if (c.ecx == 0x3u) {  // 002B63E1 jnz 0x002B63EB
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECD0u));  // 002B63E3 mulss xmm0, [0x0083ECD0]
    }
    c.esi = Pop(c);  // 002B63EB pop esi
    c.esp = c.esp + 0x8u;  // 002B63EC add esp, 0x08
    return Ret(c);  // 002B63EF ret
}

// PM_AddEvent (002B63F0)
// the same for pm's player, with parameter 0
void PM_AddEvent(X86Context& c) {
    uint32_t ua = 0;
    ua = c.ecx;
    c.eax = R32(0x92EFF4u);  // 002B63F2 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002B63F7 mov eax, [eax]
    if (ua != 0) {  // 002B63F9 jz 0x002B6428
        c.edx = R32(c.eax + 0xC4u);  // 002B63FB mov edx, [eax+0xC4]
        c.ecx = (c.ecx & 0xFF);  // 002B6401 movzx ecx, cl
        c.edx = c.edx & 0x3u;  // 002B6404 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xC8u, c.ecx);  // 002B6407 mov [eax+edx*4+0xC8], ecx
        c.ecx = R32(c.eax + 0xC4u);  // 002B640E mov ecx, [eax+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002B6414 and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xD8u, 0x0u);  // 002B6417 mov dword ptr [eax+ecx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002B6422 inc [eax+0xC4]
    }
    return Ret(c);  // 002B6428 ret
}

// BG_EvaluateTrajectoryDelta (002B6710)
// a trajectory's velocity at time into result, by its type (+0; the game's jump table): stationary ones and those
// past their end zero, linear ones their delta (+0x18), sine ones the delta times the cosine of the cycle, gravity
// ones the delta less gravity (times 1, +0x0083066c or 0.5) * t on z, and two more the delta * t^2 or * t until the
// end (start +4, duration +8; t in seconds)
void BG_EvaluateTrajectoryDelta(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002B6710 mov eax, [esp+0x04]
    Push(c, c.esi);  // 002B6714 push esi
    c.esi = R32(c.eax);  // 002B6715 mov esi, [eax]
    ua = c.esi; ub = 0xAu;
    Push(c, c.edi);  // 002B671A push edi
    if (ua > ub) goto loc_002B68A8;  // 002B671B jnbe 0x002B68A8
    switch (R32(c.esi * 4 + 0x2B68BCu)) {  // 002B6721 jmp [esi*4+0x2B68BC]
    case 0x2B68A8u: goto loc_002B68A8;
    case 0x2B676Au: goto loc_002B676A;
    case 0x2B675Cu: goto loc_002B675C;
    case 0x2B6728u: goto loc_002B6728;
    case 0x2B677Eu: goto loc_002B677E;
    case 0x2B67BAu: goto loc_002B67BA;
    case 0x2B67FEu: goto loc_002B67FE;
    case 0x2B6842u: goto loc_002B6842;
    case 0x2B6862u: goto loc_002B6862;
    default: return Jump(c, R32(c.esi * 4 + 0x2B68BCu));
    }
loc_002B6728:
    c.edx = c.edx - R32(c.eax + 0x4u);  // 002B6728 sub edx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 002B672B mov [esp+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B672F fild [esp+0x0C]
    c.edi = Pop(c);  // 002B6733 pop edi
    c.esi = Pop(c);  // 002B6734 pop esi
    { uint32_t ea = (uint32_t)(c.eax + 0x8u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 002B6735 fidiv [eax+0x08]
    { uint32_t ea = (uint32_t)(0x83EDACu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6738 fmul [0x0083EDAC]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 002B673E fcos
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6740 fmul [0x0083EB24]
    { double v = ST(c, 0); x87_push(c, v); }  // 002B6746 fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6748 fmul [eax+0x18]
    FstpF(c, c.ecx);  // 002B674B fstp [ecx]
    { double v = ST(c, 0); x87_push(c, v); }  // 002B674D fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B674F fmul [eax+0x1C]
    FstpF(c, c.ecx + 0x4u);  // 002B6752 fstp [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6755 fmul [eax+0x20]
    FstpF(c, c.ecx + 0x8u);  // 002B6758 fstp [ecx+0x08]
    return Ret(c);  // 002B675B ret
loc_002B675C:
    c.esi = R32(c.eax + 0x8u);  // 002B675C mov esi, [eax+0x08]
    c.esi = c.esi + R32(c.eax + 0x4u);  // 002B675F add esi, [eax+0x04]
    if (int32_t(c.edx) > int32_t(c.esi)) goto loc_002B68A8;  // 002B6764 jnle 0x002B68A8
loc_002B676A:
    c.edx = R32(c.eax + 0x18u);  // 002B676A mov edx, [eax+0x18]
    W32(c.ecx, c.edx);  // 002B676D mov [ecx], edx
    c.edx = R32(c.eax + 0x1Cu);  // 002B676F mov edx, [eax+0x1C]
    W32(c.ecx + 0x4u, c.edx);  // 002B6772 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x20u);  // 002B6775 mov eax, [eax+0x20]
    c.edi = Pop(c);  // 002B6778 pop edi
    W32(c.ecx + 0x8u, c.eax);  // 002B6779 mov [ecx+0x08], eax
    c.esi = Pop(c);  // 002B677C pop esi
    return Ret(c);  // 002B677D ret
loc_002B677E:
    c.edx = c.edx - R32(c.eax + 0x4u);  // 002B677E sub edx, [eax+0x04]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002B6781 cvtsi2ss xmm1, edx
    c.edx = R32(c.eax + 0x18u);  // 002B6785 mov edx, [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 002B6788 mulss xmm1, [0x0083EB4C]
    W32(c.ecx, c.edx);  // 002B6790 mov [ecx], edx
    c.edx = R32(c.eax + 0x1Cu);  // 002B6792 mov edx, [eax+0x1C]
    W32(c.ecx + 0x4u, c.edx);  // 002B6795 mov [ecx+0x04], edx
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 002B6798 movss xmm0, dword ptr [eax+0x20]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B679D movss [ecx+0x08], xmm0
    LoadSS(c, 2, R32(0x94D450u));  // 002B67A2 movss xmm2, dword ptr [0x0094D450]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B67AA mulss xmm2, xmm1
    c.edi = Pop(c);  // 002B67AE pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002B67AF subss xmm0, xmm2
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B67B3 movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002B67B8 pop esi
    return Ret(c);  // 002B67B9 ret
loc_002B67BA:
    c.edx = c.edx - R32(c.eax + 0x4u);  // 002B67BA sub edx, [eax+0x04]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002B67BD cvtsi2ss xmm1, edx
    c.edx = R32(c.eax + 0x18u);  // 002B67C1 mov edx, [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 002B67C4 mulss xmm1, [0x0083EB4C]
    W32(c.ecx, c.edx);  // 002B67CC mov [ecx], edx
    c.edx = R32(c.eax + 0x1Cu);  // 002B67CE mov edx, [eax+0x1C]
    W32(c.ecx + 0x4u, c.edx);  // 002B67D1 mov [ecx+0x04], edx
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 002B67D4 movss xmm0, dword ptr [eax+0x20]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B67D9 movss [ecx+0x08], xmm0
    LoadSS(c, 2, R32(0x94D450u));  // 002B67DE movss xmm2, dword ptr [0x0094D450]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83066Cu));  // 002B67E6 mulss xmm2, [0x0083066C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B67EE mulss xmm2, xmm1
    c.edi = Pop(c);  // 002B67F2 pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002B67F3 subss xmm0, xmm2
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B67F7 movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002B67FC pop esi
    return Ret(c);  // 002B67FD ret
loc_002B67FE:
    c.edx = c.edx - R32(c.eax + 0x4u);  // 002B67FE sub edx, [eax+0x04]
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002B6801 cvtsi2ss xmm1, edx
    c.edx = R32(c.eax + 0x18u);  // 002B6805 mov edx, [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 002B6808 mulss xmm1, [0x0083EB4C]
    W32(c.ecx, c.edx);  // 002B6810 mov [ecx], edx
    c.edx = R32(c.eax + 0x1Cu);  // 002B6812 mov edx, [eax+0x1C]
    W32(c.ecx + 0x4u, c.edx);  // 002B6815 mov [ecx+0x04], edx
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 002B6818 movss xmm0, dword ptr [eax+0x20]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B681D movss [ecx+0x08], xmm0
    LoadSS(c, 2, R32(0x94D450u));  // 002B6822 movss xmm2, dword ptr [0x0094D450]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ECA0u));  // 002B682A mulss xmm2, [0x0083ECA0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B6832 mulss xmm2, xmm1
    c.edi = Pop(c);  // 002B6836 pop edi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002B6837 subss xmm0, xmm2
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B683B movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002B6840 pop esi
    return Ret(c);  // 002B6841 ret
loc_002B6842:
    c.esi = R32(c.eax + 0x4u);  // 002B6842 mov esi, [eax+0x04]
    c.edi = R32(c.eax + 0x8u);  // 002B6845 mov edi, [eax+0x08]
    c.edi = c.edi + c.esi;  // 002B6848 add edi, esi
    if (int32_t(c.edx) > int32_t(c.edi)) goto loc_002B68A8;  // 002B684C jnle 0x002B68A8
    c.edx = c.edx - c.esi;  // 002B684E sub edx, esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002B6850 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002B6854 mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002B685C mulss xmm0, xmm0
    goto loc_002B687C;  // 002B6860 jmp 0x002B687C
loc_002B6862:
    c.esi = R32(c.eax + 0x4u);  // 002B6862 mov esi, [eax+0x04]
    c.edi = R32(c.eax + 0x8u);  // 002B6865 mov edi, [eax+0x08]
    c.edi = c.edi + c.esi;  // 002B6868 add edi, esi
    if (int32_t(c.edx) > int32_t(c.edi)) goto loc_002B68A8;  // 002B686C jnle 0x002B68A8
    c.edx = c.edx - c.esi;  // 002B686E sub edx, esi
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002B6870 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002B6874 mulss xmm0, [0x0083EB4C]
loc_002B687C:
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002B687C movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B6881 mulss xmm1, xmm0
    W32(c.ecx, c.xmm[1].u[0]);  // 002B6885 movss [ecx], xmm1
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002B6889 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B688E mulss xmm1, xmm0
    W32(c.ecx + 0x4u, c.xmm[1].u[0]);  // 002B6892 movss [ecx+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002B6897 movss xmm1, dword ptr [eax+0x20]
    c.edi = Pop(c);  // 002B689C pop edi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B689D mulss xmm1, xmm0
    W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002B68A1 movss [ecx+0x08], xmm1
    c.esi = Pop(c);  // 002B68A6 pop esi
    return Ret(c);  // 002B68A7 ret
loc_002B68A8:
    c.xmm[0] = X86Xmm{};  // 002B68A8 xorps xmm0, xmm0
    c.edi = Pop(c);  // 002B68AB pop edi
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002B68AC movss [ecx+0x04], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 002B68B1 movss [ecx], xmm0
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002B68B5 movss [ecx+0x08], xmm0
    c.esi = Pop(c);  // 002B68BA pop esi
    return Ret(c);  // 002B68BB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B52B0) { decomp::exact::BG_ChooseWeaponSlot(ctx); }
DECOMP_FUNC(002AC7E0) { decomp::exact::PM_StartLegsAnim(ctx); }
DECOMP_FUNC(002B4D80) { decomp::exact::BG_GetWeaponSpread(ctx); }
DECOMP_FUNC(002B5120) { decomp::exact::BG_AmmoRoomForWeapon(ctx); }
DECOMP_FUNC(002B5400) { decomp::exact::BG_GetWeaponSlot(ctx); }
DECOMP_FUNC(002B62F0) { decomp::exact::PM_CmdScale(ctx); }
DECOMP_FUNC(002B63F0) { decomp::exact::PM_AddEvent(ctx); }
DECOMP_FUNC(002B6710) { decomp::exact::BG_EvaluateTrajectoryDelta(ctx); }
