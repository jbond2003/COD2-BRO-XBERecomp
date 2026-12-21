// script / DRAGEETH mission section, agent 2 round 43: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_EndOn_FindZone_dragons_teeth_Vehicles (00792D30): calls the script interface's Scr_EndOn, the script interface's GScr_FindZone ("dragons_teeth_Vehicles"), the script interface's GScr_GetVehicleNode ("dragons_teeth_Vehicles", "targetname", "event17_p47_a"), the script interface's ScrVehNode_GetAngles ("p47", "p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, BroScr_PlaneSpawnWingTurrets_P47, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("P47_By_1"), Scr_Wait, the script interface's GScr_GetVehicleNode ("event17_p47_b"), the script interface's ScrVehNode_GetAngles ("p47", "p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, BroScr_PlaneSpawnWingTurrets_P47, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("P47_By_2"), Scr_Wait, Scr_HashName ("stop firing"), the script interface's Scr_QueueNotify, Scr_WaitTill, Scr_Wait (notify hashes 0xFFFFFFFF, 0xD92E4532, 0x40000000, 0x41200000); threads of BroScr_PlaneTurretsFire; in an SEH frame, its script strings released
void BroLvl_drageeth_EndOn_FindZone_dragons_teeth_Vehicles(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00792D30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00792D36 push 0xFFFFFFFF
    Push(c, 0x369FE1u);  // 00792D38 push 0x369FE1
    Push(c, c.eax);  // 00792D3D push eax
    c.eax = R32(0x9220D8u);  // 00792D3E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00792D43 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 00792D4A sub esp, 0xA4
    ua = c.eax;
    Push(c, c.ebx);  // 00792D52 push ebx
    Push(c, c.esi);  // 00792D53 push esi
    Push(c, c.edi);  // 00792D54 push edi
    if (ua != 0) {  // 00792D55 jz 0x00792D5C
        c.eax = c.eax + 0x4u;  // 00792D57 add eax, 0x04
        goto loc_00792D5E;  // 00792D5A jmp 0x00792D5E
    }
    c.eax = 0u;  // 00792D5C xor eax, eax
loc_00792D5E:
    c.eax = R32(c.eax);  // 00792D5E mov eax, [eax]
    Push(c, 0xD92E4532u);  // 00792D60 push 0xD92E4532
    Push(c, c.eax);  // 00792D65 push eax
    CallAt(c, R32(0x922188u), 0x00792D6C);  // 00792D66 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00792D6C add esp, 0x08
    Push(c, 0x822514u);  // 00792D6F push 0x822514
    c.ecx = c.esp + 0x10u;  // 00792D74 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00792D7D);  // 00792D78 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00792D7D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00792D81 push eax
    W32(c.esp + 0xBCu, 0x0u);  // 00792D82 mov dword ptr [esp+0xBC], 0x00
    CallAt(c, R32(0x922494u), 0x00792D93);  // 00792D8D call [0x00922494]
    c.ecx = R32(0x9220D8u);  // 00792D93 mov ecx, [0x009220D8]
    W32(c.ecx + 0x864u, c.eax);  // 00792D99 mov [ecx+0x864], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 00792D9F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00792DA2 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00792DA5 lea ecx, [esp+0x0C]
    W32(c.esp + 0xB8u, c.edi);  // 00792DA9 mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00792DB5);  // 00792DB0 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 00792DB5 mov ecx, [0x009220D8]
    Push(c, 0x822514u);  // 00792DBB push 0x822514
    c.ecx = c.ecx + 0x480u;  // 00792DC0 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x00792DCB);  // 00792DC6 call 0x0011DD20
    c.ebx = 0x1u;  // 00792DCB mov ebx, 0x01
loc_00792DD0:
    c.eax = R32(0x9220D8u);  // 00792DD0 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x934u);  // 00792DD5 mov ecx, [eax+0x934]
    ua = c.ecx;
    Push(c, 0x82DDA8u);  // 00792DDD push 0x82DDA8
    if (ua != 0) goto loc_007930A9;  // 00792DE2 jnz 0x007930A9
    c.ecx = c.esp + 0x20u;  // 00792DE8 lea ecx, [esp+0x20]
    W32(c.eax + 0x934u, c.ebx);  // 00792DEC mov [eax+0x934], ebx
    CallAt(c, 0x0011EB50, 0x00792DF7);  // 00792DF2 call 0x0011EB50
    Push(c, 0x822504u);  // 00792DF7 push 0x822504
    c.ecx = c.esp + 0x28u;  // 00792DFC lea ecx, [esp+0x28]
    W32(c.esp + 0xBCu, c.ebx);  // 00792E00 mov [esp+0xBC], ebx
    CallAt(c, 0x0011EB50, 0x00792E0C);  // 00792E07 call 0x0011EB50
    Push(c, 0x0u);  // 00792E0C push 0x00
    Push(c, 0x0u);  // 00792E0E push 0x00
    c.edx = c.esp + 0x24u;  // 00792E10 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00792E14 push edx
    c.eax = c.esp + 0x30u;  // 00792E15 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00792E19 push eax
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 00792E1A mov byte ptr [esp+0xC8], 0x02
    CallAt(c, R32(0x9221D0u), 0x00792E28);  // 00792E22 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00792E28 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00792E2B lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.eax);  // 00792E2F mov [esp+0x0C], eax
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 00792E33 mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x0011D640, 0x00792E3F);  // 00792E3A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00792E3F lea ecx, [esp+0x1C]
    W32(c.esp + 0xB8u, c.edi);  // 00792E43 mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00792E4F);  // 00792E4A call 0x0011D640
    Push(c, 0x7F82B4u);  // 00792E4F push 0x7F82B4
    c.ecx = c.esp + 0x3Cu;  // 00792E54 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00792E5D);  // 00792E58 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 00792E5D push 0x7F82B4
    c.ecx = c.esp + 0x48u;  // 00792E62 lea ecx, [esp+0x48]
    W32(c.esp + 0xBCu, 0x3u);  // 00792E66 mov dword ptr [esp+0xBC], 0x03
    CallAt(c, 0x0011EB50, 0x00792E76);  // 00792E71 call 0x0011EB50
    Push(c, 0x7F82ACu);  // 00792E76 push 0x7F82AC
    c.ecx = c.esp + 0x24u;  // 00792E7B lea ecx, [esp+0x24]
    W8(c.esp + 0xBCu, uint8_t(0x4u));  // 00792E7F mov byte ptr [esp+0xBC], 0x04
    CallAt(c, 0x0011EB50, 0x00792E8C);  // 00792E87 call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 00792E8C mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00792E90 push ecx
    c.edx = c.esp + 0x9Cu;  // 00792E91 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 00792E98 push edx
    W8(c.esp + 0xC0u, uint8_t(0x5u));  // 00792E99 mov byte ptr [esp+0xC0], 0x05
    CallAt(c, R32(0x922AF8u), 0x00792EA7);  // 00792EA1 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00792EA7 mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 00792EA9 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 00792EAD mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 00792EB0 mov ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.edx);  // 00792EB4 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 00792EB8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00792EBB push ecx
    c.edx = c.esp + 0x8Cu;  // 00792EBC lea edx, [esp+0x8C]
    Push(c, c.edx);  // 00792EC3 push edx
    W32(c.esp + 0x78u, c.eax);  // 00792EC4 mov [esp+0x78], eax
    CallAt(c, R32(0x922AF0u), 0x00792ECE);  // 00792EC8 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00792ECE mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 00792ED0 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 00792ED4 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 00792ED7 mov ecx, [0x009220D8]
    W32(c.esp + 0x68u, c.edx);  // 00792EDD mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 00792EE1 mov eax, [eax+0x08]
    W32(c.esp + 0x6Cu, c.eax);  // 00792EE4 mov [esp+0x6C], eax
    c.eax = R32(c.ecx + 0x864u);  // 00792EE8 mov eax, [ecx+0x864]
    Push(c, c.eax);  // 00792EEE push eax
    c.edx = c.esp + 0x74u;  // 00792EEF lea edx, [esp+0x74]
    Push(c, c.edx);  // 00792EF3 push edx
    c.eax = c.esp + 0x6Cu;  // 00792EF4 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00792EF8 push eax
    c.ecx = c.esp + 0x54u;  // 00792EF9 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00792EFD push ecx
    c.edx = c.esp + 0x64u;  // 00792EFE lea edx, [esp+0x64]
    Push(c, c.edx);  // 00792F02 push edx
    c.eax = c.esp + 0x44u;  // 00792F03 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00792F07 push eax
    CallAt(c, R32(0x9222FCu), 0x00792F0E);  // 00792F08 call [0x009222FC]
    c.ecx = R32(0x9220D8u);  // 00792F0E mov ecx, [0x009220D8]
    W32(c.ecx + 0x858u, c.eax);  // 00792F14 mov [ecx+0x858], eax
    c.esp = c.esp + 0x28u;  // 00792F1A add esp, 0x28
    W8(c.esp + 0xB8u, uint8_t(0x4u));  // 00792F1D mov byte ptr [esp+0xB8], 0x04
    c.ecx = c.esp + 0x20u;  // 00792F25 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x00792F2E);  // 00792F29 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00792F2E lea ecx, [esp+0x44]
    W8(c.esp + 0xB8u, uint8_t(0x3u));  // 00792F32 mov byte ptr [esp+0xB8], 0x03
    CallAt(c, 0x0011D640, 0x00792F3F);  // 00792F3A call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00792F3F lea ecx, [esp+0x38]
    W32(c.esp + 0xB8u, c.edi);  // 00792F43 mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00792F4F);  // 00792F4A call 0x0011D640
    Push(c, c.ecx);  // 00792F4F push ecx
    c.eax = c.esp;  // 00792F50 mov eax, esp
    W32(c.eax, 0x0u);  // 00792F52 mov dword ptr [eax], 0x00
    c.edx = R32(0x9220D8u);  // 00792F58 mov edx, [0x009220D8]
    W32(c.esp + 0x14u, c.esp);  // 00792F5E mov [esp+0x14], esp
    Push(c, c.ecx);  // 00792F62 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 00792F63 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 00792F69 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00792F6B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00792F6F mov [eax], ecx
    CallAt(c, 0x00155E50, 0x00792F76);  // 00792F71 call 0x00155E50
    c.edx = R32(0x9220D8u);  // 00792F76 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00792F7C mov eax, [edx+0x858]
    c.ecx = c.esp + 0x14u;  // 00792F82 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00792F86 push ecx
    Push(c, c.eax);  // 00792F87 push eax
    CallAt(c, R32(0x92287Cu), 0x00792F8E);  // 00792F88 call [0x0092287C]
    c.edx = R32(0x9220D8u);  // 00792F8E mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00792F94 mov eax, [edx+0x858]
    Push(c, c.eax);  // 00792F9A push eax
    CallAt(c, R32(0x922880u), 0x00792FA1);  // 00792F9B call [0x00922880]
    c.eax = R32(0x9220D8u);  // 00792FA1 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x858u);  // 00792FA6 mov esi, [eax+0x858]
    Push(c, 0xCu);  // 00792FAC push 0x0C
    CallAt(c, R32(0x922928u), 0x00792FB4);  // 00792FAE call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00792FB4 add esp, 0x18
    if (c.eax != 0) {  // 00792FB9 jz 0x00792FCD
        W32(c.eax, 0x7F5BA0u);  // 00792FBB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78FC50u);  // 00792FC1 mov dword ptr [eax+0x04], 0x78FC50
        W32(c.eax + 0x8u, c.esi);  // 00792FC8 mov [eax+0x08], esi
        goto loc_00792FCF;  // 00792FCB jmp 0x00792FCF
    }
    c.eax = 0u;  // 00792FCD xor eax, eax
loc_00792FCF:
    Push(c, 0x0u);  // 00792FCF push 0x00
    Push(c, c.eax);  // 00792FD1 push eax
    Push(c, c.esi);  // 00792FD2 push esi
    Push(c, 0x0u);  // 00792FD3 push 0x00
    Push(c, 0x0u);  // 00792FD5 push 0x00
    Push(c, 0x0u);  // 00792FD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00792FDF);  // 00792FD9 call [0x0092216C]
    Push(c, 0x40000000u);  // 00792FDF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00792FE9);  // 00792FE4 call 0x0011E4F0
    c.ecx = R32(0x9220D8u);  // 00792FE9 mov ecx, [0x009220D8]
    c.esi = R32(c.ecx + 0x858u);  // 00792FEF mov esi, [ecx+0x858]
    Push(c, 0x10u);  // 00792FF5 push 0x10
    CallAt(c, R32(0x922928u), 0x00792FFD);  // 00792FF7 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00792FFD add esp, 0x20
    if (c.eax != 0) {  // 00793002 jz 0x00793019
        W32(c.eax, 0x7F4ADCu);  // 00793004 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x132280u);  // 0079300A mov dword ptr [eax+0x04], 0x132280
        W32(c.eax + 0x8u, c.esi);  // 00793011 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00793014 mov byte ptr [eax+0x0C], bl
        goto loc_0079301B;  // 00793017 jmp 0x0079301B
    }
    c.eax = 0u;  // 00793019 xor eax, eax
loc_0079301B:
    Push(c, 0x0u);  // 0079301B push 0x00
    Push(c, c.eax);  // 0079301D push eax
    Push(c, c.esi);  // 0079301E push esi
    Push(c, 0x0u);  // 0079301F push 0x00
    Push(c, 0x0u);  // 00793021 push 0x00
    Push(c, 0x0u);  // 00793023 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079302B);  // 00793025 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0079302B add esp, 0x18
    Push(c, 0x8141C0u);  // 0079302E push 0x8141C0
    c.ecx = c.esp + 0x38u;  // 00793033 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0079303C);  // 00793037 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079303C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00793042 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 00793048 push 0x00
    Push(c, 0x0u);  // 0079304A push 0x00
    Push(c, 0x0u);  // 0079304C push 0x00
    c.ecx = c.esp + 0x40u;  // 0079304E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00793052 push ecx
    Push(c, c.eax);  // 00793053 push eax
    W32(c.esp + 0xCCu, 0x6u);  // 00793054 mov dword ptr [esp+0xCC], 0x06
    CallAt(c, R32(0x9221DCu), 0x00793065);  // 0079305F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00793065 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 00793068 lea ecx, [esp+0x34]
    W32(c.esp + 0xB8u, c.edi);  // 0079306C mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00793078);  // 00793073 call 0x0011D640
    Push(c, 0x40000000u);  // 00793078 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00793082);  // 0079307D call 0x0011E4F0
    c.edx = R32(0x9220D8u);  // 00793082 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00793088 mov eax, [edx+0x858]
    Push(c, c.eax);  // 0079308E push eax
    CallAt(c, R32(0x922214u), 0x00793095);  // 0079308F call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00793095 add esp, 0x08
    if (c.eax == 0) goto loc_00793396;  // 0079309A jz 0x00793396
    c.ecx = c.esp + 0x78u;  // 007930A0 lea ecx, [esp+0x78]
    goto loc_00793370;  // 007930A4 jmp 0x00793370
loc_007930A9:
    c.ecx = c.esp + 0x44u;  // 007930A9 lea ecx, [esp+0x44]
    W32(c.eax + 0x934u, 0x0u);  // 007930AD mov dword ptr [eax+0x934], 0x00
    CallAt(c, 0x0011EB50, 0x007930BC);  // 007930B7 call 0x0011EB50
    Push(c, 0x8224F4u);  // 007930BC push 0x8224F4
    c.ecx = c.esp + 0x34u;  // 007930C1 lea ecx, [esp+0x34]
    W32(c.esp + 0xBCu, 0x7u);  // 007930C5 mov dword ptr [esp+0xBC], 0x07
    CallAt(c, 0x0011EB50, 0x007930D5);  // 007930D0 call 0x0011EB50
    Push(c, 0x0u);  // 007930D5 push 0x00
    Push(c, 0x0u);  // 007930D7 push 0x00
    c.edx = c.esp + 0x48u;  // 007930D9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 007930DD push edx
    c.eax = c.esp + 0x3Cu;  // 007930DE lea eax, [esp+0x3C]
    Push(c, c.eax);  // 007930E2 push eax
    W8(c.esp + 0xC8u, uint8_t(0x8u));  // 007930E3 mov byte ptr [esp+0xC8], 0x08
    CallAt(c, R32(0x9221D0u), 0x007930F1);  // 007930EB call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007930F1 add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 007930F4 lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.eax);  // 007930F8 mov [esp+0x14], eax
    W8(c.esp + 0xB8u, uint8_t(0x7u));  // 007930FC mov byte ptr [esp+0xB8], 0x07
    CallAt(c, 0x0011D640, 0x00793109);  // 00793104 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00793109 lea ecx, [esp+0x40]
    W32(c.esp + 0xB8u, c.edi);  // 0079310D mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00793119);  // 00793114 call 0x0011D640
    Push(c, 0x7F82B4u);  // 00793119 push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 0079311E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00793127);  // 00793122 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 00793127 push 0x7F82B4
    c.ecx = c.esp + 0x30u;  // 0079312C lea ecx, [esp+0x30]
    W32(c.esp + 0xBCu, 0x9u);  // 00793130 mov dword ptr [esp+0xBC], 0x09
    CallAt(c, 0x0011EB50, 0x00793140);  // 0079313B call 0x0011EB50
    Push(c, 0x7F82ACu);  // 00793140 push 0x7F82AC
    c.ecx = c.esp + 0x2Cu;  // 00793145 lea ecx, [esp+0x2C]
    W8(c.esp + 0xBCu, uint8_t(0xAu));  // 00793149 mov byte ptr [esp+0xBC], 0x0A
    CallAt(c, 0x0011EB50, 0x00793156);  // 00793151 call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 00793156 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079315A push ecx
    c.edx = c.esp + 0x90u;  // 0079315B lea edx, [esp+0x90]
    Push(c, c.edx);  // 00793162 push edx
    W8(c.esp + 0xC0u, uint8_t(0xBu));  // 00793163 mov byte ptr [esp+0xC0], 0x0B
    CallAt(c, R32(0x922AF8u), 0x00793171);  // 0079316B call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00793171 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 00793173 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 00793177 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0079317A mov ecx, [esp+0x1C]
    W32(c.esp + 0x78u, c.edx);  // 0079317E mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 00793182 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00793185 push ecx
    c.edx = c.esp + 0xB0u;  // 00793186 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 0079318D push edx
    W32(c.esp + 0x84u, c.eax);  // 0079318E mov [esp+0x84], eax
    CallAt(c, R32(0x922AF0u), 0x0079319B);  // 00793195 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0079319B mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0079319D mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 007931A1 mov edx, [eax+0x04]
    c.ecx = R32(0x9220D8u);  // 007931A4 mov ecx, [0x009220D8]
    W32(c.esp + 0x5Cu, c.edx);  // 007931AA mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 007931AE mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 007931B1 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x864u);  // 007931B5 mov eax, [ecx+0x864]
    Push(c, c.eax);  // 007931BB push eax
    c.edx = c.esp + 0x80u;  // 007931BC lea edx, [esp+0x80]
    Push(c, c.edx);  // 007931C3 push edx
    c.eax = c.esp + 0x60u;  // 007931C4 lea eax, [esp+0x60]
    Push(c, c.eax);  // 007931C8 push eax
    c.ecx = c.esp + 0x34u;  // 007931C9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 007931CD push ecx
    c.edx = c.esp + 0x4Cu;  // 007931CE lea edx, [esp+0x4C]
    Push(c, c.edx);  // 007931D2 push edx
    c.eax = c.esp + 0x4Cu;  // 007931D3 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 007931D7 push eax
    CallAt(c, R32(0x9222FCu), 0x007931DE);  // 007931D8 call [0x009222FC]
    c.ecx = R32(0x9220D8u);  // 007931DE mov ecx, [0x009220D8]
    W32(c.ecx + 0x858u, c.eax);  // 007931E4 mov [ecx+0x858], eax
    c.esp = c.esp + 0x28u;  // 007931EA add esp, 0x28
    W8(c.esp + 0xB8u, uint8_t(0xAu));  // 007931ED mov byte ptr [esp+0xB8], 0x0A
    c.ecx = c.esp + 0x28u;  // 007931F5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x007931FE);  // 007931F9 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 007931FE lea ecx, [esp+0x2C]
    W8(c.esp + 0xB8u, uint8_t(0x9u));  // 00793202 mov byte ptr [esp+0xB8], 0x09
    CallAt(c, 0x0011D640, 0x0079320F);  // 0079320A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0079320F lea ecx, [esp+0x18]
    W32(c.esp + 0xB8u, c.edi);  // 00793213 mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x0079321F);  // 0079321A call 0x0011D640
    Push(c, c.ecx);  // 0079321F push ecx
    c.eax = c.esp;  // 00793220 mov eax, esp
    W32(c.eax, 0x0u);  // 00793222 mov dword ptr [eax], 0x00
    c.edx = R32(0x9220D8u);  // 00793228 mov edx, [0x009220D8]
    W32(c.esp + 0x14u, c.esp);  // 0079322E mov [esp+0x14], esp
    Push(c, c.ecx);  // 00793232 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 00793233 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 00793239 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079323B mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079323F mov [eax], ecx
    CallAt(c, 0x00155E50, 0x00793246);  // 00793241 call 0x00155E50
    c.edx = R32(0x9220D8u);  // 00793246 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 0079324C mov eax, [edx+0x858]
    c.ecx = c.esp + 0x1Cu;  // 00793252 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00793256 push ecx
    Push(c, c.eax);  // 00793257 push eax
    CallAt(c, R32(0x92287Cu), 0x0079325E);  // 00793258 call [0x0092287C]
    c.edx = R32(0x9220D8u);  // 0079325E mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00793264 mov eax, [edx+0x858]
    Push(c, c.eax);  // 0079326A push eax
    CallAt(c, R32(0x922880u), 0x00793271);  // 0079326B call [0x00922880]
    c.eax = R32(0x9220D8u);  // 00793271 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x858u);  // 00793276 mov esi, [eax+0x858]
    Push(c, 0xCu);  // 0079327C push 0x0C
    CallAt(c, R32(0x922928u), 0x00793284);  // 0079327E call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00793284 add esp, 0x18
    if (c.eax != 0) {  // 00793289 jz 0x0079329D
        W32(c.eax, 0x7F5BA0u);  // 0079328B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x78FC50u);  // 00793291 mov dword ptr [eax+0x04], 0x78FC50
        W32(c.eax + 0x8u, c.esi);  // 00793298 mov [eax+0x08], esi
        goto loc_0079329F;  // 0079329B jmp 0x0079329F
    }
    c.eax = 0u;  // 0079329D xor eax, eax
loc_0079329F:
    Push(c, 0x0u);  // 0079329F push 0x00
    Push(c, c.eax);  // 007932A1 push eax
    Push(c, c.esi);  // 007932A2 push esi
    Push(c, 0x0u);  // 007932A3 push 0x00
    Push(c, 0x0u);  // 007932A5 push 0x00
    Push(c, 0x0u);  // 007932A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007932AF);  // 007932A9 call [0x0092216C]
    Push(c, 0x40000000u);  // 007932AF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007932B9);  // 007932B4 call 0x0011E4F0
    c.ecx = R32(0x9220D8u);  // 007932B9 mov ecx, [0x009220D8]
    c.esi = R32(c.ecx + 0x858u);  // 007932BF mov esi, [ecx+0x858]
    Push(c, 0x10u);  // 007932C5 push 0x10
    CallAt(c, R32(0x922928u), 0x007932CD);  // 007932C7 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 007932CD add esp, 0x20
    if (c.eax != 0) {  // 007932D2 jz 0x007932E9
        W32(c.eax, 0x7F4ADCu);  // 007932D4 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x132280u);  // 007932DA mov dword ptr [eax+0x04], 0x132280
        W32(c.eax + 0x8u, c.esi);  // 007932E1 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 007932E4 mov byte ptr [eax+0x0C], bl
        goto loc_007932EB;  // 007932E7 jmp 0x007932EB
    }
    c.eax = 0u;  // 007932E9 xor eax, eax
loc_007932EB:
    Push(c, 0x0u);  // 007932EB push 0x00
    Push(c, c.eax);  // 007932ED push eax
    Push(c, c.esi);  // 007932EE push esi
    Push(c, 0x0u);  // 007932EF push 0x00
    Push(c, 0x0u);  // 007932F1 push 0x00
    Push(c, 0x0u);  // 007932F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007932FB);  // 007932F5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007932FB add esp, 0x18
    Push(c, 0x814154u);  // 007932FE push 0x814154
    c.ecx = c.esp + 0x40u;  // 00793303 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0079330C);  // 00793307 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079330C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00793312 mov eax, [edx+0x858]
    Push(c, 0x0u);  // 00793318 push 0x00
    Push(c, 0x0u);  // 0079331A push 0x00
    Push(c, 0x0u);  // 0079331C push 0x00
    c.ecx = c.esp + 0x48u;  // 0079331E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00793322 push ecx
    Push(c, c.eax);  // 00793323 push eax
    W32(c.esp + 0xCCu, 0xCu);  // 00793324 mov dword ptr [esp+0xCC], 0x0C
    CallAt(c, R32(0x9221DCu), 0x00793335);  // 0079332F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00793335 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 00793338 lea ecx, [esp+0x3C]
    W32(c.esp + 0xB8u, c.edi);  // 0079333C mov [esp+0xB8], edi
    CallAt(c, 0x0011D640, 0x00793348);  // 00793343 call 0x0011D640
    Push(c, 0x40000000u);  // 00793348 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00793352);  // 0079334D call 0x0011E4F0
    c.edx = R32(0x9220D8u);  // 00793352 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x858u);  // 00793358 mov eax, [edx+0x858]
    Push(c, c.eax);  // 0079335E push eax
    CallAt(c, R32(0x922214u), 0x00793365);  // 0079335F call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00793365 add esp, 0x08
    if (c.eax == 0) goto loc_00793396;  // 0079336A jz 0x00793396
    c.ecx = c.esp + 0x7Cu;  // 0079336C lea ecx, [esp+0x7C]
loc_00793370:
    c.esi = R32(0x9220D8u);  // 00793370 mov esi, [0x009220D8]
    Push(c, 0x819AE4u);  // 00793376 push 0x819AE4
    Push(c, c.ecx);  // 0079337B push ecx
    c.esi = c.esi + 0x858u;  // 0079337C add esi, 0x858
    CallAt(c, 0x0011D890, 0x00793387);  // 00793382 call 0x0011D890
    c.eax = R32(c.eax);  // 00793387 mov eax, [eax]
    c.esi = R32(c.esi);  // 00793389 mov esi, [esi]
    Push(c, c.eax);  // 0079338B push eax
    Push(c, c.esi);  // 0079338C push esi
    CallAt(c, R32(0x9221A4u), 0x00793393);  // 0079338D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00793393 add esp, 0x10
loc_00793396:
    c.edx = R32(0x9220D8u);  // 00793396 mov edx, [0x009220D8]
    c.eax = 0x485DE552u;  // 0079339C mov eax, 0x485DE552
    Push(c, c.eax);  // 007933A1 push eax
    Push(c, c.ecx);  // 007933A2 push ecx
    c.ecx = R32(c.edx + 0x858u);  // 007933A3 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 007933A9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007933AB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007933AF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007933B6);  // 007933B1 call 0x0011E570
    Push(c, 0x41200000u);  // 007933B6 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x007933C0);  // 007933BB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 007933C0 add esp, 0x0C
    goto loc_00792DD0;  // 007933C3 jmp 0x00792DD0
}

// BroLvl_drageeth_Spawn_ScrWait_NotifyName_script_origin (00795980): calls the script interface's GScr_Spawn ("script_origin") (6 times), ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, BroLvl_drageeth_GetEntArrayFirst ("pillboxfence"), the script interface's GScr_ConnectPaths, BroScr_Exploder, BroScr_PutGunInHand, ScrWait_NotifyName ("Mortar"), the script interface's GScr_PlaySound ("artillery_snow"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake; in an SEH frame, its script strings released
void BroLvl_drageeth_Spawn_ScrWait_NotifyName_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00795980 push 0xFFFFFFFF
    Push(c, 0x36A354u);  // 00795982 push 0x36A354
    c.eax = R32(c.fs_base);  // 00795987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079598D push eax
    W32(c.fs_base, c.esp);  // 0079598E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00795995 sub esp, 0x40
    Push(c, c.ebx);  // 00795998 push ebx
    Push(c, c.ebp);  // 00795999 push ebp
    Push(c, c.esi);  // 0079599A push esi
    Push(c, c.edi);  // 0079599B push edi
    Push(c, 0x83AB88u);  // 0079599C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 007959A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007959AA);  // 007959A5 call 0x0011EB50
    LoadSS(c, 0, R32(0x82266Cu));  // 007959AA movss xmm0, dword ptr [0x0082266C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007959B2 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x822668u));  // 007959B8 movss xmm0, dword ptr [0x00822668]
    Push(c, 0x0u);  // 007959C0 push 0x00
    c.eax = c.esp + 0x24u;  // 007959C2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 007959C6 push eax
    c.ecx = c.esp + 0x18u;  // 007959C7 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007959CB movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x822664u));  // 007959D1 movss xmm0, dword ptr [0x00822664]
    Push(c, c.ecx);  // 007959D9 push ecx
    W32(c.esp + 0x64u, 0x0u);  // 007959DA mov dword ptr [esp+0x64], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007959E2 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x007959EE);  // 007959E8 call [0x009222F0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 007959EE or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 007959F1 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007959F4 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 007959F8 mov edi, eax
    W32(c.esp + 0x58u, c.esi);  // 007959FA mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795A03);  // 007959FE call 0x0011D640
    Push(c, 0x83AB88u);  // 00795A03 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00795A08 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795A11);  // 00795A0C call 0x0011EB50
    LoadSS(c, 0, R32(0x822660u));  // 00795A11 movss xmm0, dword ptr [0x00822660]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00795A19 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x82265Cu));  // 00795A1F movss xmm0, dword ptr [0x0082265C]
    Push(c, 0x0u);  // 00795A27 push 0x00
    c.edx = c.esp + 0x24u;  // 00795A29 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00795A2D push edx
    c.eax = c.esp + 0x18u;  // 00795A2E lea eax, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00795A32 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x822658u));  // 00795A38 movss xmm0, dword ptr [0x00822658]
    Push(c, c.eax);  // 00795A40 push eax
    W32(c.esp + 0x64u, 0x1u);  // 00795A41 mov dword ptr [esp+0x64], 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00795A49 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00795A55);  // 00795A4F call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00795A55 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00795A58 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00795A5C mov ebx, eax
    W32(c.esp + 0x58u, c.esi);  // 00795A5E mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795A67);  // 00795A62 call 0x0011D640
    Push(c, 0x83AB88u);  // 00795A67 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00795A6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795A75);  // 00795A70 call 0x0011EB50
    LoadSS(c, 0, R32(0x822654u));  // 00795A75 movss xmm0, dword ptr [0x00822654]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00795A7D movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x822650u));  // 00795A83 movss xmm0, dword ptr [0x00822650]
    Push(c, 0x0u);  // 00795A8B push 0x00
    c.ecx = c.esp + 0x24u;  // 00795A8D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00795A91 push ecx
    c.edx = c.esp + 0x18u;  // 00795A92 lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00795A96 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x82264Cu));  // 00795A9C movss xmm0, dword ptr [0x0082264C]
    Push(c, c.edx);  // 00795AA4 push edx
    W32(c.esp + 0x64u, 0x2u);  // 00795AA5 mov dword ptr [esp+0x64], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00795AAD movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00795AB9);  // 00795AB3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00795AB9 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00795ABC lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00795AC0 mov ebp, eax
    W32(c.esp + 0x58u, c.esi);  // 00795AC2 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795ACB);  // 00795AC6 call 0x0011D640
    Push(c, 0x83AB88u);  // 00795ACB push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00795AD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795AD9);  // 00795AD4 call 0x0011EB50
    LoadSS(c, 0, R32(0x822648u));  // 00795AD9 movss xmm0, dword ptr [0x00822648]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00795AE1 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x822644u));  // 00795AE7 movss xmm0, dword ptr [0x00822644]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00795AEF movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x82264Cu));  // 00795AF5 movss xmm0, dword ptr [0x0082264C]
    W32(c.esp + 0x58u, 0x3u);  // 00795AFD mov dword ptr [esp+0x58], 0x03
    Push(c, 0x0u);  // 00795B05 push 0x00
    c.eax = c.esp + 0x24u;  // 00795B07 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00795B0B push eax
    c.ecx = c.esp + 0x18u;  // 00795B0C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00795B10 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00795B11 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00795B1D);  // 00795B17 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00795B1D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00795B20 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00795B24 mov [esp+0x14], eax
    W32(c.esp + 0x58u, c.esi);  // 00795B28 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795B31);  // 00795B2C call 0x0011D640
    Push(c, 0x83AB88u);  // 00795B31 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00795B36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795B3F);  // 00795B3A call 0x0011EB50
    LoadSS(c, 0, R32(0x822640u));  // 00795B3F movss xmm0, dword ptr [0x00822640]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00795B47 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x82263Cu));  // 00795B4D movss xmm0, dword ptr [0x0082263C]
    Push(c, 0x0u);  // 00795B55 push 0x00
    c.edx = c.esp + 0x24u;  // 00795B57 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00795B5B push edx
    c.eax = c.esp + 0x18u;  // 00795B5C lea eax, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00795B60 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x822638u));  // 00795B66 movss xmm0, dword ptr [0x00822638]
    Push(c, c.eax);  // 00795B6E push eax
    W32(c.esp + 0x64u, 0x4u);  // 00795B6F mov dword ptr [esp+0x64], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00795B77 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00795B83);  // 00795B7D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00795B83 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00795B86 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00795B8A mov [esp+0x18], eax
    W32(c.esp + 0x58u, c.esi);  // 00795B8E mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795B97);  // 00795B92 call 0x0011D640
    Push(c, 0x83AB88u);  // 00795B97 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00795B9C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795BA5);  // 00795BA0 call 0x0011EB50
    LoadSS(c, 0, R32(0x822634u));  // 00795BA5 movss xmm0, dword ptr [0x00822634]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00795BAD movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x822630u));  // 00795BB3 movss xmm0, dword ptr [0x00822630]
    Push(c, 0x0u);  // 00795BBB push 0x00
    c.ecx = c.esp + 0x24u;  // 00795BBD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00795BC1 push ecx
    c.edx = c.esp + 0x18u;  // 00795BC2 lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00795BC6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8086ACu));  // 00795BCC movss xmm0, dword ptr [0x008086AC]
    Push(c, c.edx);  // 00795BD4 push edx
    W32(c.esp + 0x64u, 0x5u);  // 00795BD5 mov dword ptr [esp+0x64], 0x05
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00795BDD movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00795BE9);  // 00795BE3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00795BE9 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00795BEC lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00795BF0 mov [esp+0x1C], eax
    W32(c.esp + 0x58u, c.esi);  // 00795BF4 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795BFD);  // 00795BF8 call 0x0011D640
    Push(c, 0x822628u);  // 00795BFD push 0x822628
    Push(c, c.ecx);  // 00795C02 push ecx
    c.ecx = R32(0x9220D8u);  // 00795C03 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 00795C09 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00795C0F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00795C11 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00795C15 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00795C1C);  // 00795C17 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795C1C add esp, 0x08
    Push(c, 0x821284u);  // 00795C1F push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795C24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795C2D);  // 00795C28 call 0x0011EB50
    Push(c, 0x0u);  // 00795C2D push 0x00
    Push(c, 0x0u);  // 00795C2F push 0x00
    Push(c, 0x0u);  // 00795C31 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00795C33 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00795C37 push eax
    Push(c, c.edi);  // 00795C38 push edi
    W32(c.esp + 0x6Cu, 0x6u);  // 00795C39 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221DCu), 0x00795C47);  // 00795C41 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795C47 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795C4A lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795C4E mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795C57);  // 00795C52 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00795C57 lea ecx, [esp+0x38]
    Push(c, c.edi);  // 00795C5B push edi
    Push(c, c.ecx);  // 00795C5C push ecx
    CallAt(c, R32(0x922B20u), 0x00795C63);  // 00795C5D call [0x00922B20]
    c.edx = R32(c.eax);  // 00795C63 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00795C65 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00795C69 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00795C6C mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00795C70 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00795C73 push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00795C78 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00795C7C push eax
    Push(c, 0x40200000u);  // 00795C7D push 0x40200000
    Push(c, 0x3E99999Au);  // 00795C82 push 0x3E99999A
    W32(c.esp + 0x40u, c.edx);  // 00795C87 mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x00795C91);  // 00795C8B call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00795C91 add esp, 0x18
    Push(c, 0x822628u);  // 00795C94 push 0x822628
    Push(c, c.ecx);  // 00795C99 push ecx
    c.ecx = R32(0x9220D8u);  // 00795C9A mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 00795CA0 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00795CA6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00795CA8 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00795CAC mov [eax], edx
    CallAt(c, 0x0011E750, 0x00795CB3);  // 00795CAE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795CB3 add esp, 0x08
    Push(c, 0x821284u);  // 00795CB6 push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795CBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795CC4);  // 00795CBF call 0x0011EB50
    Push(c, 0x0u);  // 00795CC4 push 0x00
    Push(c, 0x0u);  // 00795CC6 push 0x00
    Push(c, 0x0u);  // 00795CC8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00795CCA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00795CCE push eax
    Push(c, c.ebx);  // 00795CCF push ebx
    W32(c.esp + 0x6Cu, 0x7u);  // 00795CD0 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221DCu), 0x00795CDE);  // 00795CD8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795CDE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795CE1 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795CE5 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795CEE);  // 00795CE9 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00795CEE lea ecx, [esp+0x38]
    Push(c, c.ebx);  // 00795CF2 push ebx
    Push(c, c.ecx);  // 00795CF3 push ecx
    CallAt(c, R32(0x922B20u), 0x00795CFA);  // 00795CF4 call [0x00922B20]
    c.edx = R32(c.eax);  // 00795CFA mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00795CFC mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00795D00 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00795D03 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00795D07 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00795D0A push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00795D0F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00795D13 push eax
    Push(c, 0x40200000u);  // 00795D14 push 0x40200000
    Push(c, 0x3E99999Au);  // 00795D19 push 0x3E99999A
    W32(c.esp + 0x40u, c.edx);  // 00795D1E mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x00795D28);  // 00795D22 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00795D28 add esp, 0x18
    Push(c, 0x822628u);  // 00795D2B push 0x822628
    Push(c, c.ecx);  // 00795D30 push ecx
    c.ecx = R32(0x9220D8u);  // 00795D31 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 00795D37 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00795D3D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00795D3F mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00795D43 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00795D4A);  // 00795D45 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795D4A add esp, 0x08
    Push(c, 0x821284u);  // 00795D4D push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795D52 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795D5B);  // 00795D56 call 0x0011EB50
    Push(c, 0x0u);  // 00795D5B push 0x00
    Push(c, 0x0u);  // 00795D5D push 0x00
    Push(c, 0x0u);  // 00795D5F push 0x00
    c.eax = c.esp + 0x1Cu;  // 00795D61 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00795D65 push eax
    Push(c, c.ebp);  // 00795D66 push ebp
    W32(c.esp + 0x6Cu, 0x8u);  // 00795D67 mov dword ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221DCu), 0x00795D75);  // 00795D6F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795D75 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795D78 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795D7C mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795D85);  // 00795D80 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00795D85 lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 00795D89 push ebp
    Push(c, c.ecx);  // 00795D8A push ecx
    CallAt(c, R32(0x922B20u), 0x00795D91);  // 00795D8B call [0x00922B20]
    c.edx = R32(c.eax);  // 00795D91 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00795D93 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00795D97 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00795D9A mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00795D9E mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00795DA1 push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00795DA6 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00795DAA push eax
    Push(c, 0x40200000u);  // 00795DAB push 0x40200000
    Push(c, 0x3E99999Au);  // 00795DB0 push 0x3E99999A
    W32(c.esp + 0x40u, c.edx);  // 00795DB5 mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x00795DBF);  // 00795DB9 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00795DBF add esp, 0x18
    Push(c, 0x822628u);  // 00795DC2 push 0x822628
    Push(c, c.ecx);  // 00795DC7 push ecx
    c.ecx = R32(0x9220D8u);  // 00795DC8 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 00795DCE mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00795DD4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00795DD6 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00795DDA mov [eax], edx
    CallAt(c, 0x0011E750, 0x00795DE1);  // 00795DDC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795DE1 add esp, 0x08
    Push(c, 0x821284u);  // 00795DE4 push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795DE9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795DF2);  // 00795DED call 0x0011EB50
    c.edi = R32(c.esp + 0x14u);  // 00795DF2 mov edi, [esp+0x14]
    Push(c, 0x0u);  // 00795DF6 push 0x00
    Push(c, 0x0u);  // 00795DF8 push 0x00
    Push(c, 0x0u);  // 00795DFA push 0x00
    c.eax = c.esp + 0x1Cu;  // 00795DFC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00795E00 push eax
    Push(c, c.edi);  // 00795E01 push edi
    W32(c.esp + 0x6Cu, 0x9u);  // 00795E02 mov dword ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221DCu), 0x00795E10);  // 00795E0A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795E10 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795E13 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795E17 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795E20);  // 00795E1B call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00795E20 lea ecx, [esp+0x38]
    Push(c, c.edi);  // 00795E24 push edi
    Push(c, c.ecx);  // 00795E25 push ecx
    CallAt(c, R32(0x922B20u), 0x00795E2C);  // 00795E26 call [0x00922B20]
    c.edx = R32(c.eax);  // 00795E2C mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00795E2E mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00795E32 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00795E35 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00795E39 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00795E3C push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00795E41 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00795E45 push eax
    Push(c, 0x40200000u);  // 00795E46 push 0x40200000
    Push(c, 0x3E99999Au);  // 00795E4B push 0x3E99999A
    W32(c.esp + 0x40u, c.edx);  // 00795E50 mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x00795E5A);  // 00795E54 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 00795E5A add esp, 0x18
    Push(c, 0x822628u);  // 00795E5D push 0x822628
    Push(c, c.ecx);  // 00795E62 push ecx
    c.ecx = R32(0x9220D8u);  // 00795E63 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x854u);  // 00795E69 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 00795E6F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00795E71 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00795E75 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00795E7C);  // 00795E77 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795E7C add esp, 0x08
    Push(c, 0x821284u);  // 00795E7F push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795E84 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795E8D);  // 00795E88 call 0x0011EB50
    Push(c, 0x0u);  // 00795E8D push 0x00
    Push(c, 0x0u);  // 00795E8F push 0x00
    W32(c.esp + 0x60u, 0xAu);  // 00795E91 mov dword ptr [esp+0x60], 0x0A
    Push(c, 0x0u);  // 00795E99 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00795E9B lea eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x24u);  // 00795E9F mov edi, [esp+0x24]
    Push(c, c.eax);  // 00795EA3 push eax
    Push(c, c.edi);  // 00795EA4 push edi
    CallAt(c, R32(0x9221DCu), 0x00795EAB);  // 00795EA5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795EAB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795EAE lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795EB2 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795EBB);  // 00795EB6 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00795EBB lea ecx, [esp+0x38]
    Push(c, c.edi);  // 00795EBF push edi
    Push(c, c.ecx);  // 00795EC0 push ecx
    CallAt(c, R32(0x922B20u), 0x00795EC7);  // 00795EC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00795EC7 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00795EC9 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00795ECD mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00795ED0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00795ED4 mov edx, [eax+0x08]
    Push(c, 0x44BB8000u);  // 00795ED7 push 0x44BB8000
    c.eax = c.esp + 0x2Cu;  // 00795EDC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00795EE0 push eax
    Push(c, 0x40200000u);  // 00795EE1 push 0x40200000
    Push(c, 0x3E99999Au);  // 00795EE6 push 0x3E99999A
    W32(c.esp + 0x40u, c.edx);  // 00795EEB mov [esp+0x40], edx
    CallAt(c, R32(0x922444u), 0x00795EF5);  // 00795EEF call [0x00922444]
    c.esp = c.esp + 0x14u;  // 00795EF5 add esp, 0x14
    c.ecx = c.esp;  // 00795EF8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00795EFA mov [esp+0x1C], esp
    Push(c, 0x822618u);  // 00795EFE push 0x822618
    CallAt(c, 0x0011EB50, 0x00795F08);  // 00795F03 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00795F08 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00795F0C push ecx
    CallAt(c, 0x007942F0, 0x00795F12);  // 00795F0D call 0x007942F0
    c.edx = R32(c.esp + 0x20u);  // 00795F12 mov edx, [esp+0x20]
    Push(c, c.edx);  // 00795F16 push edx
    CallAt(c, R32(0x922574u), 0x00795F1D);  // 00795F17 call [0x00922574]
    c.eax = R32(0x9220D8u);  // 00795F1D mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 00795F22 add esp, 0x0C
    if (c.eax != 0) {  // 00795F27 jz 0x00795F2E
        c.ecx = c.eax + 0x4u;  // 00795F29 lea ecx, [eax+0x04]
        goto loc_00795F30;  // 00795F2C jmp 0x00795F30
    }
    c.ecx = 0u;  // 00795F2E xor ecx, ecx
loc_00795F30:
    Push(c, c.ecx);  // 00795F30 push ecx
    c.eax = c.esp;  // 00795F31 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00795F33 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00795F37 push ecx
    W32(c.eax, 0x1u);  // 00795F38 mov dword ptr [eax], 0x01
    c.ecx = R32(c.ecx);  // 00795F3E mov ecx, [ecx]
    c.eax = c.esp;  // 00795F40 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00795F42 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00795F46 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x00795F4D);  // 00795F48 call 0x001A9BF0
    c.edx = R32(0x9220D8u);  // 00795F4D mov edx, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00795F53 add esp, 0x08
    c.eax = 0x36B1A5u;  // 00795F56 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00795F5B push eax
    Push(c, c.ecx);  // 00795F5C push ecx
    c.ecx = R32(c.edx + 0x854u);  // 00795F5D mov ecx, [edx+0x854]
    c.eax = c.esp;  // 00795F63 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00795F65 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00795F69 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00795F70);  // 00795F6B call 0x001AD3F0
    c.edx = R32(0x9220D8u);  // 00795F70 mov edx, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00795F76 add esp, 0x08
    Push(c, 0x822628u);  // 00795F79 push 0x822628
    Push(c, c.ecx);  // 00795F7E push ecx
    c.ecx = R32(c.edx + 0x854u);  // 00795F7F mov ecx, [edx+0x854]
    c.eax = c.esp;  // 00795F85 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00795F87 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00795F8B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00795F92);  // 00795F8D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00795F92 add esp, 0x08
    Push(c, 0x821284u);  // 00795F95 push 0x821284
    c.ecx = c.esp + 0x14u;  // 00795F9A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00795FA3);  // 00795F9E call 0x0011EB50
    c.edi = R32(c.esp + 0x1Cu);  // 00795FA3 mov edi, [esp+0x1C]
    Push(c, 0x0u);  // 00795FA7 push 0x00
    Push(c, 0x0u);  // 00795FA9 push 0x00
    Push(c, 0x0u);  // 00795FAB push 0x00
    c.edx = c.esp + 0x1Cu;  // 00795FAD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00795FB1 push edx
    Push(c, c.edi);  // 00795FB2 push edi
    W32(c.esp + 0x6Cu, 0xBu);  // 00795FB3 mov dword ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x00795FC1);  // 00795FBB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00795FC1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00795FC4 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00795FC8 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00795FD1);  // 00795FCC call 0x0011D640
    c.eax = c.esp + 0x44u;  // 00795FD1 lea eax, [esp+0x44]
    Push(c, c.edi);  // 00795FD5 push edi
    Push(c, c.eax);  // 00795FD6 push eax
    CallAt(c, R32(0x922B20u), 0x00795FDD);  // 00795FD7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00795FDD mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00795FDF mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00795FE3 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 00795FE6 push 0x44BB8000
    c.ecx = c.esp + 0x38u;  // 00795FEB lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00795FEF push ecx
    W32(c.esp + 0x40u, c.edx);  // 00795FF0 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00795FF4 mov eax, [eax+0x08]
    Push(c, 0x40200000u);  // 00795FF7 push 0x40200000
    Push(c, 0x3E99999Au);  // 00795FFC push 0x3E99999A
    W32(c.esp + 0x4Cu, c.eax);  // 00796001 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x0079600B);  // 00796005 call [0x00922444]
    c.ecx = R32(c.esp + 0x68u);  // 0079600B mov ecx, [esp+0x68]
    c.esp = c.esp + 0x18u;  // 0079600F add esp, 0x18
    c.edi = Pop(c);  // 00796012 pop edi
    c.esi = Pop(c);  // 00796013 pop esi
    c.ebp = Pop(c);  // 00796014 pop ebp
    W32(c.fs_base, c.ecx);  // 00796015 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079601C pop ebx
    c.esp = c.esp + 0x4Cu;  // 0079601D add esp, 0x4C
    return Ret(c);  // 00796020 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00792D30) { decomp::BroLvl_drageeth_EndOn_FindZone_dragons_teeth_Vehicles(ctx); }
DECOMP_FUNC(00795980) { decomp::BroLvl_drageeth_Spawn_ScrWait_NotifyName_script_origin(ctx); }
