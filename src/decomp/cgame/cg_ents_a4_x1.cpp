// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_CheckEvents (0028A510)
// Q3's CG_CheckEvents, through CG_EntityEvent (ebx 0, esi the cent, edi the queue position)
void CG_CheckEvents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028A510 push ecx
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0028A511 mov al, byte ptr [esi]
    ua = (c.eax & 0xFF); ub = 0x11u;
    Push(c, c.ebx);  // 0028A515 push ebx
    if (ua > ub) {  // 0028A516 jbe 0x0028A542
        c.ecx = R32(c.esi + 0x420u);  // 0028A518 mov ecx, [esi+0x420]
        if (c.ecx != 0) goto loc_0028A5D4;  // 0028A520 jnz 0x0028A5D4
        c.eax = (c.eax & 0xFF);  // 0028A526 movzx eax, al
        c.eax = c.eax - 0x11u;  // 0028A529 sub eax, 0x11
        c.ebx = 0u;  // 0028A52C xor ebx, ebx
        c.ecx = c.esi;  // 0028A52E mov ecx, esi
        W32(c.esi + 0x420u, 0x1u);  // 0028A530 mov dword ptr [esi+0x420], 0x01
        CallAt(c, 0x00289790, 0x0028A53F);  // 0028A53A call 0x00289790
        c.ebx = Pop(c);  // 0028A53F pop ebx
        c.ecx = Pop(c);  // 0028A540 pop ecx
        return Ret(c);  // 0028A541 ret
    }
    c.eax = R32(c.esi + 0xB0u);  // 0028A542 mov eax, [esi+0xB0]
    c.ecx = 0u;  // 0028A548 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0028A54C jnz 0x0028A557
        W32(c.esi + 0x420u, c.ecx);  // 0028A54E mov [esi+0x420], ecx
        c.ebx = Pop(c);  // 0028A554 pop ebx
        c.ecx = Pop(c);  // 0028A555 pop ecx
        return Ret(c);  // 0028A556 ret
    }
    Push(c, c.edi);  // 0028A557 push edi
    c.edi = R32(c.esi + 0x420u);  // 0028A558 mov edi, [esi+0x420]
    c.edx = c.eax;  // 0028A55E mov edx, eax
    ua = c.edx; ub = c.edi;
    c.edx = c.edx - c.edi;  // 0028A560 sub edx, edi
    if (int32_t(ua - ub) < 0) {  // 0028A562 jns 0x0028A56A
        W32(c.esi + 0x420u, c.ecx);  // 0028A564 mov [esi+0x420], ecx
    }
    c.edi = R32(c.esi + 0x420u);  // 0028A56A mov edi, [esi+0x420]
    c.ecx = c.eax;  // 0028A570 mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0028A572 sub ecx, edi
    if (int32_t(c.ecx) > int32_t(0x4u)) {  // 0028A577 jle 0x0028A582
        c.edx = c.eax - 0x4u;  // 0028A579 lea edx, [eax-0x04]
        W32(c.esi + 0x420u, c.edx);  // 0028A57C mov [esi+0x420], edx
    }
    c.edi = R32(c.esi + 0x420u);  // 0028A582 mov edi, [esi+0x420]
    if (int32_t(c.edi) >= int32_t(c.eax)) goto loc_0028A5CD;  // 0028A58A jnl 0x0028A5CD
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x4u)));  // 0028A58C mov cl, byte ptr [esi+0x04]
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 0028A58F mov byte ptr [esp+0x0B], cl
loc_0028A593:
    c.edx = c.edi;  // 0028A593 mov edx, edi
    c.edx = c.edx & 0x3u;  // 0028A595 and edx, 0x03
    c.eax = uint32_t(R8(c.edx + c.esi * 1 + 0xB4u));  // 0028A598 movzx eax, byte ptr [edx+esi*1+0xB4]
    c.ecx = c.edx + c.esi * 1;  // 0028A5A0 lea ecx, [edx+esi*1]
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0xB8u)));  // 0028A5A3 mov cl, byte ptr [ecx+0xB8]
    W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0028A5A9 mov byte ptr [esi+0x04], cl
    c.ebx = 0u;  // 0028A5AC xor ebx, ebx
    c.ecx = c.esi;  // 0028A5AE mov ecx, esi
    CallAt(c, 0x00289790, 0x0028A5B5);  // 0028A5B0 call 0x00289790
    c.eax = R32(c.esi + 0xB0u);  // 0028A5B5 mov eax, [esi+0xB0]
    c.edi = c.edi + 1u;  // 0028A5BB inc edi
    if (c.edi != c.eax) goto loc_0028A593;  // 0028A5BE jnz 0x0028A593
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xBu)));  // 0028A5C0 mov dl, byte ptr [esp+0x0B]
    c.eax = R32(c.esi + 0xB0u);  // 0028A5C4 mov eax, [esi+0xB0]
    W8(c.esi + 0x4u, uint8_t((c.edx & 0xFF)));  // 0028A5CA mov byte ptr [esi+0x04], dl
loc_0028A5CD:
    W32(c.esi + 0x420u, c.eax);  // 0028A5CD mov [esi+0x420], eax
    c.edi = Pop(c);  // 0028A5D3 pop edi
loc_0028A5D4:
    c.ebx = Pop(c);  // 0028A5D4 pop ebx
    c.ecx = Pop(c);  // 0028A5D5 pop ecx
    return Ret(c);  // 0028A5D6 ret
}

// CG_SetNextSnap (0028AAA0)
// Q3's CG_SetNextSnap: the snapshot after the current one (cg.nextSnap 0x971aac), a new entity frame, the
// interpolation fraction and its server commands; the player state copied into the current snapshot when the player's
// cent has not been seen yet (+0x418) or is flagged 8, the view offsets (0x972ad8..) zeroed then; a weapon named in
// the snapshot (+0xa8, then +0x48) looked up; the solid list rebuilt and each entity's pre-snapshot events run
void CG_SetNextSnap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebx);  // 0028AAA0 push ebx
    c.ebx = c.eax;  // 0028AAA1 mov ebx, eax
    c.eax = R32(0x93FC28u);  // 0028AAA3 mov eax, [0x0093FC28]
    Push(c, c.esi);  // 0028AAA8 push esi
    c.eax = c.eax + 1u;  // 0028AAA9 inc eax
    ua = c.eax;
    Push(c, c.edi);  // 0028AAAA push edi
    W32(0x971AACu, c.ebx);  // 0028AAAB mov [0x00971AAC], ebx
    W32(0x93FC28u, c.eax);  // 0028AAB1 mov [0x0093FC28], eax
    if (ua == 0) {  // 0028AAB6 jnz 0x0028AAC2
        W32(0x93FC28u, 0x1u);  // 0028AAB8 mov dword ptr [0x0093FC28], 0x01
    }
    c.eax = R32(0x971AA8u);  // 0028AAC2 mov eax, [0x00971AA8]
    c.ecx = R32(c.eax + 0x4u);  // 0028AAC7 mov ecx, [eax+0x04]
    c.eax = R32(c.ebx + 0x4u);  // 0028AACA mov eax, [ebx+0x04]
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 0028AACD sub eax, ecx
    if (ua != ub) {  // 0028AACF jz 0x0028AAF5
        c.edx = R32(0x97253Cu);  // 0028AAD1 mov edx, [0x0097253C]
        c.edx = c.edx - c.ecx;  // 0028AAD7 sub edx, ecx
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 0028AAD9 cvtsi2ss xmm1, eax
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 0028AADD cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0028AAE1 divss xmm0, xmm1
        c.xmm[1] = X86Xmm{};  // 0028AAE5 xorps xmm1, xmm1
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(0x972530u, c.xmm[0].u[0]);  // 0028AAEB movss [0x00972530], xmm0
        if (!(fa > fb)) goto loc_0028AB00;  // 0028AAF3 jbe 0x0028AB00
    }
    c.xmm[0] = X86Xmm{};  // 0028AAF5 xorps xmm0, xmm0
    W32(0x972530u, c.xmm[0].u[0]);  // 0028AAF8 movss [0x00972530], xmm0
loc_0028AB00:
    c.esi = R32(c.ebx + 0x538u);  // 0028AB00 mov esi, [ebx+0x538]
    CallAt(c, 0x002884E0, 0x0028AB0B);  // 0028AB06 call 0x002884E0
    c.ecx = R32(c.ebx + 0x8Cu);  // 0028AB0B mov ecx, [ebx+0x8C]
    c.eax = c.ecx;  // 0028AB11 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0028AB13 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0028AB76;  // 0028AB1D jnl 0x0028AB76
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0028AB1F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0028AB26 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0028AB76;  // 0028AB2B jnz 0x0028AB76
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0028AB2D mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0028AB76;  // 0028AB36 jz 0x0028AB76
    c.ecx = R32(c.eax + 0x418u);  // 0028AB38 mov ecx, [eax+0x418]
    if (c.ecx != 0) {  // 0028AB40 jz 0x0028AB48
        if ((uint32_t(R8(c.eax + 0x10u)) & 0x8u) == 0) goto loc_0028AB76;  // 0028AB46 jz 0x0028AB76
    }
    c.edi = R32(0x971AA8u);  // 0028AB48 mov edi, [0x00971AA8]
    c.xmm[0] = X86Xmm{};  // 0028AB4E xorps xmm0, xmm0
    c.esi = c.ebx + 0x10u;  // 0028AB51 lea esi, [ebx+0x10]
    c.edi = c.edi + 0x10u;  // 0028AB54 add edi, 0x10
    c.ecx = 0x148u;  // 0028AB57 mov ecx, 0x148
    x86_rep_movs(c, kernel::g_base, 4);  // 0028AB5C rep movsd
    W32(0x972AE0u, c.xmm[0].u[0]);  // 0028AB5E movss [0x00972AE0], xmm0
    W32(0x972ADCu, c.xmm[0].u[0]);  // 0028AB66 movss [0x00972ADC], xmm0
    W32(0x972AD8u, c.xmm[0].u[0]);  // 0028AB6E movss [0x00972AD8], xmm0
loc_0028AB76:
    c.ebx = R32(c.ebx + 0xA8u);  // 0028AB76 mov ebx, [ebx+0xA8]
    if (c.ebx == 0) goto loc_0028AB91;  // 0028AB7E jz 0x0028AB91
    c.ebx = R32(c.ebx + 0x48u);  // 0028AB80 mov ebx, [ebx+0x48]
    if (c.ebx == 0) goto loc_0028AB91;  // 0028AB85 jz 0x0028AB91
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_0028AB91;  // 0028AB8A jz 0x0028AB91
    CallAt(c, 0x00285E00, 0x0028AB91);  // 0028AB8C call 0x00285E00
loc_0028AB91:
    CallAt(c, 0x00279380, 0x0028AB96);  // 0028AB91 call 0x00279380
    c.ebx = R32(0x97D36Cu);  // 0028AB96 mov ebx, [0x0097D36C]
    c.edi = 0x97D370u;  // 0028AB9C mov edi, 0x97D370
    c.ebx = c.ebx * 4 + 0x97D370u;  // 0028ABA1 lea ebx, [ebx*4+0x97D370]
    if (c.ebx == c.edi) goto loc_0028ABC2;  // 0028ABAA jz 0x0028ABC2
    // 0028ABAC lea esp, [esp] (filler)
loc_0028ABB0:
    c.esi = R32(c.edi);  // 0028ABB0 mov esi, [edi]
    if (c.esi != 0) {  // 0028ABB4 jz 0x0028ABBB
        CallAt(c, 0x0028A9E0, 0x0028ABBB);  // 0028ABB6 call 0x0028A9E0
    }
    c.edi = c.edi + 0x4u;  // 0028ABBB add edi, 0x04
    if (c.edi != c.ebx) goto loc_0028ABB0;  // 0028ABC0 jnz 0x0028ABB0
loc_0028ABC2:
    c.edi = Pop(c);  // 0028ABC2 pop edi
    c.esi = Pop(c);  // 0028ABC3 pop esi
    c.ebx = Pop(c);  // 0028ABC4 pop ebx
    return Ret(c);  // 0028ABC5 ret
}

// CG_TransitionSnapshot (0028ABD0)
// Q3's CG_TransitionSnapshot: the next snapshot becomes the current one; when its player's cent is valid, that and
// every entity of it are marked as seen (+0x418) and the entities' events run, and with 0x94b66c set the player
// state's: a new damage (+0x28 against the old +0x28, with +0x2c/+0x30/+0x34), the ammo check, its events
void CG_TransitionSnapshot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028ABD0 push ecx
    c.eax = R32(0x971AACu);  // 0028ABD1 mov eax, [0x00971AAC]
    Push(c, c.esi);  // 0028ABD6 push esi
    c.esi = R32(0x971AA8u);  // 0028ABD7 mov esi, [0x00971AA8]
    W32(0x971AA8u, c.eax);  // 0028ABDD mov [0x00971AA8], eax
    c.ecx = R32(c.eax + 0x8Cu);  // 0028ABE2 mov ecx, [eax+0x8C]
    c.eax = c.ecx;  // 0028ABE8 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0028ABEA and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W32(c.esp + 0x4u, c.esi);  // 0028ABF4 mov [esp+0x04], esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0028ACBC;  // 0028ABF8 jnl 0x0028ACBC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0028ABFE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0028AC05 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0028ACBC;  // 0028AC0A jnz 0x0028ACBC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0028AC10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0028ACBC;  // 0028AC19 jz 0x0028ACBC
    Push(c, c.ebx);  // 0028AC1F push ebx
    Push(c, c.ebp);  // 0028AC20 push ebp
    c.ebp = 0x1u;  // 0028AC21 mov ebp, 0x01
    W32(c.eax + 0x418u, c.ebp);  // 0028AC26 mov [eax+0x418], ebp
    c.ebx = R32(0x97D36Cu);  // 0028AC2C mov ebx, [0x0097D36C]
    Push(c, c.edi);  // 0028AC32 push edi
    c.edi = 0x97D370u;  // 0028AC33 mov edi, 0x97D370
    c.ebx = c.ebx * 4 + 0x97D370u;  // 0028AC38 lea ebx, [ebx*4+0x97D370]
    if (c.ebx == c.edi) goto loc_0028AC5F;  // 0028AC41 jz 0x0028AC5F
loc_0028AC43:
    c.esi = R32(c.edi);  // 0028AC43 mov esi, [edi]
    if (c.esi != 0) {  // 0028AC47 jz 0x0028AC54
        W32(c.esi + 0x418u, c.ebp);  // 0028AC49 mov [esi+0x418], ebp
        CallAt(c, 0x0028A510, 0x0028AC54);  // 0028AC4F call 0x0028A510
    }
    c.edi = c.edi + 0x4u;  // 0028AC54 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0028AC43;  // 0028AC59 jnz 0x0028AC43
    c.esi = R32(c.esp + 0x10u);  // 0028AC5B mov esi, [esp+0x10]
loc_0028AC5F:
    c.ecx = R32(0x94B66Cu);  // 0028AC5F mov ecx, [0x0094B66C]
    ua = c.ecx;
    c.eax = R32(0x971AA8u);  // 0028AC67 mov eax, [0x00971AA8]
    if (ua == 0) goto loc_0028ACB9;  // 0028AC6C jz 0x0028ACB9
    c.ebx = R32(c.esi + 0xD0u);  // 0028AC6E mov ebx, [esi+0xD0]
    c.ebp = R32(c.eax + 0xD0u);  // 0028AC74 mov ebp, [eax+0xD0]
    c.ecx = R32(c.esi + 0xFCu);  // 0028AC7A mov ecx, [esi+0xFC]
    c.esi = c.esi + 0xD4u;  // 0028AC80 add esi, 0xD4
    c.edi = c.eax + 0xD4u;  // 0028AC86 lea edi, [eax+0xD4]
    c.eax = R32(c.edi + 0x28u);  // 0028AC8C mov eax, [edi+0x28]
    if (c.eax == c.ecx) goto loc_0028ACA9;  // 0028AC91 jz 0x0028ACA9
    c.eax = R32(c.edi + 0x34u);  // 0028AC93 mov eax, [edi+0x34]
    if (c.eax == 0) goto loc_0028ACA9;  // 0028AC98 jz 0x0028ACA9
    c.ecx = R32(c.edi + 0x30u);  // 0028AC9A mov ecx, [edi+0x30]
    Push(c, c.eax);  // 0028AC9D push eax
    c.eax = R32(c.edi + 0x2Cu);  // 0028AC9E mov eax, [edi+0x2C]
    CallAt(c, 0x0027EB80, 0x0028ACA6);  // 0028ACA1 call 0x0027EB80
    c.esp = c.esp + 0x4u;  // 0028ACA6 add esp, 0x04
loc_0028ACA9:
    CallAt(c, 0x002793F0, 0x0028ACAE);  // 0028ACA9 call 0x002793F0
    c.edx = c.ebx;  // 0028ACAE mov edx, ebx
    c.eax = c.ebp;  // 0028ACB0 mov eax, ebp
    c.ecx = c.esi;  // 0028ACB2 mov ecx, esi
    CallAt(c, 0x0028A440, 0x0028ACB9);  // 0028ACB4 call 0x0028A440
loc_0028ACB9:
    c.edi = Pop(c);  // 0028ACB9 pop edi
    c.ebp = Pop(c);  // 0028ACBA pop ebp
    c.ebx = Pop(c);  // 0028ACBB pop ebx
loc_0028ACBC:
    c.esi = Pop(c);  // 0028ACBC pop esi
    c.ecx = Pop(c);  // 0028ACBD pop ecx
    return Ret(c);  // 0028ACBE ret
}

// CG_KickWeapon (002766D0)
// CG_KickWeapon: the view kick of a shot. Its pitch and yaw drawn from the weapon's (0x00972acc) aimed ranges (+0x79c,
// +0x7a4) when the aim fraction (0x009725d8) is exactly 1, from the hip ranges (+0x7e4, +0x7ec) otherwise; the kick
// angles (0x00972f88 = -pitch, +4 yaw, +8 yaw * 0x0083eb28); then the gun's own kick, aimed (+0x77c, +0x784) when the
// fraction is above 0, else hip (+0x7c4, +0x7cc), added to 0x00972fc0 / +4
void CG_KickWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;  // 002766D0 sub esp, 0x08
    LoadSS(c, 0, R32(0x9725D8u));  // 002766D3 movss xmm0, dword ptr [0x009725D8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002766E2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002766E6 movss [esp+0x04], xmm0
    if (!EvenParity(ua & ub)) {  // 002766EC jp 0x00276759
        CallAt(c, 0x001EFCC0, 0x002766F3);  // 002766EE call 0x001EFCC0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 002766F3 cvtsi2ss xmm1, eax
        c.eax = R32(0x972ACCu);  // 002766F7 mov eax, [0x00972ACC]
        LoadSS(c, 0, R32(c.eax + 0x7A0u));  // 002766FC movss xmm0, dword ptr [eax+0x7A0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x79Cu);  // 00276704 subss xmm0, [eax+0x79C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 0027670C mulss xmm1, [0x0083EBE0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276714 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x79Cu));  // 00276718 addss xmm0, [eax+0x79C]
        W32(c.esp, c.xmm[0].u[0]);  // 00276720 movss [esp], xmm0
        CallAt(c, 0x001EFCC0, 0x0027672A);  // 00276725 call 0x001EFCC0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027672A cvtsi2ss xmm1, eax
        c.eax = R32(0x972ACCu);  // 0027672E mov eax, [0x00972ACC]
        LoadSS(c, 0, R32(c.eax + 0x7A8u));  // 00276733 movss xmm0, dword ptr [eax+0x7A8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x7A4u);  // 0027673B subss xmm0, [eax+0x7A4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00276743 mulss xmm1, [0x0083EBE0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027674B mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x7A4u));  // 0027674F addss xmm0, [eax+0x7A4]
        goto loc_002767C2;  // 00276757 jmp 0x002767C2
    }
    CallAt(c, 0x001EFCC0, 0x0027675E);  // 00276759 call 0x001EFCC0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027675E cvtsi2ss xmm1, eax
    c.eax = R32(0x972ACCu);  // 00276762 mov eax, [0x00972ACC]
    LoadSS(c, 0, R32(c.eax + 0x7E8u));  // 00276767 movss xmm0, dword ptr [eax+0x7E8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x7E4u);  // 0027676F subss xmm0, [eax+0x7E4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00276777 mulss xmm1, [0x0083EBE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027677F mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x7E4u));  // 00276783 addss xmm0, [eax+0x7E4]
    W32(c.esp, c.xmm[0].u[0]);  // 0027678B movss [esp], xmm0
    CallAt(c, 0x001EFCC0, 0x00276795);  // 00276790 call 0x001EFCC0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00276795 cvtsi2ss xmm1, eax
    c.eax = R32(0x972ACCu);  // 00276799 mov eax, [0x00972ACC]
    LoadSS(c, 0, R32(c.eax + 0x7F0u));  // 0027679E movss xmm0, dword ptr [eax+0x7F0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x7ECu);  // 002767A6 subss xmm0, [eax+0x7EC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 002767AE mulss xmm1, [0x0083EBE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002767B6 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x7ECu));  // 002767BA addss xmm0, [eax+0x7EC]
loc_002767C2:
    c.xmm[3] = X86Xmm{};  // 002767C2 xorps xmm3, xmm3
    c.xmm[2] = c.xmm[0];  // 002767C5 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB28u));  // 002767C8 mulss xmm2, [0x0083EB28]
    W32(0x972F8Cu, c.xmm[0].u[0]);  // 002767D0 movss [0x00972F8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002767D8 movss xmm0, dword ptr [esp+0x04]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.xmm[1] = c.xmm[3];  // 002767E1 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp);  // 002767E4 subss xmm1, [esp]
    W32(0x972F88u, c.xmm[1].u[0]);  // 002767E9 movss [0x00972F88], xmm1
    W32(0x972F90u, c.xmm[2].u[0]);  // 002767F1 movss [0x00972F90], xmm2
    if (fa > fb) {  // 002767F9 jbe 0x00276866
        CallAt(c, 0x001EFCC0, 0x00276800);  // 002767FB call 0x001EFCC0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 00276800 cvtsi2ss xmm1, eax
        c.eax = R32(0x972ACCu);  // 00276804 mov eax, [0x00972ACC]
        LoadSS(c, 0, R32(c.eax + 0x780u));  // 00276809 movss xmm0, dword ptr [eax+0x780]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x77Cu);  // 00276811 subss xmm0, [eax+0x77C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00276819 mulss xmm1, [0x0083EBE0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276821 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x77Cu));  // 00276825 addss xmm0, [eax+0x77C]
        W32(c.esp, c.xmm[0].u[0]);  // 0027682D movss [esp], xmm0
        CallAt(c, 0x001EFCC0, 0x00276837);  // 00276832 call 0x001EFCC0
        c.xmm[1].f[0] = float(int32_t(c.eax));  // 00276837 cvtsi2ss xmm1, eax
        c.eax = R32(0x972ACCu);  // 0027683B mov eax, [0x00972ACC]
        LoadSS(c, 0, R32(c.eax + 0x788u));  // 00276840 movss xmm0, dword ptr [eax+0x788]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x784u);  // 00276848 subss xmm0, [eax+0x784]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00276850 mulss xmm1, [0x0083EBE0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00276858 mulss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x784u));  // 0027685C addss xmm0, [eax+0x784]
        goto loc_002768CF;  // 00276864 jmp 0x002768CF
    }
    CallAt(c, 0x001EFCC0, 0x0027686B);  // 00276866 call 0x001EFCC0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0027686B cvtsi2ss xmm1, eax
    c.eax = R32(0x972ACCu);  // 0027686F mov eax, [0x00972ACC]
    LoadSS(c, 0, R32(c.eax + 0x7C8u));  // 00276874 movss xmm0, dword ptr [eax+0x7C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x7C4u);  // 0027687C subss xmm0, [eax+0x7C4]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 00276884 mulss xmm1, [0x0083EBE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027688C mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x7C4u));  // 00276890 addss xmm0, [eax+0x7C4]
    W32(c.esp, c.xmm[0].u[0]);  // 00276898 movss [esp], xmm0
    CallAt(c, 0x001EFCC0, 0x002768A2);  // 0027689D call 0x001EFCC0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002768A2 cvtsi2ss xmm1, eax
    c.eax = R32(0x972ACCu);  // 002768A6 mov eax, [0x00972ACC]
    LoadSS(c, 0, R32(c.eax + 0x7D0u));  // 002768AB movss xmm0, dword ptr [eax+0x7D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x7CCu);  // 002768B3 subss xmm0, [eax+0x7CC]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBE0u));  // 002768BB mulss xmm1, [0x0083EBE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002768C3 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x7CCu));  // 002768C7 addss xmm0, [eax+0x7CC]
loc_002768CF:
    LoadSS(c, 1, R32(0x972FC0u));  // 002768CF movss xmm1, dword ptr [0x00972FC0]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp));  // 002768D7 addss xmm1, [esp]
    W32(0x972FC0u, c.xmm[1].u[0]);  // 002768DC movss [0x00972FC0], xmm1
    LoadSS(c, 1, R32(0x972FC4u));  // 002768E4 movss xmm1, dword ptr [0x00972FC4]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002768EC addss xmm1, xmm0
    W32(0x972FC4u, c.xmm[1].u[0]);  // 002768F0 movss [0x00972FC4], xmm1
    c.esp = c.esp + 0x8u;  // 002768F8 add esp, 0x08
    return Ret(c);  // 002768FB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0028A510) { decomp::exact::CG_CheckEvents(ctx); }
DECOMP_FUNC(0028AAA0) { decomp::exact::CG_SetNextSnap(ctx); }
DECOMP_FUNC(0028ABD0) { decomp::exact::CG_TransitionSnapshot(ctx); }
DECOMP_FUNC(002766D0) { decomp::exact::CG_KickWeapon(ctx); }
