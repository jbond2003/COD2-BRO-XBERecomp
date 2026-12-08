// Game script interface functions for entities by handle (agent 1, round 23), part 2: script entities, turrets
// (+0x24c: arcs, speeds, range, target, flags), flags of entities (+0x10, +0x2a4), launches, view kicks, stances,
// health fractions, centers, attachments, targetnames and the link-to switch, from the table the game's script
// interface fills at 0x302xxx-0x30bxxx.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

}  // namespace

// Ent_IsScriptEntity (002F9220): eax an entity: true when its classname (+0x260) is one of the three script entity names (0x97a784, 0x97a788, 0x97a78c); else a va message and false
void Ent_IsScriptEntity(X86Context& c) {
    c.eax = R32(c.eax + 0x260u);  // 002F9220 mov eax, [eax+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_002F924E;  // 002F922C jz 0x002F924E
    if (c.eax == R32(0x97A788u)) goto loc_002F924E;  // 002F9234 jz 0x002F924E
    if (c.eax == R32(0x97A78Cu)) goto loc_002F924E;  // 002F923C jz 0x002F924E
    Push(c, 0x831E60u);  // 002F923E push 0x831E60
    CallAt(c, 0x002A93D0, 0x002F9248);  // 002F9243 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002F9248 add esp, 0x04
    SetLow8(c.eax, 0u);  // 002F924B xor al, al
    return Ret(c);  // 002F924D ret
loc_002F924E:
    SetLow8(c.eax, 0x1u);  // 002F924E mov al, 0x01
    return Ret(c);  // 002F9250 ret
}

// Ent_SetF4 (002F9260): an entity handle: its +0x250 record's +0xf4 set to the float argument
void Ent_SetF4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F92A3;  // 002F9270 jnl 0x002F92A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9272 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9279 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F92A3;  // 002F927E jnz 0x002F92A3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9280 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F92A3;  // 002F9289 jz 0x002F92A3
    c.eax = R32(c.eax + 0x250u);  // 002F928B mov eax, [eax+0x250]
    if (c.eax == 0) goto loc_002F92A3;  // 002F9293 jz 0x002F92A3
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9295 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xF4u, c.xmm[0].u[0]);  // 002F929B movss [eax+0xF4], xmm0
loc_002F92A3:
    return Ret(c);  // 002F92A3 ret
}

// Ent_SetFlag20000000 (002F92B0): an entity handle: its +0x2a4 bit 0x20000000 set for a nonzero argument, cleared for zero, and its +0x250 record's word +0xf8 set to the third argument
void Ent_SetFlag20000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F92B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F92B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F92B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9313;  // 002F92C0 jnl 0x002F9313
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F92C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F92C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9313;  // 002F92CE jnz 0x002F9313
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F92D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9313;  // 002F92D9 jz 0x002F9313
    c.ecx = R32(c.esp + 0x8u);  // 002F92DB mov ecx, [esp+0x08]
    ua = c.ecx;
    c.ecx = R32(c.eax + 0x2A4u);  // 002F92E1 mov ecx, [eax+0x2A4]
    if (ua != 0) {  // 002F92E7 jz 0x002F92F1
        c.ecx = c.ecx | 0x20000000u;  // 002F92E9 or ecx, 0x20000000
        goto loc_002F92F7;  // 002F92EF jmp 0x002F92F7
    }
    c.ecx = c.ecx & 0xDFFFFFFFu;  // 002F92F1 and ecx, 0xDFFFFFFF
loc_002F92F7:
    W32(c.eax + 0x2A4u, c.ecx);  // 002F92F7 mov [eax+0x2A4], ecx
    c.eax = R32(c.eax + 0x250u);  // 002F92FD mov eax, [eax+0x250]
    if (c.eax == 0) goto loc_002F9313;  // 002F9305 jz 0x002F9313
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0xCu)));  // 002F9307 mov cx, word ptr [esp+0x0C]
    W16(c.eax + 0xF8u, uint16_t((c.ecx & 0xFFFF)));  // 002F930C mov word ptr [eax+0xF8], cx
loc_002F9313:
    return Ret(c);  // 002F9313 ret
}

// Level_AddListEntry (002F9410): a value added to one of two lists of the object at [0x95f8f0]+0x24: 0 and 1 to +0xa0 (count +0xe4, at most 3), others to +0xac (count +0xe8, at most 12); the count goes up either way
void Level_AddListEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002F9410 mov edx, [esp+0x04]
    ua = c.edx;
    c.eax = R32(0x95F8F0u);  // 002F9416 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x24u);  // 002F941B mov eax, [eax+0x24]
    if (ua == 0) goto loc_002F943F;  // 002F941E jz 0x002F943F
    if (c.edx == 0x1u) goto loc_002F943F;  // 002F9423 jz 0x002F943F
    c.ecx = R32(c.eax + 0xE8u);  // 002F9425 mov ecx, [eax+0xE8]
    c.ecx = c.ecx + 1u;  // 002F942B inc ecx
    ua = c.ecx; ub = 0xCu;
    W32(c.eax + 0xE8u, c.ecx);  // 002F942F mov [eax+0xE8], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_002F9458;  // 002F9435 jnle 0x002F9458
    W32(c.eax + c.ecx * 4 + 0xACu, c.edx);  // 002F9437 mov [eax+ecx*4+0xAC], edx
    return Ret(c);  // 002F943E ret
loc_002F943F:
    c.ecx = R32(c.eax + 0xE4u);  // 002F943F mov ecx, [eax+0xE4]
    c.ecx = c.ecx + 1u;  // 002F9445 inc ecx
    ua = c.ecx; ub = 0x3u;
    W32(c.eax + 0xE4u, c.ecx);  // 002F9449 mov [eax+0xE4], ecx
    if (int32_t(ua) > int32_t(ub)) goto loc_002F9458;  // 002F944F jnle 0x002F9458
    W32(c.eax + c.ecx * 4 + 0xA0u, c.edx);  // 002F9451 mov [eax+ecx*4+0xA0], edx
loc_002F9458:
    return Ret(c);  // 002F9458 ret
}

// Obj_SetHandleField (002F9660): the object (stack 1): its +0x12a0 set to the +0x244 of the entity whose handle is at stack 3, 0 without one; nothing for no object
void Obj_SetHandleField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 002F9660 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 002F9664 mov ecx, [eax]
    c.eax = c.ecx;  // 002F9666 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9668 and eax, 0xFFF
    c.edx = 0u;  // 002F966D xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F968D;  // 002F9674 jnl 0x002F968D
    Push(c, c.esi);  // 002F9676 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002F9677 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F967E shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 002F9683 pop esi
    if (ua != ub) goto loc_002F968D;  // 002F9684 jnz 0x002F968D
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002F9686 mov edx, [eax*8+0x97A968]
loc_002F968D:
    c.eax = R32(c.esp + 0x4u);  // 002F968D mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002F9693 jz 0x002F96B0
        if (c.edx != 0) {  // 002F9697 jz 0x002F96A6
            c.ecx = R32(c.edx + 0x244u);  // 002F9699 mov ecx, [edx+0x244]
            W32(c.eax + 0x12A0u, c.ecx);  // 002F969F mov [eax+0x12A0], ecx
            return Ret(c);  // 002F96A5 ret
        }
        W32(c.eax + 0x12A0u, 0x0u);  // 002F96A6 mov dword ptr [eax+0x12A0], 0x00
    }
    return Ret(c);  // 002F96B0 ret
}

// GameApi_SetWeaponIndexField (002F96C0): the weapon index of a name (stack 3, Com_HashKeyNoCase, BG_FindWeaponIndexForHash; 0 for no name) stored at stack 1 + stack 2
void GameApi_SetWeaponIndexField(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F96C0 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F96C4 mov eax, [eax]
    if (c.eax == 0) goto loc_002F96F3;  // 002F96C8 jz 0x002F96F3
    c.edx = c.eax + 0x6u;  // 002F96CA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F96F3;  // 002F96CF jz 0x002F96F3
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F96F3;  // 002F96D4 jz 0x002F96F3
    Push(c, c.esi);  // 002F96D6 push esi
    CallAt(c, 0x00292FE0, 0x002F96DC);  // 002F96D7 call 0x00292FE0
    c.esi = c.eax;  // 002F96DC mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F96E3);  // 002F96DE call 0x002ACB00
    c.edx = R32(c.esp + 0xCu);  // 002F96E3 mov edx, [esp+0x0C]
    c.ecx = (c.eax & 0xFF);  // 002F96E7 movzx ecx, al
    c.eax = R32(c.esp + 0x8u);  // 002F96EA mov eax, [esp+0x08]
    c.esi = Pop(c);  // 002F96EE pop esi
    W32(c.eax + c.edx * 1, c.ecx);  // 002F96EF mov [eax+edx*1], ecx
    return Ret(c);  // 002F96F2 ret
loc_002F96F3:
    c.edx = R32(c.esp + 0x8u);  // 002F96F3 mov edx, [esp+0x08]
    SetLow8(c.eax, 0u);  // 002F96F7 xor al, al
    c.ecx = (c.eax & 0xFF);  // 002F96F9 movzx ecx, al
    c.eax = R32(c.esp + 0x4u);  // 002F96FC mov eax, [esp+0x04]
    W32(c.eax + c.edx * 1, c.ecx);  // 002F9700 mov [eax+edx*1], ecx
    return Ret(c);  // 002F9703 ret
}

// Turret_SetPitchSpeed (002F9710): an entity handle: its turret's (+0x24c) +0x40 set to the float argument
void Turret_SetPitchSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9750;  // 002F9720 jnl 0x002F9750
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9750;  // 002F972E jnz 0x002F9750
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9750;  // 002F9739 jz 0x002F9750
    c.eax = R32(c.eax + 0x24Cu);  // 002F973B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F9750;  // 002F9743 jz 0x002F9750
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9745 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x40u, c.xmm[0].u[0]);  // 002F974B movss [eax+0x40], xmm0
loc_002F9750:
    return Ret(c);  // 002F9750 ret
}

// Turret_SetYawSpeed (002F9760): an entity handle: its turret's +0x3c set to the float argument
void Turret_SetYawSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9760 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9764 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9766 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F97A0;  // 002F9770 jnl 0x002F97A0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9772 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9779 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F97A0;  // 002F977E jnz 0x002F97A0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9780 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F97A0;  // 002F9789 jz 0x002F97A0
    c.eax = R32(c.eax + 0x24Cu);  // 002F978B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F97A0;  // 002F9793 jz 0x002F97A0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9795 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x3Cu, c.xmm[0].u[0]);  // 002F979B movss [eax+0x3C], xmm0
loc_002F97A0:
    return Ret(c);  // 002F97A0 ret
}

// Turret_SetRightArc (002F97B0): an entity handle: its turret's +0x34 set to the argument, at least 0
void Turret_SetRightArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F97B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F97B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F97B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F97FD;  // 002F97C0 jnl 0x002F97FD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F97C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F97C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F97FD;  // 002F97CE jnz 0x002F97FD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F97D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F97FD;  // 002F97D9 jz 0x002F97FD
    c.eax = R32(c.eax + 0x24Cu);  // 002F97DB mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F97FD;  // 002F97E3 jz 0x002F97FD
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F97E5 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = X86Xmm{};  // 002F97EB xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 002F97F1 movss [eax+0x34], xmm0
    if (!(fa > fb)) goto loc_002F97FD;  // 002F97F6 jbe 0x002F97FD
    W32(c.eax + 0x34u, c.xmm[1].u[0]);  // 002F97F8 movss [eax+0x34], xmm1
loc_002F97FD:
    return Ret(c);  // 002F97FD ret
}

// Turret_SetLeftArcNeg (002F9800): an entity handle: its turret's +0x2c set to 0 - the argument
void Turret_SetLeftArcNeg(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9800 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9804 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9806 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9843;  // 002F9810 jnl 0x002F9843
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9812 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9819 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9843;  // 002F981E jnz 0x002F9843
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9820 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9843;  // 002F9829 jz 0x002F9843
    c.eax = R32(c.eax + 0x24Cu);  // 002F982B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F9843;  // 002F9833 jz 0x002F9843
    c.xmm[0] = X86Xmm{};  // 002F9835 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 002F9838 subss xmm0, [esp+0x08]
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 002F983E movss [eax+0x2C], xmm0
loc_002F9843:
    return Ret(c);  // 002F9843 ret
}

// Turret_SetTopArc (002F9850): an entity handle: its turret's +0x38 set to the argument, at least 0
void Turret_SetTopArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9850 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9854 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9856 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F989D;  // 002F9860 jnl 0x002F989D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9862 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9869 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F989D;  // 002F986E jnz 0x002F989D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9870 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F989D;  // 002F9879 jz 0x002F989D
    c.eax = R32(c.eax + 0x24Cu);  // 002F987B mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F989D;  // 002F9883 jz 0x002F989D
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F9885 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = X86Xmm{};  // 002F988B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x38u, c.xmm[0].u[0]);  // 002F9891 movss [eax+0x38], xmm0
    if (!(fa > fb)) goto loc_002F989D;  // 002F9896 jbe 0x002F989D
    W32(c.eax + 0x38u, c.xmm[1].u[0]);  // 002F9898 movss [eax+0x38], xmm1
loc_002F989D:
    return Ret(c);  // 002F989D ret
}

// Turret_SetBottomArc (002F98A0): an entity handle: its turret's +0x30 set to 0 - the argument, at most 0
void Turret_SetBottomArc(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F98A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F98A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F98A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F98F0;  // 002F98B0 jnl 0x002F98F0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F98B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F98B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F98F0;  // 002F98BE jnz 0x002F98F0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F98C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F98F0;  // 002F98C9 jz 0x002F98F0
    c.eax = R32(c.eax + 0x24Cu);  // 002F98CB mov eax, [eax+0x24C]
    if (c.eax == 0) goto loc_002F98F0;  // 002F98D3 jz 0x002F98F0
    c.xmm[1] = X86Xmm{};  // 002F98D5 xorps xmm1, xmm1
    c.xmm[0] = c.xmm[1];  // 002F98D8 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 002F98DB subss xmm0, [esp+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002F98E4 movss [eax+0x30], xmm0
    if (!(fa > fb)) goto loc_002F98F0;  // 002F98E9 jbe 0x002F98F0
    W32(c.eax + 0x30u, c.xmm[1].u[0]);  // 002F98EB movss [eax+0x30], xmm1
loc_002F98F0:
    return Ret(c);  // 002F98F0 ret
}

// Ent_SetFlag80000 (002F99D0): an entity handle: its +0x2a4 bit 0x80000 set
void Ent_SetFlag80000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F99D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F99D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F99D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A05;  // 002F99E0 jnl 0x002F9A05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F99E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F99E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A05;  // 002F99EE jnz 0x002F9A05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F99F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A05;  // 002F99F9 jz 0x002F9A05
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x80000u);  // 002F99FB or dword ptr [eax+0x2A4], 0x80000
loc_002F9A05:
    return Ret(c);  // 002F9A05 ret
}

// Ent_ClearFlag80000 (002F9A10): an entity handle: its +0x2a4 bit 0x80000 cleared
void Ent_ClearFlag80000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A45;  // 002F9A20 jnl 0x002F9A45
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9A22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9A29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A45;  // 002F9A2E jnz 0x002F9A45
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9A30 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A45;  // 002F9A39 jz 0x002F9A45
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFF7FFFFu);  // 002F9A3B and dword ptr [eax+0x2A4], 0xFFF7FFFF
loc_002F9A45:
    return Ret(c);  // 002F9A45 ret
}

// Ent_ClearFlag40000 (002F9A50): an entity handle: its +0x2a4 bit 0x40000 cleared
void Ent_ClearFlag40000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9A85;  // 002F9A60 jnl 0x002F9A85
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9A62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9A69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9A85;  // 002F9A6E jnz 0x002F9A85
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9A70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9A85;  // 002F9A79 jz 0x002F9A85
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFBFFFFu);  // 002F9A7B and dword ptr [eax+0x2A4], 0xFFFBFFFF
loc_002F9A85:
    return Ret(c);  // 002F9A85 ret
}

// Ent_SetFlag40000 (002F9A90): an entity handle: its +0x2a4 bit 0x40000 set
void Ent_SetFlag40000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9A90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9A94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9A96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9AC5;  // 002F9AA0 jnl 0x002F9AC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9AA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9AA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9AC5;  // 002F9AAE jnz 0x002F9AC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9AB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9AC5;  // 002F9AB9 jz 0x002F9AC5
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) | 0x40000u);  // 002F9ABB or dword ptr [eax+0x2A4], 0x40000
loc_002F9AC5:
    return Ret(c);  // 002F9AC5 ret
}

// Ent_Launch (002F9B10): an entity handle: its trajectory made type 5 (+0x14) from level time (+0x18) with the vector argument as its delta (+0x2c..+0x34), +0x294 set
void Ent_Launch(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9B10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9B14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9B16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9B67;  // 002F9B20 jnl 0x002F9B67
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9B22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9B29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9B67;  // 002F9B2E jnz 0x002F9B67
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9B30 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9B67;  // 002F9B39 jz 0x002F9B67
    W32(c.eax + 0x14u, 0x5u);  // 002F9B3B mov dword ptr [eax+0x14], 0x05
    c.ecx = R32(0x98540Cu);  // 002F9B42 mov ecx, [0x0098540C]
    W32(c.eax + 0x18u, c.ecx);  // 002F9B48 mov [eax+0x18], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F9B4B mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 002F9B4F mov edx, [ecx]
    W32(c.eax + 0x2Cu, c.edx);  // 002F9B51 mov [eax+0x2C], edx
    c.edx = R32(c.ecx + 0x4u);  // 002F9B54 mov edx, [ecx+0x04]
    W32(c.eax + 0x30u, c.edx);  // 002F9B57 mov [eax+0x30], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002F9B5A mov ecx, [ecx+0x08]
    W32(c.eax + 0x34u, c.ecx);  // 002F9B5D mov [eax+0x34], ecx
    W8(c.eax + 0x294u, uint8_t(0x1u));  // 002F9B60 mov byte ptr [eax+0x294], 0x01
loc_002F9B67:
    return Ret(c);  // 002F9B67 ret
}

// Ent_ClearFlag8000 (002F9B70): an entity handle: its +0x10 bit 0x8000 cleared
void Ent_ClearFlag8000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9B70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9B74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9B76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9BA2;  // 002F9B80 jnl 0x002F9BA2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9B82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9B89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9BA2;  // 002F9B8E jnz 0x002F9BA2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9B90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9BA2;  // 002F9B99 jz 0x002F9BA2
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) & 0xFFFF7FFFu);  // 002F9B9B and dword ptr [eax+0x10], 0xFFFF7FFF
loc_002F9BA2:
    return Ret(c);  // 002F9BA2 ret
}

// Ent_SetFlag8000 (002F9BB0): an entity handle: its +0x10 bit 0x8000 set
void Ent_SetFlag8000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9BB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9BB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9BB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9BE2;  // 002F9BC0 jnl 0x002F9BE2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9BC2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9BC9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9BE2;  // 002F9BCE jnz 0x002F9BE2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9BD0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9BE2;  // 002F9BD9 jz 0x002F9BE2
    W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x8000u);  // 002F9BDB or dword ptr [eax+0x10], 0x8000
loc_002F9BE2:
    return Ret(c);  // 002F9BE2 ret
}

// Client_ViewKick (002F9BF0): an entity handle, damage and a point: its client's kick +0x5d4 = (health +0x354 * damage + 50) / 100 (va message when negative), its direction +0x5d8..+0x5e0 the client origin minus the point
void Client_ViewKick(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9BF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9BF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9BF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9CC5;  // 002F9C00 jnl 0x002F9CC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9C06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9C0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9CC5;  // 002F9C12 jnz 0x002F9CC5
    Push(c, c.esi);  // 002F9C18 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002F9C19 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) {  // 002F9C22 jz 0x002F9CC4
        c.ecx = R32(c.esi + 0x354u);  // 002F9C28 mov ecx, [esi+0x354]
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(R32(c.esp + 0xCu)));  // 002F9C2E imul ecx, [esp+0x0C]
        c.ecx = c.ecx + 0x32u;  // 002F9C33 add ecx, 0x32
        c.eax = 0x51EB851Fu;  // 002F9C36 mov eax, 0x51EB851F
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F9C3B imul ecx
        c.ecx = R32(c.esi + 0x23Cu);  // 002F9C3D mov ecx, [esi+0x23C]
        c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002F9C43 sar edx, 0x05
        c.eax = c.edx;  // 002F9C46 mov eax, edx
        c.eax = c.eax >> 31u;  // 002F9C48 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 002F9C4B add eax, edx
        W32(c.ecx + 0x5D4u, c.eax);  // 002F9C4D mov [ecx+0x5D4], eax
        c.edx = R32(c.esi + 0x23Cu);  // 002F9C53 mov edx, [esi+0x23C]
        c.eax = R32(c.edx + 0x5D4u);  // 002F9C59 mov eax, [edx+0x5D4]
        if (int32_t(c.eax) < 0) {  // 002F9C61 jnl 0x002F9C7A
            { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F9C63 fild [esp+0x0C]
            c.esp = c.esp - 0x8u;  // 002F9C67 sub esp, 0x08
            { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F9C6A fstp [esp]
            Push(c, 0x831F1Cu);  // 002F9C6D push 0x831F1C
            CallAt(c, 0x002A93D0, 0x002F9C77);  // 002F9C72 call 0x002A93D0
            c.esp = c.esp + 0xCu;  // 002F9C77 add esp, 0x0C
        }
        c.eax = R32(c.esi + 0x23Cu);  // 002F9C7A mov eax, [esi+0x23C]
        LoadSS(c, 0, R32(c.eax));  // 002F9C80 movss xmm0, dword ptr [eax]
        c.ecx = R32(c.esp + 0x10u);  // 002F9C84 mov ecx, [esp+0x10]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 002F9C88 subss xmm0, [ecx]
        W32(c.eax + 0x5D8u, c.xmm[0].u[0]);  // 002F9C8C movss [eax+0x5D8], xmm0
        c.eax = R32(c.esi + 0x23Cu);  // 002F9C94 mov eax, [esi+0x23C]
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 002F9C9A movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002F9C9F subss xmm0, [ecx+0x04]
        W32(c.eax + 0x5DCu, c.xmm[0].u[0]);  // 002F9CA4 movss [eax+0x5DC], xmm0
        c.esi = R32(c.esi + 0x23Cu);  // 002F9CAC mov esi, [esi+0x23C]
        LoadSS(c, 0, R32(c.esi + 0x8u));  // 002F9CB2 movss xmm0, dword ptr [esi+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 002F9CB7 subss xmm0, [ecx+0x08]
        W32(c.esi + 0x5E0u, c.xmm[0].u[0]);  // 002F9CBC movss [esi+0x5E0], xmm0
    }
    c.esi = Pop(c);  // 002F9CC4 pop esi
loc_002F9CC5:
    return Ret(c);  // 002F9CC5 ret
}

// Client_ClearKickAngles (002F9CD0): an entity handle: its client's +0x4f4..+0x4fc zeroed
void Client_ClearKickAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9CD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9CD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9CD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9D21;  // 002F9CE0 jnl 0x002F9D21
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9CE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9CE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9D21;  // 002F9CEE jnz 0x002F9D21
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9CF0 mov eax, [eax*8+0x97A968]
    c.ecx = 0u;  // 002F9CF7 xor ecx, ecx
    if (c.eax == c.ecx) goto loc_002F9D21;  // 002F9CFB jz 0x002F9D21
    c.edx = R32(c.eax + 0x23Cu);  // 002F9CFD mov edx, [eax+0x23C]
    W32(c.edx + 0x4F4u, c.ecx);  // 002F9D03 mov [edx+0x4F4], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 002F9D09 mov edx, [eax+0x23C]
    W32(c.edx + 0x4F8u, c.ecx);  // 002F9D0F mov [edx+0x4F8], ecx
    c.eax = R32(c.eax + 0x23Cu);  // 002F9D15 mov eax, [eax+0x23C]
    W32(c.eax + 0x4FCu, c.ecx);  // 002F9D1B mov [eax+0x4FC], ecx
loc_002F9D21:
    return Ret(c);  // 002F9D21 ret
}

// Client_GetStance (002F9D90): an entity handle: its client's stance (+0x2c bit 0, bit 1, else) as one of three script strings (0x984bd4, 0x984ae4, 0x984c2c) into the out string (0x11d600)
void Client_GetStance(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9D90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9D94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9D96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9DFC;  // 002F9DA0 jnl 0x002F9DFC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9DA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9DA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9DFC;  // 002F9DAE jnz 0x002F9DFC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9DB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9DFC;  // 002F9DB9 jz 0x002F9DFC
    c.eax = R32(c.eax + 0x23Cu);  // 002F9DBB mov eax, [eax+0x23C]
    if (c.eax == 0) goto loc_002F9DFC;  // 002F9DC3 jz 0x002F9DFC
    c.eax = R32(c.eax + 0x2Cu);  // 002F9DC5 mov eax, [eax+0x2C]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 002F9DCA jz 0x002F9DDB
        c.ecx = R32(c.esp + 0x8u);  // 002F9DCC mov ecx, [esp+0x08]
        Push(c, 0x984BD4u);  // 002F9DD0 push 0x984BD4
        CallAt(c, 0x0011D600, 0x002F9DDA);  // 002F9DD5 call 0x0011D600
        return Ret(c);  // 002F9DDA ret
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 002F9DDD jz 0x002F9DEE
        c.ecx = R32(c.esp + 0x8u);  // 002F9DDF mov ecx, [esp+0x08]
        Push(c, 0x984AE4u);  // 002F9DE3 push 0x984AE4
        CallAt(c, 0x0011D600, 0x002F9DED);  // 002F9DE8 call 0x0011D600
        return Ret(c);  // 002F9DED ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 002F9DEE mov ecx, [esp+0x08]
    Push(c, 0x984C2Cu);  // 002F9DF2 push 0x984C2C
    CallAt(c, 0x0011D600, 0x002F9DFC);  // 002F9DF7 call 0x0011D600
loc_002F9DFC:
    return Ret(c);  // 002F9DFC ret
}

// Ent_SetTargetEnt (002F9E20): an entity handle: its +0x28c set to the argument; a turret's (classname 0x97a81c) byte +5 set to 0xff, else its actor's +0x1380 word to 0xffff
void Ent_SetTargetEnt(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F9E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9E77;  // 002F9E30 jnl 0x002F9E77
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9E32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9E39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9E77;  // 002F9E3E jnz 0x002F9E77
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9E40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9E77;  // 002F9E49 jz 0x002F9E77
    c.ecx = R32(c.esp + 0x8u);  // 002F9E4B mov ecx, [esp+0x08]
    c.edx = R32(c.eax + 0x260u);  // 002F9E4F mov edx, [eax+0x260]
    W32(c.eax + 0x28Cu, c.ecx);  // 002F9E55 mov [eax+0x28C], ecx
    if (c.edx == R32(0x97A81Cu)) {  // 002F9E61 jnz 0x002F9E68
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 002F9E63 mov byte ptr [eax+0x05], 0xFF
        return Ret(c);  // 002F9E67 ret
    }
    c.eax = R32(c.eax + 0x240u);  // 002F9E68 mov eax, [eax+0x240]
    W16(c.eax + 0x1380u, uint16_t(0xFFFFu));  // 002F9E6E mov word ptr [eax+0x1380], 0xFFFF
loc_002F9E77:
    return Ret(c);  // 002F9E77 ret
}

// Ent_ClearTargetIf (002F9E80): an entity handle and a word pointer: when the word is set, a turret's byte +5 set to 0xff, else its actor's +0x1380 word to 0xffff (nothing for a non-turret without an actor)
void Ent_ClearTargetIf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9E80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9E84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F9E86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9EE9;  // 002F9E90 jnl 0x002F9EE9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9E92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F9E99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9EE9;  // 002F9E9E jnz 0x002F9EE9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F9EA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9EE9;  // 002F9EA9 jz 0x002F9EE9
    c.ecx = R32(c.eax + 0x260u);  // 002F9EAB mov ecx, [eax+0x260]
    c.edx = R32(0x97A81Cu);  // 002F9EB1 mov edx, [0x0097A81C]
    ua = c.ecx; ub = c.edx;
    Push(c, c.esi);  // 002F9EB9 push esi
    if (ua != ub) {  // 002F9EBA jz 0x002F9EC6
        c.esi = R32(c.eax + 0x240u);  // 002F9EBC mov esi, [eax+0x240]
        if (c.esi == 0) goto loc_002F9EE8;  // 002F9EC4 jz 0x002F9EE8
    }
    c.esi = R32(c.esp + 0xCu);  // 002F9EC6 mov esi, [esp+0x0C]
    if (R32(c.esi) == 0x0u) goto loc_002F9EE8;  // 002F9ECD jz 0x002F9EE8
    if (c.ecx == c.edx) {  // 002F9ED1 jnz 0x002F9ED9
        W8(c.eax + 0x5u, uint8_t(0xFFu));  // 002F9ED3 mov byte ptr [eax+0x05], 0xFF
        c.esi = Pop(c);  // 002F9ED7 pop esi
        return Ret(c);  // 002F9ED8 ret
    }
    c.eax = R32(c.eax + 0x240u);  // 002F9ED9 mov eax, [eax+0x240]
    W16(c.eax + 0x1380u, uint16_t(0xFFFFu));  // 002F9EDF mov word ptr [eax+0x1380], 0xFFFF
loc_002F9EE8:
    c.esi = Pop(c);  // 002F9EE8 pop esi
loc_002F9EE9:
    return Ret(c);  // 002F9EE9 ret
}

// Turret_GetRange (002FA070): an entity handle: the square root of its turret's +0x48 on the x87 stack; 0 and a va message (not a turret) without one
void Turret_GetRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA070 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA076 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA0C4;  // 002FA080 jnl 0x002FA0C4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA082 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA089 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA0C4;  // 002FA08E jnz 0x002FA0C4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA090 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA0C4;  // 002FA099 jz 0x002FA0C4
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA09B mov ecx, [eax+0x24C]
    if (c.ecx != 0) goto loc_002FA0CB;  // 002FA0A3 jnz 0x002FA0CB
    c.eax = R32(c.eax + 0x25Cu);  // 002FA0A5 mov eax, [eax+0x25C]
    if (c.eax != 0) {  // 002FA0AD jz 0x002FA0B4
        c.eax = c.eax + 0x6u;  // 002FA0AF add eax, 0x06
        goto loc_002FA0B6;  // 002FA0B2 jmp 0x002FA0B6
    }
    c.eax = 0u;  // 002FA0B4 xor eax, eax
loc_002FA0B6:
    Push(c, c.eax);  // 002FA0B6 push eax
    Push(c, 0x832094u);  // 002FA0B7 push 0x832094
    CallAt(c, 0x002A93D0, 0x002FA0C1);  // 002FA0BC call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FA0C1 add esp, 0x08
loc_002FA0C4:
    x87_push(c, double(F(0x83EAFCu)));  // 002FA0C4 fld [0x0083EAFC]
    return Ret(c);  // 002FA0CA ret
loc_002FA0CB:
    x87_push(c, double(F(c.ecx + 0x48u)));  // 002FA0CB fld [ecx+0x48]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002FA0CE fsqrt
    return Ret(c);  // 002FA0D0 ret
}

// Turret_SetRange (002FA0E0): an entity handle: its turret's +0x48 set to the argument squared; a va message (jumped to) when not a turret
void Turret_SetRange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA0E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA0E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA0E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA158;  // 002FA0F0 jnl 0x002FA158
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA0F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA0F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA158;  // 002FA0FE jnz 0x002FA158
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA100 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA158;  // 002FA109 jz 0x002FA158
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA10B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA113 jnz 0x002FA146
        c.eax = R32(c.eax + 0x25Cu);  // 002FA115 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA11D jz 0x002FA133
            c.eax = c.eax + 0x6u;  // 002FA11F add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA122 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA126 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA12E jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA133 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA135 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA139 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA141 jmp 0x002A93D0
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002FA146 movss xmm0, dword ptr [esp+0x08]
    c.xmm[1] = c.xmm[0];  // 002FA14C movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FA14F mulss xmm1, xmm0
    W32(c.ecx + 0x48u, c.xmm[1].u[0]);  // 002FA153 movss [ecx+0x48], xmm1
loc_002FA158:
    return Ret(c);  // 002FA158 ret
}

// Turret_SetF54 (002FA160): an entity handle: its turret's +0x54 set to the float argument; a va message (jumped to) when not a turret
void Turret_SetF54(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA160 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA164 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA166 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA1D1;  // 002FA170 jnl 0x002FA1D1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA172 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA179 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA1D1;  // 002FA17E jnz 0x002FA1D1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA180 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA1D1;  // 002FA189 jz 0x002FA1D1
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA18B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA193 jnz 0x002FA1C6
        c.eax = R32(c.eax + 0x25Cu);  // 002FA195 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA19D jz 0x002FA1B3
            c.eax = c.eax + 0x6u;  // 002FA19F add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA1A2 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA1A6 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA1AE jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA1B3 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA1B5 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA1B9 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA1C1 jmp 0x002A93D0
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002FA1C6 movss xmm0, dword ptr [esp+0x08]
    W32(c.ecx + 0x54u, c.xmm[0].u[0]);  // 002FA1CC movss [ecx+0x54], xmm0
loc_002FA1D1:
    return Ret(c);  // 002FA1D1 ret
}

// Turret_SetFlag10 (002FA250): an entity handle: its turret's byte +3 bit 0x10 set; a va message when not a turret
void Turret_SetFlag10(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA250 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA254 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA256 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA2BC;  // 002FA260 jnl 0x002FA2BC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA262 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA269 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA2BC;  // 002FA26E jnz 0x002FA2BC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA270 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA2BC;  // 002FA279 jz 0x002FA2BC
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA27B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA283 jnz 0x002FA2B2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA285 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA28D jz 0x002FA2A1
            c.eax = c.eax + 0x6u;  // 002FA28F add eax, 0x06
            Push(c, c.eax);  // 002FA292 push eax
            Push(c, 0x832094u);  // 002FA293 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA29D);  // 002FA298 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA29D add esp, 0x08
            return Ret(c);  // 002FA2A0 ret
        }
        c.eax = 0u;  // 002FA2A1 xor eax, eax
        Push(c, c.eax);  // 002FA2A3 push eax
        Push(c, 0x832094u);  // 002FA2A4 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA2AE);  // 002FA2A9 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA2AE add esp, 0x08
        return Ret(c);  // 002FA2B1 ret
    }
    c.eax = R32(c.eax + 0x24Cu);  // 002FA2B2 mov eax, [eax+0x24C]
    W8(c.eax + 0x3u, uint8_t(uint32_t(R8(c.eax + 0x3u)) | 0x10u));  // 002FA2B8 or byte ptr [eax+0x03], 0x10
loc_002FA2BC:
    return Ret(c);  // 002FA2BC ret
}

// Turret_ClearTarget (002FA3B0): an entity handle: its turret's target +8 cleared; va messages when not a turret
void Turret_ClearTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA3B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA3B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA3B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA419;  // 002FA3C0 jnl 0x002FA419
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA3C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA3C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA419;  // 002FA3CE jnz 0x002FA419
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA3D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA419;  // 002FA3D9 jz 0x002FA419
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA3DB mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA3E3 jnz 0x002FA412
        c.eax = R32(c.eax + 0x25Cu);  // 002FA3E5 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA3ED jz 0x002FA401
            c.eax = c.eax + 0x6u;  // 002FA3EF add eax, 0x06
            Push(c, c.eax);  // 002FA3F2 push eax
            Push(c, 0x832094u);  // 002FA3F3 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA3FD);  // 002FA3F8 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA3FD add esp, 0x08
            return Ret(c);  // 002FA400 ret
        }
        c.eax = 0u;  // 002FA401 xor eax, eax
        Push(c, c.eax);  // 002FA403 push eax
        Push(c, 0x832094u);  // 002FA404 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA40E);  // 002FA409 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA40E add esp, 0x08
        return Ret(c);  // 002FA411 ret
    }
    W32(c.ecx + 0x8u, 0x0u);  // 002FA412 mov dword ptr [ecx+0x08], 0x00
loc_002FA419:
    return Ret(c);  // 002FA419 ret
}

// Turret_SetTarget (002FA420): two entity handles: the first one's turret's target +8 set to the second entity; a va message (jumped to) when not a turret
void Turret_SetTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FA420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA426 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4BA;  // 002FA430 jnl 0x002FA4BA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA436 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA43D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA4BA;  // 002FA442 jnz 0x002FA4BA
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002FA444 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_002FA4BA;  // 002FA44D jz 0x002FA4BA
    c.ecx = R32(c.esp + 0x8u);  // 002FA44F mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002FA453 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA455 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4BA;  // 002FA45F jnl 0x002FA4BA
    Push(c, c.esi);  // 002FA461 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 002FA462 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA469 shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 002FA46E pop esi
    if (ua != ub) goto loc_002FA4BA;  // 002FA46F jnz 0x002FA4BA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA471 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA4BA;  // 002FA47A jz 0x002FA4BA
    c.ecx = R32(c.edx + 0x24Cu);  // 002FA47C mov ecx, [edx+0x24C]
    if (c.ecx == 0) {  // 002FA484 jnz 0x002FA4B7
        c.eax = R32(c.edx + 0x25Cu);  // 002FA486 mov eax, [edx+0x25C]
        if (c.eax != 0) {  // 002FA48E jz 0x002FA4A4
            c.eax = c.eax + 0x6u;  // 002FA490 add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA493 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA497 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA49F jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA4A4 xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA4A6 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA4AA mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA4B2 jmp 0x002A93D0
    }
    W32(c.ecx + 0x8u, c.eax);  // 002FA4B7 mov [ecx+0x08], eax
loc_002FA4BA:
    return Ret(c);  // 002FA4BA ret
}

// Ent_GetOwnerHandle (002FA4C0): an entity handle: its owner handle +0x1a0, 0 without the entity
void Ent_GetOwnerHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA4C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA4C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA4C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA4EB;  // 002FA4D0 jnl 0x002FA4EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA4D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA4D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA4EB;  // 002FA4DE jnz 0x002FA4EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA4E0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FA4EE;  // 002FA4E9 jnz 0x002FA4EE
loc_002FA4EB:
    c.eax = 0u;  // 002FA4EB xor eax, eax
    return Ret(c);  // 002FA4ED ret
loc_002FA4EE:
    c.eax = R32(c.eax + 0x1A0u);  // 002FA4EE mov eax, [eax+0x1A0]
    return Ret(c);  // 002FA4F4 ret
}

// Turret_ClearFlag4 (002FA650): an entity handle: its turret's byte +2 bit 4 cleared; va messages when not a turret
void Turret_ClearFlag4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA6B6;  // 002FA660 jnl 0x002FA6B6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA662 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA669 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA6B6;  // 002FA66E jnz 0x002FA6B6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA670 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA6B6;  // 002FA679 jz 0x002FA6B6
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA67B mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA683 jnz 0x002FA6B2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA685 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA68D jz 0x002FA6A1
            c.eax = c.eax + 0x6u;  // 002FA68F add eax, 0x06
            Push(c, c.eax);  // 002FA692 push eax
            Push(c, 0x832094u);  // 002FA693 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA69D);  // 002FA698 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA69D add esp, 0x08
            return Ret(c);  // 002FA6A0 ret
        }
        c.eax = 0u;  // 002FA6A1 xor eax, eax
        Push(c, c.eax);  // 002FA6A3 push eax
        Push(c, 0x832094u);  // 002FA6A4 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA6AE);  // 002FA6A9 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA6AE add esp, 0x08
        return Ret(c);  // 002FA6B1 ret
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) & 0xFBu));  // 002FA6B2 and byte ptr [ecx+0x02], 0xFB
loc_002FA6B6:
    return Ret(c);  // 002FA6B6 ret
}

// Turret_SetFlag4 (002FA6C0): an entity handle: its turret's byte +2 bit 4 set; va messages when not a turret
void Turret_SetFlag4(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA6C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA6C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA6C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA726;  // 002FA6D0 jnl 0x002FA726
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA6D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA6D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA726;  // 002FA6DE jnz 0x002FA726
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA6E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA726;  // 002FA6E9 jz 0x002FA726
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA6EB mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA6F3 jnz 0x002FA722
        c.eax = R32(c.eax + 0x25Cu);  // 002FA6F5 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA6FD jz 0x002FA711
            c.eax = c.eax + 0x6u;  // 002FA6FF add eax, 0x06
            Push(c, c.eax);  // 002FA702 push eax
            Push(c, 0x832094u);  // 002FA703 push 0x832094
            CallAt(c, 0x002A93D0, 0x002FA70D);  // 002FA708 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FA70D add esp, 0x08
            return Ret(c);  // 002FA710 ret
        }
        c.eax = 0u;  // 002FA711 xor eax, eax
        Push(c, c.eax);  // 002FA713 push eax
        Push(c, 0x832094u);  // 002FA714 push 0x832094
        CallAt(c, 0x002A93D0, 0x002FA71E);  // 002FA719 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FA71E add esp, 0x08
        return Ret(c);  // 002FA721 ret
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) | 0x4u));  // 002FA722 or byte ptr [ecx+0x02], 0x04
loc_002FA726:
    return Ret(c);  // 002FA726 ret
}

// Ent_ClearFlag400 (002FA770): an entity handle: its +0x2a4 bit 0x400 cleared
void Ent_ClearFlag400(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA770 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA774 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA776 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA7A5;  // 002FA780 jnl 0x002FA7A5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA782 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA789 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA7A5;  // 002FA78E jnz 0x002FA7A5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA790 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA7A5;  // 002FA799 jz 0x002FA7A5
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFBFFu);  // 002FA79B and dword ptr [eax+0x2A4], 0xFFFFFBFF
loc_002FA7A5:
    return Ret(c);  // 002FA7A5 ret
}

// Ent_SetInList (002FA7B0): an entity handle and a word: G_SetEntityInList960070 (0x2b7500, jumped to) with ecx the entity and dl the word != 0
void Ent_SetInList(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA7B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA7B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA7B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA7EB;  // 002FA7C0 jnl 0x002FA7EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA7C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA7C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA7EB;  // 002FA7CE jnz 0x002FA7EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA7D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA7EB;  // 002FA7D9 jz 0x002FA7EB
    c.ecx = R32(c.esp + 0x8u);  // 002FA7DB mov ecx, [esp+0x08]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 002FA7E1 setnz dl
    c.ecx = c.eax;  // 002FA7E4 mov ecx, eax
    return Jump(c, 0x002B7500);  // 002FA7E6 jmp 0x002B7500
loc_002FA7EB:
    return Ret(c);  // 002FA7EB ret
}

// Ent_Set29C (002FA7F0): an entity handle: its +0x29c set to the byte argument
void Ent_Set29C(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA7F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA7F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA7F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA826;  // 002FA800 jnl 0x002FA826
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA802 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA809 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA826;  // 002FA80E jnz 0x002FA826
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA810 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA826;  // 002FA819 jz 0x002FA826
    c.ecx = uint32_t(R8(c.esp + 0x8u));  // 002FA81B movzx ecx, byte ptr [esp+0x08]
    W32(c.eax + 0x29Cu, c.ecx);  // 002FA820 mov [eax+0x29C], ecx
loc_002FA826:
    return Ret(c);  // 002FA826 ret
}

// Ent_GetHealthFraction (002FA960): an entity handle: on the x87 stack a player's +0x350 over its client's +0x580 when both set, and the health +0x350 over +0x354 when set; 0 without the entity
void Ent_GetHealthFraction(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FA960 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA964 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA966 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA9C7;  // 002FA970 jnl 0x002FA9C7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA972 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA979 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA9C7;  // 002FA97E jnz 0x002FA9C7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA980 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA9C7;  // 002FA989 jz 0x002FA9C7
    c.edx = R32(c.eax + 0x23Cu);  // 002FA98B mov edx, [eax+0x23C]
    if (c.edx == 0) goto loc_002FA9AE;  // 002FA993 jz 0x002FA9AE
    c.ecx = R32(c.eax + 0x350u);  // 002FA995 mov ecx, [eax+0x350]
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 002FA99D mov [esp+0x04], ecx
    if (ua == 0) goto loc_002FA9AE;  // 002FA9A1 jz 0x002FA9AE
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FA9A3 fild [esp+0x04]
    { uint32_t ea = (uint32_t)(c.edx + 0x580u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002FA9A7 fidiv [edx+0x580]
    return Ret(c);  // 002FA9AD ret
loc_002FA9AE:
    c.ecx = R32(c.eax + 0x354u);  // 002FA9AE mov ecx, [eax+0x354]
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 002FA9B6 mov [esp+0x04], ecx
    if (ua == 0) goto loc_002FA9C7;  // 002FA9BA jz 0x002FA9C7
    { uint32_t ea = (uint32_t)(c.eax + 0x350u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FA9BC fild [eax+0x350]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 002FA9C2 fidiv [esp+0x04]
    return Ret(c);  // 002FA9C6 ret
loc_002FA9C7:
    x87_push(c, double(F(0x83EAFCu)));  // 002FA9C7 fld [0x0083EAFC]
    return Ret(c);  // 002FA9CD ret
}

// Ent_IsActiveSpawner (002FA9D0): an entity handle: true when its classname is one of two (0x97a6e0, 0x97a6dc) and its +0x3b4 is set
void Ent_IsActiveSpawner(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA9D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA9D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA9D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAA1E;  // 002FA9E0 jnl 0x002FAA1E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA9E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA9E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAA1E;  // 002FA9EE jnz 0x002FAA1E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA9F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAA1E;  // 002FA9F9 jz 0x002FAA1E
    c.ecx = R32(c.eax + 0x260u);  // 002FA9FB mov ecx, [eax+0x260]
    if (c.ecx != R32(0x97A6E0u)) {  // 002FAA07 jz 0x002FAA11
        if (c.ecx != R32(0x97A6DCu)) goto loc_002FAA1E;  // 002FAA0F jnz 0x002FAA1E
    }
    c.ecx = R32(c.eax + 0x3B4u);  // 002FAA11 mov ecx, [eax+0x3B4]
    if (c.ecx == 0) goto loc_002FAA1E;  // 002FAA19 jz 0x002FAA1E
    SetLow8(c.eax, 0x1u);  // 002FAA1B mov al, 0x01
    return Ret(c);  // 002FAA1D ret
loc_002FAA1E:
    SetLow8(c.eax, 0u);  // 002FAA1E xor al, al
    return Ret(c);  // 002FAA20 ret
}

// Ent_GetCenter (002FAA30): an entity handle: into the out vector its brush model's (+0xdc) center, (mins + maxs) * 0.5, or its origin (+0x140)
void Ent_GetCenter(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAA30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAA34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAA36 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 002FAA3B sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAB0B;  // 002FAA43 jnl 0x002FAB0B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAA49 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAA50 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAB0B;  // 002FAA55 jnz 0x002FAB0B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAA5B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAB0B;  // 002FAA64 jz 0x002FAB0B
    c.ecx = R32(c.eax + 0xDCu);  // 002FAA6A mov ecx, [eax+0xDC]
    if (c.ecx != 0) {  // 002FAA72 jz 0x002FAACB
        LoadSS(c, 3, R32(0x83EB24u));  // 002FAA74 movss xmm3, dword ptr [0x0083EB24]
        LoadSS(c, 0, R32(c.eax + 0x110u));  // 002FAA7C movss xmm0, dword ptr [eax+0x110]
        LoadSS(c, 1, R32(c.eax + 0x114u));  // 002FAA84 movss xmm1, dword ptr [eax+0x114]
        LoadSS(c, 2, R32(c.eax + 0x118u));  // 002FAA8C movss xmm2, dword ptr [eax+0x118]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x100u);  // 002FAA94 addss xmm0, [eax+0x100]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x104u);  // 002FAA9C addss xmm1, [eax+0x104]
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x108u);  // 002FAAA4 addss xmm2, [eax+0x108]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 002FAAAC mulss xmm0, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002FAAB0 mulss xmm1, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002FAAB4 mulss xmm2, xmm3
        W32(c.esp, c.xmm[0].u[0]);  // 002FAAB8 movss [esp], xmm0
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FAABD movss [esp+0x04], xmm1
        W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 002FAAC3 movss [esp+0x08], xmm2
        goto loc_002FAAF4;  // 002FAAC9 jmp 0x002FAAF4
    }
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002FAACB movss xmm0, dword ptr [eax+0x140]
    W32(c.esp, c.xmm[0].u[0]);  // 002FAAD3 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 002FAAD8 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FAAE0 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 002FAAE6 movss xmm0, dword ptr [eax+0x148]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FAAEE movss [esp+0x08], xmm0
loc_002FAAF4:
    c.ecx = R32(c.esp);  // 002FAAF4 mov ecx, [esp]
    c.eax = R32(c.esp + 0x14u);  // 002FAAF7 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x4u);  // 002FAAFB mov edx, [esp+0x04]
    W32(c.eax, c.ecx);  // 002FAAFF mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002FAB01 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 002FAB05 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 002FAB08 mov [eax+0x08], ecx
loc_002FAB0B:
    c.esp = c.esp + 0xCu;  // 002FAB0B add esp, 0x0C
    return Ret(c);  // 002FAB0E ret
}

// Ent_EnableLinkTo (002FAB10): an entity handle: link-to enabled (+0x2a4 bit 0x8000, +0x328 level time, +0x32c 0x1c); for a type 0 entity not yet linked whose classname is not trigger_multiple, a message formatted into a local buffer first
void Ent_EnableLinkTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAB10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAB14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAB16 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 002FAB1B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FABE6;  // 002FAB26 jnl 0x002FABE6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAB2C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAB33 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FABE6;  // 002FAB38 jnz 0x002FABE6
    Push(c, c.esi);  // 002FAB3E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FAB3F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FABE5;  // 002FAB48 jz 0x002FABE5
    if (uint32_t(R8(c.esi)) != 0x0u) goto loc_002FAB94;  // 002FAB51 jnz 0x002FAB94
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x294u)));  // 002FAB53 mov al, byte ptr [esi+0x294]
    if ((c.eax & 0xFF) != 0) goto loc_002FAB94;  // 002FAB5B jnz 0x002FAB94
    c.eax = R32(c.esi + 0x328u);  // 002FAB5D mov eax, [esi+0x328]
    if (c.eax == 0) {  // 002FAB65 jnz 0x002FAB71
        c.eax = R32(c.esi + 0x32Cu);  // 002FAB67 mov eax, [esi+0x32C]
        if (c.eax == 0) goto loc_002FABBE;  // 002FAB6F jz 0x002FABBE
    }
    c.eax = R32(c.esi + 0x25Cu);  // 002FAB71 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 002FAB79 jz 0x002FAB80
        c.eax = c.eax + 0x6u;  // 002FAB7B add eax, 0x06
        goto loc_002FAB82;  // 002FAB7E jmp 0x002FAB82
    }
    c.eax = 0u;  // 002FAB80 xor eax, eax
loc_002FAB82:
    Push(c, 0x832270u);  // 002FAB82 push 0x832270
    Push(c, c.eax);  // 002FAB87 push eax
    CallAt(c, 0x001F1443, 0x002FAB8D);  // 002FAB88 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FAB8D add esp, 0x08
    if (c.eax == 0) goto loc_002FABBE;  // 002FAB92 jz 0x002FABBE
loc_002FAB94:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002FAB94 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 002FAB98 jnb 0x002FABA6
        c.eax = (c.eax & 0xFF);  // 002FAB9A movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 002FAB9D mov eax, [eax*4+0x8D5090]
        goto loc_002FABAB;  // 002FABA4 jmp 0x002FABAB
    }
    c.eax = 0x832838u;  // 002FABA6 mov eax, 0x832838
loc_002FABAB:
    Push(c, c.eax);  // 002FABAB push eax
    c.ecx = c.esp + 0x8u;  // 002FABAC lea ecx, [esp+0x08]
    Push(c, 0x832248u);  // 002FABB0 push 0x832248
    Push(c, c.ecx);  // 002FABB5 push ecx
    CallAt(c, 0x001EE901, 0x002FABBB);  // 002FABB6 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002FABBB add esp, 0x0C
loc_002FABBE:
    c.eax = R32(c.esi + 0x2A4u);  // 002FABBE mov eax, [esi+0x2A4]
    c.edx = R32(0x98540Cu);  // 002FABC4 mov edx, [0x0098540C]
    c.eax = c.eax | 0x8000u;  // 002FABCA or eax, 0x8000
    W32(c.esi + 0x328u, c.edx);  // 002FABCF mov [esi+0x328], edx
    W32(c.esi + 0x32Cu, 0x1Cu);  // 002FABD5 mov dword ptr [esi+0x32C], 0x1C
    W32(c.esi + 0x2A4u, c.eax);  // 002FABDF mov [esi+0x2A4], eax
loc_002FABE5:
    c.esi = Pop(c);  // 002FABE5 pop esi
loc_002FABE6:
    c.esp = c.esp + 0x100u;  // 002FABE6 add esp, 0x100
    return Ret(c);  // 002FABEC ret
}

// Ent_GetAttachTag (002FAC80): an entity handle and an index: the attachment's tag (+0x3dc + index * 8) into the out string (0x11d600)
void Ent_GetAttachTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAC80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FAC84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAC86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FACC0;  // 002FAC90 jnl 0x002FACC0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAC92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAC99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FACC0;  // 002FAC9E jnz 0x002FACC0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FACA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FACC0;  // 002FACA9 jz 0x002FACC0
    c.ecx = R32(c.esp + 0xCu);  // 002FACAB mov ecx, [esp+0x0C]
    c.edx = c.eax + c.ecx * 8 + 0x3DCu;  // 002FACAF lea edx, [eax+ecx*8+0x3DC]
    c.ecx = R32(c.esp + 0x8u);  // 002FACB6 mov ecx, [esp+0x08]
    Push(c, c.edx);  // 002FACBA push edx
    CallAt(c, 0x0011D600, 0x002FACC0);  // 002FACBB call 0x0011D600
loc_002FACC0:
    return Ret(c);  // 002FACC0 ret
}

// Ent_GetAttachModel (002FACD0): an entity handle and an index: the name (+0x48) of the attachment's model (+0x3d8 + index * 8) into the out string
void Ent_GetAttachModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FACD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FACD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FACD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAD13;  // 002FACE0 jnl 0x002FAD13
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FACE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FACE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAD13;  // 002FACEE jnz 0x002FAD13
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FACF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAD13;  // 002FACF9 jz 0x002FAD13
    c.ecx = R32(c.esp + 0xCu);  // 002FACFB mov ecx, [esp+0x0C]
    c.edx = R32(c.eax + c.ecx * 8 + 0x3D8u);  // 002FACFF mov edx, [eax+ecx*8+0x3D8]
    c.eax = R32(c.edx + 0x48u);  // 002FAD06 mov eax, [edx+0x48]
    c.ecx = R32(c.esp + 0x8u);  // 002FAD09 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FAD0D push eax
    CallAt(c, 0x0011DD20, 0x002FAD13);  // 002FAD0E call 0x0011DD20
loc_002FAD13:
    return Ret(c);  // 002FAD13 ret
}

// Ent_IsPlayer (002FADF0): an entity handle: 1 when it has a client (+0x23c), else 0
void Ent_IsPlayer(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FADF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FADF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FADF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAE2B;  // 002FAE00 jnl 0x002FAE2B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAE02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAE09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAE2B;  // 002FAE0E jnz 0x002FAE2B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAE10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FAE2B;  // 002FAE19 jz 0x002FAE2B
    c.ecx = R32(c.eax + 0x23Cu);  // 002FAE1B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002FAE2B;  // 002FAE23 jz 0x002FAE2B
    c.eax = 0x1u;  // 002FAE25 mov eax, 0x01
    return Ret(c);  // 002FAE2A ret
loc_002FAE2B:
    c.eax = 0u;  // 002FAE2B xor eax, eax
    return Ret(c);  // 002FAE2D ret
}

// Ent_HandleOfNumber (002FAFB0): an entity number (below 0x540, read as a handle of serial 0): its handle (+0x224), 0 for a number out of range, a slot whose serial is not 0 or a free slot
void Ent_HandleOfNumber(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FAFB0 mov ecx, [esp+0x04]
    if (c.ecx >= 0x540u) goto loc_002FAFE3;  // 002FAFBA jnb 0x002FAFE3
    c.eax = c.ecx;  // 002FAFBC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FAFBE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FAFE3;  // 002FAFC8 jnl 0x002FAFE3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FAFCA mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FAFD1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FAFE3;  // 002FAFD6 jnz 0x002FAFE3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FAFD8 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FAFE6;  // 002FAFE1 jnz 0x002FAFE6
loc_002FAFE3:
    c.eax = 0u;  // 002FAFE3 xor eax, eax
    return Ret(c);  // 002FAFE5 ret
loc_002FAFE6:
    c.eax = R32(c.eax + 0x224u);  // 002FAFE6 mov eax, [eax+0x224]
    return Ret(c);  // 002FAFEC ret
}

// Ent_SetTargetname (002FB0A0): an entity and a script string: its targetname +0x26c set (0x11d600) and its hash +0x270 (Com_HashKeyNoCase; of an empty name without one)
void Ent_SetTargetname(X86Context& c) {
    Push(c, c.esi);  // 002FB0A0 push esi
    c.esi = R32(c.esp + 0x10u);  // 002FB0A1 mov esi, [esp+0x10]
    Push(c, c.edi);  // 002FB0A5 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FB0A6 mov edi, [esp+0x0C]
    Push(c, c.esi);  // 002FB0AA push esi
    c.ecx = c.edi + 0x26Cu;  // 002FB0AB lea ecx, [edi+0x26C]
    CallAt(c, 0x0011D600, 0x002FB0B6);  // 002FB0B1 call 0x0011D600
    c.eax = R32(c.esi);  // 002FB0B6 mov eax, [esi]
    if (c.eax != 0) {  // 002FB0BA jz 0x002FB0CD
        c.edx = c.eax + 0x6u;  // 002FB0BC lea edx, [eax+0x06]
        CallAt(c, 0x00292FE0, 0x002FB0C4);  // 002FB0BF call 0x00292FE0
        W32(c.edi + 0x270u, c.eax);  // 002FB0C4 mov [edi+0x270], eax
        c.edi = Pop(c);  // 002FB0CA pop edi
        c.esi = Pop(c);  // 002FB0CB pop esi
        return Ret(c);  // 002FB0CC ret
    }
    c.edx = 0u;  // 002FB0CD xor edx, edx
    CallAt(c, 0x00292FE0, 0x002FB0D4);  // 002FB0CF call 0x00292FE0
    W32(c.edi + 0x270u, c.eax);  // 002FB0D4 mov [edi+0x270], eax
    c.edi = Pop(c);  // 002FB0DA pop edi
    c.esi = Pop(c);  // 002FB0DB pop esi
    return Ret(c);  // 002FB0DC ret
}

// Ent_GetTeamString (002FB2B0): an entity handle; ecx the out string: for no handle the string 0x984cb0 (0x11d600); else one of two strings (0x984cb4, 0x984cb8) by the entity's +0x2a4 bit 0x4000
void Ent_GetTeamString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 002FB2B0 mov edx, [esp+0x04]
    if (c.edx == 0) {  // 002FB2B6 jnz 0x002FB2C3
        Push(c, 0x984CB0u);  // 002FB2B8 push 0x984CB0
        CallAt(c, 0x0011D600, 0x002FB2C2);  // 002FB2BD call 0x0011D600
        return Ret(c);  // 002FB2C2 ret
    }
    c.eax = c.edx;  // 002FB2C3 mov eax, edx
    Push(c, c.esi);  // 002FB2C5 push esi
    c.eax = c.eax & 0xFFFu;  // 002FB2C6 and eax, 0xFFF
    c.esi = 0u;  // 002FB2CB xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FB2EB;  // 002FB2D2 jnl 0x002FB2EB
    Push(c, c.edi);  // 002FB2D4 push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002FB2D5 mov edi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002FB2DC shr edx, 0x0C
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 002FB2E1 pop edi
    if (ua != ub) goto loc_002FB2EB;  // 002FB2E2 jnz 0x002FB2EB
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FB2E4 mov esi, [eax*8+0x97A968]
loc_002FB2EB:
    c.eax = R32(c.esi + 0x2A4u);  // 002FB2EB mov eax, [esi+0x2A4]
    ua = ((c.eax >> 8) & 0xFF); ub = 0x40u;
    c.esi = Pop(c);  // 002FB2F4 pop esi
    c.eax = 0x984CB4u;  // 002FB2F5 mov eax, 0x984CB4
    if ((ua & ub) == 0) {  // 002FB2FA jnz 0x002FB301
        c.eax = 0x984CB8u;  // 002FB2FC mov eax, 0x984CB8
    }
    Push(c, c.eax);  // 002FB301 push eax
    CallAt(c, 0x0011D600, 0x002FB307);  // 002FB302 call 0x0011D600
    return Ret(c);  // 002FB307 ret
}

}  // namespace decomp

DECOMP_FUNC(002F9220) { decomp::Ent_IsScriptEntity(ctx); }
DECOMP_FUNC(002F9260) { decomp::Ent_SetF4(ctx); }
DECOMP_FUNC(002F92B0) { decomp::Ent_SetFlag20000000(ctx); }
DECOMP_FUNC(002F9410) { decomp::Level_AddListEntry(ctx); }
DECOMP_FUNC(002F9660) { decomp::Obj_SetHandleField(ctx); }
DECOMP_FUNC(002F96C0) { decomp::GameApi_SetWeaponIndexField(ctx); }
DECOMP_FUNC(002F9710) { decomp::Turret_SetPitchSpeed(ctx); }
DECOMP_FUNC(002F9760) { decomp::Turret_SetYawSpeed(ctx); }
DECOMP_FUNC(002F97B0) { decomp::Turret_SetRightArc(ctx); }
DECOMP_FUNC(002F9800) { decomp::Turret_SetLeftArcNeg(ctx); }
DECOMP_FUNC(002F9850) { decomp::Turret_SetTopArc(ctx); }
DECOMP_FUNC(002F98A0) { decomp::Turret_SetBottomArc(ctx); }
DECOMP_FUNC(002F99D0) { decomp::Ent_SetFlag80000(ctx); }
DECOMP_FUNC(002F9A10) { decomp::Ent_ClearFlag80000(ctx); }
DECOMP_FUNC(002F9A50) { decomp::Ent_ClearFlag40000(ctx); }
DECOMP_FUNC(002F9A90) { decomp::Ent_SetFlag40000(ctx); }
DECOMP_FUNC(002F9B10) { decomp::Ent_Launch(ctx); }
DECOMP_FUNC(002F9B70) { decomp::Ent_ClearFlag8000(ctx); }
DECOMP_FUNC(002F9BB0) { decomp::Ent_SetFlag8000(ctx); }
DECOMP_FUNC(002F9BF0) { decomp::Client_ViewKick(ctx); }
DECOMP_FUNC(002F9CD0) { decomp::Client_ClearKickAngles(ctx); }
DECOMP_FUNC(002F9D90) { decomp::Client_GetStance(ctx); }
DECOMP_FUNC(002F9E20) { decomp::Ent_SetTargetEnt(ctx); }
DECOMP_FUNC(002F9E80) { decomp::Ent_ClearTargetIf(ctx); }
DECOMP_FUNC(002FA070) { decomp::Turret_GetRange(ctx); }
DECOMP_FUNC(002FA0E0) { decomp::Turret_SetRange(ctx); }
DECOMP_FUNC(002FA160) { decomp::Turret_SetF54(ctx); }
DECOMP_FUNC(002FA250) { decomp::Turret_SetFlag10(ctx); }
DECOMP_FUNC(002FA3B0) { decomp::Turret_ClearTarget(ctx); }
DECOMP_FUNC(002FA420) { decomp::Turret_SetTarget(ctx); }
DECOMP_FUNC(002FA4C0) { decomp::Ent_GetOwnerHandle(ctx); }
DECOMP_FUNC(002FA650) { decomp::Turret_ClearFlag4(ctx); }
DECOMP_FUNC(002FA6C0) { decomp::Turret_SetFlag4(ctx); }
DECOMP_FUNC(002FA770) { decomp::Ent_ClearFlag400(ctx); }
DECOMP_FUNC(002FA7B0) { decomp::Ent_SetInList(ctx); }
DECOMP_FUNC(002FA7F0) { decomp::Ent_Set29C(ctx); }
DECOMP_FUNC(002FA960) { decomp::Ent_GetHealthFraction(ctx); }
DECOMP_FUNC(002FA9D0) { decomp::Ent_IsActiveSpawner(ctx); }
DECOMP_FUNC(002FAA30) { decomp::Ent_GetCenter(ctx); }
DECOMP_FUNC(002FAB10) { decomp::Ent_EnableLinkTo(ctx); }
DECOMP_FUNC(002FAC80) { decomp::Ent_GetAttachTag(ctx); }
DECOMP_FUNC(002FACD0) { decomp::Ent_GetAttachModel(ctx); }
DECOMP_FUNC(002FADF0) { decomp::Ent_IsPlayer(ctx); }
DECOMP_FUNC(002FAFB0) { decomp::Ent_HandleOfNumber(ctx); }
DECOMP_FUNC(002FB0A0) { decomp::Ent_SetTargetname(ctx); }
DECOMP_FUNC(002FB2B0) { decomp::Ent_GetTeamString(ctx); }
