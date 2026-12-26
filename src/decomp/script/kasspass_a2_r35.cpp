// script / KASSPASS mission section, agent 2 round 35: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_pass_FollowDenleyObjectives (004EB560): calls BroLvl_kasserine_pass_ObjectivesDestroyTanksFoxholes, Scr_Wait, Scr_HashName ("meet tank commander objective complete"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("activate follow denley to engineers objective"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("follow denley to engineers objective complete"), the script interface's Scr_QueueNotify, a tail jump to Scr_Wait
void BroLvl_kasserine_pass_FollowDenleyObjectives(X86Context& c) {
    Push(c, c.esi);  // 004EB560 push esi
    Push(c, c.ecx);  // 004EB561 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EB562 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EB566 mov eax, esp
    W32(c.eax, c.ecx);  // 004EB568 mov [eax], ecx
    CallAt(c, 0x004EB3C0, 0x004EB56F);  // 004EB56A call 0x004EB3C0
    Push(c, 0x0u);  // 004EB56F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB576);  // 004EB571 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB576 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EB57B add esp, 0x08
    if (c.eax != 0) {  // 004EB580 jz 0x004EB587
        c.esi = c.eax + 0x4u;  // 004EB582 lea esi, [eax+0x04]
        goto loc_004EB589;  // 004EB585 jmp 0x004EB589
    }
    c.esi = 0u;  // 004EB587 xor esi, esi
loc_004EB589:
    c.edx = c.esp + 0x8u;  // 004EB589 lea edx, [esp+0x08]
    Push(c, 0x7FF950u);  // 004EB58D push 0x7FF950
    Push(c, c.edx);  // 004EB592 push edx
    CallAt(c, 0x0011D890, 0x004EB598);  // 004EB593 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB598 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB59A mov ecx, [esi]
    Push(c, c.eax);  // 004EB59C push eax
    Push(c, c.ecx);  // 004EB59D push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB5A4);  // 004EB59E call [0x009221A4]
    Push(c, 0x0u);  // 004EB5A4 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB5AB);  // 004EB5A6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB5AB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB5B0 add esp, 0x14
    if (c.eax != 0) {  // 004EB5B5 jz 0x004EB5BC
        c.esi = c.eax + 0x4u;  // 004EB5B7 lea esi, [eax+0x04]
        goto loc_004EB5BE;  // 004EB5BA jmp 0x004EB5BE
    }
    c.esi = 0u;  // 004EB5BC xor esi, esi
loc_004EB5BE:
    c.edx = c.esp + 0x8u;  // 004EB5BE lea edx, [esp+0x08]
    Push(c, 0x7FF920u);  // 004EB5C2 push 0x7FF920
    Push(c, c.edx);  // 004EB5C7 push edx
    CallAt(c, 0x0011D890, 0x004EB5CD);  // 004EB5C8 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB5CD mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB5CF mov ecx, [esi]
    Push(c, c.eax);  // 004EB5D1 push eax
    Push(c, c.ecx);  // 004EB5D2 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB5D9);  // 004EB5D3 call [0x009221A4]
    Push(c, 0x0u);  // 004EB5D9 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB5E0);  // 004EB5DB call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB5E0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB5E5 add esp, 0x14
    if (c.eax != 0) {  // 004EB5EA jz 0x004EB5F1
        c.esi = c.eax + 0x4u;  // 004EB5EC lea esi, [eax+0x04]
        goto loc_004EB5F3;  // 004EB5EF jmp 0x004EB5F3
    }
    c.esi = 0u;  // 004EB5F1 xor esi, esi
loc_004EB5F3:
    c.edx = c.esp + 0x8u;  // 004EB5F3 lea edx, [esp+0x08]
    Push(c, 0x7FF8F0u);  // 004EB5F7 push 0x7FF8F0
    Push(c, c.edx);  // 004EB5FC push edx
    CallAt(c, 0x0011D890, 0x004EB602);  // 004EB5FD call 0x0011D890
    c.eax = R32(c.eax);  // 004EB602 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB604 mov ecx, [esi]
    Push(c, c.eax);  // 004EB606 push eax
    Push(c, c.ecx);  // 004EB607 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB60E);  // 004EB608 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004EB60E add esp, 0x10
    c.esi = Pop(c);  // 004EB611 pop esi
    W32(c.esp + 0x4u, 0x0u);  // 004EB612 mov dword ptr [esp+0x04], 0x00
    return Jump(c, 0x0011E4F0);  // 004EB61A jmp 0x0011E4F0
}

// BroLvl_kasserine_pass_SetCharacterModelsLod0 (004EE5A0): calls the script interface's GScr_FindZone ("kasserine_pass_Characters_Lod0"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_vicafr1_Lod0_BodyA2"), the script interface's GScr_SetModel ("c_hawkafr1_Lod0_BodyA2"); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SetCharacterModelsLod0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE5A0 push 0xFFFFFFFF
    Push(c, 0x34601Eu);  // 004EE5A2 push 0x34601E
    c.eax = R32(c.fs_base);  // 004EE5A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE5AD push eax
    W32(c.fs_base, c.esp);  // 004EE5AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EE5B5 sub esp, 0x08
    Push(c, c.esi);  // 004EE5B8 push esi
    Push(c, 0x7FFCF0u);  // 004EE5B9 push 0x7FFCF0
    c.ecx = c.esp + 0x8u;  // 004EE5BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE5C7);  // 004EE5C2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 004EE5C7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004EE5CB push eax
    W32(c.esp + 0x18u, 0x0u);  // 004EE5CC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x004EE5DA);  // 004EE5D4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004EE5DA add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 004EE5DD lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EE5E1 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE5E3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE5F0);  // 004EE5EB call 0x0011D640
    Push(c, 0x0u);  // 004EE5F0 push 0x00
    Push(c, c.esi);  // 004EE5F2 push esi
    CallAt(c, R32(0x9224A4u), 0x004EE5F9);  // 004EE5F3 call [0x009224A4]
    Push(c, c.esi);  // 004EE5F9 push esi
    CallAt(c, 0x0011E780, 0x004EE5FF);  // 004EE5FA call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004EE5FF add esp, 0x0C
    Push(c, 0x7FFCD8u);  // 004EE602 push 0x7FFCD8
    c.ecx = c.esp + 0x8u;  // 004EE607 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE610);  // 004EE60B call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004EE610 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 004EE616 mov eax, [ecx+0x974]
    Push(c, c.esi);  // 004EE61C push esi
    c.edx = c.esp + 0x8u;  // 004EE61D lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EE621 push edx
    Push(c, c.eax);  // 004EE622 push eax
    W32(c.esp + 0x20u, 0x1u);  // 004EE623 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x004EE631);  // 004EE62B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE631 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 004EE634 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE638 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE645);  // 004EE640 call 0x0011D640
    Push(c, 0x7FFCC0u);  // 004EE645 push 0x7FFCC0
    c.ecx = c.esp + 0xCu;  // 004EE64A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE653);  // 004EE64E call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004EE653 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 004EE658 mov eax, [eax+0x880]
    Push(c, c.esi);  // 004EE65E push esi
    c.ecx = c.esp + 0xCu;  // 004EE65F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EE663 push ecx
    Push(c, c.eax);  // 004EE664 push eax
    W32(c.esp + 0x20u, 0x2u);  // 004EE665 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004EE673);  // 004EE66D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE673 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EE676 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE67A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE687);  // 004EE682 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004EE687 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004EE68B pop esi
    W32(c.fs_base, c.ecx);  // 004EE68C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EE693 add esp, 0x14
    return Ret(c);  // 004EE696 ret
}

// BroLvl_kasserine_pass_SetCharacterModelsLod0_KASSPASS_4EE6A0 (004EE6A0): calls the script interface's GScr_FindZone ("kasserine_pass_Characters_Lod1"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_vicafr1_Lod1_BodyA2"), the script interface's GScr_SetModel ("c_hawkafr1_Lod1_BodyA2"); in an SEH frame, its script strings released (the same code as BroLvl_kasserine_pass_SetCharacterModelsLod0, 0x004EE5A0, of KASSPASS)
void BroLvl_kasserine_pass_SetCharacterModelsLod0_KASSPASS_4EE6A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE6A0 push 0xFFFFFFFF
    Push(c, 0x346040u);  // 004EE6A2 push 0x346040
    c.eax = R32(c.fs_base);  // 004EE6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE6AD push eax
    W32(c.fs_base, c.esp);  // 004EE6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EE6B5 sub esp, 0x08
    Push(c, c.esi);  // 004EE6B8 push esi
    Push(c, 0x7FFD40u);  // 004EE6B9 push 0x7FFD40
    c.ecx = c.esp + 0x8u;  // 004EE6BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE6C7);  // 004EE6C2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 004EE6C7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004EE6CB push eax
    W32(c.esp + 0x18u, 0x0u);  // 004EE6CC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x004EE6DA);  // 004EE6D4 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004EE6DA add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 004EE6DD lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EE6E1 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE6E3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE6F0);  // 004EE6EB call 0x0011D640
    Push(c, 0x0u);  // 004EE6F0 push 0x00
    Push(c, c.esi);  // 004EE6F2 push esi
    CallAt(c, R32(0x9224A4u), 0x004EE6F9);  // 004EE6F3 call [0x009224A4]
    Push(c, c.esi);  // 004EE6F9 push esi
    CallAt(c, 0x0011E780, 0x004EE6FF);  // 004EE6FA call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004EE6FF add esp, 0x0C
    Push(c, 0x7FFD28u);  // 004EE702 push 0x7FFD28
    c.ecx = c.esp + 0x8u;  // 004EE707 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EE710);  // 004EE70B call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004EE710 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 004EE716 mov eax, [ecx+0x974]
    Push(c, c.esi);  // 004EE71C push esi
    c.edx = c.esp + 0x8u;  // 004EE71D lea edx, [esp+0x08]
    Push(c, c.edx);  // 004EE721 push edx
    Push(c, c.eax);  // 004EE722 push eax
    W32(c.esp + 0x20u, 0x1u);  // 004EE723 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x004EE731);  // 004EE72B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE731 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 004EE734 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE738 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE745);  // 004EE740 call 0x0011D640
    Push(c, 0x7FFD10u);  // 004EE745 push 0x7FFD10
    c.ecx = c.esp + 0xCu;  // 004EE74A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EE753);  // 004EE74E call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004EE753 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 004EE758 mov eax, [eax+0x880]
    Push(c, c.esi);  // 004EE75E push esi
    c.ecx = c.esp + 0xCu;  // 004EE75F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004EE763 push ecx
    Push(c, c.eax);  // 004EE764 push eax
    W32(c.esp + 0x20u, 0x2u);  // 004EE765 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004EE773);  // 004EE76D call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004EE773 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004EE776 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EE77A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE787);  // 004EE782 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004EE787 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004EE78B pop esi
    W32(c.fs_base, c.ecx);  // 004EE78C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EE793 add esp, 0x14
    return Ret(c);  // 004EE796 ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait (004EEFF0): calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x160DDA44, 0xE5ED8267, 0x22CB3DF5)
void BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait(X86Context& c) {
    Push(c, c.esi);  // 004EEFF0 push esi
    Push(c, c.ecx);  // 004EEFF1 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EEFF2 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EEFF6 mov eax, esp
    W32(c.eax, c.ecx);  // 004EEFF8 mov [eax], ecx
    CallAt(c, 0x004EEF50, 0x004EEFFF);  // 004EEFFA call 0x004EEF50
    Push(c, 0x0u);  // 004EEFFF push 0x00
    CallAt(c, 0x0011E4F0, 0x004EF006);  // 004EF001 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004EF006 add esp, 0x08
    c.esi = 0x3u;  // 004EF009 mov esi, 0x03
    c.edi = c.edi;  // 004EF00E mov edi, edi
loc_004EF010:
    c.eax = R32(0x921DBCu);  // 004EF010 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004EF017 jz 0x004EF01E
        c.eax = c.eax + 0x4u;  // 004EF019 add eax, 0x04
        goto loc_004EF020;  // 004EF01C jmp 0x004EF020
    }
    c.eax = 0u;  // 004EF01E xor eax, eax
loc_004EF020:
    c.edx = R32(c.eax);  // 004EF020 mov edx, [eax]
    Push(c, 0x160DDA44u);  // 004EF022 push 0x160DDA44
    Push(c, c.edx);  // 004EF027 push edx
    CallAt(c, R32(0x9221A4u), 0x004EF02E);  // 004EF028 call [0x009221A4]
    Push(c, 0x0u);  // 004EF02E push 0x00
    CallAt(c, 0x0011E4F0, 0x004EF035);  // 004EF030 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004EF035 add esp, 0x0C
    c.esi = c.esi - 1u;  // 004EF038 dec esi
    if (c.esi != 0) goto loc_004EF010;  // 004EF039 jnz 0x004EF010
    c.eax = R32(0x921DBCu);  // 004EF03B mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004EF042 jz 0x004EF049
        c.eax = c.eax + 0x4u;  // 004EF044 add eax, 0x04
        goto loc_004EF04B;  // 004EF047 jmp 0x004EF04B
    }
    c.eax = 0u;  // 004EF049 xor eax, eax
loc_004EF04B:
    c.eax = R32(c.eax);  // 004EF04B mov eax, [eax]
    Push(c, 0xE5ED8267u);  // 004EF04D push 0xE5ED8267
    Push(c, c.eax);  // 004EF052 push eax
    CallAt(c, R32(0x9221A4u), 0x004EF059);  // 004EF053 call [0x009221A4]
    Push(c, 0x0u);  // 004EF059 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EF060);  // 004EF05B call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EF060 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EF065 add esp, 0x0C
    if (c.eax != 0) {  // 004EF06A jz 0x004EF083
        c.ecx = R32(c.eax + 0x4u);  // 004EF06C mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004EF06F add eax, 0x04
        Push(c, 0x22CB3DF5u);  // 004EF072 push 0x22CB3DF5
        Push(c, c.ecx);  // 004EF077 push ecx
        CallAt(c, R32(0x9221A4u), 0x004EF07E);  // 004EF078 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004EF07E add esp, 0x08
        c.esi = Pop(c);  // 004EF081 pop esi
        return Ret(c);  // 004EF082 ret
    }
    c.eax = 0u;  // 004EF083 xor eax, eax
    c.ecx = R32(c.eax);  // 004EF085 mov ecx, [eax]
    Push(c, 0x22CB3DF5u);  // 004EF087 push 0x22CB3DF5
    Push(c, c.ecx);  // 004EF08C push ecx
    CallAt(c, R32(0x9221A4u), 0x004EF093);  // 004EF08D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004EF093 add esp, 0x08
    c.esi = Pop(c);  // 004EF096 pop esi
    return Ret(c);  // 004EF097 ret
}

// BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_e1to3_backgate_warn (004EFF10): calls the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("e1to3_backgate_warn"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("e1to3_backgate"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_e1to3_backgate_warn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EFF10 push 0xFFFFFFFF
    Push(c, 0x34620Eu);  // 004EFF12 push 0x34620E
    c.eax = R32(c.fs_base);  // 004EFF17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFF1D push eax
    W32(c.fs_base, c.esp);  // 004EFF1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EFF25 sub esp, 0x08
    Push(c, c.esi);  // 004EFF28 push esi
    Push(c, 0x0u);  // 004EFF29 push 0x00
    Push(c, 0x45FB8000u);  // 004EFF2B push 0x45FB8000
    Push(c, 0xC4A40000u);  // 004EFF30 push 0xC4A40000
    CallAt(c, R32(0x92249Cu), 0x004EFF3B);  // 004EFF35 call [0x0092249C]
    Push(c, c.eax);  // 004EFF3B push eax
    CallAt(c, 0x0011E780, 0x004EFF41);  // 004EFF3C call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004EFF41 add esp, 0x10
    Push(c, 0x7FFED0u);  // 004EFF44 push 0x7FFED0
    c.ecx = c.esp + 0x8u;  // 004EFF49 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EFF52);  // 004EFF4D call 0x0011EB50
    Push(c, 0x0u);  // 004EFF52 push 0x00
    Push(c, 0x0u);  // 004EFF54 push 0x00
    Push(c, 0x0u);  // 004EFF56 push 0x00
    c.eax = c.esp + 0x10u;  // 004EFF58 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004EFF5C push 0xD786B4C
    Push(c, c.eax);  // 004EFF61 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004EFF62 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EFF70);  // 004EFF6A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EFF70 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EFF73 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EFF77 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EFF79 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFF86);  // 004EFF81 call 0x0011D640
    Push(c, c.esi);  // 004EFF86 push esi
    CallAt(c, R32(0x922540u), 0x004EFF8D);  // 004EFF87 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004EFF8D add esp, 0x04
    Push(c, 0x7FFEC0u);  // 004EFF90 push 0x7FFEC0
    c.ecx = c.esp + 0xCu;  // 004EFF95 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004EFF9E);  // 004EFF99 call 0x0011EB50
    Push(c, 0x0u);  // 004EFF9E push 0x00
    Push(c, 0x0u);  // 004EFFA0 push 0x00
    Push(c, 0x0u);  // 004EFFA2 push 0x00
    c.ecx = c.esp + 0x14u;  // 004EFFA4 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004EFFA8 push 0xD786B4C
    Push(c, c.ecx);  // 004EFFAD push ecx
    W32(c.esp + 0x28u, 0x1u);  // 004EFFAE mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004EFFBC);  // 004EFFB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EFFBC add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004EFFBF lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004EFFC3 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EFFC5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFFD2);  // 004EFFCD call 0x0011D640
    Push(c, c.esi);  // 004EFFD2 push esi
    CallAt(c, R32(0x922540u), 0x004EFFD9);  // 004EFFD3 call [0x00922540]
    c.ecx = R32(c.esp + 0x10u);  // 004EFFD9 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004EFFDD add esp, 0x04
    c.esi = Pop(c);  // 004EFFE0 pop esi
    W32(c.fs_base, c.ecx);  // 004EFFE1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EFFE8 add esp, 0x14
    return Ret(c);  // 004EFFEB ret
}

// BroLvl_kasspass_WaitTill_QueueNotify (004F0340): calls Scr_WaitTill, the script interface's Scr_QueueNotify, ScrField_IsSet_70C2E5BB, ScrField_Default_70C2E5BB, Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x342781BD, 0x40C00000, 0x6B6FE7FA, 0xA44F8D6B)
void BroLvl_kasspass_WaitTill_QueueNotify(X86Context& c) {
    Push(c, c.esi);  // 004F0340 push esi
    c.esi = R32(c.esp + 0x8u);  // 004F0341 mov esi, [esp+0x08]
    c.eax = 0x10A95EAEu;  // 004F0345 mov eax, 0x10A95EAE
    Push(c, c.eax);  // 004F034A push eax
    Push(c, c.ecx);  // 004F034B push ecx
    c.eax = c.esp;  // 004F034C mov eax, esp
    W32(c.eax, c.esi);  // 004F034E mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F0355);  // 004F0350 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F0355 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x930u);  // 004F035A mov edx, [eax+0x930]
    c.esp = c.esp + 0x8u;  // 004F0360 add esp, 0x08
    c.edx = c.edx - 1u;  // 004F0363 dec edx
    W32(c.eax + 0x930u, c.edx);  // 004F0364 mov [eax+0x930], edx
    c.eax = R32(0x921DBCu);  // 004F036A mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F0371 jz 0x004F0378
        c.eax = c.eax + 0x4u;  // 004F0373 add eax, 0x04
        goto loc_004F037A;  // 004F0376 jmp 0x004F037A
    }
    c.eax = 0u;  // 004F0378 xor eax, eax
loc_004F037A:
    c.eax = R32(c.eax);  // 004F037A mov eax, [eax]
    Push(c, 0x342781BDu);  // 004F037C push 0x342781BD
    Push(c, c.eax);  // 004F0381 push eax
    CallAt(c, R32(0x9221A4u), 0x004F0388);  // 004F0382 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004F0388 add esp, 0x04
    c.eax = c.esp;  // 004F038B mov eax, esp
    c.ecx = c.esp + 0xCu;  // 004F038D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F0391 push ecx
    W32(c.eax, c.esi);  // 004F0392 mov [eax], esi
    CallAt(c, 0x0012B3A0, 0x004F0399);  // 004F0394 call 0x0012B3A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004F0399 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004F039B add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004F03C2;  // 004F03A0 jz 0x004F03C2
    Push(c, c.ecx);  // 004F03A2 push ecx
    c.eax = c.esp;  // 004F03A3 mov eax, esp
    W32(c.eax, c.esi);  // 004F03A5 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004F03AC);  // 004F03A7 call 0x0012B360
    c.ecx = R32(c.eax);  // 004F03AC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F03AE add esp, 0x04
    if (c.ecx == 0) goto loc_004F03C2;  // 004F03B3 jz 0x004F03C2
    Push(c, 0x40C00000u);  // 004F03B5 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x004F03BF);  // 004F03BA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F03BF add esp, 0x04
loc_004F03C2:
    Push(c, 0x6B6FE7FAu);  // 004F03C2 push 0x6B6FE7FA
    Push(c, c.esi);  // 004F03C7 push esi
    CallAt(c, R32(0x9221A4u), 0x004F03CE);  // 004F03C8 call [0x009221A4]
    Push(c, 0xA44F8D6Bu);  // 004F03CE push 0xA44F8D6B
    Push(c, c.esi);  // 004F03D3 push esi
    CallAt(c, R32(0x9221A4u), 0x004F03DA);  // 004F03D4 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004F03DA add esp, 0x10
    c.esi = Pop(c);  // 004F03DD pop esi
    return Ret(c);  // 004F03DE ret
}

// BroLvl_kasspass_GetOrigin_Wait (004F0D10): calls the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's Scr_RandomFloatRange (2 times), the script interface's GScr_MoveTo
void BroLvl_kasspass_GetOrigin_Wait(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 004F0D10 sub esp, 0x30
    LoadSS(c, 0, R32(0x922EB8u));  // 004F0D13 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004F0D1B push esi
    Push(c, c.edi);  // 004F0D1C push edi
    c.edi = R32(c.esp + 0x40u);  // 004F0D1D mov edi, [esp+0x40]
    c.eax = c.esp + 0x2Cu;  // 004F0D21 lea eax, [esp+0x2C]
    Push(c, c.edi);  // 004F0D25 push edi
    Push(c, c.eax);  // 004F0D26 push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F0D27 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F0D2D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F0D33 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922B20u), 0x004F0D3F);  // 004F0D39 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F0D3F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F0D41 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F0D44 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 004F0D47 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004F0D4B movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 004F0D51 addss xmm0, [0x0083EEAC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F0D59 movss [esp+0x30], xmm0
    c.esi = R32(c.esp + 0x30u);  // 004F0D5F mov esi, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 004F0D63 add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 004F0D66 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 004F0D6A mov [esp+0x18], edx
    c.edi = c.edi;  // 004F0D6E mov edi, edi
loc_004F0D70:
    Push(c, 0x3F000000u);  // 004F0D70 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F0D7A);  // 004F0D75 call 0x0011E4F0
    Push(c, 0x41800000u);  // 004F0D7A push 0x41800000
    Push(c, 0xC1800000u);  // 004F0D7F push 0xC1800000
    CallAt(c, R32(0x922238u), 0x004F0D8A);  // 004F0D84 call [0x00922238]
    Push(c, 0x41800000u);  // 004F0D8A push 0x41800000
    FstpF(c, c.esp + 0x3Cu);  // 004F0D8F fstp [esp+0x3C]
    Push(c, 0xC1800000u);  // 004F0D93 push 0xC1800000
    CallAt(c, R32(0x922238u), 0x004F0D9E);  // 004F0D98 call [0x00922238]
    x87_push(c, double(F(c.esp + 0x40u)));  // 004F0D9E fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F0DA2 fadd [esp+0x28]
    Push(c, 0x0u);  // 004F0DA6 push 0x00
    Push(c, 0x0u);  // 004F0DA8 push 0x00
    Push(c, 0x3E800000u);  // 004F0DAA push 0x3E800000
    FstpF(c, c.esp + 0x40u);  // 004F0DAF fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 004F0DB3 mov ecx, [esp+0x40]
    c.eax = c.esp + 0x28u;  // 004F0DB7 lea eax, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F0DBB fadd [esp+0x38]
    Push(c, c.eax);  // 004F0DBF push eax
    Push(c, c.edi);  // 004F0DC0 push edi
    FstpF(c, c.esp + 0x4Cu);  // 004F0DC1 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 004F0DC5 mov edx, [esp+0x4C]
    W32(c.esp + 0x30u, c.ecx);  // 004F0DC9 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004F0DCD mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.esi);  // 004F0DD1 mov [esp+0x38], esi
    CallAt(c, R32(0x922794u), 0x004F0DDB);  // 004F0DD5 call [0x00922794]
    c.esp = c.esp + 0x28u;  // 004F0DDB add esp, 0x28
    goto loc_004F0D70;  // 004F0DDE jmp 0x004F0D70
}

// BroLvl_kasserine_pass_PanzerschreckPickup (004F0FD0): calls the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("e5_panzerschreck_pickup"), the script interface's GScr_FindZone ("kasserine_pass_Weapons"), the script interface's GScr_SetModel ("w_geROKT_WM_glow"); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_PanzerschreckPickup(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F0FD0 push 0xFFFFFFFF
    Push(c, 0x3462F0u);  // 004F0FD2 push 0x3462F0
    c.eax = R32(c.fs_base);  // 004F0FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F0FDD push eax
    W32(c.fs_base, c.esp);  // 004F0FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F0FE5 sub esp, 0x08
    Push(c, c.esi);  // 004F0FE8 push esi
    Push(c, c.edi);  // 004F0FE9 push edi
    Push(c, 0x43878000u);  // 004F0FEA push 0x43878000
    Push(c, 0x461A6000u);  // 004F0FEF push 0x461A6000
    Push(c, 0x45878800u);  // 004F0FF4 push 0x45878800
    CallAt(c, R32(0x92249Cu), 0x004F0FFF);  // 004F0FF9 call [0x0092249C]
    Push(c, c.eax);  // 004F0FFF push eax
    CallAt(c, 0x0011E780, 0x004F1005);  // 004F1000 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004F1005 add esp, 0x10
    Push(c, 0x7FFFA8u);  // 004F1008 push 0x7FFFA8
    c.ecx = c.esp + 0xCu;  // 004F100D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F1016);  // 004F1011 call 0x0011EB50
    Push(c, 0x0u);  // 004F1016 push 0x00
    Push(c, 0x0u);  // 004F1018 push 0x00
    Push(c, 0x0u);  // 004F101A push 0x00
    c.eax = c.esp + 0x14u;  // 004F101C lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F1020 push 0xD786B4C
    Push(c, c.eax);  // 004F1025 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004F1026 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F1034);  // 004F102E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F1034 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F1037 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F103B mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F103D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F104A);  // 004F1045 call 0x0011D640
    Push(c, 0x7FFF90u);  // 004F104A push 0x7FFF90
    c.ecx = c.esp + 0xCu;  // 004F104F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F1058);  // 004F1053 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 004F1058 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F105C push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 004F105D mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x922494u), 0x004F106B);  // 004F1065 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 004F106B add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 004F106E lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004F1072 mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F1074 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F1081);  // 004F107C call 0x0011D640
    Push(c, 0x7FFF7Cu);  // 004F1081 push 0x7FFF7C
    c.ecx = c.esp + 0x10u;  // 004F1086 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F108F);  // 004F108A call 0x0011EB50
    Push(c, c.edi);  // 004F108F push edi
    c.edx = c.esp + 0x10u;  // 004F1090 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004F1094 push edx
    Push(c, c.esi);  // 004F1095 push esi
    W32(c.esp + 0x24u, 0x2u);  // 004F1096 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x004F10A4);  // 004F109E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004F10A4 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004F10A7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004F10AB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F10B8);  // 004F10B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004F10B8 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004F10BC pop edi
    c.esi = Pop(c);  // 004F10BD pop esi
    W32(c.fs_base, c.ecx);  // 004F10BE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004F10C5 add esp, 0x14
    return Ret(c);  // 004F10C8 ret
}

// BroLvl_kasspass_EndOn_QueueNotify (004F2770): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_EndOn (2 times), the script interface's Scr_RandomInt, the script interface's GScr_Vehicle_FireWeapon, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait (notify hashes 0x8908B28F, 0x3E800000, 0x40400000)
void BroLvl_kasspass_EndOn_QueueNotify(X86Context& c) {
    Push(c, c.esi);  // 004F2770 push esi
    Push(c, c.edi);  // 004F2771 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F2772 mov edi, [esp+0x0C]
    Push(c, 0xB6A4530u);  // 004F2776 push 0xB6A4530
    Push(c, c.edi);  // 004F277B push edi
    CallAt(c, R32(0x922188u), 0x004F2782);  // 004F277C call [0x00922188]
    Push(c, 0x8908B28Fu);  // 004F2782 push 0x8908B28F
    Push(c, c.edi);  // 004F2787 push edi
    CallAt(c, R32(0x9221A4u), 0x004F278E);  // 004F2788 call [0x009221A4]
    Push(c, 0x2u);  // 004F278E push 0x02
    CallAt(c, 0x0011E540, 0x004F2795);  // 004F2790 call 0x0011E540
    Push(c, 0x8908B28Fu);  // 004F2795 push 0x8908B28F
    Push(c, c.edi);  // 004F279A push edi
    CallAt(c, R32(0x922188u), 0x004F27A1);  // 004F279B call [0x00922188]
    Push(c, 0x6730AE8u);  // 004F27A1 push 0x6730AE8
    Push(c, c.edi);  // 004F27A6 push edi
    CallAt(c, R32(0x922188u), 0x004F27AD);  // 004F27A7 call [0x00922188]
    LoadSS(c, 0, R32(0x83EB24u));  // 004F27AD movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F27B5 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004F27BB mov eax, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 004F27BF add esp, 0x24
    W32(c.esp + 0xCu, c.eax);  // 004F27C2 mov [esp+0x0C], eax
loc_004F27C6:
    Push(c, 0xFu);  // 004F27C6 push 0x0F
    CallAt(c, R32(0x92222Cu), 0x004F27CE);  // 004F27C8 call [0x0092222C]
    c.eax = c.eax + 0x5u;  // 004F27CE add eax, 0x05
    c.esp = c.esp + 0x4u;  // 004F27D1 add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_004F2809;  // 004F27D6 jle 0x004F2809
    c.esi = c.eax;  // 004F27D8 mov esi, eax
    c.ebx = c.ebx;  // 004F27DA lea ebx, [ebx]
loc_004F27E0:
    Push(c, c.edi);  // 004F27E0 push edi
    CallAt(c, R32(0x9228D4u), 0x004F27E7);  // 004F27E1 call [0x009228D4]
    Push(c, 0x3E800000u);  // 004F27E7 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x004F27F2);  // 004F27EC call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F27F2 fadd [0x0083EDC8]
    c.esp = c.esp + 0x4u;  // 004F27F8 add esp, 0x04
    FstpF(c, c.esp);  // 004F27FB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F2803);  // 004F27FE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F2803 add esp, 0x04
    c.esi = c.esi - 1u;  // 004F2806 dec esi
    if (c.esi != 0) goto loc_004F27E0;  // 004F2807 jnz 0x004F27E0
loc_004F2809:
    Push(c, 0x40400000u);  // 004F2809 push 0x40400000
    CallAt(c, R32(0x922230u), 0x004F2814);  // 004F280E call [0x00922230]
    x87_push(c, double(F(c.esp + 0x10u)));  // 004F2814 fld [esp+0x10]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 004F2818 fadd st0, st1
    FstpF(c, c.esp);  // 004F281A fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004F281D fstp st0
    CallAt(c, 0x0011E4F0, 0x004F2824);  // 004F281F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F2824 add esp, 0x04
    goto loc_004F27C6;  // 004F2827 jmp 0x004F27C6
}

// BroLvl_kasspass_SpawnerGroupParams_Init_EndOnString_end_e3_big_battle (004F5090): calls BroScr_SpawnerGroupParams_Init, Scr_EndOnString ("end_e3_big_battle"), Scr_Wait, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS ("e3_us_spawners"), BroLvl_kasspass_ReleaseStringB970; sets to 1 the byte +0x110 of an object it holds (the level object for a notify); threads of BroScr_SpawnerGroupManagerCall_4; in an SEH frame, its script strings released
void BroLvl_kasspass_SpawnerGroupParams_Init_EndOnString_end_e3_big_battle(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004F5090 push 0xFFFFFFFF
    Push(c, 0x3465CEu);  // 004F5092 push 0x3465CE
    c.eax = R32(c.fs_base);  // 004F5097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F509D push eax
    W32(c.fs_base, c.esp);  // 004F509E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 004F50A5 sub esp, 0xE8
    c.ecx = c.esp + 0x8u;  // 004F50AB lea ecx, [esp+0x08]
    CallAt(c, 0x0011BAC0, 0x004F50B4);  // 004F50AF call 0x0011BAC0
    c.eax = R32(0x921DBCu);  // 004F50B4 mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0xF0u, 0x0u);  // 004F50BB mov dword ptr [esp+0xF0], 0x00
    if (ua != 0) {  // 004F50C6 jz 0x004F50CD
        c.ecx = c.eax + 0x4u;  // 004F50C8 lea ecx, [eax+0x04]
        goto loc_004F50CF;  // 004F50CB jmp 0x004F50CF
    }
    c.ecx = 0u;  // 004F50CD xor ecx, ecx
loc_004F50CF:
    Push(c, 0x8001A0u);  // 004F50CF push 0x8001A0
    Push(c, c.ecx);  // 004F50D4 push ecx
    c.ecx = R32(c.ecx);  // 004F50D5 mov ecx, [ecx]
    c.eax = c.esp;  // 004F50D7 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F50D9 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 004F50DD mov [eax], ecx
    CallAt(c, 0x0011D930, 0x004F50E4);  // 004F50DF call 0x0011D930
    Push(c, 0x40A00000u);  // 004F50E4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004F50EE);  // 004F50E9 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F50EE add esp, 0x0C
    Push(c, 0x800190u);  // 004F50F1 push 0x800190
    c.ecx = c.esp + 0x4u;  // 004F50F6 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004F50FF);  // 004F50FA call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 004F50FF lea edx, [esp+0x08]
    Push(c, c.edx);  // 004F5103 push edx
    Push(c, c.eax);  // 004F5104 push eax
    Push(c, c.ecx);  // 004F5105 push ecx
    c.ecx = R32(c.esp + 0x104u);  // 004F5106 mov ecx, [esp+0x104]
    c.eax = c.esp;  // 004F510D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F510F mov [esp+0x10], esp
    Push(c, 0x1596A0u);  // 004F5113 push 0x1596A0
    Push(c, 0x0u);  // 004F5118 push 0x00
    Push(c, 0x0u);  // 004F511A push 0x00
    Push(c, 0x0u);  // 004F511C push 0x00
    Push(c, 0x0u);  // 004F511E push 0x00
    W8(c.esp + 0x110u, uint8_t(0x1u));  // 004F5120 mov byte ptr [esp+0x110], 0x01
    W32(c.eax, c.ecx);  // 004F5128 mov [eax], ecx
    CallAt(c, 0x0052CAD0, 0x004F512F);  // 004F512A call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 004F512F add esp, 0x20
    c.ecx = c.esp;  // 004F5132 lea ecx, [esp]
    W8(c.esp + 0xF0u, uint8_t(0x0u));  // 004F5135 mov byte ptr [esp+0xF0], 0x00
    CallAt(c, 0x0011D640, 0x004F5142);  // 004F513D call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004F5142 lea ecx, [esp+0x08]
    W32(c.esp + 0xF0u, 0xFFFFFFFFu);  // 004F5146 mov dword ptr [esp+0xF0], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x004F5156);  // 004F5151 call 0x0052B970
    c.ecx = R32(c.esp + 0xE8u);  // 004F5156 mov ecx, [esp+0xE8]
    W32(c.fs_base, c.ecx);  // 004F515D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xF4u;  // 004F5164 add esp, 0xF4
    return Ret(c);  // 004F516A ret
}

// BroLvl_kasspass_EndOn_Wait_All_of_the_engineers_were_ki (004F5A90): calls the script interface's Scr_EndOn, Scr_Wait, ScrCall_SendGameMessageBoldCStr_KASSPASS ("All of the engineers were killed!"), Scr_Wait, the script interface's GScr_MissionFailed; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_Wait_All_of_the_engineers_were_ki(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F5A90 push 0xFFFFFFFF
    Push(c, 0x34664Fu);  // 004F5A92 push 0x34664F
    c.eax = R32(c.fs_base);  // 004F5A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F5A9D push eax
    W32(c.fs_base, c.esp);  // 004F5A9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F5AA5 push ecx
    c.eax = R32(0x921DBCu);  // 004F5AA6 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F5AAD jz 0x004F5AB4
        c.eax = c.eax + 0x4u;  // 004F5AAF add eax, 0x04
        goto loc_004F5AB6;  // 004F5AB2 jmp 0x004F5AB6
    }
    c.eax = 0u;  // 004F5AB4 xor eax, eax
loc_004F5AB6:
    c.eax = R32(c.eax);  // 004F5AB6 mov eax, [eax]
    Push(c, 0x9B55953Au);  // 004F5AB8 push 0x9B55953A
    Push(c, c.eax);  // 004F5ABD push eax
    CallAt(c, R32(0x922188u), 0x004F5AC4);  // 004F5ABE call [0x00922188]
    c.eax = R32(0x921DBCu);  // 004F5AC4 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8F4u);  // 004F5AC9 mov ecx, [eax+0x8F4]
    c.esp = c.esp + 0x8u;  // 004F5ACF add esp, 0x08
    if (int32_t(c.ecx) <= 0) goto loc_004F5AF3;  // 004F5AD4 jle 0x004F5AF3
loc_004F5AD6:
    Push(c, 0x3F800000u);  // 004F5AD6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004F5AE0);  // 004F5ADB call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 004F5AE0 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x8F4u);  // 004F5AE6 mov eax, [ecx+0x8F4]
    c.esp = c.esp + 0x4u;  // 004F5AEC add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_004F5AD6;  // 004F5AF1 jnle 0x004F5AD6
loc_004F5AF3:
    Push(c, 0x8003F0u);  // 004F5AF3 push 0x8003F0
    CallAt(c, 0x0052CD50, 0x004F5AFD);  // 004F5AF8 call 0x0052CD50
    Push(c, 0x40000000u);  // 004F5AFD push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004F5B07);  // 004F5B02 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 004F5B07 add esp, 0x08
    Push(c, 0x8324B8u);  // 004F5B0A push 0x8324B8
    c.ecx = c.esp + 0x4u;  // 004F5B0F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004F5B18);  // 004F5B13 call 0x0011EB50
    c.edx = c.esp;  // 004F5B18 lea edx, [esp]
    Push(c, c.edx);  // 004F5B1B push edx
    W32(c.esp + 0x10u, 0x0u);  // 004F5B1C mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922438u), 0x004F5B2A);  // 004F5B24 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 004F5B2A add esp, 0x04
    c.ecx = c.esp;  // 004F5B2D lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004F5B30 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F5B3D);  // 004F5B38 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004F5B3D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004F5B41 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004F5B48 add esp, 0x10
    return Ret(c);  // 004F5B4B ret
}

// BroLvl_kasspass_Default_4D917BA7_Wait (004F994D): calls ScrField_Default_4D917BA7, Scr_Wait, the script interface's Scr_QueueNotify, ScrField_Default_4D917BA7, the script interface's GScr_Vehicle_FireWeapon, the script interface's Scr_QueueNotify, ScrField_Default_70C2E5BB, the script interface's GScr_Vehicle_SetSpeedMode2, Scr_Wait (notify hash 0x2F9D0580)
void BroLvl_kasspass_Default_4D917BA7_Wait(X86Context& c) {
    c.ecx = c.ecx;  // 004F994D lea ecx, [ecx]
loc_004F9950:
    Push(c, c.ecx);  // 004F9950 push ecx
    c.eax = c.esp;  // 004F9951 mov eax, esp
    W32(c.eax, c.esi);  // 004F9953 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F995A);  // 004F9955 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F995A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F995C add esp, 0x04
    if (c.ecx == 0) {  // 004F9961 jnz 0x004F996F
        Push(c, 0x0u);  // 004F9963 push 0x00
        CallAt(c, 0x0011E4F0, 0x004F996A);  // 004F9965 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F996A add esp, 0x04
        goto loc_004F9950;  // 004F996D jmp 0x004F9950
    }
    Push(c, 0x2F9D0580u);  // 004F996F push 0x2F9D0580
    Push(c, c.esi);  // 004F9974 push esi
    CallAt(c, R32(0x9221A4u), 0x004F997B);  // 004F9975 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004F997B add esp, 0x04
    c.eax = c.esp;  // 004F997E mov eax, esp
    W32(c.eax, c.esi);  // 004F9980 mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x004F9987);  // 004F9982 call 0x0012DAB0
    c.ecx = R32(c.eax);  // 004F9987 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F9989 add esp, 0x04
    if (c.ecx == 0x1u) {  // 004F998F jnz 0x004F999B
        Push(c, c.esi);  // 004F9991 push esi
        CallAt(c, R32(0x9228D4u), 0x004F9998);  // 004F9992 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004F9998 add esp, 0x04
    }
    Push(c, 0x65544C4u);  // 004F999B push 0x65544C4
    Push(c, c.esi);  // 004F99A0 push esi
    CallAt(c, R32(0x9221A4u), 0x004F99A7);  // 004F99A1 call [0x009221A4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 004F99A7 mov al, byte ptr [esp+0x7C]
    c.esp = c.esp + 0x8u;  // 004F99AB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004F99E5;  // 004F99B0 jz 0x004F99E5
    Push(c, c.ecx);  // 004F99B2 push ecx
    c.eax = c.esp;  // 004F99B3 mov eax, esp
    W32(c.eax, c.esi);  // 004F99B5 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004F99BC);  // 004F99B7 call 0x0012B360
    c.ecx = R32(c.eax);  // 004F99BC mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004F99BE add esp, 0x04
    if (c.ecx != 0) goto loc_004F99E5;  // 004F99C3 jnz 0x004F99E5
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x78u)));  // 004F99C5 cvtsi2ss xmm0, [esp+0x78]
    Push(c, c.ecx);  // 004F99CB push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 004F99CC movss [esp], xmm0
    Push(c, c.esi);  // 004F99D1 push esi
    CallAt(c, R32(0x922894u), 0x004F99D8);  // 004F99D2 call [0x00922894]
    c.edx = R32(c.esp + 0x68u);  // 004F99D8 mov edx, [esp+0x68]
    Push(c, c.edx);  // 004F99DC push edx
    CallAt(c, 0x0011E4F0, 0x004F99E2);  // 004F99DD call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F99E2 add esp, 0x0C
loc_004F99E5:
    c.edi = Pop(c);  // 004F99E5 pop edi
    c.esi = Pop(c);  // 004F99E6 pop esi
    c.ebp = Pop(c);  // 004F99E7 pop ebp
    c.ebx = Pop(c);  // 004F99E8 pop ebx
    c.esp = c.esp + 0x4Cu;  // 004F99E9 add esp, 0x4C
    return Ret(c);  // 004F99EC ret
}

// Bro_kasserine_pass__Kelly_WatchOut (004FC080): calls Scr_HashName ("kasserine_pass::Kelly_WatchOut"), the script interface's GScr_GetEntVar, Scr_HashName ("kasserine_pass::Kelly_WatchOut"), the script interface's GScr_SetEntVar, Scr_Wait, 0x4FBB80 ("BAN_KEL_DEN_Watchout")
void Bro_kasserine_pass__Kelly_WatchOut(X86Context& c) {
    Push(c, c.ecx);  // 004FC080 push ecx
    Push(c, c.esi);  // 004FC081 push esi
    c.eax = c.esp + 0x4u;  // 004FC082 lea eax, [esp+0x04]
    Push(c, 0x8008D0u);  // 004FC086 push 0x8008D0
    Push(c, c.eax);  // 004FC08B push eax
    CallAt(c, 0x0011D890, 0x004FC091);  // 004FC08C call 0x0011D890
    c.eax = R32(c.eax);  // 004FC091 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 004FC093 mov esi, [esp+0x14]
    Push(c, c.eax);  // 004FC097 push eax
    Push(c, 0xE2A210CFu);  // 004FC098 push 0xE2A210CF
    Push(c, c.esi);  // 004FC09D push esi
    CallAt(c, R32(0x9221C0u), 0x004FC0A4);  // 004FC09E call [0x009221C0]
    c.ecx = R32(0x921DBCu);  // 004FC0A4 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 004FC0AA mov eax, [ecx+0x974]
    c.esp = c.esp + 0x14u;  // 004FC0B0 add esp, 0x14
    if (c.esi != c.eax) {  // 004FC0B5 jz 0x004FC0E5
        c.edx = c.esp + 0xCu;  // 004FC0B7 lea edx, [esp+0x0C]
        Push(c, 0x8008D0u);  // 004FC0BB push 0x8008D0
        Push(c, c.edx);  // 004FC0C0 push edx
        CallAt(c, 0x0011D890, 0x004FC0C6);  // 004FC0C1 call 0x0011D890
        c.eax = R32(c.eax);  // 004FC0C6 mov eax, [eax]
        Push(c, c.eax);  // 004FC0C8 push eax
        Push(c, 0xE2A210CFu);  // 004FC0C9 push 0xE2A210CF
        Push(c, c.esi);  // 004FC0CE push esi
        CallAt(c, R32(0x9221BCu), 0x004FC0D5);  // 004FC0CF call [0x009221BC]
        Push(c, 0x3F800000u);  // 004FC0D5 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004FC0DF);  // 004FC0DA call 0x0011E4F0
        c.esp = c.esp + 0x18u;  // 004FC0DF add esp, 0x18
        c.esi = Pop(c);  // 004FC0E2 pop esi
        c.ecx = Pop(c);  // 004FC0E3 pop ecx
        return Ret(c);  // 004FC0E4 ret
    }
    Push(c, c.ecx);  // 004FC0E5 push ecx
    c.ecx = c.esp;  // 004FC0E6 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004FC0E8 mov [esp+0x10], esp
    Push(c, 0x8008B8u);  // 004FC0EC push 0x8008B8
    CallAt(c, 0x0011EB50, 0x004FC0F6);  // 004FC0F1 call 0x0011EB50
    Push(c, c.ecx);  // 004FC0F6 push ecx
    c.ecx = R32(0x921DBCu);  // 004FC0F7 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 004FC0FD mov edx, [ecx+0x840]
    c.eax = c.esp;  // 004FC103 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FC105 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 004FC109 mov [eax], edx
    CallAt(c, 0x004FBB80, 0x004FC110);  // 004FC10B call 0x004FBB80
    c.esp = c.esp + 0x8u;  // 004FC110 add esp, 0x08
    c.esi = Pop(c);  // 004FC113 pop esi
    c.ecx = Pop(c);  // 004FC114 pop ecx
    return Ret(c);  // 004FC115 ret
}

// BroLvl_kasspass_WaitTillOutputStr_ORAN (004FC120): calls Scr_WaitTillOutputStr_ORAN; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_WaitTillOutputStr_ORAN(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FC120 push 0xFFFFFFFF
    Push(c, 0x346B8Eu);  // 004FC122 push 0x346B8E
    c.eax = R32(c.fs_base);  // 004FC127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FC12D push eax
    W32(c.fs_base, c.esp);  // 004FC12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004FC135 sub esp, 0x08
    Push(c, c.esi);  // 004FC138 push esi
    Push(c, c.edi);  // 004FC139 push edi
    Push(c, 0x82DFEBu);  // 004FC13A push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 004FC13F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 004FC143 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x004FC150);  // 004FC14B call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004FC150 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FC154 push eax
    c.ecx = c.esp + 0xCu;  // 004FC155 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004FC159 push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 004FC15A mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D820, 0x004FC164);  // 004FC15F call 0x0011D820
    c.esp = c.esp + 0x8u;  // 004FC164 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_004FC19D;  // 004FC169 jnz 0x004FC19D
    c.esi = R32(c.esp + 0x24u);  // 004FC16B mov esi, [esp+0x24]
    c.edi = R32(c.esp + 0x20u);  // 004FC16F mov edi, [esp+0x20]
loc_004FC173:
    c.edx = c.esp + 0x8u;  // 004FC173 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004FC177 push edx
    Push(c, c.esi);  // 004FC178 push esi
    Push(c, c.ecx);  // 004FC179 push ecx
    c.eax = c.esp;  // 004FC17A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004FC17C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004FC180 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x004FC187);  // 004FC182 call 0x004B14F0
    c.eax = c.esp + 0x34u;  // 004FC187 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FC18B push eax
    c.ecx = c.esp + 0x18u;  // 004FC18C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FC190 push ecx
    CallAt(c, 0x0011D820, 0x004FC196);  // 004FC191 call 0x0011D820
    c.esp = c.esp + 0x14u;  // 004FC196 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_004FC173;  // 004FC19B jz 0x004FC173
loc_004FC19D:
    c.ecx = c.esp + 0x8u;  // 004FC19D lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004FC1A1 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004FC1AB);  // 004FC1A6 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004FC1AB lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004FC1AF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FC1BC);  // 004FC1B7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004FC1BC mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004FC1C0 pop edi
    W32(c.fs_base, c.ecx);  // 004FC1C1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FC1C8 pop esi
    c.esp = c.esp + 0x14u;  // 004FC1C9 add esp, 0x14
    return Ret(c);  // 004FC1CC ret
}

// BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeedMode2 (00503F47): calls DynArray_Resize, the script interface's GScr_Vehicle_SetSpeedMode2, DynArray_Resize, the script interface's GScr_ConnectPaths, Scr_Wait
void BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeedMode2(X86Context& c) {
    c.esp = c.esp;  // 00503F47 lea esp, [esp]
    c.edi = c.edi;  // 00503F4E mov edi, edi
loc_00503F50:
    c.edi = c.eax + 0x960u;  // 00503F50 lea edi, [eax+0x960]
    c.eax = R32(c.edi + 0x8u);  // 00503F56 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00503F59 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00503F5E jb 0x00503F6C
        c.edx = c.esi + 0x3u;  // 00503F60 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00503F63 push edx
        Push(c, c.esi);  // 00503F64 push esi
        c.ecx = c.edi;  // 00503F65 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503F6C);  // 00503F67 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503F6C mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00503F6E add eax, ebx
    c.eax = R32(c.eax);  // 00503F70 mov eax, [eax]
    Push(c, 0x40A00000u);  // 00503F72 push 0x40A00000
    Push(c, c.eax);  // 00503F77 push eax
    CallAt(c, R32(0x922894u), 0x00503F7E);  // 00503F78 call [0x00922894]
    c.edi = R32(0x921DBCu);  // 00503F7E mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x968u);  // 00503F84 mov eax, [edi+0x968]
    c.edi = c.edi + 0x960u;  // 00503F8A add edi, 0x960
    c.esp = c.esp + 0x8u;  // 00503F90 add esp, 0x08
    if (c.ebp >= c.eax) {  // 00503F95 jb 0x00503FA3
        c.ecx = c.esi + 0x3u;  // 00503F97 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00503F9A push ecx
        Push(c, c.esi);  // 00503F9B push esi
        c.ecx = c.edi;  // 00503F9C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00503FA3);  // 00503F9E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00503FA3 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00503FA5 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00503FA8 add eax, ebx
    Push(c, c.edx);  // 00503FAA push edx
    CallAt(c, R32(0x922574u), 0x00503FB1);  // 00503FAB call [0x00922574]
    Push(c, 0x3F800000u);  // 00503FB1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00503FBB);  // 00503FB6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00503FBB mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x968u);  // 00503FC0 mov edx, [eax+0x968]
    c.esp = c.esp + 0x8u;  // 00503FC6 add esp, 0x08
    c.esi = c.esi + 1u;  // 00503FC9 inc esi
    c.ecx = c.esi - 0x1u;  // 00503FCA lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00503FCD add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00503F50;  // 00503FD2 jl 0x00503F50
    c.edi = Pop(c);  // 00503FD8 pop edi
    c.esi = Pop(c);  // 00503FD9 pop esi
    c.ebp = Pop(c);  // 00503FDA pop ebp
    c.ebx = Pop(c);  // 00503FDB pop ebx
    return Ret(c);  // 00503FDC ret
}

// Scr_StartThread_ent_KASSPASS (00508A90): calls Scr_Wait, DynArray_Resize, the script interface's GScr_Vehicle_FireWeapon, Scr_Wait, the script interface's GScr_GetEntArray ("destroyme_stuart"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_kasserine_pass_EmplacedStuartCoax; in an SEH frame, its script strings released
void Scr_StartThread_ent_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00508A90 push 0xFFFFFFFF
    Push(c, 0x3478D7u);  // 00508A92 push 0x3478D7
    c.eax = R32(c.fs_base);  // 00508A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00508A9D push eax
    W32(c.fs_base, c.esp);  // 00508A9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00508AA5 push ecx
    Push(c, c.esi);  // 00508AA6 push esi
    Push(c, 0x3F99999Au);  // 00508AA7 push 0x3F99999A
    CallAt(c, 0x0011E4F0, 0x00508AB1);  // 00508AAC call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 00508AB1 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 00508AB7 mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 00508ABD add esi, 0x888
    c.esp = c.esp + 0x4u;  // 00508AC3 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00508AC8 jnbe 0x00508AD5
        Push(c, 0x4u);  // 00508ACA push 0x04
        Push(c, 0x1u);  // 00508ACC push 0x01
        c.ecx = c.esi;  // 00508ACE mov ecx, esi
        CallAt(c, 0x00015A90, 0x00508AD5);  // 00508AD0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00508AD5 mov esi, [esi]
    c.eax = R32(c.esi);  // 00508AD7 mov eax, [esi]
    Push(c, c.eax);  // 00508AD9 push eax
    CallAt(c, R32(0x9228D4u), 0x00508AE0);  // 00508ADA call [0x009228D4]
    Push(c, 0x40133333u);  // 00508AE0 push 0x40133333
    CallAt(c, 0x0011E4F0, 0x00508AEA);  // 00508AE5 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00508AEA add esp, 0x08
    Push(c, 0x800120u);  // 00508AED push 0x800120
    c.ecx = c.esp + 0x8u;  // 00508AF2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00508AFB);  // 00508AF6 call 0x0011EB50
    Push(c, 0x0u);  // 00508AFB push 0x00
    Push(c, 0x0u);  // 00508AFD push 0x00
    Push(c, 0x0u);  // 00508AFF push 0x00
    c.eax = c.esp + 0x10u;  // 00508B01 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00508B05 push 0xD786B4C
    Push(c, c.eax);  // 00508B0A push eax
    W32(c.esp + 0x24u, 0x0u);  // 00508B0B mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00508B19);  // 00508B13 call [0x009221C4]
    Push(c, 0xCu);  // 00508B19 push 0x0C
    c.esi = c.eax;  // 00508B1B mov esi, eax
    CallAt(c, R32(0x922928u), 0x00508B23);  // 00508B1D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00508B23 add esp, 0x18
    if (c.eax != 0) {  // 00508B28 jz 0x00508B3C
        W32(c.eax, 0x7F5BA0u);  // 00508B2A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500850u);  // 00508B30 mov dword ptr [eax+0x04], 0x500850
        W32(c.eax + 0x8u, c.esi);  // 00508B37 mov [eax+0x08], esi
        goto loc_00508B3E;  // 00508B3A jmp 0x00508B3E
    }
    c.eax = 0u;  // 00508B3C xor eax, eax
loc_00508B3E:
    Push(c, 0x0u);  // 00508B3E push 0x00
    Push(c, c.eax);  // 00508B40 push eax
    Push(c, c.esi);  // 00508B41 push esi
    Push(c, 0x0u);  // 00508B42 push 0x00
    Push(c, 0x0u);  // 00508B44 push 0x00
    Push(c, 0x0u);  // 00508B46 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00508B4E);  // 00508B48 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00508B4E add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00508B51 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00508B55 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00508B62);  // 00508B5D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00508B62 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 00508B66 pop esi
    W32(c.fs_base, c.ecx);  // 00508B67 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00508B6E add esp, 0x10
    return Ret(c);  // 00508B71 ret
}

// BroLvl_kasspass_Notify8EBF0D48 (00520500): calls the script interface's Scr_QueueNotify, 0x4F95E0, Scr_StartThreadFunctor1 (notify hash 0x8EBF0D48)
void BroLvl_kasspass_Notify8EBF0D48(X86Context& c) {
    Push(c, c.ecx);  // 00520500 push ecx
    c.eax = R32(0x921DBCu);  // 00520501 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00520508 jz 0x0052050F
        c.eax = c.eax + 0x4u;  // 0052050A add eax, 0x04
        goto loc_00520511;  // 0052050D jmp 0x00520511
    }
    c.eax = 0u;  // 0052050F xor eax, eax
loc_00520511:
    c.eax = R32(c.eax);  // 00520511 mov eax, [eax]
    Push(c, 0x8EBF0D48u);  // 00520513 push 0x8EBF0D48
    Push(c, c.eax);  // 00520518 push eax
    CallAt(c, R32(0x9221A4u), 0x0052051F);  // 00520519 call [0x009221A4]
    c.edx = R32(c.esp + 0x10u);  // 0052051F mov edx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00520523 add esp, 0x04
    c.eax = c.esp;  // 00520526 mov eax, esp
    W32(c.eax, 0x3u);  // 00520528 mov dword ptr [eax], 0x03
    Push(c, c.ecx);  // 0052052E push ecx
    c.eax = c.esp;  // 0052052F mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00520531 mov byte ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EACu));  // 00520534 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0052053C movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 00520542 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00520546 push eax
    Push(c, c.ecx);  // 00520547 push ecx
    c.eax = c.esp;  // 00520548 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0052054A mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 0052054D push ecx
    c.eax = c.esp;  // 0052054E mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00520550 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00520553 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00520554 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00520558 mov eax, esp
    W32(c.eax, c.ecx);  // 0052055A mov [eax], ecx
    Push(c, c.ecx);  // 0052055C push ecx
    c.eax = c.esp;  // 0052055D mov eax, esp
    W32(c.eax, c.edx);  // 0052055F mov [eax], edx
    CallAt(c, 0x004F95E0, 0x00520566);  // 00520561 call 0x004F95E0
    c.eax = R32(0x921DBCu);  // 00520566 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 0052056B add esp, 0x1C
    if (c.eax != 0) {  // 00520570 jz 0x00520577
        c.eax = c.eax + 0x4u;  // 00520572 add eax, 0x04
        goto loc_00520579;  // 00520575 jmp 0x00520579
    }
    c.eax = 0u;  // 00520577 xor eax, eax
loc_00520579:
    c.eax = R32(c.eax);  // 00520579 mov eax, [eax]
    Push(c, c.ecx);  // 0052057B push ecx
    c.ecx = c.esp;  // 0052057C mov ecx, esp
    Push(c, 0x51E570u);  // 0052057E push 0x51E570
    Push(c, 0x0u);  // 00520583 push 0x00
    Push(c, 0x0u);  // 00520585 push 0x00
    Push(c, 0x0u);  // 00520587 push 0x00
    Push(c, 0x0u);  // 00520589 push 0x00
    W32(c.ecx, c.eax);  // 0052058B mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00520592);  // 0052058D call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 00520592 add esp, 0x1C
    return Ret(c);  // 00520595 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB560) { decomp::BroLvl_kasserine_pass_FollowDenleyObjectives(ctx); }
DECOMP_FUNC(004EE5A0) { decomp::BroLvl_kasserine_pass_SetCharacterModelsLod0(ctx); }
DECOMP_FUNC(004EE6A0) { decomp::BroLvl_kasserine_pass_SetCharacterModelsLod0_KASSPASS_4EE6A0(ctx); }
DECOMP_FUNC(004EEFF0) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait(ctx); }
DECOMP_FUNC(004EFF10) { decomp::BroLvl_kasspass_GetZoneAtPoint_WaitOnObject_e1to3_backgate_warn(ctx); }
DECOMP_FUNC(004F0340) { decomp::BroLvl_kasspass_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(004F0D10) { decomp::BroLvl_kasspass_GetOrigin_Wait(ctx); }
DECOMP_FUNC(004F0FD0) { decomp::BroLvl_kasserine_pass_PanzerschreckPickup(ctx); }
DECOMP_FUNC(004F2770) { decomp::BroLvl_kasspass_EndOn_QueueNotify(ctx); }
DECOMP_FUNC(004F5090) { decomp::BroLvl_kasspass_SpawnerGroupParams_Init_EndOnString_end_e3_big_battle(ctx); }
DECOMP_FUNC(004F5A90) { decomp::BroLvl_kasspass_EndOn_Wait_All_of_the_engineers_were_ki(ctx); }
DECOMP_FUNC(004F994D) { decomp::BroLvl_kasspass_Default_4D917BA7_Wait(ctx); }
DECOMP_FUNC(004FC080) { decomp::Bro_kasserine_pass__Kelly_WatchOut(ctx); }
DECOMP_FUNC(004FC120) { decomp::BroLvl_kasspass_WaitTillOutputStr_ORAN(ctx); }
DECOMP_FUNC(00503F47) { decomp::BroLvl_kasspass_DynArray_Resize_Vehicle_SetSpeedMode2(ctx); }
DECOMP_FUNC(00508A90) { decomp::Scr_StartThread_ent_KASSPASS(ctx); }
DECOMP_FUNC(00520500) { decomp::BroLvl_kasspass_Notify8EBF0D48(ctx); }
