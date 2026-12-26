// script / KASSPASS mission section, agent 2 round 34: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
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

// BroLvl_kasspass_EndOn_GetOrigin (004EB340): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait
void BroLvl_kasspass_EndOn_GetOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 004EB340 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x18u;  // 004EB345 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 004EB34A push esi
    Push(c, c.edi);  // 004EB34B push edi
    if (ua != 0) {  // 004EB34C jz 0x004EB353
        c.eax = c.eax + 0x4u;  // 004EB34E add eax, 0x04
        goto loc_004EB355;  // 004EB351 jmp 0x004EB355
    }
    c.eax = 0u;  // 004EB353 xor eax, eax
loc_004EB355:
    c.ecx = R32(c.esp + 0x2Cu);  // 004EB355 mov ecx, [esp+0x2C]
    c.eax = R32(c.eax);  // 004EB359 mov eax, [eax]
    Push(c, c.ecx);  // 004EB35B push ecx
    Push(c, c.eax);  // 004EB35C push eax
    CallAt(c, R32(0x922188u), 0x004EB363);  // 004EB35D call [0x00922188]
    c.esi = R32(c.esp + 0x30u);  // 004EB363 mov esi, [esp+0x30]
    c.edi = R32(c.esp + 0x2Cu);  // 004EB367 mov edi, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 004EB36B add esp, 0x08
    c.edi = c.edi;  // 004EB36E mov edi, edi
loc_004EB370:
    c.edx = c.esp + 0x14u;  // 004EB370 lea edx, [esp+0x14]
    Push(c, c.edi);  // 004EB374 push edi
    Push(c, c.edx);  // 004EB375 push edx
    CallAt(c, R32(0x922B20u), 0x004EB37C);  // 004EB376 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EB37C mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 004EB37E mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EB382 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 004EB385 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 004EB389 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 004EB38D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004EB390 push ecx
    Push(c, c.esi);  // 004EB391 push esi
    W32(c.esp + 0x20u, c.eax);  // 004EB392 mov [esp+0x20], eax
    CallAt(c, R32(0x9222CCu), 0x004EB39C);  // 004EB396 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004EB39C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004EB3A6);  // 004EB3A1 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004EB3A6 add esp, 0x14
    goto loc_004EB370;  // 004EB3A9 jmp 0x004EB370
}

// BroLvl_kasspass_pass_EscortEngineersObjectiveDone_Wait_destroy_tanks_with_panzersch (004EB740): calls BroLvl_kasserine_pass_EscortEngineersObjectiveDone, Scr_Wait, Scr_HashName ("destroy tanks with panzerschreck objective complete"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hash 0x2CB1EFF7)
void BroLvl_kasspass_pass_EscortEngineersObjectiveDone_Wait_destroy_tanks_with_panzersch(X86Context& c) {
    Push(c, c.esi);  // 004EB740 push esi
    Push(c, c.ecx);  // 004EB741 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EB742 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EB746 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB748 mov [eax], ecx
    CallAt(c, 0x004EB620, 0x004EB74F);  // 004EB74A call 0x004EB620
    Push(c, 0x0u);  // 004EB74F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB756);  // 004EB751 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB756 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB75B add esp, 0x08
    if (c.eax != 0) {  // 004EB760 jz 0x004EB767
        c.esi = c.eax + 0x4u;  // 004EB762 lea esi, [eax+0x04]
        goto loc_004EB769;  // 004EB765 jmp 0x004EB769
    }
    c.esi = 0u;  // 004EB767 xor esi, esi
loc_004EB769:
    c.edx = c.esp + 0x8u;  // 004EB769 lea edx, [esp+0x08]
    Push(c, 0x7FF99Cu);  // 004EB76D push 0x7FF99C
    Push(c, c.edx);  // 004EB772 push edx
    CallAt(c, 0x0011D890, 0x004EB778);  // 004EB773 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB778 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB77A mov ecx, [esi]
    Push(c, c.eax);  // 004EB77C push eax
    Push(c, c.ecx);  // 004EB77D push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB784);  // 004EB77E call [0x009221A4]
    Push(c, 0x0u);  // 004EB784 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB78B);  // 004EB786 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB78B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB790 add esp, 0x14
    if (c.eax != 0) {  // 004EB795 jz 0x004EB7AE
        c.edx = R32(c.eax + 0x4u);  // 004EB797 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004EB79A add eax, 0x04
        Push(c, 0x2CB1EFF7u);  // 004EB79D push 0x2CB1EFF7
        Push(c, c.edx);  // 004EB7A2 push edx
        CallAt(c, R32(0x9221A4u), 0x004EB7A9);  // 004EB7A3 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EB7A9 add esp, 0x08
        c.esi = Pop(c);  // 004EB7AC pop esi
        return Ret(c);  // 004EB7AD ret
    }
    c.eax = 0u;  // 004EB7AE xor eax, eax
    c.edx = R32(c.eax);  // 004EB7B0 mov edx, [eax]
    Push(c, 0x2CB1EFF7u);  // 004EB7B2 push 0x2CB1EFF7
    Push(c, c.edx);  // 004EB7B7 push edx
    CallAt(c, R32(0x9221A4u), 0x004EB7BE);  // 004EB7B8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EB7BE add esp, 0x08
    c.esi = Pop(c);  // 004EB7C1 pop esi
    return Ret(c);  // 004EB7C2 ret
}

// BroLvl_kasspass_Wait_QueueNotify (004EB8E0): calls 0x4EB7D0, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0xE5ED8267, 0x22CB3DF5)
void BroLvl_kasspass_Wait_QueueNotify(X86Context& c) {
    Push(c, c.ecx);  // 004EB8E0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EB8E1 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004EB8E5 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB8E7 mov [eax], ecx
    CallAt(c, 0x004EB7D0, 0x004EB8EE);  // 004EB8E9 call 0x004EB7D0
    Push(c, 0x0u);  // 004EB8EE push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB8F5);  // 004EB8F0 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB8F5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB8FA add esp, 0x08
    if (c.eax != 0) {  // 004EB8FF jz 0x004EB906
        c.eax = c.eax + 0x4u;  // 004EB901 add eax, 0x04
        goto loc_004EB908;  // 004EB904 jmp 0x004EB908
    }
    c.eax = 0u;  // 004EB906 xor eax, eax
loc_004EB908:
    c.edx = R32(c.eax);  // 004EB908 mov edx, [eax]
    Push(c, 0xE5ED8267u);  // 004EB90A push 0xE5ED8267
    Push(c, c.edx);  // 004EB90F push edx
    CallAt(c, R32(0x9221A4u), 0x004EB916);  // 004EB910 call [0x009221A4]
    Push(c, 0x0u);  // 004EB916 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB91D);  // 004EB918 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB91D mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB922 add esp, 0x0C
    if (c.eax != 0) {  // 004EB927 jz 0x004EB93E
        c.eax = c.eax + 0x4u;  // 004EB929 add eax, 0x04
        c.eax = R32(c.eax);  // 004EB92C mov eax, [eax]
        Push(c, 0x22CB3DF5u);  // 004EB92E push 0x22CB3DF5
        Push(c, c.eax);  // 004EB933 push eax
        CallAt(c, R32(0x9221A4u), 0x004EB93A);  // 004EB934 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EB93A add esp, 0x08
        return Ret(c);  // 004EB93D ret
    }
    c.eax = 0u;  // 004EB93E xor eax, eax
    c.eax = R32(c.eax);  // 004EB940 mov eax, [eax]
    Push(c, 0x22CB3DF5u);  // 004EB942 push 0x22CB3DF5
    Push(c, c.eax);  // 004EB947 push eax
    CallAt(c, R32(0x9221A4u), 0x004EB94E);  // 004EB948 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EB94E add esp, 0x08
    return Ret(c);  // 004EB951 ret
}

// BroLvl_kasspass_GetHealth_WaitTill (004EDBB0): calls the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth
void BroLvl_kasspass_GetHealth_WaitTill(X86Context& c) {
    Push(c, c.esi);  // 004EDBB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDBB1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004EDBB5 push edi
    Push(c, c.esi);  // 004EDBB6 push esi
    CallAt(c, R32(0x922B90u), 0x004EDBBD);  // 004EDBB7 call [0x00922B90]
    c.ecx = 0u;  // 004EDBBD xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004EDBBF add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004EDBC4 setnle cl
    c.eax = c.ecx;  // 004EDBC7 mov eax, ecx
    if (c.eax == 0) goto loc_004EDC03;  // 004EDBCB jz 0x004EDC03
    c.edi = 0xAC1C7BACu;  // 004EDBCD mov edi, 0xAC1C7BAC
loc_004EDBD2:
    Push(c, c.edi);  // 004EDBD2 push edi
    Push(c, c.ecx);  // 004EDBD3 push ecx
    c.eax = c.esp;  // 004EDBD4 mov eax, esp
    W32(c.eax, c.esi);  // 004EDBD6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EDBDD);  // 004EDBD8 call 0x0011E570
    Push(c, c.esi);  // 004EDBDD push esi
    CallAt(c, R32(0x922B90u), 0x004EDBE4);  // 004EDBDE call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004EDBE4 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004EDBE9 jle 0x004EDBF5
        Push(c, c.esi);  // 004EDBEB push esi
        CallAt(c, R32(0x9228D4u), 0x004EDBF2);  // 004EDBEC call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004EDBF2 add esp, 0x04
    }
    Push(c, c.esi);  // 004EDBF5 push esi
    CallAt(c, R32(0x922B90u), 0x004EDBFC);  // 004EDBF6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004EDBFC add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004EDBD2;  // 004EDC01 jnle 0x004EDBD2
loc_004EDC03:
    c.edi = Pop(c);  // 004EDC03 pop edi
    c.esi = Pop(c);  // 004EDC04 pop esi
    return Ret(c);  // 004EDC05 ret
}

// BroLvl_kasserine_pass_KellyLodModel (004EE7A0): calls the script interface's GScr_FindZone ("kasserine_pass_kelly_lod0"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_kellyafr1_Lod0_BodyA2"); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_KellyLodModel(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE7A0 push 0xFFFFFFFF
    Push(c, 0x34605Au);  // 004EE7A2 push 0x34605A
    c.eax = R32(c.fs_base);  // 004EE7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE7AD push eax
    W32(c.fs_base, c.esp);  // 004EE7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EE7B5 sub esp, 0x08
    Push(c, c.esi);  // 004EE7B8 push esi
    Push(c, 0x7FFD78u);  // 004EE7B9 push 0x7FFD78
    c.ecx = c.esp + 0x8u;  // 004EE7BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE7C7);  // 004EE7C2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 004EE7C7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004EE7CB push eax
    W32(c.esp + 0x18u, 0x0u);  // 004EE7CC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x004EE7DA);  // 004EE7D4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004EE7DA add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 004EE7DD lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EE7E1 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE7E3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE7F0);  // 004EE7EB call 0x0011D640
    Push(c, 0x0u);  // 004EE7F0 push 0x00
    Push(c, c.esi);  // 004EE7F2 push esi
    CallAt(c, R32(0x9224A4u), 0x004EE7F9);  // 004EE7F3 call [0x009224A4]
    Push(c, c.esi);  // 004EE7F9 push esi
    CallAt(c, 0x0011E780, 0x004EE7FF);  // 004EE7FA call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004EE7FF add esp, 0x0C
    Push(c, 0x7FFD60u);  // 004EE802 push 0x7FFD60
    c.ecx = c.esp + 0xCu;  // 004EE807 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE810);  // 004EE80B call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004EE810 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x840u);  // 004EE816 mov eax, [ecx+0x840]
    Push(c, c.esi);  // 004EE81C push esi
    c.edx = c.esp + 0xCu;  // 004EE81D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004EE821 push edx
    Push(c, c.eax);  // 004EE822 push eax
    W32(c.esp + 0x20u, 0x1u);  // 004EE823 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x004EE831);  // 004EE82B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE831 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EE834 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE838 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE845);  // 004EE840 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004EE845 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004EE849 pop esi
    W32(c.fs_base, c.ecx);  // 004EE84A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EE851 add esp, 0x14
    return Ret(c);  // 004EE854 ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait (004EEF50): calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x342781BD, 0x2CB1EFF7)
void BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait(X86Context& c) {
    Push(c, c.ecx);  // 004EEF50 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 004EEF51 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 004EEF55 mov eax, esp
    W32(c.eax, c.ecx);  // 004EEF57 mov [eax], ecx
    CallAt(c, 0x004EEF00, 0x004EEF5E);  // 004EEF59 call 0x004EEF00
    Push(c, 0x0u);  // 004EEF5E push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEF65);  // 004EEF60 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004EEF65 mov edx, [0x00921DBC]
    W32(c.edx + 0x930u, 0x0u);  // 004EEF6B mov dword ptr [edx+0x930], 0x00
    c.eax = R32(0x921DBCu);  // 004EEF75 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 004EEF7A mov ecx, [eax+0x04]
    Push(c, 0x342781BDu);  // 004EEF7D push 0x342781BD
    Push(c, c.ecx);  // 004EEF82 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEF89);  // 004EEF83 call [0x009221A4]
    Push(c, 0x0u);  // 004EEF89 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEF90);  // 004EEF8B call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEF90 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EEF95 add esp, 0x14
    if (c.eax != 0) {  // 004EEF9A jz 0x004EEFA1
        c.eax = c.eax + 0x4u;  // 004EEF9C add eax, 0x04
        goto loc_004EEFA3;  // 004EEF9F jmp 0x004EEFA3
    }
    c.eax = 0u;  // 004EEFA1 xor eax, eax
loc_004EEFA3:
    c.edx = R32(c.eax);  // 004EEFA3 mov edx, [eax]
    Push(c, 0x2CB1EFF7u);  // 004EEFA5 push 0x2CB1EFF7
    Push(c, c.edx);  // 004EEFAA push edx
    CallAt(c, R32(0x9221A4u), 0x004EEFB1);  // 004EEFAB call [0x009221A4]
    Push(c, 0x0u);  // 004EEFB1 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEFB8);  // 004EEFB3 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEFB8 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EEFBD add esp, 0x0C
    if (c.eax != 0) {  // 004EEFC2 jz 0x004EEFD9
        c.eax = c.eax + 0x4u;  // 004EEFC4 add eax, 0x04
        c.eax = R32(c.eax);  // 004EEFC7 mov eax, [eax]
        Push(c, 0xBBC5A2Bu);  // 004EEFC9 push 0xBBC5A2B
        Push(c, c.eax);  // 004EEFCE push eax
        CallAt(c, R32(0x9221A4u), 0x004EEFD5);  // 004EEFCF call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EEFD5 add esp, 0x08
        return Ret(c);  // 004EEFD8 ret
    }
    c.eax = 0u;  // 004EEFD9 xor eax, eax
    c.eax = R32(c.eax);  // 004EEFDB mov eax, [eax]
    Push(c, 0xBBC5A2Bu);  // 004EEFDD push 0xBBC5A2B
    Push(c, c.eax);  // 004EEFE2 push eax
    CallAt(c, R32(0x9221A4u), 0x004EEFE9);  // 004EEFE3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EEFE9 add esp, 0x08
    return Ret(c);  // 004EEFEC ret
}

// BroLvl_kasspass_EndOn_Wait_KPA_ADDL01_HAW_AreyouDeaf (004EFFF0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("KPA_ADDL01_HAW_AreyouDeaf"); in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_Wait_KPA_ADDL01_HAW_AreyouDeaf(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EFFF0 push 0xFFFFFFFF
    Push(c, 0x346220u);  // 004EFFF2 push 0x346220
    c.eax = R32(c.fs_base);  // 004EFFF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFFFD push eax
    W32(c.fs_base, c.esp);  // 004EFFFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F0005 push ecx
    c.eax = R32(0x921DBCu);  // 004F0006 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F000D jz 0x004F0014
        c.eax = c.eax + 0x4u;  // 004F000F add eax, 0x04
        goto loc_004F0016;  // 004F0012 jmp 0x004F0016
    }
    c.eax = 0u;  // 004F0014 xor eax, eax
loc_004F0016:
    c.eax = R32(c.eax);  // 004F0016 mov eax, [eax]
    Push(c, 0x17A20E1u);  // 004F0018 push 0x17A20E1
    Push(c, c.eax);  // 004F001D push eax
    CallAt(c, R32(0x922188u), 0x004F0024);  // 004F001E call [0x00922188]
    Push(c, 0x41C00000u);  // 004F0024 push 0x41C00000
    CallAt(c, 0x0011E4F0, 0x004F002E);  // 004F0029 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F002E add esp, 0x0C
    Push(c, 0x7FFF00u);  // 004F0031 push 0x7FFF00
    c.ecx = c.esp + 0x4u;  // 004F0036 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004F003F);  // 004F003A call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F003F mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 004F0044 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 004F004A push 0x00
    Push(c, 0x0u);  // 004F004C push 0x00
    c.ecx = c.esp + 0x8u;  // 004F004E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F0052 push ecx
    Push(c, c.eax);  // 004F0053 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 004F0054 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x004F0062);  // 004F005C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004F0062 add esp, 0x10
    c.ecx = c.esp;  // 004F0065 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004F0068 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F0075);  // 004F0070 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004F0075 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004F0079 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004F0080 add esp, 0x10
    return Ret(c);  // 004F0083 ret
}

// BroLvl_kasspass_WaitTill_HashName_get_to_foxholes_2_complete (004F01B0): calls Scr_WaitTill, Scr_HashName ("get to foxholes 2 complete"), the script interface's Scr_QueueNotify
void BroLvl_kasspass_WaitTill_HashName_get_to_foxholes_2_complete(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004F01B0 push ecx
    c.eax = R32(0x921DBCu);  // 004F01B1 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 004F01B8 push esi
    if (ua != 0) {  // 004F01B9 jz 0x004F01C0
        c.ecx = c.eax + 0x4u;  // 004F01BB lea ecx, [eax+0x04]
        goto loc_004F01C2;  // 004F01BE jmp 0x004F01C2
    }
    c.ecx = 0u;  // 004F01C0 xor ecx, ecx
loc_004F01C2:
    c.eax = 0x43409A55u;  // 004F01C2 mov eax, 0x43409A55
    Push(c, c.eax);  // 004F01C7 push eax
    Push(c, c.ecx);  // 004F01C8 push ecx
    c.ecx = R32(c.ecx);  // 004F01C9 mov ecx, [ecx]
    c.eax = c.esp;  // 004F01CB mov eax, esp
    W32(c.eax, c.ecx);  // 004F01CD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F01D4);  // 004F01CF call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F01D4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F01D9 add esp, 0x08
    if (c.eax != 0) {  // 004F01DE jz 0x004F01E5
        c.esi = c.eax + 0x4u;  // 004F01E0 lea esi, [eax+0x04]
        goto loc_004F01E7;  // 004F01E3 jmp 0x004F01E7
    }
    c.esi = 0u;  // 004F01E5 xor esi, esi
loc_004F01E7:
    c.edx = c.esp + 0x4u;  // 004F01E7 lea edx, [esp+0x04]
    Push(c, 0x7FF840u);  // 004F01EB push 0x7FF840
    Push(c, c.edx);  // 004F01F0 push edx
    CallAt(c, 0x0011D890, 0x004F01F6);  // 004F01F1 call 0x0011D890
    c.eax = R32(c.eax);  // 004F01F6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004F01F8 mov ecx, [esi]
    Push(c, c.eax);  // 004F01FA push eax
    Push(c, c.ecx);  // 004F01FB push ecx
    CallAt(c, R32(0x9221A4u), 0x004F0202);  // 004F01FC call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004F0202 add esp, 0x10
    c.esi = Pop(c);  // 004F0205 pop esi
    c.ecx = Pop(c);  // 004F0206 pop ecx
    return Ret(c);  // 004F0207 ret
}

// BroLvl_kasspass_WaitTill_QueueNotify (004F1700): calls Scr_WaitTill, the script interface's Scr_QueueNotify, ScrField_Default_70C2E5BB, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0x342781BD, 0xA44F8D6B)
void BroLvl_kasspass_WaitTill_QueueNotify(X86Context& c) {
    Push(c, c.esi);  // 004F1700 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F1701 mov esi, [esp+0x08]
    c.eax = 0x6730AE8u;  // 004F1705 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004F170A push eax
    Push(c, c.ecx);  // 004F170B push ecx
    c.eax = c.esp;  // 004F170C mov eax, esp
    W32(c.eax, c.esi);  // 004F170E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F1715);  // 004F1710 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F1715 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x930u);  // 004F171A mov edx, [eax+0x930]
    c.esp = c.esp + 0x8u;  // 004F1720 add esp, 0x08
    c.edx = c.edx - 1u;  // 004F1723 dec edx
    W32(c.eax + 0x930u, c.edx);  // 004F1724 mov [eax+0x930], edx
    c.eax = R32(0x921DBCu);  // 004F172A mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F1731 jz 0x004F1738
        c.eax = c.eax + 0x4u;  // 004F1733 add eax, 0x04
        goto loc_004F173A;  // 004F1736 jmp 0x004F173A
    }
    c.eax = 0u;  // 004F1738 xor eax, eax
loc_004F173A:
    c.eax = R32(c.eax);  // 004F173A mov eax, [eax]
    Push(c, 0x342781BDu);  // 004F173C push 0x342781BD
    Push(c, c.eax);  // 004F1741 push eax
    CallAt(c, R32(0x9221A4u), 0x004F1748);  // 004F1742 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004F1748 add esp, 0x04
    c.eax = c.esp;  // 004F174B mov eax, esp
    W32(c.eax, c.esi);  // 004F174D mov [eax], esi
    CallAt(c, 0x0012B360, 0x004F1754);  // 004F174F call 0x0012B360
    c.ecx = R32(c.eax);  // 004F1754 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F1756 add esp, 0x04
    if (c.ecx != 0) {  // 004F175B jz 0x004F1770
        c.eax = 0x6B6FE7FAu;  // 004F175D mov eax, 0x6B6FE7FA
        Push(c, c.eax);  // 004F1762 push eax
        Push(c, c.ecx);  // 004F1763 push ecx
        c.eax = c.esp;  // 004F1764 mov eax, esp
        W32(c.eax, c.esi);  // 004F1766 mov [eax], esi
        CallAt(c, 0x0011E570, 0x004F176D);  // 004F1768 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004F176D add esp, 0x08
    }
    Push(c, 0xA44F8D6Bu);  // 004F1770 push 0xA44F8D6B
    Push(c, c.esi);  // 004F1775 push esi
    CallAt(c, R32(0x9221A4u), 0x004F177C);  // 004F1776 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F177C add esp, 0x08
    c.esi = Pop(c);  // 004F177F pop esi
    return Ret(c);  // 004F1780 ret
}

// BroLvl_kasspass_GetAngles_GetOrigin (004F23F0): calls the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_kasspass_GetAngles_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 004F23F0 sub esp, 0x30
    Push(c, c.esi);  // 004F23F3 push esi
    c.esi = R32(c.esp + 0x38u);  // 004F23F4 mov esi, [esp+0x38]
    c.eax = c.esp + 0x1Cu;  // 004F23F8 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 004F23FC push esi
    Push(c, c.eax);  // 004F23FD push eax
    CallAt(c, R32(0x922BA0u), 0x004F2404);  // 004F23FE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004F2404 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 004F2406 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F240A mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 004F240D mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 004F2411 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 004F2414 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004F2418 push esi
    Push(c, c.ecx);  // 004F2419 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 004F241A mov [esp+0x1C], eax
    CallAt(c, R32(0x922B20u), 0x004F2424);  // 004F241E call [0x00922B20]
    c.edx = R32(c.eax);  // 004F2424 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 004F2426 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F242A mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 004F242D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F2431 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x4Cu);  // 004F2434 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 004F2438 push eax
    c.ecx = c.esp + 0x18u;  // 004F2439 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F243D push ecx
    W32(c.esp + 0x30u, c.edx);  // 004F243E mov [esp+0x30], edx
    c.edx = c.esp + 0x28u;  // 004F2442 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F2446 push edx
    Push(c, 0x54E3B2B6u);  // 004F2447 push 0x54E3B2B6
    Push(c, c.esi);  // 004F244C push esi
    CallAt(c, R32(0x9224C0u), 0x004F2453);  // 004F244D call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F2453 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 004F2456 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 004F245B push eax
    Push(c, c.ecx);  // 004F245C push ecx
    c.eax = c.esp;  // 004F245D mov eax, esp
    W32(c.eax, c.esi);  // 004F245F mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F2466);  // 004F2461 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F2466 add esp, 0x08
    c.esi = Pop(c);  // 004F2469 pop esi
    c.esp = c.esp + 0x30u;  // 004F246A add esp, 0x30
    return Ret(c);  // 004F246D ret
}

// BroLvl_kasspass_ClearEntFlag4000000_GetAngles (004F2830): calls the script interface's GScr_ClearEntFlag4000000, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_kasspass_ClearEntFlag4000000_GetAngles(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F2830 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 004F2835 mov eax, [eax+0x880]
    c.esp = c.esp - 0x30u;  // 004F283B sub esp, 0x30
    Push(c, c.esi);  // 004F283E push esi
    Push(c, c.edi);  // 004F283F push edi
    Push(c, c.eax);  // 004F2840 push eax
    CallAt(c, R32(0x922A44u), 0x004F2847);  // 004F2841 call [0x00922A44]
    c.esi = R32(c.esp + 0x40u);  // 004F2847 mov esi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 004F284B add esp, 0x04
    c.edi = 0x54E3B2B6u;  // 004F284E mov edi, 0x54E3B2B6
loc_004F2853:
    c.ecx = c.esp + 0x20u;  // 004F2853 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 004F2857 push esi
    Push(c, c.ecx);  // 004F2858 push ecx
    CallAt(c, R32(0x922BA0u), 0x004F285F);  // 004F2859 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004F285F mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004F2861 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F2865 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004F2868 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F286C mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 004F286F lea eax, [esp+0x34]
    Push(c, c.esi);  // 004F2873 push esi
    Push(c, c.eax);  // 004F2874 push eax
    W32(c.esp + 0x20u, c.edx);  // 004F2875 mov [esp+0x20], edx
    CallAt(c, R32(0x922B20u), 0x004F287F);  // 004F2879 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F287F mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004F2881 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F2885 mov edx, [eax+0x04]
    c.ecx = R32(0x8C85DCu);  // 004F2888 mov ecx, [0x008C85DC]
    W32(c.esp + 0x28u, c.edx);  // 004F288E mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004F2892 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004F2895 push ecx
    c.edx = c.esp + 0x1Cu;  // 004F2896 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004F289A push edx
    W32(c.esp + 0x34u, c.eax);  // 004F289B mov [esp+0x34], eax
    c.eax = c.esp + 0x2Cu;  // 004F289F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004F28A3 push eax
    Push(c, 0x54E3B2B6u);  // 004F28A4 push 0x54E3B2B6
    Push(c, c.esi);  // 004F28A9 push esi
    CallAt(c, R32(0x9224C0u), 0x004F28B0);  // 004F28AA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004F28B0 add esp, 0x24
    Push(c, c.edi);  // 004F28B3 push edi
    Push(c, c.ecx);  // 004F28B4 push ecx
    c.eax = c.esp;  // 004F28B5 mov eax, esp
    W32(c.eax, c.esi);  // 004F28B7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F28BE);  // 004F28B9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F28BE add esp, 0x08
    goto loc_004F2853;  // 004F28C1 jmp 0x004F2853
}

// BroLvl_kasspass_GetHealth_WaitTill_4F3380 (004F3380): calls the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth (the same code as BroLvl_kasspass_GetHealth_WaitTill, 0x004EDBB0, of KASSPASS)
void BroLvl_kasspass_GetHealth_WaitTill_4F3380(X86Context& c) {
    Push(c, c.esi);  // 004F3380 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F3381 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004F3385 push edi
    Push(c, c.esi);  // 004F3386 push esi
    CallAt(c, R32(0x922B90u), 0x004F338D);  // 004F3387 call [0x00922B90]
    c.ecx = 0u;  // 004F338D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F338F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F3394 setnle cl
    c.eax = c.ecx;  // 004F3397 mov eax, ecx
    if (c.eax == 0) goto loc_004F33D3;  // 004F339B jz 0x004F33D3
    c.edi = 0xAC1C7BACu;  // 004F339D mov edi, 0xAC1C7BAC
loc_004F33A2:
    Push(c, c.edi);  // 004F33A2 push edi
    Push(c, c.ecx);  // 004F33A3 push ecx
    c.eax = c.esp;  // 004F33A4 mov eax, esp
    W32(c.eax, c.esi);  // 004F33A6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F33AD);  // 004F33A8 call 0x0011E570
    Push(c, c.esi);  // 004F33AD push esi
    CallAt(c, R32(0x922B90u), 0x004F33B4);  // 004F33AE call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004F33B4 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004F33B9 jle 0x004F33C5
        Push(c, c.esi);  // 004F33BB push esi
        CallAt(c, R32(0x9228D4u), 0x004F33C2);  // 004F33BC call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004F33C2 add esp, 0x04
    }
    Push(c, c.esi);  // 004F33C5 push esi
    CallAt(c, R32(0x922B90u), 0x004F33CC);  // 004F33C6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004F33CC add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004F33A2;  // 004F33D1 jnle 0x004F33A2
loc_004F33D3:
    c.edi = Pop(c);  // 004F33D3 pop edi
    c.esi = Pop(c);  // 004F33D4 pop esi
    return Ret(c);  // 004F33D5 ret
}

// BroLvl_kasspass_GetHealth_WaitTill_4F3E50 (004F3E50): calls the script interface's ScrEnt_GetHealth, Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_Vehicle_FireWeapon, the script interface's ScrEnt_GetHealth (the same code as BroLvl_kasspass_GetHealth_WaitTill, 0x004EDBB0, of KASSPASS)
void BroLvl_kasspass_GetHealth_WaitTill_4F3E50(X86Context& c) {
    Push(c, c.esi);  // 004F3E50 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F3E51 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004F3E55 push edi
    Push(c, c.esi);  // 004F3E56 push esi
    CallAt(c, R32(0x922B90u), 0x004F3E5D);  // 004F3E57 call [0x00922B90]
    c.ecx = 0u;  // 004F3E5D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004F3E5F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F3E64 setnle cl
    c.eax = c.ecx;  // 004F3E67 mov eax, ecx
    if (c.eax == 0) goto loc_004F3EA3;  // 004F3E6B jz 0x004F3EA3
    c.edi = 0xAC1C7BACu;  // 004F3E6D mov edi, 0xAC1C7BAC
loc_004F3E72:
    Push(c, c.edi);  // 004F3E72 push edi
    Push(c, c.ecx);  // 004F3E73 push ecx
    c.eax = c.esp;  // 004F3E74 mov eax, esp
    W32(c.eax, c.esi);  // 004F3E76 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F3E7D);  // 004F3E78 call 0x0011E570
    Push(c, c.esi);  // 004F3E7D push esi
    CallAt(c, R32(0x922B90u), 0x004F3E84);  // 004F3E7E call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004F3E84 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 004F3E89 jle 0x004F3E95
        Push(c, c.esi);  // 004F3E8B push esi
        CallAt(c, R32(0x9228D4u), 0x004F3E92);  // 004F3E8C call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004F3E92 add esp, 0x04
    }
    Push(c, c.esi);  // 004F3E95 push esi
    CallAt(c, R32(0x922B90u), 0x004F3E9C);  // 004F3E96 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004F3E9C add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004F3E72;  // 004F3EA1 jnle 0x004F3E72
loc_004F3EA3:
    c.edi = Pop(c);  // 004F3EA3 pop edi
    c.esi = Pop(c);  // 004F3EA4 pop esi
    return Ret(c);  // 004F3EA5 ret
}

// BroLvl_kasspass_EndOnString_Wait_player_in_foxhole (004F5970): calls Scr_EndOnString ("player in foxhole"), Scr_Wait, the script interface's ScrSentient_SetInt_30, Scr_StartThread_ent_f_f_PROLOGUE; threads of BroScr_TurretStutterCall
void BroLvl_kasspass_EndOnString_Wait_player_in_foxhole(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004F5970 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x8u;  // 004F5975 sub esp, 0x08
    if (c.eax != 0) {  // 004F597A jz 0x004F5981
        c.ecx = c.eax + 0x4u;  // 004F597C lea ecx, [eax+0x04]
        goto loc_004F5983;  // 004F597F jmp 0x004F5983
    }
    c.ecx = 0u;  // 004F5981 xor ecx, ecx
loc_004F5983:
    Push(c, 0x8003B0u);  // 004F5983 push 0x8003B0
    Push(c, c.ecx);  // 004F5988 push ecx
    c.ecx = R32(c.ecx);  // 004F5989 mov ecx, [ecx]
    c.eax = c.esp;  // 004F598B mov eax, esp
    W32(c.eax, c.ecx);  // 004F598D mov [eax], ecx
    CallAt(c, 0x0011D930, 0x004F5994);  // 004F598F call 0x0011D930
    Push(c, 0x41A00000u);  // 004F5994 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x004F599E);  // 004F5999 call 0x0011E4F0
    c.edx = R32(0x921DD0u);  // 004F599E mov edx, [0x00921DD0]
    Push(c, 0x0u);  // 004F59A4 push 0x00
    Push(c, c.edx);  // 004F59A6 push edx
    CallAt(c, R32(0x922E0Cu), 0x004F59AD);  // 004F59A7 call [0x00922E0C]
    c.edx = R32(0x921DBCu);  // 004F59AD mov edx, [0x00921DBC]
    LoadSS(c, 0, R32(0x83EAF4u));  // 004F59B3 movss xmm0, dword ptr [0x0083EAF4]
    c.esp = c.esp + 0x14u;  // 004F59BB add esp, 0x14
    c.eax = c.esp;  // 004F59BE lea eax, [esp]
    Push(c, c.eax);  // 004F59C1 push eax
    c.ecx = c.esp + 0x8u;  // 004F59C2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F59C6 push ecx
    Push(c, c.ecx);  // 004F59C7 push ecx
    c.ecx = R32(c.edx + 0x9B4u);  // 004F59C8 mov ecx, [edx+0x9B4]
    c.eax = c.esp;  // 004F59CE mov eax, esp
    Push(c, 0x13F550u);  // 004F59D0 push 0x13F550
    Push(c, 0x0u);  // 004F59D5 push 0x00
    Push(c, 0x0u);  // 004F59D7 push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F59D9 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004F59DF movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x0u);  // 004F59E7 push 0x00
    Push(c, 0x0u);  // 004F59E9 push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F59EB movss [esp+0x24], xmm0
    W32(c.eax, c.ecx);  // 004F59F1 mov [eax], ecx
    CallAt(c, 0x0045A8C0, 0x004F59F8);  // 004F59F3 call 0x0045A8C0
    c.esp = c.esp + 0x28u;  // 004F59F8 add esp, 0x28
    return Ret(c);  // 004F59FB ret
}

// BroLvl_kasspass_WaitTill_ScrIface_Jump9E8 (004F6C00): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify (notify hash 0xB660FB48)
void BroLvl_kasspass_WaitTill_ScrIface_Jump9E8(X86Context& c) {
    Push(c, c.esi);  // 004F6C00 push esi
    Push(c, c.edi);  // 004F6C01 push edi
    c.eax = 0xCE270885u;  // 004F6C02 mov eax, 0xCE270885
    Push(c, c.eax);  // 004F6C07 push eax
    Push(c, c.ecx);  // 004F6C08 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004F6C09 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 004F6C0D mov eax, esp
    W32(c.eax, c.ecx);  // 004F6C0F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F6C16);  // 004F6C11 call 0x0011E570
    c.edi = R32(c.esp + 0x14u);  // 004F6C16 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004F6C1A push edi
    CallAt(c, 0x0011DB20, 0x004F6C20);  // 004F6C1B call 0x0011DB20
    c.esi = c.eax;  // 004F6C20 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F6C22 add esp, 0x0C
    if (c.esi == 0) {  // 004F6C27 jnz 0x004F6C2E
        c.esi = 0x922E94u;  // 004F6C29 mov esi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 004F6C2E push 0xB086F30
    c.ecx = c.esi;  // 004F6C33 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F6C3A);  // 004F6C35 call 0x0011DB70
    if (c.eax == 0) {  // 004F6C3C jnz 0x004F6C59
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004F6C3E mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 004F6C44 mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 004F6C48 mov eax, [esp+0x10]
        Push(c, c.eax);  // 004F6C4C push eax
        Push(c, 0xB086F30u);  // 004F6C4D push 0xB086F30
        c.ecx = c.esi;  // 004F6C52 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F6C59);  // 004F6C54 call 0x0011EA10
    }
    Push(c, 0xB660FB48u);  // 004F6C59 push 0xB660FB48
    Push(c, c.edi);  // 004F6C5E push edi
    W8(c.eax, uint8_t(0x0u));  // 004F6C5F mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9221A4u), 0x004F6C68);  // 004F6C62 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F6C68 add esp, 0x08
    c.edi = Pop(c);  // 004F6C6B pop edi
    c.esi = Pop(c);  // 004F6C6C pop esi
    return Ret(c);  // 004F6C6D ret
}

// BroLvl_kasspass_RandomFloat_Wait (004F77B9): calls the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_GetTime, ScrField_0726AFFB_KASSPASS, the script interface's GScr_Unlink, ScrField_0726AFFB_KASSPASS, the script interface's GScr_Delete, ScrField_F1FEA246_KASSPASS; in an SEH frame, its script strings released
void BroLvl_kasspass_RandomFloat_Wait(X86Context& c) {
    c.esp = c.esp;  // 004F77B9 lea esp, [esp]
loc_004F77C0:
    Push(c, 0x3ECCCCCDu);  // 004F77C0 push 0x3ECCCCCD
    CallAt(c, R32(0x922230u), 0x004F77CB);  // 004F77C5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F77CB fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 004F77D1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F77D9);  // 004F77D4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F77D9 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x004F77E2);  // 004F77DC call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_004F77C0;  // 004F77E4 jl 0x004F77C0
    Push(c, c.ecx);  // 004F77E6 push ecx
    c.eax = c.esp;  // 004F77E7 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F77E9 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F77ED mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F77F4);  // 004F77EF call 0x004F32E0
    c.ecx = R32(c.eax);  // 004F77F4 mov ecx, [eax]
    Push(c, c.ecx);  // 004F77F6 push ecx
    CallAt(c, R32(0x92250Cu), 0x004F77FD);  // 004F77F7 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 004F77FD add esp, 0x04
    c.eax = c.esp;  // 004F7800 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F7802 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7806 mov [eax], esi
    CallAt(c, 0x004F32E0, 0x004F780D);  // 004F7808 call 0x004F32E0
    c.edx = R32(c.eax);  // 004F780D mov edx, [eax]
    Push(c, c.edx);  // 004F780F push edx
    CallAt(c, R32(0x922540u), 0x004F7816);  // 004F7810 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004F7816 add esp, 0x08
    goto loc_004F785C;  // 004F7819 jmp 0x004F785C
loc_004F785C:
    Push(c, c.ecx);  // 004F785C push ecx
    c.eax = c.esp;  // 004F785D mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004F785F mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 004F7863 mov [eax], esi
    CallAt(c, 0x004F3240, 0x004F786A);  // 004F7865 call 0x004F3240
    c.esp = c.esp + 0x4u;  // 004F786A add esp, 0x04
    W8(c.eax, uint8_t(0x0u));  // 004F786D mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x48u);  // 004F7870 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 004F7874 pop edi
    c.esi = Pop(c);  // 004F7875 pop esi
    W32(c.fs_base, c.ecx);  // 004F7876 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F787D pop ebx
    c.esp = c.esp + 0x48u;  // 004F787E add esp, 0x48
    return Ret(c);  // 004F7881 ret
}

// BroLvl_kasspass_HashName_QueueNotify_stop_scripted_targetting (004FFC20): calls Scr_HashName ("stop scripted targetting"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, 0x4F95E0, the script interface's Scr_QueueNotify
void BroLvl_kasspass_HashName_QueueNotify_stop_scripted_targetting(X86Context& c) {
    Push(c, c.ecx);  // 004FFC20 push ecx
    Push(c, c.esi);  // 004FFC21 push esi
    Push(c, c.edi);  // 004FFC22 push edi
    c.eax = c.esp + 0x8u;  // 004FFC23 lea eax, [esp+0x08]
    Push(c, 0x800B80u);  // 004FFC27 push 0x800B80
    Push(c, c.eax);  // 004FFC2C push eax
    CallAt(c, 0x0011D890, 0x004FFC32);  // 004FFC2D call 0x0011D890
    c.eax = R32(c.eax);  // 004FFC32 mov eax, [eax]
    c.edi = R32(c.esp + 0x18u);  // 004FFC34 mov edi, [esp+0x18]
    Push(c, c.eax);  // 004FFC38 push eax
    Push(c, c.edi);  // 004FFC39 push edi
    CallAt(c, R32(0x9221A4u), 0x004FFC40);  // 004FFC3A call [0x009221A4]
    c.esi = R32(c.esp + 0x24u);  // 004FFC40 mov esi, [esp+0x24]
    Push(c, 0x32u);  // 004FFC44 push 0x32
    Push(c, c.esi);  // 004FFC46 push esi
    CallAt(c, R32(0x922B94u), 0x004FFC4D);  // 004FFC47 call [0x00922B94]
    c.ecx = R32(0x922EC0u);  // 004FFC4D mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x18u;  // 004FFC53 add esp, 0x18
    Push(c, c.ecx);  // 004FFC56 push ecx
    Push(c, c.ecx);  // 004FFC57 push ecx
    c.eax = c.esp;  // 004FFC58 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004FFC5A mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 004FFC5D movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004FFC65 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 004FFC6B mov edx, [esp+0x18]
    Push(c, c.edx);  // 004FFC6F push edx
    Push(c, c.ecx);  // 004FFC70 push ecx
    c.eax = c.esp;  // 004FFC71 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 004FFC73 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004FFC76 push ecx
    c.eax = c.esp;  // 004FFC77 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004FFC79 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004FFC7C push ecx
    c.eax = c.esp;  // 004FFC7D mov eax, esp
    W32(c.eax, c.esi);  // 004FFC7F mov [eax], esi
    Push(c, c.ecx);  // 004FFC81 push ecx
    c.eax = c.esp;  // 004FFC82 mov eax, esp
    W32(c.eax, c.edi);  // 004FFC84 mov [eax], edi
    CallAt(c, 0x004F95E0, 0x004FFC8B);  // 004FFC86 call 0x004F95E0
    Push(c, 0x6730AE8u);  // 004FFC8B push 0x6730AE8
    Push(c, c.esi);  // 004FFC90 push esi
    CallAt(c, R32(0x9221A4u), 0x004FFC97);  // 004FFC91 call [0x009221A4]
    c.esp = c.esp + 0x24u;  // 004FFC97 add esp, 0x24
    c.edi = Pop(c);  // 004FFC9A pop edi
    c.esi = Pop(c);  // 004FFC9B pop esi
    c.ecx = Pop(c);  // 004FFC9C pop ecx
    return Ret(c);  // 004FFC9D ret
}

// BroLvl_kasspass_EndOn_StartThreadFunctor1_stop_magic_bullet_shield (00501030): calls the script interface's Scr_EndOn, Scr_StartThreadFunctor1, the script interface's Scr_RandomIntRange, Scr_Wait, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify; threads of BroScr_MagicBulletShieldDefault
void BroLvl_kasspass_EndOn_StartThreadFunctor1_stop_magic_bullet_shield(X86Context& c) {
    Push(c, c.esi);  // 00501030 push esi
    c.esi = R32(c.esp + 0x8u);  // 00501031 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00501035 push 0x6730AE8
    Push(c, c.esi);  // 0050103A push esi
    CallAt(c, R32(0x922188u), 0x00501041);  // 0050103B call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00501041 add esp, 0x04
    c.eax = c.esp;  // 00501044 mov eax, esp
    Push(c, 0x1A95A0u);  // 00501046 push 0x1A95A0
    Push(c, 0x0u);  // 0050104B push 0x00
    Push(c, 0x0u);  // 0050104D push 0x00
    Push(c, 0x0u);  // 0050104F push 0x00
    Push(c, 0x0u);  // 00501051 push 0x00
    W32(c.eax, c.esi);  // 00501053 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0050105A);  // 00501055 call 0x0011A910
    c.eax = R32(c.esp + 0x28u);  // 0050105A mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x24u);  // 0050105E mov ecx, [esp+0x24]
    Push(c, c.eax);  // 00501062 push eax
    Push(c, c.ecx);  // 00501063 push ecx
    CallAt(c, R32(0x922234u), 0x0050106A);  // 00501064 call [0x00922234]
    c.esp = c.esp + 0x1Cu;  // 0050106A add esp, 0x1C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050106D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00501071 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0050107B);  // 00501076 call 0x0011E4F0
    c.edx = c.esp + 0xCu;  // 0050107B lea edx, [esp+0x0C]
    Push(c, 0x7F64F4u);  // 0050107F push 0x7F64F4
    Push(c, c.edx);  // 00501084 push edx
    CallAt(c, 0x0011D890, 0x0050108A);  // 00501085 call 0x0011D890
    c.eax = R32(c.eax);  // 0050108A mov eax, [eax]
    Push(c, c.eax);  // 0050108C push eax
    Push(c, c.esi);  // 0050108D push esi
    CallAt(c, R32(0x9221A4u), 0x00501094);  // 0050108E call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 00501094 add esp, 0x14
    c.esi = Pop(c);  // 00501097 pop esi
    return Ret(c);  // 00501098 ret
}

// BroLvl_kasspass_ScrIface_Alloc_CreateThread_KPA_E05L01_HAS_WellWeCant (00503000): calls 0x4FBB80 ("KPA_E05L01_HAS_WellWeCant"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_kasspass_ScrIface_Alloc_CreateThread_KPA_E05L01_HAS_WellWeCant(X86Context& c) {
    Push(c, c.ecx);  // 00503000 push ecx
    Push(c, c.esi);  // 00503001 push esi
    Push(c, c.ecx);  // 00503002 push ecx
    c.ecx = c.esp;  // 00503003 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00503005 mov [esp+0x08], esp
    Push(c, 0x800E98u);  // 00503009 push 0x800E98
    CallAt(c, 0x0011EB50, 0x00503013);  // 0050300E call 0x0011EB50
    Push(c, c.ecx);  // 00503013 push ecx
    c.ecx = R32(0x921DBCu);  // 00503014 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 0050301A mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00503020 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00503022 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00503026 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x0050302D);  // 00503028 call 0x004FBB80
    c.eax = R32(0x921DBCu);  // 0050302D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00503032 add esp, 0x08
    if (c.eax != 0) {  // 00503037 jz 0x0050303E
        c.eax = c.eax + 0x4u;  // 00503039 add eax, 0x04
        goto loc_00503040;  // 0050303C jmp 0x00503040
    }
    c.eax = 0u;  // 0050303E xor eax, eax
loc_00503040:
    c.esi = R32(c.eax);  // 00503040 mov esi, [eax]
    Push(c, 0xCu);  // 00503042 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050304A);  // 00503044 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050304A add esp, 0x04
    if (c.eax != 0) {  // 0050304F jz 0x00503063
        W32(c.eax, 0x7F5BA0u);  // 00503051 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F61B0u);  // 00503057 mov dword ptr [eax+0x04], 0x4F61B0
        W32(c.eax + 0x8u, c.esi);  // 0050305E mov [eax+0x08], esi
        goto loc_00503065;  // 00503061 jmp 0x00503065
    }
    c.eax = 0u;  // 00503063 xor eax, eax
loc_00503065:
    Push(c, 0x0u);  // 00503065 push 0x00
    Push(c, c.eax);  // 00503067 push eax
    Push(c, c.esi);  // 00503068 push esi
    Push(c, 0x0u);  // 00503069 push 0x00
    Push(c, 0x0u);  // 0050306B push 0x00
    Push(c, 0x0u);  // 0050306D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00503075);  // 0050306F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00503075 add esp, 0x18
    c.esi = Pop(c);  // 00503078 pop esi
    c.ecx = Pop(c);  // 00503079 pop ecx
    return Ret(c);  // 0050307A ret
}

// BroLvl_kasspass_RandomFloat_Wait_503D2D (00503D2D): calls the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize, BroLvl_kasserine_pass_ForceKillOnDeath
void BroLvl_kasspass_RandomFloat_Wait_503D2D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00503D2D lea ecx, [ecx]
loc_00503D30:
    Push(c, 0x40800000u);  // 00503D30 push 0x40800000
    CallAt(c, R32(0x922230u), 0x00503D3B);  // 00503D35 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00503D3B fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 00503D41 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00503D49);  // 00503D44 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 00503D49 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00503D4D push eax
    CallAt(c, R32(0x92222Cu), 0x00503D54);  // 00503D4E call [0x0092222C]
    LoadSS(c, 0, R32(0x83EBC4u));  // 00503D54 movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x4u;  // 00503D5C add esp, 0x04
    c.esi = c.eax;  // 00503D5F mov esi, eax
    c.eax = c.esp;  // 00503D61 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00503D63 mov [esp+0x30], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00503D67 mov byte ptr [eax], bl
    Push(c, c.ecx);  // 00503D69 push ecx
    c.eax = c.esp;  // 00503D6A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00503D6C mov [esp+0x34], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00503D70 movss [eax], xmm0
    Push(c, c.ecx);  // 00503D74 push ecx
    c.eax = c.esp;  // 00503D75 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00503D77 mov byte ptr [eax], 0x01
    ua = c.esi; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x38u, c.esp);  // 00503D7E mov [esp+0x38], esp
    if (ua >= ub) {  // 00503D82 jb 0x00503D95
        c.edx = c.esi + 0x4u;  // 00503D84 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00503D87 push edx
        c.eax = c.esi + 0x1u;  // 00503D88 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00503D8B push eax
        c.ecx = c.esp + 0x24u;  // 00503D8C lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00503D95);  // 00503D90 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00503D95 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + c.esi * 4);  // 00503D99 mov edx, [ecx+esi*4]
    Push(c, c.ecx);  // 00503D9C push ecx
    c.eax = c.ecx + c.esi * 4;  // 00503D9D lea eax, [ecx+esi*4]
    c.ecx = c.esp;  // 00503DA0 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00503DA2 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00503DA6 push ecx
    c.eax = c.esp;  // 00503DA7 mov eax, esp
    W32(c.ecx, c.edx);  // 00503DA9 mov [ecx], edx
    W32(c.esp + 0x40u, c.esp);  // 00503DAB mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00503DAF mov [eax], edi
    CallAt(c, 0x004F99F0, 0x00503DB6);  // 00503DB1 call 0x004F99F0
    c.esp = c.esp + 0x14u;  // 00503DB6 add esp, 0x14
    goto loc_00503D30;  // 00503DB9 jmp 0x00503D30
}

// BroLvl_kasspass_EndOn_WaitTillOutputEnt_ORAN (00503DC0): calls the script interface's Scr_EndOn, Scr_WaitTillOutputEnt_ORAN, Scr_StartThread_ent_ent_ent_KASSPASS
void BroLvl_kasspass_EndOn_WaitTillOutputEnt_ORAN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 00503DC0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0xCu;  // 00503DC5 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00503DCA push esi
    Push(c, c.edi);  // 00503DCB push edi
    if (ua != 0) {  // 00503DCC jz 0x00503DD3
        c.eax = c.eax + 0x4u;  // 00503DCE add eax, 0x04
        goto loc_00503DD5;  // 00503DD1 jmp 0x00503DD5
    }
    c.eax = 0u;  // 00503DD3 xor eax, eax
loc_00503DD5:
    c.eax = R32(c.eax);  // 00503DD5 mov eax, [eax]
    Push(c, 0x7CA07B73u);  // 00503DD7 push 0x7CA07B73
    Push(c, c.eax);  // 00503DDC push eax
    CallAt(c, R32(0x922188u), 0x00503DE3);  // 00503DDD call [0x00922188]
    c.edi = R32(c.esp + 0x20u);  // 00503DE3 mov edi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00503DE7 add esp, 0x08
    W32(c.esp + 0x8u, 0x0u);  // 00503DEA mov dword ptr [esp+0x08], 0x00
    c.esi = 0x262A34D8u;  // 00503DF2 mov esi, 0x262A34D8
    W32(c.esp + 0xCu, 0xDu);  // 00503DF7 mov dword ptr [esp+0x0C], 0x0D
    W32(c.esp + 0x10u, 0x7u);  // 00503DFF mov dword ptr [esp+0x10], 0x07
loc_00503E07:
    c.eax = c.esp + 0x8u;  // 00503E07 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00503E0B push eax
    Push(c, c.esi);  // 00503E0C push esi
    Push(c, c.ecx);  // 00503E0D push ecx
    c.eax = c.esp;  // 00503E0E mov eax, esp
    W32(c.eax, c.edi);  // 00503E10 mov [eax], edi
    CallAt(c, 0x004B1590, 0x00503E17);  // 00503E12 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 00503E17 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00503E1A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00503E1E push ecx
    c.edx = c.esp + 0x14u;  // 00503E1F lea edx, [esp+0x14]
    Push(c, c.edx);  // 00503E23 push edx
    Push(c, c.ecx);  // 00503E24 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00503E25 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00503E29 mov eax, esp
    Push(c, 0x4F21F0u);  // 00503E2B push 0x4F21F0
    Push(c, 0x0u);  // 00503E30 push 0x00
    Push(c, 0x0u);  // 00503E32 push 0x00
    Push(c, 0x0u);  // 00503E34 push 0x00
    Push(c, 0x0u);  // 00503E36 push 0x00
    W32(c.eax, c.ecx);  // 00503E38 mov [eax], ecx
    CallAt(c, 0x0052CBD0, 0x00503E3F);  // 00503E3A call 0x0052CBD0
    c.esp = c.esp + 0x20u;  // 00503E3F add esp, 0x20
    goto loc_00503E07;  // 00503E42 jmp 0x00503E07
}

// Scr_CallThread_ent_b_KASSPASS (0052CB60): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames
void Scr_CallThread_ent_b_KASSPASS(X86Context& c) {
    Push(c, 0x10u);  // 0052CB60 push 0x10
    CallAt(c, R32(0x922928u), 0x0052CB68);  // 0052CB62 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CB68 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CB6C add esp, 0x04
    if (c.eax != 0) {  // 0052CB71 jz 0x0052CB8E
        c.edx = R32(c.esp + 0x14u);  // 0052CB73 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CB77 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CB7A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4ADCu);  // 0052CB7E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x8u, c.ecx);  // 0052CB84 mov [eax+0x08], ecx
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0052CB87 mov dl, byte ptr [edx]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0052CB89 mov byte ptr [eax+0x0C], dl
        goto loc_0052CB90;  // 0052CB8C jmp 0x0052CB90
    }
    c.eax = 0u;  // 0052CB8E xor eax, eax
loc_0052CB90:
    c.edx = R32(c.esp + 0x4u);  // 0052CB90 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052CB94 push esi
    Push(c, c.edx);  // 0052CB95 push edx
    c.edx = R32(c.esp + 0x10u);  // 0052CB96 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052CB9A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052CB9B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052CB9F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CBA0 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052CBA4 push eax
    Push(c, c.ecx);  // 0052CBA5 push ecx
    Push(c, c.edx);  // 0052CBA6 push edx
    CallAt(c, R32(0x922168u), 0x0052CBAD);  // 0052CBA7 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052CBAD add esp, 0x18
    c.esi = c.eax;  // 0052CBB0 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052CBB8);  // 0052CBB2 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052CBBA jz 0x0052CBC6
        Push(c, 0x0u);  // 0052CBBC push 0x00
        CallAt(c, 0x0011E540, 0x0052CBC3);  // 0052CBBE call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052CBC3 add esp, 0x04
    }
    c.eax = c.esi;  // 0052CBC6 mov eax, esi
    c.esi = Pop(c);  // 0052CBC8 pop esi
    return Ret(c);  // 0052CBC9 ret
}

// Scr_CallThread_ent_i_i_KASSPASS (0052CE50): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames
void Scr_CallThread_ent_i_i_KASSPASS(X86Context& c) {
    Push(c, 0x14u);  // 0052CE50 push 0x14
    CallAt(c, R32(0x922928u), 0x0052CE58);  // 0052CE52 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CE58 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CE5C add esp, 0x04
    if (c.eax != 0) {  // 0052CE61 jz 0x0052CE87
        c.edx = R32(c.esp + 0x14u);  // 0052CE63 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CE67 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CE6A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB9Cu);  // 0052CE6E mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x8u, c.ecx);  // 0052CE74 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052CE77 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052CE79 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052CE7C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052CE80 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052CE82 mov [eax+0x10], edx
        goto loc_0052CE89;  // 0052CE85 jmp 0x0052CE89
    }
    c.eax = 0u;  // 0052CE87 xor eax, eax
loc_0052CE89:
    c.edx = R32(c.esp + 0x4u);  // 0052CE89 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052CE8D push esi
    Push(c, c.edx);  // 0052CE8E push edx
    c.edx = R32(c.esp + 0x10u);  // 0052CE8F mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052CE93 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052CE94 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052CE98 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CE99 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052CE9D push eax
    Push(c, c.ecx);  // 0052CE9E push ecx
    Push(c, c.edx);  // 0052CE9F push edx
    CallAt(c, R32(0x922168u), 0x0052CEA6);  // 0052CEA0 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052CEA6 add esp, 0x18
    c.esi = c.eax;  // 0052CEA9 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052CEB1);  // 0052CEAB call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052CEB3 jz 0x0052CEBF
        Push(c, 0x0u);  // 0052CEB5 push 0x00
        CallAt(c, 0x0011E540, 0x0052CEBC);  // 0052CEB7 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052CEBC add esp, 0x04
    }
    c.eax = c.esi;  // 0052CEBF mov eax, esi
    c.esi = Pop(c);  // 0052CEC1 pop esi
    return Ret(c);  // 0052CEC2 ret
}

// Scr_CallThread_ent_i_i_KASSPASS_52CED0 (0052CED0): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (the same code as Scr_CallThread_ent_i_i_KASSPASS, 0x0052CE50, of KASSPASS)
void Scr_CallThread_ent_i_i_KASSPASS_52CED0(X86Context& c) {
    Push(c, 0x14u);  // 0052CED0 push 0x14
    CallAt(c, R32(0x922928u), 0x0052CED8);  // 0052CED2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CED8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CEDC add esp, 0x04
    if (c.eax != 0) {  // 0052CEE1 jz 0x0052CF07
        c.edx = R32(c.esp + 0x14u);  // 0052CEE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CEE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CEEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4AF4u);  // 0052CEEE mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x8u, c.ecx);  // 0052CEF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052CEF7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052CEF9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052CEFC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052CF00 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052CF02 mov [eax+0x10], edx
        goto loc_0052CF09;  // 0052CF05 jmp 0x0052CF09
    }
    c.eax = 0u;  // 0052CF07 xor eax, eax
loc_0052CF09:
    c.edx = R32(c.esp + 0x4u);  // 0052CF09 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052CF0D push esi
    Push(c, c.edx);  // 0052CF0E push edx
    c.edx = R32(c.esp + 0x10u);  // 0052CF0F mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052CF13 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052CF14 mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052CF18 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CF19 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052CF1D push eax
    Push(c, c.ecx);  // 0052CF1E push ecx
    Push(c, c.edx);  // 0052CF1F push edx
    CallAt(c, R32(0x922168u), 0x0052CF26);  // 0052CF20 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052CF26 add esp, 0x18
    c.esi = c.eax;  // 0052CF29 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052CF31);  // 0052CF2B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052CF33 jz 0x0052CF3F
        Push(c, 0x0u);  // 0052CF35 push 0x00
        CallAt(c, 0x0011E540, 0x0052CF3C);  // 0052CF37 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052CF3C add esp, 0x04
    }
    c.eax = c.esi;  // 0052CF3F mov eax, esi
    c.esi = Pop(c);  // 0052CF41 pop esi
    return Ret(c);  // 0052CF42 ret
}

// Scr_CallThread_ent_hash_KASSPASS_52D080 (0052D080): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (the same code as Scr_CallThread_ent_hash_ORAN, 0x004B08E0, of ORAN)
void Scr_CallThread_ent_hash_KASSPASS_52D080(X86Context& c) {
    Push(c, 0x10u);  // 0052D080 push 0x10
    CallAt(c, R32(0x922928u), 0x0052D088);  // 0052D082 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D088 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052D08C add esp, 0x04
    if (c.eax != 0) {  // 0052D091 jz 0x0052D0AE
        c.edx = R32(c.esp + 0x14u);  // 0052D093 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052D097 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052D09A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB54u);  // 0052D09E mov dword ptr [eax], 0x7FFB54
        W32(c.eax + 0x8u, c.ecx);  // 0052D0A4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052D0A7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052D0A9 mov [eax+0x0C], edx
        goto loc_0052D0B0;  // 0052D0AC jmp 0x0052D0B0
    }
    c.eax = 0u;  // 0052D0AE xor eax, eax
loc_0052D0B0:
    c.edx = R32(c.esp + 0x4u);  // 0052D0B0 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052D0B4 push esi
    Push(c, c.edx);  // 0052D0B5 push edx
    c.edx = R32(c.esp + 0x10u);  // 0052D0B6 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052D0BA push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052D0BB mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052D0BF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D0C0 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052D0C4 push eax
    Push(c, c.ecx);  // 0052D0C5 push ecx
    Push(c, c.edx);  // 0052D0C6 push edx
    CallAt(c, R32(0x922168u), 0x0052D0CD);  // 0052D0C7 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052D0CD add esp, 0x18
    c.esi = c.eax;  // 0052D0D0 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052D0D8);  // 0052D0D2 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052D0DA jz 0x0052D0E6
        Push(c, 0x0u);  // 0052D0DC push 0x00
        CallAt(c, 0x0011E540, 0x0052D0E3);  // 0052D0DE call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052D0E3 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D0E6 mov eax, esi
    c.esi = Pop(c);  // 0052D0E8 pop esi
    return Ret(c);  // 0052D0E9 ret
}

// Scr_CallThread_ent_hash_KASSPASS_52D0F0 (0052D0F0): calls the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames (the same code as Scr_CallThread_ent_hash_ORAN, 0x004B08E0, of ORAN)
void Scr_CallThread_ent_hash_KASSPASS_52D0F0(X86Context& c) {
    Push(c, 0x10u);  // 0052D0F0 push 0x10
    CallAt(c, R32(0x922928u), 0x0052D0F8);  // 0052D0F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D0F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052D0FC add esp, 0x04
    if (c.eax != 0) {  // 0052D101 jz 0x0052D11E
        c.edx = R32(c.esp + 0x14u);  // 0052D103 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052D107 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052D10A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A1Cu);  // 0052D10E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x8u, c.ecx);  // 0052D114 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052D117 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052D119 mov [eax+0x0C], edx
        goto loc_0052D120;  // 0052D11C jmp 0x0052D120
    }
    c.eax = 0u;  // 0052D11E xor eax, eax
loc_0052D120:
    c.edx = R32(c.esp + 0x4u);  // 0052D120 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0052D124 push esi
    Push(c, c.edx);  // 0052D125 push edx
    c.edx = R32(c.esp + 0x10u);  // 0052D126 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0052D12A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0052D12B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 0052D12F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D130 mov ecx, [esp+0x1C]
    Push(c, c.eax);  // 0052D134 push eax
    Push(c, c.ecx);  // 0052D135 push ecx
    Push(c, c.edx);  // 0052D136 push edx
    CallAt(c, R32(0x922168u), 0x0052D13D);  // 0052D137 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0052D13D add esp, 0x18
    c.esi = c.eax;  // 0052D140 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0052D148);  // 0052D142 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0052D14A jz 0x0052D156
        Push(c, 0x0u);  // 0052D14C push 0x00
        CallAt(c, 0x0011E540, 0x0052D153);  // 0052D14E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0052D153 add esp, 0x04
    }
    c.eax = c.esi;  // 0052D156 mov eax, esi
    c.esi = Pop(c);  // 0052D158 pop esi
    return Ret(c);  // 0052D159 ret
}

// Scr_WaitTillOutputEnt_KASSPASS_52D8C0 (0052D8C0): calls Scr_WaitTill, the script interface's GScr_EntHasNotifyListener; in an SEH frame, its script strings released (the same code as Scr_WaitTillOutputEnt_ORAN, 0x004B1590, of ORAN)
void Scr_WaitTillOutputEnt_KASSPASS_52D8C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D8C0 push 0xFFFFFFFF
    Push(c, 0x3491C8u);  // 0052D8C2 push 0x3491C8
    c.eax = R32(c.fs_base);  // 0052D8C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D8CD push eax
    W32(c.fs_base, c.esp);  // 0052D8CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0052D8D5 sub esp, 0x10
    Push(c, c.ebx);  // 0052D8D8 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 0052D8D9 mov ebx, [esp+0x2C]
    c.eax = R32(c.ebx);  // 0052D8DD mov eax, [ebx]
    Push(c, c.esi);  // 0052D8DF push esi
    Push(c, c.edi);  // 0052D8E0 push edi
    W32(c.esp + 0xCu, 0x8000D8u);  // 0052D8E1 mov dword ptr [esp+0x0C], 0x8000D8
    W32(c.esp + 0x18u, c.eax);  // 0052D8E9 mov [esp+0x18], eax
    c.esi = R32(c.esp + 0x30u);  // 0052D8ED mov esi, [esp+0x30]
    c.edi = R32(c.esp + 0x2Cu);  // 0052D8F1 mov edi, [esp+0x2C]
    Push(c, c.esi);  // 0052D8F5 push esi
    Push(c, c.ecx);  // 0052D8F6 push ecx
    c.eax = c.esp;  // 0052D8F7 mov eax, esp
    W32(c.esp + 0x2Cu, 0x0u);  // 0052D8F9 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x3Cu, c.esp);  // 0052D901 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0052D905 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0052D90C);  // 0052D907 call 0x0011E570
    c.ecx = c.esp + 0x14u;  // 0052D90C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0052D910 push ecx
    Push(c, c.esi);  // 0052D911 push esi
    Push(c, c.edi);  // 0052D912 push edi
    CallAt(c, R32(0x9221B8u), 0x0052D919);  // 0052D913 call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 0052D919 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 0052D91E jz 0x0052D926
        c.edx = R32(c.esp + 0x18u);  // 0052D920 mov edx, [esp+0x18]
        W32(c.ebx, c.edx);  // 0052D924 mov [ebx], edx
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D926 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0052D92A pop edi
    c.esi = Pop(c);  // 0052D92B pop esi
    W32(c.fs_base, c.ecx);  // 0052D92C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052D933 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0052D934 add esp, 0x1C
    return Ret(c);  // 0052D937 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB340) { decomp::BroLvl_kasspass_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(004EB740) { decomp::BroLvl_kasspass_pass_EscortEngineersObjectiveDone_Wait_destroy_tanks_with_panzersch(ctx); }
DECOMP_FUNC(004EB8E0) { decomp::BroLvl_kasspass_Wait_QueueNotify(ctx); }
DECOMP_FUNC(004EDBB0) { decomp::BroLvl_kasspass_GetHealth_WaitTill(ctx); }
DECOMP_FUNC(004EE7A0) { decomp::BroLvl_kasserine_pass_KellyLodModel(ctx); }
DECOMP_FUNC(004EEF50) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait(ctx); }
DECOMP_FUNC(004EFFF0) { decomp::BroLvl_kasspass_EndOn_Wait_KPA_ADDL01_HAW_AreyouDeaf(ctx); }
DECOMP_FUNC(004F01B0) { decomp::BroLvl_kasspass_WaitTill_HashName_get_to_foxholes_2_complete(ctx); }
DECOMP_FUNC(004F1700) { decomp::BroLvl_kasspass_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(004F23F0) { decomp::BroLvl_kasspass_GetAngles_GetOrigin(ctx); }
DECOMP_FUNC(004F2830) { decomp::BroLvl_kasspass_ClearEntFlag4000000_GetAngles(ctx); }
DECOMP_FUNC(004F3380) { decomp::BroLvl_kasspass_GetHealth_WaitTill_4F3380(ctx); }
DECOMP_FUNC(004F3E50) { decomp::BroLvl_kasspass_GetHealth_WaitTill_4F3E50(ctx); }
DECOMP_FUNC(004F5970) { decomp::BroLvl_kasspass_EndOnString_Wait_player_in_foxhole(ctx); }
DECOMP_FUNC(004F6C00) { decomp::BroLvl_kasspass_WaitTill_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(004F77B9) { decomp::BroLvl_kasspass_RandomFloat_Wait(ctx); }
DECOMP_FUNC(004FFC20) { decomp::BroLvl_kasspass_HashName_QueueNotify_stop_scripted_targetting(ctx); }
DECOMP_FUNC(00501030) { decomp::BroLvl_kasspass_EndOn_StartThreadFunctor1_stop_magic_bullet_shield(ctx); }
DECOMP_FUNC(00503000) { decomp::BroLvl_kasspass_ScrIface_Alloc_CreateThread_KPA_E05L01_HAS_WellWeCant(ctx); }
DECOMP_FUNC(00503D2D) { decomp::BroLvl_kasspass_RandomFloat_Wait_503D2D(ctx); }
DECOMP_FUNC(00503DC0) { decomp::BroLvl_kasspass_EndOn_WaitTillOutputEnt_ORAN(ctx); }
DECOMP_FUNC(0052CB60) { decomp::Scr_CallThread_ent_b_KASSPASS(ctx); }
DECOMP_FUNC(0052CE50) { decomp::Scr_CallThread_ent_i_i_KASSPASS(ctx); }
DECOMP_FUNC(0052CED0) { decomp::Scr_CallThread_ent_i_i_KASSPASS_52CED0(ctx); }
DECOMP_FUNC(0052D080) { decomp::Scr_CallThread_ent_hash_KASSPASS_52D080(ctx); }
DECOMP_FUNC(0052D0F0) { decomp::Scr_CallThread_ent_hash_KASSPASS_52D0F0(ctx); }
DECOMP_FUNC(0052D8C0) { decomp::Scr_WaitTillOutputEnt_KASSPASS_52D8C0(ctx); }
