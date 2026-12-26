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

// CG_CalcGunRotOffset (00275040)
// the gun's turn as the player moves: a target from the speed over the stance's threshold (weapon +0x56c standing,
// +0x570 crouched, +0x574 prone, plus a cvar) times the stance's weights and the cvars, less while zoomed; the
// current turn (0x00972ac0) follows it, and is added to out
void CG_CalcGunRotOffset(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(0x97257Cu);  // 00275040 mov ecx, [0x0097257C]
    c.edx = R32(0x972ACCu);  // 00275046 mov edx, [0x00972ACC]
    c.eax = c.ecx;  // 0027504C mov eax, ecx
    c.esp = c.esp - 0xCu;  // 0027504E sub esp, 0x0C
    c.eax = c.eax & 0x1u;  // 00275051 and eax, 0x01
    if (c.eax != 0) {  // 00275054 jz 0x00275060
        LoadSS(c, 1, R32(c.edx + 0x574u));  // 00275056 movss xmm1, dword ptr [edx+0x574]
        goto loc_00275077;  // 0027505E jmp 0x00275077
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 00275063 jz 0x0027506F
        LoadSS(c, 1, R32(c.edx + 0x570u));  // 00275065 movss xmm1, dword ptr [edx+0x570]
        goto loc_00275077;  // 0027506D jmp 0x00275077
    }
    LoadSS(c, 1, R32(c.edx + 0x56Cu));  // 0027506F movss xmm1, dword ptr [edx+0x56C]
loc_00275077:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x94C088u));  // 00275077 addss xmm1, [0x0094C088]
    LoadSS(c, 0, R32(0x973A84u));  // 0027507F movss xmm0, dword ptr [0x00973A84]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 7, R32(0x83EB20u));  // 0027508A movss xmm7, dword ptr [0x0083EB20]
    if (!(fa > fb)) goto loc_00275166;  // 00275092 jbe 0x00275166
    if (R32(0x9725D4u) == 0x5u) goto loc_00275166;  // 0027509F jz 0x00275166
    c.xmm[2].f[0] = float(int32_t(R32(0x9725A0u)));  // 002750A5 cvtsi2ss xmm2, [0x009725A0]
    c.xmm[6] = X86Xmm{};  // 002750AD xorps xmm6, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002750B0 subss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002750B4 subss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 002750B8 divss xmm0, xmm2
    if (!(c.xmm[6].f[0] > c.xmm[0].f[0])) {  // 002750BF jnbe 0x002750D0
        if (c.xmm[0].f[0] > c.xmm[7].f[0]) {  // 002750C4 jbe 0x002750CB
            c.xmm[0] = c.xmm[7];  // 002750C6 movaps xmm0, xmm7
            goto loc_002750D3;  // 002750C9 jmp 0x002750D3
        }
        if (!(c.xmm[6].f[0] > c.xmm[0].f[0])) goto loc_002750D3;  // 002750CE jbe 0x002750D3
    }
    c.xmm[0] = c.xmm[6];  // 002750D0 movaps xmm0, xmm6
loc_002750D3:
    if (c.eax != 0) {  // 002750D5 jz 0x002750F1
        LoadSS(c, 1, R32(c.edx + 0x53Cu));  // 002750D7 movss xmm1, dword ptr [edx+0x53C]
        LoadSS(c, 2, R32(c.edx + 0x540u));  // 002750DF movss xmm2, dword ptr [edx+0x540]
        LoadSS(c, 3, R32(c.edx + 0x544u));  // 002750E7 movss xmm3, dword ptr [edx+0x544]
        goto loc_00275128;  // 002750EF jmp 0x00275128
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {  // 002750F4 jz 0x00275110
        LoadSS(c, 1, R32(c.edx + 0x518u));  // 002750F6 movss xmm1, dword ptr [edx+0x518]
        LoadSS(c, 2, R32(c.edx + 0x51Cu));  // 002750FE movss xmm2, dword ptr [edx+0x51C]
        LoadSS(c, 3, R32(c.edx + 0x520u));  // 00275106 movss xmm3, dword ptr [edx+0x520]
        goto loc_00275128;  // 0027510E jmp 0x00275128
    }
    LoadSS(c, 1, R32(c.edx + 0x4F4u));  // 00275110 movss xmm1, dword ptr [edx+0x4F4]
    LoadSS(c, 2, R32(c.edx + 0x4F8u));  // 00275118 movss xmm2, dword ptr [edx+0x4F8]
    LoadSS(c, 3, R32(c.edx + 0x4FCu));  // 00275120 movss xmm3, dword ptr [edx+0x4FC]
loc_00275128:
    LoadSS(c, 5, R32(0x94B8A8u));  // 00275128 movss xmm5, dword ptr [0x0094B8A8]
    LoadSS(c, 4, R32(0x94ACD0u));  // 00275130 movss xmm4, dword ptr [0x0094ACD0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275138 mulss xmm1, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 0027513C mulss xmm5, xmm0
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 00275140 addss xmm5, xmm1
    LoadSS(c, 1, R32(0x9497D0u));  // 00275144 movss xmm1, dword ptr [0x009497D0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0027514C mulss xmm2, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00275150 mulss xmm3, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00275154 mulss xmm4, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275158 mulss xmm1, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0027515C addss xmm4, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00275160 addss xmm1, xmm3
    goto loc_00275172;  // 00275164 jmp 0x00275172
loc_00275166:
    c.xmm[6] = X86Xmm{};  // 00275166 xorps xmm6, xmm6
    c.xmm[1] = c.xmm[6];  // 00275169 movaps xmm1, xmm6
    c.xmm[4] = c.xmm[6];  // 0027516C movaps xmm4, xmm6
    c.xmm[5] = c.xmm[6];  // 0027516F movaps xmm5, xmm6
loc_00275172:
    LoadSS(c, 2, R32(0x9725D8u));  // 00275172 movss xmm2, dword ptr [0x009725D8]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[6].f[0]));  // 0027517D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00275181 movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 00275187 movss [esp+0x04], xmm4
    W32(c.esp, c.xmm[5].u[0]);  // 0027518D movss [esp], xmm5
    if (EvenParity(ua & ub)) {  // 00275192 jnp 0x002751BE
        c.xmm[0] = c.xmm[7];  // 00275194 movaps xmm0, xmm7
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00275197 subss xmm0, xmm2
        c.xmm[2] = c.xmm[0];  // 0027519B movaps xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 0027519E mulss xmm2, xmm5
        W32(c.esp, c.xmm[2].u[0]);  // 002751A2 movss [esp], xmm2
        c.xmm[2] = c.xmm[0];  // 002751A7 movaps xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002751AA mulss xmm2, xmm4
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002751AE mulss xmm0, xmm1
        W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 002751B2 movss [esp+0x04], xmm2
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002751B8 movss [esp+0x08], xmm0
    }
    LoadSS(c, 2, R32(0x948930u));  // 002751BE movss xmm2, dword ptr [0x00948930]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 002751C6 movss xmm3, dword ptr [0x0083EB4C]
    LoadSS(c, 4, R32(0x83EBB0u));  // 002751CE movss xmm4, dword ptr [0x0083EBB0]
    LoadSS(c, 5, R32(0x83EBACu));  // 002751D6 movss xmm5, dword ptr [0x0083EBAC]
    c.ecx = 0u;  // 002751DE xor ecx, ecx
loc_002751E0:
    LoadSS(c, 0, R32(c.ecx + 0x972AC0u));  // 002751E0 movss xmm0, dword ptr [ecx+0x972AC0]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(c.esp + c.ecx * 1)));  // 002751EC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002752BE;  // 002751F0 jnp 0x002752BE
    LoadSS(c, 1, R32(0x9725FCu));  // 002751F6 movss xmm1, dword ptr [0x009725FC]
    c.xmm[0].f[0] = float(int32_t(R32(0x972970u)));  // 002751FE cvtsi2ss xmm0, [0x00972970]
    LoadSS(c, 7, R32(c.esp + c.ecx * 1));  // 00275206 movss xmm7, dword ptr [esp+ecx*1]
    c.xmm[7].f[0] = c.xmm[7].f[0] - F(c.ecx + 0x972AC0u);  // 0027520B subss xmm7, [ecx+0x972AC0]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1].f[0] = float(int32_t(R32(0x972534u)));  // 00275216 cvtsi2ss xmm1, [0x00972534]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0027521E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00275222 jp 0x0027522E
        LoadSS(c, 0, R32(c.edx + 0x564u));  // 00275224 movss xmm0, dword ptr [edx+0x564]
        goto loc_00275236;  // 0027522C jmp 0x00275236
    }
    LoadSS(c, 0, R32(c.edx + 0x560u));  // 0027522E movss xmm0, dword ptr [edx+0x560]
loc_00275236:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00275236 addss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0027523A mulss xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + c.ecx * 1));  // 0027523E movss xmm7, dword ptr [esp+ecx*1]
    fa = c.xmm[7].f[0]; fb = F(c.ecx + 0x972AC0u);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027524A mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0027524E mulss xmm0, xmm3
    if (fa > fb) {  // 00275252 jbe 0x00275285
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 00275254 mulss xmm1, xmm4
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0027525B jbe 0x00275260
            c.xmm[0] = c.xmm[1];  // 0027525D movaps xmm0, xmm1
        }
        LoadSS(c, 1, R32(c.ecx + 0x972AC0u));  // 00275260 movss xmm1, dword ptr [ecx+0x972AC0]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275268 addss xmm1, xmm0
        fa = c.xmm[1].f[0]; fb = F(c.esp + c.ecx * 1);
        W32(c.ecx + 0x972AC0u, c.xmm[1].u[0]);  // 00275270 movss [ecx+0x972AC0], xmm1
        if (!(fa > fb)) goto loc_002752B8;  // 00275278 jbe 0x002752B8
        c.eax = R32(c.esp + c.ecx * 1);  // 0027527A mov eax, [esp+ecx*1]
        W32(c.ecx + 0x972AC0u, c.eax);  // 0027527D mov [ecx+0x972AC0], eax
        goto loc_002752B8;  // 00275283 jmp 0x002752B8
    }
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 00275285 mulss xmm1, xmm5
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0027528C jbe 0x00275291
        c.xmm[0] = c.xmm[1];  // 0027528E movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.ecx + 0x972AC0u));  // 00275291 movss xmm1, dword ptr [ecx+0x972AC0]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275299 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + c.ecx * 1));  // 0027529D movss xmm0, dword ptr [esp+ecx*1]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x972AC0u, c.xmm[1].u[0]);  // 002752A5 movss [ecx+0x972AC0], xmm1
    if (!(fa > fb)) goto loc_002752B8;  // 002752AD jbe 0x002752B8
    c.edx = R32(c.esp + c.ecx * 1);  // 002752AF mov edx, [esp+ecx*1]
    W32(c.ecx + 0x972AC0u, c.edx);  // 002752B2 mov [ecx+0x972AC0], edx
loc_002752B8:
    c.edx = R32(0x972ACCu);  // 002752B8 mov edx, [0x00972ACC]
loc_002752BE:
    c.ecx = c.ecx + 0x4u;  // 002752BE add ecx, 0x04
    if (int32_t(c.ecx) < int32_t(0xCu)) goto loc_002751E0;  // 002752C4 jl 0x002751E0
    LoadSS(c, 1, R32(0x9725D8u));  // 002752CA movss xmm1, dword ptr [0x009725D8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[6].f[0]));  // 002752D5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002752D9 jnp 0x00275344
        LoadSS(c, 0, R32(0x83EB24u));  // 002752DB movss xmm0, dword ptr [0x0083EB24]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00275378;  // 002752E6 jbe 0x00275378
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBA8u));  // 002752EC mulss xmm1, [0x0083EBA8]
        LoadSS(c, 0, R32(0x83EB20u));  // 002752F4 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002752FC subss xmm0, xmm1
        LoadSS(c, 1, R32(0x972AC0u));  // 00275300 movss xmm1, dword ptr [0x00972AC0]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275308 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi));  // 0027530C addss xmm1, [esi]
        W32(c.esi, c.xmm[1].u[0]);  // 00275310 movss [esi], xmm1
        LoadSS(c, 1, R32(0x972AC4u));  // 00275314 movss xmm1, dword ptr [0x00972AC4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027531C mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x4u));  // 00275320 addss xmm1, [esi+0x04]
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 00275325 movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(0x972AC8u));  // 0027532A movss xmm1, dword ptr [0x00972AC8]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00275332 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esi + 0x8u));  // 00275336 addss xmm1, [esi+0x08]
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 0027533B movss [esi+0x08], xmm1
        c.esp = c.esp + 0xCu;  // 00275340 add esp, 0x0C
        return Ret(c);  // 00275343 ret
    }
    LoadSS(c, 0, R32(c.esi));  // 00275344 movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x972AC0u));  // 00275348 addss xmm0, [0x00972AC0]
    W32(c.esi, c.xmm[0].u[0]);  // 00275350 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00275354 movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x972AC4u));  // 00275359 addss xmm0, [0x00972AC4]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00275361 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00275366 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x972AC8u));  // 0027536B addss xmm0, [0x00972AC8]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00275373 movss [esi+0x08], xmm0
loc_00275378:
    c.esp = c.esp + 0xCu;  // 00275378 add esp, 0x0C
    return Ret(c);  // 0027537B ret
}

// CG_AddGunMoveOffset (00276A30)
// CG_CalcGunMoveOffset on its own, kept at 0x00972a98 and added to origin
void CG_AddGunMoveOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00276A30 sub esp, 0x0C
    c.xmm[0] = X86Xmm{};  // 00276A33 xorps xmm0, xmm0
    Push(c, c.esi);  // 00276A36 push esi
    c.esi = c.esp + 0x4u;  // 00276A37 lea esi, [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00276A3B movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00276A41 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00276A47 movss [esp+0x04], xmm0
    CallAt(c, 0x00275380, 0x00276A52);  // 00276A4D call 0x00275380
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00276A52 movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00276A58 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 00276A5E movss xmm2, dword ptr [esp+0x0C]
    W32(0x972A98u, c.xmm[0].u[0]);  // 00276A64 movss [0x00972A98], xmm0
    W32(0x972A9Cu, c.xmm[1].u[0]);  // 00276A6C movss [0x00972A9C], xmm1
    W32(0x972AA0u, c.xmm[2].u[0]);  // 00276A74 movss [0x00972AA0], xmm2
    LoadSS(c, 3, R32(c.edi));  // 00276A7C movss xmm3, dword ptr [edi]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00276A80 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 00276A84 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276A89 addss xmm0, xmm1
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00276A8D movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 00276A92 movss xmm0, dword ptr [edi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00276A97 addss xmm0, xmm2
    W32(c.edi, c.xmm[3].u[0]);  // 00276A9B movss [edi], xmm3
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00276A9F movss [edi+0x08], xmm0
    c.esi = Pop(c);  // 00276AA4 pop esi
    c.esp = c.esp + 0xCu;  // 00276AA5 add esp, 0x0C
    return Ret(c);  // 00276AA8 ret
}

// CG_ShellShockViewKick (00276F70)
// shell shock's view kick (0x00973a5c sideways, 0x00973a60 up): a smooth random wander through the kick table
// (0x0082f4a0, 2 floats a step; Catmull-Rom between steps) at params +0x04 steps a ms and params +0x08 strength,
// easing out (3 - 2 s) s s over the last params +0x00 ms
void CG_ShellShockViewKick(X86Context& c) {
    c.ecx = c.eax;  // 00276F70 mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 00276F72 sub ecx, edi
    if (int32_t(c.ecx) <= 0) {  // 00276F76 jnle 0x00276F9A
        Push(c, 0x0u);  // 00276F78 push 0x00
        Push(c, 0x0u);  // 00276F7A push 0x00
        Push(c, 0x2u);  // 00276F7C push 0x02
        CallAt(c, 0x0005E5C0, 0x00276F83);  // 00276F7E call 0x0005E5C0
        c.xmm[0] = X86Xmm{};  // 00276F83 xorps xmm0, xmm0
        c.esp = c.esp + 0xCu;  // 00276F86 add esp, 0x0C
        W32(0x973A5Cu, c.xmm[0].u[0]);  // 00276F89 movss [0x00973A5C], xmm0
        W32(0x973A60u, c.xmm[0].u[0]);  // 00276F91 movss [0x00973A60], xmm0
        return Ret(c);  // 00276F99 ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00276F9A movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 00276FA2 push esi
    c.esi = R32(c.edx);  // 00276FA3 mov esi, [edx]
    if (int32_t(c.ecx) < int32_t(c.esi)) {  // 00276FA7 jnl 0x00276FB5
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00276FA9 cvtsi2ss xmm0, ecx
        c.xmm[1].f[0] = float(int32_t(c.esi));  // 00276FAD cvtsi2ss xmm1, esi
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00276FB1 divss xmm0, xmm1
    }
    LoadSS(c, 1, R32(0x83EC9Cu));  // 00276FB5 movss xmm1, dword ptr [0x0083EC9C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3Du));  // 00276FBD imul eax, eax, 0x3D
    c.xmm[2] = c.xmm[0];  // 00276FC0 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 00276FC3 mulss xmm2, [0x0083EBA8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00276FCB subss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00276FCF mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00276FD3 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x8u));  // 00276FD7 mulss xmm1, [edx+0x08]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00276FDC cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 00276FE0 mulss xmm0, [edx+0x04]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00276FE5 cvttss2si ecx, xmm0
    c.eax = c.eax + c.ecx;  // 00276FE9 add eax, ecx
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00276FEB cvtsi2ss xmm2, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00276FEF subss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 00276FF3 movaps xmm2, xmm0
    c.eax = c.eax & 0x7Fu;  // 00276FF6 and eax, 0x7F
    LoadSS(c, 4, R32(c.eax * 8 + 0x82F4A8u));  // 00276FF9 movss xmm4, dword ptr [eax*8+0x82F4A8]
    LoadSS(c, 5, R32(c.eax * 8 + 0x82F4A0u));  // 00277002 movss xmm5, dword ptr [eax*8+0x82F4A0]
    LoadSS(c, 3, R32(c.eax * 8 + 0x82F4B0u));  // 0027700B movss xmm3, dword ptr [eax*8+0x82F4B0]
    LoadSS(c, 0, R32(c.eax * 8 + 0x82F4B8u));  // 00277014 movss xmm0, dword ptr [eax*8+0x82F4B8]
    c.eax = c.eax * 8 + 0x82F4A0u;  // 0027701D lea eax, [eax*8+0x82F4A0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00277024 subss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00277028 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0027702C subss xmm0, xmm5
    c.xmm[6] = c.xmm[5];  // 00277030 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00277033 subss xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 00277037 subss xmm6, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027703B mulss xmm0, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0027703F addss xmm6, xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00277043 movss xmm0, dword ptr [eax+0x1C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 00277048 mulss xmm6, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 0027704C subss xmm3, xmm5
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 00277050 movss xmm5, dword ptr [eax+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 00277055 addss xmm6, xmm3
    LoadSS(c, 3, R32(c.eax + 0x14u));  // 00277059 movss xmm3, dword ptr [eax+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 0027705E mulss xmm6, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 00277062 addss xmm6, xmm4
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 00277066 movss xmm4, dword ptr [eax+0x0C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 0027706B mulss xmm6, xmm1
    W32(0x973A5Cu, c.xmm[6].u[0]);  // 0027706F movss [0x00973A5C], xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 00277077 subss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0027707B addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0027707F subss xmm0, xmm5
    c.xmm[6] = c.xmm[5];  // 00277083 movaps xmm6, xmm5
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 00277086 subss xmm6, xmm4
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[0].f[0];  // 0027708A subss xmm6, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027708E mulss xmm0, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 00277092 addss xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 00277096 mulss xmm6, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 0027709A subss xmm3, xmm5
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0027709E addss xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002770A2 mulss xmm6, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 002770A6 addss xmm6, xmm4
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 002770AA mulss xmm6, xmm1
    W32(0x973A60u, c.xmm[6].u[0]);  // 002770AE movss [0x00973A60], xmm6
    c.esi = Pop(c);  // 002770B6 pop esi
    return Ret(c);  // 002770B7 ret
}

// CG_ReadShellShockCvars (002770F0)
// the shell shock parameters from the shellshock cvars (their values read straight from the cvars' value fields):
// times in ms, the blends kept from 0 to 1, the sound alias name (14 characters at most)
void CG_ReadShellShockCvars(X86Context& c) {
    LoadSS(c, 2, R32(0x94A580u));  // 002770F0 movss xmm2, dword ptr [0x0094A580]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 002770F8 movss xmm0, dword ptr [0x0083EB9C]
    LoadSS(c, 1, R32(0x83EB24u));  // 00277100 movss xmm1, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00277108 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027710C addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00277110 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00277117 jnl 0x0027711E
        c.eax = 0x1u;  // 00277119 mov eax, 0x01
    }
    W32(c.esi + 0xCu, c.eax);  // 0027711E mov [esi+0x0C], eax
    LoadSS(c, 2, R32(0x94AFA8u));  // 00277121 movss xmm2, dword ptr [0x0094AFA8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00277129 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027712D addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00277131 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00277138 jnl 0x0027713F
        c.eax = 0x1u;  // 0027713A mov eax, 0x01
    }
    W32(c.esi + 0x10u, c.eax);  // 0027713F mov [esi+0x10], eax
    LoadSS(c, 2, R32(0x9480C0u));  // 00277142 movss xmm2, dword ptr [0x009480C0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0027714A mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0027714E addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 00277152 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00277159 jnl 0x00277160
        c.eax = 0x1u;  // 0027715B mov eax, 0x01
    }
    LoadSS(c, 2, R32(0x83EB4Cu));  // 00277160 movss xmm2, dword ptr [0x0083EB4C]
    W32(c.esi, c.eax);  // 00277168 mov [esi], eax
    LoadSS(c, 3, R32(0x94A610u));  // 0027716A movss xmm3, dword ptr [0x0094A610]
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 00277175 jbe 0x0027717A
        c.xmm[3] = c.xmm[2];  // 00277177 movaps xmm3, xmm2
    }
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];  // 0027717A divss xmm2, xmm3
    W32(c.esi + 0x4u, c.xmm[2].u[0]);  // 0027717E movss [esi+0x04], xmm2
    LoadSS(c, 2, R32(0x94B6F8u));  // 00277183 movss xmm2, dword ptr [0x0094B6F8]
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 0027718B movss [esi+0x08], xmm2
    c.edx = R32(0x949114u);  // 00277190 mov edx, [0x00949114]
    c.eax = 0u;  // 00277196 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 0027719A setnz al
    W32(c.esi + 0x14u, c.eax);  // 0027719D mov [esi+0x14], eax
    LoadSS(c, 2, R32(0x9484B0u));  // 002771A0 movss xmm2, dword ptr [0x009484B0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002771A8 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002771AC addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002771B0 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002771B7 jnl 0x002771BE
        c.eax = 0x1u;  // 002771B9 mov eax, 0x01
    }
    W32(c.esi + 0x18u, c.eax);  // 002771BE mov [esi+0x18], eax
    LoadSS(c, 2, R32(0x94C680u));  // 002771C1 movss xmm2, dword ptr [0x0094C680]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002771C9 mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002771CD addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002771D1 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002771D8 jnl 0x002771DF
        c.eax = 0x1u;  // 002771DA mov eax, 0x01
    }
    W32(c.esi + 0x1Cu, c.eax);  // 002771DF mov [esi+0x1C], eax
    LoadSS(c, 2, R32(0x94B038u));  // 002771E2 movss xmm2, dword ptr [0x0094B038]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002771EA mulss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002771EE addss xmm2, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002771F2 cvttss2si eax, xmm2
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002771F9 jnl 0x00277200
        c.eax = 0x1u;  // 002771FB mov eax, 0x01
    }
    W32(c.esi + 0x60u, c.eax);  // 00277200 mov [esi+0x60], eax
    LoadSS(c, 2, R32(0x94AE80u));  // 00277203 movss xmm2, dword ptr [0x0094AE80]
    Push(c, 0xFu);  // 0027720B push 0x0F
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0027720D mulss xmm2, xmm0
    c.edx = c.esi + 0x24u;  // 00277211 lea edx, [esi+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00277214 addss xmm2, xmm1
    Push(c, 0x94C2D0u);  // 00277218 push 0x94C2D0
    c.ecx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 0027721D cvttss2si ecx, xmm2
    Push(c, c.edx);  // 00277221 push edx
    W32(c.esi + 0x64u, c.ecx);  // 00277222 mov [esi+0x64], ecx
    CallAt(c, 0x001EED80, 0x0027722A);  // 00277225 call 0x001EED80
    c.xmm[0] = X86Xmm{};  // 0027722A xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB20u));  // 0027722D movss xmm2, dword ptr [0x0083EB20]
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00277235 mov byte ptr [esi+0x33], 0x00
    LoadSS(c, 1, R32(0x948D20u));  // 00277239 movss xmm1, dword ptr [0x00948D20]
    c.esp = c.esp + 0xCu;  // 00277241 add esp, 0x0C
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 00277247 jnbe 0x00277258
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0027724C jbe 0x00277253
            c.xmm[1] = c.xmm[2];  // 0027724E movaps xmm1, xmm2
            goto loc_0027725B;  // 00277251 jmp 0x0027725B
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0027725B;  // 00277256 jbe 0x0027725B
    }
    c.xmm[1] = c.xmm[0];  // 00277258 movaps xmm1, xmm0
loc_0027725B:
    LoadSS(c, 3, R32(0x83EB9Cu));  // 0027725B movss xmm3, dword ptr [0x0083EB9C]
    LoadSS(c, 4, R32(0x83EB24u));  // 00277263 movss xmm4, dword ptr [0x0083EB24]
    W32(c.esi + 0x20u, c.xmm[1].u[0]);  // 0027726B movss [esi+0x20], xmm1
    LoadSS(c, 1, R32(0x9498F0u));  // 00277270 movss xmm1, dword ptr [0x009498F0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00277278 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 0027727C addss xmm1, xmm4
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00277280 cvttss2si eax, xmm1
    W32(c.esi + 0x5Cu, c.eax);  // 00277284 mov [esi+0x5C], eax
    LoadSS(c, 1, R32(0x948420u));  // 00277287 movss xmm1, dword ptr [0x00948420]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 00277292 jnbe 0x002772A3
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00277297 jbe 0x0027729E
            c.xmm[1] = c.xmm[2];  // 00277299 movaps xmm1, xmm2
            goto loc_002772A6;  // 0027729C jmp 0x002772A6
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002772A6;  // 002772A1 jbe 0x002772A6
    }
    c.xmm[1] = c.xmm[0];  // 002772A3 movaps xmm1, xmm0
loc_002772A6:
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 002772A6 movss [esi+0x34], xmm1
    LoadSS(c, 1, R32(0x94B398u));  // 002772AB movss xmm1, dword ptr [0x0094B398]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002772B6 jnbe 0x002772C7
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002772BB jbe 0x002772C2
            c.xmm[1] = c.xmm[2];  // 002772BD movaps xmm1, xmm2
            goto loc_002772CA;  // 002772C0 jmp 0x002772CA
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002772CA;  // 002772C5 jbe 0x002772CA
    }
    c.xmm[1] = c.xmm[0];  // 002772C7 movaps xmm1, xmm0
loc_002772CA:
    W32(c.esi + 0x38u, c.xmm[1].u[0]);  // 002772CA movss [esi+0x38], xmm1
    LoadSS(c, 1, R32(0x947BB0u));  // 002772CF movss xmm1, dword ptr [0x00947BB0]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002772DA jnbe 0x002772EB
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002772DF jbe 0x002772E6
            c.xmm[1] = c.xmm[2];  // 002772E1 movaps xmm1, xmm2
            goto loc_002772EE;  // 002772E4 jmp 0x002772EE
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002772EE;  // 002772E9 jbe 0x002772EE
    }
    c.xmm[1] = c.xmm[0];  // 002772EB movaps xmm1, xmm0
loc_002772EE:
    W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 002772EE movss [esi+0x44], xmm1
    LoadSS(c, 1, R32(0x947C40u));  // 002772F3 movss xmm1, dword ptr [0x00947C40]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002772FE jnbe 0x0027730F
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00277303 jbe 0x0027730A
            c.xmm[1] = c.xmm[2];  // 00277305 movaps xmm1, xmm2
            goto loc_00277312;  // 00277308 jmp 0x00277312
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00277312;  // 0027730D jbe 0x00277312
    }
    c.xmm[1] = c.xmm[0];  // 0027730F movaps xmm1, xmm0
loc_00277312:
    W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 00277312 movss [esi+0x48], xmm1
    LoadSS(c, 1, R32(0x94BED8u));  // 00277317 movss xmm1, dword ptr [0x0094BED8]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 00277322 jnbe 0x00277333
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00277327 jbe 0x0027732E
            c.xmm[1] = c.xmm[2];  // 00277329 movaps xmm1, xmm2
            goto loc_00277336;  // 0027732C jmp 0x00277336
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_00277336;  // 00277331 jbe 0x00277336
    }
    c.xmm[1] = c.xmm[0];  // 00277333 movaps xmm1, xmm0
loc_00277336:
    W32(c.esi + 0x40u, c.xmm[1].u[0]);  // 00277336 movss [esi+0x40], xmm1
    LoadSS(c, 1, R32(0x94A850u));  // 0027733B movss xmm1, dword ptr [0x0094A850]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 00277346 jnbe 0x00277357
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0027734B jbe 0x00277352
            c.xmm[1] = c.xmm[2];  // 0027734D movaps xmm1, xmm2
            goto loc_0027735A;  // 00277350 jmp 0x0027735A
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0027735A;  // 00277355 jbe 0x0027735A
    }
    c.xmm[1] = c.xmm[0];  // 00277357 movaps xmm1, xmm0
loc_0027735A:
    W32(c.esi + 0x3Cu, c.xmm[1].u[0]);  // 0027735A movss [esi+0x3C], xmm1
    LoadSS(c, 1, R32(0x94A730u));  // 0027735F movss xmm1, dword ptr [0x0094A730]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 0027736A jnbe 0x0027737B
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 0027736F jbe 0x00277376
            c.xmm[1] = c.xmm[2];  // 00277371 movaps xmm1, xmm2
            goto loc_0027737E;  // 00277374 jmp 0x0027737E
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0027737E;  // 00277379 jbe 0x0027737E
    }
    c.xmm[1] = c.xmm[0];  // 0027737B movaps xmm1, xmm0
loc_0027737E:
    W32(c.esi + 0x4Cu, c.xmm[1].u[0]);  // 0027737E movss [esi+0x4C], xmm1
    LoadSS(c, 1, R32(0x94B0C8u));  // 00277383 movss xmm1, dword ptr [0x0094B0C8]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 0027738E jnbe 0x0027739F
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 00277393 jbe 0x0027739A
            c.xmm[1] = c.xmm[2];  // 00277395 movaps xmm1, xmm2
            goto loc_002773A2;  // 00277398 jmp 0x002773A2
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002773A2;  // 0027739D jbe 0x002773A2
    }
    c.xmm[1] = c.xmm[0];  // 0027739F movaps xmm1, xmm0
loc_002773A2:
    W32(c.esi + 0x50u, c.xmm[1].u[0]);  // 002773A2 movss [esi+0x50], xmm1
    LoadSS(c, 1, R32(0x948270u));  // 002773A7 movss xmm1, dword ptr [0x00948270]
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) {  // 002773B2 jnbe 0x002773C3
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002773B7 jbe 0x002773BE
            c.xmm[1] = c.xmm[2];  // 002773B9 movaps xmm1, xmm2
            goto loc_002773C6;  // 002773BC jmp 0x002773C6
        }
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002773C6;  // 002773C1 jbe 0x002773C6
    }
    c.xmm[1] = c.xmm[0];  // 002773C3 movaps xmm1, xmm0
loc_002773C6:
    W32(c.esi + 0x54u, c.xmm[1].u[0]);  // 002773C6 movss [esi+0x54], xmm1
    LoadSS(c, 1, R32(0x948150u));  // 002773CB movss xmm1, dword ptr [0x00948150]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002773EA;  // 002773D6 jnbe 0x002773EA
    if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002773DB jbe 0x002773E2
        c.xmm[0] = c.xmm[2];  // 002773DD movaps xmm0, xmm2
        goto loc_002773EA;  // 002773E0 jmp 0x002773EA
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002773EA;  // 002773E5 jnbe 0x002773EA
    c.xmm[0] = c.xmm[1];  // 002773E7 movaps xmm0, xmm1
loc_002773EA:
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 002773EA movss [esi+0x58], xmm0
    c.edx = R32(0x94C35Cu);  // 002773EF mov edx, [0x0094C35C]
    c.ecx = 0u;  // 002773F5 xor ecx, ecx
    SetLow8(c.ecx, (c.edx != 0) ? 1u : 0u);  // 002773F9 setnz cl
    W32(c.esi + 0x68u, c.ecx);  // 002773FC mov [esi+0x68], ecx
    LoadSS(c, 0, R32(0x948B70u));  // 002773FF movss xmm0, dword ptr [0x00948B70]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00277407 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0027740B addss xmm0, xmm4
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0027740F cvttss2si eax, xmm0
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 00277416 jnl 0x0027741D
        c.eax = 0x1u;  // 00277418 mov eax, 0x01
    }
    W32(c.esi + 0x6Cu, c.eax);  // 0027741D mov [esi+0x6C], eax
    LoadSS(c, 0, R32(0x94B4B8u));  // 00277420 movss xmm0, dword ptr [0x0094B4B8]
    W32(c.esi + 0x74u, c.xmm[0].u[0]);  // 00277428 movss [esi+0x74], xmm0
    LoadSS(c, 0, R32(0x947B20u));  // 0027742D movss xmm0, dword ptr [0x00947B20]
    W32(c.esi + 0x78u, c.xmm[0].u[0]);  // 00277435 movss [esi+0x78], xmm0
    LoadSS(c, 0, R32(0x94C710u));  // 0027743A movss xmm0, dword ptr [0x0094C710]
    W32(c.esi + 0x70u, c.xmm[0].u[0]);  // 00277442 movss [esi+0x70], xmm0
    return Ret(c);  // 00277447 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00275040) { decomp::exact::CG_CalcGunRotOffset(ctx); }
DECOMP_FUNC(00276A30) { decomp::exact::CG_AddGunMoveOffset(ctx); }
DECOMP_FUNC(00276F70) { decomp::exact::CG_ShellShockViewKick(ctx); }
DECOMP_FUNC(002770F0) { decomp::exact::CG_ReadShellShockCvars(ctx); }
