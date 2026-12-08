// Small free functions with ucomiss/lahf/test ah/jp compares: anim angle helpers, a particle action, script
// builtins and a UI panel scale (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st1 b): ah from the compare's flags (zf 0x40, pf 4, cf 1; bit 1 is
// always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// jp after test: the parity flag, set when the low byte of the result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Fx_VectorAt10IsZero: 1 when the three floats at ecx+0x10, +0x14 and +0x18 are all 0 (ordered compare: a NaN counts as not 0), else 0
void Fx_VectorAt10IsZero(X86Context& c) {
    uint32_t fl = 0;
    c.xmm[0] = X86Xmm{};  // 0009E660 xorps xmm0, xmm0
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x10u));  // 0009E663 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x14u));  // 0009E66D ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    fl = LahfOf(c.xmm[0].f[0], F(c.ecx + 0x18u));  // 0009E677 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0009E687;  // jp (test ah, 0x44)
    c.eax = 0x1u;  // 0009E681 mov eax, 0x01
    return Ret(c);  // 0009E686 ret
loc_0009E687:
    c.eax = 0u;  // 0009E687 xor eax, eax
    return Ret(c);  // 0009E689 ret
}

// Anim_HasFloat_807116C4: the byte at the first argument: 1 when the object in the second (not -1) has the float named by the hash 0x807116c4 (through [0x922988]) different from the unset value [0x922eac], else 0
void Anim_HasFloat_807116C4(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198BF0 mov eax, [esp+0x08]
    if (c.eax != 0xFFFFFFFFu) {  // 00198BF7 jz 0x00198C2B
        Push(c, 0x807116C4u);  // 00198BF9 push 0x807116C4
        Push(c, c.eax);  // 00198BFE push eax
        CallAt(c, R32(0x922988u), 0x00198C05);  // 00198BFF call [0x00922988]
        x87_push(c, double(F(0x922EACu)));  // 00198C05 fld [0x00922EAC]
        c.esp = c.esp + 0x8u;  // 00198C0B add esp, 0x08
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00198C0E fxch st1
        { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 00198C10 fucomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00198C12 fstp st0
        SetHigh8(c.eax, fl);  // lahf
        if (!EvenParity(fl & 0x44u)) goto loc_00198C2B;  // jnp (test ah, 0x44)
        c.eax = 0x1u;  // 00198C1A mov eax, 0x01
        ua = c.eax;
        c.eax = R32(c.esp + 0x4u);  // 00198C21 mov eax, [esp+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00198C25 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198C28 mov byte ptr [eax], cl
        return Ret(c);  // 00198C2A ret
    }
loc_00198C2B:
    c.eax = 0u;  // 00198C2B xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x4u);  // 00198C2F mov eax, [esp+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00198C33 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198C36 mov byte ptr [eax], cl
    return Ret(c);  // 00198C38 ret
}

// Anim_WrapAngleDegrees: an angle (second argument) truncated to whole degrees mod 360; when the flag byte (third argument) is set, above 180 it has 360 taken off; stored at the first argument (the raw remainder's bits when the flag is 0)
void Anim_WrapAngleDegrees(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 001844A0 cvttss2si eax, [esp+0x08]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001844A6 cdq
    c.ecx = 0x168u;  // 001844A7 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1844AC, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1844AC, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1844AC, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001844AC idiv ecx
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 001844AE mov al, byte ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001844B4 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001844B8 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 001844BE mov ecx, [esp+0x08]
    if (ua == 0) goto loc_0018450A;  // 001844C2 jz 0x0018450A
    W32(c.esp + 0xCu, c.ecx);  // 001844C4 mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 001844C8 movss xmm1, dword ptr [esp+0x0C]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 001844D5 jbe 0x001844DE
        c.eax = 0x1u;  // 001844D7 mov eax, 0x01
        goto loc_001844E0;  // 001844DC jmp 0x001844E0
    }
    c.eax = 0u;  // 001844DE xor eax, eax
loc_001844E0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001844E0 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], F(0x83EAFCu));  // 001844E4 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x4u);  // 001844EF mov eax, [esp+0x04]
    if (!EvenParity(fl & 0x44u)) goto loc_0018450E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 001844F5 subss xmm0, [0x0083EBCC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001844FD movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 00184503 mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 00184507 mov [eax], edx
    return Ret(c);  // 00184509 ret
loc_0018450A:
    c.eax = R32(c.esp + 0x4u);  // 0018450A mov eax, [esp+0x04]
loc_0018450E:
    W32(c.eax, c.ecx);  // 0018450E mov [eax], ecx
    return Ret(c);  // 00184510 ret
}

// Anim_IsFieldBeyondDistance: the byte at the first argument: 1 when the current object's +0x198 ([0x922efc]) is above the float the object in the second argument gives (through [0x922690]), 500 when that is the unset value [0x922eac]
void Anim_IsFieldBeyondDistance(X86Context& c) {
    uint32_t fl = 0;
    Push(c, c.ecx);  // 0019D3D0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0019D3D1 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0019D3D5 push eax
    CallAt(c, R32(0x922690u), 0x0019D3DC);  // 0019D3D6 call [0x00922690]
    FstpF(c, c.esp + 0x10u);  // 0019D3DC fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 0019D3E0 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0019D3E4 add esp, 0x04
    W32(c.esp, c.ecx);  // 0019D3E7 mov [esp], ecx
    LoadSS(c, 0, R32(c.esp));  // 0019D3EA movss xmm0, dword ptr [esp]
    fl = LahfOf(c.xmm[0].f[0], F(0x922EACu));  // 0019D3EF ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_0019D40A;  // jp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EBECu));  // 0019D3FC movss xmm0, dword ptr [0x0083EBEC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0019D404 movss [esp+0x0C], xmm0
loc_0019D40A:
    c.edx = R32(0x922EFCu);  // 0019D40A mov edx, [0x00922EFC]
    c.eax = R32(c.edx + 0x198u);  // 0019D410 mov eax, [edx+0x198]
    c.ecx = R32(c.esp + 0xCu);  // 0019D416 mov ecx, [esp+0x0C]
    W32(c.esp, c.eax);  // 0019D41A mov [esp], eax
    LoadSS(c, 0, R32(c.esp));  // 0019D41D movss xmm0, dword ptr [esp]
    W32(c.esp + 0xCu, c.ecx);  // 0019D422 mov [esp+0x0C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0xCu)) {  // 0019D42B jbe 0x0019D434
        c.eax = 0x1u;  // 0019D42D mov eax, 0x01
        goto loc_0019D436;  // 0019D432 jmp 0x0019D436
    }
    c.eax = 0u;  // 0019D434 xor eax, eax
loc_0019D436:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0019D436 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 0019D43A ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x8u);  // 0019D445 mov eax, [esp+0x08]
    if (!EvenParity(fl & 0x44u)) goto loc_0019D451;  // jnp (test ah, 0x44)
    SetLow8(c.ecx, 0x1u);  // 0019D44B mov cl, 0x01
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019D44D mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 0019D44F pop ecx
    return Ret(c);  // 0019D450 ret
loc_0019D451:
    SetLow8(c.ecx, 0u);  // 0019D451 xor cl, cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019D453 mov byte ptr [eax], cl
    c.ecx = Pop(c);  // 0019D455 pop ecx
    return Ret(c);  // 0019D456 ret
}

// Anim_SplitAngleIntoAxes: an angle (second argument, mod 360 in whole degrees, above 180 less 360) turned into two values through [0x92223c]; each one's positive part and negated negative part stored in the current object's ([0x922efc]) +0x13c/+0x140 and +0x148/+0x144
void Anim_SplitAngleIntoAxes(X86Context& c) {
    uint32_t fl = 0;
    Push(c, c.ecx);  // 00184520 push ecx
    c.eax = R32(c.esp + 0xCu);  // 00184521 mov eax, [esp+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 00184525 mov [esp+0x0C], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 00184529 cvttss2si eax, [esp+0x0C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0018452F cdq
    c.ecx = 0x168u;  // 00184530 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x184535, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x184535, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x184535, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00184535 idiv ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00184537 cvtsi2ss xmm0, edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0018453B movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 00184541 mov edx, [esp+0x0C]
    W32(c.esp, c.edx);  // 00184545 mov [esp], edx
    LoadSS(c, 1, R32(c.esp));  // 00184548 movss xmm1, dword ptr [esp]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 00184554 jbe 0x0018455D
        c.eax = 0x1u;  // 00184556 mov eax, 0x01
        goto loc_0018455F;  // 0018455B jmp 0x0018455F
    }
    c.eax = 0u;  // 0018455D xor eax, eax
loc_0018455F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0018455F cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], F(0x83EAFCu));  // 00184563 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_0018457E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 00184570 subss xmm0, [0x0083EBCC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00184578 movss [esp+0x0C], xmm0
loc_0018457E:
    c.edx = R32(c.esp + 0xCu);  // 0018457E mov edx, [esp+0x0C]
    c.eax = c.esp + 0xCu;  // 00184582 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00184586 push eax
    c.ecx = c.esp + 0x4u;  // 00184587 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0018458B push ecx
    Push(c, c.edx);  // 0018458C push edx
    CallAt(c, R32(0x92223Cu), 0x00184593);  // 0018458D call [0x0092223C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00184593 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 00184599 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB34u));  // 0018459C movss xmm2, dword ptr [0x0083EB34]
    c.esp = c.esp + 0xCu;  // 001845A4 add esp, 0x0C
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001845AA jbe 0x001845C9
        c.eax = R32(0x922EFCu);  // 001845AC mov eax, [0x00922EFC]
        W32(c.eax + 0x13Cu, c.xmm[1].u[0]);  // 001845B1 movss [eax+0x13C], xmm1
        c.ecx = R32(0x922EFCu);  // 001845B9 mov ecx, [0x00922EFC]
        W32(c.ecx + 0x140u, c.xmm[0].u[0]);  // 001845BF movss [ecx+0x140], xmm0
        goto loc_001845E8;  // 001845C7 jmp 0x001845E8
    }
    c.edx = R32(0x922EFCu);  // 001845C9 mov edx, [0x00922EFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 001845CF mulss xmm1, xmm2
    W32(c.edx + 0x140u, c.xmm[1].u[0]);  // 001845D3 movss [edx+0x140], xmm1
    c.eax = R32(0x922EFCu);  // 001845DB mov eax, [0x00922EFC]
    W32(c.eax + 0x13Cu, c.xmm[0].u[0]);  // 001845E0 movss [eax+0x13C], xmm0
loc_001845E8:
    LoadSS(c, 1, R32(c.esp));  // 001845E8 movss xmm1, dword ptr [esp]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001845F0 jbe 0x00184610
        c.ecx = R32(0x922EFCu);  // 001845F2 mov ecx, [0x00922EFC]
        W32(c.ecx + 0x148u, c.xmm[1].u[0]);  // 001845F8 movss [ecx+0x148], xmm1
        c.edx = R32(0x922EFCu);  // 00184600 mov edx, [0x00922EFC]
        W32(c.edx + 0x144u, c.xmm[0].u[0]);  // 00184606 movss [edx+0x144], xmm0
        c.ecx = Pop(c);  // 0018460E pop ecx
        return Ret(c);  // 0018460F ret
    }
    c.eax = R32(0x922EFCu);  // 00184610 mov eax, [0x00922EFC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 00184615 mulss xmm1, xmm2
    W32(c.eax + 0x144u, c.xmm[1].u[0]);  // 00184619 movss [eax+0x144], xmm1
    c.ecx = R32(0x922EFCu);  // 00184621 mov ecx, [0x00922EFC]
    W32(c.ecx + 0x148u, c.xmm[0].u[0]);  // 00184627 movss [ecx+0x148], xmm0
    c.ecx = Pop(c);  // 0018462F pop ecx
    return Ret(c);  // 00184630 ret
}

// Anim_AngleToDirectionHash: an angle (second argument, mod 360 in whole degrees) turned into one of four direction hashes stored at the first argument: below 45 or above 315 0x658b1b4, below 135 0x3798b4, below 225 0x30880b, else 0x7151174
void Anim_AngleToDirectionHash(X86Context& c) {
    uint32_t fl = 0;
    c.eax = R32(c.esp + 0x8u);  // 00184A20 mov eax, [esp+0x08]
    W32(c.esp + 0x8u, c.eax);  // 00184A24 mov [esp+0x08], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x8u)));  // 00184A28 cvttss2si eax, [esp+0x08]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00184A2E cdq
    c.ecx = 0x168u;  // 00184A2F mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x184A34, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x184A34, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x184A34, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00184A34 idiv ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00184A36 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00184A3A movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00184A40 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00184A44 movss xmm0, dword ptr [0x0083EF1C]
    W32(c.esp + 0x8u, c.ecx);  // 00184A4C mov [esp+0x08], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00184A55 jbe 0x00184A5E
        c.eax = 0x1u;  // 00184A57 mov eax, 0x01
        goto loc_00184A60;  // 00184A5C jmp 0x00184A60
    }
    c.eax = 0u;  // 00184A5E xor eax, eax
loc_00184A60:
    c.xmm[0] = X86Xmm{};  // 00184A60 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184A63 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184A67 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00184B0C;  // jp (test ah, 0x44)
    W32(c.esp + 0x8u, c.ecx);  // 00184A74 mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00184A78 movss xmm1, dword ptr [esp+0x08]
    if (c.xmm[1].f[0] > F(0x83EFACu)) {  // 00184A85 jbe 0x00184A8E
        c.eax = 0x1u;  // 00184A87 mov eax, 0x01
        goto loc_00184A90;  // 00184A8C jmp 0x00184A90
    }
    c.eax = 0u;  // 00184A8E xor eax, eax
loc_00184A90:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184A90 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184A94 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00184B0C;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(0x83EF30u));  // 00184A9D movss xmm1, dword ptr [0x0083EF30]
    W32(c.esp + 0x8u, c.ecx);  // 00184AA5 mov [esp+0x08], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 00184AAE jbe 0x00184AB7
        c.eax = 0x1u;  // 00184AB0 mov eax, 0x01
        goto loc_00184AB9;  // 00184AB5 jmp 0x00184AB9
    }
    c.eax = 0u;  // 00184AB7 xor eax, eax
loc_00184AB9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184AB9 cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184ABD ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00184AD1;  // jnp (test ah, 0x44)
    c.eax = R32(c.esp + 0x4u);  // 00184AC6 mov eax, [esp+0x04]
    W32(c.eax, 0x3798B4u);  // 00184ACA mov dword ptr [eax], 0x3798B4
    return Ret(c);  // 00184AD0 ret
loc_00184AD1:
    LoadSS(c, 1, R32(0x83F1D0u));  // 00184AD1 movss xmm1, dword ptr [0x0083F1D0]
    W32(c.esp + 0x8u, c.ecx);  // 00184AD9 mov [esp+0x08], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 00184AE2 jbe 0x00184AEB
        c.eax = 0x1u;  // 00184AE4 mov eax, 0x01
        goto loc_00184AED;  // 00184AE9 jmp 0x00184AED
    }
    c.eax = 0u;  // 00184AEB xor eax, eax
loc_00184AED:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00184AED cvtsi2ss xmm1, eax
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00184AF1 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x4u);  // 00184AF8 mov eax, [esp+0x04]
    if (!EvenParity(fl & 0x44u)) goto loc_00184B05;  // jnp (test ah, 0x44)
    W32(c.eax, 0x30880Bu);  // 00184AFE mov dword ptr [eax], 0x30880B
    return Ret(c);  // 00184B04 ret
loc_00184B05:
    W32(c.eax, 0x7151174u);  // 00184B05 mov dword ptr [eax], 0x7151174
    return Ret(c);  // 00184B0B ret
loc_00184B0C:
    c.eax = R32(c.esp + 0x4u);  // 00184B0C mov eax, [esp+0x04]
    W32(c.eax, 0x658B1B4u);  // 00184B10 mov dword ptr [eax], 0x658B1B4
    return Ret(c);  // 00184B16 ret
}

// Anim_YawDeltaToTarget: the absolute difference between the object's angle (the second word of the vector [0x922ba0] gives) and the one 0x1a18c0 gives for it, in whole degrees mod 360 with above 180 less 360, stored at the first argument
void Anim_YawDeltaToTarget(X86Context& c) {
    uint32_t fl = 0;
    c.esp = c.esp - 0x1Cu;  // 001A1CE0 sub esp, 0x1C
    Push(c, c.esi);  // 001A1CE3 push esi
    c.esi = R32(c.esp + 0x28u);  // 001A1CE4 mov esi, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 001A1CE8 lea eax, [esp+0x14]
    Push(c, c.esi);  // 001A1CEC push esi
    Push(c, c.eax);  // 001A1CED push eax
    CallAt(c, R32(0x922BA0u), 0x001A1CF4);  // 001A1CEE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001A1CF4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001A1CF6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001A1CF9 mov eax, [eax+0x08]
    W32(c.esp + 0x10u, c.ecx);  // 001A1CFC mov [esp+0x10], ecx
    c.esp = c.esp + 0x4u;  // 001A1D00 add esp, 0x04
    W32(c.esp + 0x14u, c.eax);  // 001A1D03 mov [esp+0x14], eax
    c.eax = c.esp;  // 001A1D07 mov eax, esp
    c.ecx = c.esp + 0x2Cu;  // 001A1D09 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001A1D0D push ecx
    W32(c.esp + 0x14u, c.edx);  // 001A1D0E mov [esp+0x14], edx
    W32(c.eax, c.esi);  // 001A1D12 mov [eax], esi
    CallAt(c, 0x001A18C0, 0x001A1D19);  // 001A1D14 call 0x001A18C0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001A1D19 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 001A1D1F subss xmm0, [eax]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001A1D23 cvttss2si eax, xmm0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001A1D27 cdq
    c.ecx = 0x168u;  // 001A1D28 mov ecx, 0x168
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1A1D2D, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1A1D2D, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1A1D2D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001A1D2D idiv ecx
    c.esp = c.esp + 0x8u;  // 001A1D2F add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 001A1D32 cvtsi2ss xmm0, edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1D36 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 001A1D3C mov ecx, [esp+0x28]
    W32(c.esp + 0x4u, c.ecx);  // 001A1D40 mov [esp+0x04], ecx
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001A1D44 movss xmm1, dword ptr [esp+0x04]
    if (c.xmm[1].f[0] > F(0x83EB60u)) {  // 001A1D51 jbe 0x001A1D5A
        c.eax = 0x1u;  // 001A1D53 mov eax, 0x01
        goto loc_001A1D5C;  // 001A1D58 jmp 0x001A1D5C
    }
    c.eax = 0u;  // 001A1D5A xor eax, eax
loc_001A1D5C:
    c.xmm[1] = X86Xmm{};  // 001A1D5C xorps xmm1, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 001A1D5F cvtsi2ss xmm2, eax
    fl = LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]);  // 001A1D63 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_001A1D7E;  // jnp (test ah, 0x44)
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 001A1D6C subss xmm0, [0x0083EBCC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1D74 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 001A1D7A mov ecx, [esp+0x28]
loc_001A1D7E:
    W32(c.esp + 0x28u, c.ecx);  // 001A1D7E mov [esp+0x28], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x28u)) {  // 001A1D87 jbe 0x001A1D90
        c.eax = 0x1u;  // 001A1D89 mov eax, 0x01
        goto loc_001A1D92;  // 001A1D8E jmp 0x001A1D92
    }
    c.eax = 0u;  // 001A1D90 xor eax, eax
loc_001A1D92:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001A1D92 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]);  // 001A1D96 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    c.eax = R32(c.esp + 0x24u);  // 001A1D9D mov eax, [esp+0x24]
    if (!EvenParity(fl & 0x44u)) goto loc_001A1DC6;  // jnp (test ah, 0x44)
    W32(c.esp + 0x28u, c.ecx);  // 001A1DA3 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001A1DA7 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);  // 001A1DAD mulss xmm0, [0x0083EB34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1DB5 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 001A1DBB mov edx, [esp+0x28]
    W32(c.eax, c.edx);  // 001A1DBF mov [eax], edx
    c.esi = Pop(c);  // 001A1DC1 pop esi
    c.esp = c.esp + 0x1Cu;  // 001A1DC2 add esp, 0x1C
    return Ret(c);  // 001A1DC5 ret
loc_001A1DC6:
    W32(c.eax, c.ecx);  // 001A1DC6 mov [eax], ecx
    c.esi = Pop(c);  // 001A1DC8 pop esi
    c.esp = c.esp + 0x1Cu;  // 001A1DC9 add esp, 0x1C
    return Ret(c);  // 001A1DCC ret
}

// GScr_EntityPushFromPoint: an entity handle pushed away from a point: the direction from the point to the entity's origin (+0x140..+0x148), normalised (length through 0x33acf4, left as is when 0), given with the other three arguments (the last times 17.6) to 0x25a400
void GScr_EntityPushFromPoint(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00302A80 push ebp
    c.ebp = c.esp;  // 00302A81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302A83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 00302A86 sub esp, 0x1C
    c.ecx = R32(c.ebp + 0x8u);  // 00302A89 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302A8C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302A8E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00302A98 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302BCF;  // 00302A99 jnl 0x00302BCF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302A9F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302AA6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302BCF;  // 00302AAB jnz 0x00302BCF
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302AB1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302BCF;  // 00302ABA jz 0x00302BCF
    c.eax = R32(c.ebp + 0xCu);  // 00302AC0 mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 00302AC3 movss xmm0, dword ptr [ebp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EE64u);  // 00302AC8 mulss xmm0, [0x0083EE64]
    LoadSS(c, 2, R32(c.esi + 0x148u));  // 00302AD0 movss xmm2, dword ptr [esi+0x148]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);  // 00302AD8 subss xmm2, [eax+0x08]
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 00302ADD movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);  // 00302AE5 subss xmm1, [eax+0x04]
    c.xmm[3] = c.xmm[2];  // 00302AEA movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00302AED mulss xmm3, xmm2
    W32(c.ebp + 0x18u, c.xmm[0].u[0]);  // 00302AF1 movss [ebp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 00302AF6 movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 00302AFE subss xmm0, [eax]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00302B02 movss [esp+0x18], xmm2
    c.xmm[2] = c.xmm[1];  // 00302B08 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00302B0B mulss xmm2, xmm1
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00302B0F movss [esp+0x14], xmm1
    c.xmm[1] = c.xmm[0];  // 00302B15 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 00302B18 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00302B1C mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00302B20 addss xmm3, xmm1
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00302B24 movss [esp+0x0C], xmm3
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B2A fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00302B2E movss [esp+0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x00302B39);  // 00302B34 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 00302B39 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B3D fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 00302B41 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 00302B45 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00302B4B fld [esp+0x0C]
    { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 00302B4F fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00302B51 fstp st0
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00302B81;  // jnp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EB20u));  // 00302B59 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 00302B61 divss xmm0, [esp+0x0C]
    c.xmm[1] = c.xmm[0];  // 00302B67 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x10u);  // 00302B6A mulss xmm1, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 00302B70 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x14u);  // 00302B73 mulss xmm2, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 00302B79 mulss xmm0, [esp+0x18]
    goto loc_00302B93;  // 00302B7F jmp 0x00302B93
loc_00302B81:
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00302B81 movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00302B87 movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00302B8D movss xmm1, dword ptr [esp+0x10]
loc_00302B93:
    c.eax = R32(c.ebp + 0x18u);  // 00302B93 mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 00302B96 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 00302B99 mov edx, [ebp+0x10]
    Push(c, c.eax);  // 00302B9C push eax
    Push(c, c.ecx);  // 00302B9D push ecx
    Push(c, c.edx);  // 00302B9E push edx
    c.eax = c.esp + 0x1Cu;  // 00302B9F lea eax, [esp+0x1C]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00302BA3 movss [esp+0x28], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00302BA9 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 00302BAF movss [esp+0x20], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00302BB5 movss [esp+0x1C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302BBB movaps xmm0, [esp+0x1C]
    Push(c, c.eax);  // 00302BC0 push eax
    Push(c, c.esi);  // 00302BC1 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302BC2 movaps [esp+0x24], xmm0
    CallAt(c, 0x0025A400, 0x00302BCC);  // 00302BC7 call 0x0025A400
    c.esp = c.esp + 0x14u;  // 00302BCC add esp, 0x14
loc_00302BCF:
    c.esi = Pop(c);  // 00302BCF pop esi
    c.esp = c.ebp;  // 00302BD0 mov esp, ebp
    c.ebp = Pop(c);  // 00302BD2 pop ebp
    return Ret(c);  // 00302BD3 ret
}

// UIPanel_ScaleItemsAbout: a panel's items scaled about a point (first two arguments) by x and y factors (a 0 factor becomes 0.01, both divided by the panel's current scale +0x34/+0x38 when the flag byte is set): each item's three corners (+0x40.., +0x54.., +0x68.., +0x7c..), the panel's scale and its +0x2c child's +0x18/+0x1c (ret 0x14)
void UIPanel_ScaleItemsAbout(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 00316B70 movss xmm3, dword ptr [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00316B76 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB94u));  // 00316B79 movss xmm1, dword ptr [0x0083EB94]
    fl = LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00316B81 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00316B8D;  // jp (test ah, 0x44)
    c.xmm[3] = c.xmm[1];  // 00316B8A movaps xmm3, xmm1
loc_00316B8D:
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00316B8D movss xmm2, dword ptr [esp+0x10]
    fl = LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00316B93 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_00316B9F;  // jp (test ah, 0x44)
    c.xmm[2] = c.xmm[1];  // 00316B9C movaps xmm2, xmm1
loc_00316B9F:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00316B9F mov al, byte ptr [esp+0x14]
    if ((c.eax & 0xFF) != 0) {  // 00316BA5 jz 0x00316BB1
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.ecx + 0x34u);  // 00316BA7 divss xmm3, [ecx+0x34]
        c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.ecx + 0x38u);  // 00316BAC divss xmm2, [ecx+0x38]
    }
    c.eax = R32(c.ecx + 0x28u);  // 00316BB1 mov eax, [ecx+0x28]
    c.edx = 0u;  // 00316BB4 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316C98;  // 00316BB8 jbe 0x00316C98
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00316BBE movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00316BC4 movss xmm1, dword ptr [esp+0x04]
    c.ebx = c.ebx;  // 00316BCA lea ebx, [ebx]
loc_00316BD0:
    c.eax = R32(c.ecx + 0x20u);  // 00316BD0 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316BD3 mov eax, [eax+edx*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00316BD6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316BDB subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316BDF mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316BE3 addss xmm4, xmm1
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00316BE7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x44u));  // 00316BEC movss xmm4, dword ptr [eax+0x44]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316BF1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316BF5 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316BF9 addss xmm4, xmm0
    W32(c.eax + 0x44u, c.xmm[4].u[0]);  // 00316BFD movss [eax+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00316C02 movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C07 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C0B mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C0F addss xmm4, xmm1
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00316C13 movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x58u));  // 00316C18 movss xmm4, dword ptr [eax+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C1D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C21 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C25 addss xmm4, xmm0
    W32(c.eax + 0x58u, c.xmm[4].u[0]);  // 00316C29 movss [eax+0x58], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00316C2E movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C33 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C37 mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C3B addss xmm4, xmm1
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00316C3F movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x6Cu));  // 00316C44 movss xmm4, dword ptr [eax+0x6C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C49 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C4D mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C51 addss xmm4, xmm0
    W32(c.eax + 0x6Cu, c.xmm[4].u[0]);  // 00316C55 movss [eax+0x6C], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00316C5A movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 00316C5F subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 00316C63 mulss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];  // 00316C67 addss xmm4, xmm1
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00316C6B movss [eax+0x7C], xmm4
    LoadSS(c, 4, R32(c.eax + 0x80u));  // 00316C70 movss xmm4, dword ptr [eax+0x80]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00316C78 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 00316C7C mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00316C80 addss xmm4, xmm0
    W32(c.eax + 0x80u, c.xmm[4].u[0]);  // 00316C84 movss [eax+0x80], xmm4
    c.eax = R32(c.ecx + 0x28u);  // 00316C8C mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316C8F inc edx
    if (c.edx < c.eax) goto loc_00316BD0;  // 00316C92 jb 0x00316BD0
loc_00316C98:
    LoadSS(c, 0, R32(c.ecx + 0x34u));  // 00316C98 movss xmm0, dword ptr [ecx+0x34]
    c.eax = R32(c.ecx + 0x2Cu);  // 00316C9D mov eax, [ecx+0x2C]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00316CA2 mulss xmm0, xmm3
    W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 00316CA6 movss [ecx+0x34], xmm0
    c.xmm[0] = c.xmm[2];  // 00316CAB movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x38u);  // 00316CAE mulss xmm0, [ecx+0x38]
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 00316CB3 movss [ecx+0x38], xmm0
    if (ua != 0) {  // 00316CB8 jz 0x00316CD9
        LoadSS(c, 0, R32(c.eax + 0x18u));  // 00316CBA movss xmm0, dword ptr [eax+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 00316CBF mulss xmm0, xmm3
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 00316CC3 movss [eax+0x18], xmm0
        c.ecx = R32(c.ecx + 0x2Cu);  // 00316CC8 mov ecx, [ecx+0x2C]
        LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 00316CCB movss xmm0, dword ptr [ecx+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00316CD0 mulss xmm0, xmm2
        W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00316CD4 movss [ecx+0x1C], xmm0
    }
    return Ret(c, 0x14);  // 00316CD9 ret 0x14
}

// GScr_EntityDamageFromPoint: an entity handle damaged from a point (the vector in the arguments): the direction from it to the entity (the client's origin through +0x23c, else +0x140..+0x148) normalised (0 when its length is 0), and 0x250340 called with the entity, the direction, the damage (truncated), mode 0x1b, flags 2 and -1
void GScr_EntityDamageFromPoint(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FF1A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF1A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF1A6 and eax, 0xFFF
    c.esp = c.esp - 0x18u;  // 002FF1AB sub esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FF30A;  // 002FF1B3 jnl 0x002FF30A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF1B9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF1C0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF30A;  // 002FF1C5 jnz 0x002FF30A
    Push(c, c.esi);  // 002FF1CB push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF1CC mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FF309;  // 002FF1D5 jz 0x002FF309
    c.eax = R32(c.esp + 0x28u);  // 002FF1DB mov eax, [esp+0x28]
    LoadSS(c, 1, R32(c.eax));  // 002FF1DF movss xmm1, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002FF1E3 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002FF1E8 movss xmm3, dword ptr [eax+0x08]
    c.eax = R32(c.esi + 0x23Cu);  // 002FF1ED mov eax, [esi+0x23C]
    ua = c.eax;
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002FF1F5 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002FF1FB movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002FF201 movss [esp+0x18], xmm3
    if (ua != 0) {  // 002FF207 jz 0x002FF22D
        LoadSS(c, 0, R32(c.eax));  // 002FF209 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002FF20D subss xmm0, xmm1
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FF211 movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FF217 movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002FF21C subss xmm0, xmm2
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FF220 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FF226 movss xmm0, dword ptr [eax+0x08]
        goto loc_002FF259;  // 002FF22B jmp 0x002FF259
    }
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 002FF22D movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002FF235 subss xmm0, xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FF239 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x144u));  // 002FF23F movss xmm0, dword ptr [esi+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002FF247 subss xmm0, xmm2
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FF24B movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x148u));  // 002FF251 movss xmm0, dword ptr [esi+0x148]
loc_002FF259:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002FF259 subss xmm0, xmm3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF25D movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FF263 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF267 fmul [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FF26B fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF26F fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002FF273 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x4u)));  // 002FF275 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FF279 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 002FF27D faddp st1, st0
    FstpF(c, c.esp + 0x20u);  // 002FF27F fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF283 fld [esp+0x20]
    CallAt(c, 0x0033ACF4, 0x002FF28C);  // 002FF287 call 0x0033ACF4
    FstpF(c, c.esp + 0x20u);  // 002FF28C fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF290 fld [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 002FF294 fstp [esp+0x20]
    x87_push(c, double(F(0x83EAFCu)));  // 002FF298 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002FF29E fld [esp+0x20]
    { double a = ST(c, 0), b = ST(c, 1); fl = LahfOf(a, b); x87_pop(c); }  // 002FF2A2 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002FF2A4 fstp st0
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_002FF30E;  // jnp (test ah, 0x44)
    LoadSS(c, 0, R32(0x83EB20u));  // 002FF2AC movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x20u);  // 002FF2B4 divss xmm0, [esp+0x20]
    c.xmm[1] = c.xmm[0];  // 002FF2BA movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4u);  // 002FF2BD mulss xmm1, [esp+0x04]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FF2C3 movss [esp+0x04], xmm1
    c.xmm[1] = c.xmm[0];  // 002FF2C9 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);  // 002FF2CC mulss xmm1, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 002FF2D2 mulss xmm0, [esp+0x0C]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FF2D8 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF2DE movss [esp+0x0C], xmm0
    c.eax = c.esp + 0x4u;  // 002FF2E4 lea eax, [esp+0x04]
loc_002FF2E8:
    c.ecx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 002FF2E8 cvttss2si ecx, [esp+0x24]
    Push(c, 0xFFFFFFFFu);  // 002FF2EE push 0xFFFFFFFF
    Push(c, 0x2u);  // 002FF2F0 push 0x02
    Push(c, 0x1Bu);  // 002FF2F2 push 0x1B
    Push(c, 0x0u);  // 002FF2F4 push 0x00
    Push(c, c.ecx);  // 002FF2F6 push ecx
    Push(c, c.eax);  // 002FF2F7 push eax
    Push(c, 0x0u);  // 002FF2F8 push 0x00
    Push(c, 0x0u);  // 002FF2FA push 0x00
    Push(c, c.esi);  // 002FF2FC push esi
    c.eax = c.esp + 0x34u;  // 002FF2FD lea eax, [esp+0x34]
    CallAt(c, 0x00250340, 0x002FF306);  // 002FF301 call 0x00250340
    c.esp = c.esp + 0x24u;  // 002FF306 add esp, 0x24
loc_002FF309:
    c.esi = Pop(c);  // 002FF309 pop esi
loc_002FF30A:
    c.esp = c.esp + 0x18u;  // 002FF30A add esp, 0x18
    return Ret(c);  // 002FF30D ret
loc_002FF30E:
    c.eax = 0u;  // 002FF30E xor eax, eax
    goto loc_002FF2E8;  // 002FF310 jmp 0x002FF2E8
}

// ScrNative_ApproachField_7355C08: a script native on an object: unless 0x12bbd0 says it is set, a vector field through [0x922ba0] copied and [0x922230] called with 5; then the object's float 0x7355c08 (0 when it has none, through 0x11db70 / 0x11ea10): below 80 it is raised by 40 times the argument through 0x12bb80, held to 80
void ScrNative_ApproachField_7355C08(X86Context& c) {
    uint32_t fl = 0;
    c.esp = c.esp - 0x1Cu;  // 00132DA0 sub esp, 0x1C
    Push(c, c.esi);  // 00132DA3 push esi
    c.esi = R32(c.esp + 0x24u);  // 00132DA4 mov esi, [esp+0x24]
    Push(c, c.edi);  // 00132DA8 push edi
    Push(c, 0x831F60u);  // 00132DA9 push 0x831F60
    Push(c, c.ecx);  // 00132DAE push ecx
    c.eax = c.esp;  // 00132DAF mov eax, esp
    W32(c.eax, c.esi);  // 00132DB1 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00132DB8);  // 00132DB3 call 0x0011D930
    c.esp = c.esp + 0x4u;  // 00132DB8 add esp, 0x04
    c.eax = c.esp;  // 00132DBB mov eax, esp
    W32(c.eax, c.esi);  // 00132DBD mov [eax], esi
    c.eax = c.esp + 0x2Cu;  // 00132DBF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00132DC3 push eax
    CallAt(c, 0x0012BBD0, 0x00132DC9);  // 00132DC4 call 0x0012BBD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00132DC9 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00132DCB add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00132DD0 jnz 0x00132E18
        c.ecx = c.esp + 0x18u;  // 00132DD2 lea ecx, [esp+0x18]
        Push(c, c.esi);  // 00132DD6 push esi
        Push(c, c.ecx);  // 00132DD7 push ecx
        CallAt(c, R32(0x922BA0u), 0x00132DDE);  // 00132DD8 call [0x00922BA0]
        c.edx = R32(c.eax);  // 00132DDE mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00132DE0 mov ecx, [eax+0x04]
        W32(c.esp + 0x14u, c.edx);  // 00132DE3 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0x8u);  // 00132DE7 mov edx, [eax+0x08]
        c.esp = c.esp + 0x4u;  // 00132DEA add esp, 0x04
        c.eax = c.esp;  // 00132DED mov eax, esp
        W32(c.esp + 0x14u, c.ecx);  // 00132DEF mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 00132DF3 mov [esp+0x18], edx
        W32(c.eax, c.esi);  // 00132DF7 mov [eax], esi
        CallAt(c, 0x0012BB80, 0x00132DFE);  // 00132DF9 call 0x0012BB80
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 00132DFE movss xmm0, dword ptr [esp+0x10]
        Push(c, 0x40A00000u);  // 00132E04 push 0x40A00000
        W32(c.eax, c.xmm[0].u[0]);  // 00132E09 movss [eax], xmm0
        CallAt(c, R32(0x922230u), 0x00132E13);  // 00132E0D call [0x00922230]
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00132E13 fstp st0
        c.esp = c.esp + 0x8u;  // 00132E15 add esp, 0x08
    }
    Push(c, c.esi);  // 00132E18 push esi
    CallAt(c, 0x0011DB20, 0x00132E1E);  // 00132E19 call 0x0011DB20
    c.edi = c.eax;  // 00132E1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00132E20 add esp, 0x04
    if (c.edi == 0) {  // 00132E25 jnz 0x00132E2C
        c.edi = 0x922E94u;  // 00132E27 mov edi, 0x922E94
    }
    Push(c, 0x7355C08u);  // 00132E2C push 0x7355C08
    c.ecx = c.edi;  // 00132E31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00132E38);  // 00132E33 call 0x0011DB70
    if (c.eax == 0) {  // 00132E3A jnz 0x00132E5B
        LoadSS(c, 0, R32(0x922EACu));  // 00132E3C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00132E44 movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 00132E4A mov eax, [esp+0x28]
        Push(c, c.eax);  // 00132E4E push eax
        Push(c, 0x7355C08u);  // 00132E4F push 0x7355C08
        c.ecx = c.edi;  // 00132E54 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00132E5B);  // 00132E56 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00132E5B mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EE48u));  // 00132E5D movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x28u, c.ecx);  // 00132E65 mov [esp+0x28], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 00132E6E jbe 0x00132E77
        c.eax = 0x1u;  // 00132E70 mov eax, 0x01
        goto loc_00132E79;  // 00132E75 jmp 0x00132E79
    }
    c.eax = 0u;  // 00132E77 xor eax, eax
loc_00132E79:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00132E79 cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 00132E7D ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00132F37;  // jnp (test ah, 0x44)
    c.edx = R32(c.esp + 0x2Cu);  // 00132E8E mov edx, [esp+0x2C]
    W32(c.esp + 0x28u, c.edx);  // 00132E92 mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00132E96 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC84u);  // 00132E9C mulss xmm0, [0x0083EC84]
    Push(c, c.ecx);  // 00132EA4 push ecx
    c.eax = c.esp;  // 00132EA5 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00132EA7 movss [esp+0x2C], xmm0
    W32(c.eax, c.esi);  // 00132EAD mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EB4);  // 00132EAF call 0x0012BB80
    c.ecx = R32(c.esp + 0x2Cu);  // 00132EB4 mov ecx, [esp+0x2C]
    c.edx = R32(c.eax);  // 00132EB8 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00132EBA mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00132EBE movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0xCu, c.edx);  // 00132EC4 mov [esp+0x0C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xCu);  // 00132EC8 addss xmm0, [esp+0x0C]
    c.eax = c.esp;  // 00132ECE mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00132ED0 movss [esp+0x2C], xmm0
    W32(c.eax, c.esi);  // 00132ED6 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EDD);  // 00132ED8 call 0x0012BB80
    c.ecx = R32(c.esp + 0x2Cu);  // 00132EDD mov ecx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 00132EE1 mov [eax], ecx
    c.eax = c.esp;  // 00132EE3 mov eax, esp
    W32(c.eax, c.esi);  // 00132EE5 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132EEC);  // 00132EE7 call 0x0012BB80
    c.edx = R32(c.eax);  // 00132EEC mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00132EEE mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00132EF2 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00132EF8 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EE48u)) {  // 00132F02 jbe 0x00132F0B
        c.eax = 0x1u;  // 00132F04 mov eax, 0x01
        goto loc_00132F0D;  // 00132F09 jmp 0x00132F0D
    }
    c.eax = 0u;  // 00132F0B xor eax, eax
loc_00132F0D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00132F0D cvtsi2ss xmm0, eax
    fl = LahfOf(c.xmm[0].f[0], F(0x83EAFCu));  // 00132F11 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_00132F37;  // jnp (test ah, 0x44)
    Push(c, c.ecx);  // 00132F1E push ecx
    c.eax = c.esp;  // 00132F1F mov eax, esp
    W32(c.eax, c.esi);  // 00132F21 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x00132F28);  // 00132F23 call 0x0012BB80
    LoadSS(c, 0, R32(0x83EE48u));  // 00132F28 movss xmm0, dword ptr [0x0083EE48]
    c.esp = c.esp + 0x4u;  // 00132F30 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 00132F33 movss [eax], xmm0
loc_00132F37:
    c.edi = Pop(c);  // 00132F37 pop edi
    c.esi = Pop(c);  // 00132F38 pop esi
    c.esp = c.esp + 0x1Cu;  // 00132F39 add esp, 0x1C
    return Ret(c);  // 00132F3C ret
}

// apsActionAngleFromVelocity_Apply: a particle range's angle (byte offset +0x92 in each particle) set from its velocity (+0x97), projected on the two axes at 0x909960/0x909970 (through 0xa4d30 first when flag 2 of +0xae), through atan2 (0xa4ac0) scaled and offset by the values at 0x909980/0x909984; zero velocities are left; flag 0x20 of +0x84 hands the range to 0xa4460 (ret 0x18)
void apsActionAngleFromVelocity_Apply(X86Context& c) {
    uint32_t fl = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A4640 push ebp
    c.ebp = c.esp;  // 000A4641 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A4643 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000A4646 sub esp, 0x54
    c.eax = R32(c.ebp + 0x10u);  // 000A4649 mov eax, [ebp+0x10]
    ua = uint32_t(R8(c.eax + 0x84u)); ub = 0x20u;
    Push(c, c.ebx);  // 000A4653 push ebx
    Push(c, c.esi);  // 000A4654 push esi
    Push(c, c.edi);  // 000A4655 push edi
    if ((ua & ub) != 0) {  // 000A4656 jz 0x000A467A
        c.ecx = R32(c.ebp + 0x1Cu);  // 000A4658 mov ecx, [ebp+0x1C]
        c.edx = R32(c.ebp + 0x14u);  // 000A465B mov edx, [ebp+0x14]
        Push(c, c.ecx);  // 000A465E push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 000A465F mov ecx, [ebp+0x08]
        Push(c, c.edx);  // 000A4662 push edx
        Push(c, c.eax);  // 000A4663 push eax
        c.eax = R32(c.ebp + 0xCu);  // 000A4664 mov eax, [ebp+0x0C]
        Push(c, c.eax);  // 000A4667 push eax
        Push(c, c.ecx);  // 000A4668 push ecx
        CallAt(c, 0x000A4460, 0x000A466E);  // 000A4669 call 0x000A4460
        c.esp = c.esp + 0x14u;  // 000A466E add esp, 0x14
        c.edi = Pop(c);  // 000A4671 pop edi
        c.esi = Pop(c);  // 000A4672 pop esi
        c.ebx = Pop(c);  // 000A4673 pop ebx
        c.esp = c.ebp;  // 000A4674 mov esp, ebp
        c.ebp = Pop(c);  // 000A4676 pop ebp
        return Ret(c, 0x18);  // 000A4677 ret 0x18
    }
    ua = uint32_t(R8(c.eax + 0xAEu)); ub = 0x2u;
    c.edx = R32(c.eax + 0x88u);  // 000A4681 mov edx, [eax+0x88]
    LoadSS(c, 0, R32(0x909980u));  // 000A4687 movss xmm0, dword ptr [0x00909980]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED0Cu);  // 000A468F subss xmm0, [0x0083ED0C]
    c.edi = uint32_t(R8(c.eax + 0x97u));  // 000A4697 movzx edi, byte ptr [eax+0x97]
    c.ecx = uint32_t(R8(c.eax + 0x92u));  // 000A469E movzx ecx, byte ptr [eax+0x92]
    W32(c.esp + 0x18u, c.edx);  // 000A46A5 mov [esp+0x18], edx
    c.edx = R32(c.ebp + 0x8u);  // 000A46A9 mov edx, [ebp+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A46AC movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x909984u));  // 000A46B2 movss xmm0, dword ptr [0x00909984]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A46BA movss [esp+0x14], xmm0
    c.ebx = c.edx;  // 000A46C0 mov ebx, edx
    if ((ua & ub) == 0) goto loc_000A47BE;  // 000A46C2 jz 0x000A47BE
    if (c.edx == R32(c.ebp + 0xCu)) goto loc_000A4869;  // 000A46CB jz 0x000A4869
    c.eax = c.eax + 0x10u;  // 000A46D1 add eax, 0x10
    W32(c.esp + 0x1Cu, c.eax);  // 000A46D4 mov [esp+0x1C], eax
    c.esi = c.ecx + c.edx * 1;  // 000A46D8 lea esi, [ecx+edx*1]
    c.edi = c.edi - c.ecx;  // 000A46DB sub edi, ecx
    c.ecx = c.ecx;  // 000A46DD lea ecx, [ecx]
loc_000A46E0:
    c.ecx = R32(c.esp + 0x1Cu);  // 000A46E0 mov ecx, [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.edi + c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A46E4 movups xmm0, [edi+esi*1]
    c.eax = c.esp + 0x20u;  // 000A46E8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 000A46EC push eax
    Push(c, c.ecx);  // 000A46ED push ecx
    c.edx = c.esp + 0x58u;  // 000A46EE lea edx, [esp+0x58]
    Push(c, c.edx);  // 000A46F2 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A46F3 movaps [esp+0x2C], xmm0
    CallAt(c, 0x000A4D30, 0x000A46FD);  // 000A46F8 call 0x000A4D30
    c.ecx = R32(c.eax);  // 000A46FD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000A46FF mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 000A4702 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000A4706 mov ecx, [eax+0x08]
    W32(c.esp + 0x30u, c.edx);  // 000A4709 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0xCu);  // 000A470D mov edx, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 000A4710 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000A4714 mov [esp+0x38], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A4718 movaps xmm1, [esp+0x2C]
    c.xmm[0] = c.xmm[1];  // 000A471D movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909960u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A4720 mulps xmm0, [0x00909960]
    { uint32_t ea = (uint32_t)(0x909970u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A4727 mulps xmm1, [0x00909970]
    c.xmm[2] = c.xmm[0];  // 000A472E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A4731 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A4735 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A4738 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A473C addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4740 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4744 movaps [esp+0x4C], xmm0
    c.xmm[0] = c.xmm[1];  // 000A4749 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A474C movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A474F shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A4753 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A4757 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A475B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 000A475F movss xmm1, dword ptr [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 000A4765 add esp, 0x0C
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A4768 movaps [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 000A476D xorps xmm0, xmm0
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4770 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_000A4788;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 000A4779 movss xmm1, dword ptr [esp+0x30]
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A477F ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_000A47A4;  // jnp (test ah, 0x44)
loc_000A4788:
    c.eax = R32(c.esp + 0x30u);  // 000A4788 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x40u);  // 000A478C mov ecx, [esp+0x40]
    Push(c, c.eax);  // 000A4790 push eax
    Push(c, c.ecx);  // 000A4791 push ecx
    CallAt(c, 0x000A4AC0, 0x000A4797);  // 000A4792 call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A4797 fadd [esp+0x18]
    c.esp = c.esp + 0x8u;  // 000A479B add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A479E fmul [esp+0x14]
    FstpF(c, c.esi);  // 000A47A2 fstp [esi]
loc_000A47A4:
    c.eax = R32(c.esp + 0x18u);  // 000A47A4 mov eax, [esp+0x18]
    c.ebx = c.ebx + c.eax;  // 000A47A8 add ebx, eax
    c.esi = c.esi + c.eax;  // 000A47AA add esi, eax
    if (c.ebx != R32(c.ebp + 0xCu)) goto loc_000A46E0;  // 000A47AF jnz 0x000A46E0
    c.edi = Pop(c);  // 000A47B5 pop edi
    c.esi = Pop(c);  // 000A47B6 pop esi
    c.ebx = Pop(c);  // 000A47B7 pop ebx
    c.esp = c.ebp;  // 000A47B8 mov esp, ebp
    c.ebp = Pop(c);  // 000A47BA pop ebp
    return Ret(c, 0x18);  // 000A47BB ret 0x18
loc_000A47BE:
    if (c.edx == R32(c.ebp + 0xCu)) goto loc_000A4869;  // 000A47C1 jz 0x000A4869
    c.esi = c.ecx + c.edx * 1;  // 000A47C7 lea esi, [ecx+edx*1]
    c.edi = c.edi - c.ecx;  // 000A47CA sub edi, ecx
    c.esp = c.esp;  // 000A47CC lea esp, [esp]
loc_000A47D0:
    { uint32_t ea = (uint32_t)(c.esi + c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A47D0 movups xmm1, [esi+edi*1]
    c.xmm[0] = c.xmm[1];  // 000A47D4 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909960u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A47D7 mulps xmm0, [0x00909960]
    { uint32_t ea = (uint32_t)(0x909970u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000A47DE mulps xmm1, [0x00909970]
    c.xmm[2] = c.xmm[0];  // 000A47E5 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000A47E8 shufps xmm2, xmm0, 0xAA
    c.xmm[3] = c.xmm[0];  // 000A47EC movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 000A47EF shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 000A47F3 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A47F7 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A47FB movaps [esp+0x30], xmm0
    c.xmm[0] = c.xmm[1];  // 000A4800 movaps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000A4803 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000A4806 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000A480A shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 000A480E addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A4812 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 000A4816 movss xmm1, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A481C movaps [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 000A4821 xorps xmm0, xmm0
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4824 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (EvenParity(fl & 0x44u)) goto loc_000A483C;  // jp (test ah, 0x44)
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 000A482D movss xmm1, dword ptr [esp+0x40]
    fl = LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A4833 ucomiss
    SetHigh8(c.eax, fl);  // lahf
    if (!EvenParity(fl & 0x44u)) goto loc_000A4858;  // jnp (test ah, 0x44)
loc_000A483C:
    c.edx = R32(c.esp + 0x40u);  // 000A483C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x30u);  // 000A4840 mov eax, [esp+0x30]
    Push(c, c.edx);  // 000A4844 push edx
    Push(c, c.eax);  // 000A4845 push eax
    CallAt(c, 0x000A4AC0, 0x000A484B);  // 000A4846 call 0x000A4AC0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000A484B fadd [esp+0x18]
    c.esp = c.esp + 0x8u;  // 000A484F add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A4852 fmul [esp+0x14]
    FstpF(c, c.esi);  // 000A4856 fstp [esi]
loc_000A4858:
    c.eax = R32(c.esp + 0x18u);  // 000A4858 mov eax, [esp+0x18]
    c.ebx = c.ebx + c.eax;  // 000A485C add ebx, eax
    c.esi = c.esi + c.eax;  // 000A485E add esi, eax
    if (c.ebx != R32(c.ebp + 0xCu)) goto loc_000A47D0;  // 000A4863 jnz 0x000A47D0
loc_000A4869:
    c.edi = Pop(c);  // 000A4869 pop edi
    c.esi = Pop(c);  // 000A486A pop esi
    c.ebx = Pop(c);  // 000A486B pop ebx
    c.esp = c.ebp;  // 000A486C mov esp, ebp
    c.ebp = Pop(c);  // 000A486E pop ebp
    return Ret(c, 0x18);  // 000A486F ret 0x18
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(0009E660) { Fx_VectorAt10IsZero(ctx); }
DECOMP_FUNC(000A4640) { apsActionAngleFromVelocity_Apply(ctx); }
DECOMP_FUNC(00132DA0) { ScrNative_ApproachField_7355C08(ctx); }
DECOMP_FUNC(001844A0) { Anim_WrapAngleDegrees(ctx); }
DECOMP_FUNC(00184520) { Anim_SplitAngleIntoAxes(ctx); }
DECOMP_FUNC(00184A20) { Anim_AngleToDirectionHash(ctx); }
DECOMP_FUNC(00198BF0) { Anim_HasFloat_807116C4(ctx); }
DECOMP_FUNC(0019D3D0) { Anim_IsFieldBeyondDistance(ctx); }
DECOMP_FUNC(001A1CE0) { Anim_YawDeltaToTarget(ctx); }
DECOMP_FUNC(002FF1A0) { GScr_EntityDamageFromPoint(ctx); }
DECOMP_FUNC(00302A80) { GScr_EntityPushFromPoint(ctx); }
DECOMP_FUNC(00316B70) { UIPanel_ScaleItemsAbout(ctx); }
