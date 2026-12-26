// cgame/cg_view: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_UpdateGunKick (00276DD0)
// the gun kick's springs (angles 0x00972f94, velocities 0x00972f88) stepped in pieces of at most 5 ms of the frame:
// pushed back towards 0 (harder while zoomed in with an aim weapon), slowed when moving back, stopped at 0 when they
// cross it and held to the kick's largest angle
void CG_UpdateGunKick(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00276DD0 push ecx
    c.edx = R32(0x972534u);  // 00276DD1 mov edx, [0x00972534]
    if (int32_t(c.edx) <= 0) goto loc_00276F3E;  // 00276DD9 jle 0x00276F3E
    c.xmm[2] = X86Xmm{};  // 00276DDF xorps xmm2, xmm2
    LoadSS(c, 5, R32(0x83EB34u));  // 00276DE2 movss xmm5, dword ptr [0x0083EB34]
    LoadSS(c, 6, R32(0x83EB20u));  // 00276DEA movss xmm6, dword ptr [0x0083EB20]
    LoadSS(c, 7, R32(0x83EB24u));  // 00276DF2 movss xmm7, dword ptr [0x0083EB24]
    LoadSS(c, 4, R32(0x83ED18u));  // 00276DFA movss xmm4, dword ptr [0x0083ED18]
loc_00276E02:
    ua = c.edx; ub = 0x5u;
    c.eax = 0x5u;  // 00276E05 mov eax, 0x05
    if (int32_t(ua) <= int32_t(ub)) {  // 00276E0A jnle 0x00276E0E
        c.eax = c.edx;  // 00276E0C mov eax, edx
    }
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 00276E0E cvtsi2ss xmm3, eax
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EB4Cu));  // 00276E12 mulss xmm3, [0x0083EB4C]
    c.ecx = 0x972F94u;  // 00276E1A mov ecx, 0x972F94
loc_00276E20:
    LoadSS(c, 0, R32(c.ecx - 0xCu));  // 00276E20 movss xmm0, dword ptr [ecx-0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(c.ecx));  // 00276E28 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00276E2C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00276E30 jp 0x00276E41
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00276E35 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276F24;  // 00276E39 jnp 0x00276F24
        goto loc_00276E4A;  // 00276E3F jmp 0x00276E4A
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00276E44 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00276EA5;  // 00276E48 jnp 0x00276EA5
loc_00276E4A:
    LoadSS(c, 0, R32(c.ecx));  // 00276E4A movss xmm0, dword ptr [ecx]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[1] = c.xmm[5];  // 00276E51 movaps xmm1, xmm5
    if (!(fa > fb)) {  // 00276E54 jnbe 0x00276E59
        c.xmm[1] = c.xmm[6];  // 00276E56 movaps xmm1, xmm6
    }
    c.eax = R32(0x9725D0u);  // 00276E59 mov eax, [0x009725D0]
    if (c.eax != 0) {  // 00276E60 jz 0x00276E90
        LoadSS(c, 0, R32(0x9725D8u));  // 00276E62 movss xmm0, dword ptr [0x009725D8]
        fa = c.xmm[0].f[0]; fb = c.xmm[7].f[0];
        c.eax = R32(0x972ACCu);  // 00276E6D mov eax, [0x00972ACC]
        if (fa > fb) {  // 00276E72 jbe 0x00276E82
            LoadSS(c, 0, R32(c.eax + 0x7ACu));  // 00276E74 movss xmm0, dword ptr [eax+0x7AC]
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276E7C mulss xmm0, xmm1
            goto loc_00276E97;  // 00276E80 jmp 0x00276E97
        }
        LoadSS(c, 0, R32(c.eax + 0x7F4u));  // 00276E82 movss xmm0, dword ptr [eax+0x7F4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276E8A mulss xmm0, xmm1
        goto loc_00276E97;  // 00276E8E jmp 0x00276E97
    }
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00276E90 mulss xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 00276E94 movaps xmm0, xmm1
loc_00276E97:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00276E97 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx - 0xCu));  // 00276E9B addss xmm0, [ecx-0x0C]
    W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 00276EA0 movss [ecx-0x0C], xmm0
loc_00276EA5:
    LoadSS(c, 0, R32(c.ecx - 0xCu));  // 00276EA5 movss xmm0, dword ptr [ecx-0x0C]
    LoadSS(c, 1, R32(c.ecx));  // 00276EAA movss xmm1, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00276EAE mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00276EB2 mulss xmm1, xmm0
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 00276EB9 jbe 0x00276EC3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED14u));  // 00276EBB mulss xmm0, [0x0083ED14]
    }
    LoadSS(c, 1, R32(c.ecx));  // 00276EC3 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00276EC7 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00276ECB movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276ECF mulss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) {  // 00276ED6 jb 0x00276F1B
        c.xmm[0] = c.xmm[1];  // 00276ED8 movaps xmm0, xmm1
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00276EDE lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(c.esp, c.xmm[0].u[0]);  // 00276EE2 movss [esp], xmm0
        W32(c.ecx, c.xmm[1].u[0]);  // 00276EE7 movss [ecx], xmm1
        if (!EvenParity(ua & ub)) goto loc_00276F1F;  // 00276EEB jnp 0x00276F1F
        x87_push(c, double(F(c.esp)));  // 00276EED fld [esp]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00276EF0 fabs
        x87_push(c, double(F(0x83EB98u)));  // 00276EF2 fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00276EF8 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00276EFA fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00276EFC fstp st0
        if (!(da > db)) goto loc_00276F24;  // 00276EFE jbe 0x00276F24
        fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
        LoadSS(c, 0, R32(0x83EB98u));  // 00276F03 movss xmm0, dword ptr [0x0083EB98]
        if (!(fa > fb)) {  // 00276F0B jnbe 0x00276F15
            LoadSS(c, 0, R32(0x83ED10u));  // 00276F0D movss xmm0, dword ptr [0x0083ED10]
        }
        W32(c.ecx, c.xmm[0].u[0]);  // 00276F15 movss [ecx], xmm0
        goto loc_00276F1F;  // 00276F19 jmp 0x00276F1F
    }
    W32(c.ecx, c.xmm[2].u[0]);  // 00276F1B movss [ecx], xmm2
loc_00276F1F:
    W32(c.ecx - 0xCu, c.xmm[2].u[0]);  // 00276F1F movss [ecx-0x0C], xmm2
loc_00276F24:
    c.ecx = c.ecx + 0x4u;  // 00276F24 add ecx, 0x04
    if (int32_t(c.ecx) < int32_t(0x972FA0u)) goto loc_00276E20;  // 00276F2D jl 0x00276E20
    c.edx = c.edx - 0x5u;  // 00276F33 sub edx, 0x05
    if (int32_t(c.edx) > 0) goto loc_00276E02;  // 00276F38 jnle 0x00276E02
loc_00276F3E:
    c.ecx = Pop(c);  // 00276F3E pop ecx
    return Ret(c);  // 00276F3F ret
}

// CG_StoreGunOffsetFromView (00278350)
// with an aim weapon, how far the gun's origin is from the view's (0x00972bb0) times the zoom, kept at 0x00972fa8
void CG_StoreGunOffsetFromView(X86Context& c) {
    c.edx = R32(0x95F4D8u);  // 00278350 mov edx, [0x0095F4D8]
    c.eax = R32(0x9725D0u);  // 00278356 mov eax, [0x009725D0]
    c.eax = R32(c.edx + c.eax * 4);  // 0027835B mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x6DCu);  // 0027835E mov edx, [eax+0x6DC]
    if (c.edx != 0) {  // 00278366 jz 0x002783E0
        LoadSS(c, 0, R32(0x9725D8u));  // 00278368 movss xmm0, dword ptr [0x009725D8]
        c.xmm[1] = X86Xmm{};  // 00278370 xorps xmm1, xmm1
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00278376 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027837A jnp 0x002783C7
            LoadSS(c, 1, R32(c.ecx));  // 0027837C movss xmm1, dword ptr [ecx]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x972BB0u);  // 00278380 subss xmm1, [0x00972BB0]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00278388 mulss xmm1, xmm0
            W32(0x972FA8u, c.xmm[1].u[0]);  // 0027838C movss [0x00972FA8], xmm1
            LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00278394 movss xmm1, dword ptr [ecx+0x04]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x972BB4u);  // 00278399 subss xmm1, [0x00972BB4]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002783A1 mulss xmm1, xmm0
            W32(0x972FACu, c.xmm[1].u[0]);  // 002783A5 movss [0x00972FAC], xmm1
            LoadSS(c, 1, R32(c.ecx + 0x8u));  // 002783AD movss xmm1, dword ptr [ecx+0x08]
            c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x972BB8u);  // 002783B2 subss xmm1, [0x00972BB8]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002783BA mulss xmm1, xmm0
            W32(0x972FB0u, c.xmm[1].u[0]);  // 002783BE movss [0x00972FB0], xmm1
            return Ret(c);  // 002783C6 ret
        }
        W32(0x972FA8u, c.xmm[1].u[0]);  // 002783C7 movss [0x00972FA8], xmm1
        W32(0x972FACu, c.xmm[1].u[0]);  // 002783CF movss [0x00972FAC], xmm1
        W32(0x972FB0u, c.xmm[1].u[0]);  // 002783D7 movss [0x00972FB0], xmm1
        return Ret(c);  // 002783DF ret
    }
    c.xmm[0] = X86Xmm{};  // 002783E0 xorps xmm0, xmm0
    W32(0x972FA8u, c.xmm[0].u[0]);  // 002783E3 movss [0x00972FA8], xmm0
    W32(0x972FACu, c.xmm[0].u[0]);  // 002783EB movss [0x00972FAC], xmm0
    W32(0x972FB0u, c.xmm[0].u[0]);  // 002783F3 movss [0x00972FB0], xmm0
    return Ret(c);  // 002783FB ret
}

// CG_UpdateWeaponLag (00278400)
// with an aim weapon, the weapon's lag spring (angles 0x00972fb4, velocities 0x00972fc0, pitch and yaw) stepped in
// pieces of at most 5 ms, its constants blended between hip (+0x7d4..) and zoomed (+0x78c..) by the zoom; the
// spring's angles are added to angles
void CG_UpdateWeaponLag(X86Context& c) {
    bool fj = false;
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(0x9725D0u);  // 00278400 mov eax, [0x009725D0]
    c.ecx = R32(0x95F4D8u);  // 00278405 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 0027840B mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x6DCu);  // 0027840E mov eax, [edx+0x6DC]
    LoadSS(c, 0, R32(0x9725D8u));  // 00278414 movss xmm0, dword ptr [0x009725D8]
    c.esp = c.esp - 0xCu;  // 0027841C sub esp, 0x0C
    if (c.eax == 0) goto loc_00278775;  // 00278421 jz 0x00278775
    c.eax = R32(0x972ACCu);  // 00278427 mov eax, [0x00972ACC]
    LoadSS(c, 1, R32(c.eax + 0x78Cu));  // 0027842C movss xmm1, dword ptr [eax+0x78C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x7D4u);  // 00278434 subss xmm1, [eax+0x7D4]
    LoadSS(c, 6, R32(c.eax + 0x798u));  // 0027843C movss xmm6, dword ptr [eax+0x798]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(c.eax + 0x7E0u);  // 00278444 subss xmm6, [eax+0x7E0]
    c.ecx = R32(0x972534u);  // 0027844C mov ecx, [0x00972534]
    ua = c.ecx;
    LoadSS(c, 7, R32(0x972FB4u));  // 00278454 movss xmm7, dword ptr [0x00972FB4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027845C mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x7D4u));  // 00278460 addss xmm1, [eax+0x7D4]
    W32(c.esp, c.xmm[1].u[0]);  // 00278468 movss [esp], xmm1
    LoadSS(c, 1, R32(c.eax + 0x790u));  // 0027846D movss xmm1, dword ptr [eax+0x790]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x7D8u);  // 00278475 subss xmm1, [eax+0x7D8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027847D mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x7D8u));  // 00278481 addss xmm1, [eax+0x7D8]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00278489 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x794u));  // 0027848F movss xmm1, dword ptr [eax+0x794]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x7DCu);  // 00278497 subss xmm1, [eax+0x7DC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027849F mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x7DCu));  // 002784A3 addss xmm1, [eax+0x7DC]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002784AB mulss xmm6, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], F(c.eax + 0x7E0u));  // 002784AF addss xmm6, [eax+0x7E0]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002784B7 movss [esp+0x04], xmm1
    if (int32_t(ua) <= 0) goto loc_00278745;  // 002784BD jle 0x00278745
    c.xmm[0] = X86Xmm{};  // 002784C3 xorps xmm0, xmm0
    LoadSS(c, 3, R32(0x972FC4u));  // 002784C6 movss xmm3, dword ptr [0x00972FC4]
    LoadSS(c, 1, R32(0x972FC0u));  // 002784CE movss xmm1, dword ptr [0x00972FC0]
loc_002784D6:
    if (int32_t(c.ecx) > int32_t(0x5u)) {  // 002784D9 jle 0x002784E4
        c.edx = 0x5u;  // 002784DB mov edx, 0x05
        c.ecx = c.ecx - c.edx;  // 002784E0 sub ecx, edx
        goto loc_002784E8;  // 002784E2 jmp 0x002784E8
    }
    c.edx = c.ecx;  // 002784E4 mov edx, ecx
    c.ecx = 0u;  // 002784E6 xor ecx, ecx
loc_002784E8:
    x87_push(c, double(F(0x972FB4u)));  // 002784E8 fld [0x00972FB4]
    LoadSS(c, 5, R32(c.eax + 0x690u));  // 002784EE movss xmm5, dword ptr [eax+0x690]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002784F6 fabs
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 002784F8 cvtsi2ss xmm2, edx
    x87_push(c, double(F(0x83EC24u)));  // 002784FC fld [0x0083EC24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB4Cu));  // 00278502 mulss xmm2, [0x0083EB4C]
    c.edx = 0u;  // 0027850A xor edx, edx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027850C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027850E fstp st0
    if (!(da > db)) goto loc_0027853E;  // 00278510 jbe 0x0027853E
    x87_push(c, double(F(0x972FC0u)));  // 00278512 fld [0x00972FC0]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00278518 fabs
    x87_push(c, double(F(0x83EB20u)));  // 0027851A fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00278520 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00278522 fstp st0
    if (!(da > db)) goto loc_0027853E;  // 00278524 jbe 0x0027853E
    c.xmm[7] = c.xmm[0];  // 00278526 movaps xmm7, xmm0
    W32(0x972FB4u, c.xmm[7].u[0]);  // 00278529 movss [0x00972FB4], xmm7
    c.xmm[1] = c.xmm[0];  // 00278531 movaps xmm1, xmm0
    c.edx = 0x1u;  // 00278534 mov edx, 0x01
    goto loc_0027860E;  // 00278539 jmp 0x0027860E
loc_0027853E:
    c.xmm[4] = c.xmm[1];  // 0027853E movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00278541 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 00278545 addss xmm4, xmm7
    c.xmm[7] = c.xmm[4];  // 00278549 movaps xmm7, xmm4
    fa = c.xmm[7].f[0]; fb = c.xmm[5].f[0];
    W32(0x972FB4u, c.xmm[7].u[0]);  // 0027854F movss [0x00972FB4], xmm7
    if (fa > fb) {  // 00278557 jbe 0x00278561
        c.xmm[7] = c.xmm[5];  // 00278559 movaps xmm7, xmm5
        fj = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 0027855C comiss xmm1, xmm0
        goto loc_00278573;  // 0027855F jmp 0x00278573
    }
    c.xmm[4] = c.xmm[0];  // 00278561 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 00278564 subss xmm4, xmm5
    if (!(c.xmm[4].f[0] > c.xmm[7].f[0])) goto loc_00278580;  // 0027856B jbe 0x00278580
    c.xmm[7] = c.xmm[4];  // 0027856D movaps xmm7, xmm4
    fj = !(c.xmm[0].f[0] > c.xmm[1].f[0]);  // 00278570 comiss xmm0, xmm1
loc_00278573:
    W32(0x972FB4u, c.xmm[7].u[0]);  // 00278573 movss [0x00972FB4], xmm7
    if (fj) goto loc_00278580;  // 0027857B jbe 0x00278580
    c.xmm[1] = c.xmm[0];  // 0027857D movaps xmm1, xmm0
loc_00278580:
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 00278583 jbe 0x00278593
        c.xmm[4] = c.xmm[2];  // 00278585 movaps xmm4, xmm2
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 00278588 mulss xmm4, [esp]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0027858D subss xmm1, xmm4
        goto loc_002785A7;  // 00278591 jmp 0x002785A7
    }
    if (!(c.xmm[0].f[0] > c.xmm[7].f[0])) goto loc_002785A7;  // 00278596 jbe 0x002785A7
    c.xmm[4] = c.xmm[2];  // 00278598 movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 0027859B mulss xmm4, [esp]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002785A0 addss xmm4, xmm1
    c.xmm[1] = c.xmm[4];  // 002785A4 movaps xmm1, xmm4
loc_002785A7:
    c.xmm[4] = c.xmm[1];  // 002785A7 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002785AA mulss xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x4u));  // 002785AE mulss xmm4, [esp+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002785B4 subss xmm1, xmm4
    c.xmm[4] = c.xmm[1];  // 002785B8 movaps xmm4, xmm1
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = c.xmm[2];  // 002785BE movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002785C1 mulss xmm1, xmm6
    if (fa > fb) {  // 002785C5 jbe 0x002785D3
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002785C7 subss xmm4, xmm1
        c.xmm[1] = c.xmm[4];  // 002785CB movaps xmm1, xmm4
        fj = !(c.xmm[0].f[0] > c.xmm[1].f[0]);  // 002785CE comiss xmm0, xmm1
        goto loc_002785DA;  // 002785D1 jmp 0x002785DA
    }
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002785D3 addss xmm1, xmm4
    fj = !(c.xmm[1].f[0] > c.xmm[0].f[0]);  // 002785D7 comiss xmm1, xmm0
loc_002785DA:
    W32(0x972FC0u, c.xmm[1].u[0]);  // 002785DA movss [0x00972FC0], xmm1
    if (fj) goto loc_002785EF;  // 002785E2 jbe 0x002785EF
    c.xmm[1] = c.xmm[0];  // 002785E4 movaps xmm1, xmm0
    W32(0x972FC0u, c.xmm[1].u[0]);  // 002785E7 movss [0x00972FC0], xmm1
loc_002785EF:
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 002785EF movss xmm5, dword ptr [esp+0x08]
    if (c.xmm[1].f[0] > c.xmm[5].f[0]) {  // 002785F8 jbe 0x002785FF
        c.xmm[1] = c.xmm[5];  // 002785FA movaps xmm1, xmm5
        goto loc_0027860E;  // 002785FD jmp 0x0027860E
    }
    c.xmm[4] = c.xmm[0];  // 002785FF movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 00278602 subss xmm4, xmm5
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_00278616;  // 00278609 jbe 0x00278616
    c.xmm[1] = c.xmm[4];  // 0027860B movaps xmm1, xmm4
loc_0027860E:
    W32(0x972FC0u, c.xmm[1].u[0]);  // 0027860E movss [0x00972FC0], xmm1
loc_00278616:
    x87_push(c, double(F(0x972FB8u)));  // 00278616 fld [0x00972FB8]
    LoadSS(c, 5, R32(c.eax + 0x694u));  // 0027861C movss xmm5, dword ptr [eax+0x694]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00278624 fabs
    x87_push(c, double(F(0x83EC24u)));  // 00278626 fld [0x0083EC24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027862C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027862E fstp st0
    if (!(da > db)) goto loc_00278666;  // 00278630 jbe 0x00278666
    x87_push(c, double(F(0x972FC4u)));  // 00278632 fld [0x00972FC4]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00278638 fabs
    x87_push(c, double(F(0x83EB20u)));  // 0027863A fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00278640 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00278642 fstp st0
    if (!(da > db)) goto loc_00278666;  // 00278644 jbe 0x00278666
    ua = c.edx;
    c.xmm[3] = c.xmm[0];  // 00278648 movaps xmm3, xmm0
    W32(0x972FB8u, c.xmm[0].u[0]);  // 0027864B movss [0x00972FB8], xmm0
    W32(0x972FC4u, c.xmm[3].u[0]);  // 00278653 movss [0x00972FC4], xmm3
    if (ua != 0) goto loc_00278745;  // 0027865B jnz 0x00278745
    goto loc_0027873D;  // 00278661 jmp 0x0027873D
loc_00278666:
    c.xmm[4] = c.xmm[3];  // 00278666 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00278669 mulss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x972FB8u));  // 0027866D addss xmm4, [0x00972FB8]
    c.xmm[7] = c.xmm[4];  // 00278675 movaps xmm7, xmm4
    fa = c.xmm[7].f[0]; fb = c.xmm[5].f[0];
    W32(0x972FB8u, c.xmm[7].u[0]);  // 0027867B movss [0x00972FB8], xmm7
    if (fa > fb) {  // 00278683 jbe 0x00278692
        W32(0x972FB8u, c.xmm[5].u[0]);  // 00278685 movss [0x00972FB8], xmm5
        fj = !(c.xmm[3].f[0] > c.xmm[0].f[0]);  // 0027868D comiss xmm3, xmm0
        goto loc_002786A9;  // 00278690 jmp 0x002786A9
    }
    c.xmm[4] = c.xmm[0];  // 00278692 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 00278695 subss xmm4, xmm5
    if (!(c.xmm[4].f[0] > c.xmm[7].f[0])) goto loc_002786B6;  // 0027869C jbe 0x002786B6
    W32(0x972FB8u, c.xmm[4].u[0]);  // 0027869E movss [0x00972FB8], xmm4
    fj = !(c.xmm[0].f[0] > c.xmm[3].f[0]);  // 002786A6 comiss xmm0, xmm3
loc_002786A9:
    if (fj) goto loc_002786AE;  // 002786A9 jbe 0x002786AE
    c.xmm[3] = c.xmm[0];  // 002786AB movaps xmm3, xmm0
loc_002786AE:
    LoadSS(c, 7, R32(0x972FB8u));  // 002786AE movss xmm7, dword ptr [0x00972FB8]
loc_002786B6:
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 002786B9 jbe 0x002786C9
        c.xmm[4] = c.xmm[2];  // 002786BB movaps xmm4, xmm2
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 002786BE mulss xmm4, [esp]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002786C3 subss xmm3, xmm4
        goto loc_002786DD;  // 002786C7 jmp 0x002786DD
    }
    if (!(c.xmm[0].f[0] > c.xmm[7].f[0])) goto loc_002786DD;  // 002786CC jbe 0x002786DD
    c.xmm[4] = c.xmm[2];  // 002786CE movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp));  // 002786D1 mulss xmm4, [esp]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002786D6 addss xmm4, xmm3
    c.xmm[3] = c.xmm[4];  // 002786DA movaps xmm3, xmm4
loc_002786DD:
    c.xmm[4] = c.xmm[3];  // 002786DD movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002786E0 mulss xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x4u));  // 002786E4 mulss xmm4, [esp+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002786EA subss xmm3, xmm4
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002786F1 mulss xmm2, xmm6
    if (fa > fb) {  // 002786F5 jbe 0x00278700
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002786F7 subss xmm3, xmm2
        fj = !(c.xmm[0].f[0] > c.xmm[3].f[0]);  // 002786FB comiss xmm0, xmm3
        goto loc_0027870A;  // 002786FE jmp 0x0027870A
    }
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00278700 addss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 00278704 movaps xmm3, xmm2
    fj = !(c.xmm[3].f[0] > c.xmm[0].f[0]);  // 00278707 comiss xmm3, xmm0
loc_0027870A:
    W32(0x972FC4u, c.xmm[3].u[0]);  // 0027870A movss [0x00972FC4], xmm3
    if (fj) goto loc_0027871F;  // 00278712 jbe 0x0027871F
    c.xmm[3] = c.xmm[0];  // 00278714 movaps xmm3, xmm0
    W32(0x972FC4u, c.xmm[3].u[0]);  // 00278717 movss [0x00972FC4], xmm3
loc_0027871F:
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0027871F movss xmm4, dword ptr [esp+0x08]
    if (!(c.xmm[3].f[0] > c.xmm[4].f[0])) goto loc_00278779;  // 00278728 jbe 0x00278779
    c.xmm[3] = c.xmm[4];  // 0027872A movaps xmm3, xmm4
loc_0027872D:
    W32(0x972FC4u, c.xmm[3].u[0]);  // 0027872D movss [0x00972FC4], xmm3
loc_00278735:
    LoadSS(c, 7, R32(0x972FB4u));  // 00278735 movss xmm7, dword ptr [0x00972FB4]
loc_0027873D:
    if (int32_t(c.ecx) > 0) goto loc_002784D6;  // 0027873F jnle 0x002784D6
loc_00278745:
    LoadSS(c, 0, R32(c.esi));  // 00278745 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00278749 addss xmm0, xmm7
    W32(c.esi, c.xmm[0].u[0]);  // 0027874D movss [esi], xmm0
    LoadSS(c, 0, R32(0x972FB8u));  // 00278751 movss xmm0, dword ptr [0x00972FB8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x4u));  // 00278759 addss xmm0, [esi+0x04]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0027875E movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(0x972FBCu));  // 00278763 movss xmm0, dword ptr [0x00972FBC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x8u));  // 0027876B addss xmm0, [esi+0x08]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00278770 movss [esi+0x08], xmm0
loc_00278775:
    c.esp = c.esp + 0xCu;  // 00278775 add esp, 0x0C
    return Ret(c);  // 00278778 ret
loc_00278779:
    c.xmm[2] = c.xmm[0];  // 00278779 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0027877C subss xmm2, xmm4
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_00278735;  // 00278783 jbe 0x00278735
    c.xmm[3] = c.xmm[2];  // 00278785 movaps xmm3, xmm2
    goto loc_0027872D;  // 00278788 jmp 0x0027872D
}

// CG_AddAdsGunOffset (00278790)
// with an aim weapon, the gun's pitch while aiming (weapon +0x770 times the zoom; 0x00972a70 the last zoom, and
// 0x00972a74 whether it was zooming in, set again at each end of the zoom), plus CG_CalcGunRotOffset; kept at
// 0x00972aa4 and added to angles
void CG_AddAdsGunOffset(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00278790 sub esp, 0x0C
    c.eax = R32(0x9725D0u);  // 00278793 mov eax, [0x009725D0]
    c.ecx = R32(0x95F4D8u);  // 00278798 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 0027879E mov edx, [ecx+eax*4]
    c.xmm[2] = X86Xmm{};  // 002787A1 xorps xmm2, xmm2
    c.eax = R32(c.edx + 0x6DCu);  // 002787A4 mov eax, [edx+0x6DC]
    ua = c.eax;
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002787AC movss [esp+0x08], xmm2
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002787B2 movss [esp+0x04], xmm2
    W32(c.esp, c.xmm[2].u[0]);  // 002787B8 movss [esp], xmm2
    if (ua == 0) goto loc_0027884A;  // 002787BD jz 0x0027884A
    LoadSS(c, 1, R32(0x9725D8u));  // 002787C3 movss xmm1, dword ptr [0x009725D8]
    LoadSS(c, 3, R32(0x83EB20u));  // 002787CB movss xmm3, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 002787D6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027882C;  // 002787DA jnp 0x0027882C
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002787DF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027882C;  // 002787E3 jnp 0x0027882C
    LoadSS(c, 0, R32(0x972A70u));  // 002787E5 movss xmm0, dword ptr [0x00972A70]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002787F0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002787F4 jnp 0x00278806
        if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002787F9 jb 0x00278802
            c.ecx = 0x1u;  // 002787FB mov ecx, 0x01
            goto loc_0027880C;  // 00278800 jmp 0x0027880C
        }
        c.ecx = 0u;  // 00278802 xor ecx, ecx
        goto loc_0027880C;  // 00278804 jmp 0x0027880C
    }
    c.ecx = R32(0x972A74u);  // 00278806 mov ecx, [0x00972A74]
loc_0027880C:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 0027880F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00278813 jnp 0x0027881E
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00278818 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027882C;  // 0027881C jp 0x0027882C
    }
    W32(0x972A74u, c.ecx);  // 0027881E mov [0x00972A74], ecx
    W32(0x972A78u, c.xmm[2].u[0]);  // 00278824 movss [0x00972A78], xmm2
loc_0027882C:
    c.eax = R32(0x972ACCu);  // 0027882C mov eax, [0x00972ACC]
    W32(0x972A70u, c.xmm[1].u[0]);  // 00278831 movss [0x00972A70], xmm1
    LoadSS(c, 0, R32(c.eax + 0x770u));  // 00278839 movss xmm0, dword ptr [eax+0x770]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00278841 mulss xmm0, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 00278845 movss [esp], xmm0
loc_0027884A:
    Push(c, c.esi);  // 0027884A push esi
    c.esi = c.esp + 0x4u;  // 0027884B lea esi, [esp+0x04]
    CallAt(c, 0x00275040, 0x00278854);  // 0027884F call 0x00275040
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00278854 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0027885A movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00278860 movss xmm2, dword ptr [esp+0x0C]
    W32(0x972AA4u, c.xmm[0].u[0]);  // 00278866 movss [0x00972AA4], xmm0
    W32(0x972AA8u, c.xmm[1].u[0]);  // 0027886E movss [0x00972AA8], xmm1
    W32(0x972AACu, c.xmm[2].u[0]);  // 00278876 movss [0x00972AAC], xmm2
    LoadSS(c, 3, R32(c.edi));  // 0027887E movss xmm3, dword ptr [edi]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00278882 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00278886 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027888B addss xmm0, xmm1
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 0027888F movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00278894 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00278899 addss xmm0, xmm2
    W32(c.edi, c.xmm[3].u[0]);  // 0027889D movss [edi], xmm3
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002788A1 movss [edi+0x08], xmm0
    c.esi = Pop(c);  // 002788A6 pop esi
    c.esp = c.esp + 0xCu;  // 002788A7 add esp, 0x0C
    return Ret(c);  // 002788AA ret
}

// CG_AddWeaponIdleSway (002788B0)
// the weapon's idle sway: three sine waves of the time added to angles, their size the weapon's (+0x684, or blended
// to +0x680 by the zoom with an aim weapon) times the stance's scale (0x00972ab0, moving towards +0x688 crouched,
// +0x68c prone, else 1)
void CG_AddWeaponIdleSway(X86Context& c) {
    bool fj = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002788B0 push ecx
    c.ecx = R32(0x95F4D8u);  // 002788B1 mov ecx, [0x0095F4D8]
    c.eax = R32(0x9725D0u);  // 002788B7 mov eax, [0x009725D0]
    c.eax = R32(c.ecx + c.eax * 4);  // 002788BC mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x6DCu);  // 002788BF mov ecx, [eax+0x6DC]
    ua = c.ecx;
    c.ecx = R32(0x972ACCu);  // 002788C7 mov ecx, [0x00972ACC]
    if (ua != 0) {  // 002788CD jz 0x002788F1
        LoadSS(c, 0, R32(c.ecx + 0x680u));  // 002788CF movss xmm0, dword ptr [ecx+0x680]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x684u);  // 002788D7 subss xmm0, [ecx+0x684]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x9725D8u));  // 002788DF mulss xmm0, [0x009725D8]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x684u));  // 002788E7 addss xmm0, [ecx+0x684]
        goto loc_00278910;  // 002788EF jmp 0x00278910
    }
    LoadSS(c, 0, R32(c.ecx + 0x684u));  // 002788F1 movss xmm0, dword ptr [ecx+0x684]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00278900 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00278904 jnp 0x00278908
        goto loc_00278910;  // 00278906 jmp 0x00278910
    }
    LoadSS(c, 0, R32(0x83EE48u));  // 00278908 movss xmm0, dword ptr [0x0083EE48]
loc_00278910:
    SetLow8(c.eax, uint32_t(R8(0x97257Cu)));  // 00278910 mov al, byte ptr [0x0097257C]
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esp, c.xmm[0].u[0]);  // 00278917 movss [esp], xmm0
    if ((ua & ub) != 0) {  // 0027891C jz 0x00278928
        LoadSS(c, 2, R32(c.ecx + 0x68Cu));  // 0027891E movss xmm2, dword ptr [ecx+0x68C]
        goto loc_0027893E;  // 00278926 jmp 0x0027893E
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 0027892A jz 0x00278936
        LoadSS(c, 2, R32(c.ecx + 0x688u));  // 0027892C movss xmm2, dword ptr [ecx+0x688]
        goto loc_0027893E;  // 00278934 jmp 0x0027893E
    }
    LoadSS(c, 2, R32(0x83EB20u));  // 00278936 movss xmm2, dword ptr [0x0083EB20]
loc_0027893E:
    LoadSS(c, 1, R32(0x972AB0u));  // 0027893E movss xmm1, dword ptr [0x00972AB0]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00278949 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0027898E;  // 0027894D jnp 0x0027898E
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 00278952 cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE44u));  // 0027895A mulss xmm0, [0x0083EE44]
    if (fa > fb) {  // 00278962 jbe 0x00278975
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00278964 addss xmm0, xmm1
        W32(0x972AB0u, c.xmm[0].u[0]);  // 00278968 movss [0x00972AB0], xmm0
        fj = !(c.xmm[0].f[0] > c.xmm[2].f[0]);  // 00278970 comiss xmm0, xmm2
        goto loc_00278984;  // 00278973 jmp 0x00278984
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00278975 subss xmm1, xmm0
    W32(0x972AB0u, c.xmm[1].u[0]);  // 00278979 movss [0x00972AB0], xmm1
    fj = !(c.xmm[2].f[0] > c.xmm[1].f[0]);  // 00278981 comiss xmm2, xmm1
loc_00278984:
    if (fj) goto loc_0027898E;  // 00278984 jbe 0x0027898E
    W32(0x972AB0u, c.xmm[2].u[0]);  // 00278986 movss [0x00972AB0], xmm2
loc_0027898E:
    x87_push(c, double(F(0x972AB0u)));  // 0027898E fld [0x00972AB0]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00278994 fmul [esp]
    { uint32_t ea = (uint32_t)(0x97253Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00278997 fild [0x0097253C]
    { uint32_t ea = (uint32_t)(0x83EE44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027899D fmul [0x0083EE44]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 002789A3 fsin
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002789A5 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83ED7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789A7 fmul [0x0083ED7C]
    { uint32_t ea = (uint32_t)(c.edx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789AD fadd [edx+0x08]
    FstpF(c, c.edx + 0x8u);  // 002789B0 fstp [edx+0x08]
    { uint32_t ea = (uint32_t)(0x97253Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002789B3 fild [0x0097253C]
    { uint32_t ea = (uint32_t)(0x83EE40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789B9 fmul [0x0083EE40]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 002789BF fsin
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002789C1 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789C3 fmul [0x0083EB94]
    { uint32_t ea = (uint32_t)(c.edx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789C9 fadd [edx+0x04]
    FstpF(c, c.edx + 0x4u);  // 002789CC fstp [edx+0x04]
    { uint32_t ea = (uint32_t)(0x97253Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002789CF fild [0x0097253C]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789D5 fmul [0x0083EB4C]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 002789DB fsin
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002789DD fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB94u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789DF fmul [0x0083EB94]
    { uint32_t ea = (uint32_t)(c.edx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002789E5 fadd [edx]
    FstpF(c, c.edx);  // 002789E7 fstp [edx]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002789E9 fstp st0
    c.ecx = Pop(c);  // 002789EB pop ecx
    return Ret(c);  // 002789EC ret
}

// CG_TiltViewAxis (00278FA0)
// the view axis (0x00972bc0, 3 rows) tilted by the shell shock's tilt (0x00973a5c sideways, 0x00973a60 up): a frame
// built from the direction (1, x, y) and the up axis, turned into the view's axis
void CG_TiltViewAxis(X86Context& c) {
    double da = 0, db = 0;
    LoadSS(c, 0, R32(0x973A5Cu));  // 00278FA0 movss xmm0, dword ptr [0x00973A5C]
    c.xmm[2] = X86Xmm{};  // 00278FA8 xorps xmm2, xmm2
    LoadSS(c, 1, R32(0x973A60u));  // 00278FAB movss xmm1, dword ptr [0x00973A60]
    c.esp = c.esp - 0x4Cu;  // 00278FB3 sub esp, 0x4C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00278FB9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00278FBD jp 0x00278FCC
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00278FC2 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00279378;  // 00278FC6 jnp 0x00279378
    }
    LoadSS(c, 2, R32(0x83EB20u));  // 00278FCC movss xmm2, dword ptr [0x0083EB20]
    c.xmm[3] = c.xmm[1];  // 00278FD4 movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00278FD7 mulss xmm3, xmm1
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00278FDB movss [esp+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 00278FE1 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00278FE4 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00278FE8 addss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00278FEC addss xmm3, xmm2
    W32(c.esp, c.xmm[3].u[0]);  // 00278FF0 movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 00278FF5 fld [esp]
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00278FF8 movss [esp+0x04], xmm2
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00278FFE movss [esp+0x08], xmm0
    CallAt(c, 0x0033ACF4, 0x00279009);  // 00279004 call 0x0033ACF4
    FstpF(c, c.esp);  // 00279009 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 0027900C fld [esp]
    FstpF(c, c.esp);  // 0027900F fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 00279012 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 00279018 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027901B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027901D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0027901F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00279023 jnp 0x00279058
        LoadSS(c, 1, R32(0x83EB20u));  // 00279025 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp);  // 0027902D divss xmm1, [esp]
        c.xmm[5] = c.xmm[1];  // 00279032 movaps xmm5, xmm1
        c.xmm[0] = c.xmm[1];  // 00279035 movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 00279038 mulss xmm0, [esp+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 0027903E mulss xmm1, [esp+0x0C]
        W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 00279044 movss [esp+0x04], xmm5
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027904A movss [esp+0x08], xmm0
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00279050 movss [esp+0x0C], xmm1
        goto loc_00279064;  // 00279056 jmp 0x00279064
    }
    LoadSS(c, 5, R32(c.esp + 0x4u));  // 00279058 movss xmm5, dword ptr [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0027905E movss xmm0, dword ptr [esp+0x08]
loc_00279064:
    c.xmm[4] = X86Xmm{};  // 00279064 xorps xmm4, xmm4
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 00279067 movss xmm3, dword ptr [esp+0x0C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027906D mulss xmm3, xmm4
    c.xmm[1] = c.xmm[3];  // 00279071 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00279074 subss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00279078 mulss xmm0, xmm4
    c.xmm[2] = c.xmm[5];  // 0027907C movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0027907F subss xmm2, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 00279083 mulss xmm5, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00279087 subss xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 0027908B movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0027908E mulss xmm3, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00279092 movss [esp+0x18], xmm0
    c.xmm[0] = c.xmm[2];  // 00279098 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027909B mulss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0027909F addss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 002790A3 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002790A6 mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002790AA addss xmm3, xmm0
    W32(c.esp, c.xmm[3].u[0]);  // 002790AE movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 002790B3 fld [esp]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002790B6 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002790BC movss [esp+0x14], xmm2
    CallAt(c, 0x0033ACF4, 0x002790C7);  // 002790C2 call 0x0033ACF4
    FstpF(c, c.esp);  // 002790C7 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002790CA fld [esp]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002790CD movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002790D3 movss xmm4, dword ptr [esp+0x10]
    FstpF(c, c.esp);  // 002790D9 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002790DC fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 002790E2 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002790E5 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002790E7 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002790E9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002790ED jnp 0x00279119
        LoadSS(c, 0, R32(0x83EB20u));  // 002790EF movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 002790F7 divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 002790FC movss xmm1, dword ptr [esp+0x18]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00279102 mulss xmm2, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00279106 mulss xmm4, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027910A mulss xmm1, xmm0
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0027910E movss [esp+0x14], xmm2
        c.xmm[0] = c.xmm[1];  // 00279114 movaps xmm0, xmm1
        goto loc_0027911F;  // 00279117 jmp 0x0027911F
    }
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00279119 movss xmm0, dword ptr [esp+0x18]
loc_0027911F:
    LoadSS(c, 5, R32(c.esp + 0x8u));  // 0027911F movss xmm5, dword ptr [esp+0x08]
    LoadSS(c, 6, R32(c.esp + 0xCu));  // 00279125 movss xmm6, dword ptr [esp+0x0C]
    c.xmm[3] = c.xmm[2];  // 0027912B movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0027912E mulss xmm3, xmm6
    c.xmm[1] = c.xmm[0];  // 00279132 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00279135 mulss xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00279139 subss xmm1, xmm3
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 0027913D movss xmm3, dword ptr [esp+0x04]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00279143 movss [esp+0x1C], xmm1
    c.xmm[1] = c.xmm[4];  // 00279149 movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0027914C mulss xmm1, xmm6
    c.xmm[7] = c.xmm[0];  // 00279150 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 00279153 mulss xmm7, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 00279157 subss xmm1, xmm7
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0027915B movss [esp+0x20], xmm1
    c.xmm[1] = c.xmm[2];  // 00279161 movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00279164 mulss xmm1, xmm3
    LoadSS(c, 3, R32(0x972BE0u));  // 00279168 movss xmm3, dword ptr [0x00972BE0]
    c.xmm[2] = c.xmm[4];  // 00279170 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00279173 mulss xmm2, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00279177 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x972BDCu));  // 0027917B movss xmm2, dword ptr [0x00972BDC]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00279183 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(0x972BC0u));  // 00279189 movss xmm1, dword ptr [0x00972BC0]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00279191 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x972BC4u));  // 00279197 movss xmm1, dword ptr [0x00972BC4]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0027919F movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(0x972BC8u));  // 002791A5 movss xmm1, dword ptr [0x00972BC8]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002791AD movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(0x972BCCu));  // 002791B3 movss xmm1, dword ptr [0x00972BCC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002791BB movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x972BD0u));  // 002791C1 movss xmm1, dword ptr [0x00972BD0]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002791C9 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x972BD4u));  // 002791CF movss xmm1, dword ptr [0x00972BD4]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002791D7 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(0x972BD8u));  // 002791DD movss xmm1, dword ptr [0x00972BD8]
    c.xmm[7] = c.xmm[1];  // 002791E5 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002791E8 mulss xmm7, xmm6
    LoadSS(c, 6, R32(c.esp + 0x34u));  // 002791EC movss xmm6, dword ptr [esp+0x34]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002791F2 mulss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 002791F6 movss xmm5, dword ptr [esp+0x28]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x4u));  // 002791FC mulss xmm5, [esp+0x04]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 00279202 addss xmm7, xmm6
    LoadSS(c, 6, R32(c.esp + 0x38u));  // 00279206 movss xmm6, dword ptr [esp+0x38]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x8u));  // 0027920C mulss xmm6, [esp+0x08]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 00279212 addss xmm7, xmm5
    c.xmm[5] = c.xmm[2];  // 00279216 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0xCu));  // 00279219 mulss xmm5, [esp+0x0C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0027921F addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 00279223 movss xmm6, dword ptr [esp+0x2C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x4u));  // 00279229 mulss xmm6, [esp+0x04]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0027922F addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 00279233 movss xmm6, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x8u));  // 00279239 mulss xmm6, [esp+0x08]
    W32(0x972BC4u, c.xmm[5].u[0]);  // 0027923F movss [0x00972BC4], xmm5
    c.xmm[5] = c.xmm[3];  // 00279247 movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0xCu));  // 0027924A mulss xmm5, [esp+0x0C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 00279250 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 00279254 movss xmm6, dword ptr [esp+0x30]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x4u));  // 0027925A mulss xmm6, [esp+0x04]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 00279260 addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x14u));  // 00279264 movss xmm6, dword ptr [esp+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x34u));  // 0027926A mulss xmm6, [esp+0x34]
    W32(0x972BC8u, c.xmm[5].u[0]);  // 00279270 movss [0x00972BC8], xmm5
    c.xmm[5] = c.xmm[0];  // 00279278 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0027927B mulss xmm5, xmm1
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0027927F addss xmm5, xmm6
    c.xmm[6] = c.xmm[4];  // 00279283 movaps xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x28u));  // 00279286 mulss xmm6, [esp+0x28]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0027928C addss xmm5, xmm6
    W32(0x972BCCu, c.xmm[5].u[0]);  // 00279290 movss [0x00972BCC], xmm5
    LoadSS(c, 5, R32(c.esp + 0x14u));  // 00279298 movss xmm5, dword ptr [esp+0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x38u));  // 0027929E mulss xmm5, [esp+0x38]
    c.xmm[6] = c.xmm[0];  // 002792A4 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002792A7 mulss xmm6, xmm2
    W32(0x972BC0u, c.xmm[7].u[0]);  // 002792AB movss [0x00972BC0], xmm7
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002792B3 addss xmm6, xmm5
    LoadSS(c, 5, R32(c.esp + 0x2Cu));  // 002792B7 movss xmm5, dword ptr [esp+0x2C]
    c.xmm[7] = c.xmm[4];  // 002792BD movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002792C0 mulss xmm7, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002792C4 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x3Cu));  // 002792C8 movss xmm7, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 002792CE mulss xmm1, [esp+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 002792D4 mulss xmm2, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002792DA mulss xmm0, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x24u));  // 002792DE mulss xmm3, [esp+0x24]
    W32(0x972BD0u, c.xmm[6].u[0]);  // 002792E4 movss [0x00972BD0], xmm6
    LoadSS(c, 6, R32(c.esp + 0x14u));  // 002792EC movss xmm6, dword ptr [esp+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002792F2 mulss xmm6, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002792F6 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 002792FA movss xmm6, dword ptr [esp+0x30]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 00279300 mulss xmm4, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00279304 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 00279308 movss xmm4, dword ptr [esp+0x28]
    W32(0x972BD4u, c.xmm[0].u[0]);  // 0027930E movss [0x00972BD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00279316 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0027931C mulss xmm0, [esp+0x20]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00279322 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00279326 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0027932C mulss xmm4, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00279330 addss xmm1, xmm4
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 00279334 movss xmm4, dword ptr [esp+0x20]
    W32(0x972BD8u, c.xmm[1].u[0]);  // 0027933A movss [0x00972BD8], xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00279342 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00279348 mulss xmm1, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0027934C mulss xmm7, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00279350 addss xmm2, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 00279354 mulss xmm5, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 00279358 addss xmm3, xmm7
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0027935C mulss xmm6, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 00279360 addss xmm2, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 00279364 addss xmm3, xmm6
    W32(0x972BDCu, c.xmm[2].u[0]);  // 00279368 movss [0x00972BDC], xmm2
    W32(0x972BE0u, c.xmm[3].u[0]);  // 00279370 movss [0x00972BE0], xmm3
loc_00279378:
    c.esp = c.esp + 0x4Cu;  // 00279378 add esp, 0x4C
    return Ret(c);  // 0027937B ret
}

// CG_CalcWeaponSway (0027A2B0)
// the view weapon's sway: the view's turn since the last frame (0x00972c00 the angles then), at most the weapon's
// limit, gives the lag (0x00972c24, 0x00972c28) and sway angles (0x00972c10, 0x00972c14) the weapon follows at its
// rate; the weapon's values are blended to the zoomed ones by the zoom and scaled up for a while after a weapon change
void CG_CalcWeaponSway(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0027A2B0 push ebp
    c.ebp = c.esp;  // 0027A2B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027A2B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0027A2B6 sub esp, 0x28
    c.ecx = R32(0x95F4D8u);  // 0027A2B9 mov ecx, [0x0095F4D8]
    c.eax = R32(0x9725D0u);  // 0027A2BF mov eax, [0x009725D0]
    c.eax = R32(c.ecx + c.eax * 4);  // 0027A2C4 mov eax, [ecx+eax*4]
    c.ecx = R32(0x973A50u);  // 0027A2C7 mov ecx, [0x00973A50]
    LoadSS(c, 5, R32(0x9725D8u));  // 0027A2CD movss xmm5, dword ptr [0x009725D8]
    LoadSS(c, 2, R32(0x83EB20u));  // 0027A2D5 movss xmm2, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0027A2DD push esi
    c.esi = R32(0x973A4Cu);  // 0027A2DE mov esi, [0x00973A4C]
    Push(c, c.edi);  // 0027A2E4 push edi
    c.ecx = c.ecx - R32(0x97253Cu);  // 0027A2E5 sub ecx, [0x0097253C]
    c.ecx = c.ecx + c.esi;  // 0027A2EB add ecx, esi
    if (int32_t(c.ecx) > 0) {  // 0027A2EF jle 0x0027A32D
        c.edx = R32(0x973A48u);  // 0027A2F1 mov edx, [0x00973A48]
        c.edx = R32(c.edx);  // 0027A2F7 mov edx, [edx]
        ua = c.ecx; ub = c.edx;
        c.xmm[1] = c.xmm[2];  // 0027A2FB movaps xmm1, xmm2
        if (int32_t(ua) < int32_t(ub)) {  // 0027A2FE jnl 0x0027A30C
            c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027A300 cvtsi2ss xmm1, ecx
            c.xmm[0].f[0] = float(int32_t(c.edx));  // 0027A304 cvtsi2ss xmm0, edx
            c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0027A308 divss xmm1, xmm0
        }
        LoadSS(c, 0, R32(0x83EC9Cu));  // 0027A30C movss xmm0, dword ptr [0x0083EC9C]
        c.xmm[3] = c.xmm[1];  // 0027A314 movaps xmm3, xmm1
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 0027A317 mulss xmm3, [0x0083EBA8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0027A31F subss xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027A323 mulss xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027A327 mulss xmm0, xmm1
        goto loc_0027A330;  // 0027A32B jmp 0x0027A330
    }
    c.xmm[0] = X86Xmm{};  // 0027A32D xorps xmm0, xmm0
loc_0027A330:
    LoadSS(c, 4, R32(c.eax + 0x6B0u));  // 0027A330 movss xmm4, dword ptr [eax+0x6B0]
    c.ecx = R32(c.eax + 0x6DCu);  // 0027A338 mov ecx, [eax+0x6DC]
    ua = c.ecx;
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 0027A340 subss xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0027A344 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0027A348 addss xmm4, xmm2
    if (ua != 0) {  // 0027A34C jz 0x0027A41F
        if (c.xmm[5].f[0] > F(0x83EAFCu)) {  // 0027A359 jbe 0x0027A369
            c.ecx = R32(c.eax + 0x638u);  // 0027A35B mov ecx, [eax+0x638]
            if (c.ecx != 0) goto loc_0027A7A9;  // 0027A363 jnz 0x0027A7A9
        }
        LoadSS(c, 0, R32(c.eax + 0x6B4u));  // 0027A369 movss xmm0, dword ptr [eax+0x6B4]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x698u);  // 0027A371 subss xmm0, [eax+0x698]
        LoadSS(c, 1, R32(c.eax + 0x6C0u));  // 0027A379 movss xmm1, dword ptr [eax+0x6C0]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x6A4u);  // 0027A381 subss xmm1, [eax+0x6A4]
        LoadSS(c, 2, R32(c.eax + 0x6C4u));  // 0027A389 movss xmm2, dword ptr [eax+0x6C4]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x6A8u);  // 0027A391 subss xmm2, [eax+0x6A8]
        LoadSS(c, 3, R32(c.eax + 0x6C8u));  // 0027A399 movss xmm3, dword ptr [eax+0x6C8]
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x6ACu);  // 0027A3A1 subss xmm3, [eax+0x6AC]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0027A3A9 mulss xmm0, xmm5
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x698u));  // 0027A3AD addss xmm0, [eax+0x698]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027A3B5 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x6B8u));  // 0027A3BB movss xmm0, dword ptr [eax+0x6B8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x69Cu);  // 0027A3C3 subss xmm0, [eax+0x69C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0027A3CB mulss xmm0, xmm5
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x69Cu));  // 0027A3CF addss xmm0, [eax+0x69C]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027A3D7 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.eax + 0x6BCu));  // 0027A3DD movss xmm0, dword ptr [eax+0x6BC]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6A0u);  // 0027A3E5 subss xmm0, [eax+0x6A0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 0027A3ED mulss xmm0, xmm5
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x6A0u));  // 0027A3F1 addss xmm0, [eax+0x6A0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027A3F9 mulss xmm1, xmm5
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x6A4u));  // 0027A3FD addss xmm1, [eax+0x6A4]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027A405 mulss xmm2, xmm5
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x6A8u));  // 0027A409 addss xmm2, [eax+0x6A8]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0027A411 mulss xmm3, xmm5
        c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], F(c.eax + 0x6ACu));  // 0027A415 addss xmm3, [eax+0x6AC]
        goto loc_0027A45B;  // 0027A41D jmp 0x0027A45B
    }
    LoadSS(c, 0, R32(c.eax + 0x698u));  // 0027A41F movss xmm0, dword ptr [eax+0x698]
    LoadSS(c, 1, R32(c.eax + 0x6A4u));  // 0027A427 movss xmm1, dword ptr [eax+0x6A4]
    LoadSS(c, 2, R32(c.eax + 0x6A8u));  // 0027A42F movss xmm2, dword ptr [eax+0x6A8]
    LoadSS(c, 3, R32(c.eax + 0x6ACu));  // 0027A437 movss xmm3, dword ptr [eax+0x6AC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027A43F movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x69Cu));  // 0027A445 movss xmm0, dword ptr [eax+0x69C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027A44D movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x6A0u));  // 0027A453 movss xmm0, dword ptr [eax+0x6A0]
loc_0027A45B:
    c.eax = c.esp + 0x20u;  // 0027A45B lea eax, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0027A45F mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027A463 mulss xmm1, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027A467 mulss xmm2, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027A46B mulss xmm3, xmm4
    Push(c, c.eax);  // 0027A46F push eax
    c.esi = 0x972C00u;  // 0027A470 mov esi, 0x972C00
    c.edi = 0x972BF0u;  // 0027A475 mov edi, 0x972BF0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027A47A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0027A480 movss [esp+0x20], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0027A486 movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0027A48C movss [esp+0x18], xmm3
    CallAt(c, 0x0029A060, 0x0027A497);  // 0027A492 call 0x0029A060
    c.xmm[0] = X86Xmm{};  // 0027A497 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0027A49A movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0027A4A0 movss xmm1, dword ptr [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0027A4A6 add esp, 0x04
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0027A4A9 subss xmm0, xmm2
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027A4B0 jbe 0x0027A4B7
        c.xmm[1] = c.xmm[0];  // 0027A4B2 movaps xmm1, xmm0
        goto loc_0027A4BF;  // 0027A4B5 jmp 0x0027A4BF
    }
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_0027A4BF;  // 0027A4BA jbe 0x0027A4BF
    c.xmm[1] = c.xmm[2];  // 0027A4BC movaps xmm1, xmm2
loc_0027A4BF:
    LoadSS(c, 6, R32(c.esp + 0x24u));  // 0027A4BF movss xmm6, dword ptr [esp+0x24]
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) {  // 0027A4C8 jbe 0x0027A4CF
        c.xmm[6] = c.xmm[0];  // 0027A4CA movaps xmm6, xmm0
        goto loc_0027A4D7;  // 0027A4CD jmp 0x0027A4D7
    }
    if (!(c.xmm[6].f[0] > c.xmm[2].f[0])) goto loc_0027A4D7;  // 0027A4D2 jbe 0x0027A4D7
    c.xmm[6] = c.xmm[2];  // 0027A4D4 movaps xmm6, xmm2
loc_0027A4D7:
    LoadSS(c, 7, R32(0x972C24u));  // 0027A4D7 movss xmm7, dword ptr [0x00972C24]
    c.xmm[0].f[0] = float(int32_t(R32(0x972534u)));  // 0027A4DF cvtsi2ss xmm0, [0x00972534]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0027A4E7 mulss xmm0, [0x0083EB4C]
    c.xmm[2] = c.xmm[6];  // 0027A4EF movaps xmm2, xmm6
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 0027A4F2 mulss xmm2, [esp+0x10]
    c.xmm[5] = c.xmm[1];  // 0027A4F8 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x14u));  // 0027A4FB mulss xmm5, [esp+0x14]
    c.xmm[4] = c.xmm[2];  // 0027A501 movaps xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0027A504 subss xmm4, xmm7
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0027A508 movss [esp+0x14], xmm4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A50E fld [esp+0x14]
    c.xmm[3] = c.xmm[0];  // 0027A512 movaps xmm3, xmm0
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A515 fabs
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027A517 mulss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0027A51B movss xmm4, dword ptr [esp+0x08]
    FstpF(c, c.esp + 0xCu);  // 0027A521 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB88u)));  // 0027A525 fld [0x0083EB88]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027A52B mulss xmm3, xmm4
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A52F fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 0027A533 movss [esp+0x10], xmm3
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A539 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A53B fstp st0
    if (!(da > db)) goto loc_0027A566;  // 0027A53D jbe 0x0027A566
    x87_push(c, double(F(c.esp + 0x10u)));  // 0027A53F fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A543 fabs
    FstpF(c, c.esp + 0x14u);  // 0027A545 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A549 fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 0027A54D fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A551 fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A555 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A559 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A55B fstp st0
    if (da > db) goto loc_0027A566;  // 0027A55D jnbe 0x0027A566
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 0027A55F addss xmm7, xmm3
    c.xmm[2] = c.xmm[7];  // 0027A563 movaps xmm2, xmm7
loc_0027A566:
    LoadSS(c, 7, R32(0x972C28u));  // 0027A566 movss xmm7, dword ptr [0x00972C28]
    c.xmm[3] = c.xmm[5];  // 0027A56E movaps xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0027A571 subss xmm3, xmm7
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0027A575 movss [esp+0x14], xmm3
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A57B fld [esp+0x14]
    W32(0x972C24u, c.xmm[2].u[0]);  // 0027A57F movss [0x00972C24], xmm2
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A587 fabs
    c.xmm[2] = c.xmm[0];  // 0027A589 movaps xmm2, xmm0
    FstpF(c, c.esp + 0xCu);  // 0027A58C fstp [esp+0x0C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0027A590 mulss xmm2, xmm3
    x87_push(c, double(F(0x83EB88u)));  // 0027A594 fld [0x0083EB88]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027A59A mulss xmm2, xmm4
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A59E fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0027A5A2 movss [esp+0x10], xmm2
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A5A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A5AA fstp st0
    if (!(da > db)) goto loc_0027A5D5;  // 0027A5AC jbe 0x0027A5D5
    x87_push(c, double(F(c.esp + 0x10u)));  // 0027A5AE fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A5B2 fabs
    FstpF(c, c.esp + 0x14u);  // 0027A5B4 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A5B8 fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 0027A5BC fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A5C0 fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0027A5C4 fld [esp+0x14]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A5C8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A5CA fstp st0
    if (da > db) goto loc_0027A5D5;  // 0027A5CC jnbe 0x0027A5D5
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 0027A5CE addss xmm7, xmm2
    c.xmm[5] = c.xmm[7];  // 0027A5D2 movaps xmm5, xmm7
loc_0027A5D5:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 0027A5D5 mulss xmm1, [esp+0x18]
    LoadSS(c, 3, R32(0x83EB60u));  // 0027A5DB movss xmm3, dword ptr [0x0083EB60]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x1Cu));  // 0027A5E3 mulss xmm6, [esp+0x1C]
    W32(0x972C28u, c.xmm[5].u[0]);  // 0027A5E9 movss [0x00972C28], xmm5
    LoadSS(c, 5, R32(0x972C10u));  // 0027A5F1 movss xmm5, dword ptr [0x00972C10]
    c.xmm[2] = c.xmm[1];  // 0027A5F9 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0027A5FC subss xmm2, xmm5
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_0027A624;  // 0027A603 jbe 0x0027A624
    goto loc_0027A610;  // 0027A605 jmp 0x0027A610
loc_0027A610:
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EBCCu);  // 0027A610 subss xmm1, [0x0083EBCC]
    c.xmm[2] = c.xmm[1];  // 0027A618 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0027A61B subss xmm2, xmm5
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) goto loc_0027A610;  // 0027A622 jnbe 0x0027A610
loc_0027A624:
    LoadSS(c, 7, R32(0x972C14u));  // 0027A624 movss xmm7, dword ptr [0x00972C14]
    c.xmm[2] = c.xmm[6];  // 0027A62C movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 0027A62F subss xmm2, xmm7
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_0027A654;  // 0027A636 jbe 0x0027A654
    goto loc_0027A640;  // 0027A638 jmp 0x0027A640
loc_0027A640:
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x83EBCCu);  // 0027A640 subss xmm6, [0x0083EBCC]
    c.xmm[2] = c.xmm[6];  // 0027A648 movaps xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 0027A64B subss xmm2, xmm7
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) goto loc_0027A640;  // 0027A652 jnbe 0x0027A640
loc_0027A654:
    c.xmm[4] = c.xmm[1];  // 0027A654 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 0027A657 subss xmm4, xmm5
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0027A65B movss [esp+0x1C], xmm4
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A661 fld [esp+0x1C]
    c.xmm[2] = c.xmm[0];  // 0027A665 movaps xmm2, xmm0
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A668 fabs
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027A66A mulss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x8u));  // 0027A66E mulss xmm2, [esp+0x08]
    FstpF(c, c.esp + 0xCu);  // 0027A674 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB88u)));  // 0027A678 fld [0x0083EB88]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0027A67E movss [esp+0x18], xmm2
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A684 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A688 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A68A fstp st0
    if (!(da > db)) goto loc_0027A6B5;  // 0027A68C jbe 0x0027A6B5
    x87_push(c, double(F(c.esp + 0x18u)));  // 0027A68E fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A692 fabs
    FstpF(c, c.esp + 0x1Cu);  // 0027A694 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A698 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 0027A69C fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A6A0 fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A6A4 fld [esp+0x1C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A6A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A6AA fstp st0
    if (da > db) goto loc_0027A6B5;  // 0027A6AC jnbe 0x0027A6B5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027A6AE addss xmm2, xmm5
    c.xmm[1] = c.xmm[2];  // 0027A6B2 movaps xmm1, xmm2
loc_0027A6B5:
    c.xmm[4] = c.xmm[6];  // 0027A6B5 movaps xmm4, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0027A6B8 subss xmm4, xmm7
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 0027A6BC movss [esp+0x1C], xmm4
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A6C2 fld [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0027A6C6 mulss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 0027A6CA mulss xmm0, [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A6D0 fabs
    FstpF(c, c.esp + 0xCu);  // 0027A6D2 fstp [esp+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027A6D6 movss [esp+0x18], xmm0
    x87_push(c, double(F(0x83EB88u)));  // 0027A6DC fld [0x0083EB88]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A6E2 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A6E6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A6E8 fstp st0
    if (!(da > db)) goto loc_0027A713;  // 0027A6EA jbe 0x0027A713
    x87_push(c, double(F(c.esp + 0x18u)));  // 0027A6EC fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027A6F0 fabs
    FstpF(c, c.esp + 0x1Cu);  // 0027A6F2 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A6F6 fld [esp+0x1C]
    FstpF(c, c.esp + 0x1Cu);  // 0027A6FA fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027A6FE fld [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027A702 fld [esp+0x1C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027A706 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027A708 fstp st0
    if (da > db) goto loc_0027A713;  // 0027A70A jnbe 0x0027A713
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0027A70C addss xmm7, xmm0
    c.xmm[6] = c.xmm[7];  // 0027A710 movaps xmm6, xmm7
loc_0027A713:
    LoadSS(c, 2, R32(0x83EBD8u));  // 0027A713 movss xmm2, dword ptr [0x0083EBD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0027A71B mulss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 0027A71F cvttss2si ecx, xmm1
    LoadSS(c, 1, R32(0x83EBD4u));  // 0027A723 movss xmm1, dword ptr [0x0083EBD4]
    c.ecx = c.ecx & 0xFFFFu;  // 0027A72B and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0027A731 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027A735 mulss xmm0, xmm1
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 0027A73C jbe 0x0027A746
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0027A73E subss xmm0, [0x0083EBCC]
    }
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 0027A746 mulss xmm6, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[6].f[0]));  // 0027A74A cvttss2si edx, xmm6
    c.edx = c.edx & 0xFFFFu;  // 0027A74E and edx, 0xFFFF
    W32(0x972C10u, c.xmm[0].u[0]);  // 0027A754 movss [0x00972C10], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 0027A75C cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027A760 mulss xmm0, xmm1
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 0027A767 jbe 0x0027A771
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0027A769 subss xmm0, [0x0083EBCC]
    }
    W32(0x972C14u, c.xmm[0].u[0]);  // 0027A771 movss [0x00972C14], xmm0
    LoadSS(c, 0, R32(0x972BF0u));  // 0027A779 movss xmm0, dword ptr [0x00972BF0]
    W32(0x972C00u, c.xmm[0].u[0]);  // 0027A781 movss [0x00972C00], xmm0
    LoadSS(c, 0, R32(0x972BF4u));  // 0027A789 movss xmm0, dword ptr [0x00972BF4]
    W32(0x972C04u, c.xmm[0].u[0]);  // 0027A791 movss [0x00972C04], xmm0
    LoadSS(c, 0, R32(0x972BF8u));  // 0027A799 movss xmm0, dword ptr [0x00972BF8]
    W32(0x972C08u, c.xmm[0].u[0]);  // 0027A7A1 movss [0x00972C08], xmm0
loc_0027A7A9:
    c.edi = Pop(c);  // 0027A7A9 pop edi
    c.esi = Pop(c);  // 0027A7AA pop esi
    c.esp = c.ebp;  // 0027A7AB mov esp, ebp
    c.ebp = Pop(c);  // 0027A7AD pop ebp
    return Ret(c);  // 0027A7AE ret
}

// CG_DrawSkyBoxPortal (0027AFD0)
// Quake III's CG_DrawSkyBoxPortal: with a sky portal (configstring 0x009606e0, after its 6-character prefix: x y z
// and a number), when the cvar 0x009493e4 is on, the scene drawn from the portal's origin at the view's field of view;
// otherwise with the portal flag off; the view's refdef (0x00972b90) is kept around it
void CG_DrawSkyBoxPortal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0027AFD0 push ebp
    c.ebp = c.esp;  // 0027AFD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027AFD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 0027AFD6 sub esp, 0x78
    c.eax = R32(0x9606E0u);  // 0027AFD9 mov eax, [0x009606E0]
    ua = c.eax;
    Push(c, c.esi);  // 0027AFE0 push esi
    Push(c, c.edi);  // 0027AFE1 push edi
    if (ua != 0) {  // 0027AFE2 jz 0x0027AFE9
        c.eax = c.eax + 0x6u;  // 0027AFE4 add eax, 0x06
        goto loc_0027AFEB;  // 0027AFE7 jmp 0x0027AFEB
    }
    c.eax = 0u;  // 0027AFE9 xor eax, eax
loc_0027AFEB:
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 0027AFED mov [esp+0x0C], eax
    if (ua == 0) goto loc_0027B3B7;  // 0027AFF1 jz 0x0027B3B7
    c.edx = c.eax + 0x1u;  // 0027AFF7 lea edx, [eax+0x01]
    // 0027AFFA lea ebx, [ebx] (filler)
loc_0027B000:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027B000 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0027B002 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0027B000;  // 0027B005 jnz 0x0027B000
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 0027B007 sub eax, edx
    W32(c.esp + 0x1Cu, c.eax);  // 0027B009 mov [esp+0x1C], eax
    if (ua == ub) goto loc_0027B3B7;  // 0027B00D jz 0x0027B3B7
    c.eax = R32(0x9493E4u);  // 0027B013 mov eax, [0x009493E4]
    ua = c.eax;
    c.ecx = 0x18u;  // 0027B01A mov ecx, 0x18
    c.esi = 0x972B90u;  // 0027B01F mov esi, 0x972B90
    c.edi = c.esp + 0x20u;  // 0027B024 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0027B028 rep movsd
    if (ua == 0) goto loc_0027B37D;  // 0027B02A jz 0x0027B37D
    c.ecx = c.esp + 0xCu;  // 0027B030 lea ecx, [esp+0x0C]
    CallAt(c, 0x002B9080, 0x0027B039);  // 0027B034 call 0x002B9080
    c.esi = c.eax;  // 0027B039 mov esi, eax
    if (c.esi != 0) {  // 0027B03D jz 0x0027B044
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_0027B051;  // 0027B042 jnz 0x0027B051
    }
    Push(c, 0x8389CCu);  // 0027B044 push 0x8389CC
    CallAt(c, 0x00277630, 0x0027B04E);  // 0027B049 call 0x00277630
    c.esp = c.esp + 0x4u;  // 0027B04E add esp, 0x04
loc_0027B051:
    Push(c, c.esi);  // 0027B051 push esi
    CallAt(c, 0x001EF056, 0x0027B057);  // 0027B052 call 0x001EF056
    FstpF(c, 0x972BB0u);  // 0027B057 fstp [0x00972BB0]
    c.esp = c.esp + 0x4u;  // 0027B05D add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0027B060 lea ecx, [esp+0x0C]
    CallAt(c, 0x002B9080, 0x0027B069);  // 0027B064 call 0x002B9080
    c.esi = c.eax;  // 0027B069 mov esi, eax
    if (c.esi != 0) {  // 0027B06D jz 0x0027B074
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_0027B081;  // 0027B072 jnz 0x0027B081
    }
    Push(c, 0x8389CCu);  // 0027B074 push 0x8389CC
    CallAt(c, 0x00277630, 0x0027B07E);  // 0027B079 call 0x00277630
    c.esp = c.esp + 0x4u;  // 0027B07E add esp, 0x04
loc_0027B081:
    Push(c, c.esi);  // 0027B081 push esi
    CallAt(c, 0x001EF056, 0x0027B087);  // 0027B082 call 0x001EF056
    FstpF(c, 0x972BB4u);  // 0027B087 fstp [0x00972BB4]
    c.esp = c.esp + 0x4u;  // 0027B08D add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0027B090 lea ecx, [esp+0x0C]
    CallAt(c, 0x002B9080, 0x0027B099);  // 0027B094 call 0x002B9080
    c.esi = c.eax;  // 0027B099 mov esi, eax
    if (c.esi != 0) {  // 0027B09D jz 0x0027B0A4
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_0027B0B1;  // 0027B0A2 jnz 0x0027B0B1
    }
    Push(c, 0x8389CCu);  // 0027B0A4 push 0x8389CC
    CallAt(c, 0x00277630, 0x0027B0AE);  // 0027B0A9 call 0x00277630
    c.esp = c.esp + 0x4u;  // 0027B0AE add esp, 0x04
loc_0027B0B1:
    Push(c, c.esi);  // 0027B0B1 push esi
    CallAt(c, 0x001EF056, 0x0027B0B7);  // 0027B0B2 call 0x001EF056
    FstpF(c, 0x972BB8u);  // 0027B0B7 fstp [0x00972BB8]
    c.esp = c.esp + 0x4u;  // 0027B0BD add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0027B0C0 lea ecx, [esp+0x0C]
    CallAt(c, 0x002B9080, 0x0027B0C9);  // 0027B0C4 call 0x002B9080
    c.esi = c.eax;  // 0027B0C9 mov esi, eax
    if (c.esi != 0) {  // 0027B0CD jz 0x0027B0D4
        if (uint32_t(R8(c.esi)) != 0x0u) goto loc_0027B0E1;  // 0027B0D2 jnz 0x0027B0E1
    }
    Push(c, 0x8389CCu);  // 0027B0D4 push 0x8389CC
    CallAt(c, 0x00277630, 0x0027B0DE);  // 0027B0D9 call 0x00277630
    c.esp = c.esp + 0x4u;  // 0027B0DE add esp, 0x04
loc_0027B0E1:
    Push(c, c.esi);  // 0027B0E1 push esi
    CallAt(c, 0x001EEB81, 0x0027B0E7);  // 0027B0E2 call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 0027B0E7 add esp, 0x04
    CallAt(c, 0x0027A7B0, 0x0027B0EF);  // 0027B0EA call 0x0027A7B0
    { uint32_t ea = (uint32_t)(0x972B98u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027B0EF fild [0x00972B98]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027B0F5 movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0027B0FB fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(0x83ECF0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B0FF fmul [0x0083ECF0]
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 0027B105 fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027B107 fstp st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0027B109 fxch st1
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0027B10B fxch st1
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 0027B10D fdivp st1, st0
    FstpF(c, c.esp + 0xCu);  // 0027B10F fstp [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x972B9Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0027B113 fild [0x00972B9C]
    FstpF(c, c.esp + 0x10u);  // 0027B119 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027B11D fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B121 fabs
    FstpF(c, c.esp + 0x18u);  // 0027B123 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0027B127 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B12B fabs
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0027B12D fst [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B131 fadd [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 0027B135 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027B13B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027B13D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0027B13F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027B143 jp 0x0027B14D
        c.xmm[1] = X86Xmm{};  // 0027B145 xorps xmm1, xmm1
        goto loc_0027B35B;  // 0027B148 jmp 0x0027B35B
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 0027B14D fld [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0027B151 movss xmm1, dword ptr [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B157 fmul [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0027B15B movss xmm2, dword ptr [esp+0x18]
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    x87_push(c, double(F(c.esp + 0xCu)));  // 0027B164 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B168 fmul [esp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0027B16C faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B16E fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B170 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x1Cu);  // 0027B176 fstp [esp+0x1C]
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 0027B17A movss xmm5, dword ptr [esp+0x1C]
    if (fa > fb) {  // 0027B180 jbe 0x0027B26D
        LoadSS(c, 1, R32(0x83EB24u));  // 0027B186 movss xmm1, dword ptr [0x0083EB24]
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0027B18E mulss xmm5, xmm2
        fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
        W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0027B195 movss [esp+0x14], xmm5
        if (fa > fb) {  // 0027B19B jbe 0x0027B1EE
            c.xmm[4] = c.xmm[5];  // 0027B19D movaps xmm4, xmm5
            c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0027B1A0 mulss xmm4, xmm5
            c.xmm[1] = c.xmm[4];  // 0027B1A4 movaps xmm1, xmm4
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027B1A7 mulss xmm1, xmm5
            c.xmm[3] = c.xmm[1];  // 0027B1AB movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE9Cu));  // 0027B1AE mulss xmm1, [0x0083EE9C]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027B1B6 mulss xmm3, xmm4
            c.xmm[2] = c.xmm[3];  // 0027B1BA movaps xmm2, xmm3
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE98u));  // 0027B1BD mulss xmm3, [0x0083EE98]
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027B1C5 mulss xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE94u));  // 0027B1C9 mulss xmm2, [0x0083EE94]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0027B1D1 addss xmm2, xmm3
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027B1D5 addss xmm2, xmm1
            LoadSS(c, 1, R32(0x83ED0Cu));  // 0027B1D9 movss xmm1, dword ptr [0x0083ED0C]
            c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027B1E1 addss xmm2, xmm5
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027B1E5 subss xmm1, xmm2
            goto loc_0027B334;  // 0027B1E9 jmp 0x0027B334
        }
        x87_push(c, double(F(0x83EB20u)));  // 0027B1EE fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B1F4 fsub [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B1F8 fmul [0x0083EB24]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B1FE fabs
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B200 fsqrt
        FstpF(c, c.esp + 0x14u);  // 0027B202 fstp [esp+0x14]
        LoadSS(c, 4, R32(c.esp + 0x14u));  // 0027B206 movss xmm4, dword ptr [esp+0x14]
        c.xmm[5] = c.xmm[4];  // 0027B20C movaps xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0027B20F mulss xmm5, xmm4
        c.xmm[1] = c.xmm[5];  // 0027B213 movaps xmm1, xmm5
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027B216 mulss xmm1, xmm4
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EBA8u));  // 0027B21A mulss xmm4, [0x0083EBA8]
        c.xmm[3] = c.xmm[1];  // 0027B222 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE90u));  // 0027B225 mulss xmm1, [0x0083EE90]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0027B22D mulss xmm3, xmm5
        c.xmm[2] = c.xmm[3];  // 0027B231 movaps xmm2, xmm3
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83ED2Cu));  // 0027B234 mulss xmm3, [0x0083ED2C]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027B23C mulss xmm2, xmm5
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE8Cu));  // 0027B240 mulss xmm2, [0x0083EE8C]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0027B248 subss xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0027B24C subss xmm2, xmm1
        LoadSS(c, 1, R32(0x83ED0Cu));  // 0027B250 movss xmm1, dword ptr [0x0083ED0C]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0027B258 subss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EE88u));  // 0027B25C addss xmm2, [0x0083EE88]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027B264 subss xmm1, xmm2
        goto loc_0027B334;  // 0027B268 jmp 0x0027B334
    }
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 0027B26D mulss xmm5, xmm1
    LoadSS(c, 1, R32(0x83EB24u));  // 0027B271 movss xmm1, dword ptr [0x0083EB24]
    fa = c.xmm[1].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 0027B27C movss [esp+0x14], xmm5
    if (fa > fb) {  // 0027B282 jbe 0x0027B2C6
        c.xmm[4] = c.xmm[5];  // 0027B284 movaps xmm4, xmm5
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0027B287 mulss xmm4, xmm5
        c.xmm[2] = c.xmm[4];  // 0027B28B movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027B28E mulss xmm2, xmm5
        c.xmm[3] = c.xmm[2];  // 0027B292 movaps xmm3, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE9Cu));  // 0027B295 mulss xmm2, [0x0083EE9C]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0027B29D mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 0027B2A1 movaps xmm1, xmm3
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE98u));  // 0027B2A4 mulss xmm3, [0x0083EE98]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027B2AC mulss xmm1, xmm4
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE94u));  // 0027B2B0 mulss xmm1, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0027B2B8 addss xmm1, xmm3
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0027B2BC addss xmm1, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027B2C0 addss xmm1, xmm5
        goto loc_0027B334;  // 0027B2C4 jmp 0x0027B334
    }
    x87_push(c, double(F(0x83EB20u)));  // 0027B2C6 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B2CC fsub [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0027B2D0 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 0027B2D6 fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0027B2D8 fsqrt
    FstpF(c, c.esp + 0x14u);  // 0027B2DA fstp [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 0027B2DE movss xmm4, dword ptr [esp+0x14]
    c.xmm[5] = c.xmm[4];  // 0027B2E4 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 0027B2E7 mulss xmm5, xmm4
    c.xmm[2] = c.xmm[5];  // 0027B2EB movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 0027B2EE mulss xmm2, xmm4
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EBA8u));  // 0027B2F2 mulss xmm4, [0x0083EBA8]
    c.xmm[3] = c.xmm[2];  // 0027B2FA movaps xmm3, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE90u));  // 0027B2FD mulss xmm2, [0x0083EE90]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0027B305 mulss xmm3, xmm5
    c.xmm[1] = c.xmm[3];  // 0027B309 movaps xmm1, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83ED2Cu));  // 0027B30C mulss xmm3, [0x0083ED2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0027B314 mulss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE8Cu));  // 0027B318 mulss xmm1, [0x0083EE8C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0027B320 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027B324 subss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0027B328 subss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EE88u));  // 0027B32C addss xmm1, [0x0083EE88]
loc_0027B334:
    c.xmm[2] = X86Xmm{};  // 0027B334 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > F(c.esp + 0xCu)) {  // 0027B33C jbe 0x0027B34D
        LoadSS(c, 3, R32(0x83ED00u));  // 0027B33E movss xmm3, dword ptr [0x0083ED00]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 0027B346 subss xmm3, xmm1
        c.xmm[1] = c.xmm[3];  // 0027B34A movaps xmm1, xmm3
    }
    if (!(c.xmm[2].f[0] > F(c.esp + 0x10u))) goto loc_0027B35B;  // 0027B352 jbe 0x0027B35B
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0027B354 subss xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 0027B358 movaps xmm1, xmm2
loc_0027B35B:
    c.eax = R32(0x972BE8u);  // 0027B35B mov eax, [0x00972BE8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EFBCu));  // 0027B360 mulss xmm1, [0x0083EFBC]
    W32(0x972BA0u, c.xmm[0].u[0]);  // 0027B368 movss [0x00972BA0], xmm0
    W32(0x972BA4u, c.xmm[1].u[0]);  // 0027B370 movss [0x00972BA4], xmm1
    c.eax = c.eax | 0x18u;  // 0027B378 or eax, 0x18
    goto loc_0027B388;  // 0027B37B jmp 0x0027B388
loc_0027B37D:
    c.eax = R32(0x972BE8u);  // 0027B37D mov eax, [0x00972BE8]
    c.eax = c.eax & 0xFFFFFFEFu;  // 0027B382 and eax, 0xFFFFFFEF
    c.eax = c.eax | 0x8u;  // 0027B385 or eax, 0x08
loc_0027B388:
    c.ecx = R32(0x97253Cu);  // 0027B388 mov ecx, [0x0097253C]
    Push(c, 0x972B90u);  // 0027B38E push 0x972B90
    W32(0x972BE8u, c.eax);  // 0027B393 mov [0x00972BE8], eax
    W32(0x972BE4u, c.ecx);  // 0027B398 mov [0x00972BE4], ecx
    CallAt(c, R32(0x928524u), 0x0027B3A4);  // 0027B39E call [0x00928524]
    c.ecx = 0x18u;  // 0027B3A4 mov ecx, 0x18
    c.esi = c.esp + 0x24u;  // 0027B3A9 lea esi, [esp+0x24]
    c.edi = 0x972B90u;  // 0027B3AD mov edi, 0x972B90
    c.esp = c.esp + 0x4u;  // 0027B3B2 add esp, 0x04
    x86_rep_movs(c, kernel::g_base, 4);  // 0027B3B5 rep movsd
loc_0027B3B7:
    c.edi = Pop(c);  // 0027B3B7 pop edi
    c.esi = Pop(c);  // 0027B3B8 pop esi
    c.esp = c.ebp;  // 0027B3B9 mov esp, ebp
    c.ebp = Pop(c);  // 0027B3BB pop ebp
    return Ret(c);  // 0027B3BC ret
}

// CG_StopShellShockSound (0027B860)
// the shell shock's sound undone: the sound mix reset, the default reverb (I3DL2 "generic") back, and its two
// looping sounds (0x00973a68, 0x00973a6c) stopped
void CG_StopShellShockSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 0027B860 sub esp, 0x30
    Push(c, c.ebx);  // 0027B863 push ebx
    Push(c, c.esi);  // 0027B864 push esi
    Push(c, c.edi);  // 0027B865 push edi
    CallAt(c, 0x000C53B0, 0x0027B86B);  // 0027B866 call 0x000C53B0
    c.xmm[0] = X86Xmm{};  // 0027B86B xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027B86E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC58u));  // 0027B874 movss xmm0, dword ptr [0x0083EC58]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027B87C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EC54u));  // 0027B882 movss xmm0, dword ptr [0x0083EC54]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027B88A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC38u));  // 0027B890 movss xmm0, dword ptr [0x0083EC38]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027B898 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC34u));  // 0027B89E movss xmm0, dword ptr [0x0083EC34]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027B8A6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 0027B8AC movss xmm0, dword ptr [0x0083EB90]
    c.eax = c.esp + 0xCu;  // 0027B8B4 lea eax, [esp+0x0C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027B8B8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0027B8BE movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EC28u));  // 0027B8C4 movss xmm0, dword ptr [0x0083EC28]
    Push(c, c.eax);  // 0027B8CC push eax
    W32(c.esp + 0x10u, 0xFFFFFC18u);  // 0027B8CD mov dword ptr [esp+0x10], 0xFFFFFC18
    W32(c.esp + 0x14u, 0xFFFFFF9Cu);  // 0027B8D5 mov dword ptr [esp+0x14], 0xFFFFFF9C
    W32(c.esp + 0x24u, 0xFFFFF5D6u);  // 0027B8DD mov dword ptr [esp+0x24], 0xFFFFF5D6
    W32(c.esp + 0x2Cu, 0xC8u);  // 0027B8E5 mov dword ptr [esp+0x2C], 0xC8
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0027B8ED movss [esp+0x3C], xmm0
    CallAt(c, 0x000C72F0, 0x0027B8F8);  // 0027B8F3 call 0x000C72F0
    c.eax = R32(0x973A54u);  // 0027B8F8 mov eax, [0x00973A54]
    c.ebx = 0u;  // 0027B8FD xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0027B8FF add esp, 0x04
    if (c.eax != c.ebx) {  // 0027B904 jz 0x0027B90C
        W32(0x973A54u, c.ebx);  // 0027B906 mov [0x00973A54], ebx
    }
    c.ecx = R32(0x973A68u);  // 0027B90C mov ecx, [0x00973A68]
    c.esi = 0u;  // 0027B912 xor esi, esi
    if (c.ecx == c.ebx) goto loc_0027B948;  // 0027B916 jz 0x0027B948
    c.eax = c.ecx;  // 0027B918 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027B91A and eax, 0xFFF
    c.edi = 0u;  // 0027B91F xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0027B93D;  // 0027B926 jnl 0x0027B93D
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027B928 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027B92F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027B93D;  // 0027B934 jnz 0x0027B93D
    c.edi = R32(c.eax * 8 + 0x962860u);  // 0027B936 mov edi, [eax*8+0x962860]
loc_0027B93D:
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 0027B93F mov esi, edi
    if (ua == ub) goto loc_0027B948;  // 0027B941 jz 0x0027B948
    CallAt(c, 0x002C3400, 0x0027B948);  // 0027B943 call 0x002C3400
loc_0027B948:
    c.ecx = R32(0x973A6Cu);  // 0027B948 mov ecx, [0x00973A6C]
    ua = c.ecx; ub = c.ebx;
    W32(0x973A68u, c.ebx);  // 0027B950 mov [0x00973A68], ebx
    if (ua == ub) goto loc_0027B97D;  // 0027B956 jz 0x0027B97D
    c.eax = c.ecx;  // 0027B958 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027B95A and eax, 0xFFF
    c.esi = 0u;  // 0027B95F xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0027B97D;  // 0027B966 jnl 0x0027B97D
    c.edx = R32(c.eax * 8 + 0x962864u);  // 0027B968 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0027B96F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027B97D;  // 0027B974 jnz 0x0027B97D
    c.esi = R32(c.eax * 8 + 0x962860u);  // 0027B976 mov esi, [eax*8+0x962860]
loc_0027B97D:
    if (c.esi != c.ebx) {  // 0027B97F jz 0x0027B988
        c.edi = c.esi;  // 0027B981 mov edi, esi
        CallAt(c, 0x002C3400, 0x0027B988);  // 0027B983 call 0x002C3400
    }
    c.edi = Pop(c);  // 0027B988 pop edi
    c.esi = Pop(c);  // 0027B989 pop esi
    W32(0x973A6Cu, c.ebx);  // 0027B98A mov [0x00973A6C], ebx
    c.ebx = Pop(c);  // 0027B990 pop ebx
    c.esp = c.esp + 0x30u;  // 0027B991 add esp, 0x30
    return Ret(c);  // 0027B994 ret
}

// CameraShake_Evaluate (002C9270)
// CameraShake_Evaluate (ecx the shakes, the view matrix on the stack): unless paused (0x94c7a4), each of the 5 shakes
// (+0xc, 0x40 apart) that is active (+0x3c) advances its phase (+4) by its rate (+8) times the frame time (0x8ddaa0),
// and when its type (+0, in the table at 0x8d5138, 0x20 per type) is timed (+4 > 0) its time left (+0x30), going off
// at 0; while still active its offset (CameraShake_ComputeOffset, the table's mode +2, from 0x82e680) becomes a
// rotation (as a quaternion) that multiplies the view's rotation, and the first 0x30 bytes of the view become the
// result's (its translation row kept). Returns the view in eax; pops its argument.
void CameraShake_Evaluate(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C9270 push ebp
    c.ebp = c.esp;  // 002C9271 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C9273 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 002C9276 sub esp, 0x84
    c.eax = R32(0x94C7A4u);  // 002C927C mov eax, [0x0094C7A4]
    ua = c.eax;
    Push(c, c.ebx);  // 002C9283 push ebx
    Push(c, c.esi);  // 002C9284 push esi
    Push(c, c.edi);  // 002C9285 push edi
    if (ua != 0) goto loc_002C94BF;  // 002C9286 jnz 0x002C94BF
    LoadSS(c, 2, R32(0x8DDAA0u));  // 002C928C movss xmm2, dword ptr [0x008DDAA0]
    c.ebx = c.ecx;  // 002C9294 mov ebx, ecx
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002C9296 movss [esp+0x1C], xmm2
    c.ebx = c.ebx + 0xCu;  // 002C929C add ebx, 0x0C
    W32(c.esp + 0x18u, 0x5u);  // 002C929F mov dword ptr [esp+0x18], 0x05
    goto loc_002C92B0;  // 002C92A7 jmp 0x002C92B0
loc_002C92B0:
    c.eax = R32(c.ebx + 0x3Cu);  // 002C92B0 mov eax, [ebx+0x3C]
    if (c.eax == 0) goto loc_002C94AD;  // 002C92B5 jz 0x002C94AD
    c.eax = R32(c.ebx);  // 002C92BB mov eax, [ebx]
    c.ecx = 0x8D5138u;  // 002C92BD mov ecx, 0x8D5138
loc_002C92C2:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 002C92C2 movsx edx, word ptr [ecx]
    if (c.edx != c.eax) {  // 002C92C7 jz 0x002C92CE
        c.ecx = c.ecx + 0x20u;  // 002C92C9 add ecx, 0x20
        goto loc_002C92C2;  // 002C92CC jmp 0x002C92C2
    }
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 002C92CE movss xmm0, dword ptr [ebx+0x08]
    c.xmm[1] = X86Xmm{};  // 002C92D3 xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002C92D9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C92DD jnp 0x002C92ED
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C92DF mulss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x4u));  // 002C92E3 addss xmm0, [ebx+0x04]
        W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002C92E8 movss [ebx+0x04], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002C92ED movss xmm0, dword ptr [ecx+0x04]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002C9311;  // 002C92F5 jbe 0x002C9311
    LoadSS(c, 0, R32(c.ebx + 0x30u));  // 002C92F7 movss xmm0, dword ptr [ebx+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002C92FC subss xmm0, xmm2
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);  // 002C9303 movss [ebx+0x30], xmm0
    if (!(fa >= fb)) goto loc_002C9311;  // 002C9308 jb 0x002C9311
    W32(c.ebx + 0x3Cu, 0x0u);  // 002C930A mov dword ptr [ebx+0x3C], 0x00
loc_002C9311:
    c.eax = R32(c.ebx + 0x3Cu);  // 002C9311 mov eax, [ebx+0x3C]
    if (c.eax == 0) goto loc_002C94AD;  // 002C9316 jz 0x002C94AD
    c.eax = R32(0x82E680u);  // 002C931C mov eax, [0x0082E680]
    c.edx = R32(0x82E684u);  // 002C9321 mov edx, [0x0082E684]
    W32(c.esp + 0x40u, c.eax);  // 002C9327 mov [esp+0x40], eax
    c.eax = R32(0x82E688u);  // 002C932B mov eax, [0x0082E688]
    W32(c.esp + 0x48u, c.eax);  // 002C9330 mov [esp+0x48], eax
    c.eax = c.esp + 0x40u;  // 002C9334 lea eax, [esp+0x40]
    Push(c, c.eax);  // 002C9338 push eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x2u)))));  // 002C9339 movsx eax, word ptr [ecx+0x02]
    W32(c.esp + 0x48u, c.edx);  // 002C933D mov [esp+0x48], edx
    c.edx = R32(0x82E68Cu);  // 002C9341 mov edx, [0x0082E68C]
    c.esi = c.ebx;  // 002C9347 mov esi, ebx
    W32(c.esp + 0x50u, c.edx);  // 002C9349 mov [esp+0x50], edx
    CallAt(c, 0x002C3710, 0x002C9352);  // 002C934D call 0x002C3710
    c.edx = c.esp + 0x40u;  // 002C9352 lea edx, [esp+0x40]
    c.ecx = c.esp + 0x30u;  // 002C9356 lea ecx, [esp+0x30]
    CallAt(c, 0x002C90C0, 0x002C935F);  // 002C935A call 0x002C90C0
    c.edi = R32(c.ebp + 0x8u);  // 002C935F mov edi, [ebp+0x08]
    c.ecx = c.esp + 0x20u;  // 002C9362 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002C9366 push ecx
    c.edx = 0u;  // 002C9367 xor edx, edx
    c.eax = c.edi;  // 002C9369 mov eax, edi
    CallAt(c, 0x002AE350, 0x002C9370);  // 002C936B call 0x002AE350
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 002C9370 movss xmm6, dword ptr [esp+0x3C]
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002C9376 movss xmm3, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 002C937C movss xmm4, dword ptr [esp+0x38]
    LoadSS(c, 5, R32(c.esp + 0x34u));  // 002C9382 movss xmm5, dword ptr [esp+0x34]
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 002C9388 movss xmm7, dword ptr [esp+0x24]
    c.xmm[0] = c.xmm[3];  // 002C938E movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 002C9391 mulss xmm0, [esp+0x30]
    c.xmm[1] = c.xmm[6];  // 002C9397 movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x2Cu));  // 002C939A mulss xmm1, [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002C93A0 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002C93A4 movss xmm0, dword ptr [esp+0x28]
    c.xmm[2] = c.xmm[4];  // 002C93AA movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002C93AD mulss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C93B1 addss xmm1, xmm2
    c.xmm[2] = c.xmm[5];  // 002C93B5 movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002C93B8 mulss xmm2, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C93BC addss xmm1, xmm2
    c.xmm[2] = c.xmm[4];  // 002C93C0 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002C93C3 mulss xmm2, xmm7
    c.xmm[7] = c.xmm[6];  // 002C93C7 movaps xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002C93CA mulss xmm7, xmm3
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002C93CE movss xmm3, dword ptr [esp+0x30]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 002C93D4 mulss xmm3, [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 002C93DA addss xmm2, xmm7
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002C93DE addss xmm2, xmm3
    c.xmm[3] = c.xmm[0];  // 002C93E2 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002C93E5 mulss xmm3, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002C93E9 subss xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 002C93ED movss xmm3, dword ptr [esp+0x24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002C93F3 mulss xmm3, xmm6
    c.xmm[6] = c.xmm[0];  // 002C93F7 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x30u));  // 002C93FA mulss xmm6, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 002C9400 mulss xmm0, [esp+0x3C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002C9406 addss xmm3, xmm6
    c.xmm[6] = c.xmm[5];  // 002C940A movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x2Cu));  // 002C940D mulss xmm6, [esp+0x2C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002C9413 addss xmm3, xmm6
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 002C9417 movss xmm6, dword ptr [esp+0x20]
    c.xmm[7] = c.xmm[4];  // 002C941D movaps xmm7, xmm4
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x2Cu));  // 002C9420 mulss xmm4, [esp+0x2C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002C9426 mulss xmm5, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002C942A addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002C942E addss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 002C9432 movss xmm4, dword ptr [esp+0x24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 002C9438 mulss xmm4, [esp+0x30]
    c.edx = c.esp + 0x20u;  // 002C943E lea edx, [esp+0x20]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002C9442 mulss xmm7, xmm6
    Push(c, c.edx);  // 002C9446 push edx
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 002C9447 subss xmm3, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002C944B subss xmm0, xmm4
    c.ecx = c.esp + 0x54u;  // 002C944F lea ecx, [esp+0x54]
    c.edx = 0u;  // 002C9453 xor edx, edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002C9455 movss [esp+0x30], xmm1
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 002C945B movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002C9461 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002C9467 movss [esp+0x2C], xmm0
    CallAt(c, 0x002BDC80, 0x002C9472);  // 002C946D call 0x002BDC80
    c.eax = c.edi + 0x30u;  // 002C9472 lea eax, [edi+0x30]
    c.ecx = R32(c.eax);  // 002C9475 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 002C9477 mov edx, [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 002C947A movss xmm2, dword ptr [esp+0x1C]
    W32(c.esp + 0x80u, c.ecx);  // 002C9480 mov [esp+0x80], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002C9487 mov ecx, [eax+0x08]
    W32(c.esp + 0x84u, c.edx);  // 002C948A mov [esp+0x84], edx
    c.edx = R32(c.eax + 0xCu);  // 002C9491 mov edx, [eax+0x0C]
    W32(c.esp + 0x88u, c.ecx);  // 002C9494 mov [esp+0x88], ecx
    c.ecx = 0x10u;  // 002C949B mov ecx, 0x10
    c.esi = c.esp + 0x50u;  // 002C94A0 lea esi, [esp+0x50]
    W32(c.esp + 0x8Cu, c.edx);  // 002C94A4 mov [esp+0x8C], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002C94AB rep movsd
loc_002C94AD:
    c.eax = R32(c.esp + 0x18u);  // 002C94AD mov eax, [esp+0x18]
    c.ebx = c.ebx + 0x40u;  // 002C94B1 add ebx, 0x40
    c.eax = c.eax - 1u;  // 002C94B4 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 002C94B5 mov [esp+0x18], eax
    if (ua != 0) goto loc_002C92B0;  // 002C94B9 jnz 0x002C92B0
loc_002C94BF:
    c.eax = R32(c.ebp + 0x8u);  // 002C94BF mov eax, [ebp+0x08]
    c.edi = Pop(c);  // 002C94C2 pop edi
    c.esi = Pop(c);  // 002C94C3 pop esi
    c.ebx = Pop(c);  // 002C94C4 pop ebx
    c.esp = c.ebp;  // 002C94C5 mov esp, ebp
    c.ebp = Pop(c);  // 002C94C7 pop ebp
    return Ret(c, 0x4);  // 002C94C8 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00276DD0) { decomp::exact::CG_UpdateGunKick(ctx); }
DECOMP_FUNC(00278350) { decomp::exact::CG_StoreGunOffsetFromView(ctx); }
DECOMP_FUNC(00278400) { decomp::exact::CG_UpdateWeaponLag(ctx); }
DECOMP_FUNC(00278790) { decomp::exact::CG_AddAdsGunOffset(ctx); }
DECOMP_FUNC(002788B0) { decomp::exact::CG_AddWeaponIdleSway(ctx); }
DECOMP_FUNC(00278FA0) { decomp::exact::CG_TiltViewAxis(ctx); }
DECOMP_FUNC(0027A2B0) { decomp::exact::CG_CalcWeaponSway(ctx); }
DECOMP_FUNC(0027AFD0) { decomp::exact::CG_DrawSkyBoxPortal(ctx); }
DECOMP_FUNC(0027B860) { decomp::exact::CG_StopShellShockSound(ctx); }
DECOMP_FUNC(002C9270) { decomp::exact::CameraShake_Evaluate(ctx); }
