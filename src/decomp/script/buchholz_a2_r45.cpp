// script / BUCHHOLZ mission section, agent 2 round 45: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_GameApi_EntList190Enable_ScrIface_Alloc_ev2_barn3_shutter_left_left (00787E90): calls the script interface's GameApi_EntList190Enable, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_shutter_left_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_shutter_left_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_shutter_right_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_shutter_right_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_shutter_left_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_shutter_left_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_shutter_right_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_shutter_right_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_shutter_left_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_shutter_left_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_shutter_right_left"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_shutter_right_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn3_door_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_door_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("ev2_barn1_door_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("house1_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("house4_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("house5_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayFirst ("house6_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "md_72"), the script interface's GScr_GetVehicleNode ("targetname", "md_84"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_StartPath (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_SetSpeed (2 times), Scr_Wait, BroLvl_buchholz_SetSightFlagsLoop ("barnes187"), BroLvl_buchholz_SentientsInArray, BroLvl_buchholz_GetEntArrayFirst ("ev3_flak_target1"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjectiveC, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Event3Flak1Bomb; in an SEH frame, its script strings released
void BroLvl_buchholz_GameApi_EntList190Enable_ScrIface_Alloc_ev2_barn3_shutter_left_left(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00787E90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00787E96 push 0xFFFFFFFF
    Push(c, 0x369513u);  // 00787E98 push 0x369513
    Push(c, c.eax);  // 00787E9D push eax
    W32(c.fs_base, c.esp);  // 00787E9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00787EA5 sub esp, 0x18
    Push(c, c.ebx);  // 00787EA8 push ebx
    Push(c, c.ebp);  // 00787EA9 push ebp
    Push(c, c.esi);  // 00787EAA push esi
    Push(c, c.edi);  // 00787EAB push edi
    Push(c, 0xA6C1AAA8u);  // 00787EAC push 0xA6C1AAA8
    CallAt(c, R32(0x922200u), 0x00787EB7);  // 00787EB1 call [0x00922200]
    c.eax = R32(0x922078u);  // 00787EB7 mov eax, [0x00922078]
    c.ebx = 0u;  // 00787EBC xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00787EBE add esp, 0x04
    if (c.eax != c.ebx) {  // 00787EC3 jz 0x00787ECA
        c.eax = c.eax + 0x4u;  // 00787EC5 add eax, 0x04
        goto loc_00787ECC;  // 00787EC8 jmp 0x00787ECC
    }
    c.eax = 0u;  // 00787ECA xor eax, eax
loc_00787ECC:
    c.esi = R32(c.eax);  // 00787ECC mov esi, [eax]
    Push(c, 0xCu);  // 00787ECE push 0x0C
    CallAt(c, R32(0x922928u), 0x00787ED6);  // 00787ED0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787ED6 add esp, 0x04
    if (c.eax != c.ebx) {  // 00787EDB jz 0x00787EEF
        W32(c.eax, 0x7F5BA0u);  // 00787EDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x774880u);  // 00787EE3 mov dword ptr [eax+0x04], 0x774880
        W32(c.eax + 0x8u, c.esi);  // 00787EEA mov [eax+0x08], esi
        goto loc_00787EF1;  // 00787EED jmp 0x00787EF1
    }
    c.eax = 0u;  // 00787EEF xor eax, eax
loc_00787EF1:
    Push(c, c.ebx);  // 00787EF1 push ebx
    Push(c, c.eax);  // 00787EF2 push eax
    Push(c, c.esi);  // 00787EF3 push esi
    Push(c, c.ebx);  // 00787EF4 push ebx
    Push(c, c.ebx);  // 00787EF5 push ebx
    Push(c, c.ebx);  // 00787EF6 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787EFD);  // 00787EF7 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00787EFD add esp, 0x14
    c.ecx = c.esp;  // 00787F00 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00787F02 mov [esp+0x1C], esp
    Push(c, 0x822178u);  // 00787F06 push 0x822178
    CallAt(c, 0x0011EB50, 0x00787F10);  // 00787F0B call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00787F10 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00787F14 push eax
    CallAt(c, 0x00764E40, 0x00787F1A);  // 00787F15 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00787F1A add esp, 0x04
    c.ecx = c.esp;  // 00787F1D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00787F1F mov [esp+0x18], esp
    Push(c, 0x822158u);  // 00787F23 push 0x822158
    c.esi = c.eax;  // 00787F28 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00787F2F);  // 00787F2A call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00787F2F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00787F33 push ecx
    CallAt(c, 0x00764E40, 0x00787F39);  // 00787F34 call 0x00764E40
    Push(c, 0x14u);  // 00787F39 push 0x14
    CallAt(c, R32(0x922928u), 0x00787F41);  // 00787F3B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00787F41 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    c.edi = 0x7651F0u;  // 00787F46 mov edi, 0x7651F0
    if (ua != ub) {  // 00787F4B jz 0x00787F67
        W32(c.eax, 0x802434u);  // 00787F4D mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 00787F53 mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 00787F56 mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 00787F5A mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 00787F5D mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 00787F5F mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00787F62 mov byte ptr [eax+0x10], bl
        goto loc_00787F69;  // 00787F65 jmp 0x00787F69
    }
    c.eax = 0u;  // 00787F67 xor eax, eax
loc_00787F69:
    c.edx = R32(c.esp + 0x10u);  // 00787F69 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00787F6D push ebx
    Push(c, c.eax);  // 00787F6E push eax
    Push(c, c.edx);  // 00787F6F push edx
    Push(c, c.ebx);  // 00787F70 push ebx
    Push(c, c.ebx);  // 00787F71 push ebx
    Push(c, c.ebx);  // 00787F72 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787F79);  // 00787F73 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00787F79 add esp, 0x14
    c.ecx = c.esp;  // 00787F7C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00787F7E mov [esp+0x1C], esp
    Push(c, 0x822138u);  // 00787F82 push 0x822138
    CallAt(c, 0x0011EB50, 0x00787F8C);  // 00787F87 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00787F8C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00787F90 push eax
    CallAt(c, 0x00764E40, 0x00787F96);  // 00787F91 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00787F96 add esp, 0x04
    c.ecx = c.esp;  // 00787F99 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00787F9B mov [esp+0x18], esp
    Push(c, 0x822118u);  // 00787F9F push 0x822118
    c.esi = c.eax;  // 00787FA4 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00787FAB);  // 00787FA6 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00787FAB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00787FAF push ecx
    CallAt(c, 0x00764E40, 0x00787FB5);  // 00787FB0 call 0x00764E40
    Push(c, 0x14u);  // 00787FB5 push 0x14
    CallAt(c, R32(0x922928u), 0x00787FBD);  // 00787FB7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00787FBD add esp, 0x0C
    if (c.eax != c.ebx) {  // 00787FC2 jz 0x00787FDE
        W32(c.eax, 0x802434u);  // 00787FC4 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 00787FCA mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 00787FCD mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 00787FD1 mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 00787FD4 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 00787FD6 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00787FD9 mov byte ptr [eax+0x10], bl
        goto loc_00787FE0;  // 00787FDC jmp 0x00787FE0
    }
    c.eax = 0u;  // 00787FDE xor eax, eax
loc_00787FE0:
    c.edx = R32(c.esp + 0x10u);  // 00787FE0 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00787FE4 push ebx
    Push(c, c.eax);  // 00787FE5 push eax
    Push(c, c.edx);  // 00787FE6 push edx
    Push(c, c.ebx);  // 00787FE7 push ebx
    Push(c, c.ebx);  // 00787FE8 push ebx
    Push(c, c.ebx);  // 00787FE9 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787FF0);  // 00787FEA call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00787FF0 add esp, 0x14
    c.ecx = c.esp;  // 00787FF3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00787FF5 mov [esp+0x1C], esp
    Push(c, 0x8220FCu);  // 00787FF9 push 0x8220FC
    CallAt(c, 0x0011EB50, 0x00788003);  // 00787FFE call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00788003 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00788007 push eax
    CallAt(c, 0x00764E40, 0x0078800D);  // 00788008 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0078800D add esp, 0x04
    c.ecx = c.esp;  // 00788010 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00788012 mov [esp+0x18], esp
    Push(c, 0x8220DCu);  // 00788016 push 0x8220DC
    c.esi = c.eax;  // 0078801B mov esi, eax
    CallAt(c, 0x0011EB50, 0x00788022);  // 0078801D call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00788022 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00788026 push ecx
    CallAt(c, 0x00764E40, 0x0078802C);  // 00788027 call 0x00764E40
    Push(c, 0x14u);  // 0078802C push 0x14
    CallAt(c, R32(0x922928u), 0x00788034);  // 0078802E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00788034 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00788039 jz 0x00788055
        W32(c.eax, 0x802434u);  // 0078803B mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 00788041 mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 00788044 mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 00788048 mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 0078804B mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 0078804D mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00788050 mov byte ptr [eax+0x10], bl
        goto loc_00788057;  // 00788053 jmp 0x00788057
    }
    c.eax = 0u;  // 00788055 xor eax, eax
loc_00788057:
    c.edx = R32(c.esp + 0x10u);  // 00788057 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078805B push ebx
    Push(c, c.eax);  // 0078805C push eax
    Push(c, c.edx);  // 0078805D push edx
    Push(c, c.ebx);  // 0078805E push ebx
    Push(c, c.ebx);  // 0078805F push ebx
    Push(c, c.ebx);  // 00788060 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788067);  // 00788061 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00788067 add esp, 0x14
    c.ecx = c.esp;  // 0078806A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078806C mov [esp+0x1C], esp
    Push(c, 0x8220BCu);  // 00788070 push 0x8220BC
    CallAt(c, 0x0011EB50, 0x0078807A);  // 00788075 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0078807A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078807E push eax
    CallAt(c, 0x00764E40, 0x00788084);  // 0078807F call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00788084 add esp, 0x04
    c.ecx = c.esp;  // 00788087 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00788089 mov [esp+0x18], esp
    Push(c, 0x82209Cu);  // 0078808D push 0x82209C
    c.esi = c.eax;  // 00788092 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00788099);  // 00788094 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00788099 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0078809D push ecx
    CallAt(c, 0x00764E40, 0x007880A3);  // 0078809E call 0x00764E40
    Push(c, 0x14u);  // 007880A3 push 0x14
    CallAt(c, R32(0x922928u), 0x007880AB);  // 007880A5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007880AB add esp, 0x0C
    if (c.eax != c.ebx) {  // 007880B0 jz 0x007880CC
        W32(c.eax, 0x802434u);  // 007880B2 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 007880B8 mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 007880BB mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 007880BF mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 007880C2 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007880C4 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 007880C7 mov byte ptr [eax+0x10], bl
        goto loc_007880CE;  // 007880CA jmp 0x007880CE
    }
    c.eax = 0u;  // 007880CC xor eax, eax
loc_007880CE:
    c.edx = R32(c.esp + 0x10u);  // 007880CE mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007880D2 push ebx
    Push(c, c.eax);  // 007880D3 push eax
    Push(c, c.edx);  // 007880D4 push edx
    Push(c, c.ebx);  // 007880D5 push ebx
    Push(c, c.ebx);  // 007880D6 push ebx
    Push(c, c.ebx);  // 007880D7 push ebx
    CallAt(c, R32(0x92216Cu), 0x007880DE);  // 007880D8 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007880DE add esp, 0x14
    c.ecx = c.esp;  // 007880E1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007880E3 mov [esp+0x1C], esp
    Push(c, 0x822080u);  // 007880E7 push 0x822080
    CallAt(c, 0x0011EB50, 0x007880F1);  // 007880EC call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 007880F1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007880F5 push eax
    CallAt(c, 0x00764E40, 0x007880FB);  // 007880F6 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 007880FB add esp, 0x04
    c.ecx = c.esp;  // 007880FE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00788100 mov [esp+0x18], esp
    Push(c, 0x822060u);  // 00788104 push 0x822060
    c.esi = c.eax;  // 00788109 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00788110);  // 0078810B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00788110 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00788114 push ecx
    CallAt(c, 0x00764E40, 0x0078811A);  // 00788115 call 0x00764E40
    Push(c, 0x14u);  // 0078811A push 0x14
    CallAt(c, R32(0x922928u), 0x00788122);  // 0078811C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00788122 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00788127 jz 0x00788143
        W32(c.eax, 0x802434u);  // 00788129 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 0078812F mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 00788132 mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 00788136 mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 00788139 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 0078813B mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0078813E mov byte ptr [eax+0x10], bl
        goto loc_00788145;  // 00788141 jmp 0x00788145
    }
    c.eax = 0u;  // 00788143 xor eax, eax
loc_00788145:
    c.edx = R32(c.esp + 0x10u);  // 00788145 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00788149 push ebx
    Push(c, c.eax);  // 0078814A push eax
    Push(c, c.edx);  // 0078814B push edx
    Push(c, c.ebx);  // 0078814C push ebx
    Push(c, c.ebx);  // 0078814D push ebx
    Push(c, c.ebx);  // 0078814E push ebx
    CallAt(c, R32(0x92216Cu), 0x00788155);  // 0078814F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00788155 add esp, 0x14
    c.ecx = c.esp;  // 00788158 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078815A mov [esp+0x1C], esp
    Push(c, 0x822040u);  // 0078815E push 0x822040
    CallAt(c, 0x0011EB50, 0x00788168);  // 00788163 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00788168 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0078816C push eax
    CallAt(c, 0x00764E40, 0x00788172);  // 0078816D call 0x00764E40
    c.esp = c.esp + 0x4u;  // 00788172 add esp, 0x04
    c.ecx = c.esp;  // 00788175 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00788177 mov [esp+0x18], esp
    Push(c, 0x822020u);  // 0078817B push 0x822020
    c.esi = c.eax;  // 00788180 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00788187);  // 00788182 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00788187 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0078818B push ecx
    CallAt(c, 0x00764E40, 0x00788191);  // 0078818C call 0x00764E40
    Push(c, 0x14u);  // 00788191 push 0x14
    CallAt(c, R32(0x922928u), 0x00788199);  // 00788193 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00788199 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078819E jz 0x007881BA
        W32(c.eax, 0x802434u);  // 007881A0 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, c.edi);  // 007881A6 mov [eax+0x04], edi
        c.edx = R32(c.esp + 0x10u);  // 007881A9 mov edx, [esp+0x10]
        W32(c.eax + 0x8u, c.edx);  // 007881AD mov [eax+0x08], edx
        c.ecx = R32(c.esi);  // 007881B0 mov ecx, [esi]
        W32(c.eax + 0xCu, c.ecx);  // 007881B2 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 007881B5 mov byte ptr [eax+0x10], bl
        goto loc_007881BC;  // 007881B8 jmp 0x007881BC
    }
    c.eax = 0u;  // 007881BA xor eax, eax
loc_007881BC:
    c.edx = R32(c.esp + 0x10u);  // 007881BC mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007881C0 push ebx
    Push(c, c.eax);  // 007881C1 push eax
    Push(c, c.edx);  // 007881C2 push edx
    Push(c, c.ebx);  // 007881C3 push ebx
    Push(c, c.ebx);  // 007881C4 push ebx
    Push(c, c.ebx);  // 007881C5 push ebx
    CallAt(c, R32(0x92216Cu), 0x007881CC);  // 007881C6 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 007881CC movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 007881D4 add esp, 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007881D7 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 007881DD movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 007881E5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007881E7 mov [esp+0x14], esp
    Push(c, 0x821E2Cu);  // 007881EB push 0x821E2C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007881F0 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011EB50, 0x007881FB);  // 007881F6 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007881FB lea eax, [esp+0x14]
    Push(c, c.eax);  // 007881FF push eax
    CallAt(c, 0x00764E40, 0x00788205);  // 00788200 call 0x00764E40
    Push(c, 0x1Cu);  // 00788205 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078820D);  // 00788207 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078820D add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    c.esi = 0x764FA0u;  // 00788212 mov esi, 0x764FA0
    c.edi = 0x1u;  // 00788217 mov edi, 0x01
    if (ua != ub) {  // 0078821C jz 0x00788244
        c.edx = R32(c.esp + 0x14u);  // 0078821E mov edx, [esp+0x14]
        W32(c.eax, 0x820560u);  // 00788222 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 00788228 mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 0078822B mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 0078822F mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00788232 mov ecx, [esp+0x18]
        W32(c.eax + 0xCu, c.edi);  // 00788236 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 00788239 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0078823C mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0078823F mov byte ptr [eax+0x18], bl
        goto loc_00788246;  // 00788242 jmp 0x00788246
    }
    c.eax = 0u;  // 00788244 xor eax, eax
loc_00788246:
    c.edx = R32(c.esp + 0x10u);  // 00788246 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078824A push ebx
    Push(c, c.eax);  // 0078824B push eax
    Push(c, c.edx);  // 0078824C push edx
    Push(c, c.ebx);  // 0078824D push ebx
    Push(c, c.ebx);  // 0078824E push ebx
    Push(c, c.ebx);  // 0078824F push ebx
    CallAt(c, R32(0x92216Cu), 0x00788256);  // 00788250 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 00788256 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 0078825E add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00788261 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 00788267 movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 0078826F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00788271 mov [esp+0x14], esp
    Push(c, 0x821E40u);  // 00788275 push 0x821E40
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078827A movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788285);  // 00788280 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788285 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00788289 push eax
    CallAt(c, 0x00764E40, 0x0078828F);  // 0078828A call 0x00764E40
    Push(c, 0x1Cu);  // 0078828F push 0x1C
    CallAt(c, R32(0x922928u), 0x00788297);  // 00788291 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00788297 add esp, 0x0C
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0078829A or ebp, 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 0078829F jz 0x007882C7
        c.edx = R32(c.esp + 0x18u);  // 007882A1 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 007882A5 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 007882AB mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 007882AE mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007882B2 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 007882B5 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.ebp);  // 007882B9 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 007882BC mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007882BF mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007882C2 mov byte ptr [eax+0x18], bl
        goto loc_007882C9;  // 007882C5 jmp 0x007882C9
    }
    c.eax = 0u;  // 007882C7 xor eax, eax
loc_007882C9:
    c.edx = R32(c.esp + 0x10u);  // 007882C9 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007882CD push ebx
    Push(c, c.eax);  // 007882CE push eax
    Push(c, c.edx);  // 007882CF push edx
    Push(c, c.ebx);  // 007882D0 push ebx
    Push(c, c.ebx);  // 007882D1 push ebx
    Push(c, c.ebx);  // 007882D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007882D9);  // 007882D3 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 007882D9 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 007882E1 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007882E4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 007882EA movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 007882F2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007882F4 mov [esp+0x14], esp
    Push(c, 0x82184Cu);  // 007882F8 push 0x82184C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007882FD movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788308);  // 00788303 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788308 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078830C push eax
    CallAt(c, 0x00764E40, 0x00788312);  // 0078830D call 0x00764E40
    Push(c, 0x1Cu);  // 00788312 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078831A);  // 00788314 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078831A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078831F jz 0x00788347
        c.edx = R32(c.esp + 0x18u);  // 00788321 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 00788325 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 0078832B mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 0078832E mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 00788332 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00788335 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 00788339 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 0078833C mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0078833F mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00788342 mov byte ptr [eax+0x18], bl
        goto loc_00788349;  // 00788345 jmp 0x00788349
    }
    c.eax = 0u;  // 00788347 xor eax, eax
loc_00788349:
    c.edx = R32(c.esp + 0x10u);  // 00788349 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078834D push ebx
    Push(c, c.eax);  // 0078834E push eax
    Push(c, c.edx);  // 0078834F push edx
    Push(c, c.ebx);  // 00788350 push ebx
    Push(c, c.ebx);  // 00788351 push ebx
    Push(c, c.ebx);  // 00788352 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788359);  // 00788353 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 00788359 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 00788361 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00788364 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0078836A movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 00788372 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00788374 mov [esp+0x14], esp
    Push(c, 0x821860u);  // 00788378 push 0x821860
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078837D movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788388);  // 00788383 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788388 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078838C push eax
    CallAt(c, 0x00764E40, 0x00788392);  // 0078838D call 0x00764E40
    Push(c, 0x1Cu);  // 00788392 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078839A);  // 00788394 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078839A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078839F jz 0x007883C7
        c.edx = R32(c.esp + 0x18u);  // 007883A1 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 007883A5 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 007883AB mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 007883AE mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007883B2 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 007883B5 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.ebp);  // 007883B9 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 007883BC mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007883BF mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007883C2 mov byte ptr [eax+0x18], bl
        goto loc_007883C9;  // 007883C5 jmp 0x007883C9
    }
    c.eax = 0u;  // 007883C7 xor eax, eax
loc_007883C9:
    c.edx = R32(c.esp + 0x10u);  // 007883C9 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007883CD push ebx
    Push(c, c.eax);  // 007883CE push eax
    Push(c, c.edx);  // 007883CF push edx
    Push(c, c.ebx);  // 007883D0 push ebx
    Push(c, c.ebx);  // 007883D1 push ebx
    Push(c, c.ebx);  // 007883D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007883D9);  // 007883D3 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 007883D9 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 007883E1 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007883E4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 007883EA movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 007883F2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007883F4 mov [esp+0x14], esp
    Push(c, 0x821C2Cu);  // 007883F8 push 0x821C2C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007883FD movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788408);  // 00788403 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788408 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078840C push eax
    CallAt(c, 0x00764E40, 0x00788412);  // 0078840D call 0x00764E40
    Push(c, 0x1Cu);  // 00788412 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078841A);  // 00788414 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078841A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078841F jz 0x00788447
        c.edx = R32(c.esp + 0x18u);  // 00788421 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 00788425 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 0078842B mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 0078842E mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 00788432 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00788435 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 00788439 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 0078843C mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0078843F mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00788442 mov byte ptr [eax+0x18], bl
        goto loc_00788449;  // 00788445 jmp 0x00788449
    }
    c.eax = 0u;  // 00788447 xor eax, eax
loc_00788449:
    c.edx = R32(c.esp + 0x10u);  // 00788449 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078844D push ebx
    Push(c, c.eax);  // 0078844E push eax
    Push(c, c.edx);  // 0078844F push edx
    Push(c, c.ebx);  // 00788450 push ebx
    Push(c, c.ebx);  // 00788451 push ebx
    Push(c, c.ebx);  // 00788452 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788459);  // 00788453 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 00788459 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 00788461 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00788464 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0078846A movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 00788472 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00788474 mov [esp+0x14], esp
    Push(c, 0x821C40u);  // 00788478 push 0x821C40
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078847D movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788488);  // 00788483 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788488 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078848C push eax
    CallAt(c, 0x00764E40, 0x00788492);  // 0078848D call 0x00764E40
    Push(c, 0x1Cu);  // 00788492 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078849A);  // 00788494 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078849A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078849F jz 0x007884C7
        c.edx = R32(c.esp + 0x18u);  // 007884A1 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 007884A5 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 007884AB mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 007884AE mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007884B2 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 007884B5 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.ebp);  // 007884B9 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 007884BC mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007884BF mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007884C2 mov byte ptr [eax+0x18], bl
        goto loc_007884C9;  // 007884C5 jmp 0x007884C9
    }
    c.eax = 0u;  // 007884C7 xor eax, eax
loc_007884C9:
    c.edx = R32(c.esp + 0x10u);  // 007884C9 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007884CD push ebx
    Push(c, c.eax);  // 007884CE push eax
    Push(c, c.edx);  // 007884CF push edx
    Push(c, c.ebx);  // 007884D0 push ebx
    Push(c, c.ebx);  // 007884D1 push ebx
    Push(c, c.ebx);  // 007884D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007884D9);  // 007884D3 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 007884D9 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 007884E1 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007884E4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 007884EA movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 007884F2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007884F4 mov [esp+0x14], esp
    Push(c, 0x822014u);  // 007884F8 push 0x822014
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007884FD movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788508);  // 00788503 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788508 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078850C push eax
    CallAt(c, 0x00764E40, 0x00788512);  // 0078850D call 0x00764E40
    Push(c, 0x1Cu);  // 00788512 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078851A);  // 00788514 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078851A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078851F jz 0x00788547
        c.edx = R32(c.esp + 0x18u);  // 00788521 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 00788525 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 0078852B mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 0078852E mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 00788532 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00788535 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 00788539 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 0078853C mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0078853F mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00788542 mov byte ptr [eax+0x18], bl
        goto loc_00788549;  // 00788545 jmp 0x00788549
    }
    c.eax = 0u;  // 00788547 xor eax, eax
loc_00788549:
    c.edx = R32(c.esp + 0x10u);  // 00788549 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078854D push ebx
    Push(c, c.eax);  // 0078854E push eax
    Push(c, c.edx);  // 0078854F push edx
    Push(c, c.ebx);  // 00788550 push ebx
    Push(c, c.ebx);  // 00788551 push ebx
    Push(c, c.ebx);  // 00788552 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788559);  // 00788553 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 00788559 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 00788561 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00788564 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0078856A movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 00788572 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00788574 mov [esp+0x14], esp
    Push(c, 0x822008u);  // 00788578 push 0x822008
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078857D movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788588);  // 00788583 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788588 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078858C push eax
    CallAt(c, 0x00764E40, 0x00788592);  // 0078858D call 0x00764E40
    Push(c, 0x1Cu);  // 00788592 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078859A);  // 00788594 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078859A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078859F jz 0x007885C7
        c.edx = R32(c.esp + 0x18u);  // 007885A1 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 007885A5 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 007885AB mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 007885AE mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007885B2 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 007885B5 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 007885B9 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 007885BC mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007885BF mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007885C2 mov byte ptr [eax+0x18], bl
        goto loc_007885C9;  // 007885C5 jmp 0x007885C9
    }
    c.eax = 0u;  // 007885C7 xor eax, eax
loc_007885C9:
    c.edx = R32(c.esp + 0x10u);  // 007885C9 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007885CD push ebx
    Push(c, c.eax);  // 007885CE push eax
    Push(c, c.edx);  // 007885CF push edx
    Push(c, c.ebx);  // 007885D0 push ebx
    Push(c, c.ebx);  // 007885D1 push ebx
    Push(c, c.ebx);  // 007885D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007885D9);  // 007885D3 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 007885D9 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 007885E1 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007885E4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 007885EA movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 007885F2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007885F4 mov [esp+0x14], esp
    Push(c, 0x821FFCu);  // 007885F8 push 0x821FFC
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007885FD movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788608);  // 00788603 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788608 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078860C push eax
    CallAt(c, 0x00764E40, 0x00788612);  // 0078860D call 0x00764E40
    Push(c, 0x1Cu);  // 00788612 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078861A);  // 00788614 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078861A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078861F jz 0x00788647
        c.edx = R32(c.esp + 0x18u);  // 00788621 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 00788625 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 0078862B mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 0078862E mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 00788632 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 00788635 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 00788639 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 0078863C mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0078863F mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00788642 mov byte ptr [eax+0x18], bl
        goto loc_00788649;  // 00788645 jmp 0x00788649
    }
    c.eax = 0u;  // 00788647 xor eax, eax
loc_00788649:
    c.edx = R32(c.esp + 0x10u);  // 00788649 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 0078864D push ebx
    Push(c, c.eax);  // 0078864E push eax
    Push(c, c.edx);  // 0078864F push edx
    Push(c, c.ebx);  // 00788650 push ebx
    Push(c, c.ebx);  // 00788651 push ebx
    Push(c, c.ebx);  // 00788652 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788659);  // 00788653 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB64u));  // 00788659 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 00788661 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00788664 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBF8u));  // 0078866A movss xmm0, dword ptr [0x0083EBF8]
    c.ecx = c.esp;  // 00788672 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00788674 mov [esp+0x14], esp
    Push(c, 0x820E94u);  // 00788678 push 0x820E94
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078867D movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x00788688);  // 00788683 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00788688 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0078868C push eax
    CallAt(c, 0x00764E40, 0x00788692);  // 0078868D call 0x00764E40
    Push(c, 0x1Cu);  // 00788692 push 0x1C
    CallAt(c, R32(0x922928u), 0x0078869A);  // 00788694 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0078869A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0078869F jz 0x007886C7
        c.edx = R32(c.esp + 0x18u);  // 007886A1 mov edx, [esp+0x18]
        W32(c.eax, 0x820560u);  // 007886A5 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, c.esi);  // 007886AB mov [eax+0x04], esi
        c.ecx = R32(c.esp + 0x10u);  // 007886AE mov ecx, [esp+0x10]
        W32(c.eax + 0x8u, c.ecx);  // 007886B2 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x14u);  // 007886B5 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edi);  // 007886B9 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 007886BC mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007886BF mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007886C2 mov byte ptr [eax+0x18], bl
        goto loc_007886C9;  // 007886C5 jmp 0x007886C9
    }
    c.eax = 0u;  // 007886C7 xor eax, eax
loc_007886C9:
    c.edx = R32(c.esp + 0x10u);  // 007886C9 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 007886CD push ebx
    Push(c, c.eax);  // 007886CE push eax
    Push(c, c.edx);  // 007886CF push edx
    Push(c, c.ebx);  // 007886D0 push ebx
    Push(c, c.ebx);  // 007886D1 push ebx
    Push(c, c.ebx);  // 007886D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007886D9);  // 007886D3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007886D9 add esp, 0x18
    Push(c, 0x82DDA8u);  // 007886DC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 007886E1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007886EA);  // 007886E5 call 0x0011EB50
    Push(c, 0x821FF4u);  // 007886EA push 0x821FF4
    c.ecx = c.esp + 0x14u;  // 007886EF lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 007886F3 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x007886FC);  // 007886F7 call 0x0011EB50
    Push(c, c.ebx);  // 007886FC push ebx
    Push(c, c.ebx);  // 007886FD push ebx
    c.eax = c.esp + 0x1Cu;  // 007886FE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00788702 push eax
    c.ecx = c.esp + 0x1Cu;  // 00788703 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00788707 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00788708 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221D0u), 0x00788713);  // 0078870D call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00788713 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00788716 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0078871A mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0078871C mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00788725);  // 00788720 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00788725 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebp);  // 00788729 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00788732);  // 0078872D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00788732 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00788737 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00788740);  // 0078873B call 0x0011EB50
    Push(c, 0x821FECu);  // 00788740 push 0x821FEC
    c.ecx = c.esp + 0x18u;  // 00788745 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x2u);  // 00788749 mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x00788756);  // 00788751 call 0x0011EB50
    Push(c, c.ebx);  // 00788756 push ebx
    Push(c, c.ebx);  // 00788757 push ebx
    c.edx = c.esp + 0x18u;  // 00788758 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0078875C push edx
    c.eax = c.esp + 0x20u;  // 0078875D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00788761 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00788762 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221D0u), 0x0078876D);  // 00788767 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0078876D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00788770 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00788774 mov edi, eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00788776 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00788780);  // 0078877B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00788780 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 00788784 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0078878D);  // 00788788 call 0x0011D640
    c.eax = R32(0x922078u);  // 0078878D mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 00788794 jz 0x0078879B
        c.eax = c.eax + 0x4u;  // 00788796 add eax, 0x04
        goto loc_0078879D;  // 00788799 jmp 0x0078879D
    }
    c.eax = 0u;  // 0078879B xor eax, eax
loc_0078879D:
    c.eax = R32(c.eax);  // 0078879D mov eax, [eax]
    Push(c, c.ecx);  // 0078879F push ecx
    c.ecx = c.esp;  // 007887A0 mov ecx, esp
    Push(c, c.edi);  // 007887A2 push edi
    Push(c, c.esi);  // 007887A3 push esi
    W8(c.ecx, uint8_t(0x1u));  // 007887A4 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 007887A7 push ecx
    c.ecx = c.esp;  // 007887A8 mov ecx, esp
    W32(c.ecx, c.eax);  // 007887AA mov [ecx], eax
    CallAt(c, 0x00785C20, 0x007887B1);  // 007887AC call 0x00785C20
    c.eax = R32(0x922078u);  // 007887B1 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 007887B6 add esp, 0x10
    if (c.eax != c.ebx) {  // 007887BB jz 0x007887C2
        c.ecx = c.eax + 0x4u;  // 007887BD lea ecx, [eax+0x04]
        goto loc_007887C4;  // 007887C0 jmp 0x007887C4
    }
    c.ecx = 0u;  // 007887C2 xor ecx, ecx
loc_007887C4:
    c.eax = 0x4E286D9u;  // 007887C4 mov eax, 0x4E286D9
    Push(c, c.eax);  // 007887C9 push eax
    Push(c, c.ecx);  // 007887CA push ecx
    c.ecx = R32(c.ecx);  // 007887CB mov ecx, [ecx]
    c.eax = c.esp;  // 007887CD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007887CF mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007887D3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007887DA);  // 007887D5 call 0x0011E570
    c.edx = R32(0x922078u);  // 007887DA mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 007887E0 mov eax, [edx+0x918]
    Push(c, c.eax);  // 007887E6 push eax
    CallAt(c, 0x0011DB20, 0x007887EC);  // 007887E7 call 0x0011DB20
    c.esi = c.eax;  // 007887EC mov esi, eax
    c.esp = c.esp + 0xCu;  // 007887EE add esp, 0x0C
    if (c.esi == c.ebx) {  // 007887F3 jnz 0x007887FA
        c.esi = 0x922E94u;  // 007887F5 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 007887FA push 0xAA24D8BA
    c.ecx = c.esi;  // 007887FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00788806);  // 00788801 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00788808 jnz 0x0078881C
        c.eax = R32(0x922EC0u);  // 0078880A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0078880F push eax
        Push(c, 0xAA24D8BAu);  // 00788810 push 0xAA24D8BA
        c.ecx = c.esi;  // 00788815 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0078881C);  // 00788817 call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 0078881C mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 00788822 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00788827 mov eax, [eax+0x878]
    Push(c, c.eax);  // 0078882D push eax
    CallAt(c, 0x0011DB20, 0x00788833);  // 0078882E call 0x0011DB20
    c.esi = c.eax;  // 00788833 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00788835 add esp, 0x04
    if (c.esi == c.ebx) {  // 0078883A jnz 0x00788841
        c.esi = 0x922E94u;  // 0078883C mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 00788841 push 0xAA24D8BA
    c.ecx = c.esi;  // 00788846 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0078884D);  // 00788848 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0078884F jnz 0x00788863
        c.eax = R32(0x922EC0u);  // 00788851 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00788856 push eax
        Push(c, 0xAA24D8BAu);  // 00788857 push 0xAA24D8BA
        c.ecx = c.esi;  // 0078885C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00788863);  // 0078885E call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00788863 mov dword ptr [eax], 0x05
    c.ecx = R32(0x922078u);  // 00788869 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x918u);  // 0078886F mov eax, [ecx+0x918]
    Push(c, c.eax);  // 00788875 push eax
    CallAt(c, R32(0x922880u), 0x0078887C);  // 00788876 call [0x00922880]
    c.edx = R32(0x922078u);  // 0078887C mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00788882 mov eax, [edx+0x878]
    Push(c, c.eax);  // 00788888 push eax
    CallAt(c, R32(0x922880u), 0x0078888F);  // 00788889 call [0x00922880]
    c.eax = R32(0x922078u);  // 0078888F mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x918u);  // 00788894 mov esi, [eax+0x918]
    Push(c, 0x10u);  // 0078889A push 0x10
    CallAt(c, R32(0x922928u), 0x007888A2);  // 0078889C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007888A2 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    c.edi = 0x77CD50u;  // 007888A7 mov edi, 0x77CD50
    if (ua != ub) {  // 007888AC jz 0x007888C3
        W32(c.eax, 0x7F4B00u);  // 007888AE mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 007888B4 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007888B7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A73u);  // 007888BA mov dword ptr [eax+0x0C], 0xCD170A73
        goto loc_007888C5;  // 007888C1 jmp 0x007888C5
    }
    c.eax = 0u;  // 007888C3 xor eax, eax
loc_007888C5:
    Push(c, c.ebx);  // 007888C5 push ebx
    Push(c, c.eax);  // 007888C6 push eax
    Push(c, c.esi);  // 007888C7 push esi
    Push(c, c.ebx);  // 007888C8 push ebx
    Push(c, c.ebx);  // 007888C9 push ebx
    Push(c, c.ebx);  // 007888CA push ebx
    CallAt(c, R32(0x92216Cu), 0x007888D1);  // 007888CB call [0x0092216C]
    c.ecx = R32(0x922078u);  // 007888D1 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 007888D7 mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 007888DD push 0x10
    CallAt(c, R32(0x922928u), 0x007888E5);  // 007888DF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 007888E5 add esp, 0x1C
    if (c.eax != c.ebx) {  // 007888EA jz 0x00788901
        W32(c.eax, 0x7F4B00u);  // 007888EC mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 007888F2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 007888F5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 007888F8 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_00788903;  // 007888FF jmp 0x00788903
    }
    c.eax = 0u;  // 00788901 xor eax, eax
loc_00788903:
    Push(c, c.ebx);  // 00788903 push ebx
    Push(c, c.eax);  // 00788904 push eax
    Push(c, c.esi);  // 00788905 push esi
    Push(c, c.ebx);  // 00788906 push ebx
    Push(c, c.ebx);  // 00788907 push ebx
    Push(c, c.ebx);  // 00788908 push ebx
    CallAt(c, R32(0x92216Cu), 0x0078890F);  // 00788909 call [0x0092216C]
    c.edx = R32(0x922078u);  // 0078890F mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 00788915 mov eax, [edx+0x918]
    Push(c, 0x40400000u);  // 0078891B push 0x40400000
    Push(c, 0x40A00000u);  // 00788920 push 0x40A00000
    Push(c, c.eax);  // 00788925 push eax
    CallAt(c, R32(0x922890u), 0x0078892C);  // 00788926 call [0x00922890]
    c.eax = R32(0x922078u);  // 0078892C mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 00788931 mov eax, [eax+0x878]
    Push(c, 0x40400000u);  // 00788937 push 0x40400000
    Push(c, 0x40A00000u);  // 0078893C push 0x40A00000
    Push(c, c.eax);  // 00788941 push eax
    CallAt(c, R32(0x922890u), 0x00788948);  // 00788942 call [0x00922890]
    Push(c, 0x3F800000u);  // 00788948 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00788952);  // 0078894D call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 00788952 add esp, 0x30
    c.ecx = c.esp;  // 00788955 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00788957 mov [esp+0x1C], esp
    Push(c, 0x821FE0u);  // 0078895B push 0x821FE0
    CallAt(c, 0x0011EB50, 0x00788965);  // 00788960 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x0078896A);  // 00788965 call 0x007669E0
    c.ecx = R32(0x92208Cu);  // 0078896A mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00788970 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00788972 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00788976 mov [eax], ecx
    CallAt(c, 0x00767300, 0x0078897D);  // 00788978 call 0x00767300
    c.ecx = c.esp;  // 0078897D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078897F mov [esp+0x1C], esp
    Push(c, 0x821CB8u);  // 00788983 push 0x821CB8
    CallAt(c, 0x0011EB50, 0x0078898D);  // 00788988 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0078898D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00788991 push edx
    CallAt(c, 0x00764E40, 0x00788997);  // 00788992 call 0x00764E40
    c.eax = R32(c.esp + 0x20u);  // 00788997 mov eax, [esp+0x20]
    Push(c, c.eax);  // 0078899B push eax
    c.ecx = c.esp + 0x28u;  // 0078899C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007889A0 push ecx
    CallAt(c, R32(0x922B20u), 0x007889A7);  // 007889A1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007889A7 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007889A9 add esp, 0x04
    c.edx = c.esp;  // 007889AC mov edx, esp
    W32(c.edx, c.ecx);  // 007889AE mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 007889B0 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007889B3 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 007889B6 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 007889B7 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 007889BA mov [edx+0x08], eax
    c.eax = c.esp;  // 007889BD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007889BF mov [esp+0x28], esp
    Push(c, c.ecx);  // 007889C3 push ecx
    W8(c.eax, uint8_t(0x1u));  // 007889C4 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 007889C7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007889C9 mov [esp+0x2C], esp
    W32(c.eax, 0x1u);  // 007889CD mov dword ptr [eax], 0x01
    CallAt(c, 0x007792A0, 0x007889D8);  // 007889D3 call 0x007792A0
    c.eax = R32(0x922078u);  // 007889D8 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 007889DD add esp, 0x14
    if (c.eax != c.ebx) {  // 007889E2 jz 0x007889E9
        c.eax = c.eax + 0x4u;  // 007889E4 add eax, 0x04
        goto loc_007889EB;  // 007889E7 jmp 0x007889EB
    }
    c.eax = 0u;  // 007889E9 xor eax, eax
loc_007889EB:
    c.esi = R32(c.eax);  // 007889EB mov esi, [eax]
    Push(c, 0xCu);  // 007889ED push 0x0C
    CallAt(c, R32(0x922928u), 0x007889F5);  // 007889EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007889F5 add esp, 0x04
    if (c.eax != c.ebx) {  // 007889FA jz 0x00788A0E
        W32(c.eax, 0x7F5BA0u);  // 007889FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x782EE0u);  // 00788A02 mov dword ptr [eax+0x04], 0x782EE0
        W32(c.eax + 0x8u, c.esi);  // 00788A09 mov [eax+0x08], esi
        goto loc_00788A10;  // 00788A0C jmp 0x00788A10
    }
    c.eax = 0u;  // 00788A0E xor eax, eax
loc_00788A10:
    Push(c, c.ebx);  // 00788A10 push ebx
    Push(c, c.eax);  // 00788A11 push eax
    Push(c, c.esi);  // 00788A12 push esi
    Push(c, c.ebx);  // 00788A13 push ebx
    Push(c, c.ebx);  // 00788A14 push ebx
    Push(c, c.ebx);  // 00788A15 push ebx
    CallAt(c, R32(0x92216Cu), 0x00788A1C);  // 00788A16 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00788A1C mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00788A20 add esp, 0x18
    c.edi = Pop(c);  // 00788A23 pop edi
    c.esi = Pop(c);  // 00788A24 pop esi
    c.ebp = Pop(c);  // 00788A25 pop ebp
    W32(c.fs_base, c.ecx);  // 00788A26 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00788A2D pop ebx
    c.esp = c.esp + 0x24u;  // 00788A2E add esp, 0x24
    return Ret(c);  // 00788A31 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00787E90) { decomp::BroLvl_buchholz_GameApi_EntList190Enable_ScrIface_Alloc_ev2_barn3_shutter_left_left(ctx); }
