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

// PM_AddFireSpread (002AC770)
// after a shot fired not fully aimed (ps +0x88 not 1): the weapon's kick per shot (def +0x660 times 0x0083eb8c) added
// to ps +0x4f0, which stops at 0x0083eb8c
void PM_AddFireSpread(X86Context& c) {
    c.edx = R32(0x92EFF4u);  // 002AC770 mov edx, [0x0092EFF4]
    c.ecx = R32(c.edx);  // 002AC776 mov ecx, [edx]
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002AC778 movss xmm0, dword ptr [ecx+0x88]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002AC787 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AC7CD;  // 002AC78B jnp 0x002AC7CD
    c.eax = R32(0x960020u);  // 002AC78D mov eax, [0x00960020]
    LoadSS(c, 1, R32(c.eax + 0x660u));  // 002AC792 movss xmm1, dword ptr [eax+0x660]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002AC79A movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002AC7A2 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0x4F0u));  // 002AC7A6 addss xmm1, [ecx+0x4F0]
    W32(c.ecx + 0x4F0u, c.xmm[1].u[0]);  // 002AC7AE movss [ecx+0x4F0], xmm1
    c.eax = R32(c.edx);  // 002AC7B6 mov eax, [edx]
    LoadSS(c, 1, R32(c.eax + 0x4F0u));  // 002AC7B8 movss xmm1, dword ptr [eax+0x4F0]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002AC7CD;  // 002AC7C3 jbe 0x002AC7CD
    W32(c.eax + 0x4F0u, c.xmm[0].u[0]);  // 002AC7C5 movss [eax+0x4F0], xmm0
loc_002AC7CD:
    return Ret(c);  // 002AC7CD ret
}

// PM_ViewHeightStance (002AD6D0)
// the stance of the view height the player is heading for (ps +0xa8): 2 crouched, 1 standing, else 0
void PM_ViewHeightStance(X86Context& c) {
    c.ecx = R32(c.eax + 0xA8u);  // 002AD6D0 mov ecx, [eax+0xA8]
    if (c.ecx == R32(c.eax + 0x424u)) {  // 002AD6DC jnz 0x002AD6E4
        c.eax = 0x2u;  // 002AD6DE mov eax, 0x02
        return Ret(c);  // 002AD6E3 ret
    }
    Push(c, c.esi);  // 002AD6E4 push esi
    c.esi = R32(c.eax + 0x420u);  // 002AD6E5 mov esi, [eax+0x420]
    c.edx = 0u;  // 002AD6EB xor edx, edx
    SetLow8(c.edx, (c.ecx == c.esi) ? 1u : 0u);  // 002AD6EF setz dl
    c.esi = Pop(c);  // 002AD6F2 pop esi
    c.eax = c.edx;  // 002AD6F3 mov eax, edx
    return Ret(c);  // 002AD6F5 ret
}

// PM_JumpEventForSurface (002B6070)
// the jump's event: 0x53 on a ladder (move flag 0x10), else the ground's surface type plus 0x46, 0 with no surface
void PM_JumpEventForSurface(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002B6070 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002B6075 mov ecx, [eax]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x10u) != 0) {  // 002B607B jz 0x002B6083
        c.eax = 0x53u;  // 002B607D mov eax, 0x53
        return Ret(c);  // 002B6082 ret
    }
    c.eax = R32(0x95FFE4u);  // 002B6083 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) {  // 002B608B jnz 0x002B6095
        c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B608D sar eax, 0x14
        c.eax = c.eax & 0x1Fu;  // 002B6090 and eax, 0x1F
        if (c.eax != 0) goto loc_002B6098;  // 002B6093 jnz 0x002B6098
    }
    c.eax = 0u;  // 002B6095 xor eax, eax
    return Ret(c);  // 002B6097 ret
loc_002B6098:
    c.eax = c.eax + 0x46u;  // 002B6098 add eax, 0x46
    return Ret(c);  // 002B609B ret
}

// PM_WeaponMeleeStrike (002BB9E0)
// the melee strike: the weapon's time at least the def's +0x5ec less +0x5d8, event 0xaa, weapon state 0xb (the
// strike's recovery), and move flag 0x400 when prone
void PM_WeaponMeleeStrike(X86Context& c) {
    c.ecx = R32(0x960020u);  // 002BB9E0 mov ecx, [0x00960020]
    c.edx = R32(c.ecx + 0x5D8u);  // 002BB9E6 mov edx, [ecx+0x5D8]
    c.eax = R32(c.ecx + 0x5ECu);  // 002BB9EC mov eax, [ecx+0x5EC]
    c.ecx = R32(0x92EFF4u);  // 002BB9F2 mov ecx, [0x0092EFF4]
    c.eax = c.eax - c.edx;  // 002BB9F8 sub eax, edx
    c.edx = R32(c.ecx);  // 002BB9FA mov edx, [ecx]
    if (int32_t(R32(c.edx + 0x34u)) < int32_t(c.eax)) {  // 002BB9FF jnl 0x002BBA04
        W32(c.edx + 0x34u, c.eax);  // 002BBA01 mov [edx+0x34], eax
    }
    c.eax = R32(c.ecx);  // 002BBA04 mov eax, [ecx]
    c.edx = R32(c.eax + 0xC4u);  // 002BBA06 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BBA0C and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0xAAu);  // 002BBA0F mov dword ptr [eax+edx*4+0xC8], 0xAA
    c.edx = R32(c.eax + 0xC4u);  // 002BBA1A mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BBA20 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BBA23 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BBA2E inc [eax+0xC4]
    c.eax = R32(c.ecx);  // 002BBA34 mov eax, [ecx]
    W32(c.eax + 0x84u, 0xBu);  // 002BBA36 mov dword ptr [eax+0x84], 0x0B
    c.ecx = R32(c.ecx);  // 002BBA40 mov ecx, [ecx]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x1u) != 0) {  // 002BBA46 jz 0x002BBA4F
        W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) | 0x400u);  // 002BBA48 or dword ptr [ecx+0x2C], 0x400
    }
    return Ret(c);  // 002BBA4F ret
}

// PM_WeaponReady (002BC570)
// the weapon state (ps +0x84) back to ready; with a weapon in the command the legs go to the idle animation first
// (only when they are not already in it)
void PM_WeaponReady(X86Context& c) {
    Push(c, c.esi);  // 002BC570 push esi
    c.esi = R32(0x92EFF4u);  // 002BC571 mov esi, [0x0092EFF4]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xAu)));  // 002BC577 mov al, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002BC57A xor ecx, ecx
    if ((c.eax & 0xFF) != 0) {  // 002BC57E jz 0x002BC5BA
        c.eax = R32(c.esi);  // 002BC580 mov eax, [esi]
        LoadSS(c, 0, R32(c.eax + 0x88u));  // 002BC582 movss xmm0, dword ptr [eax+0x88]
        if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002BC591 jbe 0x002BC598
            c.ecx = 0x17u;  // 002BC593 mov ecx, 0x17
        }
        c.eax = R32(c.eax + 0x4ECu);  // 002BC598 mov eax, [eax+0x4EC]
        c.eax = c.eax & 0xFFFFFDFFu;  // 002BC59E and eax, 0xFFFFFDFF
        if (c.eax == c.ecx) goto loc_002BC5C8;  // 002BC5A5 jz 0x002BC5C8
        CallAt(c, 0x002AC7E0, 0x002BC5AC);  // 002BC5A7 call 0x002AC7E0
        c.ecx = R32(c.esi);  // 002BC5AC mov ecx, [esi]
        W32(c.ecx + 0x84u, 0x0u);  // 002BC5AE mov dword ptr [ecx+0x84], 0x00
        c.esi = Pop(c);  // 002BC5B8 pop esi
        return Ret(c);  // 002BC5B9 ret
    }
    c.edx = R32(c.esi);  // 002BC5BA mov edx, [esi]
    W32(c.edx + 0x84u, 0x0u);  // 002BC5BC mov dword ptr [edx+0x84], 0x00
    c.esi = Pop(c);  // 002BC5C6 pop esi
    return Ret(c);  // 002BC5C7 ret
loc_002BC5C8:
    c.eax = R32(c.esi);  // 002BC5C8 mov eax, [esi]
    W32(c.eax + 0x84u, 0x0u);  // 002BC5CA mov dword ptr [eax+0x84], 0x00
    c.esi = Pop(c);  // 002BC5D4 pop esi
    return Ret(c);  // 002BC5D5 ret
}

// PM_CrashLand (002BC990)
// a landing (Q3 PM_CrashLand), not underwater (pm +0x121 3): the fall's speed from pml's previous velocity
// (0x00960018), the height fallen (0x0096000c) and gravity (ps +0x48) on the x87, as delta^2 / 2g; damage 0..100
// between the thresholds 0x00934be0 and 0x0092bd68 (none on surface flag 1 or prone, halved at water level 2) and a
// view dip (0..24) above 0x0083eccc; with damage below 100 (not on surface flag 2) a slowdown (ps +0x30, 500 + 35 per
// point up to 2000, flag 0x100) scaling the velocity, else 0x0083ec3c; the fall event 0x74 plus the surface with
// the damage; without damage the step events for falls over 0x0083100c, or the land event with the dip
void PM_CrashLand(X86Context& c) {
    float fa = 0, fb = 0;
    c.edx = R32(0x92EFF4u);  // 002BC990 mov edx, [0x0092EFF4]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x121u)));  // 002BC996 mov al, byte ptr [edx+0x121]
    c.esp = c.esp - 0x14u;  // 002BC99C sub esp, 0x14
    if ((c.eax & 0xFF) == 0x3u) goto loc_002BCCB6;  // 002BC9A1 jz 0x002BCCB6
    c.xmm[2] = X86Xmm{};  // 002BC9A7 xorps xmm2, xmm2
    LoadSS(c, 1, R32(0x960018u));  // 002BC9AA movss xmm1, dword ptr [0x00960018]
    LoadSS(c, 4, R32(0x83EB24u));  // 002BC9B2 movss xmm4, dword ptr [0x0083EB24]
    LoadSS(c, 5, R32(0x83100Cu));  // 002BC9BA movss xmm5, dword ptr [0x0083100C]
    Push(c, c.edi);  // 002BC9C2 push edi
    c.edi = R32(c.edx);  // 002BC9C3 mov edi, [edx]
    c.xmm[3].f[0] = float(int32_t(R32(c.edi + 0x48u)));  // 002BC9C5 cvtsi2ss xmm3, [edi+0x48]
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 002BC9CA movss [esp+0x14], xmm3
    c.xmm[0] = c.xmm[2];  // 002BC9D0 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002BC9D3 subss xmm0, xmm3
    LoadSS(c, 3, R32(0x96000Cu));  // 002BC9D7 movss xmm3, dword ptr [0x0096000C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edi + 0x8u);  // 002BC9DF subss xmm3, [edi+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BC9E4 movss [esp+0x10], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002BC9EA mulss xmm0, xmm4
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002BC9EE movss [esp+0x04], xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002BC9F4 mulss xmm3, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002BC9F8 mulss xmm1, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002BC9FC mulss xmm3, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002BCA00 subss xmm1, xmm3
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BCA07 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002BCA0D movss [esp+0x08], xmm1
    if (fa > fb) goto loc_002BCCB5;  // 002BCA13 jnbe 0x002BCCB5
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BCA19 fld [esp+0x04]
    LoadSS(c, 1, R32(0x934BE0u));  // 002BCA1D movss xmm1, dword ptr [0x00934BE0]
    { ST(c, 0) = -ST(c, 0); }  // 002BCA25 fchs
    LoadSS(c, 3, R32(0x92BD68u));  // 002BCA27 movss xmm3, dword ptr [0x0092BD68]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    x87_push(c, double(F(c.esp + 0x8u)));  // 002BCA32 fld [esp+0x08]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002BCA36 fsqrt
    Push(c, c.ebx);  // 002BCA38 push ebx
    SetLow8(c.ebx, uint32_t(R8(0x95FFE4u)));  // 002BCA39 mov bl, byte ptr [0x0095FFE4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002BCA3F fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002BCA41 fxch st1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 002BCA43 fsubp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002BCA45 fld [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 002BCA49 fadd st0, st0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002BCA4B fdivp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BCA4D fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BCA51 fadd [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BCA55 fmul [0x0083EB34]
    { double v = ST(c, 0); x87_push(c, v); }  // 002BCA5B fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002BCA5D fmul st0, st1
    x87_push(c, double(F(c.esp + 0x18u)));  // 002BCA5F fld [esp+0x18]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 002BCA63 fadd st0, st0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002BCA65 fdivp st1, st0
    FstpF(c, c.esp + 0x18u);  // 002BCA67 fstp [esp+0x18]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BCA6B movss xmm0, dword ptr [esp+0x18]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BCA71 fstp st0
    if (fa >= fb) goto loc_002BCAC1;  // 002BCA73 jnb 0x002BCAC1
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002BCAC1;  // 002BCA78 jnbe 0x002BCAC1
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002BCAC1;  // 002BCA7D jnb 0x002BCAC1
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_002BCAC1;  // 002BCA82 jnz 0x002BCAC1
    if (int32_t(R32(c.edi + 0x24u)) >= int32_t(0x4u)) goto loc_002BCAC1;  // 002BCA88 jnl 0x002BCAC1
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) {  // 002BCA8D jb 0x002BCA96
        c.ecx = 0x64u;  // 002BCA8F mov ecx, 0x64
        goto loc_002BCAC3;  // 002BCA94 jmp 0x002BCAC3
    }
    c.xmm[2] = c.xmm[0];  // 002BCA96 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002BCA99 subss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002BCA9D subss xmm3, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 002BCAA1 divss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB90u));  // 002BCAA5 mulss xmm2, [0x0083EB90]
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002BCAAD cvttss2si ecx, xmm2
    if (int32_t(c.ecx) < 0) goto loc_002BCAC1;  // 002BCAB3 jl 0x002BCAC1
    if (int32_t(c.ecx) <= int32_t(0x64u)) goto loc_002BCAC3;  // 002BCAB8 jle 0x002BCAC3
    c.ecx = 0x64u;  // 002BCABA mov ecx, 0x64
    goto loc_002BCAC3;  // 002BCABF jmp 0x002BCAC3
loc_002BCAC1:
    c.ecx = 0u;  // 002BCAC1 xor ecx, ecx
loc_002BCAC3:
    if ((c.eax & 0xFF) == 0x2u) {  // 002BCAC5 jnz 0x002BCAD3
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002BCAC7 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002BCACB mulss xmm1, xmm4
        c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002BCACF cvttss2si ecx, xmm1
    }
    LoadSS(c, 1, R32(0x83ECCCu));  // 002BCAD3 movss xmm1, dword ptr [0x0083ECCC]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.esi);  // 002BCADE push esi
    if (fa >= fb) {  // 002BCADF jb 0x002BCAE5
        c.esi = 0u;  // 002BCAE1 xor esi, esi
        goto loc_002BCB0E;  // 002BCAE3 jmp 0x002BCB0E
    }
    c.xmm[2] = c.xmm[0];  // 002BCAE5 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002BCAE8 subss xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE7Cu));  // 002BCAEC mulss xmm2, [0x0083EE7C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB20u));  // 002BCAF4 addss xmm2, [0x0083EB20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002BCAFC mulss xmm2, xmm5
    c.esi = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002BCB00 cvttss2si esi, xmm2
    if (int32_t(c.esi) <= int32_t(0x18u)) goto loc_002BCB0E;  // 002BCB07 jle 0x002BCB0E
    c.esi = 0x18u;  // 002BCB09 mov esi, 0x18
loc_002BCB0E:
    if (c.ecx == 0) goto loc_002BCC30;  // 002BCB10 jz 0x002BCC30
    if (int32_t(c.ecx) >= int32_t(0x64u)) goto loc_002BCBBE;  // 002BCB19 jnl 0x002BCBBE
    if (((c.ebx & 0xFF) & 0x2u) != 0) goto loc_002BCBBE;  // 002BCB22 jnz 0x002BCBBE
    c.eax = c.ecx;  // 002BCB28 mov eax, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x23u));  // 002BCB2A imul eax, eax, 0x23
    c.eax = c.eax + 0x1F4u;  // 002BCB2D add eax, 0x1F4
    if (int32_t(c.eax) > int32_t(0x7D0u)) {  // 002BCB37 jle 0x002BCB48
        LoadSS(c, 4, R32(0x83ECA0u));  // 002BCB39 movss xmm4, dword ptr [0x0083ECA0]
        c.eax = 0x7D0u;  // 002BCB41 mov eax, 0x7D0
        goto loc_002BCB80;  // 002BCB46 jmp 0x002BCB80
    }
    if (int32_t(c.eax) <= int32_t(0x1F4u)) goto loc_002BCB80;  // 002BCB4D jle 0x002BCB80
    if (int32_t(c.eax) >= int32_t(0x5DCu)) {  // 002BCB54 jl 0x002BCB60
        LoadSS(c, 4, R32(0x83ECA0u));  // 002BCB56 movss xmm4, dword ptr [0x0083ECA0]
        goto loc_002BCB80;  // 002BCB5E jmp 0x002BCB80
    }
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002BCB60 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 002BCB64 subss xmm0, [0x0083EBEC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002BCB6C mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83066Cu));  // 002BCB74 mulss xmm0, [0x0083066C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002BCB7C subss xmm4, xmm0
loc_002BCB80:
    W32(c.edi + 0x30u, c.eax);  // 002BCB80 mov [edi+0x30], eax
    c.eax = R32(c.edx);  // 002BCB83 mov eax, [edx]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x100u);  // 002BCB85 or dword ptr [eax+0x2C], 0x100
    c.eax = R32(c.edx);  // 002BCB8C mov eax, [edx]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002BCB8E movss xmm0, dword ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002BCB93 mulss xmm0, xmm4
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002BCB97 movss [eax+0x10], xmm0
    c.eax = R32(c.edx);  // 002BCB9C mov eax, [edx]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002BCB9E movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002BCBA3 mulss xmm0, xmm4
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002BCBA7 movss [eax+0x14], xmm0
    c.eax = R32(c.edx);  // 002BCBAC mov eax, [edx]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002BCBAE movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002BCBB3 mulss xmm0, xmm4
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002BCBB7 movss [eax+0x18], xmm0
    goto loc_002BCBF4;  // 002BCBBC jmp 0x002BCBF4
loc_002BCBBE:
    LoadSS(c, 1, R32(c.edi + 0x10u));  // 002BCBBE movss xmm1, dword ptr [edi+0x10]
    LoadSS(c, 0, R32(0x83EC3Cu));  // 002BCBC3 movss xmm0, dword ptr [0x0083EC3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCBCB mulss xmm1, xmm0
    W32(c.edi + 0x10u, c.xmm[1].u[0]);  // 002BCBCF movss [edi+0x10], xmm1
    c.eax = R32(c.edx);  // 002BCBD4 mov eax, [edx]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002BCBD6 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCBDB mulss xmm1, xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002BCBDF movss [eax+0x14], xmm1
    c.eax = R32(c.edx);  // 002BCBE4 mov eax, [edx]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002BCBE6 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCBEB mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002BCBEF movss [eax+0x18], xmm1
loc_002BCBF4:
    c.eax = R32(0x95FFE4u);  // 002BCBF4 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 002BCBFC jz 0x002BCC15
        c.eax = 0u;  // 002BCBFE xor eax, eax
        Push(c, c.ecx);  // 002BCC00 push ecx
        c.ecx = c.eax + 0x74u;  // 002BCC01 lea ecx, [eax+0x74]
        c.eax = R32(c.edx);  // 002BCC04 mov eax, [edx]
        CallAt(c, 0x002AD700, 0x002BCC0B);  // 002BCC06 call 0x002AD700
        c.esp = c.esp + 0x4u;  // 002BCC0B add esp, 0x04
        c.esi = Pop(c);  // 002BCC0E pop esi
        c.ebx = Pop(c);  // 002BCC0F pop ebx
        c.edi = Pop(c);  // 002BCC10 pop edi
        c.esp = c.esp + 0x14u;  // 002BCC11 add esp, 0x14
        return Ret(c);  // 002BCC14 ret
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002BCC15 sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 002BCC18 and eax, 0x1F
    Push(c, c.ecx);  // 002BCC1B push ecx
    c.ecx = c.eax + 0x74u;  // 002BCC1C lea ecx, [eax+0x74]
    c.eax = R32(c.edx);  // 002BCC1F mov eax, [edx]
    CallAt(c, 0x002AD700, 0x002BCC26);  // 002BCC21 call 0x002AD700
    c.esp = c.esp + 0x4u;  // 002BCC26 add esp, 0x04
    c.esi = Pop(c);  // 002BCC29 pop esi
    c.ebx = Pop(c);  // 002BCC2A pop ebx
    c.edi = Pop(c);  // 002BCC2B pop edi
    c.esp = c.esp + 0x14u;  // 002BCC2C add esp, 0x14
    return Ret(c);  // 002BCC2F ret
loc_002BCC30:
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) {  // 002BCC33 jbe 0x002BCCB3
        LoadSS(c, 2, R32(0x83ED78u));  // 002BCC35 movss xmm2, dword ptr [0x0083ED78]
        if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002BCC40 jbe 0x002BCC54
            CallAt(c, 0x002B6000, 0x002BCC47);  // 002BCC42 call 0x002B6000
            c.esi = Pop(c);  // 002BCC47 pop esi
            c.ebx = Pop(c);  // 002BCC48 pop ebx
            c.ecx = c.eax;  // 002BCC49 mov ecx, eax
            c.edi = Pop(c);  // 002BCC4B pop edi
            c.esp = c.esp + 0x14u;  // 002BCC4C add esp, 0x14
            return Jump(c, 0x002B63F0);  // 002BCC4F jmp 0x002B63F0
        }
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002BCC57 jbe 0x002BCC6B
            CallAt(c, 0x002B5FE0, 0x002BCC5E);  // 002BCC59 call 0x002B5FE0
            c.esi = Pop(c);  // 002BCC5E pop esi
            c.ebx = Pop(c);  // 002BCC5F pop ebx
            c.ecx = c.eax;  // 002BCC60 mov ecx, eax
            c.edi = Pop(c);  // 002BCC62 pop edi
            c.esp = c.esp + 0x14u;  // 002BCC63 add esp, 0x14
            return Jump(c, 0x002B63F0);  // 002BCC66 jmp 0x002B63F0
        }
        LoadSS(c, 1, R32(c.edi + 0x10u));  // 002BCC6B movss xmm1, dword ptr [edi+0x10]
        LoadSS(c, 0, R32(0x83EC3Cu));  // 002BCC70 movss xmm0, dword ptr [0x0083EC3C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCC78 mulss xmm1, xmm0
        W32(c.edi + 0x10u, c.xmm[1].u[0]);  // 002BCC7C movss [edi+0x10], xmm1
        c.eax = R32(c.edx);  // 002BCC81 mov eax, [edx]
        LoadSS(c, 1, R32(c.eax + 0x14u));  // 002BCC83 movss xmm1, dword ptr [eax+0x14]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCC88 mulss xmm1, xmm0
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002BCC8C movss [eax+0x14], xmm1
        c.eax = R32(c.edx);  // 002BCC91 mov eax, [edx]
        LoadSS(c, 1, R32(c.eax + 0x18u));  // 002BCC93 movss xmm1, dword ptr [eax+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BCC98 mulss xmm1, xmm0
        Push(c, c.esi);  // 002BCC9C push esi
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002BCC9D movss [eax+0x18], xmm1
        CallAt(c, 0x002B5FC0, 0x002BCCA7);  // 002BCCA2 call 0x002B5FC0
        c.ecx = c.eax;  // 002BCCA7 mov ecx, eax
        c.eax = R32(c.edx);  // 002BCCA9 mov eax, [edx]
        CallAt(c, 0x002AD700, 0x002BCCB0);  // 002BCCAB call 0x002AD700
        c.esp = c.esp + 0x4u;  // 002BCCB0 add esp, 0x04
    }
    c.esi = Pop(c);  // 002BCCB3 pop esi
    c.ebx = Pop(c);  // 002BCCB4 pop ebx
loc_002BCCB5:
    c.edi = Pop(c);  // 002BCCB5 pop edi
loc_002BCCB6:
    c.esp = c.esp + 0x14u;  // 002BCCB6 add esp, 0x14
    return Ret(c);  // 002BCCB9 ret
}

// PM_StartJump (002BCCC0)
// a jump of the given height: off the ground (pml +0x2c/+0x30 and ps +0x60 cleared), the upward speed
// sqrt(2 * height * gravity) (ps +0x48) on the x87, move flags 0x2008, the move timer cleared and the jump's start
// height (ps +0x74) the origin's z
void PM_StartJump(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002BCCC0 mov eax, [0x0092EFF4]
    c.edx = 0u;  // 002BCCC5 xor edx, edx
    W32(0x95FFB0u, c.edx);  // 002BCCC7 mov [0x0095FFB0], edx
    W32(0x95FFACu, c.edx);  // 002BCCCD mov [0x0095FFAC], edx
    c.ecx = R32(c.eax);  // 002BCCD3 mov ecx, [eax]
    W32(c.ecx + 0x60u, c.edx);  // 002BCCD5 mov [ecx+0x60], edx
    c.ecx = R32(c.eax);  // 002BCCD8 mov ecx, [eax]
    { uint32_t ea = (uint32_t)(c.ecx + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002BCCDA fild [ecx+0x48]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002BCCDD fld [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 002BCCE1 fadd st0, st0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 002BCCE3 fmulp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002BCCE5 fsqrt
    FstpF(c, c.ecx + 0x18u);  // 002BCCE7 fstp [ecx+0x18]
    c.ecx = R32(c.eax);  // 002BCCEA mov ecx, [eax]
    W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) | 0x2008u);  // 002BCCEC or dword ptr [ecx+0x2C], 0x2008
    c.ecx = R32(c.eax);  // 002BCCF3 mov ecx, [eax]
    W32(c.ecx + 0x30u, c.edx);  // 002BCCF5 mov [ecx+0x30], edx
    c.eax = R32(c.eax);  // 002BCCF8 mov eax, [eax]
    c.edx = R32(c.eax + 0x8u);  // 002BCCFA mov edx, [eax+0x08]
    W32(c.eax + 0x74u, c.edx);  // 002BCCFD mov [eax+0x74], edx
    return Ret(c);  // 002BCD00 ret
}

// PM_StartReloadLegsAnim (002C2170)
// the legs animation of a reload: aimed (ps +0x88 above 0x0083ed08) 5, or 6 with an empty clip; unaimed (below
// 0x0083eb94) 2, or 3 with an empty clip; between the two none
void PM_StartReloadLegsAnim(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002C2170 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002C2175 mov eax, [eax]
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002C2177 movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83ED08u)) {  // 002C2186 jbe 0x002C21B0
        c.edx = R32(0x95F4D8u);  // 002C2188 mov edx, [0x0095F4D8]
        c.ecx = R32(c.eax + 0x80u);  // 002C218E mov ecx, [eax+0x80]
        c.ecx = R32(c.edx + c.ecx * 4);  // 002C2194 mov ecx, [edx+ecx*4]
        c.edx = R32(c.ecx + 0x5A0u);  // 002C2197 mov edx, [ecx+0x5A0]
        c.ecx = R32(c.eax + c.edx * 4 + 0x280u);  // 002C219D mov ecx, [eax+edx*4+0x280]
        c.ecx = 0u - c.ecx;  // 002C21A4 neg ecx
        c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 002C21A6 sbb ecx, ecx
        c.ecx = c.ecx + 0x6u;  // 002C21A8 add ecx, 0x06
        return Jump(c, 0x002AC7E0);  // 002C21AB jmp 0x002AC7E0
    }
    LoadSS(c, 0, R32(0x83EB94u));  // 002C21B0 movss xmm0, dword ptr [0x0083EB94]
    if (c.xmm[0].f[0] > F(c.eax + 0x88u)) {  // 002C21BF jbe 0x002C21E9
        c.edx = R32(0x95F4D8u);  // 002C21C1 mov edx, [0x0095F4D8]
        c.ecx = R32(c.eax + 0x80u);  // 002C21C7 mov ecx, [eax+0x80]
        c.ecx = R32(c.edx + c.ecx * 4);  // 002C21CD mov ecx, [edx+ecx*4]
        c.edx = R32(c.ecx + 0x5A0u);  // 002C21D0 mov edx, [ecx+0x5A0]
        c.ecx = R32(c.eax + c.edx * 4 + 0x280u);  // 002C21D6 mov ecx, [eax+edx*4+0x280]
        c.ecx = 0u - c.ecx;  // 002C21DD neg ecx
        c.ecx = (c.ecx != 0) ? 0xFFFFFFFFu : 0u;  // 002C21DF sbb ecx, ecx
        c.ecx = c.ecx + 0x3u;  // 002C21E1 add ecx, 0x03
        return Jump(c, 0x002AC7E0);  // 002C21E4 jmp 0x002AC7E0
    }
    return Ret(c);  // 002C21E9 ret
}

// PM_SetWeaponFireTimers (002C21F0)
// after a shot: unless held back (the argument), the fire state (3), move flag 0x400 when prone, and the weapon's
// times: a bolt action (def type 1) with no rechamber running takes the def's +0x5e8 delay and, with ammo in the
// clip, starts the rechamber (ps +0x3c from the def's +0x618, legs animation 0x11, the HUD's rechamber bar at
// 0x0095f8f0 +0x34, event 0xa2, delay 10); any other weapon its delay +0x5d4 (with +0x6f4 the unaimed part of
// 1 / +0x868 instead, truncated) and time +0x5dc, and with +0x6d8 its bit in ps +0x400
void PM_SetWeaponFireTimers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax != 0) goto loc_002C2379;  // 002C21F2 jnz 0x002C2379
    c.ecx = R32(0x960020u);  // 002C21F8 mov ecx, [0x00960020]
    ua = R32(c.ecx + 0x94u); ub = 0x1u;
    Push(c, c.esi);  // 002C2205 push esi
    c.esi = R32(0x92EFF4u);  // 002C2206 mov esi, [0x0092EFF4]
    if (ua == ub) {  // 002C220C jnz 0x002C22D9
        c.eax = R32(c.esi);  // 002C2212 mov eax, [esi]
        c.edx = R32(c.eax + 0x3Cu);  // 002C2214 mov edx, [eax+0x3C]
        if (c.edx != 0) goto loc_002C235D;  // 002C2219 jnz 0x002C235D
        c.ecx = R32(c.ecx + 0x5E8u);  // 002C221F mov ecx, [ecx+0x5E8]
        W32(c.eax + 0x38u, c.ecx);  // 002C2225 mov [eax+0x38], ecx
        c.edx = R32(c.esi);  // 002C2228 mov edx, [esi]
        W32(c.edx + 0x34u, 0x0u);  // 002C222A mov dword ptr [edx+0x34], 0x00
        c.eax = R32(c.esi);  // 002C2231 mov eax, [esi]
        c.edx = R32(0x95F4D8u);  // 002C2233 mov edx, [0x0095F4D8]
        c.ecx = R32(c.eax + 0x80u);  // 002C2239 mov ecx, [eax+0x80]
        c.ecx = R32(c.edx + c.ecx * 4);  // 002C223F mov ecx, [edx+ecx*4]
        c.edx = R32(c.ecx + 0x5A0u);  // 002C2242 mov edx, [ecx+0x5A0]
        c.ecx = R32(c.eax + c.edx * 4 + 0x280u);  // 002C2248 mov ecx, [eax+edx*4+0x280]
        if (c.ecx == 0) goto loc_002C235D;  // 002C2251 jz 0x002C235D
        c.ecx = R32(0x960020u);  // 002C2257 mov ecx, [0x00960020]
        c.edx = R32(c.ecx + 0x618u);  // 002C225D mov edx, [ecx+0x618]
        c.ecx = 0x11u;  // 002C2263 mov ecx, 0x11
        W32(c.eax + 0x3Cu, c.edx);  // 002C2268 mov [eax+0x3C], edx
        CallAt(c, 0x002AC7E0, 0x002C2270);  // 002C226B call 0x002AC7E0
        c.eax = R32(0x960020u);  // 002C2270 mov eax, [0x00960020]
        c.ecx = R32(0x95F8F0u);  // 002C2275 mov ecx, [0x0095F8F0]
        c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x618u)));  // 002C227B cvtsi2ss xmm0, [eax+0x618]
        c.eax = R32(c.ecx + 0x34u);  // 002C2283 mov eax, [ecx+0x34]
        if (c.eax != 0) {  // 002C2288 jz 0x002C229B
            c.edx = R32(c.esi);  // 002C228A mov edx, [esi]
            c.xmm[1].f[0] = float(int32_t(R32(c.edx + 0x3Cu)));  // 002C228C cvtsi2ss xmm1, [edx+0x3C]
            W32(c.eax + 0x24u, c.xmm[1].u[0]);  // 002C2291 movss [eax+0x24], xmm1
            W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002C2296 movss [eax+0x28], xmm0
        }
        c.eax = R32(c.esi);  // 002C229B mov eax, [esi]
        c.ecx = R32(c.eax + 0xC4u);  // 002C229D mov ecx, [eax+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002C22A3 and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xC8u, 0xA2u);  // 002C22A6 mov dword ptr [eax+ecx*4+0xC8], 0xA2
        c.edx = R32(c.eax + 0xC4u);  // 002C22B1 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002C22B7 and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002C22BA mov dword ptr [eax+edx*4+0xD8], 0x00
        W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002C22C5 inc [eax+0xC4]
        c.eax = R32(c.esi);  // 002C22CB mov eax, [esi]
        W32(c.eax + 0x38u, 0xAu);  // 002C22CD mov dword ptr [eax+0x38], 0x0A
        goto loc_002C235D;  // 002C22D4 jmp 0x002C235D
    }
    c.eax = R32(c.ecx + 0x5D4u);  // 002C22D9 mov eax, [ecx+0x5D4]
    c.edx = R32(c.esi);  // 002C22DF mov edx, [esi]
    W32(c.edx + 0x38u, c.eax);  // 002C22E1 mov [edx+0x38], eax
    c.edx = R32(0x960020u);  // 002C22E4 mov edx, [0x00960020]
    c.ecx = R32(c.esi);  // 002C22EA mov ecx, [esi]
    c.eax = R32(c.edx + 0x5DCu);  // 002C22EC mov eax, [edx+0x5DC]
    W32(c.ecx + 0x34u, c.eax);  // 002C22F2 mov [ecx+0x34], eax
    c.ecx = R32(0x960020u);  // 002C22F5 mov ecx, [0x00960020]
    c.eax = R32(c.ecx + 0x6F4u);  // 002C22FB mov eax, [ecx+0x6F4]
    if (c.eax != 0) {  // 002C2303 jz 0x002C2333
        c.eax = R32(c.esi);  // 002C2305 mov eax, [esi]
        LoadSS(c, 0, R32(0x83EB20u));  // 002C2307 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1] = c.xmm[0];  // 002C230F movaps xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x868u);  // 002C2312 divss xmm0, [ecx+0x868]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x88u);  // 002C231A subss xmm1, [eax+0x88]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C2322 mulss xmm1, xmm0
        c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002C2326 cvttss2si ecx, xmm1
        W32(c.eax + 0x38u, c.ecx);  // 002C232A mov [eax+0x38], ecx
        c.ecx = R32(0x960020u);  // 002C232D mov ecx, [0x00960020]
    }
    c.eax = R32(c.ecx + 0x6D8u);  // 002C2333 mov eax, [ecx+0x6D8]
    if (c.eax == 0) goto loc_002C235D;  // 002C233B jz 0x002C235D
    c.eax = R32(c.esi);  // 002C233D mov eax, [esi]
    c.ecx = R32(c.eax + 0x80u);  // 002C233F mov ecx, [eax+0x80]
    c.edx = c.ecx;  // 002C2345 mov edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002C2347 sar edx, 0x05
    c.eax = c.eax + c.edx * 4 + 0x400u;  // 002C234A lea eax, [eax+edx*4+0x400]
    c.ecx = c.ecx & 0x1Fu;  // 002C2351 and ecx, 0x1F
    c.edx = 0x1u;  // 002C2354 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002C2359 shl edx, cl
    W32(c.eax, R32(c.eax) | c.edx);  // 002C235B or [eax], edx
loc_002C235D:
    c.eax = R32(c.esi);  // 002C235D mov eax, [esi]
    W32(c.eax + 0x84u, 0x3u);  // 002C235F mov dword ptr [eax+0x84], 0x03
    c.esi = R32(c.esi);  // 002C2369 mov esi, [esi]
    if ((uint32_t(R8(c.esi + 0x2Cu)) & 0x1u) != 0) {  // 002C236F jz 0x002C2378
        W32(c.esi + 0x2Cu, R32(c.esi + 0x2Cu) | 0x400u);  // 002C2371 or dword ptr [esi+0x2C], 0x400
    }
    c.esi = Pop(c);  // 002C2378 pop esi
loc_002C2379:
    return Ret(c);  // 002C2379 ret
}

// PM_ReloadAmmoAtTime (002C2690)
// the rounds of a reload put in: for a weapon that needs rechambering (def +0x6d8 and its bit in ps +0x400) the bit
// cleared with event 0xa8 and, while the reload's time runs, the delay set to the reload's time less the def's
// +0x5e4 (or less 1) when that is 1 or more instead; else (and when it is not) the clip refilled; nothing more in
// the reload start or end states without def +0x600
void PM_ReloadAmmoAtTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002C2690;
loc_002BC660:
    c.eax = R32(0x92EFF4u);  // 002BC660 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002BC665 mov ecx, [eax]
    Push(c, c.ebx);  // 002BC667 push ebx
    c.ebx = R32(c.ecx + 0x84u);  // 002BC668 mov ebx, [ecx+0x84]
    if (c.ebx != 0x7u) {  // 002BC671 jz 0x002BC678
        if (c.ebx != 0x8u) goto loc_002BC68C;  // 002BC676 jnz 0x002BC68C
    }
    c.edx = R32(0x960020u);  // 002BC678 mov edx, [0x00960020]
    c.eax = R32(c.edx + 0x710u);  // 002BC67E mov eax, [edx+0x710]
    if (c.eax == 0) goto loc_002BC717;  // 002BC686 jz 0x002BC717
loc_002BC68C:
    c.edx = R32(0x95F4D8u);  // 002BC68C mov edx, [0x0095F4D8]
    c.eax = R32(c.ecx + 0x80u);  // 002BC692 mov eax, [ecx+0x80]
    c.eax = R32(c.edx + c.eax * 4);  // 002BC698 mov eax, [edx+eax*4]
    Push(c, c.ebp);  // 002BC69B push ebp
    c.ebp = R32(c.eax + 0x598u);  // 002BC69C mov ebp, [eax+0x598]
    c.edx = R32(c.ecx + c.ebp * 4 + 0x110u);  // 002BC6A2 mov edx, [ecx+ebp*4+0x110]
    Push(c, c.esi);  // 002BC6A9 push esi
    c.esi = R32(c.eax + 0x5A0u);  // 002BC6AA mov esi, [eax+0x5A0]
    Push(c, c.edi);  // 002BC6B0 push edi
    c.edi = R32(c.esi * 4 + 0x935338u);  // 002BC6B1 mov edi, [esi*4+0x935338]
    c.eax = c.edi;  // 002BC6B8 mov eax, edi
    c.eax = c.eax - R32(c.ecx + c.esi * 4 + 0x280u);  // 002BC6BA sub eax, [ecx+esi*4+0x280]
    if (int32_t(c.eax) > int32_t(c.edx)) c.eax = c.edx;  // 002BC6C3 cmovnle eax, edx
    if (c.ebx == 0x7u) goto loc_002BC6E2;  // 002BC6C9 jz 0x002BC6E2
    if (c.ebx == 0x8u) goto loc_002BC6E2;  // 002BC6CE jz 0x002BC6E2
    c.edx = R32(0x960020u);  // 002BC6D0 mov edx, [0x00960020]
    c.edx = R32(c.edx + 0x70Cu);  // 002BC6D6 mov edx, [edx+0x70C]
    if (c.edx == 0) goto loc_002BC6F8;  // 002BC6DE jz 0x002BC6F8
    goto loc_002BC6EE;  // 002BC6E0 jmp 0x002BC6EE
loc_002BC6E2:
    c.edx = R32(0x960020u);  // 002BC6E2 mov edx, [0x00960020]
    c.edx = R32(c.edx + 0x710u);  // 002BC6E8 mov edx, [edx+0x710]
loc_002BC6EE:
    if (int32_t(c.edx) >= int32_t(c.edi)) goto loc_002BC6F8;  // 002BC6F0 jnl 0x002BC6F8
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002BC6F8;  // 002BC6F4 jle 0x002BC6F8
    c.eax = c.edx;  // 002BC6F6 mov eax, edx
loc_002BC6F8:
    if (c.eax != 0) {  // 002BC6FA jz 0x002BC714
        W32(c.ecx + c.ebp * 4 + 0x110u, R32(c.ecx + c.ebp * 4 + 0x110u) - c.eax);  // 002BC6FC sub [ecx+ebp*4+0x110], eax
        c.ecx = R32(0x92EFF4u);  // 002BC703 mov ecx, [0x0092EFF4]
        c.edx = R32(c.ecx);  // 002BC709 mov edx, [ecx]
        c.ecx = c.edx + c.esi * 4 + 0x280u;  // 002BC70B lea ecx, [edx+esi*4+0x280]
        W32(c.ecx, R32(c.ecx) + c.eax);  // 002BC712 add [ecx], eax
    }
    c.edi = Pop(c);  // 002BC714 pop edi
    c.esi = Pop(c);  // 002BC715 pop esi
    c.ebp = Pop(c);  // 002BC716 pop ebp
loc_002BC717:
    c.ebx = Pop(c);  // 002BC717 pop ebx
    return Ret(c);  // 002BC718 ret
loc_002C2690:
    c.eax = R32(0x960020u);  // 002C2690 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x6D8u);  // 002C2695 mov ecx, [eax+0x6D8]
    ua = c.ecx;
    Push(c, c.esi);  // 002C269D push esi
    if (ua == 0) goto loc_002C27CE;  // 002C269E jz 0x002C27CE
    c.esi = R32(0x92EFF4u);  // 002C26A4 mov esi, [0x0092EFF4]
    c.edx = R32(c.esi);  // 002C26AA mov edx, [esi]
    c.eax = R32(c.edx + 0x80u);  // 002C26AC mov eax, [edx+0x80]
    Push(c, c.edi);  // 002C26B2 push edi
    c.ecx = c.eax;  // 002C26B3 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002C26B5 and ecx, 0x1F
    c.edi = 0x1u;  // 002C26B8 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 002C26BD shl edi, cl
    c.ecx = c.eax;  // 002C26BF mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C26C1 sar ecx, 0x05
    ua = R32(c.edx + c.ecx * 4 + 0x400u); ub = c.edi;
    c.edi = Pop(c);  // 002C26CB pop edi
    if ((ua & ub) == 0) goto loc_002C27CE;  // 002C26CC jz 0x002C27CE
    c.ecx = c.eax;  // 002C26D2 mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002C26D4 sar ecx, 0x05
    c.edx = c.edx + c.ecx * 4 + 0x400u;  // 002C26D7 lea edx, [edx+ecx*4+0x400]
    c.ecx = c.eax;  // 002C26DE mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002C26E0 and ecx, 0x1F
    c.eax = 0x1u;  // 002C26E3 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002C26E8 shl eax, cl
    c.ecx = R32(c.edx);  // 002C26EA mov ecx, [edx]
    c.eax = ~c.eax;  // 002C26EC not eax
    c.ecx = c.ecx & c.eax;  // 002C26EE and ecx, eax
    W32(c.edx, c.ecx);  // 002C26F0 mov [edx], ecx
    c.eax = R32(c.esi);  // 002C26F2 mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002C26F4 mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002C26FA and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0xA8u);  // 002C26FD mov dword ptr [eax+ecx*4+0xC8], 0xA8
    c.edx = R32(c.eax + 0xC4u);  // 002C2708 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002C270E and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002C2711 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002C271C inc [eax+0xC4]
    c.esi = R32(c.esi);  // 002C2722 mov esi, [esi]
    c.eax = R32(c.esi + 0x84u);  // 002C2724 mov eax, [esi+0x84]
    ua = c.eax; ub = 0x7u;
    c.ecx = R32(0x960020u);  // 002C272D mov ecx, [0x00960020]
    if (ua != ub) {  // 002C2733 jz 0x002C273A
        if (c.eax != 0x8u) goto loc_002C2748;  // 002C2738 jnz 0x002C2748
    }
    c.edx = R32(c.ecx + 0x600u);  // 002C273A mov edx, [ecx+0x600]
    if (c.edx == 0) goto loc_002C27CC;  // 002C2742 jz 0x002C27CC
loc_002C2748:
    c.edx = R32(c.esi + 0x34u);  // 002C2748 mov edx, [esi+0x34]
    if (c.edx == 0) goto loc_002C27CE;  // 002C274D jz 0x002C27CE
    if (c.eax == 0x7u) goto loc_002C27A1;  // 002C2752 jz 0x002C27A1
    if (c.eax == 0x8u) goto loc_002C27A1;  // 002C2757 jz 0x002C27A1
    c.edx = R32(0x95F4D8u);  // 002C2759 mov edx, [0x0095F4D8]
    c.eax = R32(c.esi + 0x80u);  // 002C275F mov eax, [esi+0x80]
    c.eax = R32(c.edx + c.eax * 4);  // 002C2765 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x5A0u);  // 002C2768 mov edx, [eax+0x5A0]
    c.eax = R32(c.esi + c.edx * 4 + 0x280u);  // 002C276E mov eax, [esi+edx*4+0x280]
    if (c.eax != 0) goto loc_002C278B;  // 002C2777 jnz 0x002C278B
    c.eax = R32(c.ecx + 0x94u);  // 002C2779 mov eax, [ecx+0x94]
    if (c.eax != 0) goto loc_002C278B;  // 002C2781 jnz 0x002C278B
    c.eax = R32(c.ecx + 0x5F4u);  // 002C2783 mov eax, [ecx+0x5F4]
    goto loc_002C2791;  // 002C2789 jmp 0x002C2791
loc_002C278B:
    c.eax = R32(c.ecx + 0x5F0u);  // 002C278B mov eax, [ecx+0x5F0]
loc_002C2791:
    c.edx = R32(c.ecx + 0x5F8u);  // 002C2791 mov edx, [ecx+0x5F8]
    if (c.edx == 0) goto loc_002C27B3;  // 002C2799 jz 0x002C27B3
    if (int32_t(c.edx) >= int32_t(c.eax)) goto loc_002C27B3;  // 002C279D jnl 0x002C27B3
    goto loc_002C27B1;  // 002C279F jmp 0x002C27B1
loc_002C27A1:
    c.eax = R32(c.ecx + 0x600u);  // 002C27A1 mov eax, [ecx+0x600]
    c.edx = R32(c.ecx + 0x5FCu);  // 002C27A7 mov edx, [ecx+0x5FC]
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002C27B3;  // 002C27AF jl 0x002C27B3
loc_002C27B1:
    c.eax = c.edx;  // 002C27B1 mov eax, edx
loc_002C27B3:
    c.ecx = R32(c.ecx + 0x5E4u);  // 002C27B3 mov ecx, [ecx+0x5E4]
    if (int32_t(c.ecx) >= int32_t(c.eax)) {  // 002C27BB jl 0x002C27C2
        c.ecx = 0x1u;  // 002C27BD mov ecx, 0x01
    }
    c.eax = c.eax - c.ecx;  // 002C27C2 sub eax, ecx
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_002C27CE;  // 002C27C7 jl 0x002C27CE
    W32(c.esi + 0x38u, c.eax);  // 002C27C9 mov [esi+0x38], eax
loc_002C27CC:
    c.esi = Pop(c);  // 002C27CC pop esi
    return Ret(c);  // 002C27CD ret
loc_002C27CE:
    c.esi = Pop(c);  // 002C27CE pop esi
    goto loc_002BC660;  // 002C27CF jmp 0x002BC660
}

// PM_Accelerate (002C2E80)
// the velocity (ps +0x10) pushed toward wishdir: what is missing of wishspeed (by the velocity along wishdir), at most
// accel * frametime (pml +0x24) * wishspeed (at least 0x0083eb90), on the ground divided by ps +0x478
void PM_Accelerate(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(0x92EFF4u);  // 002C2E80 mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002C2E86 mov eax, [edx]
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 002C2E88 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x8u));  // 002C2E8D mulss xmm2, [ecx+0x08]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C2E92 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 002C2E97 mulss xmm0, [ecx+0x04]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C2E9C addss xmm2, xmm0
    LoadSS(c, 0, R32(c.ecx));  // 002C2EA0 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002C2EA4 mulss xmm0, [eax+0x10]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C2EA9 addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002C2EAD movss xmm0, dword ptr [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 002C2EB3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002C2EB6 subss xmm1, xmm2
    c.xmm[2] = X86Xmm{};  // 002C2EBA xorps xmm2, xmm2
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) {  // 002C2EC0 jnb 0x002C2F53
        LoadSS(c, 2, R32(0x83EB90u));  // 002C2EC6 movss xmm2, dword ptr [0x0083EB90]
        if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) {  // 002C2ED1 jnbe 0x002C2ED6
            c.xmm[2] = c.xmm[0];  // 002C2ED3 movaps xmm2, xmm0
        }
        LoadSS(c, 0, R32(0x95FFA4u));  // 002C2ED6 movss xmm0, dword ptr [0x0095FFA4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C2EDE mulss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002C2EE2 mulss xmm0, [esp+0x08]
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C2EEB jbe 0x002C2EF0
            c.xmm[0] = c.xmm[1];  // 002C2EED movaps xmm0, xmm1
        }
        Push(c, c.esi);  // 002C2EF0 push esi
        c.esi = R32(c.eax + 0x60u);  // 002C2EF1 mov esi, [eax+0x60]
        ua = c.esi;
        c.esi = Pop(c);  // 002C2EF6 pop esi
        if (ua != 0) {  // 002C2EF7 jz 0x002C2F10
            LoadSS(c, 2, R32(0x83EB20u));  // 002C2EF9 movss xmm2, dword ptr [0x0083EB20]
            c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.eax + 0x478u);  // 002C2F01 divss xmm2, [eax+0x478]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C2F09 mulss xmm2, xmm0
            c.xmm[0] = c.xmm[2];  // 002C2F0D movaps xmm0, xmm2
        }
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002C2F13 jbe 0x002C2F18
            c.xmm[0] = c.xmm[1];  // 002C2F15 movaps xmm0, xmm1
        }
        LoadSS(c, 1, R32(c.ecx));  // 002C2F18 movss xmm1, dword ptr [ecx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C2F1C mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 002C2F20 addss xmm1, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002C2F25 movss [eax+0x10], xmm1
        c.eax = R32(c.edx);  // 002C2F2A mov eax, [edx]
        c.xmm[1] = c.xmm[0];  // 002C2F2C movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002C2F2F mulss xmm1, [ecx+0x04]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002C2F34 addss xmm1, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002C2F39 movss [eax+0x14], xmm1
        c.eax = R32(c.edx);  // 002C2F3E mov eax, [edx]
        LoadSS(c, 1, R32(c.ecx + 0x8u));  // 002C2F40 movss xmm1, dword ptr [ecx+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C2F45 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002C2F49 addss xmm1, [eax+0x18]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002C2F4E movss [eax+0x18], xmm1
    }
    return Ret(c);  // 002C2F53 ret
}

// the flying move (0x002c8110, beside PM_NoclipMove): the view height from 0x009341c4; the jump and crouch
// buttons (pm +0x9 0x10 up, 0x20 down) add +-127 (as bytes) to the up move; still in the plane the velocity is the up
// move alone, slowed as from a speed of 0x0083ed88; else friction as for noclip; the wish velocity from the right
// (0x0095ff8c) and its turn to forward in the plane, the up move by 0x0083eba8; accelerated by 0x0083eef8 (on the
// ground divided by ps +0x478); the origin moved by the velocity over the frame
void PM_FlyMove(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.ecx = R32(0x9341C4u);  // 002C8110 mov ecx, [0x009341C4]
    c.esp = c.esp - 0x20u;  // 002C8116 sub esp, 0x20
    Push(c, c.esi);  // 002C8119 push esi
    c.esi = R32(0x92EFF4u);  // 002C811A mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002C8120 mov eax, [esi]
    W32(c.eax + 0xA8u, c.ecx);  // 002C8122 mov [eax+0xA8], ecx
    c.eax = R32(0x9341C4u);  // 002C8128 mov eax, [0x009341C4]
    c.edx = R32(c.esi);  // 002C812D mov edx, [esi]
    W32(c.edx + 0x428u, c.eax);  // 002C812F mov [edx+0x428], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x9u)));  // 002C8135 mov al, byte ptr [esi+0x09]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 002C8138 mov cl, al
    SetLow8(c.eax, (c.eax & 0xFF) & 0x10u);  // 002C813A and al, 0x10
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x20u);  // 002C813C and cl, 0x20
    SetLow8(c.eax, (c.eax & 0xFF) - (c.ecx & 0xFF));  // 002C813F sub al, cl
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x18u)));  // 002C8141 mov cl, byte ptr [esi+0x18]
    SetLow8(c.edx, 0x7Fu);  // 002C8144 mov dl, 0x7F
    SetLow16(c.eax, uint32_t(int32_t(int8_t(c.eax)) * int32_t(int8_t(c.edx & 0xFF))));  // 002C8146 imul dl
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x1Au)));  // 002C8148 mov dl, byte ptr [esi+0x1A]
    SetLow8(c.edx, (c.edx & 0xFF) + (c.eax & 0xFF));  // 002C814B add dl, al
    ua = (c.ecx & 0xFF);
    W8(c.esi + 0x1Au, uint8_t((c.edx & 0xFF)));  // 002C814F mov byte ptr [esi+0x1A], dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 002C8152 mov al, dl
    if (ua != 0) goto loc_002C819E;  // 002C8154 jnz 0x002C819E
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x19u)));  // 002C8156 mov cl, byte ptr [esi+0x19]
    if ((c.ecx & 0xFF) != 0) goto loc_002C819E;  // 002C815B jnz 0x002C819E
    c.xmm[6] = X86Xmm{};  // 002C815D xorps xmm6, xmm6
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002C8160 movsx eax, al
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002C8163 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[6].f[0]));  // 002C816A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C81FA;  // 002C816E jnp 0x002C81FA
    c.ecx = R32(c.esi);  // 002C8174 mov ecx, [esi]
    LoadSS(c, 2, R32(0x83ED88u));  // 002C8176 movss xmm2, dword ptr [0x0083ED88]
    W32(c.ecx + 0x14u, c.xmm[6].u[0]);  // 002C817E movss [ecx+0x14], xmm6
    c.edx = R32(c.esi);  // 002C8183 mov edx, [esi]
    W32(c.edx + 0x10u, c.xmm[6].u[0]);  // 002C8185 movss [edx+0x10], xmm6
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x1Au)))));  // 002C818A movsx eax, byte ptr [esi+0x1A]
    c.ecx = R32(c.esi);  // 002C818E mov ecx, [esi]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002C8190 cvtsi2ss xmm0, eax
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 002C8194 movss [ecx+0x18], xmm0
    goto loc_002C8224;  // 002C8199 jmp 0x002C8224
loc_002C819E:
    c.eax = R32(c.esi);  // 002C819E mov eax, [esi]
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002C81A0 movss xmm2, dword ptr [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002C81A5 movss xmm1, dword ptr [eax+0x14]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002C81AA movss xmm0, dword ptr [eax+0x18]
    c.xmm[3] = c.xmm[2];  // 002C81AF movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002C81B2 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002C81B6 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002C81B9 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002C81BD movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002C81C0 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C81C4 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002C81C8 addss xmm3, xmm1
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 002C81CC movss [esp+0x04], xmm3
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C81D2 fld [esp+0x04]
    CallAt(c, 0x0033ACF4, 0x002C81DB);  // 002C81D6 call 0x0033ACF4
    FstpF(c, c.esp + 0x4u);  // 002C81DB fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C81DF fld [esp+0x04]
    c.xmm[6] = X86Xmm{};  // 002C81E3 xorps xmm6, xmm6
    FstpF(c, c.esp + 0x4u);  // 002C81E6 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C81EA fld [esp+0x04]
    x87_push(c, double(F(0x83EB20u)));  // 002C81EE fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C81F4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C81F6 fstp st0
    if (!(da > db)) goto loc_002C8211;  // 002C81F8 jbe 0x002C8211
loc_002C81FA:
    c.edx = R32(c.esi);  // 002C81FA mov edx, [esi]
    W32(c.edx + 0x10u, c.xmm[6].u[0]);  // 002C81FC movss [edx+0x10], xmm6
    c.eax = R32(c.esi);  // 002C8201 mov eax, [esi]
    W32(c.eax + 0x14u, c.xmm[6].u[0]);  // 002C8203 movss [eax+0x14], xmm6
    c.ecx = R32(c.esi);  // 002C8208 mov ecx, [esi]
    W32(c.ecx + 0x18u, c.xmm[6].u[0]);  // 002C820A movss [ecx+0x18], xmm6
    goto loc_002C8282;  // 002C820F jmp 0x002C8282
loc_002C8211:
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 002C8211 movss xmm2, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(0x83EB90u));  // 002C8217 movss xmm1, dword ptr [0x0083EB90]
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) goto loc_002C8227;  // 002C8222 jnbe 0x002C8227
loc_002C8224:
    c.xmm[1] = c.xmm[2];  // 002C8224 movaps xmm1, xmm2
loc_002C8227:
    LoadSS(c, 0, R32(0x95FFA4u));  // 002C8227 movss xmm0, dword ptr [0x0095FFA4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C822F mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF90u));  // 002C8233 mulss xmm0, [0x0083EF90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002C823B addss xmm0, xmm6
    c.xmm[1] = c.xmm[2];  // 002C823F movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002C8242 subss xmm1, xmm0
    if (c.xmm[6].f[0] > c.xmm[1].f[0]) {  // 002C8249 jbe 0x002C824E
        c.xmm[1] = c.xmm[6];  // 002C824B movaps xmm1, xmm6
    }
    c.eax = R32(c.esi);  // 002C824E mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002C8250 movss xmm0, dword ptr [eax+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002C8255 divss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8259 mulss xmm0, xmm1
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002C825D movss [eax+0x10], xmm0
    c.eax = R32(c.esi);  // 002C8262 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C8264 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8269 mulss xmm0, xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002C826D movss [eax+0x14], xmm0
    c.eax = R32(c.esi);  // 002C8272 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002C8274 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8279 mulss xmm0, xmm1
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002C827D movss [eax+0x18], xmm0
loc_002C8282:
    c.eax = c.esi + 0x4u;  // 002C8282 lea eax, [esi+0x04]
    CallAt(c, 0x002B62F0, 0x002C828A);  // 002C8285 call 0x002B62F0
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x19u)))));  // 002C828A movsx eax, byte ptr [esi+0x19]
    LoadSS(c, 3, R32(0x95FF8Cu));  // 002C828E movss xmm3, dword ptr [0x0095FF8C]
    LoadSS(c, 4, R32(0x95FF90u));  // 002C8296 movss xmm4, dword ptr [0x0095FF90]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x18u)))));  // 002C829E movsx edx, byte ptr [esi+0x18]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x1Au)))));  // 002C82A2 movsx ecx, byte ptr [esi+0x1A]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002C82A6 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002C82AC cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002C82B0 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x95FF94u));  // 002C82B6 movss xmm0, dword ptr [0x0095FF94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002C82BE mulss xmm0, xmm6
    c.xmm[2] = c.xmm[0];  // 002C82C2 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002C82C5 subss xmm2, xmm4
    c.xmm[1] = c.xmm[3];  // 002C82C9 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002C82CC subss xmm1, xmm0
    c.xmm[7] = c.xmm[3];  // 002C82D0 movaps xmm7, xmm3
    c.xmm[0] = c.xmm[4];  // 002C82D3 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002C82D6 mulss xmm0, xmm6
    c.xmm[5].f[0] = float(int32_t(c.edx));  // 002C82DA cvtsi2ss xmm5, edx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002C82DE mulss xmm2, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002C82E2 mulss xmm7, xmm6
    LoadSS(c, 6, R32(c.esp + 0x4u));  // 002C82E6 movss xmm6, dword ptr [esp+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002C82EC subss xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002C82F0 mulss xmm0, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002C82F4 mulss xmm3, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002C82F8 addss xmm3, xmm2
    LoadSS(c, 2, R32(0x95FF94u));  // 002C82FC movss xmm2, dword ptr [0x0095FF94]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002C8304 mulss xmm2, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C8308 addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002C830C mulss xmm1, xmm5
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 002C8310 cvtsi2ss xmm2, ecx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002C8314 mulss xmm2, [0x0083EBA8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C831C addss xmm2, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 002C8320 mulss xmm4, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002C8324 addss xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 002C8328 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C832B mulss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002C832F movss [esp+0x10], xmm1
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002C8335 movss [esp+0x1C], xmm1
    c.xmm[1] = c.xmm[3];  // 002C833B movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002C833E mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8342 addss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 002C8346 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C8349 mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C834D addss xmm0, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002C8351 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C8357 fld [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 002C835B movss [esp+0x0C], xmm3
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002C8361 movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002C8367 movss [esp+0x18], xmm3
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002C836D movss [esp+0x20], xmm2
    CallAt(c, 0x0033ACF4, 0x002C8378);  // 002C8373 call 0x0033ACF4
    FstpF(c, c.esp + 0x4u);  // 002C8378 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C837C fld [esp+0x04]
    LoadSS(c, 6, R32(0x83EB20u));  // 002C8380 movss xmm6, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0x4u);  // 002C8388 fstp [esp+0x04]
    x87_push(c, double(F(0x83EAFCu)));  // 002C838C fld [0x0083EAFC]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 002C8392 movss xmm1, dword ptr [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002C8398 fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C839C fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C839E fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002C83A0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C83A4 jnp 0x002C83C7
        c.xmm[0] = c.xmm[6];  // 002C83A6 movaps xmm0, xmm6
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002C83A9 divss xmm0, xmm1
        c.xmm[4] = c.xmm[0];  // 002C83AD movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0xCu));  // 002C83B0 mulss xmm4, [esp+0x0C]
        c.xmm[5] = c.xmm[0];  // 002C83B6 movaps xmm5, xmm0
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x10u));  // 002C83B9 mulss xmm5, [esp+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 002C83BF mulss xmm0, [esp+0x14]
        goto loc_002C83D9;  // 002C83C5 jmp 0x002C83D9
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002C83C7 movss xmm0, dword ptr [esp+0x20]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002C83CD movss xmm5, dword ptr [esp+0x1C]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002C83D3 movss xmm4, dword ptr [esp+0x18]
loc_002C83D9:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x8u));  // 002C83D9 mulss xmm1, [esp+0x08]
    c.eax = R32(c.esi);  // 002C83DF mov eax, [esi]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002C83E1 movss xmm2, dword ptr [eax+0x14]
    c.xmm[3] = c.xmm[1];  // 002C83E6 movaps xmm3, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002C83E9 movss xmm1, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002C83EE mulss xmm2, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C83F2 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C83F6 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002C83FA movss xmm2, dword ptr [eax+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002C83FF mulss xmm2, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C8403 addss xmm1, xmm2
    c.xmm[2] = c.xmm[3];  // 002C8407 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002C840A subss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 002C840E xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) {  // 002C8414 jnb 0x002C8490
        LoadSS(c, 1, R32(0x83EB90u));  // 002C8416 movss xmm1, dword ptr [0x0083EB90]
        if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) {  // 002C8421 jnbe 0x002C8426
            c.xmm[1] = c.xmm[3];  // 002C8423 movaps xmm1, xmm3
        }
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FFA4u));  // 002C8426 mulss xmm1, [0x0095FFA4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EEF8u));  // 002C842E mulss xmm1, [0x0083EEF8]
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002C8439 jbe 0x002C843E
            c.xmm[1] = c.xmm[2];  // 002C843B movaps xmm1, xmm2
        }
        c.ecx = R32(c.eax + 0x60u);  // 002C843E mov ecx, [eax+0x60]
        if (c.ecx != 0) {  // 002C8443 jz 0x002C8454
            c.xmm[6].f[0] = c.xmm[6].f[0] / F(c.eax + 0x478u);  // 002C8445 divss xmm6, [eax+0x478]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 002C844D mulss xmm6, xmm1
            c.xmm[1] = c.xmm[6];  // 002C8451 movaps xmm1, xmm6
        }
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002C8457 jbe 0x002C845C
            c.xmm[1] = c.xmm[2];  // 002C8459 movaps xmm1, xmm2
        }
        c.xmm[2] = c.xmm[1];  // 002C845C movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002C845F mulss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002C8463 addss xmm2, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002C8468 movss [eax+0x10], xmm2
        c.eax = R32(c.esi);  // 002C846D mov eax, [esi]
        c.xmm[2] = c.xmm[1];  // 002C846F movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002C8472 mulss xmm2, xmm5
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 002C8476 addss xmm2, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002C847B movss [eax+0x14], xmm2
        c.eax = R32(c.esi);  // 002C8480 mov eax, [esi]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C8482 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002C8486 addss xmm1, [eax+0x18]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002C848B movss [eax+0x18], xmm1
    }
    c.eax = R32(c.esi);  // 002C8490 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002C8492 movss xmm0, dword ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C8497 mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 002C849F addss xmm0, [eax]
    W32(c.eax, c.xmm[0].u[0]);  // 002C84A3 movss [eax], xmm0
    c.eax = R32(c.esi);  // 002C84A7 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C84A9 movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C84AE mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 002C84B6 addss xmm0, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002C84BB movss [eax+0x04], xmm0
    c.esi = R32(c.esi);  // 002C84C0 mov esi, [esi]
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002C84C2 movss xmm0, dword ptr [esi+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C84C7 mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002C84CF addss xmm0, [esi+0x08]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002C84D4 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002C84D9 pop esi
    c.esp = c.esp + 0x20u;  // 002C84DA add esp, 0x20
    return Ret(c);  // 002C84DD ret
}

// PM_NoclipMove (002C84E0)
// the free fly (Q3 PM_NoclipMove): the view height and its target from 0x009341c4; friction (stopping below
// 0x0083eb20, control at least 0x0083eb90, by 0x0083ef90); the wish velocity from the command's three moves along
// pml's forward and right (unflattened), its speed by PM_CmdScale (0x002b62f0); accelerated (by 0x0083eef8, on the
// ground divided by ps +0x478); the origin moved by the velocity over the frame
void PM_NoclipMove(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 002C84E0 sub esp, 0x20
    c.ecx = R32(0x9341C4u);  // 002C84E3 mov ecx, [0x009341C4]
    Push(c, c.esi);  // 002C84E9 push esi
    c.esi = R32(0x92EFF4u);  // 002C84EA mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002C84F0 mov eax, [esi]
    W32(c.eax + 0xA8u, c.ecx);  // 002C84F2 mov [eax+0xA8], ecx
    c.edx = R32(c.esi);  // 002C84F8 mov edx, [esi]
    c.eax = R32(0x9341C4u);  // 002C84FA mov eax, [0x009341C4]
    W32(c.edx + 0x428u, c.eax);  // 002C84FF mov [edx+0x428], eax
    Push(c, c.edi);  // 002C8505 push edi
    c.edi = R32(c.esi);  // 002C8506 mov edi, [esi]
    LoadSS(c, 2, R32(c.edi + 0x10u));  // 002C8508 movss xmm2, dword ptr [edi+0x10]
    LoadSS(c, 1, R32(c.edi + 0x14u));  // 002C850D movss xmm1, dword ptr [edi+0x14]
    LoadSS(c, 0, R32(c.edi + 0x18u));  // 002C8512 movss xmm0, dword ptr [edi+0x18]
    c.xmm[3] = c.xmm[2];  // 002C8517 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002C851A mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002C851E movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002C8521 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002C8525 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002C8528 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C852C mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002C8530 addss xmm3, xmm1
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 002C8534 movss [esp+0x08], xmm3
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C853A fld [esp+0x08]
    CallAt(c, 0x0033ACF4, 0x002C8543);  // 002C853E call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002C8543 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C8547 fld [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 002C854B fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C854F fld [esp+0x08]
    x87_push(c, double(F(0x83EB20u)));  // 002C8553 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C8559 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C855B fstp st0
    if (da > db) {  // 002C855D jbe 0x002C8577
        c.xmm[0] = X86Xmm{};  // 002C855F xorps xmm0, xmm0
        W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C8562 movss [edi+0x10], xmm0
        c.ecx = R32(c.esi);  // 002C8567 mov ecx, [esi]
        W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002C8569 movss [ecx+0x14], xmm0
        c.edx = R32(c.esi);  // 002C856E mov edx, [esi]
        W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002C8570 movss [edx+0x18], xmm0
        goto loc_002C85E9;  // 002C8575 jmp 0x002C85E9
    }
    LoadSS(c, 3, R32(c.esp + 0x8u));  // 002C8577 movss xmm3, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(0x83EB90u));  // 002C857D movss xmm1, dword ptr [0x0083EB90]
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) {  // 002C8588 jnbe 0x002C858D
        c.xmm[1] = c.xmm[3];  // 002C858A movaps xmm1, xmm3
    }
    LoadSS(c, 0, R32(0x95FFA4u));  // 002C858D movss xmm0, dword ptr [0x0095FFA4]
    c.xmm[2] = X86Xmm{};  // 002C8595 xorps xmm2, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8598 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF90u));  // 002C859C mulss xmm0, [0x0083EF90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C85A4 addss xmm0, xmm2
    c.xmm[1] = c.xmm[3];  // 002C85A8 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002C85AB subss xmm1, xmm0
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 002C85B2 jbe 0x002C85B7
        c.xmm[1] = c.xmm[2];  // 002C85B4 movaps xmm1, xmm2
    }
    LoadSS(c, 0, R32(c.edi + 0x10u));  // 002C85B7 movss xmm0, dword ptr [edi+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[3].f[0];  // 002C85BC divss xmm1, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C85C0 mulss xmm0, xmm1
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C85C4 movss [edi+0x10], xmm0
    c.eax = R32(c.esi);  // 002C85C9 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C85CB movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C85D0 mulss xmm0, xmm1
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002C85D4 movss [eax+0x14], xmm0
    c.eax = R32(c.esi);  // 002C85D9 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002C85DB movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C85E0 mulss xmm0, xmm1
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002C85E4 movss [eax+0x18], xmm0
loc_002C85E9:
    c.eax = c.esi + 0x4u;  // 002C85E9 lea eax, [esi+0x04]
    CallAt(c, 0x002B62F0, 0x002C85F1);  // 002C85EC call 0x002B62F0
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x18u)))));  // 002C85F1 movsx eax, byte ptr [esi+0x18]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x19u)))));  // 002C85F5 movsx ecx, byte ptr [esi+0x19]
    LoadSS(c, 1, R32(0x95FF8Cu));  // 002C85F9 movss xmm1, dword ptr [0x0095FF8C]
    LoadSS(c, 2, R32(0x95FF90u));  // 002C8601 movss xmm2, dword ptr [0x0095FF90]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + 0x1Au)))));  // 002C8609 movsx edx, byte ptr [esi+0x1A]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002C860D movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x95FF80u));  // 002C8613 movss xmm0, dword ptr [0x0095FF80]
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 002C861B cvtsi2ss xmm3, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C861F mulss xmm0, xmm3
    c.xmm[4].f[0] = float(int32_t(c.ecx));  // 002C8623 cvtsi2ss xmm4, ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002C8627 mulss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C862B addss xmm1, xmm0
    LoadSS(c, 0, R32(0x95FF84u));  // 002C862F movss xmm0, dword ptr [0x0095FF84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002C8637 mulss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002C863B mulss xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C863F addss xmm2, xmm0
    LoadSS(c, 0, R32(0x95FF94u));  // 002C8643 movss xmm0, dword ptr [0x0095FF94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002C864B mulss xmm0, xmm4
    LoadSS(c, 4, R32(0x95FF88u));  // 002C864F movss xmm4, dword ptr [0x0095FF88]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002C8657 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002C865B addss xmm0, xmm4
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002C865F cvtsi2ss xmm3, edx
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002C8663 addss xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 002C8667 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C866A mulss xmm0, xmm2
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002C866E movss [esp+0x14], xmm2
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002C8674 movss [esp+0x20], xmm2
    c.xmm[2] = c.xmm[1];  // 002C867A movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002C867D mulss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002C8681 movss [esp+0x10], xmm1
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002C8687 movss [esp+0x1C], xmm1
    c.xmm[1] = c.xmm[3];  // 002C868D movaps xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C8690 addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002C8694 mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C8698 addss xmm0, xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002C869C movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C86A2 fld [esp+0x08]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002C86A6 movss [esp+0x18], xmm3
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 002C86AC movss [esp+0x24], xmm3
    CallAt(c, 0x0033ACF4, 0x002C86B7);  // 002C86B2 call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002C86B7 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C86BB fld [esp+0x08]
    LoadSS(c, 6, R32(0x83EB20u));  // 002C86BF movss xmm6, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0x8u);  // 002C86C7 fstp [esp+0x08]
    x87_push(c, double(F(0x83EAFCu)));  // 002C86CB fld [0x0083EAFC]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002C86D1 movss xmm1, dword ptr [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002C86D7 fld [esp+0x08]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002C86DB fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002C86DD fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002C86DF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C86E3 jnp 0x002C8706
        c.xmm[0] = c.xmm[6];  // 002C86E5 movaps xmm0, xmm6
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002C86E8 divss xmm0, xmm1
        c.xmm[4] = c.xmm[0];  // 002C86EC movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x10u));  // 002C86EF mulss xmm4, [esp+0x10]
        c.xmm[5] = c.xmm[0];  // 002C86F5 movaps xmm5, xmm0
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x14u));  // 002C86F8 mulss xmm5, [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002C86FE mulss xmm0, [esp+0x18]
        goto loc_002C8718;  // 002C8704 jmp 0x002C8718
    }
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 002C8706 movss xmm4, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002C870C movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 002C8712 movss xmm5, dword ptr [esp+0x20]
loc_002C8718:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 002C8718 mulss xmm1, [esp+0x0C]
    c.eax = R32(c.esi);  // 002C871E mov eax, [esi]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002C8720 movss xmm2, dword ptr [eax+0x14]
    c.xmm[3] = c.xmm[1];  // 002C8725 movaps xmm3, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002C8728 movss xmm1, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002C872D mulss xmm2, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C8731 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C8735 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002C8739 movss xmm2, dword ptr [eax+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002C873E mulss xmm2, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C8742 addss xmm1, xmm2
    c.xmm[2] = c.xmm[3];  // 002C8746 movaps xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002C8749 subss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 002C874D xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) {  // 002C8753 jnb 0x002C87D3
        LoadSS(c, 1, R32(0x83EB90u));  // 002C8755 movss xmm1, dword ptr [0x0083EB90]
        if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 002C8760 jbe 0x002C8765
            c.xmm[3] = c.xmm[1];  // 002C8762 movaps xmm3, xmm1
        }
        LoadSS(c, 1, R32(0x95FFA4u));  // 002C8765 movss xmm1, dword ptr [0x0095FFA4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002C876D mulss xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EEF8u));  // 002C8771 mulss xmm1, [0x0083EEF8]
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002C877C jbe 0x002C8781
            c.xmm[1] = c.xmm[2];  // 002C877E movaps xmm1, xmm2
        }
        c.ecx = R32(c.eax + 0x60u);  // 002C8781 mov ecx, [eax+0x60]
        if (c.ecx != 0) {  // 002C8786 jz 0x002C8797
            c.xmm[6].f[0] = c.xmm[6].f[0] / F(c.eax + 0x478u);  // 002C8788 divss xmm6, [eax+0x478]
            c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 002C8790 mulss xmm6, xmm1
            c.xmm[1] = c.xmm[6];  // 002C8794 movaps xmm1, xmm6
        }
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002C879A jbe 0x002C879F
            c.xmm[1] = c.xmm[2];  // 002C879C movaps xmm1, xmm2
        }
        c.xmm[2] = c.xmm[1];  // 002C879F movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002C87A2 mulss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002C87A6 addss xmm2, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002C87AB movss [eax+0x10], xmm2
        c.eax = R32(c.esi);  // 002C87B0 mov eax, [esi]
        c.xmm[2] = c.xmm[1];  // 002C87B2 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002C87B5 mulss xmm2, xmm5
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 002C87B9 addss xmm2, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002C87BE movss [eax+0x14], xmm2
        c.eax = R32(c.esi);  // 002C87C3 mov eax, [esi]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C87C5 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002C87C9 addss xmm1, [eax+0x18]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002C87CE movss [eax+0x18], xmm1
    }
    c.eax = R32(c.esi);  // 002C87D3 mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002C87D5 movss xmm0, dword ptr [eax+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C87DA mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax));  // 002C87E2 addss xmm0, [eax]
    W32(c.eax, c.xmm[0].u[0]);  // 002C87E6 movss [eax], xmm0
    c.eax = R32(c.esi);  // 002C87EA mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002C87EC movss xmm0, dword ptr [eax+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C87F1 mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x4u));  // 002C87F9 addss xmm0, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002C87FE movss [eax+0x04], xmm0
    c.esi = R32(c.esi);  // 002C8803 mov esi, [esi]
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002C8805 movss xmm0, dword ptr [esi+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002C880A mulss xmm0, [0x0095FFA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 002C8812 addss xmm0, [esi+0x08]
    c.edi = Pop(c);  // 002C8817 pop edi
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002C8818 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002C881D pop esi
    c.esp = c.esp + 0x20u;  // 002C881E add esp, 0x20
    return Ret(c);  // 002C8821 ret
}

// PM_StartReload (002EC2E0)
// a reload begun: state 0xb (reload) or, with an empty clip and a def of type 0, 0xc (reload from empty, ps +0x8c
// set); the third person reload animation (0xe or 0xf) started on the player's weapon model in place of the last one
// (ps +0x90), the reload's time from the def (+0x5f0, or +0x5f4 from empty) and weapon state 0xe
void PM_StartReload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002EC2E0;
loc_002EABD0:
    ua = c.ecx; ub = 0xBu;
    c.eax = R32(0x92EFF4u);  // 002EABD3 mov eax, [0x0092EFF4]
    Push(c, c.edi);  // 002EABD8 push edi
    c.edi = 0xEu;  // 002EABD9 mov edi, 0x0E
    if (ua == ub) {  // 002EABDE jnz 0x002EABEB
        c.ecx = R32(c.eax);  // 002EABE0 mov ecx, [eax]
        W8(c.ecx + 0x8Cu, uint8_t(0x0u));  // 002EABE2 mov byte ptr [ecx+0x8C], 0x00
        goto loc_002EABFE;  // 002EABE9 jmp 0x002EABFE
    }
    if (c.ecx != 0xCu) goto loc_002EABFE;  // 002EABEE jnz 0x002EABFE
    c.edx = R32(c.eax);  // 002EABF0 mov edx, [eax]
    W8(c.edx + 0x8Cu, uint8_t(0x1u));  // 002EABF2 mov byte ptr [edx+0x8C], 0x01
    c.edi = 0xFu;  // 002EABF9 mov edi, 0x0F
loc_002EABFE:
    c.eax = R32(c.eax);  // 002EABFE mov eax, [eax]
    c.eax = R32(c.eax + 0x90u);  // 002EAC00 mov eax, [eax+0x90]
    if (c.eax != 0) {  // 002EAC08 jz 0x002EAC18
        Push(c, c.esi);  // 002EAC0A push esi
        c.esi = R32(0x95F5B4u);  // 002EAC0B mov esi, [0x0095F5B4]
        Push(c, c.eax);  // 002EAC11 push eax
        CallAt(c, 0x0029B620, 0x002EAC17);  // 002EAC12 call 0x0029B620
        c.esi = Pop(c);  // 002EAC17 pop esi
    }
    c.ecx = R32(0x95F534u);  // 002EAC18 mov ecx, [0x0095F534]
    c.eax = R32(c.ecx + 0x4u);  // 002EAC1E mov eax, [ecx+0x04]
    c.edx = uint32_t(R8(c.eax + 0x3u));  // 002EAC21 movzx edx, byte ptr [eax+0x03]
    c.ecx = R32(0x95F4D8u);  // 002EAC25 mov ecx, [0x0095F4D8]
    c.ecx = R32(c.ecx + c.edx * 4);  // 002EAC2B mov ecx, [ecx+edx*4]
    c.edx = R32(c.ecx + 0x8u);  // 002EAC2E mov edx, [ecx+0x08]
    Push(c, 0x1u);  // 002EAC31 push 0x01
    Push(c, c.edi);  // 002EAC33 push edi
    Push(c, c.edx);  // 002EAC34 push edx
    CallAt(c, 0x002A63D0, 0x002EAC3A);  // 002EAC35 call 0x002A63D0
    c.ecx = R32(0x92EFF4u);  // 002EAC3A mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002EAC40 mov edx, [ecx]
    W32(c.edx + 0x90u, c.eax);  // 002EAC42 mov [edx+0x90], eax
    c.eax = R32(c.ecx);  // 002EAC48 mov eax, [ecx]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x8Cu)));  // 002EAC4A mov dl, byte ptr [eax+0x8C]
    c.esp = c.esp + 0xCu;  // 002EAC50 add esp, 0x0C
    ua = (c.edx & 0xFF);
    c.edx = R32(0x960020u);  // 002EAC55 mov edx, [0x00960020]
    c.edi = Pop(c);  // 002EAC5B pop edi
    if (ua != 0) {  // 002EAC5C jz 0x002EAC74
        c.edx = R32(c.edx + 0x5F4u);  // 002EAC5E mov edx, [edx+0x5F4]
        W32(c.eax + 0x34u, c.edx);  // 002EAC64 mov [eax+0x34], edx
        c.eax = R32(c.ecx);  // 002EAC67 mov eax, [ecx]
        W32(c.eax + 0x84u, 0xEu);  // 002EAC69 mov dword ptr [eax+0x84], 0x0E
        return Ret(c);  // 002EAC73 ret
    }
    c.edx = R32(c.edx + 0x5F0u);  // 002EAC74 mov edx, [edx+0x5F0]
    W32(c.eax + 0x34u, c.edx);  // 002EAC7A mov [eax+0x34], edx
    c.eax = R32(c.ecx);  // 002EAC7D mov eax, [ecx]
    W32(c.eax + 0x84u, 0xEu);  // 002EAC7F mov dword ptr [eax+0x84], 0x0E
    return Ret(c);  // 002EAC89 ret
loc_002EC2E0:
    c.eax = R32(0x92EFF4u);  // 002EC2E0 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002EC2E5 mov eax, [eax]
    c.edx = R32(0x95F4D8u);  // 002EC2E7 mov edx, [0x0095F4D8]
    c.ecx = R32(c.eax + 0x80u);  // 002EC2ED mov ecx, [eax+0x80]
    c.ecx = R32(c.edx + c.ecx * 4);  // 002EC2F3 mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx + 0x5A0u);  // 002EC2F6 mov edx, [ecx+0x5A0]
    c.ecx = R32(c.eax + c.edx * 4 + 0x280u);  // 002EC2FC mov ecx, [eax+edx*4+0x280]
    if (c.ecx == 0) {  // 002EC305 jnz 0x002EC31B
        c.eax = R32(0x960020u);  // 002EC307 mov eax, [0x00960020]
        c.ecx = R32(c.eax + 0x94u);  // 002EC30C mov ecx, [eax+0x94]
        ua = c.ecx;
        c.ecx = 0xCu;  // 002EC314 mov ecx, 0x0C
        if (ua == 0) goto loc_002EC320;  // 002EC319 jz 0x002EC320
    }
    c.ecx = 0xBu;  // 002EC31B mov ecx, 0x0B
loc_002EC320:
    goto loc_002EABD0;  // 002EC320 jmp 0x002EABD0
}

// PM_WeaponCheckAmmo (002F0450)
// whether the weapon can fire: 1 with ammo in the clip; else 0, and a reload begun when there is ammo left
// (0x002ee940), or else event 0x97 (not for a weapon of class 8), the legs to idle and 500 ms more weapon time
void PM_WeaponCheckAmmo(X86Context& c) {
    c.edx = R32(0x95F4D8u);  // 002F0450 mov edx, [0x0095F4D8]
    Push(c, c.ebx);  // 002F0456 push ebx
    Push(c, c.esi);  // 002F0457 push esi
    c.esi = R32(0x92EFF4u);  // 002F0458 mov esi, [0x0092EFF4]
    c.ecx = R32(c.esi);  // 002F045E mov ecx, [esi]
    c.eax = R32(c.ecx + 0x80u);  // 002F0460 mov eax, [ecx+0x80]
    c.edx = R32(c.edx + c.eax * 4);  // 002F0466 mov edx, [edx+eax*4]
    Push(c, c.edi);  // 002F0469 push edi
    c.edi = R32(c.edx + 0x5A0u);  // 002F046A mov edi, [edx+0x5A0]
    c.ebx = R32(c.ecx + c.edi * 4 + 0x280u);  // 002F0470 mov ebx, [ecx+edi*4+0x280]
    c.eax = 0x1u;  // 002F0477 mov eax, 0x01
    if (int32_t(c.ebx) >= int32_t(c.eax)) goto loc_002F0517;  // 002F047E jnl 0x002F0517
    c.edx = R32(c.edx + 0x598u);  // 002F0484 mov edx, [edx+0x598]
    c.edi = R32(c.ecx + c.edx * 4 + 0x110u);  // 002F048A mov edi, [ecx+edx*4+0x110]
    c.ebx = 0u;  // 002F0491 xor ebx, ebx
    SetLow8(c.ebx, (int32_t(c.edi) >= int32_t(c.eax)) ? 1u : 0u);  // 002F0495 setnl bl
    c.eax = c.ebx;  // 002F0498 mov eax, ebx
    if (c.eax != 0) goto loc_002F051B;  // 002F049C jnz 0x002F051B
    c.eax = R32(0x960020u);  // 002F049E mov eax, [0x00960020]
    if (R32(c.eax + 0x98u) != 0x8u) {  // 002F04AA jz 0x002F04D6
        c.edx = R32(c.ecx + 0xC4u);  // 002F04AC mov edx, [ecx+0xC4]
        c.edx = c.edx & 0x3u;  // 002F04B2 and edx, 0x03
        W32(c.ecx + c.edx * 4 + 0xC8u, 0x97u);  // 002F04B5 mov dword ptr [ecx+edx*4+0xC8], 0x97
        c.eax = R32(c.ecx + 0xC4u);  // 002F04C0 mov eax, [ecx+0xC4]
        c.eax = c.eax & 0x3u;  // 002F04C6 and eax, 0x03
        W32(c.ecx + c.eax * 4 + 0xD8u, c.ebx);  // 002F04C9 mov [ecx+eax*4+0xD8], ebx
        W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002F04D0 inc [ecx+0xC4]
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xAu)));  // 002F04D6 mov al, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002F04D9 xor ecx, ecx
    if ((c.eax & 0xFF) == 0) goto loc_002F050C;  // 002F04DD jz 0x002F050C
    c.eax = R32(c.esi);  // 002F04DF mov eax, [esi]
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002F04E1 movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002F04F0 jbe 0x002F04F7
        c.ecx = 0x17u;  // 002F04F2 mov ecx, 0x17
    }
    c.edx = R32(c.eax + 0x4ECu);  // 002F04F7 mov edx, [eax+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002F04FD and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002F050C;  // 002F0505 jz 0x002F050C
    CallAt(c, 0x002AC7E0, 0x002F050C);  // 002F0507 call 0x002AC7E0
loc_002F050C:
    c.eax = R32(c.esi);  // 002F050C mov eax, [esi]
    W32(c.eax + 0x34u, R32(c.eax + 0x34u) + 0x1F4u);  // 002F050E add dword ptr [eax+0x34], 0x1F4
    c.eax = 0u;  // 002F0515 xor eax, eax
loc_002F0517:
    c.edi = Pop(c);  // 002F0517 pop edi
    c.esi = Pop(c);  // 002F0518 pop esi
    c.ebx = Pop(c);  // 002F0519 pop ebx
    return Ret(c);  // 002F051A ret
loc_002F051B:
    CallAt(c, 0x002EE940, 0x002F0520);  // 002F051B call 0x002EE940
    c.edi = Pop(c);  // 002F0520 pop edi
    c.esi = Pop(c);  // 002F0521 pop esi
    c.eax = 0u;  // 002F0522 xor eax, eax
    c.ebx = Pop(c);  // 002F0524 pop ebx
    return Ret(c);  // 002F0525 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002AC770) { decomp::exact::PM_AddFireSpread(ctx); }
DECOMP_FUNC(002AD6D0) { decomp::exact::PM_ViewHeightStance(ctx); }
DECOMP_FUNC(002B6070) { decomp::exact::PM_JumpEventForSurface(ctx); }
DECOMP_FUNC(002BB9E0) { decomp::exact::PM_WeaponMeleeStrike(ctx); }
DECOMP_FUNC(002BC570) { decomp::exact::PM_WeaponReady(ctx); }
DECOMP_FUNC(002BC990) { decomp::exact::PM_CrashLand(ctx); }
DECOMP_FUNC(002BCCC0) { decomp::exact::PM_StartJump(ctx); }
DECOMP_FUNC(002C2170) { decomp::exact::PM_StartReloadLegsAnim(ctx); }
DECOMP_FUNC(002C21F0) { decomp::exact::PM_SetWeaponFireTimers(ctx); }
DECOMP_FUNC(002C2690) { decomp::exact::PM_ReloadAmmoAtTime(ctx); }
DECOMP_FUNC(002C2E80) { decomp::exact::PM_Accelerate(ctx); }
DECOMP_FUNC(002C8110) { decomp::exact::PM_FlyMove(ctx); }
DECOMP_FUNC(002C84E0) { decomp::exact::PM_NoclipMove(ctx); }
DECOMP_FUNC(002EC2E0) { decomp::exact::PM_StartReload(ctx); }
DECOMP_FUNC(002F0450) { decomp::exact::PM_WeaponCheckAmmo(ctx); }
