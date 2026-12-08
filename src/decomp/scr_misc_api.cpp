// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
#include <cmath>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

}  // namespace

// HudElem_ClearByRef (002FB4E0): a hud element reference (the element's index): the element (index * 0x7c + 0x94cc88) set to its defaults (0x2f6080, jumped to)
void HudElem_ClearByRef(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB4E0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB4E4 mov eax, [eax]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x7Cu));  // 002FB4E6 imul eax, eax, 0x7C
    c.eax = c.eax + 0x94CC88u;  // 002FB4E9 add eax, 0x94CC88
    return Jump(c, 0x002F6080);  // 002FB4EE jmp 0x002F6080
}

// Ent_GetMemContext (002FB5A0): an entity handle: the memory context (0x28e550) of the entity's context id (+0x220), or of the default one ([0x95f638] +0x34) for id -1 or no entity
void Ent_GetMemContext(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FB5A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FB5A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FB5A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FB5CB;  // 002FB5B0 jnl 0x002FB5CB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FB5B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FB5B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FB5CB;  // 002FB5BE jnz 0x002FB5CB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FB5C0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FB5DB;  // 002FB5C9 jnz 0x002FB5DB
loc_002FB5CB:
    c.ecx = R32(0x95F638u);  // 002FB5CB mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x34u);  // 002FB5D1 mov eax, [ecx+0x34]
    Push(c, c.eax);  // 002FB5D4 push eax
    CallAt(c, 0x0028E550, 0x002FB5DA);  // 002FB5D5 call 0x0028E550
    return Ret(c);  // 002FB5DA ret
loc_002FB5DB:
    c.eax = R32(c.eax + 0x220u);  // 002FB5DB mov eax, [eax+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x95F638u);  // 002FB5E4 mov ecx, [0x0095F638]
    if (ua == ub) {  // 002FB5EA jnz 0x002FB5EF
        c.eax = R32(c.ecx + 0x34u);  // 002FB5EC mov eax, [ecx+0x34]
    }
    Push(c, c.eax);  // 002FB5EF push eax
    CallAt(c, 0x0028E550, 0x002FB5F5);  // 002FB5F0 call 0x0028E550
    return Ret(c);  // 002FB5F5 ret
}

// Weapon_GetClassName (002FB620): out string and a weapon name: the class name (table 0x8d237c by the weapon def's +0x94) of the named weapon, "none" (0x832430) when no weapon has the name
void Weapon_GetClassName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FB620 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 002FB624 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB646;  // 002FB628 jz 0x002FB646
    c.edx = c.eax + 0x6u;  // 002FB62A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB646;  // 002FB62F jz 0x002FB646
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB646;  // 002FB634 jz 0x002FB646
    Push(c, c.esi);  // 002FB636 push esi
    CallAt(c, 0x00292FE0, 0x002FB63C);  // 002FB637 call 0x00292FE0
    c.esi = c.eax;  // 002FB63C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB643);  // 002FB63E call 0x002ACB00
    c.esi = Pop(c);  // 002FB643 pop esi
    goto loc_002FB648;  // 002FB644 jmp 0x002FB648
loc_002FB646:
    SetLow8(c.eax, 0u);  // 002FB646 xor al, al
loc_002FB648:
    c.eax = (c.eax & 0xFF);  // 002FB648 movzx eax, al
    if (c.eax == 0) {  // 002FB64D jnz 0x002FB65E
        c.ecx = R32(c.esp + 0x4u);  // 002FB64F mov ecx, [esp+0x04]
        Push(c, 0x832430u);  // 002FB653 push 0x832430
        CallAt(c, 0x0011DD20, 0x002FB65D);  // 002FB658 call 0x0011DD20
        return Ret(c);  // 002FB65D ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB65E mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB664 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x94u);  // 002FB667 mov eax, [edx+0x94]
    c.ecx = R32(c.eax * 4 + 0x8D237Cu);  // 002FB66D mov ecx, [eax*4+0x8D237C]
    Push(c, c.ecx);  // 002FB674 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002FB675 mov ecx, [esp+0x08]
    CallAt(c, 0x0011DD20, 0x002FB67E);  // 002FB679 call 0x0011DD20
    return Ret(c);  // 002FB67E ret
}

// Weapon_GetField6D8 (002FB680): a weapon name: the named weapon def's +0x6d8, 0 when no weapon has the name
void Weapon_GetField6D8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB680 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB684 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB6A6;  // 002FB688 jz 0x002FB6A6
    c.edx = c.eax + 0x6u;  // 002FB68A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB6A6;  // 002FB68F jz 0x002FB6A6
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB6A6;  // 002FB694 jz 0x002FB6A6
    Push(c, c.esi);  // 002FB696 push esi
    CallAt(c, 0x00292FE0, 0x002FB69C);  // 002FB697 call 0x00292FE0
    c.esi = c.eax;  // 002FB69C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB6A3);  // 002FB69E call 0x002ACB00
    c.esi = Pop(c);  // 002FB6A3 pop esi
    goto loc_002FB6A8;  // 002FB6A4 jmp 0x002FB6A8
loc_002FB6A6:
    SetLow8(c.eax, 0u);  // 002FB6A6 xor al, al
loc_002FB6A8:
    c.eax = (c.eax & 0xFF);  // 002FB6A8 movzx eax, al
    if (c.eax == 0) {  // 002FB6AD jnz 0x002FB6B0
        return Ret(c);  // 002FB6AF ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB6B0 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB6B6 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x6D8u);  // 002FB6B9 mov eax, [edx+0x6D8]
    return Ret(c);  // 002FB6BF ret
}

// Weapon_GetField6D4 (002FB6C0): a weapon name: the named weapon def's +0x6d4, 0 when no weapon has the name
void Weapon_GetField6D4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB6C0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB6C4 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB6E6;  // 002FB6C8 jz 0x002FB6E6
    c.edx = c.eax + 0x6u;  // 002FB6CA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB6E6;  // 002FB6CF jz 0x002FB6E6
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB6E6;  // 002FB6D4 jz 0x002FB6E6
    Push(c, c.esi);  // 002FB6D6 push esi
    CallAt(c, 0x00292FE0, 0x002FB6DC);  // 002FB6D7 call 0x00292FE0
    c.esi = c.eax;  // 002FB6DC mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB6E3);  // 002FB6DE call 0x002ACB00
    c.esi = Pop(c);  // 002FB6E3 pop esi
    goto loc_002FB6E8;  // 002FB6E4 jmp 0x002FB6E8
loc_002FB6E6:
    SetLow8(c.eax, 0u);  // 002FB6E6 xor al, al
loc_002FB6E8:
    c.eax = (c.eax & 0xFF);  // 002FB6E8 movzx eax, al
    if (c.eax == 0) {  // 002FB6ED jnz 0x002FB6F0
        return Ret(c);  // 002FB6EF ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB6F0 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB6F6 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x6D4u);  // 002FB6F9 mov eax, [edx+0x6D4]
    return Ret(c);  // 002FB6FF ret
}

// Weapon_GetAmmoTableValue (002FB700): a weapon name: the word of the table 0x935338 at the named weapon def's +0x5a0, 0 when no weapon has the name
void Weapon_GetAmmoTableValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB700 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB704 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB726;  // 002FB708 jz 0x002FB726
    c.edx = c.eax + 0x6u;  // 002FB70A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB726;  // 002FB70F jz 0x002FB726
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB726;  // 002FB714 jz 0x002FB726
    Push(c, c.esi);  // 002FB716 push esi
    CallAt(c, 0x00292FE0, 0x002FB71C);  // 002FB717 call 0x00292FE0
    c.esi = c.eax;  // 002FB71C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB723);  // 002FB71E call 0x002ACB00
    c.esi = Pop(c);  // 002FB723 pop esi
    goto loc_002FB728;  // 002FB724 jmp 0x002FB728
loc_002FB726:
    SetLow8(c.eax, 0u);  // 002FB726 xor al, al
loc_002FB728:
    c.eax = (c.eax & 0xFF);  // 002FB728 movzx eax, al
    if (c.eax == 0) {  // 002FB72D jnz 0x002FB730
        return Ret(c);  // 002FB72F ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB730 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB736 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x5A0u);  // 002FB739 mov eax, [edx+0x5A0]
    c.eax = R32(c.eax * 4 + 0x935338u);  // 002FB73F mov eax, [eax*4+0x935338]
    return Ret(c);  // 002FB746 ret
}

// Weapon_GetTimeSeconds (002FB750): a weapon name: st0 the named weapon def's +0x5dc (milliseconds) times 0x83eb4c, or 0x83eafc when no weapon has the name
void Weapon_GetTimeSeconds(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FB750 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FB754 mov eax, [eax]
    if (c.eax == 0) goto loc_002FB776;  // 002FB758 jz 0x002FB776
    c.edx = c.eax + 0x6u;  // 002FB75A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FB776;  // 002FB75F jz 0x002FB776
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FB776;  // 002FB764 jz 0x002FB776
    Push(c, c.esi);  // 002FB766 push esi
    CallAt(c, 0x00292FE0, 0x002FB76C);  // 002FB767 call 0x00292FE0
    c.esi = c.eax;  // 002FB76C mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FB773);  // 002FB76E call 0x002ACB00
    c.esi = Pop(c);  // 002FB773 pop esi
    goto loc_002FB778;  // 002FB774 jmp 0x002FB778
loc_002FB776:
    SetLow8(c.eax, 0u);  // 002FB776 xor al, al
loc_002FB778:
    c.eax = (c.eax & 0xFF);  // 002FB778 movzx eax, al
    if (c.eax == 0) {  // 002FB77D jnz 0x002FB786
        x87_push(c, double(F(0x83EAFCu)));  // 002FB77F fld [0x0083EAFC]
        return Ret(c);  // 002FB785 ret
    }
    c.ecx = R32(0x95F4D8u);  // 002FB786 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FB78C mov edx, [ecx+eax*4]
    { uint32_t ea = (uint32_t)(c.edx + 0x5DCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002FB78F fild [edx+0x5DC]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FB795 fmul [0x0083EB4C]
    return Ret(c);  // 002FB79B ret
}

// Level_ChangeMap (002FB7A0): unless a change is already on ([0x95bf9c]): the map name copied to 0x985ecc (up to 0xff characters) and the change flags 0x985eb0 and 0x985eb8 set
void Level_ChangeMap(X86Context& c) {
    c.eax = R32(0x95BF9Cu);  // 002FB7A0 mov eax, [0x0095BF9C]
    if (c.eax != 0) goto loc_002FB7E8;  // 002FB7A7 jnz 0x002FB7E8
    c.eax = R32(c.esp + 0x4u);  // 002FB7A9 mov eax, [esp+0x04]
    W32(0x985EB0u, 0x1u);  // 002FB7AD mov dword ptr [0x00985EB0], 0x01
    c.eax = R32(c.eax);  // 002FB7B7 mov eax, [eax]
    if (c.eax != 0) {  // 002FB7BB jz 0x002FB7C2
        c.eax = c.eax + 0x6u;  // 002FB7BD add eax, 0x06
        goto loc_002FB7C4;  // 002FB7C0 jmp 0x002FB7C4
    }
    c.eax = 0u;  // 002FB7C2 xor eax, eax
loc_002FB7C4:
    Push(c, 0xFFu);  // 002FB7C4 push 0xFF
    Push(c, c.eax);  // 002FB7C9 push eax
    Push(c, 0x985ECCu);  // 002FB7CA push 0x985ECC
    CallAt(c, 0x001EED80, 0x002FB7D4);  // 002FB7CF call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FB7D4 add esp, 0x0C
    W8(0x985FCBu, uint8_t(0x0u));  // 002FB7D7 mov byte ptr [0x00985FCB], 0x00
    W32(0x985EB8u, 0x1u);  // 002FB7DE mov dword ptr [0x00985EB8], 0x01
loc_002FB7E8:
    return Ret(c);  // 002FB7E8 ret
}

// Level_ChangeMapDelayed (002FB7F0): Level_ChangeMap with a delay: the seconds times 0x83eb9c plus 0x83eb24 to 0x985ec8 (again from [0x95c028] when that is not negative)
void Level_ChangeMapDelayed(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x95BF9Cu);  // 002FB7F0 mov eax, [0x0095BF9C]
    if (c.eax != 0) goto loc_002FB886;  // 002FB7F7 jnz 0x002FB886
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002FB7FD movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 002FB803 movss xmm1, dword ptr [0x0083EB9C]
    LoadSS(c, 2, R32(0x83EB24u));  // 002FB80B movss xmm2, dword ptr [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002FB813 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002FB817 addss xmm0, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002FB81B cvttss2si eax, xmm0
    LoadSS(c, 0, R32(0x95C028u));  // 002FB81F movss xmm0, dword ptr [0x0095C028]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(0x985EC8u, c.eax);  // 002FB82E mov [0x00985EC8], eax
    if (fa >= fb) {  // 002FB833 jb 0x002FB847
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002FB835 mulss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002FB839 addss xmm0, xmm2
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002FB83D cvttss2si ecx, xmm0
        W32(0x985EC8u, c.ecx);  // 002FB841 mov [0x00985EC8], ecx
    }
    c.edx = R32(c.esp + 0x4u);  // 002FB847 mov edx, [esp+0x04]
    W32(0x985EB0u, 0x1u);  // 002FB84B mov dword ptr [0x00985EB0], 0x01
    c.eax = R32(c.edx);  // 002FB855 mov eax, [edx]
    if (c.eax != 0) {  // 002FB859 jz 0x002FB860
        c.eax = c.eax + 0x6u;  // 002FB85B add eax, 0x06
        goto loc_002FB862;  // 002FB85E jmp 0x002FB862
    }
    c.eax = 0u;  // 002FB860 xor eax, eax
loc_002FB862:
    Push(c, 0xFFu);  // 002FB862 push 0xFF
    Push(c, c.eax);  // 002FB867 push eax
    Push(c, 0x985ECCu);  // 002FB868 push 0x985ECC
    CallAt(c, 0x001EED80, 0x002FB872);  // 002FB86D call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FB872 add esp, 0x0C
    W8(0x985FCBu, uint8_t(0x0u));  // 002FB875 mov byte ptr [0x00985FCB], 0x00
    W32(0x985EB8u, 0x1u);  // 002FB87C mov dword ptr [0x00985EB8], 0x01
loc_002FB886:
    return Ret(c);  // 002FB886 ret
}

// Level_EndMission (002FB890): when the level's end entity (0x24d700) has +0x350 above 0 and no change is on: the change set up as by Level_ChangeMap, 0x985eb4 set when the name is "gamefinished"
void Level_EndMission(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x97A75Cu);  // 002FB890 mov eax, [0x0097A75C]
    Push(c, c.ebx);  // 002FB895 push ebx
    Push(c, c.esi);  // 002FB896 push esi
    Push(c, c.edi);  // 002FB897 push edi
    Push(c, c.eax);  // 002FB898 push eax
    c.edi = 0x260u;  // 002FB899 mov edi, 0x260
    c.esi = 0x97A8C0u;  // 002FB89E mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x002FB8A8);  // 002FB8A3 call 0x0024D700
    c.ecx = R32(c.eax + 0x350u);  // 002FB8A8 mov ecx, [eax+0x350]
    c.ebx = 0u;  // 002FB8AE xor ebx, ebx
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_002FB966;  // 002FB8B2 jle 0x002FB966
    if (R32(0x95BF9Cu) != c.ebx) goto loc_002FB966;  // 002FB8BE jnz 0x002FB966
    LoadSS(c, 0, R32(0x95C028u));  // 002FB8C4 movss xmm0, dword ptr [0x0095C028]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    W32(0x985EC8u, c.ebx);  // 002FB8D3 mov [0x00985EC8], ebx
    W32(0x985EC4u, c.ebx);  // 002FB8D9 mov [0x00985EC4], ebx
    if (fa >= fb) {  // 002FB8DF jb 0x002FB8FB
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002FB8E1 mulss xmm0, [0x0083EB9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002FB8E9 addss xmm0, [0x0083EB24]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002FB8F1 cvttss2si ecx, xmm0
        W32(0x985EC8u, c.ecx);  // 002FB8F5 mov [0x00985EC8], ecx
    }
    c.esi = R32(c.esp + 0x10u);  // 002FB8FB mov esi, [esp+0x10]
    c.eax = R32(c.esi);  // 002FB8FF mov eax, [esi]
    ua = c.eax; ub = c.ebx;
    c.edi = 0x1u;  // 002FB903 mov edi, 0x01
    if (ua == ub) goto loc_002FB92E;  // 002FB908 jz 0x002FB92E
    c.eax = c.eax + 0x6u;  // 002FB90A add eax, 0x06
    if (c.eax == c.ebx) goto loc_002FB92E;  // 002FB90F jz 0x002FB92E
    Push(c, 0x1869Fu);  // 002FB911 push 0x1869F
    Push(c, 0x8324C4u);  // 002FB916 push 0x8324C4
    Push(c, c.eax);  // 002FB91B push eax
    CallAt(c, 0x000441C0, 0x002FB921);  // 002FB91C call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002FB921 add esp, 0x0C
    if (c.eax != c.ebx) goto loc_002FB92E;  // 002FB926 jnz 0x002FB92E
    W32(0x985EB4u, c.edi);  // 002FB928 mov [0x00985EB4], edi
loc_002FB92E:
    W32(0x985EB8u, c.edi);  // 002FB92E mov [0x00985EB8], edi
    W32(0x985EBCu, c.ebx);  // 002FB934 mov [0x00985EBC], ebx
    W32(0x985EB0u, c.edi);  // 002FB93A mov [0x00985EB0], edi
    c.eax = R32(c.esi);  // 002FB940 mov eax, [esi]
    if (c.eax != c.ebx) {  // 002FB944 jz 0x002FB94B
        c.eax = c.eax + 0x6u;  // 002FB946 add eax, 0x06
        goto loc_002FB94D;  // 002FB949 jmp 0x002FB94D
    }
    c.eax = 0u;  // 002FB94B xor eax, eax
loc_002FB94D:
    Push(c, 0xFFu);  // 002FB94D push 0xFF
    Push(c, c.eax);  // 002FB952 push eax
    Push(c, 0x985ECCu);  // 002FB953 push 0x985ECC
    CallAt(c, 0x001EED80, 0x002FB95D);  // 002FB958 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FB95D add esp, 0x0C
    W8(0x985FCBu, uint8_t((c.ebx & 0xFF)));  // 002FB960 mov byte ptr [0x00985FCB], bl
loc_002FB966:
    c.edi = Pop(c);  // 002FB966 pop edi
    c.esi = Pop(c);  // 002FB967 pop esi
    c.ebx = Pop(c);  // 002FB968 pop ebx
    return Ret(c);  // 002FB969 ret
}

// Player_GetNameByNumber (002FB970): out string and a client number: the name (+0x578) of the client with that number (+0x4) in the client list ([0x95f4d8], [0x95f4d4]), following +0x718 to one with a name; else "" and a message
void Player_GetNameByNumber(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FB970 mov ecx, [0x0095F4D4]
    c.edx = R32(0x95F4D8u);  // 002FB976 mov edx, [0x0095F4D8]
    Push(c, c.ebx);  // 002FB97C push ebx
    Push(c, c.esi);  // 002FB97D push esi
    c.eax = 0u;  // 002FB97E xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FB982 push edi
    c.edi = R32(c.esp + 0x14u);  // 002FB983 mov edi, [esp+0x14]
    if (int32_t(ua) < 0) goto loc_002FB99D;  // 002FB987 jl 0x002FB99D
    c.esp = c.esp;  // 002FB989 lea esp, [esp]
loc_002FB990:
    c.esi = R32(c.edx + c.eax * 4);  // 002FB990 mov esi, [edx+eax*4]
    if (c.edi == R32(c.esi + 0x4u)) goto loc_002FB99F;  // 002FB996 jz 0x002FB99F
    c.eax = c.eax + 1u;  // 002FB998 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FB990;  // 002FB99B jle 0x002FB990
loc_002FB99D:
    SetLow8(c.eax, 0u);  // 002FB99D xor al, al
loc_002FB99F:
    c.esi = (c.eax & 0xFF);  // 002FB99F movzx esi, al
    if (c.esi == 0) {  // 002FB9A4 jnz 0x002FB9BE
        if (c.edi == 0xFEFEFEFEu) goto loc_002FB9EA;  // 002FB9AC jz 0x002FB9EA
        if (c.edi == R32(0x97A86Cu)) goto loc_002FB9EA;  // 002FB9B4 jz 0x002FB9EA
        Push(c, c.edi);  // 002FB9B6 push edi
        Push(c, 0x832524u);  // 002FB9B7 push 0x832524
        goto loc_002FB9E2;  // 002FB9BC jmp 0x002FB9E2
    }
    c.eax = c.esi;  // 002FB9BE mov eax, esi
loc_002FB9C0:
    c.ecx = R32(c.edx + c.eax * 4);  // 002FB9C0 mov ecx, [edx+eax*4]
    c.ebx = R32(c.ecx + 0x578u);  // 002FB9C3 mov ebx, [ecx+0x578]
    if (uint32_t(R8(c.ebx)) != 0x0u) goto loc_002FBA00;  // 002FB9CC jnz 0x002FBA00
    c.eax = R32(c.ecx + 0x718u);  // 002FB9CE mov eax, [ecx+0x718]
    if (c.eax != 0) {  // 002FB9D6 jz 0x002FB9DC
        if (c.eax != c.esi) goto loc_002FB9C0;  // 002FB9DA jnz 0x002FB9C0
    }
    Push(c, c.edi);  // 002FB9DC push edi
    Push(c, 0x8324D8u);  // 002FB9DD push 0x8324D8
loc_002FB9E2:
    CallAt(c, 0x002A93D0, 0x002FB9E7);  // 002FB9E2 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FB9E7 add esp, 0x08
loc_002FB9EA:
    c.esi = R32(c.esp + 0x10u);  // 002FB9EA mov esi, [esp+0x10]
    Push(c, 0x82DFEBu);  // 002FB9EE push 0x82DFEB
    c.ecx = c.esi;  // 002FB9F3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FB9FA);  // 002FB9F5 call 0x0011EB50
    c.edi = Pop(c);  // 002FB9FA pop edi
    c.eax = c.esi;  // 002FB9FB mov eax, esi
    c.esi = Pop(c);  // 002FB9FD pop esi
    c.ebx = Pop(c);  // 002FB9FE pop ebx
    return Ret(c);  // 002FB9FF ret
loc_002FBA00:
    c.eax = R32(c.edx + c.eax * 4);  // 002FBA00 mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x578u);  // 002FBA03 mov ecx, [eax+0x578]
    c.esi = R32(c.esp + 0x10u);  // 002FBA09 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 002FBA0D push ecx
    c.ecx = c.esi;  // 002FBA0E mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBA15);  // 002FBA10 call 0x0011EB50
    c.edi = Pop(c);  // 002FBA15 pop edi
    c.eax = c.esi;  // 002FBA16 mov eax, esi
    c.esi = Pop(c);  // 002FBA18 pop esi
    c.ebx = Pop(c);  // 002FBA19 pop ebx
    return Ret(c);  // 002FBA1A ret
}

// Player_GetNameByNumber2 (002FBA20): the same as Player_GetNameByNumber (a second copy of it in the script interface)
void Player_GetNameByNumber2(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4D4u);  // 002FBA20 mov ecx, [0x0095F4D4]
    c.edx = R32(0x95F4D8u);  // 002FBA26 mov edx, [0x0095F4D8]
    Push(c, c.ebx);  // 002FBA2C push ebx
    Push(c, c.esi);  // 002FBA2D push esi
    c.eax = 0u;  // 002FBA2E xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FBA32 push edi
    c.edi = R32(c.esp + 0x14u);  // 002FBA33 mov edi, [esp+0x14]
    if (int32_t(ua) < 0) goto loc_002FBA4D;  // 002FBA37 jl 0x002FBA4D
    c.esp = c.esp;  // 002FBA39 lea esp, [esp]
loc_002FBA40:
    c.esi = R32(c.edx + c.eax * 4);  // 002FBA40 mov esi, [edx+eax*4]
    if (c.edi == R32(c.esi + 0x4u)) goto loc_002FBA4F;  // 002FBA46 jz 0x002FBA4F
    c.eax = c.eax + 1u;  // 002FBA48 inc eax
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FBA40;  // 002FBA4B jle 0x002FBA40
loc_002FBA4D:
    SetLow8(c.eax, 0u);  // 002FBA4D xor al, al
loc_002FBA4F:
    c.esi = (c.eax & 0xFF);  // 002FBA4F movzx esi, al
    if (c.esi == 0) {  // 002FBA54 jnz 0x002FBA6E
        if (c.edi == 0xFEFEFEFEu) goto loc_002FBA9A;  // 002FBA5C jz 0x002FBA9A
        if (c.edi == R32(0x97A86Cu)) goto loc_002FBA9A;  // 002FBA64 jz 0x002FBA9A
        Push(c, c.edi);  // 002FBA66 push edi
        Push(c, 0x832524u);  // 002FBA67 push 0x832524
        goto loc_002FBA92;  // 002FBA6C jmp 0x002FBA92
    }
    c.eax = c.esi;  // 002FBA6E mov eax, esi
loc_002FBA70:
    c.ecx = R32(c.edx + c.eax * 4);  // 002FBA70 mov ecx, [edx+eax*4]
    c.ebx = R32(c.ecx + 0x578u);  // 002FBA73 mov ebx, [ecx+0x578]
    if (uint32_t(R8(c.ebx)) != 0x0u) goto loc_002FBAB0;  // 002FBA7C jnz 0x002FBAB0
    c.eax = R32(c.ecx + 0x718u);  // 002FBA7E mov eax, [ecx+0x718]
    if (c.eax != 0) {  // 002FBA86 jz 0x002FBA8C
        if (c.eax != c.esi) goto loc_002FBA70;  // 002FBA8A jnz 0x002FBA70
    }
    Push(c, c.edi);  // 002FBA8C push edi
    Push(c, 0x8324D8u);  // 002FBA8D push 0x8324D8
loc_002FBA92:
    CallAt(c, 0x002A93D0, 0x002FBA97);  // 002FBA92 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FBA97 add esp, 0x08
loc_002FBA9A:
    c.esi = R32(c.esp + 0x10u);  // 002FBA9A mov esi, [esp+0x10]
    Push(c, 0x82DFEBu);  // 002FBA9E push 0x82DFEB
    c.ecx = c.esi;  // 002FBAA3 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBAAA);  // 002FBAA5 call 0x0011EB50
    c.edi = Pop(c);  // 002FBAAA pop edi
    c.eax = c.esi;  // 002FBAAB mov eax, esi
    c.esi = Pop(c);  // 002FBAAD pop esi
    c.ebx = Pop(c);  // 002FBAAE pop ebx
    return Ret(c);  // 002FBAAF ret
loc_002FBAB0:
    c.eax = R32(c.edx + c.eax * 4);  // 002FBAB0 mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x578u);  // 002FBAB3 mov ecx, [eax+0x578]
    c.esi = R32(c.esp + 0x10u);  // 002FBAB9 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 002FBABD push ecx
    c.ecx = c.esi;  // 002FBABE mov ecx, esi
    CallAt(c, 0x0011EB50, 0x002FBAC5);  // 002FBAC0 call 0x0011EB50
    c.edi = Pop(c);  // 002FBAC5 pop edi
    c.eax = c.esi;  // 002FBAC6 mov eax, esi
    c.esi = Pop(c);  // 002FBAC8 pop esi
    c.ebx = Pop(c);  // 002FBAC9 pop ebx
    return Ret(c);  // 002FBACA ret
}

// ScrEvent_QueueFloat (002FBBA0): a queued script event (0x14 bytes from the small heap [0x95f56c]) holding an argument object with a float (vtable 0x831810), appended to the event list 0x8dd200 (count 0x8dd1f8)
void ScrEvent_QueueFloat(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBBA0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBBA6 push esi
    Push(c, 0x0u);  // 002FBBA7 push 0x00
    Push(c, 0x14u);  // 002FBBA9 push 0x14
    CallAt(c, 0x00044850, 0x002FBBB0);  // 002FBBAB call 0x00044850
    c.esi = c.eax;  // 002FBBB0 mov esi, eax
    if (c.esi == 0) goto loc_002FBC13;  // 002FBBB4 jz 0x002FBC13
    c.ecx = R32(0x95F574u);  // 002FBBB6 mov ecx, [0x0095F574]
    Push(c, 0x0u);  // 002FBBBC push 0x00
    Push(c, 0x14u);  // 002FBBBE push 0x14
    CallAt(c, 0x00044850, 0x002FBBC5);  // 002FBBC0 call 0x00044850
    if (c.eax != 0) {  // 002FBBC7 jz 0x002FBBF1
        c.ecx = R32(c.esp + 0x14u);  // 002FBBC9 mov ecx, [esp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002FBBCD movss xmm0, dword ptr [esp+0x10]
        W32(c.eax + 0x4u, 0x0u);  // 002FBBD3 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FBBDA mov dword ptr [eax+0x08], 0x00
        W32(c.eax, 0x831810u);  // 002FBBE1 mov dword ptr [eax], 0x831810
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002FBBE7 movss [eax+0x0C], xmm0
        W32(c.eax + 0x10u, c.ecx);  // 002FBBEC mov [eax+0x10], ecx
        goto loc_002FBBF3;  // 002FBBEF jmp 0x002FBBF3
    }
    c.eax = 0u;  // 002FBBF1 xor eax, eax
loc_002FBBF3:
    c.edx = R32(c.esp + 0xCu);  // 002FBBF3 mov edx, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002FBBF7 mov ecx, [esp+0x08]
    W32(c.esi, 0x0u);  // 002FBBFB mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBC01 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edx);  // 002FBC08 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 002FBC0B mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 002FBC0E mov [esi+0x10], eax
    goto loc_002FBC15;  // 002FBC11 jmp 0x002FBC15
loc_002FBC13:
    c.esi = 0u;  // 002FBC13 xor esi, esi
loc_002FBC15:
    W32(c.esi, 0x8DD200u);  // 002FBC15 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBC1B mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBC20 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBC23 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBC25 mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBC2A inc eax
    W32(0x8DD204u, c.esi);  // 002FBC2B mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBC31 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBC36 pop esi
    return Ret(c);  // 002FBC37 ret
}

// ScrEvent_QueueString (002FBCD0): the same with a script string argument (vtable 0x7f963c, the string copied by 0x11d5e0)
void ScrEvent_QueueString(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBCD0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBCD6 push esi
    Push(c, 0x0u);  // 002FBCD7 push 0x00
    Push(c, 0x14u);  // 002FBCD9 push 0x14
    CallAt(c, 0x00044850, 0x002FBCE0);  // 002FBCDB call 0x00044850
    c.esi = c.eax;  // 002FBCE0 mov esi, eax
    if (c.esi == 0) goto loc_002FBD42;  // 002FBCE4 jz 0x002FBD42
    c.ecx = R32(0x95F574u);  // 002FBCE6 mov ecx, [0x0095F574]
    Push(c, c.edi);  // 002FBCEC push edi
    Push(c, 0x0u);  // 002FBCED push 0x00
    Push(c, 0x10u);  // 002FBCEF push 0x10
    CallAt(c, 0x00044850, 0x002FBCF6);  // 002FBCF1 call 0x00044850
    c.edi = c.eax;  // 002FBCF6 mov edi, eax
    if (c.edi != 0) {  // 002FBCFA jz 0x002FBD1F
        c.eax = R32(c.esp + 0x14u);  // 002FBCFC mov eax, [esp+0x14]
        W32(c.edi + 0x4u, 0x0u);  // 002FBD00 mov dword ptr [edi+0x04], 0x00
        W32(c.edi + 0x8u, 0x0u);  // 002FBD07 mov dword ptr [edi+0x08], 0x00
        Push(c, c.eax);  // 002FBD0E push eax
        c.ecx = c.edi + 0xCu;  // 002FBD0F lea ecx, [edi+0x0C]
        W32(c.edi, 0x7F963Cu);  // 002FBD12 mov dword ptr [edi], 0x7F963C
        CallAt(c, 0x0011D5E0, 0x002FBD1D);  // 002FBD18 call 0x0011D5E0
        goto loc_002FBD21;  // 002FBD1D jmp 0x002FBD21
    }
    c.edi = 0u;  // 002FBD1F xor edi, edi
loc_002FBD21:
    c.ecx = R32(c.esp + 0x10u);  // 002FBD21 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 002FBD25 mov edx, [esp+0x0C]
    W32(c.esi + 0x10u, c.edi);  // 002FBD29 mov [esi+0x10], edi
    W32(c.esi, 0x0u);  // 002FBD2C mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBD32 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.ecx);  // 002FBD39 mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.edx);  // 002FBD3C mov [esi+0x0C], edx
    c.edi = Pop(c);  // 002FBD3F pop edi
    goto loc_002FBD44;  // 002FBD40 jmp 0x002FBD44
loc_002FBD42:
    c.esi = 0u;  // 002FBD42 xor esi, esi
loc_002FBD44:
    W32(c.esi, 0x8DD200u);  // 002FBD44 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBD4A mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBD4F mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBD52 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBD54 mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBD59 inc eax
    W32(0x8DD204u, c.esi);  // 002FBD5A mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBD60 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBD65 pop esi
    return Ret(c);  // 002FBD66 ret
}

// Scr_DebugLine (002FBF20): a debug line (DebugDraw_AddLine) from the start to the end point with a colour
void Scr_DebugLine(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002FBF20 sub esp, 0x10
    c.eax = R32(c.esp + 0x1Cu);  // 002FBF23 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 002FBF27 movss xmm0, dword ptr [eax]
    c.edx = R32(c.esp + 0x14u);  // 002FBF2B mov edx, [esp+0x14]
    Push(c, 0x0u);  // 002FBF2F push 0x00
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FBF31 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FBF37 movss xmm0, dword ptr [eax+0x04]
    Push(c, 0x1u);  // 002FBF3C push 0x01
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FBF3E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FBF44 movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 002FBF49 mov eax, [esp+0x2C]
    Push(c, 0x0u);  // 002FBF4D push 0x00
    Push(c, c.eax);  // 002FBF4F push eax
    c.eax = R32(c.esp + 0x28u);  // 002FBF50 mov eax, [esp+0x28]
    c.ecx = c.esp + 0x10u;  // 002FBF54 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 002FBF58 push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FBF59 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002FBF5F movss xmm0, dword ptr [esp+0x34]
    Push(c, c.edx);  // 002FBF65 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002FBF66 movss [esp+0x24], xmm0
    CallAt(c, 0x002B2F20, 0x002FBF71);  // 002FBF6C call 0x002B2F20
    c.esp = c.esp + 0x28u;  // 002FBF71 add esp, 0x28
    return Ret(c);  // 002FBF74 ret
}

// Scr_DebugPrint3D (002FBF80): a debug string (DebugDraw_AddString) at a point with a colour and scale
void Scr_DebugPrint3D(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 002FBF80 sub esp, 0x10
    c.eax = R32(c.esp + 0x1Cu);  // 002FBF83 mov eax, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax));  // 002FBF87 movss xmm0, dword ptr [eax]
    W32(c.esp, c.xmm[0].u[0]);  // 002FBF8B movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002FBF90 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002FBF95 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002FBF9B movss xmm0, dword ptr [eax+0x08]
    c.eax = R32(c.esp + 0x18u);  // 002FBFA0 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 002FBFA4 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FBFA8 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002FBFAE movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FBFB4 movss [esp+0x0C], xmm0
    if (ua != 0) {  // 002FBFBA jz 0x002FBFC1
        c.eax = c.eax + 0x6u;  // 002FBFBC add eax, 0x06
        goto loc_002FBFC3;  // 002FBFBF jmp 0x002FBFC3
    }
    c.eax = 0u;  // 002FBFC1 xor eax, eax
loc_002FBFC3:
    c.ecx = R32(c.esp + 0x24u);  // 002FBFC3 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x14u);  // 002FBFC7 mov edx, [esp+0x14]
    Push(c, c.edi);  // 002FBFCB push edi
    Push(c, 0x1u);  // 002FBFCC push 0x01
    Push(c, c.eax);  // 002FBFCE push eax
    Push(c, c.ecx);  // 002FBFCF push ecx
    Push(c, c.edx);  // 002FBFD0 push edx
    c.edi = c.esp + 0x14u;  // 002FBFD1 lea edi, [esp+0x14]
    CallAt(c, 0x002B30D0, 0x002FBFDA);  // 002FBFD5 call 0x002B30D0
    c.esp = c.esp + 0x10u;  // 002FBFDA add esp, 0x10
    c.edi = Pop(c);  // 002FBFDD pop edi
    c.esp = c.esp + 0x10u;  // 002FBFDE add esp, 0x10
    return Ret(c);  // 002FBFE1 ret
}

// ScrNotifyMap_EraseKey (002FBFF0): a key erased from the int map 0x95fe00 (0x14af0); al 1 when it was there
void ScrNotifyMap_EraseKey(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002FBFF0 push ecx
    Push(c, c.esi);  // 002FBFF1 push esi
    c.ecx = c.esp + 0xCu;  // 002FBFF2 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x4u;  // 002FBFF6 lea eax, [esp+0x04]
    c.esi = 0x95FE00u;  // 002FBFFA mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x002FC004);  // 002FBFFF call 0x00014E40
    c.eax = R32(c.esp + 0x4u);  // 002FC004 mov eax, [esp+0x04]
    ua = c.eax; ub = R32(0x95FE08u);
    c.esi = Pop(c);  // 002FC00E pop esi
    if (ua != ub) {  // 002FC00F jz 0x002FC028
        Push(c, c.ebx);  // 002FC011 push ebx
        Push(c, c.edi);  // 002FC012 push edi
        Push(c, c.eax);  // 002FC013 push eax
        c.ebx = c.esp + 0xCu;  // 002FC014 lea ebx, [esp+0x0C]
        c.edi = 0x95FE00u;  // 002FC018 mov edi, 0x95FE00
        CallAt(c, 0x00014AF0, 0x002FC022);  // 002FC01D call 0x00014AF0
        c.edi = Pop(c);  // 002FC022 pop edi
        SetLow8(c.eax, 0x1u);  // 002FC023 mov al, 0x01
        c.ebx = Pop(c);  // 002FC025 pop ebx
        c.ecx = Pop(c);  // 002FC026 pop ecx
        return Ret(c);  // 002FC027 ret
    }
    SetLow8(c.eax, 0u);  // 002FC028 xor al, al
    c.ecx = Pop(c);  // 002FC02A pop ecx
    return Ret(c);  // 002FC02B ret
}

// ScrEntWait_Think (002FC110): ecx a wait on an entity: done (+0xc 1, eax 3) when the entity (+0x14) is gone; else its time (+0x1c) counted down by the frame time (0x8ddaa0) and, when it has run out, a key list lookup of +0x18 (0x13df0)
void ScrEntWait_Think(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 002FC110 push esi
    c.esi = c.ecx;  // 002FC111 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 002FC113 mov ecx, [esi+0x14]
    c.eax = c.ecx;  // 002FC116 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC118 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC13D;  // 002FC122 jnl 0x002FC13D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FC124 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC12B shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FC13D;  // 002FC130 jnz 0x002FC13D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC132 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FC14A;  // 002FC13B jnz 0x002FC14A
loc_002FC13D:
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC13D mov byte ptr [esi+0x0C], 0x01
    c.eax = 0x3u;  // 002FC141 mov eax, 0x03
    c.esi = Pop(c);  // 002FC146 pop esi
    return Ret(c, 0x4);  // 002FC147 ret 0x04
loc_002FC14A:
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002FC14A movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8DDAA0u);  // 002FC14F subss xmm0, [0x008DDAA0]
    c.xmm[1] = X86Xmm{};  // 002FC157 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002FC15D movss [esi+0x1C], xmm0
    if (fa < fb) {  // 002FC162 jnb 0x002FC192
        c.ecx = R32(c.esp + 0x8u);  // 002FC164 mov ecx, [esp+0x08]
        c.edx = R32(c.ecx + 0x10u);  // 002FC168 mov edx, [ecx+0x10]
        c.edx = c.edx >> 7u;  // 002FC16B shr edx, 0x07
        if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_002FC19D;  // 002FC171 jz 0x002FC19D
        c.edx = R32(c.eax + 0x230u);  // 002FC173 mov edx, [eax+0x230]
        if (c.edx == 0) goto loc_002FC19D;  // 002FC17B jz 0x002FC19D
        c.eax = R32(c.esi + 0x18u);  // 002FC17D mov eax, [esi+0x18]
        c.ecx = c.esp + 0x8u;  // 002FC180 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 002FC184 push ecx
        W32(c.esp + 0xCu, c.eax);  // 002FC185 mov [esp+0x0C], eax
        CallAt(c, 0x00013DF0, 0x002FC18E);  // 002FC189 call 0x00013DF0
        if ((c.eax & 0xFF) == 0) goto loc_002FC19D;  // 002FC190 jz 0x002FC19D
    }
    c.eax = R32(c.esi + 0x10u);  // 002FC192 mov eax, [esi+0x10]
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC195 mov byte ptr [esi+0x0C], 0x01
    c.esi = Pop(c);  // 002FC199 pop esi
    return Ret(c, 0x4);  // 002FC19A ret 0x04
loc_002FC19D:
    c.eax = 0u;  // 002FC19D xor eax, eax
    c.esi = Pop(c);  // 002FC19F pop esi
    return Ret(c, 0x4);  // 002FC1A0 ret 0x04
}

// ScrHandles_Free (002FC340): ecx a holder: a handle given back to its 256-slot table (+0x30, 0x14850) unless 0
void ScrHandles_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FC340 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002FC346 jz 0x002FC355
        Push(c, c.esi);  // 002FC348 push esi
        c.esi = c.ecx;  // 002FC349 mov esi, ecx
        Push(c, c.eax);  // 002FC34B push eax
        c.esi = c.esi + 0x30u;  // 002FC34C add esi, 0x30
        CallAt(c, 0x00014850, 0x002FC354);  // 002FC34F call 0x00014850
        c.esi = Pop(c);  // 002FC354 pop esi
    }
    return Ret(c, 0x4);  // 002FC355 ret 0x04
}

// ScrHandles_FreeOf (002FC360): ecx a holder, edi an object: the object's handle (+0x14) given back to the table (+0x30) and cleared
void ScrHandles_FreeOf(X86Context& c) {
    c.eax = R32(c.edi + 0x14u);  // 002FC360 mov eax, [edi+0x14]
    if (c.eax != 0) {  // 002FC365 jz 0x002FC37B
        Push(c, c.esi);  // 002FC367 push esi
        c.esi = c.ecx;  // 002FC368 mov esi, ecx
        Push(c, c.eax);  // 002FC36A push eax
        c.esi = c.esi + 0x30u;  // 002FC36B add esi, 0x30
        CallAt(c, 0x00014850, 0x002FC373);  // 002FC36E call 0x00014850
        W32(c.edi + 0x14u, 0x0u);  // 002FC373 mov dword ptr [edi+0x14], 0x00
        c.esi = Pop(c);  // 002FC37A pop esi
    }
    return Ret(c);  // 002FC37B ret
}

// ScrHandles_Alloc (002FC380): esi a holder, edi an object: a handle taken from the table (+0x30, 0x147e0), the object stored at its slot (+0x50) and the handle written to the object (+0x14) and the out argument
void ScrHandles_Alloc(X86Context& c) {
    Push(c, c.ebx);  // 002FC380 push ebx
    Push(c, c.ebp);  // 002FC381 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002FC382 mov ebp, [esp+0x0C]
    c.eax = c.esi + 0x30u;  // 002FC386 lea eax, [esi+0x30]
    c.ebx = c.esp + 0xCu;  // 002FC389 lea ebx, [esp+0x0C]
    CallAt(c, 0x000147E0, 0x002FC392);  // 002FC38D call 0x000147E0
    c.ecx = R32(c.eax);  // 002FC392 mov ecx, [eax]
    c.eax = c.ecx;  // 002FC394 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002FC396 and eax, 0xFF
    if (int32_t(c.eax) < int32_t(0x100u)) {  // 002FC3A0 jnl 0x002FC3A6
        W32(c.esi + c.eax * 8 + 0x50u, c.edi);  // 002FC3A2 mov [esi+eax*8+0x50], edi
    }
    W32(c.edi + 0x14u, c.ecx);  // 002FC3A6 mov [edi+0x14], ecx
    W32(c.ebp, c.ecx);  // 002FC3A9 mov [ebp], ecx
    c.eax = c.ebp;  // 002FC3AC mov eax, ebp
    c.ebp = Pop(c);  // 002FC3AE pop ebp
    c.ebx = Pop(c);  // 002FC3AF pop ebx
    return Ret(c, 0x4);  // 002FC3B0 ret 0x04
}

// ScrThread_LinkWaiter (002FC400): eax a thread: flags +0x10 or 0x212 and the waiter node (argument +4) appended to its list (+0x20, count +0x18)
void ScrThread_LinkWaiter(X86Context& c) {
    c.edx = R32(c.eax + 0x10u);  // 002FC400 mov edx, [eax+0x10]
    c.edx = c.edx | 0x2u;  // 002FC403 or edx, 0x02
    W32(c.eax + 0x10u, c.edx);  // 002FC406 mov [eax+0x10], edx
    c.ecx = c.edx;  // 002FC409 mov ecx, edx
    c.ecx = c.ecx | 0x10u;  // 002FC40B or ecx, 0x10
    W32(c.eax + 0x10u, c.ecx);  // 002FC40E mov [eax+0x10], ecx
    c.edx = c.ecx;  // 002FC411 mov edx, ecx
    c.ecx = R32(c.esp + 0x4u);  // 002FC413 mov ecx, [esp+0x04]
    c.edx = c.edx | 0x200u;  // 002FC417 or edx, 0x200
    W32(c.eax + 0x10u, c.edx);  // 002FC41D mov [eax+0x10], edx
    c.ecx = c.ecx + 0x4u;  // 002FC420 add ecx, 0x04
    c.edx = c.eax + 0x20u;  // 002FC423 lea edx, [eax+0x20]
    W32(c.ecx, c.edx);  // 002FC426 mov [ecx], edx
    c.edx = R32(c.eax + 0x24u);  // 002FC428 mov edx, [eax+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 002FC42B mov [ecx+0x04], edx
    W32(c.edx, c.ecx);  // 002FC42E mov [edx], ecx
    W32(c.eax + 0x24u, c.ecx);  // 002FC430 mov [eax+0x24], ecx
    W32(c.eax + 0x18u, R32(c.eax + 0x18u) + 1u);  // 002FC433 inc [eax+0x18]
    return Ret(c, 0x4);  // 002FC436 ret 0x04
}

// ScrThread_Init (002FC5F0): eax a thread: its fields cleared, ecx and edx stored (+0x8, +0xc), its waiter list emptied and flags 1 (or 0x401 when the argument byte is set)
void ScrThread_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002FC5F0 push ebx
    c.ebx = 0u;  // 002FC5F1 xor ebx, ebx
    W32(c.eax, c.ebx);  // 002FC5F3 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 002FC5F5 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 002FC5F8 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002FC5FB mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.ebx);  // 002FC5FE mov [eax+0x10], ebx
    W32(c.eax + 0x14u, c.ebx);  // 002FC601 mov [eax+0x14], ebx
    W32(c.eax + 0x20u, c.ebx);  // 002FC604 mov [eax+0x20], ebx
    W32(c.eax + 0x18u, c.ebx);  // 002FC607 mov [eax+0x18], ebx
    c.ecx = c.eax + 0x20u;  // 002FC60A lea ecx, [eax+0x20]
    W32(c.eax + 0x1Cu, c.ecx);  // 002FC60D mov [eax+0x1C], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002FC610 mov cl, byte ptr [esp+0x08]
    c.edx = c.eax + 0x1Cu;  // 002FC614 lea edx, [eax+0x1C]
    W32(c.eax + 0x24u, c.edx);  // 002FC617 mov [eax+0x24], edx
    W32(c.eax + 0x2Cu, c.ebx);  // 002FC61A mov [eax+0x2C], ebx
    W32(c.eax + 0x30u, c.ebx);  // 002FC61D mov [eax+0x30], ebx
    c.edx = R32(c.eax + 0x10u);  // 002FC620 mov edx, [eax+0x10]
    c.edx = c.edx | 0x1u;  // 002FC623 or edx, 0x01
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.eax + 0x10u, c.edx);  // 002FC628 mov [eax+0x10], edx
    c.ebx = Pop(c);  // 002FC62B pop ebx
    if (ua != ub) {  // 002FC62C jz 0x002FC639
        c.ecx = c.edx;  // 002FC62E mov ecx, edx
        c.ecx = c.ecx | 0x400u;  // 002FC630 or ecx, 0x400
        W32(c.eax + 0x10u, c.ecx);  // 002FC636 mov [eax+0x10], ecx
    }
    return Ret(c, 0x4);  // 002FC639 ret 0x04
}

// AnimTree_FreeAllNotetracks (002FC640): the notetracks of every anim tree from 1 below [0x927098] freed (AnimTree_FreeNotetracks)
void AnimTree_FreeAllNotetracks(X86Context& c) {
    c.eax = R32(0x927098u);  // 002FC640 mov eax, [0x00927098]
    Push(c, c.esi);  // 002FC645 push esi
    c.esi = 0x1u;  // 002FC646 mov esi, 0x01
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_002FC661;  // 002FC64D jle 0x002FC661
loc_002FC650:
    c.eax = c.esi;  // 002FC650 mov eax, esi
    CallAt(c, 0x002F6840, 0x002FC657);  // 002FC652 call 0x002F6840
    c.eax = R32(0x927098u);  // 002FC657 mov eax, [0x00927098]
    c.esi = c.esi + 1u;  // 002FC65C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002FC650;  // 002FC65F jl 0x002FC650
loc_002FC661:
    c.esi = Pop(c);  // 002FC661 pop esi
    return Ret(c);  // 002FC662 ret
}

// Objective_ToggleRing (002FC710): an objective index (0 to 15): its configstring (0x10 + index) "ring" key set to 1 when it was 0 or missing, else 0; a message for a bad index
void Objective_ToggleRing(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002FC710 mov eax, [esp+0x04]
    c.esp = c.esp - 0x100u;  // 002FC714 sub esp, 0x100
    if (int32_t(c.eax) < 0) goto loc_002FC7D1;  // 002FC71C jl 0x002FC7D1
    if (int32_t(c.eax) >= int32_t(0x10u)) goto loc_002FC7D1;  // 002FC725 jnl 0x002FC7D1
    Push(c, c.esi);  // 002FC72B push esi
    c.esi = c.eax + 0x10u;  // 002FC72C lea esi, [eax+0x10]
    if (int32_t(c.esi) >= 0) {  // 002FC731 jl 0x002FC73B
        if (int32_t(c.esi) < int32_t(0x400u)) goto loc_002FC74B;  // 002FC739 jl 0x002FC74B
    }
    Push(c, c.esi);  // 002FC73B push esi
    Push(c, 0x832D34u);  // 002FC73C push 0x832D34
    Push(c, 0x1u);  // 002FC741 push 0x01
    CallAt(c, 0x002938F0, 0x002FC748);  // 002FC743 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FC748 add esp, 0x0C
loc_002FC74B:
    c.eax = R32(c.esi * 4 + 0x964CE0u);  // 002FC74B mov eax, [esi*4+0x964CE0]
    if (c.eax != 0) {  // 002FC754 jz 0x002FC75B
        c.eax = c.eax + 0x6u;  // 002FC756 add eax, 0x06
        goto loc_002FC75D;  // 002FC759 jmp 0x002FC75D
    }
    c.eax = 0u;  // 002FC75B xor eax, eax
loc_002FC75D:
    Push(c, c.edi);  // 002FC75D push edi
    Push(c, 0xFFu);  // 002FC75E push 0xFF
    Push(c, c.eax);  // 002FC763 push eax
    c.eax = c.esp + 0x10u;  // 002FC764 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002FC768 push eax
    CallAt(c, 0x001EED80, 0x002FC76E);  // 002FC769 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FC76E add esp, 0x0C
    c.edi = 0x831A24u;  // 002FC771 mov edi, 0x831A24
    c.ecx = c.esp + 0x8u;  // 002FC776 lea ecx, [esp+0x08]
    W8(c.esp + 0x107u, uint8_t(0x0u));  // 002FC77A mov byte ptr [esp+0x107], 0x00
    CallAt(c, 0x002B8F50, 0x002FC787);  // 002FC782 call 0x002B8F50
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edi = Pop(c);  // 002FC78A pop edi
    if (ua == ub) {  // 002FC78B jnz 0x002FC791
        c.eax = 0u;  // 002FC78D xor eax, eax
        goto loc_002FC79A;  // 002FC78F jmp 0x002FC79A
    }
    Push(c, c.eax);  // 002FC791 push eax
    CallAt(c, 0x001EEB81, 0x002FC797);  // 002FC792 call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 002FC797 add esp, 0x04
loc_002FC79A:
    c.ecx = 0u;  // 002FC79A xor ecx, ecx
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 002FC79E setz cl
    Push(c, c.ecx);  // 002FC7A1 push ecx
    Push(c, 0x82DED4u);  // 002FC7A2 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FC7AC);  // 002FC7A7 call 0x002A93D0
    c.edx = c.esp + 0xCu;  // 002FC7AC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002FC7B0 push edx
    c.ecx = 0x831A24u;  // 002FC7B1 mov ecx, 0x831A24
    CallAt(c, 0x002AFF40, 0x002FC7BB);  // 002FC7B6 call 0x002AFF40
    c.eax = c.esp + 0x10u;  // 002FC7BB lea eax, [esp+0x10]
    Push(c, c.eax);  // 002FC7BF push eax
    Push(c, c.esi);  // 002FC7C0 push esi
    CallAt(c, 0x002BFD80, 0x002FC7C6);  // 002FC7C1 call 0x002BFD80
    c.esp = c.esp + 0x14u;  // 002FC7C6 add esp, 0x14
    c.esi = Pop(c);  // 002FC7C9 pop esi
    c.esp = c.esp + 0x100u;  // 002FC7CA add esp, 0x100
    return Ret(c);  // 002FC7D0 ret
loc_002FC7D1:
    Push(c, 0xFu);  // 002FC7D1 push 0x0F
    Push(c, c.eax);  // 002FC7D3 push eax
    Push(c, 0x831B38u);  // 002FC7D4 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FC7DE);  // 002FC7D9 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FC7DE add esp, 0x0C
    c.esp = c.esp + 0x100u;  // 002FC7E1 add esp, 0x100
    return Ret(c);  // 002FC7E7 ret
}

// Objective_SetOrigin (002FC7F0): an objective index (0 to 15) and a point: its configstring's "org" key set to the point as three integers
void Objective_SetOrigin(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FC7F0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x100u;  // 002FC7F4 sub esp, 0x100
    if (int32_t(c.eax) < 0) goto loc_002FC895;  // 002FC7FC jl 0x002FC895
    if (int32_t(c.eax) >= int32_t(0x10u)) goto loc_002FC895;  // 002FC805 jnl 0x002FC895
    Push(c, c.esi);  // 002FC80B push esi
    c.esi = c.eax + 0x10u;  // 002FC80C lea esi, [eax+0x10]
    if (int32_t(c.esi) >= 0) {  // 002FC811 jl 0x002FC81B
        if (int32_t(c.esi) < int32_t(0x400u)) goto loc_002FC82B;  // 002FC819 jl 0x002FC82B
    }
    Push(c, c.esi);  // 002FC81B push esi
    Push(c, 0x832D34u);  // 002FC81C push 0x832D34
    Push(c, 0x1u);  // 002FC821 push 0x01
    CallAt(c, 0x002938F0, 0x002FC828);  // 002FC823 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FC828 add esp, 0x0C
loc_002FC82B:
    c.eax = R32(c.esi * 4 + 0x964CE0u);  // 002FC82B mov eax, [esi*4+0x964CE0]
    if (c.eax != 0) {  // 002FC834 jz 0x002FC83B
        c.eax = c.eax + 0x6u;  // 002FC836 add eax, 0x06
        goto loc_002FC83D;  // 002FC839 jmp 0x002FC83D
    }
    c.eax = 0u;  // 002FC83B xor eax, eax
loc_002FC83D:
    Push(c, 0xFFu);  // 002FC83D push 0xFF
    Push(c, c.eax);  // 002FC842 push eax
    c.eax = c.esp + 0xCu;  // 002FC843 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002FC847 push eax
    CallAt(c, 0x001EED80, 0x002FC84D);  // 002FC848 call 0x001EED80
    c.eax = R32(c.esp + 0x118u);  // 002FC84D mov eax, [esp+0x118]
    c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x8u)));  // 002FC854 cvttss2si ecx, [eax+0x08]
    c.edx = uint32_t(sse_cvtt(F(c.eax + 0x4u)));  // 002FC859 cvttss2si edx, [eax+0x04]
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 002FC85E cvttss2si eax, [eax]
    Push(c, c.ecx);  // 002FC862 push ecx
    Push(c, c.edx);  // 002FC863 push edx
    Push(c, c.eax);  // 002FC864 push eax
    Push(c, 0x831A30u);  // 002FC865 push 0x831A30
    W8(c.esp + 0x11Fu, uint8_t(0x0u));  // 002FC86A mov byte ptr [esp+0x11F], 0x00
    CallAt(c, 0x002A93D0, 0x002FC877);  // 002FC872 call 0x002A93D0
    c.ecx = c.esp + 0x20u;  // 002FC877 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002FC87B push ecx
    c.ecx = 0x831A2Cu;  // 002FC87C mov ecx, 0x831A2C
    CallAt(c, 0x002AFF40, 0x002FC886);  // 002FC881 call 0x002AFF40
    c.edx = c.esp + 0x24u;  // 002FC886 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002FC88A push edx
    Push(c, c.esi);  // 002FC88B push esi
    CallAt(c, 0x002BFD80, 0x002FC891);  // 002FC88C call 0x002BFD80
    c.esp = c.esp + 0x28u;  // 002FC891 add esp, 0x28
    c.esi = Pop(c);  // 002FC894 pop esi
loc_002FC895:
    c.esp = c.esp + 0x100u;  // 002FC895 add esp, 0x100
    return Ret(c);  // 002FC89B ret
}

// Objective_Delete (002FC8A0): an objective index (0 to 15): its configstring emptied; a message for a bad index
void Objective_Delete(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FC8A0 mov eax, [esp+0x04]
    if (int32_t(c.eax) < 0) goto loc_002FC906;  // 002FC8A6 jl 0x002FC906
    if (int32_t(c.eax) >= int32_t(0x10u)) goto loc_002FC906;  // 002FC8AB jnl 0x002FC906
    Push(c, c.esi);  // 002FC8AD push esi
    c.esi = c.eax + 0x10u;  // 002FC8AE lea esi, [eax+0x10]
    if (int32_t(c.esi) >= 0) {  // 002FC8B3 jl 0x002FC8BD
        if (int32_t(c.esi) < int32_t(0x400u)) goto loc_002FC8CD;  // 002FC8BB jl 0x002FC8CD
    }
    Push(c, c.esi);  // 002FC8BD push esi
    Push(c, 0x832D34u);  // 002FC8BE push 0x832D34
    Push(c, 0x1u);  // 002FC8C3 push 0x01
    CallAt(c, 0x002938F0, 0x002FC8CA);  // 002FC8C5 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FC8CA add esp, 0x0C
loc_002FC8CD:
    c.eax = R32(c.esi * 4 + 0x964CE0u);  // 002FC8CD mov eax, [esi*4+0x964CE0]
    if (c.eax != 0) {  // 002FC8D6 jz 0x002FC8DD
        c.eax = c.eax + 0x6u;  // 002FC8D8 add eax, 0x06
        goto loc_002FC8DF;  // 002FC8DB jmp 0x002FC8DF
    }
    c.eax = 0u;  // 002FC8DD xor eax, eax
loc_002FC8DF:
    Push(c, 0x3u);  // 002FC8DF push 0x03
    Push(c, c.eax);  // 002FC8E1 push eax
    c.eax = c.esp + 0x10u;  // 002FC8E2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 002FC8E6 push eax
    CallAt(c, 0x001EED80, 0x002FC8EC);  // 002FC8E7 call 0x001EED80
    c.ecx = c.esp + 0x14u;  // 002FC8EC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002FC8F0 push ecx
    Push(c, c.esi);  // 002FC8F1 push esi
    W8(c.esp + 0x1Fu, uint8_t(0x0u));  // 002FC8F2 mov byte ptr [esp+0x1F], 0x00
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 002FC8F7 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x002BFD80, 0x002FC901);  // 002FC8FC call 0x002BFD80
    c.esp = c.esp + 0x14u;  // 002FC901 add esp, 0x14
    c.esi = Pop(c);  // 002FC904 pop esi
    return Ret(c);  // 002FC905 ret
loc_002FC906:
    Push(c, 0xFu);  // 002FC906 push 0x0F
    Push(c, c.eax);  // 002FC908 push eax
    Push(c, 0x831B38u);  // 002FC909 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FC913);  // 002FC90E call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FC913 add esp, 0x0C
    return Ret(c);  // 002FC916 ret
}

// Scr_SetReverb (002FC9D0): a client's reverb command ("reverb \"%s\" %g %g") sent to it
void Scr_SetReverb(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x10u)));  // 002FC9D0 fld [esp+0x10]
    c.eax = R32(c.esp + 0x8u);  // 002FC9D4 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 002FC9D8 mov ecx, [eax]
    c.esp = c.esp - 0x10u;  // 002FC9DA sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FC9DD fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002FC9E1 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FC9E5 fstp [esp]
    Push(c, c.ecx);  // 002FC9E8 push ecx
    Push(c, 0x831D48u);  // 002FC9E9 push 0x831D48
    CallAt(c, 0x002A93D0, 0x002FC9F3);  // 002FC9EE call 0x002A93D0
    c.edx = R32(c.esp + 0x1Cu);  // 002FC9F3 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 002FC9F7 push edx
    CallAt(c, 0x002BFFD0, 0x002FC9FD);  // 002FC9F8 call 0x002BFFD0
    c.esp = c.esp + 0x1Cu;  // 002FC9FD add esp, 0x1C
    return Ret(c);  // 002FCA00 ret
}

// Cmd_Noclip (002FCA10): the first client's noclip (+0x584) switched, 0x95f679 noted and GAME_NOCLIPON or GAME_NOCLIPOFF printed to it
void Cmd_Noclip(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F534u);  // 002FCA10 mov eax, [0x0095F534]
    Push(c, c.esi);  // 002FCA15 push esi
    c.esi = R32(c.eax + 0x4u);  // 002FCA16 mov esi, [eax+0x04]
    if (c.esi == 0) goto loc_002FCA70;  // 002FCA1B jz 0x002FCA70
    c.eax = R32(c.esi + 0x23Cu);  // 002FCA1D mov eax, [esi+0x23C]
    c.ecx = R32(c.eax + 0x584u);  // 002FCA23 mov ecx, [eax+0x584]
    ua = c.ecx;
    Push(c, c.edi);  // 002FCA2B push edi
    if (ua != 0) {  // 002FCA2C jz 0x002FCA3C
        c.edi = 0x831D78u;  // 002FCA2E mov edi, 0x831D78
        W8(0x95F679u, uint8_t(0x0u));  // 002FCA33 mov byte ptr [0x0095F679], 0x00
        goto loc_002FCA48;  // 002FCA3A jmp 0x002FCA48
    }
    c.edi = 0x831D68u;  // 002FCA3C mov edi, 0x831D68
    W8(0x95F679u, uint8_t(0x1u));  // 002FCA41 mov byte ptr [0x0095F679], 0x01
loc_002FCA48:
    c.edx = 0u;  // 002FCA48 xor edx, edx
    SetLow8(c.edx, (c.ecx == 0) ? 1u : 0u);  // 002FCA4C setz dl
    Push(c, c.edi);  // 002FCA4F push edi
    Push(c, 0x831D5Cu);  // 002FCA50 push 0x831D5C
    W32(c.eax + 0x584u, c.edx);  // 002FCA55 mov [eax+0x584], edx
    c.esi = R32(c.esi + 0x224u);  // 002FCA5B mov esi, [esi+0x224]
    CallAt(c, 0x002A93D0, 0x002FCA66);  // 002FCA61 call 0x002A93D0
    Push(c, c.esi);  // 002FCA66 push esi
    CallAt(c, 0x002BFFD0, 0x002FCA6C);  // 002FCA67 call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 002FCA6C add esp, 0x0C
    c.edi = Pop(c);  // 002FCA6F pop edi
loc_002FCA70:
    c.esi = Pop(c);  // 002FCA70 pop esi
    return Ret(c);  // 002FCA71 ret
}

// Scr_ClosePopup (002FCA80): "popupclose" sent to the clients (SV_GameSendServerCommand, jumped to)
void Scr_ClosePopup(X86Context& c) {
    c.eax = 0x831D88u;  // 002FCA80 mov eax, 0x831D88
    return Jump(c, 0x002BFFD0);  // 002FCA85 jmp 0x002BFFD0
}

// Player_IsField60Set (002FCA90): an entity handle: 1 when its client (+0x23c) has +0x60 set, else 0
void Player_IsField60Set(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCA90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCA94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCA96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCAC5;  // 002FCAA0 jnl 0x002FCAC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCAA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCAA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCAC5;  // 002FCAAE jnz 0x002FCAC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCAB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCAC5;  // 002FCAB9 jz 0x002FCAC5
    c.eax = R32(c.eax + 0x23Cu);  // 002FCABB mov eax, [eax+0x23C]
    if (c.eax != 0) goto loc_002FCAC8;  // 002FCAC3 jnz 0x002FCAC8
loc_002FCAC5:
    c.eax = 0u;  // 002FCAC5 xor eax, eax
    return Ret(c);  // 002FCAC7 ret
loc_002FCAC8:
    c.eax = R32(c.eax + 0x60u);  // 002FCAC8 mov eax, [eax+0x60]
    c.ecx = 0u;  // 002FCACB xor ecx, ecx
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 002FCACF setnz cl
    c.eax = c.ecx;  // 002FCAD2 mov eax, ecx
    return Ret(c);  // 002FCAD4 ret
}

// Player_Call24EBF0 (002FCAE0): an entity handle and a value: for a player entity (client +0x23c), 0x24ebf0 with the value (jumped to)
void Player_Call24EBF0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCAE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCAE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCAE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCB1E;  // 002FCAF0 jnl 0x002FCB1E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCAF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCAF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCB1E;  // 002FCAFE jnz 0x002FCB1E
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002FCB00 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_002FCB1E;  // 002FCB09 jz 0x002FCB1E
    c.eax = R32(c.edx + 0x23Cu);  // 002FCB0B mov eax, [edx+0x23C]
    if (c.eax == 0) goto loc_002FCB1E;  // 002FCB13 jz 0x002FCB1E
    c.eax = R32(c.esp + 0x8u);  // 002FCB15 mov eax, [esp+0x08]
    return Jump(c, 0x0024EBF0);  // 002FCB19 jmp 0x0024EBF0
loc_002FCB1E:
    return Ret(c);  // 002FCB1E ret
}

// Player_Teleport (002FCB20): an entity handle, an origin and angles: TeleportPlayer for a player entity (jumped to)
void Player_Teleport(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCB20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCB24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCB26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCB5E;  // 002FCB30 jnl 0x002FCB5E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCB32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCB39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCB5E;  // 002FCB3E jnz 0x002FCB5E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCB40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCB5E;  // 002FCB49 jz 0x002FCB5E
    c.ecx = R32(c.eax + 0x23Cu);  // 002FCB4B mov ecx, [eax+0x23C]
    if (c.ecx == 0) goto loc_002FCB5E;  // 002FCB53 jz 0x002FCB5E
    c.ecx = R32(c.esp + 0x8u);  // 002FCB55 mov ecx, [esp+0x08]
    return Jump(c, 0x0024EEC0);  // 002FCB59 jmp 0x0024EEC0
loc_002FCB5E:
    return Ret(c);  // 002FCB5E ret
}

// Player_GiveMaxAmmo (002FCB60): an entity handle and a weapon name: for a player who has the weapon, ammo added (Add_Ammo) up to the ammo type's maximum (0x929818)
void Player_GiveMaxAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCB60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCB64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCB66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCC14;  // 002FCB70 jnl 0x002FCC14
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCB76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCB7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCC14;  // 002FCB82 jnz 0x002FCC14
    Push(c, c.ebx);  // 002FCB88 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002FCB89 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002FCC13;  // 002FCB92 jz 0x002FCC13
    Push(c, c.edi);  // 002FCB94 push edi
    c.edi = R32(c.ebx + 0x23Cu);  // 002FCB95 mov edi, [ebx+0x23C]
    if (c.edi == 0) goto loc_002FCC12;  // 002FCB9D jz 0x002FCC12
    c.eax = R32(c.esp + 0x10u);  // 002FCB9F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FCBA3 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCBA7 push esi
    if (ua == 0) goto loc_002FCBC4;  // 002FCBA8 jz 0x002FCBC4
    c.edx = c.eax + 0x6u;  // 002FCBAA lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCBC4;  // 002FCBAF jz 0x002FCBC4
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCBC4;  // 002FCBB4 jz 0x002FCBC4
    CallAt(c, 0x00292FE0, 0x002FCBBB);  // 002FCBB6 call 0x00292FE0
    c.esi = c.eax;  // 002FCBBB mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCBC2);  // 002FCBBD call 0x002ACB00
    goto loc_002FCBC6;  // 002FCBC2 jmp 0x002FCBC6
loc_002FCBC4:
    SetLow8(c.eax, 0u);  // 002FCBC4 xor al, al
loc_002FCBC6:
    c.edx = (c.eax & 0xFF);  // 002FCBC6 movzx edx, al
    c.ecx = c.edx;  // 002FCBC9 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002FCBCB and ecx, 0x1F
    c.eax = 0x1u;  // 002FCBCE mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002FCBD3 shl eax, cl
    c.ecx = c.edx;  // 002FCBD5 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCBD7 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) goto loc_002FCC11;  // 002FCBE1 jz 0x002FCC11
    c.eax = R32(0x95F4D8u);  // 002FCBE3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002FCBE8 mov eax, [eax+edx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCBEB mov ecx, [eax+0x598]
    c.eax = R32(c.ecx * 4 + 0x929818u);  // 002FCBF1 mov eax, [ecx*4+0x929818]
    c.eax = c.eax - R32(c.edi + c.ecx * 4 + 0x110u);  // 002FCBF8 sub eax, [edi+ecx*4+0x110]
    if (int32_t(c.eax) <= 0) goto loc_002FCC11;  // 002FCC01 jle 0x002FCC11
    Push(c, 0x0u);  // 002FCC03 push 0x00
    Push(c, c.eax);  // 002FCC05 push eax
    Push(c, c.edx);  // 002FCC06 push edx
    c.eax = c.ebx;  // 002FCC07 mov eax, ebx
    CallAt(c, 0x0024E7A0, 0x002FCC0E);  // 002FCC09 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCC0E add esp, 0x0C
loc_002FCC11:
    c.esi = Pop(c);  // 002FCC11 pop esi
loc_002FCC12:
    c.edi = Pop(c);  // 002FCC12 pop edi
loc_002FCC13:
    c.ebx = Pop(c);  // 002FCC13 pop ebx
loc_002FCC14:
    return Ret(c);  // 002FCC14 ret
}

// Player_GiveClipAmmo (002FCC20): an entity handle and a weapon name: for a player who has the weapon, ammo added (Add_Ammo) up to the weapon's clip size (+0x590)
void Player_GiveClipAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCC20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCC24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCC26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCCD3;  // 002FCC30 jnl 0x002FCCD3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCC36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCC3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCCD3;  // 002FCC42 jnz 0x002FCCD3
    Push(c, c.ebx);  // 002FCC48 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002FCC49 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002FCCD2;  // 002FCC52 jz 0x002FCCD2
    Push(c, c.edi);  // 002FCC54 push edi
    c.edi = R32(c.ebx + 0x23Cu);  // 002FCC55 mov edi, [ebx+0x23C]
    if (c.edi == 0) goto loc_002FCCD1;  // 002FCC5D jz 0x002FCCD1
    c.eax = R32(c.esp + 0x10u);  // 002FCC5F mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FCC63 mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002FCC67 push esi
    if (ua == 0) goto loc_002FCC84;  // 002FCC68 jz 0x002FCC84
    c.edx = c.eax + 0x6u;  // 002FCC6A lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FCC84;  // 002FCC6F jz 0x002FCC84
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FCC84;  // 002FCC74 jz 0x002FCC84
    CallAt(c, 0x00292FE0, 0x002FCC7B);  // 002FCC76 call 0x00292FE0
    c.esi = c.eax;  // 002FCC7B mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FCC82);  // 002FCC7D call 0x002ACB00
    goto loc_002FCC86;  // 002FCC82 jmp 0x002FCC86
loc_002FCC84:
    SetLow8(c.eax, 0u);  // 002FCC84 xor al, al
loc_002FCC86:
    c.edx = (c.eax & 0xFF);  // 002FCC86 movzx edx, al
    c.ecx = c.edx;  // 002FCC89 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002FCC8B and ecx, 0x1F
    c.eax = 0x1u;  // 002FCC8E mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 002FCC93 shl eax, cl
    c.ecx = c.edx;  // 002FCC95 mov ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002FCC97 sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.eax) == 0) goto loc_002FCCD0;  // 002FCCA1 jz 0x002FCCD0
    c.eax = R32(0x95F4D8u);  // 002FCCA3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edx * 4);  // 002FCCA8 mov eax, [eax+edx*4]
    c.ecx = R32(c.eax + 0x598u);  // 002FCCAB mov ecx, [eax+0x598]
    c.eax = R32(c.eax + 0x590u);  // 002FCCB1 mov eax, [eax+0x590]
    c.eax = c.eax - R32(c.edi + c.ecx * 4 + 0x110u);  // 002FCCB7 sub eax, [edi+ecx*4+0x110]
    if (int32_t(c.eax) <= 0) goto loc_002FCCD0;  // 002FCCC0 jle 0x002FCCD0
    Push(c, 0x0u);  // 002FCCC2 push 0x00
    Push(c, c.eax);  // 002FCCC4 push eax
    Push(c, c.edx);  // 002FCCC5 push edx
    c.eax = c.ebx;  // 002FCCC6 mov eax, ebx
    CallAt(c, 0x0024E7A0, 0x002FCCCD);  // 002FCCC8 call 0x0024E7A0
    c.esp = c.esp + 0xCu;  // 002FCCCD add esp, 0x0C
loc_002FCCD0:
    c.esi = Pop(c);  // 002FCCD0 pop esi
loc_002FCCD1:
    c.edi = Pop(c);  // 002FCCD1 pop edi
loc_002FCCD2:
    c.ebx = Pop(c);  // 002FCCD2 pop ebx
loc_002FCCD3:
    return Ret(c);  // 002FCCD3 ret
}

// Actor_GetTeamString (002FCE80): an entity handle and an out string: the team name (Ent_GetTeamString) of the actor's (+0x240) team handle +0x2b0
void Actor_GetTeamString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCE80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCE84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCE86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCEC6;  // 002FCE90 jnl 0x002FCEC6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCE92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCE99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCEC6;  // 002FCE9E jnz 0x002FCEC6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCEA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCEC6;  // 002FCEA9 jz 0x002FCEC6
    c.eax = R32(c.eax + 0x240u);  // 002FCEAB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002FCEC6;  // 002FCEB3 jz 0x002FCEC6
    c.eax = R32(c.eax + 0x2B0u);  // 002FCEB5 mov eax, [eax+0x2B0]
    c.ecx = R32(c.esp + 0x8u);  // 002FCEBB mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FCEBF push eax
    CallAt(c, 0x002FB2B0, 0x002FCEC5);  // 002FCEC0 call 0x002FB2B0
    c.ecx = Pop(c);  // 002FCEC5 pop ecx
loc_002FCEC6:
    return Ret(c);  // 002FCEC6 ret
}

// Actor_GetTeamString2 (002FCED0): the same with the actor's +0x39c
void Actor_GetTeamString2(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCED6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCF16;  // 002FCEE0 jnl 0x002FCF16
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCEE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCEE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCF16;  // 002FCEEE jnz 0x002FCF16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCEF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCF16;  // 002FCEF9 jz 0x002FCF16
    c.eax = R32(c.eax + 0x240u);  // 002FCEFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002FCF16;  // 002FCF03 jz 0x002FCF16
    c.eax = R32(c.eax + 0x39Cu);  // 002FCF05 mov eax, [eax+0x39C]
    c.ecx = R32(c.esp + 0x8u);  // 002FCF0B mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FCF0F push eax
    CallAt(c, 0x002FB2B0, 0x002FCF15);  // 002FCF10 call 0x002FB2B0
    c.ecx = Pop(c);  // 002FCF15 pop ecx
loc_002FCF16:
    return Ret(c);  // 002FCF16 ret
}

// Actor_StartReacquire (002FCF20): an entity handle: for an actor (+0x240) whose state checks pass, Actor_Exposed_StartReacquire
void Actor_StartReacquire(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCF20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCF24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCF26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCF70;  // 002FCF30 jnl 0x002FCF70
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCF32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCF39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCF70;  // 002FCF3E jnz 0x002FCF70
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCF40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCF70;  // 002FCF49 jz 0x002FCF70
    Push(c, c.esi);  // 002FCF4B push esi
    c.esi = R32(c.eax + 0x240u);  // 002FCF4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FCF6F;  // 002FCF54 jz 0x002FCF6F
    if (R32(c.esi + 0x8u) != 0x2u) goto loc_002FCF6F;  // 002FCF5A jnz 0x002FCF6F
    if (R32(c.esi + 0x28u) != 0xC8u) goto loc_002FCF6F;  // 002FCF63 jnz 0x002FCF6F
    c.eax = 0x1u;  // 002FCF65 mov eax, 0x01
    CallAt(c, 0x00201380, 0x002FCF6F);  // 002FCF6A call 0x00201380
loc_002FCF6F:
    c.esi = Pop(c);  // 002FCF6F pop esi
loc_002FCF70:
    return Ret(c);  // 002FCF70 ret
}

// Scr_ShakeRumble (002FD1E0): a shake and rumble description (0x146a0) of an earthquake and a rumble set from the arguments (a channel left off when its strength is not above 0), started (ShakeRumble_Start) when there is a shake system ([0x95f5c4]); its two script strings released
void Scr_ShakeRumble(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x40u;  // 002FD1E0 sub esp, 0x40
    Push(c, c.esi);  // 002FD1E3 push esi
    Push(c, c.edi);  // 002FD1E4 push edi
    c.esi = c.esp + 0x8u;  // 002FD1E5 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002FD1EE);  // 002FD1E9 call 0x000146A0
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 002FD1EE movss xmm1, dword ptr [esp+0x64]
    c.xmm[0] = X86Xmm{};  // 002FD1F4 xorps xmm0, xmm0
    LoadSS(c, 2, R32(0x83EB20u));  // 002FD1F7 movss xmm2, dword ptr [0x0083EB20]
    c.ecx = 0u;  // 002FD1FF xor ecx, ecx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002FD204 jbe 0x002FD220
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FD206 movss [esp+0x18], xmm1
        LoadSS(c, 1, R32(c.esp + 0x60u));  // 002FD20C movss xmm1, dword ptr [esp+0x60]
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002FD212 movss [esp+0x10], xmm2
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002FD218 movss [esp+0x0C], xmm1
        goto loc_002FD224;  // 002FD21E jmp 0x002FD224
    }
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 002FD220 mov byte ptr [esp+0x08], cl
loc_002FD224:
    LoadSS(c, 1, R32(0x83EB94u));  // 002FD224 movss xmm1, dword ptr [0x0083EB94]
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 002FD22C movss xmm3, dword ptr [esp+0x54]
    if (c.xmm[1].f[0] > c.xmm[3].f[0]) {  // 002FD235 jbe 0x002FD23D
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 002FD237 mov byte ptr [esp+0x28], cl
        goto loc_002FD283;  // 002FD23B jmp 0x002FD283
    }
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 002FD23D movss xmm1, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_002FD253;  // 002FD246 jnbe 0x002FD253
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[2];  // 002FD24B movaps xmm0, xmm2
    if (fa > fb) goto loc_002FD253;  // 002FD24E jnbe 0x002FD253
    c.xmm[0] = c.xmm[1];  // 002FD250 movaps xmm0, xmm1
loc_002FD253:
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002FD253 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 002FD259 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002FD25F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002FD265 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002FD26B movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002FD271 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002FD277 movss [esp+0x38], xmm3
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002FD27D movss [esp+0x3C], xmm0
loc_002FD283:
    c.eax = R32(0x95F5C4u);  // 002FD283 mov eax, [0x0095F5C4]
    if (c.eax != c.ecx) {  // 002FD28A jz 0x002FD2A0
        Push(c, 0x3F800000u);  // 002FD28C push 0x3F800000
        c.ecx = c.esp + 0x68u;  // 002FD291 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 002FD295 push ecx
        Push(c, c.eax);  // 002FD296 push eax
        c.ecx = c.esp + 0x14u;  // 002FD297 lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002FD2A0);  // 002FD29B call 0x0029B1F0
    }
    c.esi = c.esp + 0x60u;  // 002FD2A0 lea esi, [esp+0x60]
    c.edi = 0x2u;  // 002FD2A4 mov edi, 0x02
    c.esp = c.esp;  // 002FD2A9 lea esp, [esp]
loc_002FD2B0:
    c.esi = c.esi - 0x20u;  // 002FD2B0 sub esi, 0x20
    c.ecx = c.esi;  // 002FD2B3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FD2BA);  // 002FD2B5 call 0x0011D640
    c.edi = c.edi - 1u;  // 002FD2BA dec edi
    if (c.edi != 0) goto loc_002FD2B0;  // 002FD2BB jnz 0x002FD2B0
    c.edi = Pop(c);  // 002FD2BD pop edi
    c.esi = Pop(c);  // 002FD2BE pop esi
    c.esp = c.esp + 0x40u;  // 002FD2BF add esp, 0x40
    return Ret(c);  // 002FD2C2 ret
}

// Scr_ShakeRumbleNamed (002FD2D0): the same with named shake and rumble channels (script strings assigned)
void Scr_ShakeRumbleNamed(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 002FD2D0 sub esp, 0x40
    Push(c, c.esi);  // 002FD2D3 push esi
    Push(c, c.edi);  // 002FD2D4 push edi
    c.esi = c.esp + 0x8u;  // 002FD2D5 lea esi, [esp+0x08]
    CallAt(c, 0x000146A0, 0x002FD2DE);  // 002FD2D9 call 0x000146A0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD2DE movss xmm0, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002FD2EB jbe 0x002FD317
        c.eax = R32(c.esp + 0x54u);  // 002FD2ED mov eax, [esp+0x54]
        Push(c, c.eax);  // 002FD2F1 push eax
        c.ecx = c.esp + 0x24u;  // 002FD2F2 lea ecx, [esp+0x24]
        CallAt(c, 0x0011D600, 0x002FD2FB);  // 002FD2F6 call 0x0011D600
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002FD2FB movss xmm0, dword ptr [esp+0x58]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002FD301 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD307 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FD30F movss [esp+0x10], xmm0
        goto loc_002FD31C;  // 002FD315 jmp 0x002FD31C
    }
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 002FD317 mov byte ptr [esp+0x08], 0x00
loc_002FD31C:
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD31C movss xmm0, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002FD329 jbe 0x002FD355
        c.ecx = R32(c.esp + 0x4Cu);  // 002FD32B mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 002FD32F push ecx
        c.ecx = c.esp + 0x44u;  // 002FD330 lea ecx, [esp+0x44]
        CallAt(c, 0x0011D600, 0x002FD339);  // 002FD334 call 0x0011D600
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 002FD339 movss xmm0, dword ptr [esp+0x50]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002FD33F movss [esp+0x38], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 002FD345 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002FD34D movss [esp+0x30], xmm0
        goto loc_002FD35A;  // 002FD353 jmp 0x002FD35A
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 002FD355 mov byte ptr [esp+0x28], 0x00
loc_002FD35A:
    c.eax = R32(0x95F5C4u);  // 002FD35A mov eax, [0x0095F5C4]
    if (c.eax != 0) {  // 002FD361 jz 0x002FD377
        Push(c, 0x3F800000u);  // 002FD363 push 0x3F800000
        c.edx = c.esp + 0x54u;  // 002FD368 lea edx, [esp+0x54]
        Push(c, c.edx);  // 002FD36C push edx
        Push(c, c.eax);  // 002FD36D push eax
        c.ecx = c.esp + 0x14u;  // 002FD36E lea ecx, [esp+0x14]
        CallAt(c, 0x0029B1F0, 0x002FD377);  // 002FD372 call 0x0029B1F0
    }
    c.esi = c.esp + 0x60u;  // 002FD377 lea esi, [esp+0x60]
    c.edi = 0x2u;  // 002FD37B mov edi, 0x02
loc_002FD380:
    c.esi = c.esi - 0x20u;  // 002FD380 sub esi, 0x20
    c.ecx = c.esi;  // 002FD383 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FD38A);  // 002FD385 call 0x0011D640
    c.edi = c.edi - 1u;  // 002FD38A dec edi
    if (c.edi != 0) goto loc_002FD380;  // 002FD38B jnz 0x002FD380
    c.edi = Pop(c);  // 002FD38D pop edi
    c.esi = Pop(c);  // 002FD38E pop esi
    c.esp = c.esp + 0x40u;  // 002FD38F add esp, 0x40
    return Ret(c);  // 002FD392 ret
}

// Hud_SetComponentColor (002FD3A0): a HUD component's colour (HudManager_SetComponentColor of the HUD [0x95f8f0] +0x1c)
void Hud_SetComponentColor(X86Context& c) {
    c.eax = R32(0x95F8F0u);  // 002FD3A0 mov eax, [0x0095F8F0]
    c.edx = R32(c.esp + 0x4u);  // 002FD3A5 mov edx, [esp+0x04]
    Push(c, c.esi);  // 002FD3A9 push esi
    c.esi = R32(c.eax + 0x1Cu);  // 002FD3AA mov esi, [eax+0x1C]
    Push(c, c.edi);  // 002FD3AD push edi
    c.edi = R32(c.esp + 0x10u);  // 002FD3AE mov edi, [esp+0x10]
    CallAt(c, 0x00317AC0, 0x002FD3B7);  // 002FD3B2 call 0x00317AC0
    c.edi = Pop(c);  // 002FD3B7 pop edi
    c.esi = Pop(c);  // 002FD3B8 pop esi
    return Ret(c);  // 002FD3B9 ret
}

// Ent_SetRefFlagEF (002FD4D0): an entity handle and a flag: the entity's render record (CG_GetEntityRefEntity) +0xef set to whether the flag is not 0
void Ent_SetRefFlagEF(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD4D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD4D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD4D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FD515;  // 002FD4E0 jnl 0x002FD515
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD4E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FD4E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD515;  // 002FD4EE jnz 0x002FD515
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD4F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD515;  // 002FD4F9 jz 0x002FD515
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002FD4FB mov cl, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 002FD4FF push ebx
    Push(c, c.esi);  // 002FD500 push esi
    ua = (c.ecx & 0xFF);
    c.esi = c.eax;  // 002FD503 mov esi, eax
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 002FD505 setnz bl
    CallAt(c, 0x002BE200, 0x002FD50D);  // 002FD508 call 0x002BE200
    c.esi = Pop(c);  // 002FD50D pop esi
    W8(c.eax + 0xEFu, uint8_t((c.ebx & 0xFF)));  // 002FD50E mov byte ptr [eax+0xEF], bl
    c.ebx = Pop(c);  // 002FD514 pop ebx
loc_002FD515:
    return Ret(c);  // 002FD515 ret
}

// Scr_LoadAnimTreeFromCvars (002FD570): the cvars "script_animtree" and "script_name" as script strings; when both are set, the game interface's +0x86c called with them; eax its result or 0
void Scr_LoadAnimTreeFromCvars(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 002FD570 sub esp, 0x08
    Push(c, 0x8322B4u);  // 002FD573 push 0x8322B4
    CallAt(c, 0x00299710, 0x002FD57D);  // 002FD578 call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FD57D add esp, 0x04
    if (c.eax == 0) {  // 002FD582 jnz 0x002FD58B
        c.eax = 0x82DFEBu;  // 002FD584 mov eax, 0x82DFEB
        goto loc_002FD58E;  // 002FD589 jmp 0x002FD58E
    }
    c.eax = R32(c.eax + 0x4u);  // 002FD58B mov eax, [eax+0x04]
loc_002FD58E:
    Push(c, c.eax);  // 002FD58E push eax
    c.ecx = c.esp + 0x8u;  // 002FD58F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FD598);  // 002FD593 call 0x0011EB50
    Push(c, 0x8322A8u);  // 002FD598 push 0x8322A8
    CallAt(c, 0x00299710, 0x002FD5A2);  // 002FD59D call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FD5A2 add esp, 0x04
    if (c.eax == 0) {  // 002FD5A7 jnz 0x002FD5B0
        c.eax = 0x82DFEBu;  // 002FD5A9 mov eax, 0x82DFEB
        goto loc_002FD5B3;  // 002FD5AE jmp 0x002FD5B3
    }
    c.eax = R32(c.eax + 0x4u);  // 002FD5B0 mov eax, [eax+0x04]
loc_002FD5B3:
    Push(c, c.eax);  // 002FD5B3 push eax
    c.ecx = c.esp + 0x4u;  // 002FD5B4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x002FD5BD);  // 002FD5B8 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 002FD5BD mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5C3 jz 0x002FD60E
    c.ecx = c.eax + 0x6u;  // 002FD5C5 lea ecx, [eax+0x06]
    if (c.ecx == 0) goto loc_002FD60E;  // 002FD5CA jz 0x002FD60E
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002FD60E;  // 002FD5CF jz 0x002FD60E
    c.eax = R32(c.esp);  // 002FD5D1 mov eax, [esp]
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5D6 jz 0x002FD60E
    c.eax = c.eax + 0x6u;  // 002FD5D8 add eax, 0x06
    if (c.eax == 0) goto loc_002FD60E;  // 002FD5DB jz 0x002FD60E
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002FD60E;  // 002FD5E0 jz 0x002FD60E
    Push(c, c.esi);  // 002FD5E2 push esi
    Push(c, c.eax);  // 002FD5E3 push eax
    c.eax = R32(0x95F49Cu);  // 002FD5E4 mov eax, [0x0095F49C]
    Push(c, c.ecx);  // 002FD5E9 push ecx
    CallAt(c, R32(c.eax + 0x86Cu), 0x002FD5F0);  // 002FD5EA call [eax+0x86C]
    c.esp = c.esp + 0x8u;  // 002FD5F0 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 002FD5F3 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 002FD5F7 mov esi, eax
    CallAt(c, 0x0011D640, 0x002FD5FE);  // 002FD5F9 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 002FD5FE lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x002FD607);  // 002FD602 call 0x0011D640
    c.eax = c.esi;  // 002FD607 mov eax, esi
    c.esi = Pop(c);  // 002FD609 pop esi
    c.esp = c.esp + 0x8u;  // 002FD60A add esp, 0x08
    return Ret(c);  // 002FD60D ret
loc_002FD60E:
    c.ecx = c.esp;  // 002FD60E lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x002FD616);  // 002FD611 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 002FD616 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FD61F);  // 002FD61A call 0x0011D640
    c.eax = 0u;  // 002FD61F xor eax, eax
    c.esp = c.esp + 0x8u;  // 002FD621 add esp, 0x08
    return Ret(c);  // 002FD624 ret
}

// FX_IsActive (002FD630): whether an effect (FX_IsEffectActive in the list [0x95f5b4]) is still playing
void FX_IsActive(X86Context& c) {
    Push(c, c.esi);  // 002FD630 push esi
    c.esi = R32(0x95F5B4u);  // 002FD631 mov esi, [0x0095F5B4]
    Push(c, c.edi);  // 002FD637 push edi
    c.edi = R32(c.esp + 0xCu);  // 002FD638 mov edi, [esp+0x0C]
    CallAt(c, 0x00299150, 0x002FD641);  // 002FD63C call 0x00299150
    c.edi = Pop(c);  // 002FD641 pop edi
    c.esi = Pop(c);  // 002FD642 pop esi
    return Ret(c);  // 002FD643 ret
}

// Ent_SetField428FromString (002FD680): esi an entity, edi a script string pair: +0x428 the game interface's +0x804 of the strings (0 without the interface or name) and the string hashes updated (0x2fb310)
void Ent_SetField428FromString(X86Context& c) {
    Push(c, c.esi);  // 002FD680 push esi
    c.esi = c.eax;  // 002FD681 mov esi, eax
    c.eax = R32(0x95F49Cu);  // 002FD683 mov eax, [0x0095F49C]
    if (c.eax == 0) goto loc_002FD6C9;  // 002FD68A jz 0x002FD6C9
    c.edx = R32(c.eax + 0x804u);  // 002FD68C mov edx, [eax+0x804]
    if (c.edx == 0) goto loc_002FD6C9;  // 002FD694 jz 0x002FD6C9
    c.ecx = R32(c.edi);  // 002FD696 mov ecx, [edi]
    if (c.ecx != 0) {  // 002FD69A jz 0x002FD6B3
        c.eax = R32(c.edi + 0x4u);  // 002FD69C mov eax, [edi+0x04]
        Push(c, c.ecx);  // 002FD69F push ecx
        Push(c, c.eax);  // 002FD6A0 push eax
        CallAt(c, c.edx, 0x002FD6A3);  // 002FD6A1 call edx
        c.esp = c.esp + 0x8u;  // 002FD6A3 add esp, 0x08
        W32(c.esi + 0x428u, c.eax);  // 002FD6A6 mov [esi+0x428], eax
        CallAt(c, 0x002FB310, 0x002FD6B1);  // 002FD6AC call 0x002FB310
        c.esi = Pop(c);  // 002FD6B1 pop esi
        return Ret(c);  // 002FD6B2 ret
    }
    c.eax = 0u;  // 002FD6B3 xor eax, eax
    Push(c, c.ecx);  // 002FD6B5 push ecx
    Push(c, c.eax);  // 002FD6B6 push eax
    CallAt(c, c.edx, 0x002FD6B9);  // 002FD6B7 call edx
    c.esp = c.esp + 0x8u;  // 002FD6B9 add esp, 0x08
    W32(c.esi + 0x428u, c.eax);  // 002FD6BC mov [esi+0x428], eax
    CallAt(c, 0x002FB310, 0x002FD6C7);  // 002FD6C2 call 0x002FB310
    c.esi = Pop(c);  // 002FD6C7 pop esi
    return Ret(c);  // 002FD6C8 ret
loc_002FD6C9:
    W32(c.esi + 0x428u, 0x0u);  // 002FD6C9 mov dword ptr [esi+0x428], 0x00
    CallAt(c, 0x002FB310, 0x002FD6D8);  // 002FD6D3 call 0x002FB310
    c.esi = Pop(c);  // 002FD6D8 pop esi
    return Ret(c);  // 002FD6D9 ret
}

// HudElem_SetTimer7 (002FD770): a hud element reference and seconds: HudElem_SetTimerKind with kind 7
void HudElem_SetTimer7(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD770 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD774 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD778 push eax
    c.eax = R32(c.ecx);  // 002FD779 mov eax, [ecx]
    Push(c, 0x7u);  // 002FD77B push 0x07
    CallAt(c, 0x002FB500, 0x002FD782);  // 002FD77D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD782 add esp, 0x08
    return Ret(c);  // 002FD785 ret
}

// HudElem_SetTimer6 (002FD790): a hud element reference and seconds: HudElem_SetTimerKind with kind 6
void HudElem_SetTimer6(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD790 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD794 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD798 push eax
    c.eax = R32(c.ecx);  // 002FD799 mov eax, [ecx]
    Push(c, 0x6u);  // 002FD79B push 0x06
    CallAt(c, 0x002FB500, 0x002FD7A2);  // 002FD79D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD7A2 add esp, 0x08
    return Ret(c);  // 002FD7A5 ret
}

// HudElem_SetTimer5 (002FD7B0): a hud element reference and seconds: the element made kind 5 with its end time the level time (0x98540c) plus the seconds in milliseconds rounded (0x1ef3fd, _ftol2), its other timer fields cleared
void HudElem_SetTimer5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FD7B0 mov eax, [esp+0x04]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FD7B4 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 002FD7B8 fmul [0x0083EB9C]
    Push(c, c.esi);  // 002FD7BE push esi
    c.esi = R32(c.eax);  // 002FD7BF mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002FD7C1 imul esi, esi, 0x7C
    c.esp = c.esp - 0x8u;  // 002FD7C4 sub esp, 0x08
    c.esi = c.esi + 0x94CC88u;  // 002FD7C7 add esi, 0x94CC88
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FD7CD fstp [esp]
    CallAt(c, 0x001EF3FD, 0x002FD7D5);  // 002FD7D0 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 002FD7D5 add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x002FD7DD);  // 002FD7D8 call 0x001F0BF4
    c.xmm[0] = X86Xmm{};  // 002FD7DD xorps xmm0, xmm0
    c.ecx = 0u;  // 002FD7E0 xor ecx, ecx
    W32(c.esi + 0x30u, c.ecx);  // 002FD7E2 mov [esi+0x30], ecx
    W32(c.esi + 0x34u, c.ecx);  // 002FD7E5 mov [esi+0x34], ecx
    W32(c.esi + 0x38u, c.ecx);  // 002FD7E8 mov [esi+0x38], ecx
    W32(c.esi + 0x3Cu, c.ecx);  // 002FD7EB mov [esi+0x3C], ecx
    W32(c.esi + 0x40u, c.ecx);  // 002FD7EE mov [esi+0x40], ecx
    W32(c.esi + 0x44u, c.ecx);  // 002FD7F1 mov [esi+0x44], ecx
    W32(c.esi + 0x48u, c.ecx);  // 002FD7F4 mov [esi+0x48], ecx
    W32(c.esi + 0x60u, c.ecx);  // 002FD7F7 mov [esi+0x60], ecx
    W32(c.esi + 0x68u, c.ecx);  // 002FD7FA mov [esi+0x68], ecx
    c.ecx = R32(0x98540Cu);  // 002FD7FD mov ecx, [0x0098540C]
    c.ecx = c.ecx + c.eax;  // 002FD803 add ecx, eax
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 002FD805 movss [esi+0x64], xmm0
    W32(c.esi, 0x5u);  // 002FD80A mov dword ptr [esi], 0x05
    W32(c.esi + 0x5Cu, c.ecx);  // 002FD810 mov [esi+0x5C], ecx
    c.esi = Pop(c);  // 002FD813 pop esi
    return Ret(c);  // 002FD814 ret
}

// HudElem_SetTimer4 (002FD820): a hud element reference and seconds: HudElem_SetTimerKind with kind 4
void HudElem_SetTimer4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FD820 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002FD824 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002FD828 push eax
    c.eax = R32(c.ecx);  // 002FD829 mov eax, [ecx]
    Push(c, 0x4u);  // 002FD82B push 0x04
    CallAt(c, 0x002FB500, 0x002FD832);  // 002FD82D call 0x002FB500
    c.esp = c.esp + 0x8u;  // 002FD832 add esp, 0x08
    return Ret(c);  // 002FD835 ret
}

// Thunk_24D940 (002FD890): a jump to 0x24d940
void Thunk_24D940(X86Context& c) {
    return Jump(c, 0x0024D940);  // 002FD890 jmp 0x0024D940
}

// Config_SetFloat9 (002FD8A0): configstring 9 set to the float argument ("%g")
void Config_SetFloat9(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 002FD8A0 fld [esp+0x04]
    c.esp = c.esp - 0x8u;  // 002FD8A4 sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FD8A7 fstp [esp]
    Push(c, 0x8324D4u);  // 002FD8AA push 0x8324D4
    CallAt(c, 0x002A93D0, 0x002FD8B4);  // 002FD8AF call 0x002A93D0
    Push(c, c.eax);  // 002FD8B4 push eax
    Push(c, 0x9u);  // 002FD8B5 push 0x09
    CallAt(c, 0x002BFD80, 0x002FD8BC);  // 002FD8B7 call 0x002BFD80
    c.esp = c.esp + 0x14u;  // 002FD8BC add esp, 0x14
    return Ret(c);  // 002FD8BF ret
}

// Key_GetBindingNames (002FD8C0): a command name: the game module's key binding names (VM_Call 0x0c), or KEY_UNBOUND, as two script strings pushed on the out array (0x15be0); eax the binding count
void Key_GetBindingNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002FD8C0 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 002FD8C3 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 002FD8C7 mov eax, [eax]
    Push(c, c.esi);  // 002FD8C9 push esi
    c.esi = 0u;  // 002FD8CA xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 002FD8CE push edi
    W32(c.esp + 0x8u, c.esi);  // 002FD8CF mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 002FD8D3 mov [esp+0x0C], esi
    if (ua != ub) {  // 002FD8D7 jz 0x002FD8DE
        c.eax = c.eax + 0x6u;  // 002FD8D9 add eax, 0x06
        goto loc_002FD8E0;  // 002FD8DC jmp 0x002FD8E0
    }
    c.eax = 0u;  // 002FD8DE xor eax, eax
loc_002FD8E0:
    c.edx = R32(0x93F7F8u);  // 002FD8E0 mov edx, [0x0093F7F8]
    if (c.edx != c.esi) {  // 002FD8E8 jz 0x002FD903
        c.ecx = c.esp + 0xCu;  // 002FD8EA lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FD8EE push ecx
        c.ecx = c.esp + 0xCu;  // 002FD8EF lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FD8F3 push ecx
        Push(c, c.eax);  // 002FD8F4 push eax
        Push(c, 0xCu);  // 002FD8F5 push 0x0C
        CallAt(c, 0x002A84E0, 0x002FD8FC);  // 002FD8F7 call 0x002A84E0
        c.esp = c.esp + 0x10u;  // 002FD8FC add esp, 0x10
        c.esi = c.eax;  // 002FD8FF mov esi, eax
        goto loc_002FD913;  // 002FD901 jmp 0x002FD913
    }
    W32(c.esp + 0x8u, 0x8344D0u);  // 002FD903 mov dword ptr [esp+0x08], 0x8344D0
    W32(c.esp + 0xCu, 0x82DFEBu);  // 002FD90B mov dword ptr [esp+0x0C], 0x82DFEB
loc_002FD913:
    c.edx = R32(c.esp + 0x8u);  // 002FD913 mov edx, [esp+0x08]
    Push(c, c.edx);  // 002FD917 push edx
    c.ecx = c.esp + 0x1Cu;  // 002FD918 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x002FD921);  // 002FD91C call 0x0011EB50
    c.edi = R32(c.esp + 0x14u);  // 002FD921 mov edi, [esp+0x14]
    c.eax = c.esp + 0x18u;  // 002FD925 lea eax, [esp+0x18]
    Push(c, c.eax);  // 002FD929 push eax
    c.ecx = c.edi;  // 002FD92A mov ecx, edi
    CallAt(c, 0x00015BE0, 0x002FD931);  // 002FD92C call 0x00015BE0
    c.ecx = c.esp + 0x18u;  // 002FD931 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x002FD93A);  // 002FD935 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 002FD93A mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002FD93E push ecx
    c.ecx = c.esp + 0x1Cu;  // 002FD93F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x002FD948);  // 002FD943 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 002FD948 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002FD94C push edx
    c.ecx = c.edi;  // 002FD94D mov ecx, edi
    CallAt(c, 0x00015BE0, 0x002FD954);  // 002FD94F call 0x00015BE0
    c.ecx = c.esp + 0x18u;  // 002FD954 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x002FD95D);  // 002FD958 call 0x0011D640
    c.edi = Pop(c);  // 002FD95D pop edi
    c.eax = c.esi;  // 002FD95E mov eax, esi
    c.esi = Pop(c);  // 002FD960 pop esi
    c.esp = c.esp + 0x8u;  // 002FD961 add esp, 0x08
    return Ret(c);  // 002FD964 ret
}

// DynArray_AssignRange (002FD970): ebx an array, eax a count and words after it: the array emptied, given room and the words pushed
void DynArray_AssignRange(X86Context& c) {
    Push(c, c.esi);  // 002FD970 push esi
    Push(c, c.edi);  // 002FD971 push edi
    Push(c, 0x0u);  // 002FD972 push 0x00
    Push(c, 0x0u);  // 002FD974 push 0x00
    c.ecx = c.ebx;  // 002FD976 mov ecx, ebx
    c.edi = c.eax;  // 002FD978 mov edi, eax
    CallAt(c, 0x00015A90, 0x002FD97F);  // 002FD97A call 0x00015A90
    c.eax = R32(c.edi);  // 002FD97F mov eax, [edi]
    Push(c, c.eax);  // 002FD981 push eax
    c.ecx = c.ebx;  // 002FD982 mov ecx, ebx
    CallAt(c, 0x00015A10, 0x002FD989);  // 002FD984 call 0x00015A10
    c.ecx = R32(c.edi);  // 002FD989 mov ecx, [edi]
    c.esi = c.edi + 0x4u;  // 002FD98B lea esi, [edi+0x04]
    c.edi = c.edi + c.ecx * 4 + 0x4u;  // 002FD98E lea edi, [edi+ecx*4+0x04]
    if (c.esi == c.edi) goto loc_002FD9A5;  // 002FD994 jz 0x002FD9A5
loc_002FD996:
    Push(c, c.esi);  // 002FD996 push esi
    c.ecx = c.ebx;  // 002FD997 mov ecx, ebx
    CallAt(c, 0x00015B50, 0x002FD99E);  // 002FD999 call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FD99E add esi, 0x04
    if (c.esi != c.edi) goto loc_002FD996;  // 002FD9A3 jnz 0x002FD996
loc_002FD9A5:
    c.edi = Pop(c);  // 002FD9A5 pop edi
    c.esi = Pop(c);  // 002FD9A6 pop esi
    return Ret(c);  // 002FD9A7 ret
}

// Cvar_GetValueByName (002FDA60): st0 a cvar's float value (+0x1c), 0 when there is no such cvar
void Cvar_GetValueByName(X86Context& c) {
    Push(c, c.ecx);  // 002FDA60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 002FDA61 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002FDA65 push eax
    CallAt(c, 0x00299710, 0x002FDA6B);  // 002FDA66 call 0x00299710
    c.xmm[0] = X86Xmm{};  // 002FDA6B xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 002FDA6E add esp, 0x04
    if (c.eax != 0) {  // 002FDA73 jz 0x002FDA7A
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002FDA75 movss xmm0, dword ptr [eax+0x1C]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 002FDA7A movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 002FDA7F fld [esp]
    c.ecx = Pop(c);  // 002FDA82 pop ecx
    return Ret(c);  // 002FDA83 ret
}

// Scr_SendCommand (002FDED0): a command and its text ("%s \"%s\"") sent to every client
void Scr_SendCommand(X86Context& c) {
    Push(c, c.eax);  // 002FDED0 push eax
    Push(c, c.ecx);  // 002FDED1 push ecx
    Push(c, 0x8325C4u);  // 002FDED2 push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FDEDC);  // 002FDED7 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FDEDC add esp, 0x08
    c.ecx = c.esp;  // 002FDEDF mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FDEE1 mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FDEEC);  // 002FDEE7 call 0x002BFFD0
    c.ecx = Pop(c);  // 002FDEEC pop ecx
    return Ret(c);  // 002FDEED ret
}

// ScrNotifyMap_EraseName (002FDEF0): a name's key (String_HashNoCaseSigned) erased from the int map 0x95fe00; al 1 when it was there
void ScrNotifyMap_EraseName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002FDEF0 sub esp, 0x08
    Push(c, c.esi);  // 002FDEF3 push esi
    Push(c, c.eax);  // 002FDEF4 push eax
    CallAt(c, 0x002F5470, 0x002FDEFA);  // 002FDEF5 call 0x002F5470
    W32(c.esp + 0x8u, c.eax);  // 002FDEFA mov [esp+0x08], eax
    c.esp = c.esp + 0x4u;  // 002FDEFE add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 002FDF01 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 002FDF05 lea eax, [esp+0x08]
    c.esi = 0x95FE00u;  // 002FDF09 mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x002FDF13);  // 002FDF0E call 0x00014E40
    c.eax = R32(c.esp + 0x8u);  // 002FDF13 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(0x95FE08u);
    c.esi = Pop(c);  // 002FDF1D pop esi
    if (ua != ub) {  // 002FDF1E jz 0x002FDF39
        Push(c, c.ebx);  // 002FDF20 push ebx
        Push(c, c.edi);  // 002FDF21 push edi
        Push(c, c.eax);  // 002FDF22 push eax
        c.ebx = c.esp + 0x10u;  // 002FDF23 lea ebx, [esp+0x10]
        c.edi = 0x95FE00u;  // 002FDF27 mov edi, 0x95FE00
        CallAt(c, 0x00014AF0, 0x002FDF31);  // 002FDF2C call 0x00014AF0
        c.edi = Pop(c);  // 002FDF31 pop edi
        SetLow8(c.eax, 0x1u);  // 002FDF32 mov al, 0x01
        c.ebx = Pop(c);  // 002FDF34 pop ebx
        c.esp = c.esp + 0x8u;  // 002FDF35 add esp, 0x08
        return Ret(c);  // 002FDF38 ret
    }
    SetLow8(c.eax, 0u);  // 002FDF39 xor al, al
    c.esp = c.esp + 0x8u;  // 002FDF3B add esp, 0x08
    return Ret(c);  // 002FDF3E ret
}

// Scr_SetLocalizedInt (002FEB50): an integer printed ("%d"), checked for a valid localized string reference (alphanumeric, a message otherwise) and passed as a script string to 0x2fe6f0
void Scr_SetLocalizedInt(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002FEB50 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x404u;  // 002FEB54 sub esp, 0x404
    Push(c, c.eax);  // 002FEB5A push eax
    c.ecx = c.esp + 0x8u;  // 002FEB5B lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 002FEB5F push 0x8325B8
    Push(c, c.ecx);  // 002FEB64 push ecx
    CallAt(c, 0x001EE901, 0x002FEB6A);  // 002FEB65 call 0x001EE901
    c.eax = c.esp + 0x10u;  // 002FEB6A lea eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FEB6E add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002FEB71 lea edx, [eax+0x01]
loc_002FEB74:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002FEB74 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002FEB76 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002FEB74;  // 002FEB79 jnz 0x002FEB74
    c.eax = c.eax - c.edx;  // 002FEB7B sub eax, edx
    Push(c, c.edi);  // 002FEB7D push edi
    c.edi = c.eax;  // 002FEB7E mov edi, eax
    if (int32_t(c.edi) <= int32_t(0x1u)) goto loc_002FEBC1;  // 002FEB83 jle 0x002FEBC1
    Push(c, c.esi);  // 002FEB85 push esi
    c.esi = 0u;  // 002FEB86 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002FEBC0;  // 002FEB8A jle 0x002FEBC0
    c.esp = c.esp;  // 002FEB8C lea esp, [esp]
loc_002FEB90:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esp + c.esi * 1 + 0xCu)))));  // 002FEB90 movsx edx, byte ptr [esp+esi*1+0x0C]
    Push(c, c.edx);  // 002FEB95 push edx
    CallAt(c, 0x001EEFC9, 0x002FEB9B);  // 002FEB96 call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002FEB9B add esp, 0x04
    if (c.eax != 0) goto loc_002FEBBB;  // 002FEBA0 jnz 0x002FEBBB
    if (uint32_t(R8(c.esp + c.esi * 1 + 0xCu)) == 0x5Fu) goto loc_002FEBBB;  // 002FEBA7 jz 0x002FEBBB
    c.eax = c.esp + 0xCu;  // 002FEBA9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002FEBAD push eax
    Push(c, 0x831B80u);  // 002FEBAE push 0x831B80
    CallAt(c, 0x002A93D0, 0x002FEBB8);  // 002FEBB3 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEBB8 add esp, 0x08
loc_002FEBBB:
    c.esi = c.esi + 1u;  // 002FEBBB inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002FEB90;  // 002FEBBE jl 0x002FEB90
loc_002FEBC0:
    c.esi = Pop(c);  // 002FEBC0 pop esi
loc_002FEBC1:
    c.ecx = c.esp + 0x8u;  // 002FEBC1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FEBC5 push ecx
    c.ecx = c.esp + 0x8u;  // 002FEBC6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEBCF);  // 002FEBCA call 0x0011EB50
    c.edx = R32(c.esp + 0x418u);  // 002FEBCF mov edx, [esp+0x418]
    c.ecx = R32(c.esp + 0x410u);  // 002FEBD6 mov ecx, [esp+0x410]
    Push(c, c.edx);  // 002FEBDD push edx
    c.edx = R32(c.esp + 0x410u);  // 002FEBDE mov edx, [esp+0x410]
    c.eax = c.esp + 0x8u;  // 002FEBE5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002FEBE9 push eax
    Push(c, c.ecx);  // 002FEBEA push ecx
    Push(c, c.edx);  // 002FEBEB push edx
    CallAt(c, 0x002FE6F0, 0x002FEBF1);  // 002FEBEC call 0x002FE6F0
    c.esp = c.esp + 0x10u;  // 002FEBF1 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 002FEBF4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEBFD);  // 002FEBF8 call 0x0011D640
    c.edi = Pop(c);  // 002FEBFD pop edi
    c.esp = c.esp + 0x404u;  // 002FEBFE add esp, 0x404
    return Ret(c);  // 002FEC04 ret
}

// Scr_SetStringByName (002FEE50): a name looked up (0x2984f0 in [0x95f5d8]: its +0x8 or else +0xc text) and passed as a script string to 0x2fec10
void Scr_SetStringByName(X86Context& c) {
    Push(c, c.ecx);  // 002FEE50 push ecx
    c.eax = R32(c.esp + 0x10u);  // 002FEE51 mov eax, [esp+0x10]
    Push(c, c.esi);  // 002FEE55 push esi
    Push(c, c.eax);  // 002FEE56 push eax
    c.eax = R32(0x95F5D8u);  // 002FEE57 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002FEE5C xor esi, esi
    CallAt(c, 0x002984F0, 0x002FEE63);  // 002FEE5E call 0x002984F0
    if (c.eax == 0) goto loc_002FEE71;  // 002FEE65 jz 0x002FEE71
    c.esi = R32(c.eax + 0x8u);  // 002FEE67 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_002FEE71;  // 002FEE6C jnz 0x002FEE71
    c.esi = R32(c.eax + 0xCu);  // 002FEE6E mov esi, [eax+0x0C]
loc_002FEE71:
    Push(c, c.esi);  // 002FEE71 push esi
    c.ecx = c.esp + 0x8u;  // 002FEE72 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEE7B);  // 002FEE76 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 002FEE7B mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 002FEE7F mov eax, [esp+0x0C]
    c.ecx = c.esp + 0x4u;  // 002FEE83 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002FEE87 push ecx
    Push(c, c.edx);  // 002FEE88 push edx
    Push(c, c.eax);  // 002FEE89 push eax
    CallAt(c, 0x002FEC10, 0x002FEE8F);  // 002FEE8A call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEE8F add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEE92 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEE9B);  // 002FEE96 call 0x0011D640
    c.esi = Pop(c);  // 002FEE9B pop esi
    c.ecx = Pop(c);  // 002FEE9C pop ecx
    return Ret(c);  // 002FEE9D ret
}

// Scr_SetLocalizedInt2 (002FEEA0): the same as Scr_SetLocalizedInt passing to 0x2fec10
void Scr_SetLocalizedInt2(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002FEEA0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x404u;  // 002FEEA4 sub esp, 0x404
    Push(c, c.eax);  // 002FEEAA push eax
    c.ecx = c.esp + 0x8u;  // 002FEEAB lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 002FEEAF push 0x8325B8
    Push(c, c.ecx);  // 002FEEB4 push ecx
    CallAt(c, 0x001EE901, 0x002FEEBA);  // 002FEEB5 call 0x001EE901
    c.eax = c.esp + 0x10u;  // 002FEEBA lea eax, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FEEBE add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 002FEEC1 lea edx, [eax+0x01]
loc_002FEEC4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002FEEC4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002FEEC6 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002FEEC4;  // 002FEEC9 jnz 0x002FEEC4
    c.eax = c.eax - c.edx;  // 002FEECB sub eax, edx
    Push(c, c.edi);  // 002FEECD push edi
    c.edi = c.eax;  // 002FEECE mov edi, eax
    if (int32_t(c.edi) <= int32_t(0x1u)) goto loc_002FEF11;  // 002FEED3 jle 0x002FEF11
    Push(c, c.esi);  // 002FEED5 push esi
    c.esi = 0u;  // 002FEED6 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002FEF10;  // 002FEEDA jle 0x002FEF10
    c.esp = c.esp;  // 002FEEDC lea esp, [esp]
loc_002FEEE0:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esp + c.esi * 1 + 0xCu)))));  // 002FEEE0 movsx edx, byte ptr [esp+esi*1+0x0C]
    Push(c, c.edx);  // 002FEEE5 push edx
    CallAt(c, 0x001EEFC9, 0x002FEEEB);  // 002FEEE6 call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002FEEEB add esp, 0x04
    if (c.eax != 0) goto loc_002FEF0B;  // 002FEEF0 jnz 0x002FEF0B
    if (uint32_t(R8(c.esp + c.esi * 1 + 0xCu)) == 0x5Fu) goto loc_002FEF0B;  // 002FEEF7 jz 0x002FEF0B
    c.eax = c.esp + 0xCu;  // 002FEEF9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 002FEEFD push eax
    Push(c, 0x831B80u);  // 002FEEFE push 0x831B80
    CallAt(c, 0x002A93D0, 0x002FEF08);  // 002FEF03 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FEF08 add esp, 0x08
loc_002FEF0B:
    c.esi = c.esi + 1u;  // 002FEF0B inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002FEEE0;  // 002FEF0E jl 0x002FEEE0
loc_002FEF10:
    c.esi = Pop(c);  // 002FEF10 pop esi
loc_002FEF11:
    c.ecx = c.esp + 0x8u;  // 002FEF11 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FEF15 push ecx
    c.ecx = c.esp + 0x8u;  // 002FEF16 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEF1F);  // 002FEF1A call 0x0011EB50
    c.eax = R32(c.esp + 0x410u);  // 002FEF1F mov eax, [esp+0x410]
    c.ecx = R32(c.esp + 0x40Cu);  // 002FEF26 mov ecx, [esp+0x40C]
    c.edx = c.esp + 0x4u;  // 002FEF2D lea edx, [esp+0x04]
    Push(c, c.edx);  // 002FEF31 push edx
    Push(c, c.eax);  // 002FEF32 push eax
    Push(c, c.ecx);  // 002FEF33 push ecx
    CallAt(c, 0x002FEC10, 0x002FEF39);  // 002FEF34 call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEF39 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 002FEF3C lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEF45);  // 002FEF40 call 0x0011D640
    c.edi = Pop(c);  // 002FEF45 pop edi
    c.esp = c.esp + 0x404u;  // 002FEF46 add esp, 0x404
    return Ret(c);  // 002FEF4C ret
}

// Scr_SetEmptyString (002FEF50): an empty script string passed to 0x2fec10
void Scr_SetEmptyString(X86Context& c) {
    Push(c, c.ecx);  // 002FEF50 push ecx
    Push(c, 0x0u);  // 002FEF51 push 0x00
    c.ecx = c.esp + 0x4u;  // 002FEF53 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x002FEF5C);  // 002FEF57 call 0x0011D5D0
    c.ecx = R32(c.esp + 0x8u);  // 002FEF5C mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FEF60 push eax
    c.eax = R32(c.esp + 0x10u);  // 002FEF61 mov eax, [esp+0x10]
    Push(c, c.eax);  // 002FEF65 push eax
    Push(c, c.ecx);  // 002FEF66 push ecx
    CallAt(c, 0x002FEC10, 0x002FEF6C);  // 002FEF67 call 0x002FEC10
    c.esp = c.esp + 0xCu;  // 002FEF6C add esp, 0x0C
    c.ecx = c.esp;  // 002FEF6F lea ecx, [esp]
    CallAt(c, 0x0011D640, 0x002FEF77);  // 002FEF72 call 0x0011D640
    c.ecx = Pop(c);  // 002FEF77 pop ecx
    return Ret(c);  // 002FEF78 ret
}

// Ent_SetHintString (002FF060): an entity handle and a hint string: its hint index (0x24f860) set on a trigger entity (+0x5) or an actor's +0x1380; a message when there are too many hint strings
void Ent_SetHintString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FF060 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF064 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF066 and eax, 0xFFF
    c.esp = c.esp - 0x104u;  // 002FF06B sub esp, 0x104
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FF10F;  // 002FF076 jnl 0x002FF10F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF07C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF083 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF10F;  // 002FF088 jnz 0x002FF10F
    Push(c, c.esi);  // 002FF08E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF08F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FF10E;  // 002FF098 jz 0x002FF10E
    c.eax = R32(c.esi + 0x260u);  // 002FF09A mov eax, [esi+0x260]
    if (c.eax != R32(0x97A81Cu)) {  // 002FF0A6 jz 0x002FF0B2
        c.eax = R32(c.esi + 0x240u);  // 002FF0A8 mov eax, [esi+0x240]
        if (c.eax == 0) goto loc_002FF10E;  // 002FF0B0 jz 0x002FF10E
    }
    c.ecx = c.esp + 0x8u;  // 002FF0B2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FF0B6 push ecx
    c.edx = c.esp + 0x8u;  // 002FF0B7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FF0BB push edx
    CallAt(c, 0x0024F860, 0x002FF0C1);  // 002FF0BC call 0x0024F860
    c.esp = c.esp + 0x8u;  // 002FF0C1 add esp, 0x08
    if (c.eax == 0) {  // 002FF0C6 jnz 0x002FF0DF
        Push(c, 0x20u);  // 002FF0C8 push 0x20
        Push(c, 0x831FA8u);  // 002FF0CA push 0x831FA8
        CallAt(c, 0x002A93D0, 0x002FF0D4);  // 002FF0CF call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FF0D4 add esp, 0x08
        c.esi = Pop(c);  // 002FF0D7 pop esi
        c.esp = c.esp + 0x104u;  // 002FF0D8 add esp, 0x104
        return Ret(c);  // 002FF0DE ret
    }
    c.eax = R32(c.esi + 0x260u);  // 002FF0DF mov eax, [esi+0x260]
    if (c.eax == R32(0x97A81Cu)) {  // 002FF0EB jnz 0x002FF0FC
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 002FF0ED mov cl, byte ptr [esp+0x04]
        W8(c.esi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002FF0F1 mov byte ptr [esi+0x05], cl
        c.esi = Pop(c);  // 002FF0F4 pop esi
        c.esp = c.esp + 0x104u;  // 002FF0F5 add esp, 0x104
        return Ret(c);  // 002FF0FB ret
    }
    c.edx = R32(c.esi + 0x240u);  // 002FF0FC mov edx, [esi+0x240]
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x4u)));  // 002FF102 mov ax, word ptr [esp+0x04]
    W16(c.edx + 0x1380u, uint16_t((c.eax & 0xFFFF)));  // 002FF107 mov word ptr [edx+0x1380], ax
loc_002FF10E:
    c.esi = Pop(c);  // 002FF10E pop esi
loc_002FF10F:
    c.esp = c.esp + 0x104u;  // 002FF10F add esp, 0x104
    return Ret(c);  // 002FF115 ret
}

// Ent_UseBy (002FF320): two entity handles: the first notified with the second (G_NotifyWithEntity of [0x97a818]) and the function of the table 0x8da840 at its +0x33c called; eax the second entity's number, 0 for a bad handle
void Ent_UseBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FF320 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF324 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF326 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002FF330 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FF34C;  // 002FF331 jnl 0x002FF34C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF333 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF33A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF34C;  // 002FF33F jnz 0x002FF34C
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002FF341 mov edi, [eax*8+0x97A968]
    if (c.edi != 0) goto loc_002FF350;  // 002FF34A jnz 0x002FF350
loc_002FF34C:
    c.eax = 0u;  // 002FF34C xor eax, eax
    c.edi = Pop(c);  // 002FF34E pop edi
    return Ret(c);  // 002FF34F ret
loc_002FF350:
    c.ecx = R32(c.esp + 0xCu);  // 002FF350 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 002FF354 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF356 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FF360 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FF37C;  // 002FF361 jnl 0x002FF37C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF363 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF36A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF37C;  // 002FF36F jnz 0x002FF37C
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FF371 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) goto loc_002FF381;  // 002FF37A jnz 0x002FF381
loc_002FF37C:
    c.esi = Pop(c);  // 002FF37C pop esi
    c.eax = 0u;  // 002FF37D xor eax, eax
    c.edi = Pop(c);  // 002FF37F pop edi
    return Ret(c);  // 002FF380 ret
loc_002FF381:
    c.edx = R32(0x97A818u);  // 002FF381 mov edx, [0x0097A818]
    c.eax = R32(c.esi + 0x224u);  // 002FF387 mov eax, [esi+0x224]
    c.ecx = c.esp + 0xCu;  // 002FF38D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002FF391 push ecx
    Push(c, c.edx);  // 002FF392 push edx
    W32(c.esp + 0x14u, c.eax);  // 002FF393 mov [esp+0x14], eax
    CallAt(c, 0x000265A0, 0x002FF39C);  // 002FF397 call 0x000265A0
    c.eax = R32(c.edi + 0x33Cu);  // 002FF39C mov eax, [edi+0x33C]
    if (c.eax != 0) {  // 002FF3A4 jz 0x002FF3B3
        Push(c, c.esi);  // 002FF3A6 push esi
        Push(c, c.esi);  // 002FF3A7 push esi
        Push(c, c.edi);  // 002FF3A8 push edi
        CallAt(c, R32(c.eax * 4 + 0x8DA840u), 0x002FF3B0);  // 002FF3A9 call [eax*4+0x8DA840]
        c.esp = c.esp + 0xCu;  // 002FF3B0 add esp, 0x0C
    }
    c.eax = R32(c.esi + 0x224u);  // 002FF3B3 mov eax, [esi+0x224]
    c.esi = Pop(c);  // 002FF3B9 pop esi
    c.edi = Pop(c);  // 002FF3BA pop edi
    return Ret(c);  // 002FF3BB ret
}

// Thunk_FreeAllCorpses (002FF590): a jump to Actor_FreeAllCorpses
void Thunk_FreeAllCorpses(X86Context& c) {
    return Jump(c, 0x002031E0);  // 002FF590 jmp 0x002031E0
}

// Scr_SpawnTracer (002FF5A0): a tracer (CG_SpawnTracer) between two points, when a random number (rand & 0x1f) is below the tracer chance (0x94a8e0, or 0x83ed28 for some clients) scaled by 0x83eeac
void Scr_SpawnTracer(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002FF5A0 push ebp
    c.ebp = c.esp;  // 002FF5A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FF5A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 002FF5A6 sub esp, 0x30
    c.eax = R32(c.ebp + 0xCu);  // 002FF5A9 mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FF5AC movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 002FF5B1 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FF5B5 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FF5BB movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(c.ebp + 0x8u);  // 002FF5C0 mov eax, [ebp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FF5C3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FF5C9 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FF5CF movss xmm1, dword ptr [eax+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FF5D4 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF5DA movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF5DF movaps [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax));  // 002FF5E4 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FF5E8 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FF5EE movss xmm1, dword ptr [eax+0x04]
    c.eax = R32(0x95F4D8u);  // 002FF5F3 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax);  // 002FF5F8 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FF5FC movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FF602 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FF608 movss [esp+0x14], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF60E movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF613 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x94A8E0u));  // 002FF618 movss xmm0, dword ptr [0x0094A8E0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF620 movss [esp+0x0C], xmm0
    if (ua == 0) goto loc_002FF646;  // 002FF626 jz 0x002FF646
    c.eax = R32(c.eax + 0xA8u);  // 002FF628 mov eax, [eax+0xA8]
    if (c.eax != 0x3u) {  // 002FF631 jz 0x002FF638
        if (c.eax != 0x4u) goto loc_002FF646;  // 002FF636 jnz 0x002FF646
    }
    LoadSS(c, 0, R32(0x83ED28u));  // 002FF638 movss xmm0, dword ptr [0x0083ED28]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF640 movss [esp+0x0C], xmm0
loc_002FF646:
    CallAt(c, 0x001EFCC0, 0x002FF64B);  // 002FF646 call 0x001EFCC0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FF64B movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEACu);  // 002FF651 mulss xmm0, [0x0083EEAC]
    c.eax = c.eax & 0x1Fu;  // 002FF659 and eax, 0x1F
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002FF65C cvtsi2ss xmm1, eax
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002FF663 jbe 0x002FF677
        Push(c, 0x0u);  // 002FF665 push 0x00
        c.eax = c.esp + 0x24u;  // 002FF667 lea eax, [esp+0x24]
        c.ecx = c.esp + 0x14u;  // 002FF66B lea ecx, [esp+0x14]
        CallAt(c, 0x0027A000, 0x002FF674);  // 002FF66F call 0x0027A000
        c.esp = c.esp + 0x4u;  // 002FF674 add esp, 0x04
    }
    c.esp = c.ebp;  // 002FF677 mov esp, ebp
    c.ebp = Pop(c);  // 002FF679 pop ebp
    return Ret(c);  // 002FF67A ret
}

// Scr_GetPlayerNumbers (002FF760): the entity numbers (+0x224) of the live entities in the list 0x97d370 (count [0x97d36c]) collected and assigned to the out array
void Scr_GetPlayerNumbers(X86Context& c) {
    Push(c, c.ebp);  // 002FF760 push ebp
    c.ebp = c.esp;  // 002FF761 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002FF763 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x80Cu;  // 002FF766 sub esp, 0x80C
    Push(c, c.ebx);  // 002FF76C push ebx
    Push(c, c.esi);  // 002FF76D push esi
    Push(c, c.edi);  // 002FF76E push edi
    c.eax = 0u;  // 002FF76F xor eax, eax
    W32(c.esp + 0x10u, 0x0u);  // 002FF771 mov dword ptr [esp+0x10], 0x00
    c.ecx = 0x200u;  // 002FF779 mov ecx, 0x200
    c.edi = c.esp + 0x14u;  // 002FF77E lea edi, [esp+0x14]
    x86_rep_stos(c, kernel::g_base, 4);  // 002FF782 rep stosd
    c.edx = R32(0x97D36Cu);  // 002FF784 mov edx, [0x0097D36C]
    c.ebx = R32(c.esp + 0x10u);  // 002FF78A mov ebx, [esp+0x10]
    c.eax = 0x97D370u;  // 002FF78E mov eax, 0x97D370
    c.edx = c.edx * 4 + 0x97D370u;  // 002FF793 lea edx, [edx*4+0x97D370]
    if (c.edx == c.eax) goto loc_002FF7CD;  // 002FF79C jz 0x002FF7CD
    c.edi = c.edi;  // 002FF79E mov edi, edi
loc_002FF7A0:
    c.ecx = R32(c.eax);  // 002FF7A0 mov ecx, [eax]
    if (c.ecx == 0) goto loc_002FF7C6;  // 002FF7A4 jz 0x002FF7C6
    if (uint32_t(R8(c.ecx)) != 0xCu) goto loc_002FF7C6;  // 002FF7A9 jnz 0x002FF7C6
    if (int32_t(c.ebx) >= int32_t(0x200u)) goto loc_002FF7C6;  // 002FF7B1 jnl 0x002FF7C6
    c.ecx = R32(c.ecx + 0x224u);  // 002FF7B3 mov ecx, [ecx+0x224]
    W32(c.esp + c.ebx * 4 + 0x14u, c.ecx);  // 002FF7B9 mov [esp+ebx*4+0x14], ecx
    c.ebx = R32(c.esp + 0x10u);  // 002FF7BD mov ebx, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 002FF7C1 inc ebx
    W32(c.esp + 0x10u, c.ebx);  // 002FF7C2 mov [esp+0x10], ebx
loc_002FF7C6:
    c.eax = c.eax + 0x4u;  // 002FF7C6 add eax, 0x04
    if (c.eax != c.edx) goto loc_002FF7A0;  // 002FF7CB jnz 0x002FF7A0
loc_002FF7CD:
    c.edi = R32(c.ebp + 0x8u);  // 002FF7CD mov edi, [ebp+0x08]
    Push(c, 0x0u);  // 002FF7D0 push 0x00
    Push(c, 0x0u);  // 002FF7D2 push 0x00
    c.ecx = c.edi;  // 002FF7D4 mov ecx, edi
    CallAt(c, 0x00015A90, 0x002FF7DB);  // 002FF7D6 call 0x00015A90
    Push(c, c.ebx);  // 002FF7DB push ebx
    c.ecx = c.edi;  // 002FF7DC mov ecx, edi
    CallAt(c, 0x00015A10, 0x002FF7E3);  // 002FF7DE call 0x00015A10
    c.esi = c.esp + 0x14u;  // 002FF7E3 lea esi, [esp+0x14]
    c.ebx = c.esp + c.ebx * 4 + 0x14u;  // 002FF7E7 lea ebx, [esp+ebx*4+0x14]
    c.edx = c.esi;  // 002FF7EB mov edx, esi
    if (c.edx == c.ebx) goto loc_002FF800;  // 002FF7EF jz 0x002FF800
loc_002FF7F1:
    Push(c, c.esi);  // 002FF7F1 push esi
    c.ecx = c.edi;  // 002FF7F2 mov ecx, edi
    CallAt(c, 0x00015B50, 0x002FF7F9);  // 002FF7F4 call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FF7F9 add esi, 0x04
    if (c.esi != c.ebx) goto loc_002FF7F1;  // 002FF7FE jnz 0x002FF7F1
loc_002FF800:
    c.edi = Pop(c);  // 002FF800 pop edi
    c.esi = Pop(c);  // 002FF801 pop esi
    c.ebx = Pop(c);  // 002FF802 pop ebx
    c.esp = c.ebp;  // 002FF803 mov esp, ebp
    c.ebp = Pop(c);  // 002FF805 pop ebp
    return Ret(c);  // 002FF806 ret
}

// Cvar_SetFloatValue (002FF850): a cvar set (Cvar_Get, 0x29c030) to a float printed with "%f", quotes in the text replaced
void Cvar_SetFloatValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    x87_push(c, double(F(c.esp + 0x8u)));  // 002FF850 fld [esp+0x08]
    c.esp = c.esp - 0x800u;  // 002FF854 sub esp, 0x800
    c.esp = c.esp - 0x8u;  // 002FF85A sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FF85D fstp [esp]
    c.eax = c.esp + 0x8u;  // 002FF860 lea eax, [esp+0x08]
    Push(c, 0x8325B4u);  // 002FF864 push 0x8325B4
    Push(c, c.eax);  // 002FF869 push eax
    CallAt(c, 0x001EE901, 0x002FF86F);  // 002FF86A call 0x001EE901
    c.esp = c.esp + 0x10u;  // 002FF86F add esp, 0x10
    c.ecx = 0u;  // 002FF872 xor ecx, ecx
loc_002FF874:
    SetLow8(c.eax, uint32_t(R8(c.esp + c.ecx * 1)));  // 002FF874 mov al, byte ptr [esp+ecx*1]
    if ((c.eax & 0xFF) != 0) {  // 002FF879 jz 0x002FF897
        ua = (c.eax & 0xFF); ub = 0x22u;
        W8(c.esp + c.ecx * 1 + 0x400u, uint8_t((c.eax & 0xFF)));  // 002FF87D mov byte ptr [esp+ecx*1+0x400], al
        if (ua == ub) {  // 002FF884 jnz 0x002FF88E
            W8(c.esp + c.ecx * 1 + 0x400u, uint8_t(0x27u));  // 002FF886 mov byte ptr [esp+ecx*1+0x400], 0x27
        }
        c.ecx = c.ecx + 1u;  // 002FF88E inc ecx
        if (int32_t(c.ecx) < int32_t(0x400u)) goto loc_002FF874;  // 002FF895 jl 0x002FF874
    }
    Push(c, c.esi);  // 002FF897 push esi
    c.esi = R32(c.esp + 0x808u);  // 002FF898 mov esi, [esp+0x808]
    Push(c, 0x1000u);  // 002FF89F push 0x1000
    c.ecx = c.esp + 0x8u;  // 002FF8A4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FF8A8 push ecx
    Push(c, c.esi);  // 002FF8A9 push esi
    CallAt(c, 0x0029C2D0, 0x002FF8AF);  // 002FF8AA call 0x0029C2D0
    Push(c, 0x1u);  // 002FF8AF push 0x01
    c.edx = c.esp + 0x14u;  // 002FF8B1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002FF8B5 push edx
    Push(c, c.esi);  // 002FF8B6 push esi
    CallAt(c, 0x0029C030, 0x002FF8BC);  // 002FF8B7 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002FF8BC add esp, 0x18
    c.esi = Pop(c);  // 002FF8BF pop esi
    c.esp = c.esp + 0x800u;  // 002FF8C0 add esp, 0x800
    return Ret(c);  // 002FF8C6 ret
}

// Scr_SendGameMessageBold (002FF9C0): the text ("gmb \"%s\"") sent to every client
void Scr_SendGameMessageBold(X86Context& c) {
    c.eax = 0x2000u;  // 002FF9C0 mov eax, 0x2000
    CallAt(c, 0x001F0FB0, 0x002FF9CA);  // 002FF9C5 call 0x001F0FB0
    c.eax = R32(c.esp + 0x2004u);  // 002FF9CA mov eax, [esp+0x2004]
    Push(c, c.eax);  // 002FF9D1 push eax
    c.ecx = c.esp + 0x4u;  // 002FF9D2 lea ecx, [esp+0x04]
    Push(c, 0x8325CCu);  // 002FF9D6 push 0x8325CC
    Push(c, c.ecx);  // 002FF9DB push ecx
    CallAt(c, 0x001EE901, 0x002FF9E1);  // 002FF9DC call 0x001EE901
    c.edx = c.esp + 0xCu;  // 002FF9E1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002FF9E5 push edx
    Push(c, 0x8325BCu);  // 002FF9E6 push 0x8325BC
    Push(c, 0x8325C4u);  // 002FF9EB push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FF9F5);  // 002FF9F0 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FF9F5 add esp, 0x14
    c.ecx = c.esp;  // 002FF9F8 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FF9FA mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FFA05);  // 002FFA00 call 0x002BFFD0
    c.esp = c.esp + 0x2004u;  // 002FFA05 add esp, 0x2004
    return Ret(c);  // 002FFA0B ret
}

// Scr_SendGameMessage (002FFA10): the text ("gm \"%s\"") sent to every client
void Scr_SendGameMessage(X86Context& c) {
    c.eax = 0x2000u;  // 002FFA10 mov eax, 0x2000
    CallAt(c, 0x001F0FB0, 0x002FFA1A);  // 002FFA15 call 0x001F0FB0
    c.eax = R32(c.esp + 0x2004u);  // 002FFA1A mov eax, [esp+0x2004]
    Push(c, c.eax);  // 002FFA21 push eax
    c.ecx = c.esp + 0x4u;  // 002FFA22 lea ecx, [esp+0x04]
    Push(c, 0x8325CCu);  // 002FFA26 push 0x8325CC
    Push(c, c.ecx);  // 002FFA2B push ecx
    CallAt(c, 0x001EE901, 0x002FFA31);  // 002FFA2C call 0x001EE901
    c.edx = c.esp + 0xCu;  // 002FFA31 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002FFA35 push edx
    Push(c, 0x8325C0u);  // 002FFA36 push 0x8325C0
    Push(c, 0x8325C4u);  // 002FFA3B push 0x8325C4
    CallAt(c, 0x002A93D0, 0x002FFA45);  // 002FFA40 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FFA45 add esp, 0x14
    c.ecx = c.esp;  // 002FFA48 mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FFA4A mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FFA55);  // 002FFA50 call 0x002BFFD0
    c.esp = c.esp + 0x2004u;  // 002FFA55 add esp, 0x2004
    return Ret(c);  // 002FFA5B ret
}

// Scr_Call2FE3B0Off (002FFB50): 0x2fe3b0 with the two arguments and 0
void Scr_Call2FE3B0Off(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FFB50 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 002FFB54 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FFB55 mov ebx, [esp+0x08]
    Push(c, 0x0u);  // 002FFB59 push 0x00
    Push(c, c.eax);  // 002FFB5B push eax
    CallAt(c, 0x002FE3B0, 0x002FFB61);  // 002FFB5C call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 002FFB61 add esp, 0x08
    c.ebx = Pop(c);  // 002FFB64 pop ebx
    return Ret(c);  // 002FFB65 ret
}

// Scr_Call2FE3B0On (002FFB70): 0x2fe3b0 with the two arguments and 1
void Scr_Call2FE3B0On(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FFB70 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 002FFB74 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FFB75 mov ebx, [esp+0x08]
    Push(c, 0x1u);  // 002FFB79 push 0x01
    Push(c, c.eax);  // 002FFB7B push eax
    CallAt(c, 0x002FE3B0, 0x002FFB81);  // 002FFB7C call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 002FFB81 add esp, 0x08
    c.ebx = Pop(c);  // 002FFB84 pop ebx
    return Ret(c);  // 002FFB85 ret
}

// Scr_PlayLocalSound (002FFB90): a sound alias found (a message when unknown), its configstring index (0xa0..) and "ls %i" sent to a client
void Scr_PlayLocalSound(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002FFB90 push esi
    c.esi = R32(c.esp + 0xCu);  // 002FFB91 mov esi, [esp+0x0C]
    c.eax = R32(c.esi);  // 002FFB95 mov eax, [esi]
    if (c.eax != 0) {  // 002FFB99 jz 0x002FFBA0
        c.eax = c.eax + 0x6u;  // 002FFB9B add eax, 0x06
        goto loc_002FFBA2;  // 002FFB9E jmp 0x002FFBA2
    }
    c.eax = 0u;  // 002FFBA0 xor eax, eax
loc_002FFBA2:
    Push(c, c.eax);  // 002FFBA2 push eax
    CallAt(c, 0x000C5810, 0x002FFBA8);  // 002FFBA3 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002FFBA8 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002FFBAE jnz 0x002FFBC0
        c.eax = R32(c.esi);  // 002FFBB0 mov eax, [esi]
        Push(c, c.eax);  // 002FFBB2 push eax
        Push(c, 0x831D2Cu);  // 002FFBB3 push 0x831D2C
        CallAt(c, 0x002A93D0, 0x002FFBBD);  // 002FFBB8 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FFBBD add esp, 0x08
    }
    c.eax = R32(c.esi);  // 002FFBC0 mov eax, [esi]
    ua = c.eax;
    c.esi = Pop(c);  // 002FFBC4 pop esi
    if (ua != 0) {  // 002FFBC5 jz 0x002FFBCC
        c.eax = c.eax + 0x6u;  // 002FFBC7 add eax, 0x06
        goto loc_002FFBCE;  // 002FFBCA jmp 0x002FFBCE
    }
    c.eax = 0u;  // 002FFBCC xor eax, eax
loc_002FFBCE:
    Push(c, c.ebx);  // 002FFBCE push ebx
    Push(c, 0x0u);  // 002FFBCF push 0x00
    Push(c, 0x1u);  // 002FFBD1 push 0x01
    Push(c, 0xA0u);  // 002FFBD3 push 0xA0
    Push(c, c.eax);  // 002FFBD8 push eax
    c.ebx = 0x40u;  // 002FFBD9 mov ebx, 0x40
    CallAt(c, 0x002C39A0, 0x002FFBE3);  // 002FFBDE call 0x002C39A0
    c.ecx = (c.eax & 0xFF);  // 002FFBE3 movzx ecx, al
    Push(c, c.ecx);  // 002FFBE6 push ecx
    Push(c, 0x831D24u);  // 002FFBE7 push 0x831D24
    CallAt(c, 0x002A93D0, 0x002FFBF1);  // 002FFBEC call 0x002A93D0
    c.edx = R32(c.esp + 0x20u);  // 002FFBF1 mov edx, [esp+0x20]
    Push(c, c.edx);  // 002FFBF5 push edx
    CallAt(c, 0x002BFFD0, 0x002FFBFB);  // 002FFBF6 call 0x002BFFD0
    c.esp = c.esp + 0x1Cu;  // 002FFBFB add esp, 0x1C
    c.ebx = Pop(c);  // 002FFBFE pop ebx
    return Ret(c);  // 002FFBFF ret
}

// Actor_GetLookYaw (002FFCB0): an entity handle: st0 the yaw (0x2a1830) of the actor's negated +0x3a8, +0x3ac; 0x83eafc for no actor
void Actor_GetLookYaw(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FFCB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFCB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFCB6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 002FFCBB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFCE8;  // 002FFCC3 jnl 0x002FFCE8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFCC5 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFCCC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFCE8;  // 002FFCD1 jnz 0x002FFCE8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFCD3 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFCE8;  // 002FFCDC jz 0x002FFCE8
    c.eax = R32(c.eax + 0x240u);  // 002FFCDE mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002FFCF2;  // 002FFCE6 jnz 0x002FFCF2
loc_002FFCE8:
    x87_push(c, double(F(0x83EAFCu)));  // 002FFCE8 fld [0x0083EAFC]
    c.esp = c.esp + 0xCu;  // 002FFCEE add esp, 0x0C
    return Ret(c);  // 002FFCF1 ret
loc_002FFCF2:
    c.xmm[0] = X86Xmm{};  // 002FFCF2 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002FFCF5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x3A8u);  // 002FFCF8 subss xmm1, [eax+0x3A8]
    W32(c.esp, c.xmm[1].u[0]);  // 002FFD00 movss [esp], xmm1
    c.xmm[1] = c.xmm[0];  // 002FFD05 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x3ACu);  // 002FFD08 subss xmm1, [eax+0x3AC]
    c.ecx = c.esp;  // 002FFD10 lea ecx, [esp]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FFD13 movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FFD19 movss [esp+0x08], xmm0
    CallAt(c, 0x002A1830, 0x002FFD24);  // 002FFD1F call 0x002A1830
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FFD24 movss [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002FFD2A fld [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FFD2E add esp, 0x0C
    return Ret(c);  // 002FFD31 ret
}

// Actor_SetGoalPosAndYaw (002FFFA0): an entity handle, a point and a yaw: the sentient's (+0x244) goal point set (Sentient_SetGoalPoint) and its yaw (+0x20) brought into range by steps of 0x83ebcc; 0x95f704 cleared
void Actor_SetGoalPosAndYaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002FFFA0 push ebp
    c.ebp = c.esp;  // 002FFFA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFFA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002FFFA6 sub esp, 0x1C
    c.ecx = R32(c.ebp + 0x8u);  // 002FFFA9 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFFAC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFFAE and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FFFB8 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00300088;  // 002FFFB9 jnl 0x00300088
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFFBF mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFFC6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300088;  // 002FFFCB jnz 0x00300088
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFFD1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300088;  // 002FFFDA jz 0x00300088
    c.esi = R32(c.eax + 0x244u);  // 002FFFE0 mov esi, [eax+0x244]
    if (c.esi == 0) goto loc_00300088;  // 002FFFE8 jz 0x00300088
    c.eax = R32(c.ebp + 0xCu);  // 002FFFEE mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.eax));  // 002FFFF1 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FFFF5 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002FFFFA movss xmm2, dword ptr [eax+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FFFFF movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00300005 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030000B movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00300011 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00300017 movaps xmm0, [esp+0x10]
    Push(c, c.esi);  // 0030001C push esi
    c.ecx = c.esp + 0x14u;  // 0030001D lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00300021 movaps [esp+0x14], xmm0
    CallAt(c, 0x00203550, 0x0030002B);  // 00300026 call 0x00203550
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0030002B movss xmm0, dword ptr [ebp+0x10]
    c.xmm[1] = X86Xmm{};  // 00300030 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030005D;  // 00300036 jbe 0x0030005D
    LoadSS(c, 2, R32(0x83EBCCu));  // 00300038 movss xmm2, dword ptr [0x0083EBCC]
loc_00300040:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00300040 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00300040;  // 00300047 jnbe 0x00300040
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00300049 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 0030004E mov dword ptr [0x0095F704], 0x00
    c.esi = Pop(c);  // 00300058 pop esi
    c.esp = c.ebp;  // 00300059 mov esp, ebp
    c.ebp = Pop(c);  // 0030005B pop ebp
    return Ret(c);  // 0030005C ret
loc_0030005D:
    LoadSS(c, 1, R32(0x83EBCCu));  // 0030005D movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_00300079;  // 00300068 jb 0x00300079
    c.ebx = c.ebx;  // 0030006A lea ebx, [ebx]
loc_00300070:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00300070 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_00300070;  // 00300077 jnb 0x00300070
loc_00300079:
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00300079 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 0030007E mov dword ptr [0x0095F704], 0x00
loc_00300088:
    c.esi = Pop(c);  // 00300088 pop esi
    c.esp = c.ebp;  // 00300089 mov esp, ebp
    c.ebp = Pop(c);  // 0030008B pop ebp
    return Ret(c);  // 0030008C ret
}

// Ent_DebugDrawAnimTrees (00300320): an entity handle: its object's (+0x22c) anim trees printed (DObj_DebugDrawAnimTrees)
void Ent_DebugDrawAnimTrees(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00300320 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300324 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300326 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030035E;  // 00300330 jnl 0x0030035E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300332 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300339 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030035E;  // 0030033E jnz 0x0030035E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300340 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030035E;  // 00300349 jz 0x0030035E
    c.eax = R32(c.eax + 0x22Cu);  // 0030034B mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_0030035E;  // 00300353 jz 0x0030035E
    Push(c, c.edi);  // 00300355 push edi
    c.edi = c.eax;  // 00300356 mov edi, eax
    CallAt(c, 0x002C9B30, 0x0030035D);  // 00300358 call 0x002C9B30
    c.edi = Pop(c);  // 0030035D pop edi
loc_0030035E:
    return Ret(c);  // 0030035E ret
}

// Scr_StartSubtitle (00300360): a script string: Subtitle_Start with its text (jumped to)
void Scr_StartSubtitle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300360 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300364 mov eax, [eax]
    if (c.eax != 0) {  // 00300368 jz 0x0030037A
        c.eax = c.eax + 0x6u;  // 0030036A add eax, 0x06
        W32(c.esp + 0x4u, 0x0u);  // 0030036D mov dword ptr [esp+0x04], 0x00
        return Jump(c, 0x0032F650);  // 00300375 jmp 0x0032F650
    }
    c.eax = 0u;  // 0030037A xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 0030037C mov [esp+0x04], eax
    return Jump(c, 0x0032F650);  // 00300380 jmp 0x0032F650
}

// Ent_AddAnimRef (00300530): an entity handle and an anim name: a new anim reference (Z_Malloc 0x20, AnimRef_Init) linked into the list 0x8feba8 (count 0x8feba0)
void Ent_AddAnimRef(X86Context& c) {
    Push(c, c.esi);  // 00300530 push esi
    c.esi = R32(c.esp + 0x8u);  // 00300531 mov esi, [esp+0x08]
    c.eax = c.esi;  // 00300535 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 00300537 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030059C;  // 00300541 jnl 0x0030059C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300543 mov edx, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 0030054A mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 0030054C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030059C;  // 00300551 jnz 0x0030059C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300553 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030059C;  // 0030055C jz 0x0030059C
    Push(c, 0x20u);  // 0030055E push 0x20
    CallAt(c, 0x00042C10, 0x00300565);  // 00300560 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00300565 add esp, 0x04
    if (c.eax != 0) {  // 0030056A jz 0x0030057C
        c.ecx = R32(c.esp + 0xCu);  // 0030056C mov ecx, [esp+0x0C]
        Push(c, c.edi);  // 00300570 push edi
        Push(c, c.esi);  // 00300571 push esi
        c.edi = c.eax;  // 00300572 mov edi, eax
        CallAt(c, 0x002028A0, 0x00300579);  // 00300574 call 0x002028A0
        c.edi = Pop(c);  // 00300579 pop edi
        goto loc_0030057E;  // 0030057A jmp 0x0030057E
    }
    c.eax = 0u;  // 0030057C xor eax, eax
loc_0030057E:
    W32(c.eax, 0x8FEBA8u);  // 0030057E mov dword ptr [eax], 0x8FEBA8
    c.edx = R32(0x8FEBACu);  // 00300584 mov edx, [0x008FEBAC]
    W32(c.eax + 0x4u, c.edx);  // 0030058A mov [eax+0x04], edx
    c.ecx = c.edx;  // 0030058D mov ecx, edx
    W32(c.ecx, c.eax);  // 0030058F mov [ecx], eax
    W32(0x8FEBACu, c.eax);  // 00300591 mov [0x008FEBAC], eax
    W32(0x8FEBA0u, R32(0x8FEBA0u) + 1u);  // 00300596 inc [0x008FEBA0]
loc_0030059C:
    c.esi = Pop(c);  // 0030059C pop esi
    return Ret(c);  // 0030059D ret
}

// Sound_UnloadBankByName (003006D0): a script string: the sound bank of that name unloaded (0x2ce760)
void Sound_UnloadBankByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003006D0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 003006D4 mov eax, [eax]
    c.esp = c.esp - 0x20u;  // 003006D6 sub esp, 0x20
    if (c.eax != 0) {  // 003006DB jz 0x003006E2
        c.eax = c.eax + 0x6u;  // 003006DD add eax, 0x06
        goto loc_003006E4;  // 003006E0 jmp 0x003006E4
    }
    c.eax = 0u;  // 003006E2 xor eax, eax
loc_003006E4:
    Push(c, c.edi);  // 003006E4 push edi
    Push(c, c.eax);  // 003006E5 push eax
    c.ecx = c.esp + 0x8u;  // 003006E6 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x003006EF);  // 003006EA call 0x00011060
    c.edi = R32(0x95F4C0u);  // 003006EF mov edi, [0x0095F4C0]
    Push(c, 0x1u);  // 003006F5 push 0x01
    c.ecx = c.esp + 0x8u;  // 003006F7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 003006FB push ecx
    CallAt(c, 0x002CE760, 0x00300701);  // 003006FC call 0x002CE760
    c.edi = Pop(c);  // 00300701 pop edi
    c.esp = c.esp + 0x20u;  // 00300702 add esp, 0x20
    return Ret(c);  // 00300705 ret
}

// Sound_LoadBankByName (00300710): a script string: the sound bank of that name loaded (0x2ce8f0)
void Sound_LoadBankByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300710 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300714 mov eax, [eax]
    c.esp = c.esp - 0x20u;  // 00300716 sub esp, 0x20
    if (c.eax != 0) {  // 0030071B jz 0x00300722
        c.eax = c.eax + 0x6u;  // 0030071D add eax, 0x06
        goto loc_00300724;  // 00300720 jmp 0x00300724
    }
    c.eax = 0u;  // 00300722 xor eax, eax
loc_00300724:
    Push(c, c.eax);  // 00300724 push eax
    c.ecx = c.esp + 0x4u;  // 00300725 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0030072E);  // 00300729 call 0x00011060
    c.edx = R32(0x95F4C0u);  // 0030072E mov edx, [0x0095F4C0]
    Push(c, 0x1u);  // 00300734 push 0x01
    c.ecx = c.esp + 0x4u;  // 00300736 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0030073A push ecx
    Push(c, c.edx);  // 0030073B push edx
    CallAt(c, 0x002CE8F0, 0x00300741);  // 0030073C call 0x002CE8F0
    c.esp = c.esp + 0x20u;  // 00300741 add esp, 0x20
    return Ret(c);  // 00300744 ret
}

// Scr_PlayAmbient (00300750): a script string and a fade: S_AmbientPlay with its text
void Scr_PlayAmbient(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300750 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300754 mov eax, [eax]
    if (c.eax != 0) {  // 00300758 jz 0x0030076D
        c.ecx = R32(c.esp + 0x8u);  // 0030075A mov ecx, [esp+0x08]
        c.edx = c.eax + 0x6u;  // 0030075E lea edx, [eax+0x06]
        c.eax = R32(0x95F4CCu);  // 00300761 mov eax, [0x0095F4CC]
        Push(c, c.ecx);  // 00300766 push ecx
        CallAt(c, 0x002CE370, 0x0030076C);  // 00300767 call 0x002CE370
        return Ret(c);  // 0030076C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0030076D mov ecx, [esp+0x08]
    c.eax = R32(0x95F4CCu);  // 00300771 mov eax, [0x0095F4CC]
    c.edx = 0u;  // 00300776 xor edx, edx
    Push(c, c.ecx);  // 00300778 push ecx
    CallAt(c, 0x002CE370, 0x0030077E);  // 00300779 call 0x002CE370
    return Ret(c);  // 0030077E ret
}

// Scr_Call2FE3B0ByName (00300BA0): a name looked up (0x2984f0) and passed as a script string to 0x2fe3b0 with 1
void Scr_Call2FE3B0ByName(X86Context& c) {
    Push(c, c.ecx);  // 00300BA0 push ecx
    c.eax = R32(c.esp + 0xCu);  // 00300BA1 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 00300BA5 push ebx
    Push(c, c.esi);  // 00300BA6 push esi
    Push(c, c.eax);  // 00300BA7 push eax
    c.eax = R32(0x95F5D8u);  // 00300BA8 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 00300BAD xor esi, esi
    CallAt(c, 0x002984F0, 0x00300BB4);  // 00300BAF call 0x002984F0
    if (c.eax == 0) goto loc_00300BC2;  // 00300BB6 jz 0x00300BC2
    c.esi = R32(c.eax + 0x8u);  // 00300BB8 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_00300BC2;  // 00300BBD jnz 0x00300BC2
    c.esi = R32(c.eax + 0xCu);  // 00300BBF mov esi, [eax+0x0C]
loc_00300BC2:
    Push(c, c.esi);  // 00300BC2 push esi
    c.ecx = c.esp + 0xCu;  // 00300BC3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00300BCC);  // 00300BC7 call 0x0011EB50
    c.ebx = R32(c.esp + 0x10u);  // 00300BCC mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x8u;  // 00300BD0 lea ecx, [esp+0x08]
    Push(c, 0x1u);  // 00300BD4 push 0x01
    Push(c, c.ecx);  // 00300BD6 push ecx
    CallAt(c, 0x002FE3B0, 0x00300BDC);  // 00300BD7 call 0x002FE3B0
    c.esp = c.esp + 0x8u;  // 00300BDC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00300BDF lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00300BE8);  // 00300BE3 call 0x0011D640
    c.esi = Pop(c);  // 00300BE8 pop esi
    c.ebx = Pop(c);  // 00300BE9 pop ebx
    c.ecx = Pop(c);  // 00300BEA pop ecx
    return Ret(c);  // 00300BEB ret
}

// Actor_StartAnimBlend (00300E20): an entity handle and three anims: the actor's anim tree made when missing, the anims stored (+0x210, +0x214, +0x218), the second and third cleared and the first's goal weight set to 1; the blend fields reset and +0x204 set
void Actor_StartAnimBlend(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00300E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300F1A;  // 00300E30 jnl 0x00300F1A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300E36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300E3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300F1A;  // 00300E42 jnz 0x00300F1A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300E48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300F1A;  // 00300E51 jz 0x00300F1A
    Push(c, c.esi);  // 00300E57 push esi
    c.esi = R32(c.eax + 0x240u);  // 00300E58 mov esi, [eax+0x240]
    if (c.esi != 0) {  // 00300E60 jz 0x00300F19
        c.eax = R32(c.esi);  // 00300E66 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00300E68 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00300E70 jnz 0x00300E8A
            c.ecx = R32(0x987A90u);  // 00300E72 mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00300E78 push ecx
            Push(c, c.eax);  // 00300E79 push eax
            CallAt(c, 0x002C4A00, 0x00300E7F);  // 00300E7A call 0x002C4A00
            c.edx = R32(c.esi);  // 00300E7F mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00300E81 add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 00300E84 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00300E8A mov eax, [esi]
        c.edx = R32(c.esp + 0x10u);  // 00300E8C mov edx, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 00300E90 mov ecx, [esp+0x0C]
        Push(c, c.edi);  // 00300E94 push edi
        c.edi = R32(c.eax + 0x254u);  // 00300E95 mov edi, [eax+0x254]
        c.eax = R32(c.esp + 0x18u);  // 00300E9B mov eax, [esp+0x18]
        W32(c.esi + 0x218u, c.eax);  // 00300E9F mov [esi+0x218], eax
        c.eax = (c.edx & 0xFFFF);  // 00300EA5 movzx eax, dx
        Push(c, 0x0u);  // 00300EA8 push 0x00
        Push(c, c.eax);  // 00300EAA push eax
        Push(c, c.edi);  // 00300EAB push edi
        W32(c.esi + 0x210u, c.ecx);  // 00300EAC mov [esi+0x210], ecx
        W32(c.esi + 0x214u, c.edx);  // 00300EB2 mov [esi+0x214], edx
        CallAt(c, 0x002C3E60, 0x00300EBD);  // 00300EB8 call 0x002C3E60
        c.eax = uint32_t(R16(c.esi + 0x218u));  // 00300EBD movzx eax, word ptr [esi+0x218]
        Push(c, 0x0u);  // 00300EC4 push 0x00
        Push(c, c.eax);  // 00300EC6 push eax
        Push(c, c.edi);  // 00300EC7 push edi
        CallAt(c, 0x002C3E60, 0x00300ECD);  // 00300EC8 call 0x002C3E60
        c.eax = uint32_t(R16(c.esi + 0x210u));  // 00300ECD movzx eax, word ptr [esi+0x210]
        Push(c, 0x0u);  // 00300ED4 push 0x00
        Push(c, 0x0u);  // 00300ED6 push 0x00
        Push(c, 0x0u);  // 00300ED8 push 0x00
        Push(c, 0x3F800000u);  // 00300EDA push 0x3F800000
        Push(c, 0x0u);  // 00300EDF push 0x00
        Push(c, 0x3F800000u);  // 00300EE1 push 0x3F800000
        Push(c, c.edi);  // 00300EE6 push edi
        CallAt(c, 0x002CF090, 0x00300EEC);  // 00300EE7 call 0x002CF090
        c.xmm[0] = X86Xmm{};  // 00300EEC xorps xmm0, xmm0
        W32(c.esi + 0x220u, c.xmm[0].u[0]);  // 00300EEF movss [esi+0x220], xmm0
        W32(c.esi + 0x224u, c.xmm[0].u[0]);  // 00300EF7 movss [esi+0x224], xmm0
        c.ecx = R32(0x98540Cu);  // 00300EFF mov ecx, [0x0098540C]
        c.esp = c.esp + 0x34u;  // 00300F05 add esp, 0x34
        W32(c.esi + 0x21Cu, c.ecx);  // 00300F08 mov [esi+0x21C], ecx
        W32(c.esi + 0x204u, 0x1u);  // 00300F0E mov dword ptr [esi+0x204], 0x01
        c.edi = Pop(c);  // 00300F18 pop edi
    }
    c.esi = Pop(c);  // 00300F19 pop esi
loc_00300F1A:
    return Ret(c);  // 00300F1A ret
}

// Ent_SetAnimGoalWeight (00301650): an entity handle and an anim with weight and time: its anim tree (made for an actor when missing) given the goal weight (AnimTree_SetGoalWeight)
void Ent_SetAnimGoalWeight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003016EA;  // 00301660 jnl 0x003016EA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301666 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030166D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003016EA;  // 00301672 jnz 0x003016EA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301674 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003016EA;  // 0030167D jz 0x003016EA
    c.ecx = uint32_t(R8(c.eax));  // 0030167F movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301682 sub ecx, 0x0B
    if (ua != ub) {  // 00301685 jz 0x0030168C
        c.ecx = c.ecx - 0x2u;  // 00301687 sub ecx, 0x02
        goto loc_003016BA;  // 0030168A jmp 0x003016BA
    }
    Push(c, c.esi);  // 0030168C push esi
    c.esi = R32(c.eax + 0x240u);  // 0030168D mov esi, [eax+0x240]
    c.eax = R32(c.esi);  // 00301693 mov eax, [esi]
    c.ecx = R32(c.eax + 0x254u);  // 00301695 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 0030169D jnz 0x003016B7
        c.ecx = R32(0x987A90u);  // 0030169F mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 003016A5 push ecx
        Push(c, c.eax);  // 003016A6 push eax
        CallAt(c, 0x002C4A00, 0x003016AC);  // 003016A7 call 0x002C4A00
        c.edx = R32(c.esi);  // 003016AC mov edx, [esi]
        c.esp = c.esp + 0x8u;  // 003016AE add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 003016B1 mov [edx+0x254], eax
    }
    c.eax = R32(c.esi);  // 003016B7 mov eax, [esi]
    c.esi = Pop(c);  // 003016B9 pop esi
loc_003016BA:
    c.edx = uint32_t(R8(c.esp + 0x1Cu));  // 003016BA movzx edx, byte ptr [esp+0x1C]
    c.ecx = R32(c.eax + 0x254u);  // 003016BF mov ecx, [eax+0x254]
    c.eax = R32(c.esp + 0x8u);  // 003016C5 mov eax, [esp+0x08]
    Push(c, c.edx);  // 003016C9 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 003016CA mov edx, [esp+0x1C]
    Push(c, 0x0u);  // 003016CE push 0x00
    Push(c, c.eax);  // 003016D0 push eax
    c.eax = R32(c.esp + 0x20u);  // 003016D1 mov eax, [esp+0x20]
    Push(c, c.edx);  // 003016D5 push edx
    c.edx = R32(c.esp + 0x20u);  // 003016D6 mov edx, [esp+0x20]
    Push(c, c.eax);  // 003016DA push eax
    c.eax = uint32_t(R16(c.esp + 0x20u));  // 003016DB movzx eax, word ptr [esp+0x20]
    Push(c, c.edx);  // 003016E0 push edx
    Push(c, c.ecx);  // 003016E1 push ecx
    CallAt(c, 0x002CF090, 0x003016E7);  // 003016E2 call 0x002CF090
    c.esp = c.esp + 0x1Cu;  // 003016E7 add esp, 0x1C
loc_003016EA:
    return Ret(c);  // 003016EA ret
}

// Ent_SetAnimKnob (00301790): an entity handle and an anim with weight and time: for an actor its siblings' weights cleared and the anim's goal weight set
void Ent_SetAnimKnob(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301790 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301794 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301796 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030185D;  // 003017A0 jnl 0x0030185D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003017A6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003017AD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030185D;  // 003017B2 jnz 0x0030185D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003017B8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030185D;  // 003017C1 jz 0x0030185D
    c.ecx = uint32_t(R8(c.eax));  // 003017C7 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 003017CA sub ecx, 0x0B
    Push(c, c.ebx);  // 003017CD push ebx
    Push(c, c.esi);  // 003017CE push esi
    Push(c, c.edi);  // 003017CF push edi
    if (ua == ub) {  // 003017D0 jnz 0x003017FE
        c.esi = R32(c.eax + 0x240u);  // 003017D2 mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 003017D8 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 003017DA mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 003017E2 jnz 0x003017FC
            c.ecx = R32(0x987A90u);  // 003017E4 mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 003017EA push ecx
            Push(c, c.eax);  // 003017EB push eax
            CallAt(c, 0x002C4A00, 0x003017F1);  // 003017EC call 0x002C4A00
            c.edx = R32(c.esi);  // 003017F1 mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 003017F3 add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 003017F6 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 003017FC mov eax, [esi]
    }
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 003017FE movss xmm2, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00301804 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.esi = R32(c.eax + 0x254u);  // 0030180F mov esi, [eax+0x254]
    c.edi = uint32_t(R16(c.esp + 0x18u));  // 00301815 movzx edi, word ptr [esp+0x18]
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0030181A movss [esp+0x10], xmm2
    if (fa > fb) {  // 00301820 jbe 0x0030182B
        c.xmm[2] = X86Xmm{};  // 00301822 xorps xmm2, xmm2
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00301825 movss [esp+0x10], xmm2
    }
    c.ebx = R32(c.esp + 0x20u);  // 0030182B mov ebx, [esp+0x20]
    Push(c, c.ebx);  // 0030182F push ebx
    Push(c, c.edi);  // 00301830 push edi
    Push(c, c.esi);  // 00301831 push esi
    CallAt(c, 0x002C3BD0, 0x00301837);  // 00301832 call 0x002C3BD0
    c.ecx = uint32_t(R8(c.esp + 0x34u));  // 00301837 movzx ecx, byte ptr [esp+0x34]
    c.edx = R32(c.esp + 0x20u);  // 0030183C mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x30u);  // 00301840 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00301844 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00301845 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 00301849 push 0x00
    Push(c, c.edx);  // 0030184B push edx
    Push(c, c.eax);  // 0030184C push eax
    Push(c, c.ebx);  // 0030184D push ebx
    Push(c, c.ecx);  // 0030184E push ecx
    Push(c, c.esi);  // 0030184F push esi
    c.eax = c.edi;  // 00301850 mov eax, edi
    CallAt(c, 0x002CF090, 0x00301857);  // 00301852 call 0x002CF090
    c.esp = c.esp + 0x28u;  // 00301857 add esp, 0x28
    c.edi = Pop(c);  // 0030185A pop edi
    c.esi = Pop(c);  // 0030185B pop esi
    c.ebx = Pop(c);  // 0030185C pop ebx
loc_0030185D:
    return Ret(c);  // 0030185D ret
}

// Ent_StopScriptedAnim (00301BA0): an entity handle: the actor's state popped when scripted, the scripted anim (+0x3d4) weights cleared and the record freed
void Ent_StopScriptedAnim(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00301BA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301BA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301BA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301C73;  // 00301BB0 jnl 0x00301C73
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301BB6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301BBD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301C73;  // 00301BC2 jnz 0x00301C73
    Push(c, c.esi);  // 00301BC8 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301BC9 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00301C72;  // 00301BD2 jz 0x00301C72
    c.eax = R32(c.esi + 0x240u);  // 00301BD8 mov eax, [esi+0x240]
    if (c.eax == 0) goto loc_00301BF7;  // 00301BE0 jz 0x00301BF7
    c.ecx = R32(c.eax + 0xBCu);  // 00301BE2 mov ecx, [eax+0xBC]
    if (R32(c.eax + c.ecx * 4 + 0xA4u) != 0xAu) goto loc_00301BF7;  // 00301BF0 jnz 0x00301BF7
    CallAt(c, 0x002000E0, 0x00301BF7);  // 00301BF2 call 0x002000E0
loc_00301BF7:
    Push(c, c.edi);  // 00301BF7 push edi
    c.edi = R32(c.esi + 0x3D4u);  // 00301BF8 mov edi, [esi+0x3D4]
    if (c.edi != 0) {  // 00301C00 jz 0x00301C71
        if (uint32_t(R16(c.edi + 0x40u)) != 0x0u) {  // 00301C07 jz 0x00301C5E
            Push(c, c.ebx);  // 00301C09 push ebx
            c.eax = c.esi;  // 00301C0A mov eax, esi
            CallAt(c, 0x00252BD0, 0x00301C11);  // 00301C0C call 0x00252BD0
            c.edx = R32(c.esi + 0x2A4u);  // 00301C11 mov edx, [esi+0x2A4]
            Push(c, 0x0u);  // 00301C17 push 0x00
            Push(c, 0x0u);  // 00301C19 push 0x00
            Push(c, 0x0u);  // 00301C1B push 0x00
            Push(c, 0x3F800000u);  // 00301C1D push 0x3F800000
            c.edx = c.edx & 0xFEFFFFFFu;  // 00301C22 and edx, 0xFEFFFFFF
            c.ebx = c.eax;  // 00301C28 mov ebx, eax
            Push(c, 0x0u);  // 00301C2A push 0x00
            W32(c.esi + 0x2A4u, c.edx);  // 00301C2C mov [esi+0x2A4], edx
            c.eax = uint32_t(R16(c.edi + 0x40u));  // 00301C32 movzx eax, word ptr [edi+0x40]
            Push(c, 0x3F800000u);  // 00301C36 push 0x3F800000
            Push(c, c.ebx);  // 00301C3B push ebx
            CallAt(c, 0x002CF090, 0x00301C41);  // 00301C3C call 0x002CF090
            c.eax = uint32_t(R16(c.edi + 0x40u));  // 00301C41 movzx eax, word ptr [edi+0x40]
            Push(c, 0x0u);  // 00301C45 push 0x00
            Push(c, 0x0u);  // 00301C47 push 0x00
            Push(c, 0x0u);  // 00301C49 push 0x00
            Push(c, 0x3F800000u);  // 00301C4B push 0x3F800000
            Push(c, 0x0u);  // 00301C50 push 0x00
            Push(c, 0x0u);  // 00301C52 push 0x00
            Push(c, c.ebx);  // 00301C54 push ebx
            CallAt(c, 0x002CF090, 0x00301C5A);  // 00301C55 call 0x002CF090
            c.esp = c.esp + 0x38u;  // 00301C5A add esp, 0x38
            c.ebx = Pop(c);  // 00301C5D pop ebx
        }
        Push(c, c.edi);  // 00301C5E push edi
        CallAt(c, 0x000428D0, 0x00301C64);  // 00301C5F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00301C64 add esp, 0x04
        W32(c.esi + 0x3D4u, 0x0u);  // 00301C67 mov dword ptr [esi+0x3D4], 0x00
    }
    c.edi = Pop(c);  // 00301C71 pop edi
loc_00301C72:
    c.esi = Pop(c);  // 00301C72 pop esi
loc_00301C73:
    return Ret(c);  // 00301C73 ret
}

// NameMap_InsertHashed (00301DD0): a name's hash (String_HashNoCaseSigned) inserted with its value (NameMap_Insert); eax the hash, 0 for no name
void NameMap_InsertHashed(X86Context& c) {
    if (c.edi != 0) {  // 00301DD2 jz 0x00301DEB
        Push(c, c.esi);  // 00301DD4 push esi
        Push(c, c.edi);  // 00301DD5 push edi
        CallAt(c, 0x002F5470, 0x00301DDB);  // 00301DD6 call 0x002F5470
        c.esi = c.eax;  // 00301DDB mov esi, eax
        Push(c, c.edi);  // 00301DDD push edi
        Push(c, c.esi);  // 00301DDE push esi
        CallAt(c, 0x00300B30, 0x00301DE4);  // 00301DDF call 0x00300B30
        c.esp = c.esp + 0xCu;  // 00301DE4 add esp, 0x0C
        c.eax = c.esi;  // 00301DE7 mov eax, esi
        c.esi = Pop(c);  // 00301DE9 pop esi
        return Ret(c);  // 00301DEA ret
    }
    c.eax = 0u;  // 00301DEB xor eax, eax
    return Ret(c);  // 00301DED ret
}

// Ent_SwapModels (00301F60): two entity handles: their models (+0xdc) swapped when both are in the default memory context, bounds and +0x12c reset and both relinked (0x2d7fe0)
void Ent_SwapModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301F60 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00301F64 push esi
    c.eax = c.ecx;  // 00301F65 mov eax, ecx
    Push(c, c.edi);  // 00301F67 push edi
    c.eax = c.eax & 0xFFFu;  // 00301F68 and eax, 0xFFF
    c.edi = 0u;  // 00301F6D xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301F8B;  // 00301F74 jnl 0x00301F8B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301F76 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301F7D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301F8B;  // 00301F82 jnz 0x00301F8B
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00301F84 mov edi, [eax*8+0x97A968]
loc_00301F8B:
    c.ecx = R32(c.esp + 0x10u);  // 00301F8B mov ecx, [esp+0x10]
    c.eax = c.ecx;  // 00301F8F mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301F91 and eax, 0xFFF
    c.esi = 0u;  // 00301F96 xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301FB4;  // 00301F9D jnl 0x00301FB4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301F9F mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301FA6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301FB4;  // 00301FAB jnz 0x00301FB4
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301FAD mov esi, [eax*8+0x97A968]
loc_00301FB4:
    if (c.edi == 0) goto loc_0030204F;  // 00301FB6 jz 0x0030204F
    if (c.esi == 0) goto loc_0030204F;  // 00301FBE jz 0x0030204F
    c.eax = R32(c.edi + 0x220u);  // 00301FC4 mov eax, [edi+0x220]
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.edx = R32(0x95F638u);  // 00301FCD mov edx, [0x0095F638]
    if (ua == ub) {  // 00301FD3 jnz 0x00301FD8
        c.eax = R32(c.edx + 0x34u);  // 00301FD5 mov eax, [edx+0x34]
    }
    c.ecx = R32(c.esi + 0x220u);  // 00301FD8 mov ecx, [esi+0x220]
    if (c.ecx == 0xFFFFFFFFu) {  // 00301FE1 jnz 0x00301FE6
        c.ecx = R32(c.edx + 0x34u);  // 00301FE3 mov ecx, [edx+0x34]
    }
    if (c.eax != c.ecx) goto loc_0030204F;  // 00301FE8 jnz 0x0030204F
    c.ecx = R32(c.esi + 0xDCu);  // 00301FEA mov ecx, [esi+0xDC]
    c.eax = R32(c.edi + 0xDCu);  // 00301FF0 mov eax, [edi+0xDC]
    W32(c.edi + 0xDCu, c.ecx);  // 00301FF6 mov [edi+0xDC], ecx
    W32(c.esi + 0xDCu, c.eax);  // 00301FFC mov [esi+0xDC], eax
    c.edx = R32(c.edi + 0xDCu);  // 00302002 mov edx, [edi+0xDC]
    c.eax = c.edi + 0xF0u;  // 00302008 lea eax, [edi+0xF0]
    c.ecx = c.edi + 0xE0u;  // 0030200E lea ecx, [edi+0xE0]
    CallAt(c, 0x002B2790, 0x00302019);  // 00302014 call 0x002B2790
    c.edx = R32(c.esi + 0xDCu);  // 00302019 mov edx, [esi+0xDC]
    c.eax = c.esi + 0xF0u;  // 0030201F lea eax, [esi+0xF0]
    c.ecx = c.esi + 0xE0u;  // 00302025 lea ecx, [esi+0xE0]
    CallAt(c, 0x002B2790, 0x00302030);  // 0030202B call 0x002B2790
    c.xmm[0] = X86Xmm{};  // 00302030 xorps xmm0, xmm0
    W32(c.edi + 0x12Cu, c.xmm[0].u[0]);  // 00302033 movss [edi+0x12C], xmm0
    W32(c.esi + 0x12Cu, c.xmm[0].u[0]);  // 0030203B movss [esi+0x12C], xmm0
    CallAt(c, 0x002D7FE0, 0x00302048);  // 00302043 call 0x002D7FE0
    c.edi = c.esi;  // 00302048 mov edi, esi
    CallAt(c, 0x002D7FE0, 0x0030204F);  // 0030204A call 0x002D7FE0
loc_0030204F:
    c.edi = Pop(c);  // 0030204F pop edi
    c.esi = Pop(c);  // 00302050 pop esi
    return Ret(c);  // 00302051 ret
}

// Ent_LocalToWorld (00302060): an entity handle, a local offset and an out point: the offset turned by the entity's angles (AnglesToAxis) and added to its origin
void Ent_LocalToWorld(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00302060 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00302064 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302066 and eax, 0xFFF
    c.esp = c.esp - 0x30u;  // 0030206B sub esp, 0x30
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302187;  // 00302073 jnl 0x00302187
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302079 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302080 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302187;  // 00302085 jnz 0x00302187
    Push(c, c.ebx);  // 0030208B push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030208C mov ebx, [eax*8+0x97A968]
    if (c.ebx != 0) {  // 00302095 jz 0x00302186
        Push(c, c.esi);  // 0030209B push esi
        Push(c, c.edi);  // 0030209C push edi
        c.eax = c.esp + 0x18u;  // 0030209D lea eax, [esp+0x18]
        Push(c, c.eax);  // 003020A1 push eax
        c.ecx = c.ebx + 0x150u;  // 003020A2 lea ecx, [ebx+0x150]
        Push(c, c.ecx);  // 003020A8 push ecx
        c.esi = c.esp + 0x38u;  // 003020A9 lea esi, [esp+0x38]
        c.edi = c.esp + 0x14u;  // 003020AD lea edi, [esp+0x14]
        CallAt(c, 0x002A2AF0, 0x003020B6);  // 003020B1 call 0x002A2AF0
        c.eax = R32(c.esp + 0x4Cu);  // 003020B6 mov eax, [esp+0x4C]
        LoadSS(c, 3, R32(c.eax));  // 003020BA movss xmm3, dword ptr [eax]
        c.ecx = R32(c.esp + 0x50u);  // 003020BE mov ecx, [esp+0x50]
        c.xmm[2] = X86Xmm{};  // 003020C2 xorps xmm2, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x20u);  // 003020C5 mulss xmm3, [esp+0x20]
        LoadSS(c, 4, R32(c.esp + 0x38u));  // 003020CB movss xmm4, dword ptr [esp+0x38]
        c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.eax + 0x8u);  // 003020D1 mulss xmm4, [eax+0x08]
        c.xmm[0] = c.xmm[2];  // 003020D6 movaps xmm0, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 003020D9 subss xmm0, [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x4u);  // 003020DF mulss xmm0, [eax+0x04]
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];  // 003020E4 addss xmm3, xmm4
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 003020E8 addss xmm3, xmm0
        W32(c.ecx, c.xmm[3].u[0]);  // 003020EC movss [ecx], xmm3
        LoadSS(c, 0, R32(c.eax));  // 003020F0 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x24u);  // 003020F4 mulss xmm0, [esp+0x24]
        LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 003020FA movss xmm3, dword ptr [esp+0x3C]
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x8u);  // 00302100 mulss xmm3, [eax+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00302105 addss xmm0, xmm3
        c.xmm[1] = c.xmm[2];  // 00302109 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 0030210C subss xmm1, [esp+0x18]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);  // 00302112 mulss xmm1, [eax+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 00302117 subss xmm2, [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0030211D addss xmm0, xmm1
        LoadSS(c, 1, R32(c.esp + 0x40u));  // 00302121 movss xmm1, dword ptr [esp+0x40]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00302127 movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(c.eax));  // 0030212C movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x28u);  // 00302130 mulss xmm0, [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);  // 00302136 mulss xmm1, [eax+0x08]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);  // 0030213B mulss xmm2, [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00302140 addss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00302144 addss xmm0, xmm2
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00302148 movss [ecx+0x08], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x140u));  // 0030214D movss xmm0, dword ptr [ebx+0x140]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);  // 00302155 addss xmm0, [ecx]
        W32(c.ecx, c.xmm[0].u[0]);  // 00302159 movss [ecx], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x144u));  // 0030215D movss xmm0, dword ptr [ebx+0x144]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);  // 00302165 addss xmm0, [ecx+0x04]
        c.esp = c.esp + 0x8u;  // 0030216A add esp, 0x08
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0030216D movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(c.ebx + 0x148u));  // 00302172 movss xmm0, dword ptr [ebx+0x148]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);  // 0030217A addss xmm0, [ecx+0x08]
        c.edi = Pop(c);  // 0030217F pop edi
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00302180 movss [ecx+0x08], xmm0
        c.esi = Pop(c);  // 00302185 pop esi
    }
    c.ebx = Pop(c);  // 00302186 pop ebx
loc_00302187:
    c.esp = c.esp + 0x30u;  // 00302187 add esp, 0x30
    return Ret(c);  // 0030218A ret
}

// HudElem_SetShaderTimer9 (00302190): HudElem_SetShaderTimer with kind 9
void HudElem_SetShaderTimer9(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00302190 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 00302194 mov eax, [eax]
    if (c.eax != 0) {  // 00302198 jz 0x0030219F
        c.eax = c.eax + 0x6u;  // 0030219A add eax, 0x06
        goto loc_003021A1;  // 0030219D jmp 0x003021A1
    }
    c.eax = 0u;  // 0030219F xor eax, eax
loc_003021A1:
    c.ecx = R32(c.esp + 0x18u);  // 003021A1 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 003021A5 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 003021A9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 003021AA mov ecx, [esp+0x10]
    Push(c, c.edx);  // 003021AE push edx
    c.edx = R32(c.esp + 0x10u);  // 003021AF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 003021B3 push ecx
    Push(c, c.edx);  // 003021B4 push edx
    Push(c, c.eax);  // 003021B5 push eax
    c.eax = R32(c.esp + 0x18u);  // 003021B6 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 003021BA mov eax, [eax]
    Push(c, 0x9u);  // 003021BC push 0x09
    CallAt(c, 0x00301D30, 0x003021C3);  // 003021BE call 0x00301D30
    c.esp = c.esp + 0x18u;  // 003021C3 add esp, 0x18
    return Ret(c);  // 003021C6 ret
}

// HudElem_SetShaderTimer8 (003021D0): HudElem_SetShaderTimer with kind 8
void HudElem_SetShaderTimer8(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 003021D0 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 003021D4 mov eax, [eax]
    if (c.eax != 0) {  // 003021D8 jz 0x003021DF
        c.eax = c.eax + 0x6u;  // 003021DA add eax, 0x06
        goto loc_003021E1;  // 003021DD jmp 0x003021E1
    }
    c.eax = 0u;  // 003021DF xor eax, eax
loc_003021E1:
    c.ecx = R32(c.esp + 0x18u);  // 003021E1 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 003021E5 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 003021E9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 003021EA mov ecx, [esp+0x10]
    Push(c, c.edx);  // 003021EE push edx
    c.edx = R32(c.esp + 0x10u);  // 003021EF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 003021F3 push ecx
    Push(c, c.edx);  // 003021F4 push edx
    Push(c, c.eax);  // 003021F5 push eax
    c.eax = R32(c.esp + 0x18u);  // 003021F6 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 003021FA mov eax, [eax]
    Push(c, 0x8u);  // 003021FC push 0x08
    CallAt(c, 0x00301D30, 0x00302203);  // 003021FE call 0x00301D30
    c.esp = c.esp + 0x18u;  // 00302203 add esp, 0x18
    return Ret(c);  // 00302206 ret
}

// Model_GetBoneCountByName (003022E0): a model name: its model (0x241f40) and XModel_GetBoneCount (jumped to)
void Model_GetBoneCountByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003022E0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 003022E4 mov eax, [eax]
    if (c.eax != 0) {  // 003022E8 jz 0x003022EF
        c.eax = c.eax + 0x6u;  // 003022EA add eax, 0x06
        goto loc_003022F1;  // 003022ED jmp 0x003022F1
    }
    c.eax = 0u;  // 003022EF xor eax, eax
loc_003022F1:
    c.ecx = R32(0x95F638u);  // 003022F1 mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + 0x34u);  // 003022F7 mov edx, [ecx+0x34]
    Push(c, c.edx);  // 003022FA push edx
    c.edx = R32(0x95F6ACu);  // 003022FB mov edx, [0x0095F6AC]
    c.ecx = c.esp + 0x8u;  // 00302301 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00302305 push ecx
    Push(c, c.edx);  // 00302306 push edx
    CallAt(c, 0x00241F40, 0x0030230C);  // 00302307 call 0x00241F40
    c.eax = R32(c.esp + 0x4u);  // 0030230C mov eax, [esp+0x04]
    W32(c.esp + 0x4u, c.eax);  // 00302310 mov [esp+0x04], eax
    return Jump(c, 0x0023B1E0);  // 00302314 jmp 0x0023B1E0
}

// ScriptEnt_SetSolid (003026C0): an entity handle: a script entity's flag 0x2 of +0x10 cleared, +0x134 set to 1 and relinked; a message for another entity
void ScriptEnt_SetSolid(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003026C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003026C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003026C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030273B;  // 003026D0 jnl 0x0030273B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003026D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003026D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030273B;  // 003026DE jnz 0x0030273B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003026E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030273B;  // 003026E9 jz 0x0030273B
    c.edx = R32(0x97A784u);  // 003026EB mov edx, [0x0097A784]
    c.ecx = R32(c.eax + 0x260u);  // 003026F1 mov ecx, [eax+0x260]
    ua = c.ecx; ub = c.edx;
    c.edx = R32(0x97A78Cu);  // 003026F9 mov edx, [0x0097A78C]
    Push(c, c.edi);  // 003026FF push edi
    if (ua == ub) goto loc_0030271C;  // 00302700 jz 0x0030271C
    if (c.ecx == R32(0x97A788u)) goto loc_0030271C;  // 00302708 jz 0x0030271C
    if (c.ecx == c.edx) goto loc_0030273A;  // 0030270C jz 0x0030273A
    c.edi = Pop(c);  // 0030270E pop edi
    W32(c.esp + 0x4u, 0x831E60u);  // 0030270F mov dword ptr [esp+0x04], 0x831E60
    return Jump(c, 0x002A93D0);  // 00302717 jmp 0x002A93D0
loc_0030271C:
    if (c.ecx == c.edx) goto loc_0030273A;  // 0030271E jz 0x0030273A
    c.ecx = R32(c.eax + 0x10u);  // 00302720 mov ecx, [eax+0x10]
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 00302723 and ecx, 0xFFFFFFFD
    c.edi = c.eax;  // 00302726 mov edi, eax
    W32(c.eax + 0x134u, 0x1u);  // 00302728 mov dword ptr [eax+0x134], 0x01
    W32(c.eax + 0x10u, c.ecx);  // 00302732 mov [eax+0x10], ecx
    CallAt(c, 0x002D7FE0, 0x0030273A);  // 00302735 call 0x002D7FE0
loc_0030273A:
    c.edi = Pop(c);  // 0030273A pop edi
loc_0030273B:
    return Ret(c);  // 0030273B ret
}

// Ent_SetDefaultBounds (003028D0): an entity handle: an entity passing its checks given the default bounds (0x98a550, 0x98a560), flag 0x10, contents 0x8000 and relinked
void Ent_SetDefaultBounds(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003028D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003028D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003028D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003029A9;  // 003028E0 jnl 0x003029A9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003028E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003028ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003029A9;  // 003028F2 jnz 0x003029A9
    Push(c, c.edi);  // 003028F8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003028F9 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003029A8;  // 00302902 jz 0x003029A8
    if (uint32_t(R8(c.edi)) != 0x7u) goto loc_003029A8;  // 0030290B jnz 0x003029A8
    if ((R32(c.edi + 0x2A4u) & 0x20000u) == 0) goto loc_003029A8;  // 0030291B jz 0x003029A8
    c.edx = R32(c.edi + 0xD4u);  // 00302921 mov edx, [edi+0xD4]
    c.ecx = R32(c.edi + 0x10u);  // 00302927 mov ecx, [edi+0x10]
    c.edx = c.edx & 0xFFFFFFE7u;  // 0030292A and edx, 0xFFFFFFE7
    W32(c.edi + 0xD4u, c.edx);  // 0030292D mov [edi+0xD4], edx
    c.ecx = c.ecx | 0x10u;  // 00302933 or ecx, 0x10
    W32(c.edi + 0x10u, c.ecx);  // 00302936 mov [edi+0x10], ecx
    LoadSS(c, 0, R32(0x98A560u));  // 00302939 movss xmm0, dword ptr [0x0098A560]
    W32(c.edi + 0xE0u, c.xmm[0].u[0]);  // 00302941 movss [edi+0xE0], xmm0
    LoadSS(c, 0, R32(0x98A564u));  // 00302949 movss xmm0, dword ptr [0x0098A564]
    W32(c.edi + 0xE4u, c.xmm[0].u[0]);  // 00302951 movss [edi+0xE4], xmm0
    LoadSS(c, 0, R32(0x98A568u));  // 00302959 movss xmm0, dword ptr [0x0098A568]
    W32(c.edi + 0xE8u, c.xmm[0].u[0]);  // 00302961 movss [edi+0xE8], xmm0
    LoadSS(c, 0, R32(0x98A550u));  // 00302969 movss xmm0, dword ptr [0x0098A550]
    W32(c.edi + 0xF0u, c.xmm[0].u[0]);  // 00302971 movss [edi+0xF0], xmm0
    LoadSS(c, 0, R32(0x98A554u));  // 00302979 movss xmm0, dword ptr [0x0098A554]
    W32(c.edi + 0xF4u, c.xmm[0].u[0]);  // 00302981 movss [edi+0xF4], xmm0
    LoadSS(c, 0, R32(0x98A558u));  // 00302989 movss xmm0, dword ptr [0x0098A558]
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);  // 00302991 movss [edi+0xF8], xmm0
    W32(c.edi + 0x134u, R32(c.edi + 0x134u) | 0x8000u);  // 00302999 or dword ptr [edi+0x134], 0x8000
    CallAt(c, 0x002D7FE0, 0x003029A8);  // 003029A3 call 0x002D7FE0
loc_003029A8:
    c.edi = Pop(c);  // 003029A8 pop edi
loc_003029A9:
    return Ret(c);  // 003029A9 ret
}

// Ent_SetContents (003029B0): an entity handle and contents: +0x134 set and the entity relinked; eax the old contents, 0 for a bad handle
void Ent_SetContents(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003029B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003029B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003029B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003029DB;  // 003029C0 jnl 0x003029DB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003029C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003029C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003029DB;  // 003029CE jnz 0x003029DB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003029D0 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_003029DE;  // 003029D9 jnz 0x003029DE
loc_003029DB:
    c.eax = 0u;  // 003029DB xor eax, eax
    return Ret(c);  // 003029DD ret
loc_003029DE:
    c.ecx = R32(c.esp + 0x8u);  // 003029DE mov ecx, [esp+0x08]
    Push(c, c.esi);  // 003029E2 push esi
    c.esi = R32(c.eax + 0x134u);  // 003029E3 mov esi, [eax+0x134]
    Push(c, c.edi);  // 003029E9 push edi
    c.edi = c.eax;  // 003029EA mov edi, eax
    W32(c.eax + 0x134u, c.ecx);  // 003029EC mov [eax+0x134], ecx
    CallAt(c, 0x002D7FE0, 0x003029F7);  // 003029F2 call 0x002D7FE0
    c.edi = Pop(c);  // 003029F7 pop edi
    c.eax = c.esi;  // 003029F8 mov eax, esi
    c.esi = Pop(c);  // 003029FA pop esi
    return Ret(c);  // 003029FB ret
}

// Scr_ActorAdvanceAnimTime (00302BE0): an entity handle: the actor's model's anim trees advanced by the frame time (0x8dda9c times 0x83eb4c); al whether there was a model
void Scr_ActorAdvanceAnimTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00302BE0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00302BE1 mov ebx, [esp+0x08]
    c.eax = c.ebx;  // 00302BE5 mov eax, ebx
    c.eax = c.eax & 0xFFFu;  // 00302BE7 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00302BF1 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302C19;  // 00302BF2 jnl 0x00302C19
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302BF4 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ebx;  // 00302BFB mov ecx, ebx
    c.ecx = c.ecx >> 12u;  // 00302BFD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302C19;  // 00302C02 jnz 0x00302C19
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302C04 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302C19;  // 00302C0D jz 0x00302C19
    c.edi = R32(c.eax + 0x240u);  // 00302C0F mov edi, [eax+0x240]
    if (c.edi != 0) goto loc_00302C1E;  // 00302C17 jnz 0x00302C1E
loc_00302C19:
    c.edi = Pop(c);  // 00302C19 pop edi
    SetLow8(c.eax, 0u);  // 00302C1A xor al, al
    c.ebx = Pop(c);  // 00302C1C pop ebx
    return Ret(c);  // 00302C1D ret
loc_00302C1E:
    c.eax = R32(c.edi);  // 00302C1E mov eax, [edi]
    c.eax = R32(c.eax + 0x22Cu);  // 00302C20 mov eax, [eax+0x22C]
    ua = c.eax;
    Push(c, c.esi);  // 00302C28 push esi
    if (ua != 0) {  // 00302C29 jz 0x00302C4E
        c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00302C2B cvtsi2ss xmm0, [0x008DDA9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00302C33 mulss xmm0, [0x0083EB4C]
        Push(c, 0x0u);  // 00302C3B push 0x00
        Push(c, c.ecx);  // 00302C3D push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00302C3E movss [esp], xmm0
        Push(c, c.eax);  // 00302C43 push eax
        c.esi = 0u;  // 00302C44 xor esi, esi
        CallAt(c, 0x002D7F20, 0x00302C4B);  // 00302C46 call 0x002D7F20
        c.esp = c.esp + 0xCu;  // 00302C4B add esp, 0x0C
    }
    c.edi = R32(c.edi);  // 00302C4E mov edi, [edi]
    c.eax = R32(c.edi + 0x22Cu);  // 00302C50 mov eax, [edi+0x22C]
    if (c.eax == 0) {  // 00302C58 jnz 0x00302C60
        c.esi = Pop(c);  // 00302C5A pop esi
        c.edi = Pop(c);  // 00302C5B pop edi
        SetLow8(c.eax, 0u);  // 00302C5C xor al, al
        c.ebx = Pop(c);  // 00302C5E pop ebx
        return Ret(c);  // 00302C5F ret
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 00302C60 cvtsi2ss xmm0, [0x008DDA9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00302C68 mulss xmm0, [0x0083EB4C]
    SetLow8(c.edx, (c.ebx != 0) ? 1u : 0u);  // 00302C72 setnz dl
    c.esi = 0u;  // 00302C75 xor esi, esi
    Push(c, c.edx);  // 00302C77 push edx
    Push(c, c.ecx);  // 00302C78 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00302C79 movss [esp], xmm0
    Push(c, c.eax);  // 00302C7E push eax
    CallAt(c, 0x002D7F20, 0x00302C84);  // 00302C7F call 0x002D7F20
    c.esp = c.esp + 0xCu;  // 00302C84 add esp, 0x0C
    c.esi = Pop(c);  // 00302C87 pop esi
    c.edi = Pop(c);  // 00302C88 pop edi
    c.ebx = Pop(c);  // 00302C89 pop ebx
    return Ret(c);  // 00302C8A ret
}

// ScriptEnt_MoveAxis (00303080): ecx an entity handle: a script entity moved (Mover_SetupMove) along one axis by a distance over a time; a message for another entity
void ScriptEnt_MoveAxis(X86Context& c) {
    Push(c, c.ebp);  // 00303080 push ebp
    c.ebp = c.esp;  // 00303081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00303083 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00303086 sub esp, 0x10
    c.eax = c.ecx;  // 00303089 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030308B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303149;  // 00303095 jnl 0x00303149
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030309B mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003030A2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303149;  // 003030A7 jnz 0x00303149
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003030AD mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303149;  // 003030B6 jz 0x00303149
    c.ecx = R32(c.eax + 0x260u);  // 003030BC mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_003030EB;  // 003030C8 jz 0x003030EB
    if (c.ecx == R32(0x97A788u)) goto loc_003030EB;  // 003030D0 jz 0x003030EB
    if (c.ecx == R32(0x97A78Cu)) goto loc_003030EB;  // 003030D8 jz 0x003030EB
    Push(c, 0x831E60u);  // 003030DA push 0x831E60
    CallAt(c, 0x002A93D0, 0x003030E4);  // 003030DF call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 003030E4 add esp, 0x04
    c.esp = c.ebp;  // 003030E7 mov esp, ebp
    c.ebp = Pop(c);  // 003030E9 pop ebp
    return Ret(c);  // 003030EA ret
loc_003030EB:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00303149;  // 003030F2 jnz 0x00303149
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 003030F4 movss xmm0, dword ptr [eax+0x140]
    c.ecx = R32(c.ebp + 0x8u);  // 003030FC mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0x14u);  // 003030FF mov edx, [ebp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00303102 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 00303107 movss xmm0, dword ptr [eax+0x144]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0030310F movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00303115 movss xmm0, dword ptr [eax+0x148]
    c.ecx = c.esp + c.ecx * 4;  // 0030311D lea ecx, [esp+ecx*4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303120 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00303126 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0xCu);  // 0030312A addss xmm0, [ebp+0x0C]
    W32(c.ecx, c.xmm[0].u[0]);  // 0030312F movss [ecx], xmm0
    c.ecx = R32(c.ebp + 0x18u);  // 00303133 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00303136 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00303137 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 0030313A push edx
    Push(c, c.ecx);  // 0030313B push ecx
    c.edx = c.esp + 0xCu;  // 0030313C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00303140 push edx
    CallAt(c, 0x00302870, 0x00303146);  // 00303141 call 0x00302870
    c.esp = c.esp + 0x10u;  // 00303146 add esp, 0x10
loc_00303149:
    c.esp = c.ebp;  // 00303149 mov esp, ebp
    c.ebp = Pop(c);  // 0030314B pop ebp
    return Ret(c);  // 0030314C ret
}

// Ent_AttachTo (00303150): two entity handles: the first attached to the second (0x2df740, no tag) and then 0x2e3f10
void Ent_AttachTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303150 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303154 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303156 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003031C7;  // 00303160 jnl 0x003031C7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303162 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303169 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003031C7;  // 0030316E jnz 0x003031C7
    Push(c, c.esi);  // 00303170 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00303171 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003031C6;  // 0030317A jz 0x003031C6
    c.ecx = R32(c.esp + 0xCu);  // 0030317C mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00303180 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303182 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003031C6;  // 0030318C jnl 0x003031C6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030318E mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303195 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003031C6;  // 0030319A jnz 0x003031C6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030319C mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003031C6;  // 003031A5 jz 0x003031C6
    Push(c, 0x0u);  // 003031A7 push 0x00
    Push(c, 0x82DFEBu);  // 003031A9 push 0x82DFEB
    Push(c, c.esi);  // 003031AE push esi
    CallAt(c, 0x002DF740, 0x003031B4);  // 003031AF call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003031B4 add esp, 0x0C
    if (c.eax == 0) goto loc_003031C6;  // 003031B9 jz 0x003031C6
    Push(c, 0x0u);  // 003031BB push 0x00
    Push(c, c.esi);  // 003031BD push esi
    CallAt(c, 0x002E3F10, 0x003031C3);  // 003031BE call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003031C3 add esp, 0x08
loc_003031C6:
    c.esi = Pop(c);  // 003031C6 pop esi
loc_003031C7:
    return Ret(c);  // 003031C7 ret
}

// Ent_AttachToTag (003031D0): two entity handles and a tag name: the same with the tag
void Ent_AttachToTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003031D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003031D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003031D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303254;  // 003031E0 jnl 0x00303254
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003031E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003031E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303254;  // 003031EE jnz 0x00303254
    Push(c, c.esi);  // 003031F0 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 003031F1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00303253;  // 003031FA jz 0x00303253
    c.ecx = R32(c.esp + 0xCu);  // 003031FC mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00303200 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303202 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303253;  // 0030320C jnl 0x00303253
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030320E mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303215 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303253;  // 0030321A jnz 0x00303253
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030321C mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303253;  // 00303225 jz 0x00303253
    c.ecx = R32(c.esp + 0x10u);  // 00303227 mov ecx, [esp+0x10]
    c.ecx = R32(c.ecx);  // 0030322B mov ecx, [ecx]
    if (c.ecx != 0) {  // 0030322F jz 0x00303236
        c.ecx = c.ecx + 0x6u;  // 00303231 add ecx, 0x06
        goto loc_00303238;  // 00303234 jmp 0x00303238
    }
    c.ecx = 0u;  // 00303236 xor ecx, ecx
loc_00303238:
    Push(c, 0x0u);  // 00303238 push 0x00
    Push(c, c.ecx);  // 0030323A push ecx
    Push(c, c.esi);  // 0030323B push esi
    CallAt(c, 0x002DF740, 0x00303241);  // 0030323C call 0x002DF740
    c.esp = c.esp + 0xCu;  // 00303241 add esp, 0x0C
    if (c.eax == 0) goto loc_00303253;  // 00303246 jz 0x00303253
    Push(c, 0x0u);  // 00303248 push 0x00
    Push(c, c.esi);  // 0030324A push esi
    CallAt(c, 0x002E3F10, 0x00303250);  // 0030324B call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 00303250 add esp, 0x08
loc_00303253:
    c.esi = Pop(c);  // 00303253 pop esi
loc_00303254:
    return Ret(c);  // 00303254 ret
}

}  // namespace decomp

DECOMP_FUNC(002FB4E0) { decomp::HudElem_ClearByRef(ctx); }
DECOMP_FUNC(002FB5A0) { decomp::Ent_GetMemContext(ctx); }
DECOMP_FUNC(002FB620) { decomp::Weapon_GetClassName(ctx); }
DECOMP_FUNC(002FB680) { decomp::Weapon_GetField6D8(ctx); }
DECOMP_FUNC(002FB6C0) { decomp::Weapon_GetField6D4(ctx); }
DECOMP_FUNC(002FB700) { decomp::Weapon_GetAmmoTableValue(ctx); }
DECOMP_FUNC(002FB750) { decomp::Weapon_GetTimeSeconds(ctx); }
DECOMP_FUNC(002FB7A0) { decomp::Level_ChangeMap(ctx); }
DECOMP_FUNC(002FB7F0) { decomp::Level_ChangeMapDelayed(ctx); }
DECOMP_FUNC(002FB890) { decomp::Level_EndMission(ctx); }
DECOMP_FUNC(002FB970) { decomp::Player_GetNameByNumber(ctx); }
DECOMP_FUNC(002FBA20) { decomp::Player_GetNameByNumber2(ctx); }
DECOMP_FUNC(002FBBA0) { decomp::ScrEvent_QueueFloat(ctx); }
DECOMP_FUNC(002FBCD0) { decomp::ScrEvent_QueueString(ctx); }
DECOMP_FUNC(002FBF20) { decomp::Scr_DebugLine(ctx); }
DECOMP_FUNC(002FBF80) { decomp::Scr_DebugPrint3D(ctx); }
DECOMP_FUNC(002FBFF0) { decomp::ScrNotifyMap_EraseKey(ctx); }
DECOMP_FUNC(002FC110) { decomp::ScrEntWait_Think(ctx); }
DECOMP_FUNC(002FC340) { decomp::ScrHandles_Free(ctx); }
DECOMP_FUNC(002FC360) { decomp::ScrHandles_FreeOf(ctx); }
DECOMP_FUNC(002FC380) { decomp::ScrHandles_Alloc(ctx); }
DECOMP_FUNC(002FC400) { decomp::ScrThread_LinkWaiter(ctx); }
DECOMP_FUNC(002FC5F0) { decomp::ScrThread_Init(ctx); }
DECOMP_FUNC(002FC640) { decomp::AnimTree_FreeAllNotetracks(ctx); }
DECOMP_FUNC(002FC710) { decomp::Objective_ToggleRing(ctx); }
DECOMP_FUNC(002FC7F0) { decomp::Objective_SetOrigin(ctx); }
DECOMP_FUNC(002FC8A0) { decomp::Objective_Delete(ctx); }
DECOMP_FUNC(002FC9D0) { decomp::Scr_SetReverb(ctx); }
DECOMP_FUNC(002FCA10) { decomp::Cmd_Noclip(ctx); }
DECOMP_FUNC(002FCA80) { decomp::Scr_ClosePopup(ctx); }
DECOMP_FUNC(002FCA90) { decomp::Player_IsField60Set(ctx); }
DECOMP_FUNC(002FCAE0) { decomp::Player_Call24EBF0(ctx); }
DECOMP_FUNC(002FCB20) { decomp::Player_Teleport(ctx); }
DECOMP_FUNC(002FCB60) { decomp::Player_GiveMaxAmmo(ctx); }
DECOMP_FUNC(002FCC20) { decomp::Player_GiveClipAmmo(ctx); }
DECOMP_FUNC(002FCE80) { decomp::Actor_GetTeamString(ctx); }
DECOMP_FUNC(002FCED0) { decomp::Actor_GetTeamString2(ctx); }
DECOMP_FUNC(002FCF20) { decomp::Actor_StartReacquire(ctx); }
DECOMP_FUNC(002FD1E0) { decomp::Scr_ShakeRumble(ctx); }
DECOMP_FUNC(002FD2D0) { decomp::Scr_ShakeRumbleNamed(ctx); }
DECOMP_FUNC(002FD3A0) { decomp::Hud_SetComponentColor(ctx); }
DECOMP_FUNC(002FD4D0) { decomp::Ent_SetRefFlagEF(ctx); }
DECOMP_FUNC(002FD570) { decomp::Scr_LoadAnimTreeFromCvars(ctx); }
DECOMP_FUNC(002FD630) { decomp::FX_IsActive(ctx); }
DECOMP_FUNC(002FD680) { decomp::Ent_SetField428FromString(ctx); }
DECOMP_FUNC(002FD770) { decomp::HudElem_SetTimer7(ctx); }
DECOMP_FUNC(002FD790) { decomp::HudElem_SetTimer6(ctx); }
DECOMP_FUNC(002FD7B0) { decomp::HudElem_SetTimer5(ctx); }
DECOMP_FUNC(002FD820) { decomp::HudElem_SetTimer4(ctx); }
DECOMP_FUNC(002FD890) { decomp::Thunk_24D940(ctx); }
DECOMP_FUNC(002FD8A0) { decomp::Config_SetFloat9(ctx); }
DECOMP_FUNC(002FD8C0) { decomp::Key_GetBindingNames(ctx); }
DECOMP_FUNC(002FD970) { decomp::DynArray_AssignRange(ctx); }
DECOMP_FUNC(002FDA60) { decomp::Cvar_GetValueByName(ctx); }
DECOMP_FUNC(002FDED0) { decomp::Scr_SendCommand(ctx); }
DECOMP_FUNC(002FDEF0) { decomp::ScrNotifyMap_EraseName(ctx); }
DECOMP_FUNC(002FEB50) { decomp::Scr_SetLocalizedInt(ctx); }
DECOMP_FUNC(002FEE50) { decomp::Scr_SetStringByName(ctx); }
DECOMP_FUNC(002FEEA0) { decomp::Scr_SetLocalizedInt2(ctx); }
DECOMP_FUNC(002FEF50) { decomp::Scr_SetEmptyString(ctx); }
DECOMP_FUNC(002FF060) { decomp::Ent_SetHintString(ctx); }
DECOMP_FUNC(002FF320) { decomp::Ent_UseBy(ctx); }
DECOMP_FUNC(002FF590) { decomp::Thunk_FreeAllCorpses(ctx); }
DECOMP_FUNC(002FF5A0) { decomp::Scr_SpawnTracer(ctx); }
DECOMP_FUNC(002FF760) { decomp::Scr_GetPlayerNumbers(ctx); }
DECOMP_FUNC(002FF850) { decomp::Cvar_SetFloatValue(ctx); }
DECOMP_FUNC(002FF9C0) { decomp::Scr_SendGameMessageBold(ctx); }
DECOMP_FUNC(002FFA10) { decomp::Scr_SendGameMessage(ctx); }
DECOMP_FUNC(002FFB50) { decomp::Scr_Call2FE3B0Off(ctx); }
DECOMP_FUNC(002FFB70) { decomp::Scr_Call2FE3B0On(ctx); }
DECOMP_FUNC(002FFB90) { decomp::Scr_PlayLocalSound(ctx); }
DECOMP_FUNC(002FFCB0) { decomp::Actor_GetLookYaw(ctx); }
DECOMP_FUNC(002FFFA0) { decomp::Actor_SetGoalPosAndYaw(ctx); }
DECOMP_FUNC(00300320) { decomp::Ent_DebugDrawAnimTrees(ctx); }
DECOMP_FUNC(00300360) { decomp::Scr_StartSubtitle(ctx); }
DECOMP_FUNC(00300530) { decomp::Ent_AddAnimRef(ctx); }
DECOMP_FUNC(003006D0) { decomp::Sound_UnloadBankByName(ctx); }
DECOMP_FUNC(00300710) { decomp::Sound_LoadBankByName(ctx); }
DECOMP_FUNC(00300750) { decomp::Scr_PlayAmbient(ctx); }
DECOMP_FUNC(00300BA0) { decomp::Scr_Call2FE3B0ByName(ctx); }
DECOMP_FUNC(00300E20) { decomp::Actor_StartAnimBlend(ctx); }
DECOMP_FUNC(00301650) { decomp::Ent_SetAnimGoalWeight(ctx); }
DECOMP_FUNC(00301790) { decomp::Ent_SetAnimKnob(ctx); }
DECOMP_FUNC(00301BA0) { decomp::Ent_StopScriptedAnim(ctx); }
DECOMP_FUNC(00301DD0) { decomp::NameMap_InsertHashed(ctx); }
DECOMP_FUNC(00301F60) { decomp::Ent_SwapModels(ctx); }
DECOMP_FUNC(00302060) { decomp::Ent_LocalToWorld(ctx); }
DECOMP_FUNC(00302190) { decomp::HudElem_SetShaderTimer9(ctx); }
DECOMP_FUNC(003021D0) { decomp::HudElem_SetShaderTimer8(ctx); }
DECOMP_FUNC(003022E0) { decomp::Model_GetBoneCountByName(ctx); }
DECOMP_FUNC(003026C0) { decomp::ScriptEnt_SetSolid(ctx); }
DECOMP_FUNC(003028D0) { decomp::Ent_SetDefaultBounds(ctx); }
DECOMP_FUNC(003029B0) { decomp::Ent_SetContents(ctx); }
DECOMP_FUNC(00302BE0) { decomp::Scr_ActorAdvanceAnimTime(ctx); }
DECOMP_FUNC(00303080) { decomp::ScriptEnt_MoveAxis(ctx); }
DECOMP_FUNC(00303150) { decomp::Ent_AttachTo(ctx); }
DECOMP_FUNC(003031D0) { decomp::Ent_AttachToTag(ctx); }
