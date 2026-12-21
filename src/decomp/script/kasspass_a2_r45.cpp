// script / KASSPASS mission section, agent 2 round 45: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasspass_ScrWait_NotifyName_GetEntArray_activate_destroy_tanks_objec (004F7AF0): calls ScrWait_NotifyName ("activate destroy tanks objective"), the script interface's GScr_GetEntArray ("player_tank"), the script interface's ScrEnt_GetOrigin ("active"), Scr_HashScriptString, the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("done"), ScrWait_NotifyName ("activate get to foxholes objective"), the script interface's GScr_GetNode ("targetname", "event2_foxhole_1_0"), the script interface's ScrPathNode_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "event2_retreat_pos0"), the script interface's ScrPathNode_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), ScrWait_NotifyName ("activate meet tank commander objective"), the script interface's GScr_GetEntArray ("e3_player_tank_commander"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("meet tank commander objective complete"), the script interface's Scr_SetObjectiveState ("done"), ScrWait_NotifyName ("activate follow denley to engineers objective"), the script interface's Scr_SetStringByName ("active"), the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("follow denley to engineers objective complete"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e4_escort_objective"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, ScrWait_NotifyName ("escort engineers objective complete"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("e5_destroytanks_objective"), the script interface's ScrEnt_GetOrigin ("active"), Scr_HashScriptString, the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("done"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), the script interface's Objective_Delete (2 times), the script interface's GScr_GetEntArray ("e6_escort_engineers_to_minefield"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e6_escort_engineers_to_minefield"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's GScr_GetEntArray ("e6_escort_engineers_to_minefield"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_WaitTill, the script interface's GScr_GetEntArray ("e6_escort_engineers_to_minefield"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F8B5F, Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("done"), the script interface's Objective_Delete, the script interface's GScr_GetEntArray ("e7_defend_engineers_objective"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F8D00, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e8_regroup_objective"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F8E2E, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e8_recapture_waypoints"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F8F5C, the script interface's ScrIface_Alloc, a tail jump to 0x4F8F84, the script interface's Scr_CreateThread, a tail jump to 0x4F8FA7, Scr_WaitTill, a tail jump to 0x4F8FD0, the script interface's Scr_QueueNotify, Scr_Wait (3 times), a tail jump to 0x4F901C ("e8_recapture_waypoints_set_two"), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, a tail jump to 0x4F905C, the script interface's Scr_CreateThread, a tail jump to 0x4F908C, Scr_WaitTill, a tail jump to 0x4F90B5, the script interface's Scr_QueueNotify, Scr_Wait (3 times), the script interface's GScr_GetEntArray ("m2a1_"), the script interface's ScrEnt_GetOrigin ("active"), Scr_HashScriptString, the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F9234, Scr_WaitTill, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e9_sdk_charge_glow"), the script interface's Ent_ClearFlag400, the script interface's GScr_GetEntArray ("e9_sdk"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_Wait, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_GetEntArray ("e9_regroup_objective"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, a tail jump to 0x4F9561, Scr_WaitTill, the script interface's Scr_SetObjectiveState ("done") (notify hashes 0xFFFFFFFF, 0x87CBEA3D, 0x9E45FFE8, 0x7A60C032, 0xC76EDC4E, 0x16A2D08A, 0xCBA38D53, 0xFAEF2350, 0x342781BD, 0x822AE122, 0x71DA05EE, 0x1AD93FCE, 0x18D93FCE, 0x1ED93FCE, 0x1CD93FCE, 0x65E380D9, 0xF2A22FB7, 0xD08EA204, 0xF4A22FB7, 0xEE73D736, 0x3F000000, 0xF73248FE); sets to 1 the byte +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_ScrWait_NotifyName_GetEntArray_activate_destroy_tanks_objec(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F7AF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F7AF6 push 0xFFFFFFFF
    Push(c, 0x3469A3u);  // 004F7AF8 push 0x3469A3
    Push(c, c.eax);  // 004F7AFD push eax
    c.eax = R32(0x921DBCu);  // 004F7AFE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F7B03 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 004F7B0A sub esp, 0x40
    Push(c, c.ebx);  // 004F7B0D push ebx
    Push(c, c.ebp);  // 004F7B0E push ebp
    W32(c.eax + 0x9E4u, 0x1u);  // 004F7B0F mov dword ptr [eax+0x9E4], 0x01
    c.eax = R32(0x921DBCu);  // 004F7B19 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 004F7B20 push esi
    Push(c, c.edi);  // 004F7B21 push edi
    if (ua != 0) {  // 004F7B22 jz 0x004F7B29
        c.ecx = c.eax + 0x4u;  // 004F7B24 lea ecx, [eax+0x04]
        goto loc_004F7B2B;  // 004F7B27 jmp 0x004F7B2B
    }
    c.ecx = 0u;  // 004F7B29 xor ecx, ecx
loc_004F7B2B:
    Push(c, 0x7FF8CCu);  // 004F7B2B push 0x7FF8CC
    Push(c, c.ecx);  // 004F7B30 push ecx
    c.ecx = R32(c.ecx);  // 004F7B31 mov ecx, [ecx]
    c.eax = c.esp;  // 004F7B33 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004F7B35 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004F7B39 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F7B40);  // 004F7B3B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F7B40 add esp, 0x08
    Push(c, 0x82DD9Cu);  // 004F7B43 push 0x82DD9C
    c.ecx = c.esp + 0x14u;  // 004F7B48 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F7B51);  // 004F7B4C call 0x0011EB50
    Push(c, 0x0u);  // 004F7B51 push 0x00
    Push(c, 0x0u);  // 004F7B53 push 0x00
    Push(c, 0x0u);  // 004F7B55 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004F7B57 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004F7B5B push 0xD786B4C
    Push(c, c.edx);  // 004F7B60 push edx
    W32(c.esp + 0x6Cu, 0x0u);  // 004F7B61 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F7B6F);  // 004F7B69 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004F7B6F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004F7B72 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004F7B75 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 004F7B79 mov [esp+0x14], eax
    W32(c.esp + 0x58u, c.esi);  // 004F7B7D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7B86);  // 004F7B81 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F7B86 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x930u);  // 004F7B8B mov eax, [eax+0x930]
    c.ecx = 0u;  // 004F7B91 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F7B95 setnle cl
    c.eax = c.ecx;  // 004F7B98 mov eax, ecx
    if (c.eax == 0) goto loc_004F7CCE;  // 004F7B9C jz 0x004F7CCE
loc_004F7BA2:
    Push(c, 0x83AECCu);  // 004F7BA2 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 004F7BA7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F7BB0);  // 004F7BAB call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F7BB0 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F7BB6 mov eax, [edx+0x930]
    Push(c, c.eax);  // 004F7BBC push eax
    c.ecx = c.esp + 0x24u;  // 004F7BBD lea ecx, [esp+0x24]
    Push(c, 0x800778u);  // 004F7BC1 push 0x800778
    Push(c, c.ecx);  // 004F7BC6 push ecx
    W32(c.esp + 0x64u, 0x1u);  // 004F7BC7 mov dword ptr [esp+0x64], 0x01
    CallAt(c, 0x0011A7D0, 0x004F7BD4);  // 004F7BCF call 0x0011A7D0
    Push(c, 0x800770u);  // 004F7BD4 push 0x800770
    Push(c, c.eax);  // 004F7BD9 push eax
    c.edx = c.esp + 0x30u;  // 004F7BDA lea edx, [esp+0x30]
    Push(c, c.edx);  // 004F7BDE push edx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 004F7BDF mov byte ptr [esp+0x70], 0x02
    CallAt(c, 0x0011EEC0, 0x004F7BE9);  // 004F7BE4 call 0x0011EEC0
    c.edi = c.eax;  // 004F7BE9 mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 004F7BEB mov eax, [esp+0x2C]
    Push(c, c.eax);  // 004F7BEF push eax
    c.ecx = c.esp + 0x60u;  // 004F7BF0 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004F7BF4 push ecx
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 004F7BF5 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x922B20u), 0x004F7C00);  // 004F7BFA call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 004F7C00 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 004F7C03 mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 004F7C05 mov ebp, [eax+0x04]
    c.eax = c.esp + 0x44u;  // 004F7C08 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F7C0C push edi
    Push(c, c.eax);  // 004F7C0D push eax
    W32(c.esp + 0x68u, c.edx);  // 004F7C0E mov [esp+0x68], edx
    CallAt(c, 0x0011D8B0, 0x004F7C17);  // 004F7C12 call 0x0011D8B0
    c.edx = R32(c.esp + 0x68u);  // 004F7C17 mov edx, [esp+0x68]
    c.eax = R32(c.eax);  // 004F7C1B mov eax, [eax]
    c.ecx = R32(0x921DBCu);  // 004F7C1D mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F7C23 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x5Cu, c.edx);  // 004F7C29 mov [esp+0x5C], edx
    c.edx = c.esp + 0x54u;  // 004F7C2D lea edx, [esp+0x54]
    Push(c, c.edx);  // 004F7C31 push edx
    Push(c, c.eax);  // 004F7C32 push eax
    c.eax = c.esp + 0x40u;  // 004F7C33 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004F7C37 push eax
    Push(c, c.ecx);  // 004F7C38 push ecx
    W32(c.esp + 0x64u, c.ebx);  // 004F7C39 mov [esp+0x64], ebx
    W32(c.esp + 0x68u, c.ebp);  // 004F7C3D mov [esp+0x68], ebp
    CallAt(c, R32(0x9222B4u), 0x004F7C47);  // 004F7C41 call [0x009222B4]
    c.esp = c.esp + 0x38u;  // 004F7C47 add esp, 0x38
    c.ecx = c.esp + 0x1Cu;  // 004F7C4A lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004F7C4E mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x004F7C58);  // 004F7C53 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004F7C58 lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 004F7C5C mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x004F7C66);  // 004F7C61 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F7C66 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004F7C6A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7C73);  // 004F7C6E call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F7C73 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F7C79 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F7C7F push eax
    CallAt(c, R32(0x9222D0u), 0x004F7C86);  // 004F7C80 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F7C86 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F7C8B add esp, 0x04
    if (c.eax != 0) {  // 004F7C90 jz 0x004F7C97
        c.ecx = c.eax + 0x4u;  // 004F7C92 lea ecx, [eax+0x04]
        goto loc_004F7C99;  // 004F7C95 jmp 0x004F7C99
    }
    c.ecx = 0u;  // 004F7C97 xor ecx, ecx
loc_004F7C99:
    c.edx = R32(c.ecx);  // 004F7C99 mov edx, [ecx]
    c.eax = 0x342781BDu;  // 004F7C9B mov eax, 0x342781BD
    Push(c, c.eax);  // 004F7CA0 push eax
    Push(c, c.ecx);  // 004F7CA1 push ecx
    c.eax = c.esp;  // 004F7CA2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F7CA4 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F7CA8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F7CAF);  // 004F7CAA call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F7CAF mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x930u);  // 004F7CB4 mov eax, [eax+0x930]
    c.ecx = 0u;  // 004F7CBA xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004F7CBC add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F7CC1 setnle cl
    c.eax = c.ecx;  // 004F7CC4 mov eax, ecx
    if (c.eax != 0) goto loc_004F7BA2;  // 004F7CC8 jnz 0x004F7BA2
loc_004F7CCE:
    Push(c, 0x83AECCu);  // 004F7CCE push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 004F7CD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F7CDC);  // 004F7CD7 call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 004F7CDC mov edx, [esp+0x14]
    Push(c, c.edx);  // 004F7CE0 push edx
    c.eax = c.esp + 0x48u;  // 004F7CE1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004F7CE5 push eax
    W32(c.esp + 0x60u, 0x4u);  // 004F7CE6 mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x922B20u), 0x004F7CF4);  // 004F7CEE call [0x00922B20]
    c.edx = R32(c.eax);  // 004F7CF4 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F7CF6 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F7CFC mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F7D02 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F7D06 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F7D09 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F7D0C mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F7D10 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F7D14 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F7D15 mov [esp+0x40], eax
    Push(c, 0x87CBEA3Du);  // 004F7D19 push 0x87CBEA3D
    c.eax = c.esp + 0x20u;  // 004F7D1E lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F7D22 push eax
    Push(c, c.ecx);  // 004F7D23 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F7D2A);  // 004F7D24 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F7D2A add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004F7D2D lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004F7D31 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7D3A);  // 004F7D35 call 0x0011D640
    Push(c, 0x83AE34u);  // 004F7D3A push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F7D3F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F7D48);  // 004F7D43 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F7D48 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F7D4E mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F7D54 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F7D58 push edx
    Push(c, c.eax);  // 004F7D59 push eax
    W32(c.esp + 0x60u, 0x5u);  // 004F7D5A mov dword ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9222BCu), 0x004F7D68);  // 004F7D62 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F7D68 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F7D6B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F7D6F mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7D78);  // 004F7D73 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F7D78 mov eax, [0x00921DBC]
    c.ebp = 0x1u;  // 004F7D7D mov ebp, 0x01
    W32(c.eax + 0x9E4u, c.ebp);  // 004F7D82 mov [eax+0x9E4], ebp
    c.eax = R32(0x921DBCu);  // 004F7D88 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F7D8F jz 0x004F7D96
        c.ecx = c.eax + 0x4u;  // 004F7D91 lea ecx, [eax+0x04]
        goto loc_004F7D98;  // 004F7D94 jmp 0x004F7D98
    }
    c.ecx = 0u;  // 004F7D96 xor ecx, ecx
loc_004F7D98:
    Push(c, 0x7FF878u);  // 004F7D98 push 0x7FF878
    Push(c, c.ecx);  // 004F7D9D push ecx
    c.ecx = R32(c.ecx);  // 004F7D9E mov ecx, [ecx]
    c.eax = c.esp;  // 004F7DA0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F7DA2 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F7DA6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F7DAD);  // 004F7DA8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F7DAD add esp, 0x08
    Push(c, 0x82DDA8u);  // 004F7DB0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004F7DB5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F7DBE);  // 004F7DB9 call 0x0011EB50
    c.ebx = 0x6u;  // 004F7DBE mov ebx, 0x06
    Push(c, 0x80075Cu);  // 004F7DC3 push 0x80075C
    c.ecx = c.esp + 0x18u;  // 004F7DC8 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004F7DCC mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x004F7DD5);  // 004F7DD0 call 0x0011EB50
    Push(c, 0x0u);  // 004F7DD5 push 0x00
    Push(c, 0x0u);  // 004F7DD7 push 0x00
    c.edx = c.esp + 0x18u;  // 004F7DD9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F7DDD push edx
    c.eax = c.esp + 0x20u;  // 004F7DDE lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F7DE2 push eax
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 004F7DE3 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221CCu), 0x004F7DEE);  // 004F7DE8 call [0x009221CC]
    c.edi = c.eax;  // 004F7DEE mov edi, eax
    c.esp = c.esp + 0x10u;  // 004F7DF0 add esp, 0x10
    if (c.edi == c.esi) {  // 004F7DF5 jnz 0x004F7DF9
        c.edi = 0u;  // 004F7DF7 xor edi, edi
    }
    c.ecx = c.esp + 0x14u;  // 004F7DF9 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004F7DFD mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x004F7E06);  // 004F7E01 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F7E06 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004F7E0A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7E13);  // 004F7E0E call 0x0011D640
    Push(c, 0x83AECCu);  // 004F7E13 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F7E18 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F7E21);  // 004F7E1C call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F7E21 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F7E25 push edi
    Push(c, c.ecx);  // 004F7E26 push ecx
    W32(c.esp + 0x60u, 0x8u);  // 004F7E27 mov dword ptr [esp+0x60], 0x08
    CallAt(c, R32(0x922AB8u), 0x004F7E35);  // 004F7E2F call [0x00922AB8]
    c.edx = R32(0x921DBCu);  // 004F7E35 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F7E3B mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F7E41 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F7E43 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F7E47 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F7E4A mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F7E4D mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F7E51 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F7E55 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F7E56 mov [esp+0x40], eax
    Push(c, 0x9E45FFE8u);  // 004F7E5A push 0x9E45FFE8
    c.eax = c.esp + 0x24u;  // 004F7E5F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F7E63 push eax
    Push(c, c.ecx);  // 004F7E64 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F7E6B);  // 004F7E65 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F7E6B add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F7E6E lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F7E72 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7E7B);  // 004F7E76 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F7E7B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F7E81 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F7E87 push eax
    CallAt(c, R32(0x9222D0u), 0x004F7E8E);  // 004F7E88 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F7E8E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F7E93 add esp, 0x04
    if (c.eax != 0) {  // 004F7E98 jz 0x004F7E9F
        c.ecx = c.eax + 0x4u;  // 004F7E9A lea ecx, [eax+0x04]
        goto loc_004F7EA1;  // 004F7E9D jmp 0x004F7EA1
    }
    c.ecx = 0u;  // 004F7E9F xor ecx, ecx
loc_004F7EA1:
    c.edx = R32(c.ecx);  // 004F7EA1 mov edx, [ecx]
    c.eax = 0x8B89C996u;  // 004F7EA3 mov eax, 0x8B89C996
    Push(c, c.eax);  // 004F7EA8 push eax
    Push(c, c.ecx);  // 004F7EA9 push ecx
    c.eax = c.esp;  // 004F7EAA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F7EAC mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F7EB0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F7EB7);  // 004F7EB2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F7EB7 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F7EBA push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F7EBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F7EC8);  // 004F7EC3 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F7EC8 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F7ECD mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F7ED3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F7ED7 push ecx
    Push(c, c.eax);  // 004F7ED8 push eax
    W32(c.esp + 0x60u, 0x9u);  // 004F7ED9 mov dword ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9222BCu), 0x004F7EE7);  // 004F7EE1 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F7EE7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F7EEA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F7EEE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7EF7);  // 004F7EF2 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F7EF7 mov edx, [0x00921DBC]
    W32(c.edx + 0x9E4u, c.ebp);  // 004F7EFD mov [edx+0x9E4], ebp
    c.eax = R32(0x921DBCu);  // 004F7F03 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F7F0A jz 0x004F7F11
        c.ecx = c.eax + 0x4u;  // 004F7F0C lea ecx, [eax+0x04]
        goto loc_004F7F13;  // 004F7F0F jmp 0x004F7F13
    }
    c.ecx = 0u;  // 004F7F11 xor ecx, ecx
loc_004F7F13:
    c.eax = 0xDFBABEE1u;  // 004F7F13 mov eax, 0xDFBABEE1
    Push(c, c.eax);  // 004F7F18 push eax
    Push(c, c.ecx);  // 004F7F19 push ecx
    c.ecx = R32(c.ecx);  // 004F7F1A mov ecx, [ecx]
    c.eax = c.esp;  // 004F7F1C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F7F1E mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F7F22 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F7F29);  // 004F7F24 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F7F29 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004F7F2C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004F7F31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F7F3A);  // 004F7F35 call 0x0011EB50
    c.ebx = 0xAu;  // 004F7F3A mov ebx, 0x0A
    Push(c, 0x800748u);  // 004F7F3F push 0x800748
    c.ecx = c.esp + 0x18u;  // 004F7F44 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 004F7F48 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x004F7F51);  // 004F7F4C call 0x0011EB50
    Push(c, 0x0u);  // 004F7F51 push 0x00
    Push(c, 0x0u);  // 004F7F53 push 0x00
    c.edx = c.esp + 0x18u;  // 004F7F55 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F7F59 push edx
    c.eax = c.esp + 0x20u;  // 004F7F5A lea eax, [esp+0x20]
    Push(c, c.eax);  // 004F7F5E push eax
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 004F7F5F mov byte ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221CCu), 0x004F7F6A);  // 004F7F64 call [0x009221CC]
    c.edi = c.eax;  // 004F7F6A mov edi, eax
    c.esp = c.esp + 0x10u;  // 004F7F6C add esp, 0x10
    if (c.edi == c.esi) {  // 004F7F71 jnz 0x004F7F75
        c.edi = 0u;  // 004F7F73 xor edi, edi
    }
    c.ecx = c.esp + 0x14u;  // 004F7F75 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004F7F79 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x004F7F82);  // 004F7F7D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F7F82 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004F7F86 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7F8F);  // 004F7F8A call 0x0011D640
    Push(c, 0x83AECCu);  // 004F7F8F push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F7F94 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F7F9D);  // 004F7F98 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F7F9D lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F7FA1 push edi
    Push(c, c.ecx);  // 004F7FA2 push ecx
    W32(c.esp + 0x60u, 0xCu);  // 004F7FA3 mov dword ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x922AB8u), 0x004F7FB1);  // 004F7FAB call [0x00922AB8]
    c.edx = R32(0x921DBCu);  // 004F7FB1 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F7FB7 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F7FBD mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F7FBF mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F7FC3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F7FC6 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F7FC9 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F7FCD lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F7FD1 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F7FD2 mov [esp+0x40], eax
    Push(c, 0x7A60C032u);  // 004F7FD6 push 0x7A60C032
    c.eax = c.esp + 0x24u;  // 004F7FDB lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F7FDF push eax
    Push(c, c.ecx);  // 004F7FE0 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F7FE7);  // 004F7FE1 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F7FE7 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F7FEA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F7FEE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F7FF7);  // 004F7FF2 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F7FF7 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F7FFD mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8003 push eax
    CallAt(c, R32(0x9222D0u), 0x004F800A);  // 004F8004 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F800A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F800F add esp, 0x04
    if (c.eax != 0) {  // 004F8014 jz 0x004F801B
        c.ecx = c.eax + 0x4u;  // 004F8016 lea ecx, [eax+0x04]
        goto loc_004F801D;  // 004F8019 jmp 0x004F801D
    }
    c.ecx = 0u;  // 004F801B xor ecx, ecx
loc_004F801D:
    c.edx = R32(c.ecx);  // 004F801D mov edx, [ecx]
    c.eax = 0x8B890996u;  // 004F801F mov eax, 0x8B890996
    Push(c, c.eax);  // 004F8024 push eax
    Push(c, c.ecx);  // 004F8025 push ecx
    c.eax = c.esp;  // 004F8026 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8028 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F802C mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8033);  // 004F802E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8033 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8036 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F803B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8044);  // 004F803F call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8044 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F8049 mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F804F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8053 push ecx
    Push(c, c.eax);  // 004F8054 push eax
    W32(c.esp + 0x60u, 0xDu);  // 004F8055 mov dword ptr [esp+0x60], 0x0D
    CallAt(c, R32(0x9222BCu), 0x004F8063);  // 004F805D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8063 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8066 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F806A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8073);  // 004F806E call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F8073 mov edx, [0x00921DBC]
    W32(c.edx + 0x9E4u, c.ebp);  // 004F8079 mov [edx+0x9E4], ebp
    c.eax = R32(0x921DBCu);  // 004F807F mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F8086 jz 0x004F808D
        c.ecx = c.eax + 0x4u;  // 004F8088 lea ecx, [eax+0x04]
        goto loc_004F808F;  // 004F808B jmp 0x004F808F
    }
    c.ecx = 0u;  // 004F808D xor ecx, ecx
loc_004F808F:
    Push(c, 0x7FF818u);  // 004F808F push 0x7FF818
    Push(c, c.ecx);  // 004F8094 push ecx
    c.ecx = R32(c.ecx);  // 004F8095 mov ecx, [ecx]
    c.eax = c.esp;  // 004F8097 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8099 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F809D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F80A4);  // 004F809F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F80A4 add esp, 0x08
    Push(c, 0x80072Cu);  // 004F80A7 push 0x80072C
    c.ecx = c.esp + 0x18u;  // 004F80AC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F80B5);  // 004F80B0 call 0x0011EB50
    Push(c, 0x0u);  // 004F80B5 push 0x00
    Push(c, 0x0u);  // 004F80B7 push 0x00
    Push(c, 0x0u);  // 004F80B9 push 0x00
    c.edx = c.esp + 0x20u;  // 004F80BB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F80BF push 0xD786B4C
    Push(c, c.edx);  // 004F80C4 push edx
    W32(c.esp + 0x6Cu, 0xEu);  // 004F80C5 mov dword ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004F80D3);  // 004F80CD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F80D3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F80D6 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F80DA mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F80DC mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F80E5);  // 004F80E0 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F80E5 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F80EA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F80F3);  // 004F80EE call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F80F3 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F80F7 push edi
    Push(c, c.eax);  // 004F80F8 push eax
    W32(c.esp + 0x60u, 0xFu);  // 004F80F9 mov dword ptr [esp+0x60], 0x0F
    CallAt(c, R32(0x922B20u), 0x004F8107);  // 004F8101 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8107 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F8109 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F810F mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8115 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8119 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F811C mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F811F mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8123 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8127 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8128 mov [esp+0x40], eax
    Push(c, 0xC76EDC4Eu);  // 004F812C push 0xC76EDC4E
    c.eax = c.esp + 0x24u;  // 004F8131 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8135 push eax
    Push(c, c.ecx);  // 004F8136 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F813D);  // 004F8137 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F813D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8140 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8144 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F814D);  // 004F8148 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F814D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8153 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8159 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8160);  // 004F815A call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8160 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8165 add esp, 0x04
    if (c.eax != 0) {  // 004F816A jz 0x004F8171
        c.ecx = c.eax + 0x4u;  // 004F816C lea ecx, [eax+0x04]
        goto loc_004F8173;  // 004F816F jmp 0x004F8173
    }
    c.ecx = 0u;  // 004F8171 xor ecx, ecx
loc_004F8173:
    c.edx = R32(c.ecx);  // 004F8173 mov edx, [ecx]
    Push(c, 0x7FF950u);  // 004F8175 push 0x7FF950
    Push(c, c.ecx);  // 004F817A push ecx
    c.eax = c.esp;  // 004F817B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F817D mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8181 mov [eax], edx
    CallAt(c, 0x0011E750, 0x004F8188);  // 004F8183 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F8188 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F818B push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8190 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8199);  // 004F8194 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8199 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F819E mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F81A4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F81A8 push ecx
    Push(c, c.eax);  // 004F81A9 push eax
    W32(c.esp + 0x60u, 0x10u);  // 004F81AA mov dword ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9222BCu), 0x004F81B8);  // 004F81B2 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F81B8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F81BB lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F81BF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F81C8);  // 004F81C3 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F81C8 mov edx, [0x00921DBC]
    W32(c.edx + 0x9E4u, c.ebp);  // 004F81CE mov [edx+0x9E4], ebp
    c.eax = R32(0x921DBCu);  // 004F81D4 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F81DB jz 0x004F81E2
        c.ecx = c.eax + 0x4u;  // 004F81DD lea ecx, [eax+0x04]
        goto loc_004F81E4;  // 004F81E0 jmp 0x004F81E4
    }
    c.ecx = 0u;  // 004F81E2 xor ecx, ecx
loc_004F81E4:
    Push(c, 0x7FF920u);  // 004F81E4 push 0x7FF920
    Push(c, c.ecx);  // 004F81E9 push ecx
    c.ecx = R32(c.ecx);  // 004F81EA mov ecx, [ecx]
    c.eax = c.esp;  // 004F81EC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F81EE mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F81F2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F81F9);  // 004F81F4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F81F9 add esp, 0x08
    Push(c, 0x83AECCu);  // 004F81FC push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8201 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F820A);  // 004F8205 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F820A mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F8210 mov eax, [edx+0x9E4]
    Push(c, 0x16A2D08Au);  // 004F8216 push 0x16A2D08A
    c.ecx = c.esp + 0x18u;  // 004F821B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F821F push ecx
    Push(c, c.eax);  // 004F8220 push eax
    W32(c.esp + 0x64u, 0x11u);  // 004F8221 mov dword ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9222B0u), 0x004F822F);  // 004F8229 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004F822F add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 004F8232 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8236 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F823F);  // 004F823A call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F823F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F8245 mov eax, [edx+0x9E4]
    Push(c, c.eax);  // 004F824B push eax
    CallAt(c, R32(0x9222D0u), 0x004F8252);  // 004F824C call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8252 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8257 add esp, 0x04
    if (c.eax != 0) {  // 004F825C jz 0x004F8263
        c.ecx = c.eax + 0x4u;  // 004F825E lea ecx, [eax+0x04]
        goto loc_004F8265;  // 004F8261 jmp 0x004F8265
    }
    c.ecx = 0u;  // 004F8263 xor ecx, ecx
loc_004F8265:
    Push(c, 0x7FF8F0u);  // 004F8265 push 0x7FF8F0
    Push(c, c.ecx);  // 004F826A push ecx
    c.ecx = R32(c.ecx);  // 004F826B mov ecx, [ecx]
    c.eax = c.esp;  // 004F826D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F826F mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F8273 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004F827A);  // 004F8275 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004F827A add esp, 0x08
    Push(c, 0x83AE34u);  // 004F827D push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8282 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F828B);  // 004F8286 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F828B mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F8291 mov eax, [edx+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8297 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F829B push ecx
    Push(c, c.eax);  // 004F829C push eax
    W32(c.esp + 0x60u, 0x12u);  // 004F829D mov dword ptr [esp+0x60], 0x12
    CallAt(c, R32(0x9222BCu), 0x004F82AB);  // 004F82A5 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F82AB add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F82AE lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F82B2 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F82BB);  // 004F82B6 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F82BB mov edx, [0x00921DBC]
    Push(c, 0x800718u);  // 004F82C1 push 0x800718
    c.ecx = c.esp + 0x18u;  // 004F82C6 lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebp);  // 004F82CA mov [edx+0x9E4], ebp
    CallAt(c, 0x0011EB50, 0x004F82D5);  // 004F82D0 call 0x0011EB50
    Push(c, 0x0u);  // 004F82D5 push 0x00
    Push(c, 0x0u);  // 004F82D7 push 0x00
    Push(c, 0x0u);  // 004F82D9 push 0x00
    c.eax = c.esp + 0x20u;  // 004F82DB lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F82DF push 0xD786B4C
    Push(c, c.eax);  // 004F82E4 push eax
    W32(c.esp + 0x6Cu, 0x13u);  // 004F82E5 mov dword ptr [esp+0x6C], 0x13
    CallAt(c, R32(0x9221C4u), 0x004F82F3);  // 004F82ED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F82F3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F82F6 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F82FA mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F82FC mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8305);  // 004F8300 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8305 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F830A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8313);  // 004F830E call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8313 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8317 push edi
    Push(c, c.ecx);  // 004F8318 push ecx
    W32(c.esp + 0x60u, 0x14u);  // 004F8319 mov dword ptr [esp+0x60], 0x14
    CallAt(c, R32(0x922B20u), 0x004F8327);  // 004F8321 call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8327 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F832D mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8333 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8335 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8339 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F833C mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F833F mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8343 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8347 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8348 mov [esp+0x40], eax
    Push(c, 0xCBA38D53u);  // 004F834C push 0xCBA38D53
    c.eax = c.esp + 0x24u;  // 004F8351 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8355 push eax
    Push(c, c.ecx);  // 004F8356 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F835D);  // 004F8357 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F835D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8360 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8364 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F836D);  // 004F8368 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F836D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8373 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8379 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8380);  // 004F837A call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8380 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8385 add esp, 0x04
    if (c.eax != 0) {  // 004F838A jz 0x004F8391
        c.ecx = c.eax + 0x4u;  // 004F838C lea ecx, [eax+0x04]
        goto loc_004F8393;  // 004F838F jmp 0x004F8393
    }
    c.ecx = 0u;  // 004F8391 xor ecx, ecx
loc_004F8393:
    c.edx = R32(c.ecx);  // 004F8393 mov edx, [ecx]
    Push(c, 0x7FF978u);  // 004F8395 push 0x7FF978
    Push(c, c.ecx);  // 004F839A push ecx
    c.eax = c.esp;  // 004F839B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F839D mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F83A1 mov [eax], edx
    CallAt(c, 0x0011E750, 0x004F83A8);  // 004F83A3 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 004F83A8 mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x9E4u);  // 004F83AD mov edx, [eax+0x9E4]
    c.esp = c.esp + 0x8u;  // 004F83B3 add esp, 0x08
    c.edx = c.edx + 1u;  // 004F83B6 inc edx
    W32(c.eax + 0x9E4u, c.edx);  // 004F83B7 mov [eax+0x9E4], edx
    c.eax = R32(0x921DBCu);  // 004F83BD mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F83C4 jz 0x004F83CB
        c.eax = c.eax + 0x4u;  // 004F83C6 add eax, 0x04
        goto loc_004F83CD;  // 004F83C9 jmp 0x004F83CD
    }
    c.eax = 0u;  // 004F83CB xor eax, eax
loc_004F83CD:
    c.eax = R32(c.eax);  // 004F83CD mov eax, [eax]
    Push(c, 0xFAEF2350u);  // 004F83CF push 0xFAEF2350
    Push(c, c.eax);  // 004F83D4 push eax
    CallAt(c, R32(0x9221A4u), 0x004F83DB);  // 004F83D5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F83DB add esp, 0x08
    Push(c, 0x8006FCu);  // 004F83DE push 0x8006FC
    c.ecx = c.esp + 0x18u;  // 004F83E3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F83EC);  // 004F83E7 call 0x0011EB50
    Push(c, 0x0u);  // 004F83EC push 0x00
    Push(c, 0x0u);  // 004F83EE push 0x00
    Push(c, 0x0u);  // 004F83F0 push 0x00
    c.eax = c.esp + 0x20u;  // 004F83F2 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F83F6 push 0xD786B4C
    Push(c, c.eax);  // 004F83FB push eax
    W32(c.esp + 0x6Cu, 0x15u);  // 004F83FC mov dword ptr [esp+0x6C], 0x15
    CallAt(c, R32(0x9221C4u), 0x004F840A);  // 004F8404 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F840A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F840D lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004F8411 mov [esp+0x10], eax
    W32(c.esp + 0x58u, c.esi);  // 004F8415 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F841E);  // 004F8419 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F841E mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x930u);  // 004F8424 mov eax, [ecx+0x930]
    c.edx = 0u;  // 004F842A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F842E setnle dl
    c.eax = c.edx;  // 004F8431 mov eax, edx
    if (c.eax == 0) goto loc_004F857B;  // 004F8435 jz 0x004F857B
    W32(c.esp + 0x18u, 0x342781BDu);  // 004F843B mov dword ptr [esp+0x18], 0x342781BD
    goto loc_004F8450;  // 004F8443 jmp 0x004F8450
loc_004F8450:
    Push(c, 0x83AECCu);  // 004F8450 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8455 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F845E);  // 004F8459 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F845E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x930u);  // 004F8463 mov ecx, [eax+0x930]
    Push(c, c.ecx);  // 004F8469 push ecx
    c.edx = c.esp + 0x20u;  // 004F846A lea edx, [esp+0x20]
    Push(c, 0x8006D4u);  // 004F846E push 0x8006D4
    Push(c, c.edx);  // 004F8473 push edx
    W32(c.esp + 0x64u, 0x16u);  // 004F8474 mov dword ptr [esp+0x64], 0x16
    CallAt(c, 0x0011A7D0, 0x004F8481);  // 004F847C call 0x0011A7D0
    Push(c, 0x8006CCu);  // 004F8481 push 0x8006CC
    Push(c, c.eax);  // 004F8486 push eax
    c.eax = c.esp + 0x34u;  // 004F8487 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004F848B push eax
    W8(c.esp + 0x70u, uint8_t(0x17u));  // 004F848C mov byte ptr [esp+0x70], 0x17
    CallAt(c, 0x0011EEC0, 0x004F8496);  // 004F8491 call 0x0011EEC0
    c.edi = c.eax;  // 004F8496 mov edi, eax
    c.ecx = R32(c.esp + 0x28u);  // 004F8498 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 004F849C push ecx
    c.edx = c.esp + 0x60u;  // 004F849D lea edx, [esp+0x60]
    Push(c, c.edx);  // 004F84A1 push edx
    W8(c.esp + 0x78u, uint8_t(0x18u));  // 004F84A2 mov byte ptr [esp+0x78], 0x18
    CallAt(c, R32(0x922B20u), 0x004F84AD);  // 004F84A7 call [0x00922B20]
    c.ebp = R32(c.eax);  // 004F84AD mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 004F84AF mov ebx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F84B2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 004F84B5 lea ecx, [esp+0x48]
    Push(c, c.edi);  // 004F84B9 push edi
    Push(c, c.ecx);  // 004F84BA push ecx
    W32(c.esp + 0x68u, c.eax);  // 004F84BB mov [esp+0x68], eax
    CallAt(c, 0x0011D8B0, 0x004F84C4);  // 004F84BF call 0x0011D8B0
    c.edx = R32(0x921DBCu);  // 004F84C4 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F84CA mov ecx, [edx+0x9E4]
    c.edx = R32(c.esp + 0x68u);  // 004F84D0 mov edx, [esp+0x68]
    c.eax = R32(c.eax);  // 004F84D4 mov eax, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 004F84D6 mov [esp+0x5C], edx
    c.edx = c.esp + 0x54u;  // 004F84DA lea edx, [esp+0x54]
    Push(c, c.edx);  // 004F84DE push edx
    Push(c, c.eax);  // 004F84DF push eax
    c.eax = c.esp + 0x44u;  // 004F84E0 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004F84E4 push eax
    Push(c, c.ecx);  // 004F84E5 push ecx
    W32(c.esp + 0x64u, c.ebp);  // 004F84E6 mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebx);  // 004F84EA mov [esp+0x68], ebx
    CallAt(c, R32(0x9222B4u), 0x004F84F4);  // 004F84EE call [0x009222B4]
    c.esp = c.esp + 0x38u;  // 004F84F4 add esp, 0x38
    c.ecx = c.esp + 0x20u;  // 004F84F7 lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0x17u));  // 004F84FB mov byte ptr [esp+0x58], 0x17
    CallAt(c, 0x0011D640, 0x004F8505);  // 004F8500 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004F8505 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x16u));  // 004F8509 mov byte ptr [esp+0x58], 0x16
    CallAt(c, 0x0011D640, 0x004F8513);  // 004F850E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F8513 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8517 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8520);  // 004F851B call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8520 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8526 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F852C push eax
    CallAt(c, R32(0x9222D0u), 0x004F8533);  // 004F852D call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8533 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8538 add esp, 0x04
    if (c.eax != 0) {  // 004F853D jz 0x004F8544
        c.ecx = c.eax + 0x4u;  // 004F853F lea ecx, [eax+0x04]
        goto loc_004F8546;  // 004F8542 jmp 0x004F8546
    }
    c.ecx = 0u;  // 004F8544 xor ecx, ecx
loc_004F8546:
    c.edx = R32(c.esp + 0x18u);  // 004F8546 mov edx, [esp+0x18]
    Push(c, c.edx);  // 004F854A push edx
    Push(c, c.ecx);  // 004F854B push ecx
    c.ecx = R32(c.ecx);  // 004F854C mov ecx, [ecx]
    c.eax = c.esp;  // 004F854E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F8550 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 004F8554 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F855B);  // 004F8556 call 0x0011E570
    c.edx = R32(0x921DBCu);  // 004F855B mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 004F8561 mov eax, [edx+0x930]
    c.ecx = 0u;  // 004F8567 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004F8569 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004F856E setnle cl
    c.eax = c.ecx;  // 004F8571 mov eax, ecx
    if (c.eax != 0) goto loc_004F8450;  // 004F8575 jnz 0x004F8450
loc_004F857B:
    Push(c, 0x83AECCu);  // 004F857B push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8580 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8589);  // 004F8584 call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004F8589 mov edx, [esp+0x10]
    Push(c, c.edx);  // 004F858D push edx
    c.eax = c.esp + 0x48u;  // 004F858E lea eax, [esp+0x48]
    Push(c, c.eax);  // 004F8592 push eax
    W32(c.esp + 0x60u, 0x19u);  // 004F8593 mov dword ptr [esp+0x60], 0x19
    CallAt(c, R32(0x922B20u), 0x004F85A1);  // 004F859B call [0x00922B20]
    c.edx = R32(c.eax);  // 004F85A1 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F85A3 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F85A9 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F85AF mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F85B3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F85B6 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F85B9 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F85BD lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F85C1 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F85C2 mov [esp+0x40], eax
    Push(c, 0x822AE122u);  // 004F85C6 push 0x822AE122
    c.eax = c.esp + 0x24u;  // 004F85CB lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F85CF push eax
    Push(c, c.ecx);  // 004F85D0 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F85D7);  // 004F85D1 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F85D7 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F85DA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F85DE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F85E7);  // 004F85E2 call 0x0011D640
    Push(c, 0x83AE34u);  // 004F85E7 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F85EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F85F5);  // 004F85F0 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F85F5 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F85FB mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F8601 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F8605 push edx
    Push(c, c.eax);  // 004F8606 push eax
    W32(c.esp + 0x60u, 0x1Au);  // 004F8607 mov dword ptr [esp+0x60], 0x1A
    CallAt(c, R32(0x9222BCu), 0x004F8615);  // 004F860F call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8615 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8618 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F861C mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8625);  // 004F8620 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F8625 mov eax, [0x00921DBC]
    W32(c.eax + 0x9E4u, R32(c.eax + 0x9E4u) + 1u);  // 004F862A inc [eax+0x9E4]
    Push(c, 0x83AECCu);  // 004F8630 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8635 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F863E);  // 004F8639 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F863E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x8BCu);  // 004F8643 mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 004F8649 push ecx
    c.edx = c.esp + 0x48u;  // 004F864A lea edx, [esp+0x48]
    Push(c, c.edx);  // 004F864E push edx
    W32(c.esp + 0x60u, 0x1Bu);  // 004F864F mov dword ptr [esp+0x60], 0x1B
    CallAt(c, R32(0x922B20u), 0x004F865D);  // 004F8657 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F865D mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F865F mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8665 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F866B mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F866F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8672 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8675 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8679 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F867D push edx
    W32(c.esp + 0x40u, c.eax);  // 004F867E mov [esp+0x40], eax
    Push(c, 0x71DA05EEu);  // 004F8682 push 0x71DA05EE
    c.eax = c.esp + 0x24u;  // 004F8687 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F868B push eax
    Push(c, c.ecx);  // 004F868C push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8693);  // 004F868D call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8693 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8696 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F869A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F86A3);  // 004F869E call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F86A3 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x8BCu);  // 004F86A8 mov edi, [eax+0x8BC]
    c.ebx = c.eax + 0x9E4u;  // 004F86AE lea ebx, [eax+0x9E4]
    Push(c, 0x14u);  // 004F86B4 push 0x14
    CallAt(c, R32(0x922928u), 0x004F86BC);  // 004F86B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F86BC add esp, 0x04
    if (c.eax != 0) {  // 004F86C1 jz 0x004F86E1
        W32(c.eax, 0x7FFC08u);  // 004F86C3 mov dword ptr [eax], 0x7FFC08
        W32(c.eax + 0x4u, 0x4EB340u);  // 004F86C9 mov dword ptr [eax+0x04], 0x4EB340
        W32(c.eax + 0x8u, c.edi);  // 004F86D0 mov [eax+0x08], edi
        c.ecx = R32(c.ebx);  // 004F86D3 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 004F86D5 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2CB1EFF7u);  // 004F86D8 mov dword ptr [eax+0x10], 0x2CB1EFF7
        goto loc_004F86E3;  // 004F86DF jmp 0x004F86E3
    }
    c.eax = 0u;  // 004F86E1 xor eax, eax
loc_004F86E3:
    Push(c, 0x0u);  // 004F86E3 push 0x00
    Push(c, c.eax);  // 004F86E5 push eax
    Push(c, c.edi);  // 004F86E6 push edi
    Push(c, 0x0u);  // 004F86E7 push 0x00
    Push(c, 0x0u);  // 004F86E9 push 0x00
    Push(c, 0x0u);  // 004F86EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F86F3);  // 004F86ED call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 004F86F3 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F86F9 mov eax, [edx+0x9E4]
    Push(c, c.eax);  // 004F86FF push eax
    CallAt(c, R32(0x9222D0u), 0x004F8706);  // 004F8700 call [0x009222D0]
    c.ecx = R32(0x921DBCu);  // 004F8706 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 004F870C add esp, 0x1C
    if (c.ecx != 0) {  // 004F8711 jz 0x004F8718
        c.ecx = c.ecx + 0x4u;  // 004F8713 add ecx, 0x04
        goto loc_004F871A;  // 004F8716 jmp 0x004F871A
    }
    c.ecx = 0u;  // 004F8718 xor ecx, ecx
loc_004F871A:
    c.eax = 0x2CB1EFF7u;  // 004F871A mov eax, 0x2CB1EFF7
    Push(c, c.eax);  // 004F871F push eax
    Push(c, c.ecx);  // 004F8720 push ecx
    c.ecx = R32(c.ecx);  // 004F8721 mov ecx, [ecx]
    c.eax = c.esp;  // 004F8723 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8725 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F8729 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F8730);  // 004F872B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8730 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8733 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8738 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8741);  // 004F873C call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F8741 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E4u);  // 004F8747 mov eax, [edx+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F874D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8751 push ecx
    Push(c, c.eax);  // 004F8752 push eax
    W32(c.esp + 0x60u, 0x1Cu);  // 004F8753 mov dword ptr [esp+0x60], 0x1C
    CallAt(c, R32(0x9222BCu), 0x004F8761);  // 004F875B call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8761 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8764 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8768 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8771);  // 004F876C call 0x0011D640
    Push(c, 0x2u);  // 004F8771 push 0x02
    CallAt(c, R32(0x9222B8u), 0x004F8779);  // 004F8773 call [0x009222B8]
    Push(c, 0x3u);  // 004F8779 push 0x03
    CallAt(c, R32(0x9222B8u), 0x004F8781);  // 004F877B call [0x009222B8]
    c.edx = R32(0x921DBCu);  // 004F8781 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F8787 add esp, 0x08
    c.ebx = 0x1u;  // 004F878A mov ebx, 0x01
    Push(c, 0x8006A8u);  // 004F878F push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F8794 lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8798 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F87A3);  // 004F879E call 0x0011EB50
    Push(c, 0x0u);  // 004F87A3 push 0x00
    Push(c, 0x0u);  // 004F87A5 push 0x00
    Push(c, 0x0u);  // 004F87A7 push 0x00
    c.eax = c.esp + 0x20u;  // 004F87A9 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F87AD push 0xD786B4C
    Push(c, c.eax);  // 004F87B2 push eax
    W32(c.esp + 0x6Cu, 0x1Du);  // 004F87B3 mov dword ptr [esp+0x6C], 0x1D
    CallAt(c, R32(0x9221C4u), 0x004F87C1);  // 004F87BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F87C1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F87C4 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F87C8 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F87CA mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F87D3);  // 004F87CE call 0x0011D640
    Push(c, 0x83AECCu);  // 004F87D3 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F87D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F87E1);  // 004F87DC call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F87E1 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F87E5 push edi
    Push(c, c.ecx);  // 004F87E6 push ecx
    W32(c.esp + 0x60u, 0x1Eu);  // 004F87E7 mov dword ptr [esp+0x60], 0x1E
    CallAt(c, R32(0x922B20u), 0x004F87F5);  // 004F87EF call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F87F5 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F87FB mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8801 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8803 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8807 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F880A mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F880D mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8811 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8815 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8816 mov [esp+0x40], eax
    Push(c, 0xCBA38D53u);  // 004F881A push 0xCBA38D53
    c.eax = c.esp + 0x24u;  // 004F881F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8823 push eax
    Push(c, c.ecx);  // 004F8824 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F882B);  // 004F8825 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F882B add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F882E lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8832 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F883B);  // 004F8836 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F883B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8841 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8847 push eax
    CallAt(c, R32(0x9222D0u), 0x004F884E);  // 004F8848 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F884E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8853 add esp, 0x04
    if (c.eax != 0) {  // 004F8858 jz 0x004F885F
        c.ecx = c.eax + 0x4u;  // 004F885A lea ecx, [eax+0x04]
        goto loc_004F8861;  // 004F885D jmp 0x004F8861
    }
    c.ecx = 0u;  // 004F885F xor ecx, ecx
loc_004F8861:
    c.edx = R32(c.ecx);  // 004F8861 mov edx, [ecx]
    c.eax = 0xBBC5A2Bu;  // 004F8863 mov eax, 0xBBC5A2B
    Push(c, c.eax);  // 004F8868 push eax
    Push(c, c.ecx);  // 004F8869 push ecx
    c.eax = c.esp;  // 004F886A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F886C mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8870 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8877);  // 004F8872 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8877 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F887A push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F887F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8888);  // 004F8883 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8888 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F888D mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8893 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8897 push ecx
    Push(c, c.eax);  // 004F8898 push eax
    W32(c.esp + 0x60u, 0x1Fu);  // 004F8899 mov dword ptr [esp+0x60], 0x1F
    CallAt(c, R32(0x9222BCu), 0x004F88A7);  // 004F88A1 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F88A7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F88AA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F88AE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F88B7);  // 004F88B2 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F88B7 mov eax, [0x00921DBC]
    c.ebp = R32(c.eax + 0x9E4u);  // 004F88BC mov ebp, [eax+0x9E4]
    c.ebp = c.ebp + 1u;  // 004F88C2 inc ebp
    Push(c, 0x8006A8u);  // 004F88C3 push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F88C8 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebp);  // 004F88CC mov [eax+0x9E4], ebp
    CallAt(c, 0x0011EB50, 0x004F88D7);  // 004F88D2 call 0x0011EB50
    Push(c, 0x0u);  // 004F88D7 push 0x00
    Push(c, 0x0u);  // 004F88D9 push 0x00
    Push(c, 0x0u);  // 004F88DB push 0x00
    c.edx = c.esp + 0x20u;  // 004F88DD lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F88E1 push 0xD786B4C
    Push(c, c.edx);  // 004F88E6 push edx
    W32(c.esp + 0x6Cu, 0x20u);  // 004F88E7 mov dword ptr [esp+0x6C], 0x20
    CallAt(c, R32(0x9221C4u), 0x004F88F5);  // 004F88EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F88F5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F88F8 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F88FC mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F88FE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8907);  // 004F8902 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8907 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F890C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8915);  // 004F8910 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F8915 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F8919 push edi
    Push(c, c.eax);  // 004F891A push eax
    W32(c.esp + 0x60u, 0x21u);  // 004F891B mov dword ptr [esp+0x60], 0x21
    CallAt(c, R32(0x922B20u), 0x004F8929);  // 004F8923 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8929 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F892B mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8931 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8937 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F893B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F893E mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8941 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8945 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8949 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F894A mov [esp+0x40], eax
    Push(c, 0x1AD93FCEu);  // 004F894E push 0x1AD93FCE
    c.eax = c.esp + 0x24u;  // 004F8953 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8957 push eax
    Push(c, c.ecx);  // 004F8958 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F895F);  // 004F8959 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F895F add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8962 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8966 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F896F);  // 004F896A call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F896F mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8975 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F897B push eax
    CallAt(c, R32(0x9222D0u), 0x004F8982);  // 004F897C call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8982 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8987 add esp, 0x04
    if (c.eax != 0) {  // 004F898C jz 0x004F8993
        c.ecx = c.eax + 0x4u;  // 004F898E lea ecx, [eax+0x04]
        goto loc_004F8995;  // 004F8991 jmp 0x004F8995
    }
    c.ecx = 0u;  // 004F8993 xor ecx, ecx
loc_004F8995:
    c.edx = R32(c.ecx);  // 004F8995 mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8997 mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F899C push eax
    Push(c, c.ecx);  // 004F899D push ecx
    c.eax = c.esp;  // 004F899E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F89A0 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F89A4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F89AB);  // 004F89A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F89AB add esp, 0x08
    Push(c, 0x8006A8u);  // 004F89AE push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F89B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F89BC);  // 004F89B7 call 0x0011EB50
    Push(c, 0x0u);  // 004F89BC push 0x00
    Push(c, 0x0u);  // 004F89BE push 0x00
    Push(c, 0x0u);  // 004F89C0 push 0x00
    c.eax = c.esp + 0x20u;  // 004F89C2 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F89C6 push 0xD786B4C
    Push(c, c.eax);  // 004F89CB push eax
    W32(c.esp + 0x6Cu, 0x22u);  // 004F89CC mov dword ptr [esp+0x6C], 0x22
    CallAt(c, R32(0x9221C4u), 0x004F89DA);  // 004F89D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F89DA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F89DD lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F89E1 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F89E3 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F89EC);  // 004F89E7 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F89EC push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F89F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F89FA);  // 004F89F5 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F89FA lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F89FE push edi
    Push(c, c.ecx);  // 004F89FF push ecx
    W32(c.esp + 0x60u, 0x23u);  // 004F8A00 mov dword ptr [esp+0x60], 0x23
    CallAt(c, R32(0x922B20u), 0x004F8A0E);  // 004F8A08 call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8A0E mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8A14 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8A1A mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8A1C mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8A20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8A23 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8A26 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8A2A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8A2E push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8A2F mov [esp+0x40], eax
    Push(c, 0x18D93FCEu);  // 004F8A33 push 0x18D93FCE
    c.eax = c.esp + 0x24u;  // 004F8A38 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8A3C push eax
    Push(c, c.ecx);  // 004F8A3D push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8A44);  // 004F8A3E call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8A44 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8A47 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8A4B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8A54);  // 004F8A4F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8A54 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8A5A mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8A60 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8A67);  // 004F8A61 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8A67 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8A6C add esp, 0x04
    if (c.eax != 0) {  // 004F8A71 jz 0x004F8A78
        c.ecx = c.eax + 0x4u;  // 004F8A73 lea ecx, [eax+0x04]
        goto loc_004F8A7A;  // 004F8A76 jmp 0x004F8A7A
    }
    c.ecx = 0u;  // 004F8A78 xor ecx, ecx
loc_004F8A7A:
    c.edx = R32(c.ecx);  // 004F8A7A mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8A7C mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F8A81 push eax
    Push(c, c.ecx);  // 004F8A82 push ecx
    c.eax = c.esp;  // 004F8A83 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8A85 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8A89 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8A90);  // 004F8A8B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8A90 add esp, 0x08
    Push(c, 0x8006A8u);  // 004F8A93 push 0x8006A8
    c.ecx = c.esp + 0x18u;  // 004F8A98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8AA1);  // 004F8A9C call 0x0011EB50
    Push(c, 0x0u);  // 004F8AA1 push 0x00
    Push(c, 0x0u);  // 004F8AA3 push 0x00
    Push(c, 0x0u);  // 004F8AA5 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8AA7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8AAB push 0xD786B4C
    Push(c, c.eax);  // 004F8AB0 push eax
    W32(c.esp + 0x6Cu, 0x24u);  // 004F8AB1 mov dword ptr [esp+0x6C], 0x24
    CallAt(c, R32(0x9221C4u), 0x004F8ABF);  // 004F8AB9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8ABF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8AC2 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8AC6 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8AC8 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8AD1);  // 004F8ACC call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8AD1 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8AD6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8ADF);  // 004F8ADA call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8ADF lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8AE3 push edi
    Push(c, c.ecx);  // 004F8AE4 push ecx
    W32(c.esp + 0x60u, 0x25u);  // 004F8AE5 mov dword ptr [esp+0x60], 0x25
    CallAt(c, R32(0x922B20u), 0x004F8AF3);  // 004F8AED call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8AF3 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8AF9 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8AFF mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8B01 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8B05 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8B08 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8B0B mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8B0F lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8B13 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8B14 mov [esp+0x40], eax
    Push(c, 0x1ED93FCEu);  // 004F8B18 push 0x1ED93FCE
    c.eax = c.esp + 0x24u;  // 004F8B1D lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8B21 push eax
    Push(c, c.ecx);  // 004F8B22 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8B29);  // 004F8B23 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8B29 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8B2C lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8B30 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8B39);  // 004F8B34 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8B39 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8B3F mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8B45 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8B4C);  // 004F8B46 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8B4C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8B51 add esp, 0x04
    if (c.eax != 0) {  // 004F8B56 jz 0x004F8B5D
        c.ecx = c.eax + 0x4u;  // 004F8B58 lea ecx, [eax+0x04]
        goto loc_004F8B5F;  // 004F8B5B jmp 0x004F8B5F
    }
    c.ecx = 0u;  // 004F8B5D xor ecx, ecx
loc_004F8B5F:
    c.edx = R32(c.ecx);  // 004F8B5F mov edx, [ecx]
    c.eax = 0x160DDA44u;  // 004F8B61 mov eax, 0x160DDA44
    Push(c, c.eax);  // 004F8B66 push eax
    Push(c, c.ecx);  // 004F8B67 push ecx
    c.eax = c.esp;  // 004F8B68 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8B6A mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8B6E mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8B75);  // 004F8B70 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8B75 add esp, 0x08
    Push(c, 0x83AECCu);  // 004F8B78 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8B7D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8B86);  // 004F8B81 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F8B86 lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F8B8A push edi
    Push(c, c.eax);  // 004F8B8B push eax
    W32(c.esp + 0x60u, 0x26u);  // 004F8B8C mov dword ptr [esp+0x60], 0x26
    CallAt(c, R32(0x922B20u), 0x004F8B9A);  // 004F8B94 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8B9A mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F8B9C mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8BA2 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8BA8 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8BAC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8BAF mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8BB2 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8BB6 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8BBA push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8BBB mov [esp+0x40], eax
    Push(c, 0x1CD93FCEu);  // 004F8BBF push 0x1CD93FCE
    c.eax = c.esp + 0x24u;  // 004F8BC4 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8BC8 push eax
    Push(c, c.ecx);  // 004F8BC9 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8BD0);  // 004F8BCA call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8BD0 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8BD3 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8BD7 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8BE0);  // 004F8BDB call 0x0011D640
    Push(c, 0x83AE34u);  // 004F8BE0 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8BE5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8BEE);  // 004F8BE9 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F8BEE mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8BF4 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F8BFA lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F8BFE push edx
    Push(c, c.eax);  // 004F8BFF push eax
    W32(c.esp + 0x60u, 0x27u);  // 004F8C00 mov dword ptr [esp+0x60], 0x27
    CallAt(c, R32(0x9222BCu), 0x004F8C0E);  // 004F8C08 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8C0E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8C11 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8C15 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8C1E);  // 004F8C19 call 0x0011D640
    Push(c, 0x2u);  // 004F8C1E push 0x02
    CallAt(c, R32(0x9222B8u), 0x004F8C26);  // 004F8C20 call [0x009222B8]
    c.eax = R32(0x921DBCu);  // 004F8C26 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8C2B add esp, 0x04
    Push(c, 0x800688u);  // 004F8C2E push 0x800688
    c.ecx = c.esp + 0x18u;  // 004F8C33 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F8C37 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8C42);  // 004F8C3D call 0x0011EB50
    Push(c, 0x0u);  // 004F8C42 push 0x00
    Push(c, 0x0u);  // 004F8C44 push 0x00
    Push(c, 0x0u);  // 004F8C46 push 0x00
    c.ecx = c.esp + 0x20u;  // 004F8C48 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8C4C push 0xD786B4C
    Push(c, c.ecx);  // 004F8C51 push ecx
    W32(c.esp + 0x6Cu, 0x28u);  // 004F8C52 mov dword ptr [esp+0x6C], 0x28
    CallAt(c, R32(0x9221C4u), 0x004F8C60);  // 004F8C5A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8C60 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8C63 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8C67 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8C69 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8C72);  // 004F8C6D call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8C72 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8C77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8C80);  // 004F8C7B call 0x0011EB50
    W32(c.esp + 0x58u, 0x29u);  // 004F8C80 mov dword ptr [esp+0x58], 0x29
    Push(c, c.edi);  // 004F8C88 push edi
    c.edx = c.esp + 0x48u;  // 004F8C89 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004F8C8D push edx
    CallAt(c, R32(0x922B20u), 0x004F8C94);  // 004F8C8E call [0x00922B20]
    c.edx = R32(c.eax);  // 004F8C94 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F8C96 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F8C9C mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x34u, c.edx);  // 004F8CA2 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8CA6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8CA9 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8CAC mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8CB0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8CB4 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8CB5 mov [esp+0x40], eax
    Push(c, 0x65E380D9u);  // 004F8CB9 push 0x65E380D9
    c.eax = c.esp + 0x24u;  // 004F8CBE lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8CC2 push eax
    Push(c, c.ecx);  // 004F8CC3 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8CCA);  // 004F8CC4 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8CCA add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8CCD lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8CD1 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8CDA);  // 004F8CD5 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8CDA mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8CE0 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8CE6 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8CED);  // 004F8CE7 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8CED mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8CF2 add esp, 0x04
    if (c.eax != 0) {  // 004F8CF7 jz 0x004F8CFE
        c.ecx = c.eax + 0x4u;  // 004F8CF9 lea ecx, [eax+0x04]
        goto loc_004F8D00;  // 004F8CFC jmp 0x004F8D00
    }
    c.ecx = 0u;  // 004F8CFE xor ecx, ecx
loc_004F8D00:
    c.edx = R32(c.ecx);  // 004F8D00 mov edx, [ecx]
    c.eax = 0xE5ED8267u;  // 004F8D02 mov eax, 0xE5ED8267
    Push(c, c.eax);  // 004F8D07 push eax
    Push(c, c.ecx);  // 004F8D08 push ecx
    c.eax = c.esp;  // 004F8D09 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8D0B mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8D0F mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8D16);  // 004F8D11 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8D16 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8D19 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8D1E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8D27);  // 004F8D22 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8D27 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F8D2C mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8D32 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8D36 push ecx
    Push(c, c.eax);  // 004F8D37 push eax
    W32(c.esp + 0x60u, 0x2Au);  // 004F8D38 mov dword ptr [esp+0x60], 0x2A
    CallAt(c, R32(0x9222BCu), 0x004F8D46);  // 004F8D40 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8D46 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8D49 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8D4D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8D56);  // 004F8D51 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F8D56 mov edx, [0x00921DBC]
    Push(c, 0x800670u);  // 004F8D5C push 0x800670
    c.ecx = c.esp + 0x18u;  // 004F8D61 lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8D65 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8D70);  // 004F8D6B call 0x0011EB50
    Push(c, 0x0u);  // 004F8D70 push 0x00
    Push(c, 0x0u);  // 004F8D72 push 0x00
    Push(c, 0x0u);  // 004F8D74 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8D76 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8D7A push 0xD786B4C
    Push(c, c.eax);  // 004F8D7F push eax
    W32(c.esp + 0x6Cu, 0x2Bu);  // 004F8D80 mov dword ptr [esp+0x6C], 0x2B
    CallAt(c, R32(0x9221C4u), 0x004F8D8E);  // 004F8D88 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8D8E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8D91 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8D95 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8D97 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8DA0);  // 004F8D9B call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8DA0 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8DA5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8DAE);  // 004F8DA9 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8DAE lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8DB2 push edi
    Push(c, c.ecx);  // 004F8DB3 push ecx
    W32(c.esp + 0x60u, 0x2Cu);  // 004F8DB4 mov dword ptr [esp+0x60], 0x2C
    CallAt(c, R32(0x922B20u), 0x004F8DC2);  // 004F8DBC call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8DC2 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8DC8 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8DCE mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8DD0 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8DD4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8DD7 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8DDA mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8DDE lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8DE2 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8DE3 mov [esp+0x40], eax
    Push(c, 0xC76EDC4Eu);  // 004F8DE7 push 0xC76EDC4E
    c.eax = c.esp + 0x24u;  // 004F8DEC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8DF0 push eax
    Push(c, c.ecx);  // 004F8DF1 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8DF8);  // 004F8DF2 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8DF8 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8DFB lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8DFF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8E08);  // 004F8E03 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8E08 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8E0E mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8E14 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8E1B);  // 004F8E15 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8E1B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8E20 add esp, 0x04
    if (c.eax != 0) {  // 004F8E25 jz 0x004F8E2C
        c.ecx = c.eax + 0x4u;  // 004F8E27 lea ecx, [eax+0x04]
        goto loc_004F8E2E;  // 004F8E2A jmp 0x004F8E2E
    }
    c.ecx = 0u;  // 004F8E2C xor ecx, ecx
loc_004F8E2E:
    c.edx = R32(c.ecx);  // 004F8E2E mov edx, [ecx]
    c.eax = 0x22CB3DF5u;  // 004F8E30 mov eax, 0x22CB3DF5
    Push(c, c.eax);  // 004F8E35 push eax
    Push(c, c.ecx);  // 004F8E36 push ecx
    c.eax = c.esp;  // 004F8E37 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8E39 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8E3D mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8E44);  // 004F8E3F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F8E44 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F8E47 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F8E4C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8E55);  // 004F8E50 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F8E55 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F8E5A mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x14u;  // 004F8E60 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F8E64 push ecx
    Push(c, c.eax);  // 004F8E65 push eax
    W32(c.esp + 0x60u, 0x2Du);  // 004F8E66 mov dword ptr [esp+0x60], 0x2D
    CallAt(c, R32(0x9222BCu), 0x004F8E74);  // 004F8E6E call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F8E74 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F8E77 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8E7B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8E84);  // 004F8E7F call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F8E84 mov edx, [0x00921DBC]
    Push(c, 0x800658u);  // 004F8E8A push 0x800658
    c.ecx = c.esp + 0x18u;  // 004F8E8F lea ecx, [esp+0x18]
    W32(c.edx + 0x9E4u, c.ebx);  // 004F8E93 mov [edx+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F8E9E);  // 004F8E99 call 0x0011EB50
    Push(c, 0x0u);  // 004F8E9E push 0x00
    Push(c, 0x0u);  // 004F8EA0 push 0x00
    Push(c, 0x0u);  // 004F8EA2 push 0x00
    c.eax = c.esp + 0x20u;  // 004F8EA4 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F8EA8 push 0xD786B4C
    Push(c, c.eax);  // 004F8EAD push eax
    W32(c.esp + 0x6Cu, 0x2Eu);  // 004F8EAE mov dword ptr [esp+0x6C], 0x2E
    CallAt(c, R32(0x9221C4u), 0x004F8EBC);  // 004F8EB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F8EBC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F8EBF lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F8EC3 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F8EC5 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8ECE);  // 004F8EC9 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F8ECE push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F8ED3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F8EDC);  // 004F8ED7 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F8EDC lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F8EE0 push edi
    Push(c, c.ecx);  // 004F8EE1 push ecx
    W32(c.esp + 0x60u, 0x2Fu);  // 004F8EE2 mov dword ptr [esp+0x60], 0x2F
    CallAt(c, R32(0x922B20u), 0x004F8EF0);  // 004F8EEA call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F8EF0 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F8EF6 mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F8EFC mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004F8EFE mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x4u);  // 004F8F02 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F8F05 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 004F8F08 mov [esp+0x38], edx
    c.edx = c.esp + 0x34u;  // 004F8F0C lea edx, [esp+0x34]
    Push(c, c.edx);  // 004F8F10 push edx
    W32(c.esp + 0x40u, c.eax);  // 004F8F11 mov [esp+0x40], eax
    Push(c, 0xF2A22FB7u);  // 004F8F15 push 0xF2A22FB7
    c.eax = c.esp + 0x24u;  // 004F8F1A lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F8F1E push eax
    Push(c, c.ecx);  // 004F8F1F push ecx
    CallAt(c, R32(0x9222B4u), 0x004F8F26);  // 004F8F20 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F8F26 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F8F29 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F8F2D mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F8F36);  // 004F8F31 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F8F36 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F8F3C mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F8F42 push eax
    CallAt(c, R32(0x9222D0u), 0x004F8F49);  // 004F8F43 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F8F49 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F8F4E add esp, 0x04
    if (c.eax != 0) {  // 004F8F53 jz 0x004F8F5A
        c.eax = c.eax + 0x4u;  // 004F8F55 add eax, 0x04
        goto loc_004F8F5C;  // 004F8F58 jmp 0x004F8F5C
    }
    c.eax = 0u;  // 004F8F5A xor eax, eax
loc_004F8F5C:
    c.ebx = R32(c.eax);  // 004F8F5C mov ebx, [eax]
    Push(c, 0x10u);  // 004F8F5E push 0x10
    CallAt(c, R32(0x922928u), 0x004F8F66);  // 004F8F60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F8F66 add esp, 0x04
    if (c.eax != 0) {  // 004F8F6B jz 0x004F8F82
        W32(c.eax, 0x7F4A28u);  // 004F8F6D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 004F8F73 mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.ebx);  // 004F8F7A mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 004F8F7D mov [eax+0x0C], edi
        goto loc_004F8F84;  // 004F8F80 jmp 0x004F8F84
    }
    c.eax = 0u;  // 004F8F82 xor eax, eax
loc_004F8F84:
    Push(c, 0x0u);  // 004F8F84 push 0x00
    Push(c, c.eax);  // 004F8F86 push eax
    Push(c, c.ebx);  // 004F8F87 push ebx
    Push(c, 0x0u);  // 004F8F88 push 0x00
    Push(c, 0x0u);  // 004F8F8A push 0x00
    Push(c, 0x0u);  // 004F8F8C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F8F94);  // 004F8F8E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 004F8F94 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004F8F99 add esp, 0x18
    if (c.eax != 0) {  // 004F8F9E jz 0x004F8FA5
        c.ecx = c.eax + 0x4u;  // 004F8FA0 lea ecx, [eax+0x04]
        goto loc_004F8FA7;  // 004F8FA3 jmp 0x004F8FA7
    }
    c.ecx = 0u;  // 004F8FA5 xor ecx, ecx
loc_004F8FA7:
    c.edx = R32(c.ecx);  // 004F8FA7 mov edx, [ecx]
    c.eax = 0x605D2365u;  // 004F8FA9 mov eax, 0x605D2365
    Push(c, c.eax);  // 004F8FAE push eax
    Push(c, c.ecx);  // 004F8FAF push ecx
    c.eax = c.esp;  // 004F8FB0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F8FB2 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F8FB6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F8FBD);  // 004F8FB8 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F8FBD mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F8FC2 add esp, 0x08
    if (c.eax != 0) {  // 004F8FC7 jz 0x004F8FCE
        c.eax = c.eax + 0x4u;  // 004F8FC9 add eax, 0x04
        goto loc_004F8FD0;  // 004F8FCC jmp 0x004F8FD0
    }
    c.eax = 0u;  // 004F8FCE xor eax, eax
loc_004F8FD0:
    c.eax = R32(c.eax);  // 004F8FD0 mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F8FD2 push 0xD08EA204
    Push(c, c.eax);  // 004F8FD7 push eax
    CallAt(c, R32(0x9221A4u), 0x004F8FDE);  // 004F8FD8 call [0x009221A4]
    Push(c, 0x0u);  // 004F8FDE push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FE5);  // 004F8FE0 call 0x0011E4F0
    Push(c, 0x0u);  // 004F8FE5 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FEC);  // 004F8FE7 call 0x0011E4F0
    Push(c, 0x0u);  // 004F8FEC push 0x00
    CallAt(c, 0x0011E4F0, 0x004F8FF3);  // 004F8FEE call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004F8FF3 add esp, 0x14
    Push(c, 0x800638u);  // 004F8FF6 push 0x800638
    c.ecx = c.esp + 0x18u;  // 004F8FFB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9004);  // 004F8FFF call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F9004 mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0x58u, 0x30u);  // 004F900B mov dword ptr [esp+0x58], 0x30
    if (ua != 0) {  // 004F9013 jz 0x004F901A
        c.ebx = c.eax + 0x4u;  // 004F9015 lea ebx, [eax+0x04]
        goto loc_004F901C;  // 004F9018 jmp 0x004F901C
    }
    c.ebx = 0u;  // 004F901A xor ebx, ebx
loc_004F901C:
    Push(c, 0x0u);  // 004F901C push 0x00
    Push(c, 0x0u);  // 004F901E push 0x00
    Push(c, 0x0u);  // 004F9020 push 0x00
    c.eax = c.esp + 0x20u;  // 004F9022 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9026 push 0xD786B4C
    Push(c, c.eax);  // 004F902B push eax
    CallAt(c, R32(0x9221C4u), 0x004F9032);  // 004F902C call [0x009221C4]
    c.ebx = R32(c.ebx);  // 004F9032 mov ebx, [ebx]
    Push(c, 0x10u);  // 004F9034 push 0x10
    c.ebp = c.eax;  // 004F9036 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x004F903E);  // 004F9038 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004F903E add esp, 0x18
    if (c.eax != 0) {  // 004F9043 jz 0x004F905A
        W32(c.eax, 0x7F4A28u);  // 004F9045 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 004F904B mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.ebx);  // 004F9052 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 004F9055 mov [eax+0x0C], ebp
        goto loc_004F905C;  // 004F9058 jmp 0x004F905C
    }
    c.eax = 0u;  // 004F905A xor eax, eax
loc_004F905C:
    Push(c, 0x0u);  // 004F905C push 0x00
    Push(c, c.eax);  // 004F905E push eax
    Push(c, c.ebx);  // 004F905F push ebx
    Push(c, 0x0u);  // 004F9060 push 0x00
    Push(c, 0x0u);  // 004F9062 push 0x00
    Push(c, 0x0u);  // 004F9064 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F906C);  // 004F9066 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F906C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F906F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9073 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F907C);  // 004F9077 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F907C mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 004F9083 jz 0x004F908A
        c.ecx = c.eax + 0x4u;  // 004F9085 lea ecx, [eax+0x04]
        goto loc_004F908C;  // 004F9088 jmp 0x004F908C
    }
    c.ecx = 0u;  // 004F908A xor ecx, ecx
loc_004F908C:
    c.eax = 0x2E381F14u;  // 004F908C mov eax, 0x2E381F14
    Push(c, c.eax);  // 004F9091 push eax
    Push(c, c.ecx);  // 004F9092 push ecx
    c.ecx = R32(c.ecx);  // 004F9093 mov ecx, [ecx]
    c.eax = c.esp;  // 004F9095 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F9097 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004F909B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F90A2);  // 004F909D call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F90A2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F90A7 add esp, 0x08
    if (c.eax != 0) {  // 004F90AC jz 0x004F90B3
        c.eax = c.eax + 0x4u;  // 004F90AE add eax, 0x04
        goto loc_004F90B5;  // 004F90B1 jmp 0x004F90B5
    }
    c.eax = 0u;  // 004F90B3 xor eax, eax
loc_004F90B5:
    c.eax = R32(c.eax);  // 004F90B5 mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F90B7 push 0xD08EA204
    Push(c, c.eax);  // 004F90BC push eax
    CallAt(c, R32(0x9221A4u), 0x004F90C3);  // 004F90BD call [0x009221A4]
    Push(c, 0x0u);  // 004F90C3 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90CA);  // 004F90C5 call 0x0011E4F0
    Push(c, 0x0u);  // 004F90CA push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90D1);  // 004F90CC call 0x0011E4F0
    Push(c, 0x0u);  // 004F90D1 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F90D8);  // 004F90D3 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 004F90D8 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9D0u);  // 004F90DE mov ecx, [edx+0x9D0]
    c.eax = 0u;  // 004F90E4 xor eax, eax
    c.esp = c.esp + 0x14u;  // 004F90E6 add esp, 0x14
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004F90EB setnle al
    if (c.eax == 0) goto loc_004F9267;  // 004F90F0 jz 0x004F9267
loc_004F90F6:
    c.eax = 0x3u;  // 004F90F6 mov eax, 0x03
    c.eax = c.eax - c.ecx;  // 004F90FB sub eax, ecx
    Push(c, c.eax);  // 004F90FD push eax
    c.eax = c.esp + 0x24u;  // 004F90FE lea eax, [esp+0x24]
    Push(c, 0x800630u);  // 004F9102 push 0x800630
    Push(c, c.eax);  // 004F9107 push eax
    CallAt(c, 0x0011A7D0, 0x004F910D);  // 004F9108 call 0x0011A7D0
    Push(c, 0x0u);  // 004F910D push 0x00
    Push(c, 0x0u);  // 004F910F push 0x00
    Push(c, 0x0u);  // 004F9111 push 0x00
    Push(c, 0xD786B4Cu);  // 004F9113 push 0xD786B4C
    Push(c, c.eax);  // 004F9118 push eax
    W32(c.esp + 0x78u, 0x31u);  // 004F9119 mov dword ptr [esp+0x78], 0x31
    CallAt(c, R32(0x9221C4u), 0x004F9127);  // 004F9121 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004F9127 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 004F912A lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004F912E mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F9130 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9139);  // 004F9134 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F9139 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F913E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9147);  // 004F9142 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F9147 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9D0u);  // 004F914D mov edx, [ecx+0x9D0]
    Push(c, c.edx);  // 004F9153 push edx
    c.eax = c.esp + 0x14u;  // 004F9154 lea eax, [esp+0x14]
    Push(c, 0x800608u);  // 004F9158 push 0x800608
    Push(c, c.eax);  // 004F915D push eax
    W32(c.esp + 0x64u, 0x32u);  // 004F915E mov dword ptr [esp+0x64], 0x32
    CallAt(c, 0x0011A7D0, 0x004F916B);  // 004F9166 call 0x0011A7D0
    Push(c, 0x8006CCu);  // 004F916B push 0x8006CC
    Push(c, c.eax);  // 004F9170 push eax
    c.ecx = c.esp + 0x30u;  // 004F9171 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004F9175 push ecx
    W8(c.esp + 0x70u, uint8_t(0x33u));  // 004F9176 mov byte ptr [esp+0x70], 0x33
    CallAt(c, 0x0011EEC0, 0x004F9180);  // 004F917B call 0x0011EEC0
    c.ebp = c.eax;  // 004F9180 mov ebp, eax
    c.edx = c.esp + 0x5Cu;  // 004F9182 lea edx, [esp+0x5C]
    Push(c, c.edi);  // 004F9186 push edi
    Push(c, c.edx);  // 004F9187 push edx
    W8(c.esp + 0x78u, uint8_t(0x34u));  // 004F9188 mov byte ptr [esp+0x78], 0x34
    CallAt(c, R32(0x922B20u), 0x004F9193);  // 004F918D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 004F9193 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 004F9196 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 004F9199 mov ebx, [eax]
    c.eax = c.esp + 0x48u;  // 004F919B lea eax, [esp+0x48]
    Push(c, c.ebp);  // 004F919F push ebp
    Push(c, c.eax);  // 004F91A0 push eax
    W32(c.esp + 0x58u, c.ecx);  // 004F91A1 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 004F91A5 mov [esp+0x5C], edx
    CallAt(c, 0x0011D8B0, 0x004F91AE);  // 004F91A9 call 0x0011D8B0
    c.edx = R32(c.esp + 0x58u);  // 004F91AE mov edx, [esp+0x58]
    c.eax = R32(c.eax);  // 004F91B2 mov eax, [eax]
    c.ecx = R32(0x921DBCu);  // 004F91B4 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F91BA mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x64u, c.edx);  // 004F91C0 mov [esp+0x64], edx
    c.edx = R32(c.esp + 0x5Cu);  // 004F91C4 mov edx, [esp+0x5C]
    W32(c.esp + 0x68u, c.edx);  // 004F91C8 mov [esp+0x68], edx
    c.edx = c.esp + 0x60u;  // 004F91CC lea edx, [esp+0x60]
    Push(c, c.edx);  // 004F91D0 push edx
    Push(c, c.eax);  // 004F91D1 push eax
    c.eax = c.esp + 0x44u;  // 004F91D2 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004F91D6 push eax
    Push(c, c.ecx);  // 004F91D7 push ecx
    W32(c.esp + 0x70u, c.ebx);  // 004F91D8 mov [esp+0x70], ebx
    CallAt(c, R32(0x9222B4u), 0x004F91E2);  // 004F91DC call [0x009222B4]
    c.esp = c.esp + 0x38u;  // 004F91E2 add esp, 0x38
    c.ecx = c.esp + 0x1Cu;  // 004F91E5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x33u));  // 004F91E9 mov byte ptr [esp+0x58], 0x33
    CallAt(c, 0x0011D640, 0x004F91F3);  // 004F91EE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004F91F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x32u));  // 004F91F7 mov byte ptr [esp+0x58], 0x32
    CallAt(c, 0x0011D640, 0x004F9201);  // 004F91FC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F9201 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9205 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F920E);  // 004F9209 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F920E mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9214 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F921A push eax
    CallAt(c, R32(0x9222D0u), 0x004F9221);  // 004F921B call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F9221 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F9226 add esp, 0x04
    if (c.eax != 0) {  // 004F922B jz 0x004F9232
        c.ecx = c.eax + 0x4u;  // 004F922D lea ecx, [eax+0x04]
        goto loc_004F9234;  // 004F9230 jmp 0x004F9234
    }
    c.ecx = 0u;  // 004F9232 xor ecx, ecx
loc_004F9234:
    c.edx = R32(c.ecx);  // 004F9234 mov edx, [ecx]
    c.eax = 0x629D3737u;  // 004F9236 mov eax, 0x629D3737
    Push(c, c.eax);  // 004F923B push eax
    Push(c, c.ecx);  // 004F923C push ecx
    c.eax = c.esp;  // 004F923D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004F923F mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004F9243 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F924A);  // 004F9245 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 004F924A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9D0u);  // 004F924F mov ecx, [eax+0x9D0]
    c.eax = 0u;  // 004F9255 xor eax, eax
    c.esp = c.esp + 0x8u;  // 004F9257 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 004F925C setnle al
    if (c.eax != 0) goto loc_004F90F6;  // 004F9261 jnz 0x004F90F6
loc_004F9267:
    Push(c, 0x83AECCu);  // 004F9267 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F926C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F9275);  // 004F9270 call 0x0011EB50
    c.ecx = c.esp + 0x44u;  // 004F9275 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 004F9279 push edi
    Push(c, c.ecx);  // 004F927A push ecx
    W32(c.esp + 0x60u, 0x35u);  // 004F927B mov dword ptr [esp+0x60], 0x35
    CallAt(c, R32(0x922B20u), 0x004F9289);  // 004F9283 call [0x00922B20]
    c.edx = R32(0x921DBCu);  // 004F9289 mov edx, [0x00921DBC]
    c.ecx = R32(c.edx + 0x9E4u);  // 004F928F mov ecx, [edx+0x9E4]
    c.edx = R32(c.eax);  // 004F9295 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 004F9297 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F929B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F929E mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F92A1 mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F92A5 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F92A9 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F92AA mov [esp+0x4C], eax
    Push(c, 0xF4A22FB7u);  // 004F92AE push 0xF4A22FB7
    c.eax = c.esp + 0x24u;  // 004F92B3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F92B7 push eax
    Push(c, c.ecx);  // 004F92B8 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F92BF);  // 004F92B9 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F92BF add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F92C2 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F92C6 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F92CF);  // 004F92CA call 0x0011D640
    Push(c, 0x83AE34u);  // 004F92CF push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F92D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F92DD);  // 004F92D8 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F92DD mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F92E3 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F92E9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F92ED push edx
    Push(c, c.eax);  // 004F92EE push eax
    W32(c.esp + 0x60u, 0x36u);  // 004F92EF mov dword ptr [esp+0x60], 0x36
    CallAt(c, R32(0x9222BCu), 0x004F92FD);  // 004F92F7 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F92FD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F9300 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9304 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F930D);  // 004F9308 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F930D mov eax, [0x00921DBC]
    c.ebx = 0x1u;  // 004F9312 mov ebx, 0x01
    Push(c, 0x8005F4u);  // 004F9317 push 0x8005F4
    c.ecx = c.esp + 0x18u;  // 004F931C lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F9320 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F932B);  // 004F9326 call 0x0011EB50
    Push(c, 0x0u);  // 004F932B push 0x00
    Push(c, 0x0u);  // 004F932D push 0x00
    Push(c, 0x0u);  // 004F932F push 0x00
    c.ecx = c.esp + 0x20u;  // 004F9331 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9335 push 0xD786B4C
    Push(c, c.ecx);  // 004F933A push ecx
    W32(c.esp + 0x6Cu, 0x37u);  // 004F933B mov dword ptr [esp+0x6C], 0x37
    CallAt(c, R32(0x9221C4u), 0x004F9349);  // 004F9343 call [0x009221C4]
    Push(c, c.eax);  // 004F9349 push eax
    CallAt(c, R32(0x922564u), 0x004F9350);  // 004F934A call [0x00922564]
    c.esp = c.esp + 0x18u;  // 004F9350 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F9353 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9357 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9360);  // 004F935B call 0x0011D640
    Push(c, 0x8005ECu);  // 004F9360 push 0x8005EC
    c.ecx = c.esp + 0x18u;  // 004F9365 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F936E);  // 004F9369 call 0x0011EB50
    Push(c, 0x0u);  // 004F936E push 0x00
    Push(c, 0x0u);  // 004F9370 push 0x00
    Push(c, 0x0u);  // 004F9372 push 0x00
    c.edx = c.esp + 0x20u;  // 004F9374 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F9378 push 0xD786B4C
    Push(c, c.edx);  // 004F937D push edx
    W32(c.esp + 0x6Cu, 0x38u);  // 004F937E mov dword ptr [esp+0x6C], 0x38
    CallAt(c, R32(0x9221C4u), 0x004F938C);  // 004F9386 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F938C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F938F lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F9393 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F9395 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F939E);  // 004F9399 call 0x0011D640
    Push(c, 0x83AECCu);  // 004F939E push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F93A3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F93AC);  // 004F93A7 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 004F93AC lea eax, [esp+0x44]
    Push(c, c.edi);  // 004F93B0 push edi
    Push(c, c.eax);  // 004F93B1 push eax
    W32(c.esp + 0x60u, 0x39u);  // 004F93B2 mov dword ptr [esp+0x60], 0x39
    CallAt(c, R32(0x922B20u), 0x004F93C0);  // 004F93BA call [0x00922B20]
    c.edx = R32(c.eax);  // 004F93C0 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F93C2 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F93C8 mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x40u, c.edx);  // 004F93CE mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F93D2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F93D5 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F93D8 mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F93DC lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F93E0 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F93E1 mov [esp+0x4C], eax
    Push(c, 0xEE73D736u);  // 004F93E5 push 0xEE73D736
    c.eax = c.esp + 0x24u;  // 004F93EA lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F93EE push eax
    Push(c, c.ecx);  // 004F93EF push ecx
    CallAt(c, R32(0x9222B4u), 0x004F93F6);  // 004F93F0 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F93F6 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F93F9 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F93FD mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F9406);  // 004F9401 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F9406 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F940C mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F9412 push eax
    CallAt(c, R32(0x9222D0u), 0x004F9419);  // 004F9413 call [0x009222D0]
    c.edx = R32(0x921DBCu);  // 004F9419 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9CCu);  // 004F941F mov eax, [edx+0x9CC]
    c.esp = c.esp + 0x4u;  // 004F9425 add esp, 0x04
    if (c.eax == 0) goto loc_004F944C;  // 004F942A jz 0x004F944C
    c.esp = c.esp;  // 004F942C lea esp, [esp]
loc_004F9430:
    Push(c, 0x3F000000u);  // 004F9430 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004F943A);  // 004F9435 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F943A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9CCu);  // 004F943F mov ecx, [eax+0x9CC]
    c.esp = c.esp + 0x4u;  // 004F9445 add esp, 0x04
    if (c.ecx != 0) goto loc_004F9430;  // 004F944A jnz 0x004F9430
loc_004F944C:
    Push(c, 0x83AE34u);  // 004F944C push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004F9451 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F945A);  // 004F9455 call 0x0011EB50
    c.ecx = R32(0x921DBCu);  // 004F945A mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9460 mov eax, [ecx+0x9E4]
    c.edx = c.esp + 0x14u;  // 004F9466 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004F946A push edx
    Push(c, c.eax);  // 004F946B push eax
    W32(c.esp + 0x60u, 0x3Au);  // 004F946C mov dword ptr [esp+0x60], 0x3A
    CallAt(c, R32(0x9222BCu), 0x004F947A);  // 004F9474 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F947A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004F947D lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9481 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F948A);  // 004F9485 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F948A mov eax, [0x00921DBC]
    Push(c, 0x8005D4u);  // 004F948F push 0x8005D4
    c.ecx = c.esp + 0x18u;  // 004F9494 lea ecx, [esp+0x18]
    W32(c.eax + 0x9E4u, c.ebx);  // 004F9498 mov [eax+0x9E4], ebx
    CallAt(c, 0x0011EB50, 0x004F94A3);  // 004F949E call 0x0011EB50
    Push(c, 0x0u);  // 004F94A3 push 0x00
    Push(c, 0x0u);  // 004F94A5 push 0x00
    Push(c, 0x0u);  // 004F94A7 push 0x00
    c.ecx = c.esp + 0x20u;  // 004F94A9 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004F94AD push 0xD786B4C
    Push(c, c.ecx);  // 004F94B2 push ecx
    W32(c.esp + 0x6Cu, 0x3Bu);  // 004F94B3 mov dword ptr [esp+0x6C], 0x3B
    CallAt(c, R32(0x9221C4u), 0x004F94C1);  // 004F94BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F94C1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004F94C4 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004F94C8 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 004F94CA mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F94D3);  // 004F94CE call 0x0011D640
    Push(c, 0x83AECCu);  // 004F94D3 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 004F94D8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F94E1);  // 004F94DC call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 004F94E1 lea edx, [esp+0x44]
    Push(c, c.edi);  // 004F94E5 push edi
    Push(c, c.edx);  // 004F94E6 push edx
    W32(c.esp + 0x60u, 0x3Cu);  // 004F94E7 mov dword ptr [esp+0x60], 0x3C
    CallAt(c, R32(0x922B20u), 0x004F94F5);  // 004F94EF call [0x00922B20]
    c.edx = R32(c.eax);  // 004F94F5 mov edx, [eax]
    c.ecx = R32(0x921DBCu);  // 004F94F7 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x9E4u);  // 004F94FD mov ecx, [ecx+0x9E4]
    W32(c.esp + 0x40u, c.edx);  // 004F9503 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 004F9507 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F950A mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 004F950D mov [esp+0x44], edx
    c.edx = c.esp + 0x40u;  // 004F9511 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004F9515 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 004F9516 mov [esp+0x4C], eax
    Push(c, 0xF73248FEu);  // 004F951A push 0xF73248FE
    c.eax = c.esp + 0x24u;  // 004F951F lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F9523 push eax
    Push(c, c.ecx);  // 004F9524 push ecx
    CallAt(c, R32(0x9222B4u), 0x004F952B);  // 004F9525 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 004F952B add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 004F952E lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004F9532 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F953B);  // 004F9536 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 004F953B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E4u);  // 004F9541 mov eax, [ecx+0x9E4]
    Push(c, c.eax);  // 004F9547 push eax
    CallAt(c, R32(0x9222D0u), 0x004F954E);  // 004F9548 call [0x009222D0]
    c.eax = R32(0x921DBCu);  // 004F954E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F9553 add esp, 0x04
    if (c.eax != 0) {  // 004F9558 jz 0x004F955F
        c.ecx = c.eax + 0x4u;  // 004F955A lea ecx, [eax+0x04]
        goto loc_004F9561;  // 004F955D jmp 0x004F9561
    }
    c.ecx = 0u;  // 004F955F xor ecx, ecx
loc_004F9561:
    c.edx = R32(c.ecx);  // 004F9561 mov edx, [ecx]
    c.eax = 0x22CB3DF5u;  // 004F9563 mov eax, 0x22CB3DF5
    Push(c, c.eax);  // 004F9568 push eax
    Push(c, c.ecx);  // 004F9569 push ecx
    c.eax = c.esp;  // 004F956A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004F956C mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 004F9570 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004F9577);  // 004F9572 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004F9577 add esp, 0x08
    Push(c, 0x83AE34u);  // 004F957A push 0x83AE34
    c.ecx = c.esp + 0x1Cu;  // 004F957F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004F9588);  // 004F9583 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F9588 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x9E4u);  // 004F958D mov eax, [eax+0x9E4]
    c.ecx = c.esp + 0x18u;  // 004F9593 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F9597 push ecx
    Push(c, c.eax);  // 004F9598 push eax
    W32(c.esp + 0x60u, 0x3Du);  // 004F9599 mov dword ptr [esp+0x60], 0x3D
    CallAt(c, R32(0x9222BCu), 0x004F95A7);  // 004F95A1 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004F95A7 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004F95AA lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.esi);  // 004F95AE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004F95B7);  // 004F95B2 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F95B7 mov edx, [0x00921DBC]
    c.ecx = R32(c.esp + 0x50u);  // 004F95BD mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 004F95C1 pop edi
    c.esi = Pop(c);  // 004F95C2 pop esi
    W32(c.edx + 0x9E4u, c.ebx);  // 004F95C3 mov [edx+0x9E4], ebx
    c.ebp = Pop(c);  // 004F95C9 pop ebp
    W32(c.fs_base, c.ecx);  // 004F95CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F95D1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 004F95D2 add esp, 0x4C
    return Ret(c);  // 004F95D5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F7AF0) { decomp::BroLvl_kasspass_ScrWait_NotifyName_GetEntArray_activate_destroy_tanks_objec(ctx); }
