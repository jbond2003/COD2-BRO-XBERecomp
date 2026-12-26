// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_DrawStatusLabel (0027D180)
// CG_DrawStatusLabel: the status label (config string 0x9606ec) drawn when it is set and not 0x832430 (stricmp
// 0x1f1443): its colour from config string 0x9606f0's number (atof) clamped to 0..1, red to yellow up to the double
// 0.5 (0x83ecb0), yellow to green above it (the scale 0x83eba8), drawn at 345, 217, scale 1/3, style 3 by the text
// draw pointer 0x928578; below it at 345, 235 in white with the alpha 0x83ed28, config string 0x9606f4's text through
// 0x27b9f0 (eax the text, the default 0x83521c). The colour is a local of the game's frame
void CG_DrawStatusLabel(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(0x9606ECu);  // 0027D180 mov eax, [0x009606EC]
    c.esp = c.esp - 0x14u;  // 0027D185 sub esp, 0x14
    if (c.eax == 0) goto loc_0027D2E8;  // 0027D18A jz 0x0027D2E8
    Push(c, c.esi);  // 0027D190 push esi
    c.esi = c.eax + 0x6u;  // 0027D191 lea esi, [eax+0x06]
    if (c.esi == 0) goto loc_0027D2E7;  // 0027D196 jz 0x0027D2E7
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0027D2E7;  // 0027D19F jz 0x0027D2E7
    Push(c, 0x832430u);  // 0027D1A5 push 0x832430
    Push(c, c.esi);  // 0027D1AA push esi
    CallAt(c, 0x001F1443, 0x0027D1B0);  // 0027D1AB call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0027D1B0 add esp, 0x08
    if (c.eax == 0) goto loc_0027D2E7;  // 0027D1B5 jz 0x0027D2E7
    c.eax = R32(0x9606F0u);  // 0027D1BB mov eax, [0x009606F0]
    if (c.eax != 0) {  // 0027D1C2 jz 0x0027D1C9
        c.eax = c.eax + 0x6u;  // 0027D1C4 add eax, 0x06
        goto loc_0027D1CB;  // 0027D1C7 jmp 0x0027D1CB
    }
    c.eax = 0u;  // 0027D1C9 xor eax, eax
loc_0027D1CB:
    Push(c, c.eax);  // 0027D1CB push eax
    CallAt(c, 0x001EF056, 0x0027D1D1);  // 0027D1CC call 0x001EF056
    FstpF(c, c.esp + 0x8u);  // 0027D1D1 fstp [esp+0x08]
    x87_push(c, double(F(0x83EB20u)));  // 0027D1D5 fld [0x0083EB20]
    LoadSS(c, 1, R32(0x83EB20u));  // 0027D1DB movss xmm1, dword ptr [0x0083EB20]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0027D1E3 fld [esp+0x08]
    c.xmm[2] = X86Xmm{};  // 0027D1E7 xorps xmm2, xmm2
    c.esp = c.esp + 0x4u;  // 0027D1EA add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027D1ED fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027D1EF fstp st0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0027D1F1 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0027D1F7 movss [esp+0x10], xmm2
    if (da > db) {  // 0027D1FD jbe 0x0027D204
        c.xmm[0] = c.xmm[1];  // 0027D1FF movaps xmm0, xmm1
        goto loc_0027D212;  // 0027D202 jmp 0x0027D212
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0027D204 movss xmm0, dword ptr [esp+0x04]
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0027D218;  // 0027D20D jbe 0x0027D218
    c.xmm[0] = c.xmm[2];  // 0027D20F movaps xmm0, xmm2
loc_0027D212:
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027D212 movss [esp+0x04], xmm0
loc_0027D218:
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 0027D218 fld [0x0083ECB0]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0027D21E fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0027D222 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0027D224 fstp st0
    if (da > db) {  // 0027D226 jbe 0x0027D245
        c.xmm[2] = c.xmm[1];  // 0027D228 movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0027D22B subss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 0027D22F mulss xmm2, [0x0083EBA8]
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0027D237 movss [esp+0x08], xmm2
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027D23D movss [esp+0x0C], xmm1
        goto loc_0027D259;  // 0027D243 jmp 0x0027D259
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0027D245 mulss xmm0, [0x0083EBA8]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0027D24D movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027D253 movss [esp+0x0C], xmm0
loc_0027D259:
    Push(c, 0x3u);  // 0027D259 push 0x03
    Push(c, 0x0u);  // 0027D25B push 0x00
    Push(c, 0x0u);  // 0027D25D push 0x00
    Push(c, c.esi);  // 0027D25F push esi
    c.eax = c.esp + 0x18u;  // 0027D260 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0027D264 push eax
    Push(c, 0x3EAAAAABu);  // 0027D265 push 0x3EAAAAAB
    Push(c, 0x0u);  // 0027D26A push 0x00
    Push(c, 0x43590000u);  // 0027D26C push 0x43590000
    Push(c, 0x43AC8000u);  // 0027D271 push 0x43AC8000
    CallAt(c, R32(0x928578u), 0x0027D27C);  // 0027D276 call [0x00928578]
    c.eax = R32(0x9606F4u);  // 0027D27C mov eax, [0x009606F4]
    c.esp = c.esp + 0x24u;  // 0027D281 add esp, 0x24
    if (c.eax != 0) {  // 0027D286 jz 0x0027D28D
        c.eax = c.eax + 0x6u;  // 0027D288 add eax, 0x06
        goto loc_0027D28F;  // 0027D28B jmp 0x0027D28F
    }
    c.eax = 0u;  // 0027D28D xor eax, eax
loc_0027D28F:
    Push(c, 0x83521Cu);  // 0027D28F push 0x83521C
    CallAt(c, 0x0027B9F0, 0x0027D299);  // 0027D294 call 0x0027B9F0
    LoadSS(c, 0, R32(0x83EB20u));  // 0027D299 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x3u);  // 0027D2A1 push 0x03
    Push(c, 0x0u);  // 0027D2A3 push 0x00
    Push(c, 0x0u);  // 0027D2A5 push 0x00
    Push(c, c.eax);  // 0027D2A7 push eax
    c.ecx = c.esp + 0x1Cu;  // 0027D2A8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0027D2AC push ecx
    Push(c, 0x3EAAAAABu);  // 0027D2AD push 0x3EAAAAAB
    Push(c, 0x0u);  // 0027D2B2 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027D2B4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027D2BA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027D2C0 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83ED28u));  // 0027D2C6 movss xmm0, dword ptr [0x0083ED28]
    Push(c, 0x436B0000u);  // 0027D2CE push 0x436B0000
    Push(c, 0x43AC8000u);  // 0027D2D3 push 0x43AC8000
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0027D2D8 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x928578u), 0x0027D2E4);  // 0027D2DE call [0x00928578]
    c.esp = c.esp + 0x28u;  // 0027D2E4 add esp, 0x28
loc_0027D2E7:
    c.esi = Pop(c);  // 0027D2E7 pop esi
loc_0027D2E8:
    c.esp = c.esp + 0x14u;  // 0027D2E8 add esp, 0x14
    return Ret(c);  // 0027D2EB ret
}

// CG_SetInitialSnapshot (0027E2F0)
// the first snapshot of a level (in eax): cg.snap and the times set from it, the client entities' +0x418 cleared; when
// 0x94a974 is set, a fade in from black and the loading screen's menu closed (its kind by 0x8dce48), and for a menu
// system of kind 6 the in-game menus reset, the free sound handles' 0x2c3400 run, and a jump to 0x2d57c0 in place of
// the return (its eax is the result then)
void CG_SetInitialSnapshot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x97D36Cu);  // 0027E2F0 mov edx, [0x0097D36C]
    Push(c, c.ebx);  // 0027E2F6 push ebx
    c.ebx = 0x1u;  // 0027E2F7 mov ebx, 0x01
    W32(0x971AA8u, c.eax);  // 0027E2FC mov [0x00971AA8], eax
    W32(0x971AA4u, c.ebx);  // 0027E301 mov [0x00971AA4], ebx
    c.ecx = R32(c.eax + 0x8Cu);  // 0027E307 mov ecx, [eax+0x8C]
    W32(0x971A84u, c.ecx);  // 0027E30D mov [0x00971A84], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0027E313 mov ecx, [eax+0x04]
    c.eax = 0x97D370u;  // 0027E316 mov eax, 0x97D370
    c.edx = c.edx * 4 + 0x97D370u;  // 0027E31B lea edx, [edx*4+0x97D370]
    ua = c.edx; ub = c.eax;
    W32(0x97253Cu, c.ecx);  // 0027E324 mov [0x0097253C], ecx
    W32(0x972540u, c.ecx);  // 0027E32A mov [0x00972540], ecx
    if (ua == ub) goto loc_0027E34F;  // 0027E330 jz 0x0027E34F
loc_0027E332:
    c.ecx = R32(c.eax);  // 0027E332 mov ecx, [eax]
    if (c.ecx != 0) {  // 0027E336 jz 0x0027E342
        W32(c.ecx + 0x418u, 0x0u);  // 0027E338 mov dword ptr [ecx+0x418], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0027E342 add eax, 0x04
    if (c.eax != c.edx) goto loc_0027E332;  // 0027E347 jnz 0x0027E332
    c.ecx = R32(0x97253Cu);  // 0027E349 mov ecx, [0x0097253C]
loc_0027E34F:
    c.eax = R32(0x94A974u);  // 0027E34F mov eax, [0x0094A974]
    if (c.eax == 0) goto loc_0027E537;  // 0027E356 jz 0x0027E537
    LoadSS(c, 0, R32(0x83EB20u));  // 0027E35C movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.esi);  // 0027E364 push esi
    Push(c, c.ebx);  // 0027E365 push ebx
    Push(c, 0x82E058u);  // 0027E366 push 0x82E058
    Push(c, 0x82CA00u);  // 0027E36B push 0x82CA00
    W32(0x9730B8u, c.xmm[0].u[0]);  // 0027E370 movss [0x009730B8], xmm0
    W32(0x9730C0u, c.ecx);  // 0027E378 mov [0x009730C0], ecx
    W32(0x9730C4u, 0x0u);  // 0027E37E mov dword ptr [0x009730C4], 0x00
    W32(0x9730BCu, c.xmm[0].u[0]);  // 0027E388 movss [0x009730BC], xmm0
    CallAt(c, 0x0029C030, 0x0027E395);  // 0027E390 call 0x0029C030
    c.eax = R32(0x8DCE48u);  // 0027E395 mov eax, [0x008DCE48]
    c.esp = c.esp + 0xCu;  // 0027E39A add esp, 0x0C
    ua = c.eax;
    W32(0x92BDF4u, 0x2u);  // 0027E39F mov dword ptr [0x0092BDF4], 0x02
    W8(0x8D50DDu, uint8_t((c.ebx & 0xFF)));  // 0027E3A9 mov byte ptr [0x008D50DD], bl
    if (int32_t(ua) <= 0) {  // 0027E3AF jnle 0x0027E3E4
        c.edx = R32(0x95F8FCu);  // 0027E3B1 mov edx, [0x0095F8FC]
        c.eax = R32(c.edx + 0x4u);  // 0027E3B7 mov eax, [edx+0x04]
        c.esi = R32(c.eax + 0x14u);  // 0027E3BA mov esi, [eax+0x14]
        SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0027E3BD mov al, byte ptr [0x0093FCD0]
        ua = (c.eax & 0xFF);
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0027E3C4 mov byte ptr [esi+0x38], bl
        if (ua != 0) {  // 0027E3C7 jz 0x0027E3D2
            c.edx = R32(c.esi);  // 0027E3C9 mov edx, [esi]
            Push(c, 0x0u);  // 0027E3CB push 0x00
            c.ecx = c.esi;  // 0027E3CD mov ecx, esi
            CallAt(c, R32(c.edx + 0x60u), 0x0027E3D2);  // 0027E3CF call [edx+0x60]
        }
        c.ecx = R32(c.esi + 0x58u);  // 0027E3D2 mov ecx, [esi+0x58]
        c.eax = R32(c.ecx);  // 0027E3D5 mov eax, [ecx]
        Push(c, 0x82BCD4u);  // 0027E3D7 push 0x82BCD4
        CallAt(c, R32(c.eax + 0x6Cu), 0x0027E3DF);  // 0027E3DC call [eax+0x6C]
        goto loc_0027E494;  // 0027E3DF jmp 0x0027E494
    }
    ua = c.eax; ub = 0x5u;
    Push(c, 0x40000000u);  // 0027E3E7 push 0x40000000
    if (int32_t(ua) <= int32_t(ub)) {  // 0027E3EC jnle 0x0027E41E
        c.ecx = R32(0x95F8FCu);  // 0027E3EE mov ecx, [0x0095F8FC]
        c.edx = R32(c.ecx + 0x4u);  // 0027E3F4 mov edx, [ecx+0x04]
        c.esi = R32(c.edx + 0xCu);  // 0027E3F7 mov esi, [edx+0x0C]
        c.eax = c.esi;  // 0027E3FA mov eax, esi
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0027E3FC mov byte ptr [esi+0x38], bl
        CallAt(c, 0x003134E0, 0x0027E404);  // 0027E3FF call 0x003134E0
        SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0027E404 mov al, byte ptr [0x0093FCD0]
        if ((c.eax & 0xFF) != 0) {  // 0027E40B jz 0x0027E416
            c.eax = R32(c.esi);  // 0027E40D mov eax, [esi]
            Push(c, 0x0u);  // 0027E40F push 0x00
            c.ecx = c.esi;  // 0027E411 mov ecx, esi
            CallAt(c, R32(c.eax + 0x60u), 0x0027E416);  // 0027E413 call [eax+0x60]
        }
        c.ecx = R32(c.esi + 0x124u);  // 0027E416 mov ecx, [esi+0x124]
        goto loc_0027E48A;  // 0027E41C jmp 0x0027E48A
    }
    if (int32_t(c.eax) <= int32_t(0x8u)) {  // 0027E421 jnle 0x0027E45C
        c.eax = R32(0x95F8FCu);  // 0027E423 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 0027E428 mov ecx, [eax+0x04]
        c.esi = R32(c.ecx + 0x10u);  // 0027E42B mov esi, [ecx+0x10]
        c.eax = c.esi;  // 0027E42E mov eax, esi
        W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0027E430 mov byte ptr [esi+0x38], bl
        CallAt(c, 0x00313240, 0x0027E438);  // 0027E433 call 0x00313240
        SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0027E438 mov al, byte ptr [0x0093FCD0]
        if ((c.eax & 0xFF) != 0) {  // 0027E43F jz 0x0027E44A
            c.edx = R32(c.esi);  // 0027E441 mov edx, [esi]
            Push(c, 0x0u);  // 0027E443 push 0x00
            c.ecx = c.esi;  // 0027E445 mov ecx, esi
            CallAt(c, R32(c.edx + 0x60u), 0x0027E44A);  // 0027E447 call [edx+0x60]
        }
        c.ecx = R32(c.esi + 0xA8u);  // 0027E44A mov ecx, [esi+0xA8]
        c.eax = R32(c.ecx);  // 0027E450 mov eax, [ecx]
        Push(c, 0x82BCD4u);  // 0027E452 push 0x82BCD4
        CallAt(c, R32(c.eax + 0x6Cu), 0x0027E45A);  // 0027E457 call [eax+0x6C]
        goto loc_0027E494;  // 0027E45A jmp 0x0027E494
    }
    c.ecx = R32(0x95F8FCu);  // 0027E45C mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0027E462 mov edx, [ecx+0x04]
    c.esi = R32(c.edx + 0x8u);  // 0027E465 mov esi, [edx+0x08]
    c.eax = c.esi;  // 0027E468 mov eax, esi
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0027E46A mov byte ptr [esi+0x38], bl
    CallAt(c, 0x00313790, 0x0027E472);  // 0027E46D call 0x00313790
    SetLow8(c.eax, uint32_t(R8(0x93FCD0u)));  // 0027E472 mov al, byte ptr [0x0093FCD0]
    if ((c.eax & 0xFF) != 0) {  // 0027E479 jz 0x0027E484
        c.eax = R32(c.esi);  // 0027E47B mov eax, [esi]
        Push(c, 0x0u);  // 0027E47D push 0x00
        c.ecx = c.esi;  // 0027E47F mov ecx, esi
        CallAt(c, R32(c.eax + 0x60u), 0x0027E484);  // 0027E481 call [eax+0x60]
    }
    c.ecx = R32(c.esi + 0x10Cu);  // 0027E484 mov ecx, [esi+0x10C]
loc_0027E48A:
    c.edx = R32(c.ecx);  // 0027E48A mov edx, [ecx]
    Push(c, 0x82BCD4u);  // 0027E48C push 0x82BCD4
    CallAt(c, R32(c.edx + 0x6Cu), 0x0027E494);  // 0027E491 call [edx+0x6C]
loc_0027E494:
    c.eax = R32(0x95F8FCu);  // 0027E494 mov eax, [0x0095F8FC]
    if (R32(c.eax + 0xCu) != 0x6u) goto loc_0027E536;  // 0027E49D jnz 0x0027E536
    c.eax = R32(c.eax + 0x4u);  // 0027E4A3 mov eax, [eax+0x04]
    c.esi = R32(c.eax + 0x18u);  // 0027E4A6 mov esi, [eax+0x18]
    c.ecx = R32(c.esi + 0x4u);  // 0027E4A9 mov ecx, [esi+0x04]
    W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0027E4AC mov byte ptr [esi+0x5C], bl
    c.ecx = R32(c.ecx);  // 0027E4AF mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 0027E4B1 mov edx, [ecx]
    Push(c, c.edi);  // 0027E4B3 push edi
    Push(c, 0x82DFEBu);  // 0027E4B4 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0027E4BC);  // 0027E4B9 call [edx+0x34]
    Push(c, c.ebx);  // 0027E4BC push ebx
    Push(c, 0x82E098u);  // 0027E4BD push 0x82E098
    Push(c, 0x82CA00u);  // 0027E4C2 push 0x82CA00
    W32(0x8D9D48u, c.ebx);  // 0027E4C7 mov [0x008D9D48], ebx
    W8(c.esi + 0x54u, uint8_t(0x0u));  // 0027E4CD mov byte ptr [esi+0x54], 0x00
    CallAt(c, 0x0029C030, 0x0027E4D6);  // 0027E4D1 call 0x0029C030
    c.eax = 0x82BC74u;  // 0027E4D6 mov eax, 0x82BC74
    CallAt(c, 0x002AABB0, 0x0027E4E0);  // 0027E4DB call 0x002AABB0
    Push(c, c.ebx);  // 0027E4E0 push ebx
    Push(c, 0x82E098u);  // 0027E4E1 push 0x82E098
    Push(c, 0x82BC68u);  // 0027E4E6 push 0x82BC68
    CallAt(c, 0x0029C030, 0x0027E4F0);  // 0027E4EB call 0x0029C030
    c.edi = R32(0x95F4C4u);  // 0027E4F0 mov edi, [0x0095F4C4]
    c.esp = c.esp + 0x18u;  // 0027E4F6 add esp, 0x18
    W8(0x95F919u, uint8_t(0x0u));  // 0027E4F9 mov byte ptr [0x0095F919], 0x00
    c.esi = 0x200u;  // 0027E500 mov esi, 0x200
loc_0027E505:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x8u)));  // 0027E505 mov al, byte ptr [edi+0x08]
    if ((c.eax & 0xFF) == 0) {  // 0027E50A jnz 0x0027E511
        CallAt(c, 0x002C3400, 0x0027E511);  // 0027E50C call 0x002C3400
    }
    c.edi = c.edi + 0x30u;  // 0027E511 add edi, 0x30
    c.esi = c.esi - 1u;  // 0027E514 dec esi
    if (c.esi != 0) goto loc_0027E505;  // 0027E515 jnz 0x0027E505
    c.eax = R32(0x95F4C4u);  // 0027E517 mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BA0, 0x0027E521);  // 0027E51C call 0x002B6BA0
    c.eax = R32(0x92BDF4u);  // 0027E521 mov eax, [0x0092BDF4]
    c.edi = Pop(c);  // 0027E526 pop edi
    c.eax = c.eax & 0xFFFFFFFDu;  // 0027E527 and eax, 0xFFFFFFFD
    c.esi = Pop(c);  // 0027E52A pop esi
    W32(0x92BDF4u, c.eax);  // 0027E52B mov [0x0092BDF4], eax
    c.ebx = Pop(c);  // 0027E530 pop ebx
    return Jump(c, 0x002D57C0);  // 0027E531 jmp 0x002D57C0
loc_0027E536:
    c.esi = Pop(c);  // 0027E536 pop esi
loc_0027E537:
    c.ebx = Pop(c);  // 0027E537 pop ebx
    return Ret(c);  // 0027E538 ret
}

// CG_DrawHudElemMaterial (0027F040)
// CG_DrawHudElemMaterial: a HUD element's material (+0x38) drawn, unless hidden by 0x93FCD8 or without one: its
// width and height scaled in over time (ElemSize), x from the draw info's left (+4) and width (+0xc) by the
// alignment (+0x18: 0 left, 1 centre, 2 right, else 0; the game places by the height), its colour (+0x30);
// rotated (0x27CF40, the angle +0x78 in xmm0) unless the angle is exactly 0x83EAFC (0x2779E0, the material in eax)
void CG_DrawHudElemMaterial(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x93FCD8u);  // 0027F040 mov eax, [0x0093FCD8]
    c.ecx = R32(c.eax + 0x20u);  // 0027F045 mov ecx, [eax+0x20]
    c.esp = c.esp - 0xCu;  // 0027F048 sub esp, 0x0C
    if (c.ecx != 0) goto loc_0027F1E0;  // 0027F04D jnz 0x0027F1E0
    c.eax = R32(c.esi + 0x38u);  // 0027F053 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_0027F1E0;  // 0027F058 jz 0x0027F1E0
    c.eax = R32(c.esi + 0x30u);  // 0027F05E mov eax, [esi+0x30]
    ua = c.eax;
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027F063 cvtsi2ss xmm1, eax
    if (ua == 0) {  // 0027F067 jnz 0x0027F06E
        LoadSS(c, 1, R32(c.ebx + 0x28u));  // 0027F069 movss xmm1, dword ptr [ebx+0x28]
    }
    c.edx = R32(c.esi + 0x48u);  // 0027F06E mov edx, [esi+0x48]
    ua = c.edx;
    LoadSS(c, 0, R32(0x83EB20u));  // 0027F073 movss xmm0, dword ptr [0x0083EB20]
    c.eax = R32(0x97253Cu);  // 0027F07B mov eax, [0x0097253C]
    Push(c, c.edi);  // 0027F080 push edi
    if (int32_t(ua) <= 0) goto loc_0027F0C5;  // 0027F081 jle 0x0027F0C5
    c.edi = R32(c.esi + 0x44u);  // 0027F083 mov edi, [esi+0x44]
    c.ecx = c.eax;  // 0027F086 mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0027F088 sub ecx, edi
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_0027F0C5;  // 0027F08C jnl 0x0027F0C5
    c.edi = R32(c.esi + 0x3Cu);  // 0027F08E mov edi, [esi+0x3C]
    ua = c.edi;
    c.xmm[2].f[0] = float(int32_t(c.edi));  // 0027F093 cvtsi2ss xmm2, edi
    if (ua == 0) {  // 0027F097 jnz 0x0027F09E
        LoadSS(c, 2, R32(c.ebx + 0x28u));  // 0027F099 movss xmm2, dword ptr [ebx+0x28]
    }
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0027F09E cvtsi2ss xmm3, edx
    c.xmm[4] = c.xmm[0];  // 0027F0A2 movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 0027F0A5 divss xmm4, xmm3
    c.xmm[3].f[0] = float(int32_t(c.ecx));  // 0027F0A9 cvtsi2ss xmm3, ecx
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0027F0AD mulss xmm4, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027F0B1 subss xmm1, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0027F0B5 mulss xmm4, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0027F0B9 addss xmm4, xmm2
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 0027F0BD movss [esp+0x0C], xmm4
    goto loc_0027F0CB;  // 0027F0C3 jmp 0x0027F0CB
loc_0027F0C5:
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0027F0C5 movss [esp+0x0C], xmm1
loc_0027F0CB:
    c.ecx = R32(c.esi + 0x34u);  // 0027F0CB mov ecx, [esi+0x34]
    ua = c.ecx;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0027F0D0 cvtsi2ss xmm1, ecx
    if (ua == 0) {  // 0027F0D4 jnz 0x0027F0DB
        LoadSS(c, 1, R32(c.ebx + 0x28u));  // 0027F0D6 movss xmm1, dword ptr [ebx+0x28]
    }
    if (int32_t(c.edx) <= 0) goto loc_0027F114;  // 0027F0DD jle 0x0027F114
    c.eax = c.eax - R32(c.esi + 0x44u);  // 0027F0DF sub eax, [esi+0x44]
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_0027F114;  // 0027F0E4 jnl 0x0027F114
    c.ecx = R32(c.esi + 0x40u);  // 0027F0E6 mov ecx, [esi+0x40]
    ua = c.ecx;
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0027F0EB cvtsi2ss xmm2, ecx
    if (ua == 0) {  // 0027F0EF jnz 0x0027F0F6
        LoadSS(c, 2, R32(c.ebx + 0x28u));  // 0027F0F1 movss xmm2, dword ptr [ebx+0x28]
    }
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 0027F0F6 cvtsi2ss xmm3, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 0027F0FA divss xmm0, xmm3
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 0027F0FE cvtsi2ss xmm3, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0027F102 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0027F106 subss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027F10A mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027F10E addss xmm0, xmm2
    goto loc_0027F117;  // 0027F112 jmp 0x0027F117
loc_0027F114:
    c.xmm[0] = c.xmm[1];  // 0027F114 movaps xmm0, xmm1
loc_0027F117:
    c.eax = R32(c.esi + 0x18u);  // 0027F117 mov eax, [esi+0x18]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0027F11A sub eax, 0x00
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027F11D movss [esp+0x08], xmm0
    c.edi = Pop(c);  // 0027F123 pop edi
    if (ua != ub) {  // 0027F124 jz 0x0027F163
        c.eax = c.eax - 1u;  // 0027F126 dec eax
        if (c.eax != 0) {  // 0027F127 jz 0x0027F146
            c.eax = c.eax - 1u;  // 0027F129 dec eax
            if (c.eax != 0) {  // 0027F12A jz 0x0027F131
                c.xmm[0] = X86Xmm{};  // 0027F12C xorps xmm0, xmm0
                goto loc_0027F168;  // 0027F12F jmp 0x0027F168
            }
            LoadSS(c, 1, R32(c.ebx + 0xCu));  // 0027F131 movss xmm1, dword ptr [ebx+0x0C]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 0027F136 addss xmm1, [ebx+0x04]
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027F13B subss xmm1, xmm0
            W32(c.esp, c.xmm[1].u[0]);  // 0027F13F movss [esp], xmm1
            goto loc_0027F16D;  // 0027F144 jmp 0x0027F16D
        }
        LoadSS(c, 1, R32(c.ebx + 0xCu));  // 0027F146 movss xmm1, dword ptr [ebx+0x0C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0027F14B subss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0027F14F mulss xmm1, [0x0083EB24]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 0027F157 addss xmm1, [ebx+0x04]
        W32(c.esp, c.xmm[1].u[0]);  // 0027F15C movss [esp], xmm1
        goto loc_0027F16D;  // 0027F161 jmp 0x0027F16D
    }
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0027F163 movss xmm0, dword ptr [ebx+0x04]
loc_0027F168:
    W32(c.esp, c.xmm[0].u[0]);  // 0027F168 movss [esp], xmm0
loc_0027F16D:
    c.ecx = c.ebx + 0x30u;  // 0027F16D lea ecx, [ebx+0x30]
    Push(c, c.ecx);  // 0027F170 push ecx
    CallAt(c, R32(0x92852Cu), 0x0027F177);  // 0027F171 call [0x0092852C]
    LoadSS(c, 0, R32(c.esi + 0x78u));  // 0027F177 movss xmm0, dword ptr [esi+0x78]
    c.esp = c.esp + 0x4u;  // 0027F17C add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0027F186 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0027F18A jnp 0x0027F1B9
        c.edx = R32(c.esi + 0x38u);  // 0027F18C mov edx, [esi+0x38]
        c.eax = R32(c.esp + 0x4u);  // 0027F18F mov eax, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0027F193 mov ecx, [esp+0x08]
        Push(c, c.edx);  // 0027F197 push edx
        c.edx = R32(c.esp + 0x4u);  // 0027F198 mov edx, [esp+0x04]
        Push(c, c.eax);  // 0027F19C push eax
        c.eax = R32(c.ebx);  // 0027F19D mov eax, [ebx]
        Push(c, c.ecx);  // 0027F19F push ecx
        Push(c, c.edx);  // 0027F1A0 push edx
        Push(c, c.eax);  // 0027F1A1 push eax
        CallAt(c, 0x0027CF40, 0x0027F1A7);  // 0027F1A2 call 0x0027CF40
        c.esp = c.esp + 0x14u;  // 0027F1A7 add esp, 0x14
        Push(c, 0x0u);  // 0027F1AA push 0x00
        CallAt(c, R32(0x92852Cu), 0x0027F1B2);  // 0027F1AC call [0x0092852C]
        c.esp = c.esp + 0x4u;  // 0027F1B2 add esp, 0x04
        c.esp = c.esp + 0xCu;  // 0027F1B5 add esp, 0x0C
        return Ret(c);  // 0027F1B8 ret
    }
    c.ecx = R32(c.esp + 0x4u);  // 0027F1B9 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0027F1BD mov edx, [esp+0x08]
    c.eax = R32(c.esp);  // 0027F1C1 mov eax, [esp]
    Push(c, c.ecx);  // 0027F1C4 push ecx
    c.ecx = R32(c.ebx);  // 0027F1C5 mov ecx, [ebx]
    Push(c, c.edx);  // 0027F1C7 push edx
    Push(c, c.eax);  // 0027F1C8 push eax
    c.eax = R32(c.esi + 0x38u);  // 0027F1C9 mov eax, [esi+0x38]
    Push(c, c.ecx);  // 0027F1CC push ecx
    CallAt(c, 0x002779E0, 0x0027F1D2);  // 0027F1CD call 0x002779E0
    c.esp = c.esp + 0x10u;  // 0027F1D2 add esp, 0x10
    Push(c, 0x0u);  // 0027F1D5 push 0x00
    CallAt(c, R32(0x92852Cu), 0x0027F1DD);  // 0027F1D7 call [0x0092852C]
    c.esp = c.esp + 0x4u;  // 0027F1DD add esp, 0x04
loc_0027F1E0:
    c.esp = c.esp + 0xCu;  // 0027F1E0 add esp, 0x0C
    return Ret(c);  // 0027F1E3 ret
}

// CG_DObjEnsureSkeleton (0027F860)
// a DObj's skeleton (+0x20), made when it has none: a hunk block of its bones' size (64 bytes each, +0x2f, and a
// header) is allocated first and handed to DObj_CreateSkeleton
void CG_DObjEnsureSkeleton(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);  // 0027F860 mov eax, [esi+0x20]
    if (c.eax == 0) {  // 0027F865 jnz 0x0027F890
        c.eax = uint32_t(R8(c.esi + 0x2Fu));  // 0027F867 movzx eax, byte ptr [esi+0x2F]
        Push(c, 0x21Cu);  // 0027F86B push 0x21C
        c.eax = c.eax << 6u;  // 0027F870 shl eax, 0x06
        Push(c, 0x835354u);  // 0027F873 push 0x835354
        c.eax = c.eax + 0x30u;  // 0027F878 add eax, 0x30
        Push(c, 0x83534Cu);  // 0027F87B push 0x83534C
        Push(c, c.eax);  // 0027F880 push eax
        CallAt(c, 0x00042C20, 0x0027F886);  // 0027F881 call 0x00042C20
        Push(c, c.eax);  // 0027F886 push eax
        Push(c, c.esi);  // 0027F887 push esi
        CallAt(c, 0x00240C00, 0x0027F88D);  // 0027F888 call 0x00240C00
        c.esp = c.esp + 0x18u;  // 0027F88D add esp, 0x18
    }
    return Ret(c);  // 0027F890 ret
}

// CG_DrawObjectives (00281F30)
// CG_DrawObjectives: unless the scoreboard (0x94c7a4 with 0x94bf6c) shows or the game state (0x972574) is 4 or more,
// while the objectives fade (0x973a78 on, 0x973a7c start) runs: CG_DrawObjectiveList (0x27e630; eax the colour, the
// alpha 1 - the fade's alpha, or 1 with the colour 0x82eb9c when CG_FadeColor gives none). 1 when drawn, else 0
void CG_DrawObjectives(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00281F30 push ecx
    c.eax = R32(0x94C7A4u);  // 00281F31 mov eax, [0x0094C7A4]
    if (c.eax != 0) {  // 00281F38 jz 0x00281F43
        c.eax = R32(0x94BF6Cu);  // 00281F3A mov eax, [0x0094BF6C]
        if (c.eax != 0) goto loc_00281F55;  // 00281F41 jnz 0x00281F55
    }
    if (int32_t(R32(0x972574u)) >= int32_t(0x4u)) goto loc_00281F55;  // 00281F4A jnl 0x00281F55
    c.eax = R32(0x973A78u);  // 00281F4C mov eax, [0x00973A78]
    if (c.eax != 0) goto loc_00281F59;  // 00281F53 jnz 0x00281F59
loc_00281F55:
    c.eax = 0u;  // 00281F55 xor eax, eax
    c.ecx = Pop(c);  // 00281F57 pop ecx
    return Ret(c);  // 00281F58 ret
loc_00281F59:
    c.edx = R32(0x973A7Cu);  // 00281F59 mov edx, [0x00973A7C]
    c.ecx = 0x64u;  // 00281F5F mov ecx, 0x64
    CallAt(c, 0x00275E50, 0x00281F69);  // 00281F64 call 0x00275E50
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EB20u));  // 00281F6B movss xmm0, dword ptr [0x0083EB20]
    if (ua == 0) {  // 00281F73 jnz 0x00281F7C
        c.eax = 0x82EB9Cu;  // 00281F75 mov eax, 0x82EB9C
        goto loc_00281F86;  // 00281F7A jmp 0x00281F86
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);  // 00281F7C subss xmm0, [eax+0x0C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00281F81 movss [eax+0x0C], xmm0
loc_00281F86:
    W32(c.esp, c.xmm[0].u[0]);  // 00281F86 movss [esp], xmm0
    c.ecx = R32(c.esp);  // 00281F8B mov ecx, [esp]
    Push(c, c.ecx);  // 00281F8E push ecx
    CallAt(c, 0x0027E630, 0x00281F94);  // 00281F8F call 0x0027E630
    c.esp = c.esp + 0x4u;  // 00281F94 add esp, 0x04
    c.eax = 0x1u;  // 00281F97 mov eax, 0x01
    c.ecx = Pop(c);  // 00281F9C pop ecx
    return Ret(c);  // 00281F9D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0027D180) { decomp::exact::CG_DrawStatusLabel(ctx); }
DECOMP_FUNC(0027E2F0) { decomp::exact::CG_SetInitialSnapshot(ctx); }
DECOMP_FUNC(0027F040) { decomp::exact::CG_DrawHudElemMaterial(ctx); }
DECOMP_FUNC(0027F860) { decomp::exact::CG_DObjEnsureSkeleton(ctx); }
DECOMP_FUNC(00281F30) { decomp::exact::CG_DrawObjectives(ctx); }
