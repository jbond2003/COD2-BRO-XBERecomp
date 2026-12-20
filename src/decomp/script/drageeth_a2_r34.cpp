// script / DRAGEETH mission section, agent 2 round 34: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Rocket_B_charge (00790010): calls ScrWait_NotifyName ("Rocket B charge"), the script interface's GScr_PlaySound ("flak88_exp"), the script interface's GScr_SetEntFlag400; in an SEH frame, its script strings released
void BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Rocket_B_charge(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790010 push 0xFFFFFFFF
    Push(c, 0x369BE5u);  // 00790012 push 0x369BE5
    c.eax = R32(c.fs_base);  // 00790017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079001D push eax
    W32(c.fs_base, c.esp);  // 0079001E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00790025 sub esp, 0x08
    Push(c, 0x822288u);  // 00790028 push 0x822288
    Push(c, c.ecx);  // 0079002D push ecx
    c.ecx = R32(0x9220D8u);  // 0079002E mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00790034 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079003A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0079003C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00790040 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00790047);  // 00790042 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00790047 add esp, 0x08
    Push(c, 0x814A80u);  // 0079004A push 0x814A80
    c.ecx = c.esp + 0x4u;  // 0079004F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00790058);  // 00790053 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00790058 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x930u);  // 0079005D mov eax, [eax+0x930]
    Push(c, 0x0u);  // 00790063 push 0x00
    Push(c, 0x0u);  // 00790065 push 0x00
    Push(c, 0x0u);  // 00790067 push 0x00
    c.ecx = c.esp + 0xCu;  // 00790069 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079006D push ecx
    Push(c, c.eax);  // 0079006E push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079006F mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079007D);  // 00790077 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079007D add esp, 0x14
    c.ecx = c.esp;  // 00790080 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00790083 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790090);  // 0079008B call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00790090 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x930u);  // 00790096 mov eax, [edx+0x930]
    Push(c, c.eax);  // 0079009C push eax
    CallAt(c, R32(0x922568u), 0x007900A3);  // 0079009D call [0x00922568]
    c.ecx = R32(c.esp + 0xCu);  // 007900A3 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007900A7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 007900AE add esp, 0x18
    return Ret(c);  // 007900B1 ret
}

// BroLvl_drageeth_ScrWait_NotifyName_PlaySound_rear_tank_explo (00790170): calls ScrWait_NotifyName ("rear tank explo"), the script interface's GScr_PlaySound ("flak88_exp"); in an SEH frame, its script strings released
void BroLvl_drageeth_ScrWait_NotifyName_PlaySound_rear_tank_explo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790170 push 0xFFFFFFFF
    Push(c, 0x369C09u);  // 00790172 push 0x369C09
    c.eax = R32(c.fs_base);  // 00790177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079017D push eax
    W32(c.fs_base, c.esp);  // 0079017E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00790185 sub esp, 0x08
    Push(c, 0x8222A8u);  // 00790188 push 0x8222A8
    Push(c, c.ecx);  // 0079018D push ecx
    c.ecx = R32(0x9220D8u);  // 0079018E mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00790194 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079019A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0079019C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007901A0 mov [eax], edx
    CallAt(c, 0x0011E750, 0x007901A7);  // 007901A2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007901A7 add esp, 0x08
    Push(c, 0x814A80u);  // 007901AA push 0x814A80
    c.ecx = c.esp + 0x4u;  // 007901AF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007901B8);  // 007901B3 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007901B8 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A4u);  // 007901BD mov eax, [eax+0x8A4]
    Push(c, 0x0u);  // 007901C3 push 0x00
    Push(c, 0x0u);  // 007901C5 push 0x00
    Push(c, 0x0u);  // 007901C7 push 0x00
    c.ecx = c.esp + 0xCu;  // 007901C9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007901CD push ecx
    Push(c, c.eax);  // 007901CE push eax
    W32(c.esp + 0x24u, 0x0u);  // 007901CF mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x007901DD);  // 007901D7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007901DD add esp, 0x14
    c.ecx = c.esp;  // 007901E0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007901E3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007901F0);  // 007901EB call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007901F0 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007901F4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007901FB add esp, 0x14
    return Ret(c);  // 007901FE ret
}

// BroLvl_drageeth_EndOn_RandomIntRange_cold_breath_a_791290 (00791290): calls the script interface's Scr_EndOn, the script interface's Scr_RandomIntRange, Scr_Wait, the script interface's GScr_PlaySound ("cold_breath_a"); in an SEH frame, its script strings released (the same code as BroLvl_buchholz_EndOn_RandomIntRange_cold_breath_a, 0x00761900, of BUCHHOLZ)
void BroLvl_drageeth_EndOn_RandomIntRange_cold_breath_a_791290(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00791290 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791296 push 0xFFFFFFFF
    Push(c, 0x369DF5u);  // 00791298 push 0x369DF5
    Push(c, c.eax);  // 0079129D push eax
    W32(c.fs_base, c.esp);  // 0079129E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007912A5 push esi
    c.esi = R32(c.esp + 0x14u);  // 007912A6 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 007912AA push 0x6730AE8
    Push(c, c.esi);  // 007912AF push esi
    CallAt(c, R32(0x922188u), 0x007912B6);  // 007912B0 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007912B6 add esp, 0x08
    c.esp = c.esp;  // 007912B9 lea esp, [esp]
loc_007912C0:
    Push(c, 0x6u);  // 007912C0 push 0x06
    Push(c, 0x3u);  // 007912C2 push 0x03
    CallAt(c, R32(0x922234u), 0x007912CA);  // 007912C4 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 007912CA add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007912CD cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 007912D1 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x007912DB);  // 007912D6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007912DB add esp, 0x04
    Push(c, 0x820738u);  // 007912DE push 0x820738
    c.ecx = c.esp + 0x18u;  // 007912E3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007912EC);  // 007912E7 call 0x0011EB50
    Push(c, 0x0u);  // 007912EC push 0x00
    Push(c, 0x0u);  // 007912EE push 0x00
    Push(c, 0x0u);  // 007912F0 push 0x00
    c.eax = c.esp + 0x20u;  // 007912F2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007912F6 push eax
    Push(c, c.esi);  // 007912F7 push esi
    W32(c.esp + 0x20u, 0x0u);  // 007912F8 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00791306);  // 00791300 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00791306 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00791309 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0079130D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079131A);  // 00791315 call 0x0011D640
    goto loc_007912C0;  // 0079131A jmp 0x007912C0
}

// BroLvl_drageeth_QueueNotify_EndOn_7915B0 (007915B0): calls the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, Scr_Wait (the same code as BroLvl_buchholz_QueueNotify_EndOn, 0x00762C20, of BUCHHOLZ)
void BroLvl_drageeth_QueueNotify_EndOn_7915B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EB4u);  // 007915B0 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 007915B5 push esi
    c.esi = R32(c.esp + 0x34u);  // 007915B6 mov esi, [esp+0x34]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 007915BC push edi
    if (ua != ub) {  // 007915BD jz 0x007915D6
        c.edi = R32(c.esp + 0xCu);  // 007915BF mov edi, [esp+0x0C]
        Push(c, c.esi);  // 007915C3 push esi
        Push(c, c.edi);  // 007915C4 push edi
        CallAt(c, R32(0x9221A4u), 0x007915CB);  // 007915C5 call [0x009221A4]
        Push(c, c.esi);  // 007915CB push esi
        Push(c, c.edi);  // 007915CC push edi
        CallAt(c, R32(0x922188u), 0x007915D3);  // 007915CD call [0x00922188]
        c.esp = c.esp + 0x10u;  // 007915D3 add esp, 0x10
    }
    c.esi = R32(c.esp + 0x34u);  // 007915D6 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00791620;  // 007915E0 jz 0x00791620
    c.eax = R32(0x9220D8u);  // 007915E2 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007915E9 jz 0x007915F0
        c.eax = c.eax + 0x4u;  // 007915EB add eax, 0x04
        goto loc_007915F2;  // 007915EE jmp 0x007915F2
    }
    c.eax = 0u;  // 007915F0 xor eax, eax
loc_007915F2:
    c.eax = R32(c.eax);  // 007915F2 mov eax, [eax]
    Push(c, c.esi);  // 007915F4 push esi
    Push(c, c.eax);  // 007915F5 push eax
    CallAt(c, R32(0x9221A4u), 0x007915FC);  // 007915F6 call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 007915FC mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00791601 add esp, 0x08
    if (c.eax != 0) {  // 00791606 jz 0x0079160D
        c.eax = c.eax + 0x4u;  // 00791608 add eax, 0x04
        goto loc_0079160F;  // 0079160B jmp 0x0079160F
    }
    c.eax = 0u;  // 0079160D xor eax, eax
loc_0079160F:
    c.eax = R32(c.eax);  // 0079160F mov eax, [eax]
    Push(c, c.esi);  // 00791611 push esi
    Push(c, c.eax);  // 00791612 push eax
    CallAt(c, R32(0x922188u), 0x00791619);  // 00791613 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00791619 add esp, 0x08
    c.esp = c.esp;  // 0079161C lea esp, [esp]
loc_00791620:
    Push(c, 0x0u);  // 00791620 push 0x00
    CallAt(c, 0x0011E4F0, 0x00791627);  // 00791622 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00791627 add esp, 0x04
    goto loc_00791620;  // 0079162A jmp 0x00791620
}

// BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS (007950B0): calls BroLvl_drageeth_GetEntArrayFirst, Scr_CallThread_ent_i_i_KASSPASS; in an SEH frame, its script strings released
void BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007950B0 push 0xFFFFFFFF
    Push(c, 0x36A231u);  // 007950B2 push 0x36A231
    c.eax = R32(c.fs_base);  // 007950B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007950BD push eax
    W32(c.fs_base, c.esp);  // 007950BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007950C5 sub esp, 0x0C
    c.eax = R32(c.esp + 0x1Cu);  // 007950C8 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 007950CE mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 007950D6 jz 0x0079512A
        Push(c, c.ecx);  // 007950D8 push ecx
        c.eax = c.esp + 0x20u;  // 007950D9 lea eax, [esp+0x20]
        c.ecx = c.esp;  // 007950DD mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 007950DF mov [esp+0x08], esp
        Push(c, c.eax);  // 007950E3 push eax
        CallAt(c, 0x0011D5E0, 0x007950E9);  // 007950E4 call 0x0011D5E0
        c.ecx = c.esp + 0x8u;  // 007950E9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 007950ED push ecx
        CallAt(c, 0x007942F0, 0x007950F3);  // 007950EE call 0x007942F0
        c.esp = c.esp + 0x8u;  // 007950F3 add esp, 0x08
        c.edx = c.esp + 0x20u;  // 007950F6 lea edx, [esp+0x20]
        Push(c, c.edx);  // 007950FA push edx
        c.eax = c.esp + 0x4u;  // 007950FB lea eax, [esp+0x04]
        Push(c, c.eax);  // 007950FF push eax
        Push(c, c.ecx);  // 00795100 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 00795101 mov ecx, [esp+0x10]
        c.eax = c.esp;  // 00795105 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00795107 mov [esp+0x14], esp
        Push(c, 0x792A10u);  // 0079510B push 0x792A10
        Push(c, 0x0u);  // 00795110 push 0x00
        Push(c, 0x0u);  // 00795112 push 0x00
        Push(c, 0x0u);  // 00795114 push 0x00
        Push(c, 0x0u);  // 00795116 push 0x00
        W32(c.esp + 0x20u, 0x1u);  // 00795118 mov dword ptr [esp+0x20], 0x01
        W32(c.eax, c.ecx);  // 00795120 mov [eax], ecx
        CallAt(c, 0x0052CE50, 0x00795127);  // 00795122 call 0x0052CE50
        c.esp = c.esp + 0x20u;  // 00795127 add esp, 0x20
    }
    c.ecx = c.esp + 0x1Cu;  // 0079512A lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079512E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079513B);  // 00795136 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079513B mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079513F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00795146 add esp, 0x18
    return Ret(c);  // 00795149 ret
}

// BroLvl_drageeth_ScrSentient_SetFloat_18_Ent_SetSightFlags_kelly_finalnode (00797280): calls the script interface's ScrSentient_SetFloat_18, the script interface's Ent_SetSightFlags, BroLvl_drageeth_GetNodeByTargetname ("kelly_finalnode"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's Ent_SetSightFlags
void BroLvl_drageeth_ScrSentient_SetFloat_18_Ent_SetSightFlags_kelly_finalnode(X86Context& c) {
    Push(c, c.ecx);  // 00797280 push ecx
    c.eax = R32(0x9220D8u);  // 00797281 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x840u);  // 00797286 mov ecx, [eax+0x840]
    Push(c, 0x40A00000u);  // 0079728C push 0x40A00000
    Push(c, c.ecx);  // 00797291 push ecx
    CallAt(c, R32(0x922DF4u), 0x00797298);  // 00797292 call [0x00922DF4]
    c.edx = R32(0x9220D8u);  // 00797298 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 0079729E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 007972A4 push 0x00
    Push(c, 0x1u);  // 007972A6 push 0x01
    Push(c, 0x1u);  // 007972A8 push 0x01
    Push(c, c.eax);  // 007972AA push eax
    CallAt(c, R32(0x9223A0u), 0x007972B1);  // 007972AB call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 007972B1 add esp, 0x14
    c.ecx = c.esp;  // 007972B4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007972B6 mov [esp+0x04], esp
    Push(c, 0x822784u);  // 007972BA push 0x822784
    CallAt(c, 0x0011EB50, 0x007972C4);  // 007972BF call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007972C4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007972C8 push eax
    CallAt(c, 0x00794360, 0x007972CE);  // 007972C9 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 007972CE mov ecx, [0x009220D8]
    c.ecx = R32(c.ecx + 0x840u);  // 007972D4 mov ecx, [ecx+0x840]
    Push(c, c.eax);  // 007972DA push eax
    Push(c, c.ecx);  // 007972DB push ecx
    CallAt(c, R32(0x922688u), 0x007972E2);  // 007972DC call [0x00922688]
    c.edx = R32(0x9220D8u);  // 007972E2 mov edx, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007972E8 add esp, 0x10
    c.eax = 0x32304Cu;  // 007972EB mov eax, 0x32304C
    Push(c, c.eax);  // 007972F0 push eax
    Push(c, c.ecx);  // 007972F1 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 007972F2 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 007972F8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007972FA mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 007972FE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00797305);  // 00797300 call 0x0011E570
    c.edx = R32(0x9220D8u);  // 00797305 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 0079730B mov eax, [edx+0x840]
    Push(c, 0x0u);  // 00797311 push 0x00
    Push(c, 0x0u);  // 00797313 push 0x00
    Push(c, 0x0u);  // 00797315 push 0x00
    Push(c, c.eax);  // 00797317 push eax
    CallAt(c, R32(0x9223A0u), 0x0079731E);  // 00797318 call [0x009223A0]
    c.esp = c.esp + 0x1Cu;  // 0079731E add esp, 0x1C
    return Ret(c);  // 00797321 ret
}

// BroLvl_drageeth_Call (0079C3D0): calls 0x7980C0; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_drageeth_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079C3D0 push 0xFFFFFFFF
    Push(c, 0x36A9F2u);  // 0079C3D2 push 0x36A9F2
    c.eax = R32(c.fs_base);  // 0079C3D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C3DD push eax
    W32(c.fs_base, c.esp);  // 0079C3DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079C3E5 sub esp, 0x08
    c.ecx = R32(0x922EC0u);  // 0079C3E8 mov ecx, [0x00922EC0]
    c.eax = 0u;  // 0079C3EE xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0079C3F0 mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0x20u;  // 0079C3F5 lea edx, [esp+0x20]
    W32(c.esp + 0x10u, 0x1u);  // 0079C3F9 mov dword ptr [esp+0x10], 0x01
    Push(c, c.eax);  // 0079C401 push eax
    Push(c, c.ecx);  // 0079C402 push ecx
    Push(c, c.ecx);  // 0079C403 push ecx
    c.ecx = c.esp;  // 0079C404 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079C406 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0079C40A push edx
    CallAt(c, 0x0011D5E0, 0x0079C410);  // 0079C40B call 0x0011D5E0
    Push(c, c.ecx);  // 0079C410 push ecx
    c.eax = c.esp + 0x2Cu;  // 0079C411 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0079C415 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079C417 mov [esp+0x14], esp
    Push(c, c.eax);  // 0079C41B push eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0079C41C mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D5E0, 0x0079C426);  // 0079C421 call 0x0011D5E0
    Push(c, c.ecx);  // 0079C426 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0079C427 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0079C42B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079C42D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079C431 mov [eax], ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0079C433 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x007980C0, 0x0079C43D);  // 0079C438 call 0x007980C0
    c.esp = c.esp + 0x14u;  // 0079C43D add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0079C440 lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0079C444 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0079C44E);  // 0079C449 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0079C44E lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079C452 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079C45F);  // 0079C45A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0079C45F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0079C463 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0079C46A add esp, 0x14
    return Ret(c);  // 0079C46D ret
}

// BroLvl_drageeth_RandomIntRange_DynArray_Resize (007A3C8D): calls the script interface's Scr_RandomIntRange, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait
void BroLvl_drageeth_RandomIntRange_DynArray_Resize(X86Context& c) {
    c.ecx = c.ecx;  // 007A3C8D lea ecx, [ecx]
loc_007A3C90:
    c.edx = R32(c.esp + 0x14u);  // 007A3C90 mov edx, [esp+0x14]
    Push(c, c.edx);  // 007A3C94 push edx
    Push(c, 0x0u);  // 007A3C95 push 0x00
    CallAt(c, R32(0x922234u), 0x007A3C9D);  // 007A3C97 call [0x00922234]
    c.esi = c.eax;  // 007A3C9D mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 007A3C9F mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007A3CA3 add esp, 0x08
    if (c.esi >= c.eax) {  // 007A3CA8 jb 0x007A3CBB
        c.ecx = c.esi + 0x4u;  // 007A3CAA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 007A3CAD push ecx
        c.edx = c.esi + 0x1u;  // 007A3CAE lea edx, [esi+0x01]
        Push(c, c.edx);  // 007A3CB1 push edx
        c.ecx = c.esp + 0x14u;  // 007A3CB2 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x007A3CBB);  // 007A3CB6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0xCu);  // 007A3CBB mov eax, [esp+0x0C]
    Push(c, 0x10u);  // 007A3CBF push 0x10
    c.esi = c.eax + c.esi * 4;  // 007A3CC1 lea esi, [eax+esi*4]
    CallAt(c, R32(0x922928u), 0x007A3CCA);  // 007A3CC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3CCA add esp, 0x04
    if (c.eax != 0) {  // 007A3CCF jz 0x007A3CE8
        W32(c.eax, 0x7F4A28u);  // 007A3CD1 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x7A37B0u);  // 007A3CD7 mov dword ptr [eax+0x04], 0x7A37B0
        W32(c.eax + 0x8u, c.edi);  // 007A3CDE mov [eax+0x08], edi
        c.ecx = R32(c.esi);  // 007A3CE1 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007A3CE3 mov [eax+0x0C], ecx
        goto loc_007A3CEA;  // 007A3CE6 jmp 0x007A3CEA
    }
    c.eax = 0u;  // 007A3CE8 xor eax, eax
loc_007A3CEA:
    Push(c, 0x0u);  // 007A3CEA push 0x00
    Push(c, c.eax);  // 007A3CEC push eax
    Push(c, c.edi);  // 007A3CED push edi
    Push(c, 0x0u);  // 007A3CEE push 0x00
    Push(c, 0x0u);  // 007A3CF0 push 0x00
    Push(c, 0x0u);  // 007A3CF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3CFA);  // 007A3CF4 call [0x0092216C]
    Push(c, 0x40C00000u);  // 007A3CFA push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x007A3D04);  // 007A3CFF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007A3D04 add esp, 0x1C
    goto loc_007A3C90;  // 007A3D07 jmp 0x007A3C90
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00790010) { decomp::BroLvl_drageeth_ScrWait_NotifyName_PlaySound_Rocket_B_charge(ctx); }
DECOMP_FUNC(00790170) { decomp::BroLvl_drageeth_ScrWait_NotifyName_PlaySound_rear_tank_explo(ctx); }
DECOMP_FUNC(00791290) { decomp::BroLvl_drageeth_EndOn_RandomIntRange_cold_breath_a_791290(ctx); }
DECOMP_FUNC(007915B0) { decomp::BroLvl_drageeth_QueueNotify_EndOn_7915B0(ctx); }
DECOMP_FUNC(007950B0) { decomp::BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS(ctx); }
DECOMP_FUNC(00797280) { decomp::BroLvl_drageeth_ScrSentient_SetFloat_18_Ent_SetSightFlags_kelly_finalnode(ctx); }
DECOMP_FUNC(0079C3D0) { decomp::BroLvl_drageeth_Call(ctx); }
DECOMP_FUNC(007A3C8D) { decomp::BroLvl_drageeth_RandomIntRange_DynArray_Resize(ctx); }
