// script / GELA mission section, agent 2 round 33: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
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

// BroLvl_gela_Wait_MusicStop (005B8660): calls Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay; in an SEH frame, its script strings released
void BroLvl_gela_Wait_MusicStop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B8660 push 0xFFFFFFFF
    Push(c, 0x34E9BEu);  // 005B8662 push 0x34E9BE
    c.eax = R32(c.fs_base);  // 005B8667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B866D push eax
    W32(c.fs_base, c.esp);  // 005B866E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B8675 push ecx
    Push(c, 0x42380000u);  // 005B8676 push 0x42380000
    CallAt(c, 0x0011E4F0, 0x005B8680);  // 005B867B call 0x0011E4F0
    Push(c, 0x0u);  // 005B8680 push 0x00
    CallAt(c, R32(0x92230Cu), 0x005B8688);  // 005B8682 call [0x0092230C]
    Push(c, 0x3E800000u);  // 005B8688 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005B8692);  // 005B868D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B8692 add esp, 0x0C
    Push(c, 0x8087A4u);  // 005B8695 push 0x8087A4
    c.ecx = c.esp + 0x4u;  // 005B869A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005B86A3);  // 005B869E call 0x0011EB50
    c.eax = c.esp;  // 005B86A3 lea eax, [esp]
    Push(c, c.eax);  // 005B86A6 push eax
    W32(c.esp + 0x10u, 0x0u);  // 005B86A7 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x005B86B5);  // 005B86AF call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005B86B5 add esp, 0x04
    c.ecx = c.esp;  // 005B86B8 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B86BB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B86C8);  // 005B86C3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B86C8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B86CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B86D3 add esp, 0x10
    return Ret(c);  // 005B86D6 ret
}

// BroLvl_gela_FindZone_GameApi_SetFloat34AndBump (005BD860): calls the script interface's GScr_FindZone, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObjectNoFlag; in an SEH frame, its script strings released
void BroLvl_gela_FindZone_GameApi_SetFloat34AndBump(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005BD860 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BD866 push 0xFFFFFFFF
    Push(c, 0x34EEC1u);  // 005BD868 push 0x34EEC1
    Push(c, c.eax);  // 005BD86D push eax
    W32(c.fs_base, c.esp);  // 005BD86E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005BD875 push esi
    c.eax = c.esp + 0x14u;  // 005BD876 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BD87A push eax
    W32(c.esp + 0x10u, 0x0u);  // 005BD87B mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922494u), 0x005BD889);  // 005BD883 call [0x00922494]
    c.esi = c.eax;  // 005BD889 mov esi, eax
    Push(c, 0xBF800000u);  // 005BD88B push 0xBF800000
    Push(c, c.esi);  // 005BD890 push esi
    CallAt(c, R32(0x9224A4u), 0x005BD897);  // 005BD891 call [0x009224A4]
    Push(c, c.esi);  // 005BD897 push esi
    CallAt(c, 0x0011E7C0, 0x005BD89D);  // 005BD898 call 0x0011E7C0
    c.esp = c.esp + 0x10u;  // 005BD89D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005BD8A0 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BD8A4 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD8B1);  // 005BD8AC call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005BD8B1 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 005BD8B5 mov eax, esi
    W32(c.fs_base, c.ecx);  // 005BD8B7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD8BE pop esi
    c.esp = c.esp + 0xCu;  // 005BD8BF add esp, 0x0C
    return Ret(c);  // 005BD8C2 ret
}

// BroLvl_gela_TurretFire_Wait (005BD960): calls the script interface's Scr_TurretFire, Scr_Wait, the script interface's Scr_RandomFloatRange, Scr_Wait
void BroLvl_gela_TurretFire_Wait(X86Context& c) {
    Push(c, c.esi);  // 005BD960 push esi
    Push(c, c.edi);  // 005BD961 push edi
    c.edi = R32(c.esp + 0xCu);  // 005BD962 mov edi, [esp+0x0C]
    c.esi = 0u;  // 005BD966 xor esi, esi
loc_005BD968:
    if (c.esi != 0x5u) {  // 005BD96B jz 0x005BD986
        Push(c, 0x0u);  // 005BD96D push 0x00
        Push(c, c.edi);  // 005BD96F push edi
        CallAt(c, R32(0x922580u), 0x005BD976);  // 005BD970 call [0x00922580]
        Push(c, 0x3E051EB8u);  // 005BD976 push 0x3E051EB8
        CallAt(c, 0x0011E4F0, 0x005BD980);  // 005BD97B call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 005BD980 add esp, 0x0C
        c.esi = c.esi + 1u;  // 005BD983 inc esi
        goto loc_005BD968;  // 005BD984 jmp 0x005BD968
    }
    Push(c, 0x40000000u);  // 005BD986 push 0x40000000
    Push(c, 0x3E051EB8u);  // 005BD98B push 0x3E051EB8
    c.esi = 0u;  // 005BD990 xor esi, esi
    CallAt(c, R32(0x922238u), 0x005BD998);  // 005BD992 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 005BD998 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 005BD99C add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x005BD9A4);  // 005BD99F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BD9A4 add esp, 0x04
    goto loc_005BD968;  // 005BD9A7 jmp 0x005BD968
}

// BroLvl_gela_ScrWait_NotifyName_GetHealth_goal (005BEF50): calls ScrWait_NotifyName ("goal"), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage
void BroLvl_gela_ScrWait_NotifyName_GetHealth_goal(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 005BEF50 sub esp, 0x0C
    Push(c, c.esi);  // 005BEF53 push esi
    c.esi = R32(c.esp + 0x14u);  // 005BEF54 mov esi, [esp+0x14]
    Push(c, 0x83AD18u);  // 005BEF58 push 0x83AD18
    Push(c, c.ecx);  // 005BEF5D push ecx
    c.eax = c.esp;  // 005BEF5E mov eax, esp
    W32(c.eax, c.esi);  // 005BEF60 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005BEF67);  // 005BEF62 call 0x0011E750
    c.xmm[0] = X86Xmm{};  // 005BEF67 xorps xmm0, xmm0
    Push(c, c.esi);  // 005BEF6A push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BEF6B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005BEF71 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BEF77 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922B90u), 0x005BEF83);  // 005BEF7D call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 005BEF83 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005BEF86 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005BEF8A push ecx
    c.eax = c.eax + 0x64u;  // 005BEF8B add eax, 0x64
    Push(c, c.ecx);  // 005BEF8E push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005BEF8F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 005BEF93 movss [esp], xmm0
    Push(c, c.esi);  // 005BEF98 push esi
    CallAt(c, R32(0x922558u), 0x005BEF9F);  // 005BEF99 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005BEF9F add esp, 0x0C
    c.esi = Pop(c);  // 005BEFA2 pop esi
    c.esp = c.esp + 0xCu;  // 005BEFA3 add esp, 0x0C
    return Ret(c);  // 005BEFA6 ret
}

// BroLvl_gela_EndOn_Wait (005BFFB0): calls the script interface's Scr_EndOn, Scr_Wait, BroLvl_gela_SetFriendlyChain
void BroLvl_gela_EndOn_Wait(X86Context& c) {
    Push(c, c.ecx);  // 005BFFB0 push ecx
    c.eax = R32(0x921EBCu);  // 005BFFB1 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BFFB8 jz 0x005BFFBF
        c.eax = c.eax + 0x4u;  // 005BFFBA add eax, 0x04
        goto loc_005BFFC1;  // 005BFFBD jmp 0x005BFFC1
    }
    c.eax = 0u;  // 005BFFBF xor eax, eax
loc_005BFFC1:
    c.eax = R32(c.eax);  // 005BFFC1 mov eax, [eax]
    Push(c, 0x5387F5F7u);  // 005BFFC3 push 0x5387F5F7
    Push(c, c.eax);  // 005BFFC8 push eax
    CallAt(c, R32(0x922188u), 0x005BFFCF);  // 005BFFC9 call [0x00922188]
    Push(c, 0x41700000u);  // 005BFFCF push 0x41700000
    CallAt(c, 0x0011E4F0, 0x005BFFD9);  // 005BFFD4 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005BFFD9 add esp, 0x08
    c.ecx = c.esp;  // 005BFFDC mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005BFFDE mov [esp+0x04], esp
    Push(c, 0x832FE0u);  // 005BFFE2 push 0x832FE0
    CallAt(c, 0x0011EB50, 0x005BFFEC);  // 005BFFE7 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005BFFF1);  // 005BFFEC call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005BFFF1 add esp, 0x08
    return Ret(c);  // 005BFFF4 ret
}

// BroLvl_gela_EndOn_DelayedTriggerOff_trig_evnt03_kcheck330 (005C3350): calls the script interface's Scr_EndOn, BroLvl_gela_DelayedTriggerOff ("trig_evnt03_kcheck330"), BroLvl_gela_SetFriendlyChain
void BroLvl_gela_EndOn_DelayedTriggerOff_trig_evnt03_kcheck330(X86Context& c) {
    Push(c, c.ecx);  // 005C3350 push ecx
    c.eax = R32(0x921EBCu);  // 005C3351 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C3358 jz 0x005C335F
        c.eax = c.eax + 0x4u;  // 005C335A add eax, 0x04
        goto loc_005C3361;  // 005C335D jmp 0x005C3361
    }
    c.eax = 0u;  // 005C335F xor eax, eax
loc_005C3361:
    c.eax = R32(c.eax);  // 005C3361 mov eax, [eax]
    Push(c, 0xE353854Bu);  // 005C3363 push 0xE353854B
    Push(c, c.eax);  // 005C3368 push eax
    CallAt(c, R32(0x922188u), 0x005C336F);  // 005C3369 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 005C336F add esp, 0x04
    c.ecx = c.esp;  // 005C3372 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3374 mov [esp+0x04], esp
    Push(c, 0x8093C4u);  // 005C3378 push 0x8093C4
    CallAt(c, 0x0011EB50, 0x005C3382);  // 005C337D call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C3387);  // 005C3382 call 0x005C30F0
    c.ecx = c.esp;  // 005C3387 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3389 mov [esp+0x04], esp
    Push(c, 0x8093C0u);  // 005C338D push 0x8093C0
    CallAt(c, 0x0011EB50, 0x005C3397);  // 005C3392 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C339C);  // 005C3397 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C339C add esp, 0x08
    return Ret(c);  // 005C339F ret
}

// BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_LIBEATOR_trig_evnt10_YardB_2 (005C5410): calls BroLvl_gela_WaitTriggerOff ("trig_evnt10_YardB_2"), ScrCall_SendGameMessageBoldCStr_LIBEATOR ("<Point man> - More out here!"), Scr_Wait, BroLvl_gela_DelayedTriggerOff ("trig_evnt10_kcheck1050"), BroLvl_gela_SetFriendlyChain
void BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_LIBEATOR_trig_evnt10_YardB_2(X86Context& c) {
    Push(c, c.ecx);  // 005C5410 push ecx
    Push(c, c.ecx);  // 005C5411 push ecx
    c.ecx = c.esp;  // 005C5412 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5414 mov [esp+0x04], esp
    Push(c, 0x809DA0u);  // 005C5418 push 0x809DA0
    CallAt(c, 0x0011EB50, 0x005C5422);  // 005C541D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5427);  // 005C5422 call 0x005BD600
    Push(c, 0x809D80u);  // 005C5427 push 0x809D80
    CallAt(c, 0x005B45B0, 0x005C5431);  // 005C542C call 0x005B45B0
    Push(c, 0x3DCCCCCDu);  // 005C5431 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C543B);  // 005C5436 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005C543B add esp, 0x08
    c.ecx = c.esp;  // 005C543E mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5440 mov [esp+0x04], esp
    Push(c, 0x809D14u);  // 005C5444 push 0x809D14
    CallAt(c, 0x0011EB50, 0x005C544E);  // 005C5449 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C5453);  // 005C544E call 0x005C30F0
    c.ecx = c.esp;  // 005C5453 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5455 mov [esp+0x04], esp
    Push(c, 0x809D78u);  // 005C5459 push 0x809D78
    CallAt(c, 0x0011EB50, 0x005C5463);  // 005C545E call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5468);  // 005C5463 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C5468 add esp, 0x08
    return Ret(c);  // 005C546B ret
}

// BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_GELA_ent_evnt10_armor (005C54F0): calls BroLvl_gela_WaitTriggerOff ("ent_evnt10_armor"), ScrCall_SendGameMessageBoldCStr_GELA ("<Pointman> - We got armor!"), ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - <Player> take out that tank before it can get it's turret around."), Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("<Player> uses a panzerfaust to destroy the tank."), ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - Follow me!"), BroLvl_gela_SetFriendlyChain
void BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_GELA_ent_evnt10_armor(X86Context& c) {
    Push(c, c.ecx);  // 005C54F0 push ecx
    Push(c, c.ecx);  // 005C54F1 push ecx
    c.ecx = c.esp;  // 005C54F2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C54F4 mov [esp+0x04], esp
    Push(c, 0x809F78u);  // 005C54F8 push 0x809F78
    CallAt(c, 0x0011EB50, 0x005C5502);  // 005C54FD call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5507);  // 005C5502 call 0x005BD600
    Push(c, 0x809F5Cu);  // 005C5507 push 0x809F5C
    CallAt(c, 0x006025B0, 0x005C5511);  // 005C550C call 0x006025B0
    Push(c, 0x809F10u);  // 005C5511 push 0x809F10
    CallAt(c, 0x006025B0, 0x005C551B);  // 005C5516 call 0x006025B0
    Push(c, 0x40A00000u);  // 005C551B push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C5525);  // 005C5520 call 0x0011E4F0
    Push(c, 0x809EDCu);  // 005C5525 push 0x809EDC
    CallAt(c, 0x006025B0, 0x005C552F);  // 005C552A call 0x006025B0
    Push(c, 0x809EC8u);  // 005C552F push 0x809EC8
    CallAt(c, 0x006025B0, 0x005C5539);  // 005C5534 call 0x006025B0
    c.esp = c.esp + 0x14u;  // 005C5539 add esp, 0x14
    c.ecx = c.esp;  // 005C553C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C553E mov [esp+0x04], esp
    Push(c, 0x809EC0u);  // 005C5542 push 0x809EC0
    CallAt(c, 0x0011EB50, 0x005C554C);  // 005C5547 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5551);  // 005C554C call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C5551 add esp, 0x08
    return Ret(c);  // 005C5554 ret
}

// BroLvl_gela_Call_5D5410 (005D5410): calls 0x5C69F0 (the same code as BroLvl_prologue_Call, 0x0043D470, of PROLOGUE)
void BroLvl_gela_Call_5D5410(X86Context& c) {
    Push(c, c.ecx);  // 005D5410 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005D5411 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EC0u);  // 005D5419 mov ecx, [0x00922EC0]
    c.edx = R32(c.esp + 0x10u);  // 005D541F mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 005D5423 movss [esp], xmm0
    c.eax = R32(c.esp);  // 005D5428 mov eax, [esp]
    Push(c, c.eax);  // 005D542B push eax
    Push(c, c.ecx);  // 005D542C push ecx
    Push(c, c.edx);  // 005D542D push edx
    c.edx = R32(c.esp + 0x14u);  // 005D542E mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005D5432 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005D5433 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 005D5437 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5439 mov [eax], ecx
    Push(c, c.ecx);  // 005D543B push ecx
    c.eax = c.esp;  // 005D543C mov eax, esp
    W32(c.eax, c.edx);  // 005D543E mov [eax], edx
    CallAt(c, 0x005C69F0, 0x005D5445);  // 005D5440 call 0x005C69F0
    c.esp = c.esp + 0x18u;  // 005D5445 add esp, 0x18
    return Ret(c);  // 005D5448 ret
}

// BroLvl_gela_Call (005D5D20): calls 0x5C7BB0
void BroLvl_gela_Call(X86Context& c) {
    Push(c, c.ecx);  // 005D5D20 push ecx
    c.eax = c.esp;  // 005D5D21 mov eax, esp
    W32(c.eax, 0x0u);  // 005D5D23 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x10u);  // 005D5D29 mov eax, [esp+0x10]
    Push(c, c.eax);  // 005D5D2D push eax
    Push(c, c.ecx);  // 005D5D2E push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005D5D2F mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005D5D33 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D35 mov [eax], ecx
    Push(c, c.ecx);  // 005D5D37 push ecx
    c.eax = c.esp;  // 005D5D38 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D3A mov [eax], ecx
    CallAt(c, 0x005C7BB0, 0x005D5D41);  // 005D5D3C call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5D41 add esp, 0x10
    return Ret(c);  // 005D5D44 ret
}

// BroLvl_gela_SetFlaggedAnimKnobAll_WaitTillArgs (005D6338): calls the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs
void BroLvl_gela_SetFlaggedAnimKnobAll_WaitTillArgs(X86Context& c) {
    c.esp = c.esp;  // 005D6338 lea esp, [esp]
loc_005D6340:
    c.ecx = R32(0x8C9914u);  // 005D6340 mov ecx, [0x008C9914]
    Push(c, 0x1u);  // 005D6346 push 0x01
    Push(c, 0x3F800000u);  // 005D6348 push 0x3F800000
    Push(c, 0x3F800000u);  // 005D634D push 0x3F800000
    Push(c, 0x3F800000u);  // 005D6352 push 0x3F800000
    Push(c, c.ecx);  // 005D6357 push ecx
    Push(c, c.ebp);  // 005D6358 push ebp
    Push(c, 0xADC1542Du);  // 005D6359 push 0xADC1542D
    Push(c, c.esi);  // 005D635E push esi
    CallAt(c, R32(0x9225E4u), 0x005D6365);  // 005D635F call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 005D6365 add esp, 0x1C
    c.eax = c.esp;  // 005D6368 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D636A mov [esp+0x28], esp
    Push(c, c.ecx);  // 005D636E push ecx
    W32(c.eax, 0x0u);  // 005D636F mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D6375 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D6377 mov [esp+0x2C], esp
    Push(c, c.edi);  // 005D637B push edi
    Push(c, c.ebx);  // 005D637C push ebx
    Push(c, c.ecx);  // 005D637D push ecx
    W32(c.eax, 0x0u);  // 005D637E mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D6384 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005D6386 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 005D638A mov [eax], esi
    CallAt(c, 0x0011E650, 0x005D6391);  // 005D638C call 0x0011E650
    c.esp = c.esp + 0x14u;  // 005D6391 add esp, 0x14
    goto loc_005D6340;  // 005D6394 jmp 0x005D6340
}

// BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone02 (005FAE70): calls BroLvl_gela_WaitOnZone ("gela_zone02"), BroLvl_gela_WaitTriggerOff ("trig_evnt03_start"), BroLvl_gela_Event3BunkerA, BroLvl_gela_Event3TrenchA, BroLvl_gela_Event3PillboxA, BroLvl_gela_IntroGunnerDie_2, BroLvl_gela_Event3PillboxB, BroLvl_gela_Event3TrenchC, BroLvl_gela_Event3PillboxC_2, BroLvl_gela_Event3TrenchD, a tail jump to BroLvl_gela_Event3TrenchDPosCheck
void BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone02(X86Context& c) {
    Push(c, c.ecx);  // 005FAE70 push ecx
    Push(c, c.ecx);  // 005FAE71 push ecx
    c.ecx = c.esp;  // 005FAE72 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005FAE74 mov [esp+0x04], esp
    Push(c, 0x80B920u);  // 005FAE78 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005FAE82);  // 005FAE7D call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FAE87);  // 005FAE82 call 0x005BD7B0
    c.ecx = c.esp;  // 005FAE87 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005FAE89 mov [esp+0x04], esp
    Push(c, 0x80D778u);  // 005FAE8D push 0x80D778
    CallAt(c, 0x0011EB50, 0x005FAE97);  // 005FAE92 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FAE9C);  // 005FAE97 call 0x005BD600
    CallAt(c, 0x005EA390, 0x005FAEA1);  // 005FAE9C call 0x005EA390
    CallAt(c, 0x005D9B60, 0x005FAEA6);  // 005FAEA1 call 0x005D9B60
    CallAt(c, 0x005E9610, 0x005FAEAB);  // 005FAEA6 call 0x005E9610
    CallAt(c, 0x005DF6A0, 0x005FAEB0);  // 005FAEAB call 0x005DF6A0
    CallAt(c, 0x005F83E0, 0x005FAEB5);  // 005FAEB0 call 0x005F83E0
    CallAt(c, 0x005DFA20, 0x005FAEBA);  // 005FAEB5 call 0x005DFA20
    CallAt(c, 0x005E4E00, 0x005FAEBF);  // 005FAEBA call 0x005E4E00
    CallAt(c, 0x005CD7B0, 0x005FAEC4);  // 005FAEBF call 0x005CD7B0
    c.esp = c.esp + 0x8u;  // 005FAEC4 add esp, 0x08
    return Jump(c, 0x005EBB60);  // 005FAEC7 jmp 0x005EBB60
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B8660) { decomp::BroLvl_gela_Wait_MusicStop(ctx); }
DECOMP_FUNC(005BD860) { decomp::BroLvl_gela_FindZone_GameApi_SetFloat34AndBump(ctx); }
DECOMP_FUNC(005BD960) { decomp::BroLvl_gela_TurretFire_Wait(ctx); }
DECOMP_FUNC(005BEF50) { decomp::BroLvl_gela_ScrWait_NotifyName_GetHealth_goal(ctx); }
DECOMP_FUNC(005BFFB0) { decomp::BroLvl_gela_EndOn_Wait(ctx); }
DECOMP_FUNC(005C3350) { decomp::BroLvl_gela_EndOn_DelayedTriggerOff_trig_evnt03_kcheck330(ctx); }
DECOMP_FUNC(005C5410) { decomp::BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_LIBEATOR_trig_evnt10_YardB_2(ctx); }
DECOMP_FUNC(005C54F0) { decomp::BroLvl_gela_WaitTriggerOff_SendGameMessageBoldCStr_GELA_ent_evnt10_armor(ctx); }
DECOMP_FUNC(005D5410) { decomp::BroLvl_gela_Call_5D5410(ctx); }
DECOMP_FUNC(005D5D20) { decomp::BroLvl_gela_Call(ctx); }
DECOMP_FUNC(005D6338) { decomp::BroLvl_gela_SetFlaggedAnimKnobAll_WaitTillArgs(ctx); }
DECOMP_FUNC(005FAE70) { decomp::BroLvl_gela_WaitOnZone_WaitTriggerOff_gela_zone02(ctx); }
