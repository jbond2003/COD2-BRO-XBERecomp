// script / MONS1 mission section, agent 2 round 44: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_Event5Battle2StrafeTrucks (006E7AE0): calls the script interface's GScr_GetEntArray ("artillery_generic", "mons1_dvehicle_mill", "mons1_dvehicle_mill", "event5_battle2_truck1"), the script interface's GScr_GetEntArray ("event5_battle2_truck2"), the script interface's GScr_GetVehicleNode ("targetname", "event5_battle2_planeStrafeTrucks1"), the script interface's ScrVehNode_GetAngles ("p47", "p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrVehNode_GetAngles ("p47", "p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's GScr_SetEntFlag400, the script interface's GScr_PlaySound ("Mons_P47_180_1"), the script interface's GScr_PlaySound ("Mons_P47_180_2"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrEnt_SetTargetname ("event5_battle2_p47_1"), Scr_Wait, the script interface's Ent_ClearFlag400, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrEnt_SetTargetname ("event5_battle2_p47_2"), ScrField_Slot_1CC418A4 ("smk_trail_thick_lg_black_a"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("MON_E05LAC_SMI_Herecomest"), Scr_Wait, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("v_opeltruck_cover_mons_d1"), Scr_Wait, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_SetModel ("v_opeltruck_cover_mons_d1"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3FA66666, 0x40733333, 0x3F000000, 0x3F800000, 0x27F1E6A9); threads of BroScr_P47PlaneCrashMove, BroScr_StukaDropBombsThread, BroScr_PlaneDropBombCall_2, BroLvl_mons1_StukaBombDrop_2; in an SEH frame, its script strings released
void BroLvl_mons1_Event5Battle2StrafeTrucks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006E7AE0 push 0xFFFFFFFF
    Push(c, 0x360BD7u);  // 006E7AE2 push 0x360BD7
    c.eax = R32(c.fs_base);  // 006E7AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E7AED push eax
    W32(c.fs_base, c.esp);  // 006E7AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006E7AF5 sub esp, 0x58
    c.ecx = R32(0x921FDCu);  // 006E7AF8 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 006E7AFE push ebx
    Push(c, c.ebp);  // 006E7AFF push ebp
    Push(c, c.esi);  // 006E7B00 push esi
    Push(c, c.edi);  // 006E7B01 push edi
    Push(c, 0x7F50F0u);  // 006E7B02 push 0x7F50F0
    c.ecx = c.ecx + 0x264u;  // 006E7B07 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x006E7B12);  // 006E7B0D call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006E7B12 mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 006E7B18 push 0x81A20C
    c.ecx = c.ecx + 0x358u;  // 006E7B1D add ecx, 0x358
    CallAt(c, 0x0011DD20, 0x006E7B28);  // 006E7B23 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006E7B28 mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 006E7B2E push 0x81A20C
    c.ecx = c.ecx + 0x480u;  // 006E7B33 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x006E7B3E);  // 006E7B39 call 0x0011DD20
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006E7B3E or ebp, 0xFFFFFFFF
    Push(c, 0x81A570u);  // 006E7B41 push 0x81A570
    c.ecx = c.esp + 0x18u;  // 006E7B46 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebp);  // 006E7B4A mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x006E7B53);  // 006E7B4E call 0x0011EB50
    Push(c, 0x0u);  // 006E7B53 push 0x00
    Push(c, 0x0u);  // 006E7B55 push 0x00
    Push(c, 0x0u);  // 006E7B57 push 0x00
    c.eax = c.esp + 0x20u;  // 006E7B59 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006E7B5D push 0xD786B4C
    Push(c, c.eax);  // 006E7B62 push eax
    W32(c.esp + 0x84u, 0x0u);  // 006E7B63 mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9221C4u), 0x006E7B74);  // 006E7B6E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E7B74 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006E7B77 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006E7B7B mov [esp+0x20], eax
    W32(c.esp + 0x70u, c.ebp);  // 006E7B7F mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7B88);  // 006E7B83 call 0x0011D640
    Push(c, 0x81A5C4u);  // 006E7B88 push 0x81A5C4
    c.ecx = c.esp + 0x18u;  // 006E7B8D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006E7B96);  // 006E7B91 call 0x0011EB50
    Push(c, 0x0u);  // 006E7B96 push 0x00
    Push(c, 0x0u);  // 006E7B98 push 0x00
    Push(c, 0x0u);  // 006E7B9A push 0x00
    c.ecx = c.esp + 0x20u;  // 006E7B9C lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006E7BA0 push 0xD786B4C
    Push(c, c.ecx);  // 006E7BA5 push ecx
    W32(c.esp + 0x84u, 0x1u);  // 006E7BA6 mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x006E7BB7);  // 006E7BB1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E7BB7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006E7BBA lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.eax);  // 006E7BBE mov [esp+0x24], eax
    W32(c.esp + 0x70u, c.ebp);  // 006E7BC2 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7BCB);  // 006E7BC6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006E7BCB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006E7BD0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006E7BD9);  // 006E7BD4 call 0x0011EB50
    c.ebx = 0x2u;  // 006E7BD9 mov ebx, 0x02
    Push(c, 0x81ADA8u);  // 006E7BDE push 0x81ADA8
    c.ecx = c.esp + 0x18u;  // 006E7BE3 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.ebx);  // 006E7BE7 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x006E7BF0);  // 006E7BEB call 0x0011EB50
    Push(c, 0x0u);  // 006E7BF0 push 0x00
    Push(c, 0x0u);  // 006E7BF2 push 0x00
    c.edx = c.esp + 0x20u;  // 006E7BF4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006E7BF8 push edx
    c.eax = c.esp + 0x20u;  // 006E7BF9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006E7BFD push eax
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 006E7BFE mov byte ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221D0u), 0x006E7C0C);  // 006E7C06 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006E7C0C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006E7C0F lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006E7C13 mov [esp+0x10], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006E7C17 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x006E7C20);  // 006E7C1B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E7C20 lea ecx, [esp+0x18]
    W32(c.esp + 0x70u, c.ebp);  // 006E7C24 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7C2D);  // 006E7C28 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006E7C2D push 0x7F82B4
    c.ecx = c.esp + 0x20u;  // 006E7C32 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E7C3B);  // 006E7C36 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006E7C3B push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 006E7C40 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, 0x4u);  // 006E7C44 mov dword ptr [esp+0x74], 0x04
    CallAt(c, 0x0011EB50, 0x006E7C51);  // 006E7C4C call 0x0011EB50
    SetLow8(c.ebx, 0x5u);  // 006E7C51 mov bl, 0x05
    Push(c, 0x7F82ACu);  // 006E7C53 push 0x7F82AC
    c.ecx = c.esp + 0x1Cu;  // 006E7C58 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006E7C5C mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x006E7C65);  // 006E7C60 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 006E7C65 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E7C69 push ecx
    c.edx = c.esp + 0x54u;  // 006E7C6A lea edx, [esp+0x54]
    Push(c, c.edx);  // 006E7C6E push edx
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 006E7C6F mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x922AF8u), 0x006E7C7A);  // 006E7C74 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006E7C7A mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006E7C7C mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E7C80 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 006E7C83 mov ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.edx);  // 006E7C87 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006E7C8B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E7C8E push ecx
    c.edx = c.esp + 0x68u;  // 006E7C8F lea edx, [esp+0x68]
    Push(c, c.edx);  // 006E7C93 push edx
    W32(c.esp + 0x50u, c.eax);  // 006E7C94 mov [esp+0x50], eax
    CallAt(c, R32(0x922AF0u), 0x006E7C9E);  // 006E7C98 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006E7C9E mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 006E7CA0 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E7CA4 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006E7CA7 mov ecx, [0x00921FDC]
    W32(c.esp + 0x58u, c.edx);  // 006E7CAD mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 006E7CB1 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 006E7CB4 mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006E7CB8 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006E7CBE push eax
    c.edx = c.esp + 0x4Cu;  // 006E7CBF lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006E7CC3 push edx
    c.eax = c.esp + 0x5Cu;  // 006E7CC4 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006E7CC8 push eax
    c.ecx = c.esp + 0x38u;  // 006E7CC9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006E7CCD push ecx
    c.edx = c.esp + 0x34u;  // 006E7CCE lea edx, [esp+0x34]
    Push(c, c.edx);  // 006E7CD2 push edx
    c.eax = c.esp + 0x3Cu;  // 006E7CD3 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006E7CD7 push eax
    CallAt(c, R32(0x9222FCu), 0x006E7CDE);  // 006E7CD8 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006E7CDE add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006E7CE1 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006E7CE5 mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006E7CE7 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x006E7CF0);  // 006E7CEB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E7CF0 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 006E7CF4 mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D640, 0x006E7CFE);  // 006E7CF9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006E7CFE lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E7D02 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7D0B);  // 006E7D06 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006E7D0B push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 006E7D10 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006E7D19);  // 006E7D14 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006E7D19 push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006E7D1E lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, 0x7u);  // 006E7D22 mov dword ptr [esp+0x74], 0x07
    CallAt(c, 0x0011EB50, 0x006E7D2F);  // 006E7D2A call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 006E7D2F mov bl, 0x08
    Push(c, 0x7F82ACu);  // 006E7D31 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006E7D36 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006E7D3A mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x006E7D43);  // 006E7D3E call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 006E7D43 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E7D47 push ecx
    c.edx = c.esp + 0x60u;  // 006E7D48 lea edx, [esp+0x60]
    Push(c, c.edx);  // 006E7D4C push edx
    W8(c.esp + 0x78u, uint8_t(0x9u));  // 006E7D4D mov byte ptr [esp+0x78], 0x09
    CallAt(c, R32(0x922AF8u), 0x006E7D58);  // 006E7D52 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006E7D58 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 006E7D5A mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E7D5E mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 006E7D61 mov ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edx);  // 006E7D65 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 006E7D69 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006E7D6C push ecx
    c.edx = c.esp + 0x5Cu;  // 006E7D6D lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006E7D71 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 006E7D72 mov [esp+0x5C], eax
    CallAt(c, R32(0x922AF0u), 0x006E7D7C);  // 006E7D76 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 006E7D7C mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006E7D7E mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006E7D82 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 006E7D85 mov ecx, [0x00921FDC]
    W32(c.esp + 0x4Cu, c.edx);  // 006E7D8B mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006E7D8F mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 006E7D92 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0xA54u);  // 006E7D96 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 006E7D9C push eax
    c.edx = c.esp + 0x58u;  // 006E7D9D lea edx, [esp+0x58]
    Push(c, c.edx);  // 006E7DA1 push edx
    c.eax = c.esp + 0x50u;  // 006E7DA2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006E7DA6 push eax
    c.ecx = c.esp + 0x30u;  // 006E7DA7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006E7DAB push ecx
    c.edx = c.esp + 0x38u;  // 006E7DAC lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E7DB0 push edx
    c.eax = c.esp + 0x40u;  // 006E7DB1 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006E7DB5 push eax
    CallAt(c, R32(0x9222FCu), 0x006E7DBC);  // 006E7DB6 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006E7DBC add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 006E7DBF lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 006E7DC3 mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006E7DC5 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x006E7DCE);  // 006E7DC9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006E7DCE lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 006E7DD2 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x006E7DDC);  // 006E7DD7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E7DDC lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, c.ebp);  // 006E7DE0 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7DE9);  // 006E7DE4 call 0x0011D640
    Push(c, c.esi);  // 006E7DE9 push esi
    CallAt(c, R32(0x922568u), 0x006E7DF0);  // 006E7DEA call [0x00922568]
    c.esp = c.esp + 0x4u;  // 006E7DF0 add esp, 0x04
    Push(c, 0x81AD98u);  // 006E7DF3 push 0x81AD98
    c.ecx = c.esp + 0x20u;  // 006E7DF8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E7E01);  // 006E7DFC call 0x0011EB50
    Push(c, 0x0u);  // 006E7E01 push 0x00
    Push(c, 0x0u);  // 006E7E03 push 0x00
    Push(c, 0x0u);  // 006E7E05 push 0x00
    c.ecx = c.esp + 0x28u;  // 006E7E07 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E7E0B push ecx
    Push(c, c.edi);  // 006E7E0C push edi
    W32(c.esp + 0x84u, 0xAu);  // 006E7E0D mov dword ptr [esp+0x84], 0x0A
    CallAt(c, R32(0x9221DCu), 0x006E7E1E);  // 006E7E18 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E7E1E add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006E7E21 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E7E25 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7E2E);  // 006E7E29 call 0x0011D640
    Push(c, 0x81AD88u);  // 006E7E2E push 0x81AD88
    c.ecx = c.esp + 0x20u;  // 006E7E33 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E7E3C);  // 006E7E37 call 0x0011EB50
    Push(c, 0x0u);  // 006E7E3C push 0x00
    Push(c, 0x0u);  // 006E7E3E push 0x00
    Push(c, 0x0u);  // 006E7E40 push 0x00
    c.edx = c.esp + 0x28u;  // 006E7E42 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E7E46 push edx
    Push(c, c.esi);  // 006E7E47 push esi
    W32(c.esp + 0x84u, 0xBu);  // 006E7E48 mov dword ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x9221DCu), 0x006E7E59);  // 006E7E53 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E7E59 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006E7E5C lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E7E60 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7E69);  // 006E7E64 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006E7E69 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006E7E6D push eax
    Push(c, c.edi);  // 006E7E6E push edi
    CallAt(c, R32(0x92287Cu), 0x006E7E75);  // 006E7E6F call [0x0092287C]
    Push(c, c.edi);  // 006E7E75 push edi
    CallAt(c, R32(0x922880u), 0x006E7E7C);  // 006E7E76 call [0x00922880]
    c.esp = c.esp + 0x8u;  // 006E7E7C add esp, 0x08
    c.eax = c.esp;  // 006E7E7F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006E7E81 mov [esp+0x34], esp
    Push(c, c.ecx);  // 006E7E85 push ecx
    W32(c.eax, 0x0u);  // 006E7E86 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006E7E8C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006E7E8E mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 006E7E92 mov [eax], edi
    CallAt(c, 0x00155E50, 0x006E7E99);  // 006E7E94 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006E7E99 add esp, 0x08
    Push(c, 0x81A664u);  // 006E7E9C push 0x81A664
    c.ecx = c.esp + 0x20u;  // 006E7EA1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E7EAA);  // 006E7EA5 call 0x0011EB50
    Push(c, c.ecx);  // 006E7EAA push ecx
    c.edx = c.esp + 0x20u;  // 006E7EAB lea edx, [esp+0x20]
    c.ecx = c.esp;  // 006E7EAF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006E7EB1 mov [esp+0x34], esp
    Push(c, c.edx);  // 006E7EB5 push edx
    W32(c.esp + 0x78u, 0xCu);  // 006E7EB6 mov dword ptr [esp+0x78], 0x0C
    CallAt(c, 0x0011D5E0, 0x006E7EC3);  // 006E7EBE call 0x0011D5E0
    Push(c, c.edi);  // 006E7EC3 push edi
    CallAt(c, R32(0x922B54u), 0x006E7ECA);  // 006E7EC4 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006E7ECA add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006E7ECD lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E7ED1 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7EDA);  // 006E7ED5 call 0x0011D640
    Push(c, 0x3FA66666u);  // 006E7EDA push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x006E7EE4);  // 006E7EDF call 0x0011E4F0
    Push(c, c.esi);  // 006E7EE4 push esi
    CallAt(c, R32(0x922564u), 0x006E7EEB);  // 006E7EE5 call [0x00922564]
    c.eax = c.esp + 0x18u;  // 006E7EEB lea eax, [esp+0x18]
    Push(c, c.eax);  // 006E7EEF push eax
    Push(c, c.esi);  // 006E7EF0 push esi
    CallAt(c, R32(0x92287Cu), 0x006E7EF7);  // 006E7EF1 call [0x0092287C]
    Push(c, c.esi);  // 006E7EF7 push esi
    CallAt(c, R32(0x922880u), 0x006E7EFE);  // 006E7EF8 call [0x00922880]
    c.esp = c.esp + 0x10u;  // 006E7EFE add esp, 0x10
    c.eax = c.esp;  // 006E7F01 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006E7F03 mov [esp+0x34], esp
    Push(c, c.ecx);  // 006E7F07 push ecx
    W32(c.eax, 0x0u);  // 006E7F08 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006E7F0E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006E7F10 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 006E7F14 mov [eax], esi
    CallAt(c, 0x00155E50, 0x006E7F1B);  // 006E7F16 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006E7F1B add esp, 0x08
    Push(c, 0x81ABA0u);  // 006E7F1E push 0x81ABA0
    c.ecx = c.esp + 0x20u;  // 006E7F23 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E7F2C);  // 006E7F27 call 0x0011EB50
    Push(c, c.ecx);  // 006E7F2C push ecx
    c.edx = c.esp + 0x20u;  // 006E7F2D lea edx, [esp+0x20]
    c.ecx = c.esp;  // 006E7F31 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006E7F33 mov [esp+0x34], esp
    Push(c, c.edx);  // 006E7F37 push edx
    W32(c.esp + 0x78u, 0xDu);  // 006E7F38 mov dword ptr [esp+0x78], 0x0D
    CallAt(c, 0x0011D5E0, 0x006E7F45);  // 006E7F40 call 0x0011D5E0
    Push(c, c.esi);  // 006E7F45 push esi
    CallAt(c, R32(0x922B54u), 0x006E7F4C);  // 006E7F46 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006E7F4C add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006E7F4F lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E7F53 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E7F5C);  // 006E7F57 call 0x0011D640
    Push(c, 0x7FCF04u);  // 006E7F5C push 0x7FCF04
    Push(c, c.ecx);  // 006E7F61 push ecx
    c.eax = c.esp;  // 006E7F62 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006E7F64 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 006E7F68 mov [eax], esi
    CallAt(c, 0x0012CC40, 0x006E7F6F);  // 006E7F6A call 0x0012CC40
    c.esp = c.esp + 0x4u;  // 006E7F6F add esp, 0x04
    c.ecx = c.eax;  // 006E7F72 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E7F79);  // 006E7F74 call 0x0011DD20
    Push(c, 0xCu);  // 006E7F79 push 0x0C
    CallAt(c, R32(0x922928u), 0x006E7F81);  // 006E7F7B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E7F81 add esp, 0x04
    if (c.eax != 0) {  // 006E7F86 jz 0x006E7F9A
        W32(c.eax, 0x7F5BA0u);  // 006E7F88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x131D70u);  // 006E7F8E mov dword ptr [eax+0x04], 0x131D70
        W32(c.eax + 0x8u, c.esi);  // 006E7F95 mov [eax+0x08], esi
        goto loc_006E7F9C;  // 006E7F98 jmp 0x006E7F9C
    }
    c.eax = 0u;  // 006E7F9A xor eax, eax
loc_006E7F9C:
    Push(c, 0x0u);  // 006E7F9C push 0x00
    Push(c, c.eax);  // 006E7F9E push eax
    Push(c, c.esi);  // 006E7F9F push esi
    Push(c, 0x0u);  // 006E7FA0 push 0x00
    Push(c, 0x0u);  // 006E7FA2 push 0x00
    Push(c, 0x0u);  // 006E7FA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E7FAC);  // 006E7FA6 call [0x0092216C]
    Push(c, 0x10u);  // 006E7FAC push 0x10
    CallAt(c, R32(0x922928u), 0x006E7FB4);  // 006E7FAE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006E7FB4 add esp, 0x1C
    ua = c.eax;
    c.ebx = 0x1522E0u;  // 006E7FB9 mov ebx, 0x1522E0
    if (ua != 0) {  // 006E7FBE jz 0x006E7FD5
        W32(c.eax, 0x7F4A1Cu);  // 006E7FC0 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebx);  // 006E7FC6 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 006E7FC9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x6u);  // 006E7FCC mov dword ptr [eax+0x0C], 0x06
        goto loc_006E7FD7;  // 006E7FD3 jmp 0x006E7FD7
    }
    c.eax = 0u;  // 006E7FD5 xor eax, eax
loc_006E7FD7:
    Push(c, 0x0u);  // 006E7FD7 push 0x00
    Push(c, c.eax);  // 006E7FD9 push eax
    Push(c, c.edi);  // 006E7FDA push edi
    Push(c, 0x0u);  // 006E7FDB push 0x00
    Push(c, 0x0u);  // 006E7FDD push 0x00
    Push(c, 0x0u);  // 006E7FDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E7FE7);  // 006E7FE1 call [0x0092216C]
    Push(c, 0x10u);  // 006E7FE7 push 0x10
    CallAt(c, R32(0x922928u), 0x006E7FEF);  // 006E7FE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006E7FEF add esp, 0x1C
    if (c.eax != 0) {  // 006E7FF4 jz 0x006E800B
        W32(c.eax, 0x7F4A1Cu);  // 006E7FF6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebx);  // 006E7FFC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 006E7FFF mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x6u);  // 006E8002 mov dword ptr [eax+0x0C], 0x06
        goto loc_006E800D;  // 006E8009 jmp 0x006E800D
    }
    c.eax = 0u;  // 006E800B xor eax, eax
loc_006E800D:
    Push(c, 0x0u);  // 006E800D push 0x00
    Push(c, c.eax);  // 006E800F push eax
    Push(c, c.esi);  // 006E8010 push esi
    Push(c, 0x0u);  // 006E8011 push 0x00
    Push(c, 0x0u);  // 006E8013 push 0x00
    Push(c, 0x0u);  // 006E8015 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E801D);  // 006E8017 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006E801D add esp, 0x18
    Push(c, 0x81AD6Cu);  // 006E8020 push 0x81AD6C
    c.ecx = c.esp + 0x20u;  // 006E8025 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006E802E);  // 006E8029 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E802E mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006E8033 mov eax, [eax+0xA78]
    Push(c, 0x0u);  // 006E8039 push 0x00
    Push(c, 0x0u);  // 006E803B push 0x00
    c.ecx = c.esp + 0x24u;  // 006E803D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006E8041 push ecx
    Push(c, c.eax);  // 006E8042 push eax
    W32(c.esp + 0x80u, 0xEu);  // 006E8043 mov dword ptr [esp+0x80], 0x0E
    CallAt(c, R32(0x92220Cu), 0x006E8054);  // 006E804E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006E8054 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006E8057 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.ebp);  // 006E805B mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E8064);  // 006E805F call 0x0011D640
    Push(c, 0x40733333u);  // 006E8064 push 0x40733333
    CallAt(c, 0x0011E4F0, 0x006E806E);  // 006E8069 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E806E add esp, 0x04
    c.xmm[0] = X86Xmm{};  // 006E8071 xorps xmm0, xmm0
    c.edx = c.esp + 0x1Cu;  // 006E8074 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006E8078 push edx
    c.eax = c.esp + 0x1Cu;  // 006E8079 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006E807D push eax
    c.ecx = c.esp + 0x1Cu;  // 006E807E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006E8082 push ecx
    c.edx = c.esp + 0x38u;  // 006E8083 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006E8087 push edx
    c.eax = c.esp + 0x40u;  // 006E8088 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006E808C push eax
    Push(c, 0x922EBCu);  // 006E808D push 0x922EBC
    Push(c, c.ecx);  // 006E8092 push ecx
    c.eax = c.esp;  // 006E8093 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006E8095 mov [esp+0x50], esp
    Push(c, 0x171920u);  // 006E8099 push 0x171920
    Push(c, 0x0u);  // 006E809E push 0x00
    Push(c, 0x0u);  // 006E80A0 push 0x00
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006E80A2 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 006E80A8 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 006E80B0 push 0x00
    Push(c, 0x0u);  // 006E80B2 push 0x00
    W32(c.esp + 0x4Cu, 0x32u);  // 006E80B4 mov dword ptr [esp+0x4C], 0x32
    W32(c.esp + 0x48u, 0x78u);  // 006E80BC mov dword ptr [esp+0x48], 0x78
    W32(c.esp + 0x44u, 0x80u);  // 006E80C4 mov dword ptr [esp+0x44], 0x80
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006E80CC movss [esp+0x60], xmm0
    W32(c.eax, c.edi);  // 006E80D2 mov [eax], edi
    CallAt(c, 0x0045B8F0, 0x006E80D9);  // 006E80D4 call 0x0045B8F0
    LoadSS(c, 0, R32(0x83EAF4u));  // 006E80D9 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, 0x14u);  // 006E80E1 push 0x14
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006E80E3 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922928u), 0x006E80EF);  // 006E80E9 call [0x00922928]
    c.ebx = R32(c.esp + 0x54u);  // 006E80EF mov ebx, [esp+0x54]
    c.esp = c.esp + 0x34u;  // 006E80F3 add esp, 0x34
    if (c.eax != 0) {  // 006E80F8 jz 0x006E8116
        c.ecx = R32(c.esp + 0x30u);  // 006E80FA mov ecx, [esp+0x30]
        W32(c.eax, 0x7F4BCCu);  // 006E80FE mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x6DC3C0u);  // 006E8104 mov dword ptr [eax+0x04], 0x6DC3C0
        W32(c.eax + 0x8u, c.edi);  // 006E810B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 006E810E mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 006E8111 mov [eax+0x10], ecx
        goto loc_006E8118;  // 006E8114 jmp 0x006E8118
    }
    c.eax = 0u;  // 006E8116 xor eax, eax
loc_006E8118:
    Push(c, 0x0u);  // 006E8118 push 0x00
    Push(c, c.eax);  // 006E811A push eax
    Push(c, c.edi);  // 006E811B push edi
    Push(c, 0x0u);  // 006E811C push 0x00
    Push(c, 0x0u);  // 006E811E push 0x00
    Push(c, 0x0u);  // 006E8120 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E8128);  // 006E8122 call [0x0092216C]
    Push(c, 0x3F000000u);  // 006E8128 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006E8132);  // 006E812D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006E8132 add esp, 0x1C
    c.xmm[0] = X86Xmm{};  // 006E8135 xorps xmm0, xmm0
    c.edx = c.esp + 0x30u;  // 006E8138 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006E813C push edx
    c.eax = c.esp + 0x30u;  // 006E813D lea eax, [esp+0x30]
    Push(c, c.eax);  // 006E8141 push eax
    c.ecx = c.esp + 0x28u;  // 006E8142 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E8146 push ecx
    c.edx = c.esp + 0x28u;  // 006E8147 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006E814B push edx
    c.eax = c.esp + 0x28u;  // 006E814C lea eax, [esp+0x28]
    Push(c, c.eax);  // 006E8150 push eax
    Push(c, 0x922EBCu);  // 006E8151 push 0x922EBC
    Push(c, c.ecx);  // 006E8156 push ecx
    c.eax = c.esp;  // 006E8157 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006E8159 mov [esp+0x50], esp
    Push(c, 0x171920u);  // 006E815D push 0x171920
    Push(c, 0x0u);  // 006E8162 push 0x00
    Push(c, 0x0u);  // 006E8164 push 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006E8166 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 006E816C movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 006E8174 push 0x00
    Push(c, 0x0u);  // 006E8176 push 0x00
    W32(c.esp + 0x60u, 0x32u);  // 006E8178 mov dword ptr [esp+0x60], 0x32
    W32(c.esp + 0x5Cu, 0x78u);  // 006E8180 mov dword ptr [esp+0x5C], 0x78
    W32(c.esp + 0x50u, 0x80u);  // 006E8188 mov dword ptr [esp+0x50], 0x80
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006E8190 movss [esp+0x48], xmm0
    W32(c.eax, c.esi);  // 006E8196 mov [eax], esi
    CallAt(c, 0x0045B8F0, 0x006E819D);  // 006E8198 call 0x0045B8F0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006E819D movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 006E81A5 push 0x14
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006E81A7 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922928u), 0x006E81B3);  // 006E81AD call [0x00922928]
    c.edi = R32(c.esp + 0x58u);  // 006E81B3 mov edi, [esp+0x58]
    c.esp = c.esp + 0x34u;  // 006E81B7 add esp, 0x34
    if (c.eax != 0) {  // 006E81BC jz 0x006E81DA
        c.ecx = R32(c.esp + 0x30u);  // 006E81BE mov ecx, [esp+0x30]
        W32(c.eax, 0x7F4BCCu);  // 006E81C2 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x6DC3C0u);  // 006E81C8 mov dword ptr [eax+0x04], 0x6DC3C0
        W32(c.eax + 0x8u, c.esi);  // 006E81CF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 006E81D2 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 006E81D5 mov [eax+0x10], ecx
        goto loc_006E81DC;  // 006E81D8 jmp 0x006E81DC
    }
    c.eax = 0u;  // 006E81DA xor eax, eax
loc_006E81DC:
    Push(c, 0x0u);  // 006E81DC push 0x00
    Push(c, c.eax);  // 006E81DE push eax
    Push(c, c.esi);  // 006E81DF push esi
    Push(c, 0x0u);  // 006E81E0 push 0x00
    Push(c, 0x0u);  // 006E81E2 push 0x00
    Push(c, 0x0u);  // 006E81E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E81EC);  // 006E81E6 call [0x0092216C]
    Push(c, 0x3F000000u);  // 006E81EC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006E81F6);  // 006E81F1 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006E81F6 add esp, 0x1C
    Push(c, 0x7F4E40u);  // 006E81F9 push 0x7F4E40
    c.ecx = c.esp + 0x28u;  // 006E81FE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E8207);  // 006E8202 call 0x0011EB50
    Push(c, 0x0u);  // 006E8207 push 0x00
    Push(c, 0x0u);  // 006E8209 push 0x00
    Push(c, 0x0u);  // 006E820B push 0x00
    c.edx = c.esp + 0x30u;  // 006E820D lea edx, [esp+0x30]
    Push(c, c.edx);  // 006E8211 push edx
    Push(c, c.ebx);  // 006E8212 push ebx
    W32(c.esp + 0x84u, 0xFu);  // 006E8213 mov dword ptr [esp+0x84], 0x0F
    CallAt(c, R32(0x9221DCu), 0x006E8224);  // 006E821E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E8224 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006E8227 lea ecx, [esp+0x24]
    W32(c.esp + 0x70u, c.ebp);  // 006E822B mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E8234);  // 006E822F call 0x0011D640
    Push(c, 0x80E9C4u);  // 006E8234 push 0x80E9C4
    c.ecx = c.esp + 0x28u;  // 006E8239 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E8242);  // 006E823D call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E8242 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA54u);  // 006E8247 mov eax, [eax+0xA54]
    Push(c, c.eax);  // 006E824D push eax
    c.ecx = c.esp + 0x28u;  // 006E824E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006E8252 push ecx
    Push(c, c.ebx);  // 006E8253 push ebx
    W32(c.esp + 0x7Cu, 0x10u);  // 006E8254 mov dword ptr [esp+0x7C], 0x10
    CallAt(c, R32(0x922548u), 0x006E8262);  // 006E825C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E8262 add esp, 0x0C
    c.ecx = c.esp + 0x24u;  // 006E8265 lea ecx, [esp+0x24]
    W32(c.esp + 0x70u, c.ebp);  // 006E8269 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E8272);  // 006E826D call 0x0011D640
    Push(c, 0x3F800000u);  // 006E8272 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006E827C);  // 006E8277 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006E827C add esp, 0x04
    Push(c, 0x7F4E40u);  // 006E827F push 0x7F4E40
    c.ecx = c.esp + 0x28u;  // 006E8284 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006E828D);  // 006E8288 call 0x0011EB50
    Push(c, 0x0u);  // 006E828D push 0x00
    Push(c, 0x0u);  // 006E828F push 0x00
    Push(c, 0x0u);  // 006E8291 push 0x00
    c.edx = c.esp + 0x30u;  // 006E8293 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006E8297 push edx
    Push(c, c.edi);  // 006E8298 push edi
    W32(c.esp + 0x84u, 0x11u);  // 006E8299 mov dword ptr [esp+0x84], 0x11
    CallAt(c, R32(0x9221DCu), 0x006E82AA);  // 006E82A4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006E82AA add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 006E82AD lea ecx, [esp+0x24]
    W32(c.esp + 0x70u, c.ebp);  // 006E82B1 mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E82BA);  // 006E82B5 call 0x0011D640
    Push(c, 0x80E9C4u);  // 006E82BA push 0x80E9C4
    c.ecx = c.esp + 0x2Cu;  // 006E82BF lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006E82C8);  // 006E82C3 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006E82C8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA54u);  // 006E82CD mov eax, [eax+0xA54]
    Push(c, c.eax);  // 006E82D3 push eax
    c.ecx = c.esp + 0x2Cu;  // 006E82D4 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006E82D8 push ecx
    Push(c, c.edi);  // 006E82D9 push edi
    W32(c.esp + 0x7Cu, 0x12u);  // 006E82DA mov dword ptr [esp+0x7C], 0x12
    CallAt(c, R32(0x922548u), 0x006E82E8);  // 006E82E2 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006E82E8 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 006E82EB lea ecx, [esp+0x28]
    W32(c.esp + 0x70u, c.ebp);  // 006E82EF mov [esp+0x70], ebp
    CallAt(c, 0x0011D640, 0x006E82F8);  // 006E82F3 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006E82F8 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E82FF jz 0x006E8306
        c.eax = c.eax + 0x4u;  // 006E8301 add eax, 0x04
        goto loc_006E8308;  // 006E8304 jmp 0x006E8308
    }
    c.eax = 0u;  // 006E8306 xor eax, eax
loc_006E8308:
    c.edx = R32(c.eax);  // 006E8308 mov edx, [eax]
    Push(c, 0x27F1E6A9u);  // 006E830A push 0x27F1E6A9
    Push(c, c.edx);  // 006E830F push edx
    CallAt(c, R32(0x9221A4u), 0x006E8316);  // 006E8310 call [0x009221A4]
    c.ecx = R32(c.esp + 0x70u);  // 006E8316 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x8u;  // 006E831A add esp, 0x08
    c.edi = Pop(c);  // 006E831D pop edi
    c.esi = Pop(c);  // 006E831E pop esi
    c.ebp = Pop(c);  // 006E831F pop ebp
    W32(c.fs_base, c.ecx);  // 006E8320 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E8327 pop ebx
    c.esp = c.esp + 0x64u;  // 006E8328 add esp, 0x64
    return Ret(c);  // 006E832B ret
}

// BroLvl_mons1_Sdkfz222Fire_2 (006E98D0): calls Scr_EndOnString ("death"), Scr_Wait, ScrField_hefb05f93_MONS1_6E01B0 (2 times), ScrField_hefb05f93_MONS1, ScrField_hefb05f93_MONS1_6E0280, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetAI ("allies", "allies"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, BroLvl_mons1_GuyFireFromStance, DynArray_Resize, BroLvl_mons1_GetAnglesAndOrigin, DynArray_Resize (2 times), BroLvl_mons1_GetAnglesAndOrigin, DynArray_Resize, Scr_GetEntArray, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, BroLvl_mons1_GuyFireFromStance, DynArray_Resize, BroLvl_mons1_GetAnglesAndOrigin, DynArray_Resize (2 times), the script interface's Scr_RandomInt, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_Wait, Scr_Free (3 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetTargetname, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's Scr_RandomFloatRange, the script interface's GScr_GetTime (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_IsAlive, BroLvl_mons1_GuyFireFromStance, Scr_StartThread_ent_str_f_f_MONS1_73AF40 ("tag_flash", "SDKFZ222_fire"), the script interface's GScr_GetTagOrigin ("tag_flash"), BroLvl_mons1_DeathEndKeyTable, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, 0x6E47E0, BroLvl_mons1_MuzzleFlashUntilDeath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, 0x6E47E0, the script interface's Scr_RandomFloatRange, Scr_Wait (2 times), the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_HashName ("done_firing"), the script interface's Scr_QueueNotify, Scr_Free (2 times), Scr_Wait, Scr_Free (3 times) (notify hashes 0xFFFFFFFF, 0xF866EE80, 0x3E800000, 0x40C00000, 0x40000000, 0x3F000000, 0x3DCCCCCD, 0x40800000, 0x3F800000); sets to 1 the bytes +0x9C, +0x9C, +0x9C of an object it holds (the level object for a notify); threads of BroLvl_mons1_Sdkfz222Fire; in an SEH frame, its script strings released
void BroLvl_mons1_Sdkfz222Fire_2(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E98D0 push 0xFFFFFFFF
    Push(c, 0x360DD7u);  // 006E98D2 push 0x360DD7
    c.eax = R32(c.fs_base);  // 006E98D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E98DD push eax
    W32(c.fs_base, c.esp);  // 006E98DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 006E98E5 sub esp, 0x84
    Push(c, c.ebx);  // 006E98EB push ebx
    Push(c, c.ebp);  // 006E98EC push ebp
    Push(c, c.esi);  // 006E98ED push esi
    Push(c, c.edi);  // 006E98EE push edi
    c.ebp = R32(c.esp + 0xA4u);  // 006E98EF mov ebp, [esp+0xA4]
    Push(c, 0x831F60u);  // 006E98F6 push 0x831F60
    Push(c, c.ecx);  // 006E98FB push ecx
    c.eax = c.esp;  // 006E98FC mov eax, esp
    W32(c.esp + 0xA4u, 0x0u);  // 006E98FE mov dword ptr [esp+0xA4], 0x00
    W32(c.esp + 0x40u, c.esp);  // 006E9909 mov [esp+0x40], esp
    W32(c.eax, c.ebp);  // 006E990D mov [eax], ebp
    CallAt(c, 0x0011D930, 0x006E9914);  // 006E990F call 0x0011D930
    c.ecx = R32(c.esp + 0xBCu);  // 006E9914 mov ecx, [esp+0xBC]
    c.esp = c.esp + 0x8u;  // 006E991B add esp, 0x08
    W32(c.esp + 0x3Cu, c.ecx);  // 006E991E mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006E9922 movss xmm0, dword ptr [esp+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006E992F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006E9933 jnp 0x006E993E
        Push(c, c.ecx);  // 006E9935 push ecx
        CallAt(c, 0x0011E4F0, 0x006E993B);  // 006E9936 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006E993B add esp, 0x04
    }
    c.esi = R32(c.esp + 0xA8u);  // 006E993E mov esi, [esp+0xA8]
    W32(c.esp + 0x3Cu, c.esi);  // 006E9945 mov [esp+0x3C], esi
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006E9949 movss xmm0, dword ptr [esp+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006E9956 lahf
    Push(c, c.ecx);  // 006E9957 push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 006E995B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006E995D mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 006E9961 mov [eax], ebp
    if (EvenParity(ua & ub)) {  // 006E9963 jnp 0x006E996E
        CallAt(c, 0x006E01B0, 0x006E996A);  // 006E9965 call 0x006E01B0
        W32(c.eax, c.esi);  // 006E996A mov [eax], esi
        goto loc_006E997F;  // 006E996C jmp 0x006E997F
    }
    CallAt(c, 0x006E01B0, 0x006E9973);  // 006E996E call 0x006E01B0
    LoadSS(c, 0, R32(0x83EBF8u));  // 006E9973 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.eax, c.xmm[0].u[0]);  // 006E997B movss [eax], xmm0
loc_006E997F:
    c.eax = R32(c.esp + 0xB0u);  // 006E997F mov eax, [esp+0xB0]
    c.esp = c.esp + 0x4u;  // 006E9986 add esp, 0x04
    if (c.eax == 0) {  // 006E998B jnz 0x006E99BD
        c.ecx = c.esp + 0xACu;  // 006E998D lea ecx, [esp+0xAC]
        W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 006E9994 mov dword ptr [esp+0x9C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006E99A4);  // 006E999F call 0x0011D640
        c.ecx = R32(c.esp + 0x94u);  // 006E99A4 mov ecx, [esp+0x94]
        c.edi = Pop(c);  // 006E99AB pop edi
        c.esi = Pop(c);  // 006E99AC pop esi
        c.ebp = Pop(c);  // 006E99AD pop ebp
        W32(c.fs_base, c.ecx);  // 006E99AE mov fs:[0x00000000], ecx
        c.ebx = Pop(c);  // 006E99B5 pop ebx
        c.esp = c.esp + 0x90u;  // 006E99B6 add esp, 0x90
        return Ret(c);  // 006E99BC ret
    }
    Push(c, c.ecx);  // 006E99BD push ecx
    c.eax = c.esp;  // 006E99BE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006E99C0 mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 006E99C4 mov [eax], ebp
    CallAt(c, 0x006DFD80, 0x006E99CB);  // 006E99C6 call 0x006DFD80
    LoadSS(c, 0, R32(0x83EF08u));  // 006E99CB movss xmm0, dword ptr [0x0083EF08]
    W32(c.eax, c.xmm[0].u[0]);  // 006E99D3 movss [eax], xmm0
    c.eax = c.esp;  // 006E99D7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006E99D9 mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 006E99DD mov [eax], ebp
    CallAt(c, 0x006E0280, 0x006E99E4);  // 006E99DF call 0x006E0280
    LoadSS(c, 0, R32(0x83F010u));  // 006E99E4 movss xmm0, dword ptr [0x0083F010]
    W32(c.eax, c.xmm[0].u[0]);  // 006E99EC movss [eax], xmm0
loc_006E99F0:
    c.esp = c.esp + 0x4u;  // 006E99F0 add esp, 0x04
loc_006E99F3:
    Push(c, c.ebp);  // 006E99F3 push ebp
    CallAt(c, 0x0011DB20, 0x006E99F9);  // 006E99F4 call 0x0011DB20
    c.esi = c.eax;  // 006E99F9 mov esi, eax
    c.ebx = 0u;  // 006E99FB xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006E99FD add esp, 0x04
    if (c.esi == c.ebx) {  // 006E9A02 jnz 0x006E9A09
        c.esi = 0x922E94u;  // 006E9A04 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E9A09 push 0xF866EE80
    c.ecx = c.esi;  // 006E9A0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E9A15);  // 006E9A10 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006E9A17 jnz 0x006E9A26
        Push(c, c.ebx);  // 006E9A19 push ebx
        Push(c, 0xF866EE80u);  // 006E9A1A push 0xF866EE80
        c.ecx = c.esi;  // 006E9A1F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E9A26);  // 006E9A21 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 006E9A26 mov [eax], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006E9A28 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006E9A2C mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006E9A30 mov [esp+0x34], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006E9A34 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006E9A38 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006E9A3C mov [esp+0x28], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006E9A40 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006E9A44 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006E9A48 mov [esp+0x1C], ebx
    c.eax = c.esp + 0xACu;  // 006E9A4C lea eax, [esp+0xAC]
    Push(c, 0x832084u);  // 006E9A53 push 0x832084
    Push(c, c.eax);  // 006E9A58 push eax
    W8(c.esp + 0xA4u, uint8_t(0x3u));  // 006E9A59 mov byte ptr [esp+0xA4], 0x03
    CallAt(c, 0x0011D7C0, 0x006E9A66);  // 006E9A61 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006E9A66 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006E9C60;  // 006E9A6B jz 0x006E9C60
    Push(c, 0x832084u);  // 006E9A71 push 0x832084
    c.ecx = c.esp + 0x5Cu;  // 006E9A76 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x006E9A7F);  // 006E9A7A call 0x0011EB50
    c.ecx = c.esp + 0x58u;  // 006E9A7F lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006E9A83 push ecx
    c.edx = c.esp + 0x18u;  // 006E9A84 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006E9A88 push edx
    W8(c.esp + 0xA4u, uint8_t(0x4u));  // 006E9A89 mov byte ptr [esp+0xA4], 0x04
    CallAt(c, R32(0x9223D0u), 0x006E9A97);  // 006E9A91 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006E9A97 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 006E9A9A lea ecx, [esp+0x58]
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 006E9A9E mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011D640, 0x006E9AAB);  // 006E9AA6 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006E9AAB mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006E9AAF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E9AB3 setnle al
    if (c.eax == c.ebx) goto loc_006E9C0A;  // 006E9AB8 jz 0x006E9C0A
    c.edi = 0u;  // 006E9ABE xor edi, edi
    c.esi = 0x1u;  // 006E9AC0 mov esi, 0x01
loc_006E9AC5:
    c.eax = c.esi - 0x1u;  // 006E9AC5 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006E9ACA jnb 0x006E9AD4
        c.eax = R32(c.esp + 0x14u);  // 006E9ACC mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006E9AD0 add eax, edi
        goto loc_006E9AE9;  // 006E9AD2 jmp 0x006E9AE9
    }
    c.ecx = c.esi + 0x3u;  // 006E9AD4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9AD7 push ecx
    Push(c, c.esi);  // 006E9AD8 push esi
    c.ecx = c.esp + 0x1Cu;  // 006E9AD9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E9AE2);  // 006E9ADD call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006E9AE2 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006E9AE6 lea eax, [edi+edx*1]
loc_006E9AE9:
    c.eax = R32(c.eax);  // 006E9AE9 mov eax, [eax]
    Push(c, c.eax);  // 006E9AEB push eax
    CallAt(c, R32(0x922210u), 0x006E9AF2);  // 006E9AEC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E9AF2 add esp, 0x04
    if (c.eax == 0) goto loc_006E9BF0;  // 006E9AF7 jz 0x006E9BF0
    c.ecx = R32(c.esp + 0x1Cu);  // 006E9AFD mov ecx, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 006E9B01 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006E9B06 jnb 0x006E9B11
        c.eax = R32(c.esp + 0x14u);  // 006E9B08 mov eax, [esp+0x14]
        c.ecx = c.edi + c.eax * 1;  // 006E9B0C lea ecx, [edi+eax*1]
        goto loc_006E9B26;  // 006E9B0F jmp 0x006E9B26
    }
    c.ecx = c.esi + 0x3u;  // 006E9B11 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9B14 push ecx
    Push(c, c.esi);  // 006E9B15 push esi
    c.ecx = c.esp + 0x1Cu;  // 006E9B16 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E9B1F);  // 006E9B1A call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006E9B1F mov edx, [esp+0x14]
    c.ecx = c.edi + c.edx * 1;  // 006E9B23 lea ecx, [edi+edx*1]
loc_006E9B26:
    Push(c, c.ecx);  // 006E9B26 push ecx
    c.ecx = R32(c.ecx);  // 006E9B27 mov ecx, [ecx]
    c.eax = c.esp;  // 006E9B29 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006E9B2B mov [esp+0x14], esp
    Push(c, c.ecx);  // 006E9B2F push ecx
    W32(c.eax, c.ecx);  // 006E9B30 mov [eax], ecx
    c.eax = c.esp;  // 006E9B32 mov eax, esp
    c.edx = c.esp + 0x4Du;  // 006E9B34 lea edx, [esp+0x4D]
    W32(c.esp + 0x18u, c.esp);  // 006E9B38 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E9B3C push edx
    W32(c.eax, c.ebp);  // 006E9B3D mov [eax], ebp
    CallAt(c, 0x006E4400, 0x006E9B44);  // 006E9B3F call 0x006E4400
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E9B44 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006E9B46 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006E9BF0;  // 006E9B4B jz 0x006E9BF0
    c.ecx = R32(c.esp + 0x1Cu);  // 006E9B51 mov ecx, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 006E9B55 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006E9B5A jnb 0x006E9B65
        c.eax = R32(c.esp + 0x14u);  // 006E9B5C mov eax, [esp+0x14]
        c.ecx = c.edi + c.eax * 1;  // 006E9B60 lea ecx, [edi+eax*1]
        goto loc_006E9B7A;  // 006E9B63 jmp 0x006E9B7A
    }
    c.ecx = c.esi + 0x3u;  // 006E9B65 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9B68 push ecx
    Push(c, c.esi);  // 006E9B69 push esi
    c.ecx = c.esp + 0x1Cu;  // 006E9B6A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E9B73);  // 006E9B6E call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006E9B73 mov edx, [esp+0x14]
    c.ecx = c.edi + c.edx * 1;  // 006E9B77 lea ecx, [edi+edx*1]
loc_006E9B7A:
    Push(c, c.ecx);  // 006E9B7A push ecx
    c.ecx = R32(c.ecx);  // 006E9B7B mov ecx, [ecx]
    c.eax = c.esp;  // 006E9B7D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006E9B7F mov [esp+0x14], esp
    Push(c, c.ecx);  // 006E9B83 push ecx
    W32(c.eax, c.ecx);  // 006E9B84 mov [eax], ecx
    c.eax = c.esp;  // 006E9B86 mov eax, esp
    c.edx = c.esp + 0x50u;  // 006E9B88 lea edx, [esp+0x50]
    W32(c.esp + 0x18u, c.esp);  // 006E9B8C mov [esp+0x18], esp
    Push(c, c.edx);  // 006E9B90 push edx
    W32(c.eax, c.ebp);  // 006E9B91 mov [eax], ebp
    CallAt(c, 0x006DE1C0, 0x006E9B98);  // 006E9B93 call 0x006DE1C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E9B98 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006E9B9A add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006E9BF0;  // 006E9B9F jz 0x006E9BF0
    c.ecx = R32(c.esp + 0x1Cu);  // 006E9BA1 mov ecx, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 006E9BA5 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006E9BAA jnb 0x006E9BB5
        c.eax = R32(c.esp + 0x14u);  // 006E9BAC mov eax, [esp+0x14]
        c.ebx = c.edi + c.eax * 1;  // 006E9BB0 lea ebx, [edi+eax*1]
        goto loc_006E9BCA;  // 006E9BB3 jmp 0x006E9BCA
    }
    c.ecx = c.esi + 0x3u;  // 006E9BB5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9BB8 push ecx
    Push(c, c.esi);  // 006E9BB9 push esi
    c.ecx = c.esp + 0x1Cu;  // 006E9BBA lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006E9BC3);  // 006E9BBE call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006E9BC3 mov edx, [esp+0x14]
    c.ebx = c.edi + c.edx * 1;  // 006E9BC7 lea ebx, [edi+edx*1]
loc_006E9BCA:
    c.eax = R32(c.esp + 0x34u);  // 006E9BCA mov eax, [esp+0x34]
    c.ecx = c.eax + 0x4u;  // 006E9BCE lea ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.eax);  // 006E9BD1 mov [esp+0x10], eax
    Push(c, c.ecx);  // 006E9BD5 push ecx
    c.eax = c.eax + 1u;  // 006E9BD6 inc eax
    Push(c, c.eax);  // 006E9BD7 push eax
    c.ecx = c.esp + 0x34u;  // 006E9BD8 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006E9BE1);  // 006E9BDC call 0x00015A90
    c.edx = R32(c.ebx);  // 006E9BE1 mov edx, [ebx]
    c.eax = R32(c.esp + 0x2Cu);  // 006E9BE3 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x10u);  // 006E9BE7 mov ecx, [esp+0x10]
    W32(c.eax + c.ecx * 4, c.edx);  // 006E9BEB mov [eax+ecx*4], edx
    c.ebx = 0u;  // 006E9BEE xor ebx, ebx
loc_006E9BF0:
    c.ecx = R32(c.esp + 0x1Cu);  // 006E9BF0 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006E9BF4 inc esi
    c.eax = 0u;  // 006E9BF5 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006E9BF7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006E9BFA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006E9BFF setl al
    if (c.eax != c.ebx) goto loc_006E9AC5;  // 006E9C04 jnz 0x006E9AC5
loc_006E9C0A:
    Push(c, c.ecx);  // 006E9C0A push ecx
    c.ecx = R32(0x921FFCu);  // 006E9C0B mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 006E9C11 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006E9C13 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006E9C17 push ecx
    W32(c.eax, c.ecx);  // 006E9C18 mov [eax], ecx
    c.eax = c.esp;  // 006E9C1A mov eax, esp
    c.edx = c.esp + 0x4Eu;  // 006E9C1C lea edx, [esp+0x4E]
    W32(c.esp + 0x18u, c.esp);  // 006E9C20 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E9C24 push edx
    W32(c.eax, c.ebp);  // 006E9C25 mov [eax], ebp
    CallAt(c, 0x006DE1C0, 0x006E9C2C);  // 006E9C27 call 0x006DE1C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E9C2C mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006E9C2E add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006E9DCA;  // 006E9C33 jz 0x006E9DCA
    c.esi = R32(c.esp + 0x34u);  // 006E9C39 mov esi, [esp+0x34]
    c.eax = c.esi + 0x4u;  // 006E9C3D lea eax, [esi+0x04]
    Push(c, c.eax);  // 006E9C40 push eax
    c.ecx = c.esi + 0x1u;  // 006E9C41 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 006E9C44 push ecx
    c.ecx = c.esp + 0x34u;  // 006E9C45 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006E9C4E);  // 006E9C49 call 0x00015A90
    c.edx = R32(0x921FFCu);  // 006E9C4E mov edx, [0x00921FFC]
    c.eax = R32(c.esp + 0x2Cu);  // 006E9C54 mov eax, [esp+0x2C]
    W32(c.eax + c.esi * 4, c.edx);  // 006E9C58 mov [eax+esi*4], edx
    goto loc_006E9DCA;  // 006E9C5B jmp 0x006E9DCA
loc_006E9C60:
    Push(c, c.ebx);  // 006E9C60 push ebx
    c.ecx = c.esp + 0x24u;  // 006E9C61 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006E9C65 push ecx
    c.eax = 0xD786B4Cu;  // 006E9C66 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006E9C6B push eax
    c.edx = c.esp + 0xB8u;  // 006E9C6C lea edx, [esp+0xB8]
    Push(c, c.edx);  // 006E9C73 push edx
    CallAt(c, 0x0011F5D0, 0x006E9C79);  // 006E9C74 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 006E9C79 mov ecx, [esp+0x38]
    c.eax = 0u;  // 006E9C7D xor eax, eax
    c.esp = c.esp + 0x10u;  // 006E9C7F add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E9C84 setnle al
    if (c.eax == c.ebx) goto loc_006EA38C;  // 006E9C89 jz 0x006EA38C
    c.edi = 0u;  // 006E9C8F xor edi, edi
    c.esi = 0x1u;  // 006E9C91 mov esi, 0x01
loc_006E9C96:
    c.ebx = c.esi - 0x1u;  // 006E9C96 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006E9C9B jnb 0x006E9CA5
        c.eax = R32(c.esp + 0x20u);  // 006E9C9D mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006E9CA1 add eax, edi
        goto loc_006E9CBA;  // 006E9CA3 jmp 0x006E9CBA
    }
    c.ecx = c.esi + 0x3u;  // 006E9CA5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9CA8 push ecx
    Push(c, c.esi);  // 006E9CA9 push esi
    c.ecx = c.esp + 0x28u;  // 006E9CAA lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006E9CB3);  // 006E9CAE call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006E9CB3 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006E9CB7 lea eax, [edi+edx*1]
loc_006E9CBA:
    c.eax = R32(c.eax);  // 006E9CBA mov eax, [eax]
    Push(c, c.eax);  // 006E9CBC push eax
    CallAt(c, R32(0x922210u), 0x006E9CC3);  // 006E9CBD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E9CC3 add esp, 0x04
    if (c.eax == 0) goto loc_006E9DB0;  // 006E9CC8 jz 0x006E9DB0
    if (c.ebx < R32(c.esp + 0x28u)) {  // 006E9CD2 jnb 0x006E9CDD
        c.eax = R32(c.esp + 0x20u);  // 006E9CD4 mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 006E9CD8 lea ecx, [edi+eax*1]
        goto loc_006E9CF2;  // 006E9CDB jmp 0x006E9CF2
    }
    c.ecx = c.esi + 0x3u;  // 006E9CDD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9CE0 push ecx
    Push(c, c.esi);  // 006E9CE1 push esi
    c.ecx = c.esp + 0x28u;  // 006E9CE2 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006E9CEB);  // 006E9CE6 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006E9CEB mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 006E9CEF lea ecx, [edi+edx*1]
loc_006E9CF2:
    Push(c, c.ecx);  // 006E9CF2 push ecx
    c.ecx = R32(c.ecx);  // 006E9CF3 mov ecx, [ecx]
    c.eax = c.esp;  // 006E9CF5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006E9CF7 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006E9CFB push ecx
    W32(c.eax, c.ecx);  // 006E9CFC mov [eax], ecx
    c.eax = c.esp;  // 006E9CFE mov eax, esp
    c.edx = c.esp + 0x4Fu;  // 006E9D00 lea edx, [esp+0x4F]
    W32(c.esp + 0x18u, c.esp);  // 006E9D04 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E9D08 push edx
    W32(c.eax, c.ebp);  // 006E9D09 mov [eax], ebp
    CallAt(c, 0x006E4400, 0x006E9D10);  // 006E9D0B call 0x006E4400
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E9D10 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006E9D12 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006E9DB0;  // 006E9D17 jz 0x006E9DB0
    if (c.ebx < R32(c.esp + 0x28u)) {  // 006E9D21 jnb 0x006E9D2C
        c.eax = R32(c.esp + 0x20u);  // 006E9D23 mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 006E9D27 lea ecx, [edi+eax*1]
        goto loc_006E9D41;  // 006E9D2A jmp 0x006E9D41
    }
    c.ecx = c.esi + 0x3u;  // 006E9D2C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9D2F push ecx
    Push(c, c.esi);  // 006E9D30 push esi
    c.ecx = c.esp + 0x28u;  // 006E9D31 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006E9D3A);  // 006E9D35 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006E9D3A mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 006E9D3E lea ecx, [edi+edx*1]
loc_006E9D41:
    Push(c, c.ecx);  // 006E9D41 push ecx
    c.ecx = R32(c.ecx);  // 006E9D42 mov ecx, [ecx]
    c.eax = c.esp;  // 006E9D44 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006E9D46 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006E9D4A push ecx
    W32(c.eax, c.ecx);  // 006E9D4B mov [eax], ecx
    c.eax = c.esp;  // 006E9D4D mov eax, esp
    c.edx = c.esp + 0x51u;  // 006E9D4F lea edx, [esp+0x51]
    W32(c.esp + 0x18u, c.esp);  // 006E9D53 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E9D57 push edx
    W32(c.eax, c.ebp);  // 006E9D58 mov [eax], ebp
    CallAt(c, 0x006DE1C0, 0x006E9D5F);  // 006E9D5A call 0x006DE1C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E9D5F mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006E9D61 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006E9DB0;  // 006E9D66 jz 0x006E9DB0
    if (c.ebx < R32(c.esp + 0x28u)) {  // 006E9D6C jnb 0x006E9D77
        c.eax = R32(c.esp + 0x20u);  // 006E9D6E mov eax, [esp+0x20]
        c.ebx = c.edi + c.eax * 1;  // 006E9D72 lea ebx, [edi+eax*1]
        goto loc_006E9D8C;  // 006E9D75 jmp 0x006E9D8C
    }
    c.ecx = c.esi + 0x3u;  // 006E9D77 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006E9D7A push ecx
    Push(c, c.esi);  // 006E9D7B push esi
    c.ecx = c.esp + 0x28u;  // 006E9D7C lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006E9D85);  // 006E9D80 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006E9D85 mov edx, [esp+0x20]
    c.ebx = c.edi + c.edx * 1;  // 006E9D89 lea ebx, [edi+edx*1]
loc_006E9D8C:
    c.eax = R32(c.esp + 0x34u);  // 006E9D8C mov eax, [esp+0x34]
    c.ecx = c.eax + 0x4u;  // 006E9D90 lea ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.eax);  // 006E9D93 mov [esp+0x10], eax
    Push(c, c.ecx);  // 006E9D97 push ecx
    c.eax = c.eax + 1u;  // 006E9D98 inc eax
    Push(c, c.eax);  // 006E9D99 push eax
    c.ecx = c.esp + 0x34u;  // 006E9D9A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006E9DA3);  // 006E9D9E call 0x00015A90
    c.edx = R32(c.ebx);  // 006E9DA3 mov edx, [ebx]
    c.eax = R32(c.esp + 0x2Cu);  // 006E9DA5 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x10u);  // 006E9DA9 mov ecx, [esp+0x10]
    W32(c.eax + c.ecx * 4, c.edx);  // 006E9DAD mov [eax+ecx*4], edx
loc_006E9DB0:
    c.ecx = R32(c.esp + 0x28u);  // 006E9DB0 mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 006E9DB4 inc esi
    c.eax = 0u;  // 006E9DB5 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006E9DB7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006E9DBA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006E9DBF setl al
    if (c.eax != 0) goto loc_006E9C96;  // 006E9DC4 jnz 0x006E9C96
loc_006E9DCA:
    c.eax = R32(c.esp + 0x30u);  // 006E9DCA mov eax, [esp+0x30]
    if (c.eax == 0) goto loc_006EA38C;  // 006E9DD0 jz 0x006EA38C
    c.eax = R32(c.esp + 0x34u);  // 006E9DD6 mov eax, [esp+0x34]
    if (c.eax == 0) goto loc_006EA38C;  // 006E9DDC jz 0x006EA38C
    c.edi = c.eax;  // 006E9DE2 mov edi, eax
    Push(c, c.edi);  // 006E9DE4 push edi
    CallAt(c, R32(0x92222Cu), 0x006E9DEB);  // 006E9DE5 call [0x0092222C]
    c.esi = c.eax;  // 006E9DEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E9DED add esp, 0x04
    if (c.esi >= c.edi) {  // 006E9DF2 jb 0x006E9E05
        c.eax = c.esi + 0x4u;  // 006E9DF4 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006E9DF7 push eax
        c.ecx = c.esi + 0x1u;  // 006E9DF8 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006E9DFB push ecx
        c.ecx = c.esp + 0x34u;  // 006E9DFC lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006E9E05);  // 006E9E00 call 0x00015A90
    }
    c.ebx = R32(c.esp + 0x2Cu);  // 006E9E05 mov ebx, [esp+0x2C]
    Push(c, c.ebp);  // 006E9E09 push ebp
    c.edi = c.ebx + c.esi * 4;  // 006E9E0A lea edi, [ebx+esi*4]
    CallAt(c, 0x0011DB20, 0x006E9E12);  // 006E9E0D call 0x0011DB20
    c.esi = c.eax;  // 006E9E12 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E9E14 add esp, 0x04
    if (c.esi == 0) {  // 006E9E19 jnz 0x006E9E20
        c.esi = 0x922E94u;  // 006E9E1B mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E9E20 push 0xF866EE80
    c.ecx = c.esi;  // 006E9E25 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E9E2C);  // 006E9E27 call 0x0011DB70
    if (c.eax == 0) {  // 006E9E2E jnz 0x006E9E3D
        Push(c, c.eax);  // 006E9E30 push eax
        Push(c, 0xF866EE80u);  // 006E9E31 push 0xF866EE80
        c.ecx = c.esi;  // 006E9E36 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E9E3D);  // 006E9E38 call 0x0011EA10
    }
    c.edx = R32(c.edi);  // 006E9E3D mov edx, [edi]
    Push(c, c.ebp);  // 006E9E3F push ebp
    W32(c.eax, c.edx);  // 006E9E40 mov [eax], edx
    CallAt(c, R32(0x922214u), 0x006E9E48);  // 006E9E42 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E9E48 add esp, 0x04
    if (c.eax == 0) goto loc_006E9E8D;  // 006E9E4D jz 0x006E9E8D
    Push(c, c.ebp);  // 006E9E4F push ebp
    CallAt(c, 0x0011DB20, 0x006E9E55);  // 006E9E50 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E9E55 add esp, 0x04
    if (c.eax == 0) goto loc_006E9E8D;  // 006E9E5A jz 0x006E9E8D
    Push(c, 0xF866EE80u);  // 006E9E5C push 0xF866EE80
    c.ecx = c.eax;  // 006E9E61 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006E9E68);  // 006E9E63 call 0x0011DB70
    if (c.eax != 0) {  // 006E9E6A jz 0x006E9E70
        c.eax = R32(c.eax);  // 006E9E6C mov eax, [eax]
        goto loc_006E9E72;  // 006E9E6E jmp 0x006E9E72
    }
    c.eax = 0u;  // 006E9E70 xor eax, eax
loc_006E9E72:
    Push(c, c.eax);  // 006E9E72 push eax
    CallAt(c, R32(0x922214u), 0x006E9E79);  // 006E9E73 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E9E79 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006E9E7E setnz al
    c.eax = (c.eax & 0xFF);  // 006E9E81 movzx eax, al
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006E9E86 setnz al
    if ((c.eax & 0xFF) != 0) goto loc_006E9EEB;  // 006E9E8B jnz 0x006E9EEB
loc_006E9E8D:
    Push(c, 0x3E800000u);  // 006E9E8D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006E9E97);  // 006E9E92 call 0x0011E4F0
    c.eax = R32(c.esp + 0x18u);  // 006E9E97 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006E9E9B add esp, 0x04
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 006E9EA0 mov byte ptr [esp+0x9C], 0x02
    if (ua != 0) {  // 006E9EA8 jz 0x006E9EB3
        Push(c, c.eax);  // 006E9EAA push eax
        CallAt(c, 0x002F5E10, 0x006E9EB0);  // 006E9EAB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E9EB0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006E9EB3 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 006E9EB9 mov byte ptr [esp+0x9C], 0x01
    if (ua != 0) {  // 006E9EC1 jz 0x006E9ECC
        Push(c, c.eax);  // 006E9EC3 push eax
        CallAt(c, 0x002F5E10, 0x006E9EC9);  // 006E9EC4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E9EC9 add esp, 0x04
    }
    zf = c.ebx == 0;  // 006E9ECC test ebx, ebx
loc_006E9ECE:
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 006E9ECE mov byte ptr [esp+0x9C], 0x00
    if (zf) goto loc_006E99F3;  // 006E9ED6 jz 0x006E99F3
    c.ecx = R32(c.esp + 0x2Cu);  // 006E9EDC mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006E9EE0 push ecx
    CallAt(c, 0x002F5E10, 0x006E9EE6);  // 006E9EE1 call 0x002F5E10
    goto loc_006E99F0;  // 006E9EE6 jmp 0x006E99F0
loc_006E9EEB:
    c.edx = c.esp + 0x5Cu;  // 006E9EEB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006E9EEF push edx
    Push(c, c.ebp);  // 006E9EF0 push ebp
    CallAt(c, 0x0011DB20, 0x006E9EF6);  // 006E9EF1 call 0x0011DB20
    c.esi = c.eax;  // 006E9EF6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E9EF8 add esp, 0x04
    if (c.esi == 0) {  // 006E9EFD jnz 0x006E9F04
        c.esi = 0x922E94u;  // 006E9EFF mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E9F04 push 0xF866EE80
    c.ecx = c.esi;  // 006E9F09 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E9F10);  // 006E9F0B call 0x0011DB70
    if (c.eax == 0) {  // 006E9F12 jnz 0x006E9F21
        Push(c, c.eax);  // 006E9F14 push eax
        Push(c, 0xF866EE80u);  // 006E9F15 push 0xF866EE80
        c.ecx = c.esi;  // 006E9F1A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E9F21);  // 006E9F1C call 0x0011EA10
    }
    c.ecx = c.eax;  // 006E9F21 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x006E9F28);  // 006E9F23 call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x5Cu;  // 006E9F2B lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006E9F2F setnz bl
    CallAt(c, 0x0011D640, 0x006E9F37);  // 006E9F32 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006E9F6C;  // 006E9F39 jnz 0x006E9F6C
    Push(c, c.ebp);  // 006E9F3B push ebp
    CallAt(c, 0x0011DB20, 0x006E9F41);  // 006E9F3C call 0x0011DB20
    c.esi = c.eax;  // 006E9F41 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E9F43 add esp, 0x04
    if (c.esi == 0) {  // 006E9F48 jnz 0x006E9F4F
        c.esi = 0x922E94u;  // 006E9F4A mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E9F4F push 0xF866EE80
    c.ecx = c.esi;  // 006E9F54 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E9F5B);  // 006E9F56 call 0x0011DB70
    if (c.eax != 0) goto loc_006E9F6C;  // 006E9F5D jnz 0x006E9F6C
    Push(c, c.eax);  // 006E9F5F push eax
    Push(c, 0xF866EE80u);  // 006E9F60 push 0xF866EE80
    c.ecx = c.esi;  // 006E9F65 mov ecx, esi
    CallAt(c, 0x0011EA10, 0x006E9F6C);  // 006E9F67 call 0x0011EA10
loc_006E9F6C:
    c.xmm[0] = X86Xmm{};  // 006E9F6C xorps xmm0, xmm0
    Push(c, c.ebp);  // 006E9F6F push ebp
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006E9F70 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006E9F76 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 006E9F7F movss [esp+0x84], xmm0
    CallAt(c, 0x0011DB20, 0x006E9F8D);  // 006E9F88 call 0x0011DB20
    c.esi = c.eax;  // 006E9F8D mov esi, eax
    c.esp = c.esp + 0x4u;  // 006E9F8F add esp, 0x04
    if (c.esi == 0) {  // 006E9F94 jnz 0x006E9F9B
        c.esi = 0x922E94u;  // 006E9F96 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006E9F9B push 0xF866EE80
    c.ecx = c.esi;  // 006E9FA0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006E9FA7);  // 006E9FA2 call 0x0011DB70
    if (c.eax == 0) {  // 006E9FA9 jnz 0x006E9FB8
        Push(c, c.eax);  // 006E9FAB push eax
        Push(c, 0xF866EE80u);  // 006E9FAC push 0xF866EE80
        c.ecx = c.esi;  // 006E9FB1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006E9FB8);  // 006E9FB3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006E9FB8 mov eax, [eax]
    c.ecx = c.esp + 0x78u;  // 006E9FBA lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 006E9FBE push ecx
    Push(c, c.eax);  // 006E9FBF push eax
    Push(c, c.ebp);  // 006E9FC0 push ebp
    CallAt(c, R32(0x9228CCu), 0x006E9FC7);  // 006E9FC1 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006E9FC7 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 006E9FCA mov eax, 0x3D70A110
    Push(c, c.eax);  // 006E9FCF push eax
    Push(c, c.ecx);  // 006E9FD0 push ecx
    c.eax = c.esp;  // 006E9FD1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006E9FD3 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006E9FD7 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006E9FDE);  // 006E9FD9 call 0x0011E570
    Push(c, 0x40C00000u);  // 006E9FDE push 0x40C00000
    Push(c, 0x40000000u);  // 006E9FE3 push 0x40000000
    CallAt(c, R32(0x922238u), 0x006E9FEE);  // 006E9FE8 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006E9FEE fmul [0x0083EB9C]
    c.esp = c.esp + 0x10u;  // 006E9FF4 add esp, 0x10
    FstpF(c, c.esp + 0x60u);  // 006E9FF7 fstp [esp+0x60]
    CallAt(c, R32(0x9223C4u), 0x006EA001);  // 006E9FFB call [0x009223C4]
    c.edx = R32(c.esp + 0x60u);  // 006EA001 mov edx, [esp+0x60]
    W32(c.esp + 0x10u, c.edx);  // 006EA005 mov [esp+0x10], edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006EA009 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 006EA00D addss xmm0, [esp+0x10]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006EA013 movss [esp+0x64], xmm0
    c.esp = c.esp;  // 006EA019 lea esp, [esp]
loc_006EA020:
    CallAt(c, R32(0x9223C4u), 0x006EA026);  // 006EA020 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 006EA026 movss xmm1, dword ptr [esp+0x64]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006EA02C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006EA033 jbe 0x006EA03C
        c.eax = 0x1u;  // 006EA035 mov eax, 0x01
        goto loc_006EA03E;  // 006EA03A jmp 0x006EA03E
    }
    c.eax = 0u;  // 006EA03C xor eax, eax
loc_006EA03E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006EA03E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006EA049 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006EA312;  // 006EA04D jnp 0x006EA312
    Push(c, c.ebp);  // 006EA053 push ebp
    CallAt(c, 0x0011DB20, 0x006EA059);  // 006EA054 call 0x0011DB20
    c.esi = c.eax;  // 006EA059 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EA05B add esp, 0x04
    if (c.esi == 0) {  // 006EA060 jnz 0x006EA067
        c.esi = 0x922E94u;  // 006EA062 mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006EA067 push 0xF866EE80
    c.ecx = c.esi;  // 006EA06C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EA073);  // 006EA06E call 0x0011DB70
    if (c.eax == 0) {  // 006EA075 jnz 0x006EA084
        Push(c, c.eax);  // 006EA077 push eax
        Push(c, 0xF866EE80u);  // 006EA078 push 0xF866EE80
        c.ecx = c.esi;  // 006EA07D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EA084);  // 006EA07F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006EA084 mov eax, [eax]
    Push(c, c.eax);  // 006EA086 push eax
    CallAt(c, R32(0x922210u), 0x006EA08D);  // 006EA087 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EA08D add esp, 0x04
    if (c.eax == 0) goto loc_006EA312;  // 006EA092 jz 0x006EA312
    Push(c, c.ecx);  // 006EA098 push ecx
    c.ecx = R32(0x922E84u);  // 006EA099 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EA09F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EA0A1 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006EA0A5 push ecx
    W32(c.eax, c.ecx);  // 006EA0A6 mov [eax], ecx
    c.eax = c.esp;  // 006EA0A8 mov eax, esp
    c.edx = c.esp + 0x53u;  // 006EA0AA lea edx, [esp+0x53]
    W32(c.esp + 0x18u, c.esp);  // 006EA0AE mov [esp+0x18], esp
    Push(c, c.edx);  // 006EA0B2 push edx
    W32(c.eax, c.ebp);  // 006EA0B3 mov [eax], ebp
    CallAt(c, 0x006E4400, 0x006EA0BA);  // 006EA0B5 call 0x006E4400
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006EA0BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 006EA0BC add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_006EA305;  // 006EA0C1 jz 0x006EA305
    c.edi = R32(0x921FDCu);  // 006EA0C7 mov edi, [0x00921FDC]
    if (c.edi != 0) {  // 006EA0CF jz 0x006EA0D6
        c.edi = c.edi + 0x4u;  // 006EA0D1 add edi, 0x04
        goto loc_006EA0D8;  // 006EA0D4 jmp 0x006EA0D8
    }
    c.edi = 0u;  // 006EA0D6 xor edi, edi
loc_006EA0D8:
    Push(c, 0x8389C0u);  // 006EA0D8 push 0x8389C0
    c.ecx = c.esp + 0x3Cu;  // 006EA0DD lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x006EA0E6);  // 006EA0E1 call 0x0011EB50
    c.esi = c.eax;  // 006EA0E6 mov esi, eax
    Push(c, 0x81A8D0u);  // 006EA0E8 push 0x81A8D0
    c.ecx = c.esp + 0x6Cu;  // 006EA0ED lea ecx, [esp+0x6C]
    W8(c.esp + 0xA0u, uint8_t(0x5u));  // 006EA0F1 mov byte ptr [esp+0xA0], 0x05
    CallAt(c, 0x0011EB50, 0x006EA0FE);  // 006EA0F9 call 0x0011EB50
    c.edx = R32(c.edi);  // 006EA0FE mov edx, [edi]
    Push(c, c.esi);  // 006EA100 push esi
    c.ecx = c.esp + 0xA8u;  // 006EA101 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 006EA108 push ecx
    Push(c, c.eax);  // 006EA109 push eax
    Push(c, c.ecx);  // 006EA10A push ecx
    c.eax = c.esp;  // 006EA10B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006EA10D mov [esp+0x20], esp
    Push(c, 0x6DE470u);  // 006EA111 push 0x6DE470
    Push(c, 0x0u);  // 006EA116 push 0x00
    Push(c, 0x0u);  // 006EA118 push 0x00
    Push(c, 0x0u);  // 006EA11A push 0x00
    Push(c, 0x0u);  // 006EA11C push 0x00
    W8(c.esp + 0xC0u, uint8_t(0x6u));  // 006EA11E mov byte ptr [esp+0xC0], 0x06
    W32(c.eax, c.edx);  // 006EA126 mov [eax], edx
    CallAt(c, 0x0073AF40, 0x006EA12D);  // 006EA128 call 0x0073AF40
    c.esp = c.esp + 0x24u;  // 006EA12D add esp, 0x24
    c.ecx = c.esp + 0x68u;  // 006EA130 lea ecx, [esp+0x68]
    W8(c.esp + 0x9Cu, uint8_t(0x5u));  // 006EA134 mov byte ptr [esp+0x9C], 0x05
    CallAt(c, 0x0011D640, 0x006EA141);  // 006EA13C call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 006EA141 lea ecx, [esp+0x38]
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 006EA145 mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011D640, 0x006EA152);  // 006EA14D call 0x0011D640
    Push(c, 0x8389C0u);  // 006EA152 push 0x8389C0
    c.ecx = c.esp + 0x40u;  // 006EA157 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006EA160);  // 006EA15B call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006EA160 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x3Cu;  // 006EA168 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006EA16C push eax
    c.ecx = c.esp + 0x50u;  // 006EA16D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006EA171 push ecx
    Push(c, c.ebp);  // 006EA172 push ebp
    W8(c.esp + 0xA8u, uint8_t(0x7u));  // 006EA173 mov byte ptr [esp+0xA8], 0x07
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006EA17B movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006EA181 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006EA187 movss [esp+0x60], xmm0
    CallAt(c, R32(0x92261Cu), 0x006EA193);  // 006EA18D call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 006EA193 add esp, 0x0C
    c.ecx = c.esp + 0x3Cu;  // 006EA196 lea ecx, [esp+0x3C]
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 006EA19A mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011D640, 0x006EA1A7);  // 006EA1A2 call 0x0011D640
    Push(c, c.ecx);  // 006EA1A7 push ecx
    c.eax = c.esp;  // 006EA1A8 mov eax, esp
    c.edx = c.esp + 0x4Eu;  // 006EA1AA lea edx, [esp+0x4E]
    W32(c.esp + 0x14u, c.esp);  // 006EA1AE mov [esp+0x14], esp
    Push(c, c.edx);  // 006EA1B2 push edx
    W32(c.eax, c.ebp);  // 006EA1B3 mov [eax], ebp
    CallAt(c, 0x006E4290, 0x006EA1BA);  // 006EA1B5 call 0x006E4290
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006EA1BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006EA1BC add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 006EA1C1 push ecx
    c.eax = c.esp;  // 006EA1C2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006EA1C4 mov [esp+0x14], esp
    W32(c.eax, c.ebp);  // 006EA1C8 mov [eax], ebp
    Push(c, c.ebp);  // 006EA1CA push ebp
    if (ua != 0) {  // 006EA1CB jz 0x006EA271
        CallAt(c, 0x0011DB20, 0x006EA1D6);  // 006EA1D1 call 0x0011DB20
        c.esi = c.eax;  // 006EA1D6 mov esi, eax
        c.esp = c.esp + 0x4u;  // 006EA1D8 add esp, 0x04
        if (c.esi == 0) {  // 006EA1DD jnz 0x006EA1E4
            c.esi = 0x922E94u;  // 006EA1DF mov esi, 0x922E94
        }
        Push(c, 0xF866EE80u);  // 006EA1E4 push 0xF866EE80
        c.ecx = c.esi;  // 006EA1E9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x006EA1F0);  // 006EA1EB call 0x0011DB70
        if (c.eax == 0) {  // 006EA1F2 jnz 0x006EA201
            Push(c, c.eax);  // 006EA1F4 push eax
            Push(c, 0xF866EE80u);  // 006EA1F5 push 0xF866EE80
            c.ecx = c.esi;  // 006EA1FA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x006EA201);  // 006EA1FC call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 006EA201 mov eax, [eax]
        c.edx = R32(c.esp + 0x50u);  // 006EA203 mov edx, [esp+0x50]
        Push(c, c.ecx);  // 006EA207 push ecx
        c.ecx = c.esp;  // 006EA208 mov ecx, esp
        W32(c.ecx, c.eax);  // 006EA20A mov [ecx], eax
        W32(c.esp + 0x18u, c.esp);  // 006EA20C mov [esp+0x18], esp
        Push(c, c.ecx);  // 006EA210 push ecx
        c.eax = c.esp;  // 006EA211 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006EA213 mov [esp+0x1C], esp
        c.esp = c.esp - 0xCu;  // 006EA217 sub esp, 0x0C
        W8(c.eax, uint8_t(0x0u));  // 006EA21A mov byte ptr [eax], 0x00
        c.eax = R32(c.esp + 0x68u);  // 006EA21D mov eax, [esp+0x68]
        c.ecx = c.esp;  // 006EA221 mov ecx, esp
        W32(c.ecx, c.edx);  // 006EA223 mov [ecx], edx
        c.edx = R32(c.esp + 0x6Cu);  // 006EA225 mov edx, [esp+0x6C]
        W32(c.ecx + 0x4u, c.eax);  // 006EA229 mov [ecx+0x04], eax
        c.eax = c.esp + 0x84u;  // 006EA22C lea eax, [esp+0x84]
        Push(c, c.eax);  // 006EA233 push eax
        W32(c.ecx + 0x8u, c.edx);  // 006EA234 mov [ecx+0x08], edx
        CallAt(c, 0x006E47E0, 0x006EA23C);  // 006EA237 call 0x006E47E0
        c.edx = R32(c.esp + 0x88u);  // 006EA23C mov edx, [esp+0x88]
        c.eax = R32(c.esp + 0x8Cu);  // 006EA243 mov eax, [esp+0x8C]
        c.esp = c.esp + 0x10u;  // 006EA24A add esp, 0x10
        c.ecx = c.esp;  // 006EA24D mov ecx, esp
        W32(c.ecx, c.edx);  // 006EA24F mov [ecx], edx
        c.edx = R32(c.esp + 0x80u);  // 006EA251 mov edx, [esp+0x80]
        W32(c.ecx + 0x4u, c.eax);  // 006EA258 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 006EA25B push ecx
        c.eax = c.esp;  // 006EA25C mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 006EA25E mov [ecx+0x08], edx
        W32(c.esp + 0x20u, c.esp);  // 006EA261 mov [esp+0x20], esp
        W32(c.eax, c.ebp);  // 006EA265 mov [eax], ebp
        CallAt(c, 0x006E4030, 0x006EA26C);  // 006EA267 call 0x006E4030
        c.esp = c.esp + 0x10u;  // 006EA26C add esp, 0x10
        goto loc_006EA2DF;  // 006EA26F jmp 0x006EA2DF
    }
    CallAt(c, 0x0011DB20, 0x006EA276);  // 006EA271 call 0x0011DB20
    c.esi = c.eax;  // 006EA276 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006EA278 add esp, 0x04
    if (c.esi == 0) {  // 006EA27D jnz 0x006EA284
        c.esi = 0x922E94u;  // 006EA27F mov esi, 0x922E94
    }
    Push(c, 0xF866EE80u);  // 006EA284 push 0xF866EE80
    c.ecx = c.esi;  // 006EA289 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006EA290);  // 006EA28B call 0x0011DB70
    if (c.eax == 0) {  // 006EA292 jnz 0x006EA2A1
        Push(c, c.eax);  // 006EA294 push eax
        Push(c, 0xF866EE80u);  // 006EA295 push 0xF866EE80
        c.ecx = c.esi;  // 006EA29A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006EA2A1);  // 006EA29C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006EA2A1 mov eax, [eax]
    c.edx = R32(c.esp + 0x50u);  // 006EA2A3 mov edx, [esp+0x50]
    Push(c, c.ecx);  // 006EA2A7 push ecx
    c.ecx = c.esp;  // 006EA2A8 mov ecx, esp
    W32(c.ecx, c.eax);  // 006EA2AA mov [ecx], eax
    W32(c.esp + 0x18u, c.esp);  // 006EA2AC mov [esp+0x18], esp
    Push(c, c.ecx);  // 006EA2B0 push ecx
    c.eax = c.esp;  // 006EA2B1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006EA2B3 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 006EA2B7 sub esp, 0x0C
    W8(c.eax, uint8_t(0x1u));  // 006EA2BA mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x68u);  // 006EA2BD mov eax, [esp+0x68]
    c.ecx = c.esp;  // 006EA2C1 mov ecx, esp
    W32(c.ecx, c.edx);  // 006EA2C3 mov [ecx], edx
    c.edx = R32(c.esp + 0x6Cu);  // 006EA2C5 mov edx, [esp+0x6C]
    W32(c.ecx + 0x4u, c.eax);  // 006EA2C9 mov [ecx+0x04], eax
    c.eax = c.esp + 0xA0u;  // 006EA2CC lea eax, [esp+0xA0]
    Push(c, c.eax);  // 006EA2D3 push eax
    W32(c.ecx + 0x8u, c.edx);  // 006EA2D4 mov [ecx+0x08], edx
    CallAt(c, 0x006E47E0, 0x006EA2DC);  // 006EA2D7 call 0x006E47E0
    c.esp = c.esp + 0x1Cu;  // 006EA2DC add esp, 0x1C
loc_006EA2DF:
    Push(c, 0x3F000000u);  // 006EA2DF push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 006EA2E4 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x006EA2EF);  // 006EA2E9 call [0x00922238]
    FstpF(c, c.esp + 0x48u);  // 006EA2EF fstp [esp+0x48]
    c.ecx = R32(c.esp + 0x48u);  // 006EA2F3 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 006EA2F7 push ecx
    CallAt(c, 0x0011E4F0, 0x006EA2FD);  // 006EA2F8 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006EA2FD add esp, 0x0C
    goto loc_006EA020;  // 006EA300 jmp 0x006EA020
loc_006EA305:
    Push(c, 0x3E800000u);  // 006EA305 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006EA30F);  // 006EA30A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006EA30F add esp, 0x04
loc_006EA312:
    Push(c, 0x40800000u);  // 006EA312 push 0x40800000
    Push(c, 0x3F800000u);  // 006EA317 push 0x3F800000
    CallAt(c, R32(0x922238u), 0x006EA322);  // 006EA31C call [0x00922238]
    FstpF(c, c.esp + 0x48u);  // 006EA322 fstp [esp+0x48]
    c.edx = R32(c.esp + 0x48u);  // 006EA326 mov edx, [esp+0x48]
    Push(c, c.edx);  // 006EA32A push edx
    CallAt(c, 0x0011E4F0, 0x006EA330);  // 006EA32B call 0x0011E4F0
    c.eax = c.esp + 0x90u;  // 006EA330 lea eax, [esp+0x90]
    Push(c, 0x8115CCu);  // 006EA337 push 0x8115CC
    Push(c, c.eax);  // 006EA33C push eax
    CallAt(c, 0x0011D890, 0x006EA342);  // 006EA33D call 0x0011D890
    c.eax = R32(c.eax);  // 006EA342 mov eax, [eax]
    Push(c, c.eax);  // 006EA344 push eax
    Push(c, c.ebp);  // 006EA345 push ebp
    CallAt(c, R32(0x9221A4u), 0x006EA34C);  // 006EA346 call [0x009221A4]
    c.eax = R32(c.esp + 0x30u);  // 006EA34C mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006EA350 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 006EA355 mov byte ptr [esp+0x9C], 0x02
    if (ua != 0) {  // 006EA35D jz 0x006EA368
        Push(c, c.eax);  // 006EA35F push eax
        CallAt(c, 0x002F5E10, 0x006EA365);  // 006EA360 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EA365 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006EA368 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 006EA36E mov byte ptr [esp+0x9C], 0x01
    if (ua != 0) {  // 006EA376 jz 0x006EA381
        Push(c, c.eax);  // 006EA378 push eax
        CallAt(c, 0x002F5E10, 0x006EA37E);  // 006EA379 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EA37E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006EA381 mov eax, [esp+0x2C]
    zf = c.eax == 0;  // 006EA385 test eax, eax
    goto loc_006E9ECE;  // 006EA387 jmp 0x006E9ECE
loc_006EA38C:
    Push(c, 0x3E800000u);  // 006EA38C push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006EA396);  // 006EA391 call 0x0011E4F0
    c.eax = R32(c.esp + 0x18u);  // 006EA396 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006EA39A add esp, 0x04
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 006EA39F mov byte ptr [esp+0x9C], 0x02
    if (ua != 0) {  // 006EA3A7 jz 0x006EA3B2
        Push(c, c.eax);  // 006EA3A9 push eax
        CallAt(c, 0x002F5E10, 0x006EA3AF);  // 006EA3AA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EA3AF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006EA3B2 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 006EA3B8 mov byte ptr [esp+0x9C], 0x01
    if (ua != 0) {  // 006EA3C0 jz 0x006EA3CB
        Push(c, c.eax);  // 006EA3C2 push eax
        CallAt(c, 0x002F5E10, 0x006EA3C8);  // 006EA3C3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EA3C8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006EA3CB mov eax, [esp+0x2C]
    ua = c.eax;
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 006EA3D1 mov byte ptr [esp+0x9C], 0x00
    if (ua == 0) goto loc_006E99F3;  // 006EA3D9 jz 0x006E99F3
    Push(c, c.eax);  // 006EA3DF push eax
    CallAt(c, 0x002F5E10, 0x006EA3E5);  // 006EA3E0 call 0x002F5E10
    goto loc_006E99F0;  // 006EA3E5 jmp 0x006E99F0
}

// BroLvl_mons1_DynArray_Resize_he5d3774f_fx_1 (006EB96D): calls DynArray_Resize, ScrField_he5d3774f, DynArray_Resize, the script interface's GScr_PlaySound, DynArray_Resize4_PROLOGUE, ScrWait_NotifyName ("fx_1"), DynArray_Resize4_PROLOGUE, the script interface's GScr_FreeSound, Scr_GetEntArray ("fxid_1"), DynArray_Resize, ScrField_he5d3774f, DynArray_Resize, the script interface's GScr_PlaySound, DynArray_Resize4_PROLOGUE, Scr_GetEntArray ("fxid_2"), ScrWait_NotifyName ("fx_2"), DynArray_Resize, ScrField_he5d3774f, DynArray_Resize, the script interface's GScr_PlaySound, DynArray_Resize4_PROLOGUE, ScrWait_NotifyName ("fx_3"), DynArray_Resize4_PROLOGUE, the script interface's GScr_FreeSound, Scr_GetEntArray ("fxid_3"), DynArray_Resize, ScrField_he5d3774f, DynArray_Resize, the script interface's GScr_PlaySound, DynArray_Resize4_PROLOGUE, ScrWait_NotifyName ("fx_4"), DynArray_Resize4_PROLOGUE, the script interface's GScr_FreeSound, DynArray_Resize4_PROLOGUE, the script interface's GScr_FreeSound, Scr_Free (8 times); sets to 1 the byte +0x80 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DynArray_Resize_he5d3774f_fx_1(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 006EB96D lea ecx, [ecx]
loc_006EB970:
    c.eax = c.esi - 0x1u;  // 006EB970 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006EB975 jnb 0x006EB97F
        c.eax = R32(c.esp + 0x3Cu);  // 006EB977 mov eax, [esp+0x3C]
        c.eax = c.eax + c.edi;  // 006EB97B add eax, edi
        goto loc_006EB994;  // 006EB97D jmp 0x006EB994
    }
    c.ecx = c.esi + 0x3u;  // 006EB97F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EB982 push ecx
    Push(c, c.esi);  // 006EB983 push esi
    c.ecx = c.esp + 0x44u;  // 006EB984 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006EB98D);  // 006EB988 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006EB98D mov edx, [esp+0x3C]
    c.eax = c.edi + c.edx * 1;  // 006EB991 lea eax, [edi+edx*1]
loc_006EB994:
    c.eax = R32(c.eax);  // 006EB994 mov eax, [eax]
    Push(c, c.ecx);  // 006EB996 push ecx
    c.ecx = c.esp;  // 006EB997 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EB999 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006EB99D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EB9A4);  // 006EB99F call 0x00191770
    c.ecx = R32(c.esp + 0x48u);  // 006EB9A4 mov ecx, [esp+0x48]
    c.ebp = c.eax;  // 006EB9A8 mov ebp, eax
    c.eax = c.esi - 0x1u;  // 006EB9AA lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 006EB9AD add esp, 0x04
    if (c.eax < c.ecx) {  // 006EB9B2 jnb 0x006EB9BD
        c.ecx = R32(c.esp + 0x3Cu);  // 006EB9B4 mov ecx, [esp+0x3C]
        c.eax = c.edi + c.ecx * 1;  // 006EB9B8 lea eax, [edi+ecx*1]
        goto loc_006EB9D1;  // 006EB9BB jmp 0x006EB9D1
    }
    c.edx = c.esi + 0x3u;  // 006EB9BD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EB9C0 push edx
    Push(c, c.esi);  // 006EB9C1 push esi
    c.ecx = c.esp + 0x44u;  // 006EB9C2 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006EB9CB);  // 006EB9C6 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 006EB9CB mov eax, [esp+0x3C]
    c.eax = c.eax + c.edi;  // 006EB9CF add eax, edi
loc_006EB9D1:
    c.eax = R32(c.eax);  // 006EB9D1 mov eax, [eax]
    Push(c, c.ebx);  // 006EB9D3 push ebx
    Push(c, c.ebx);  // 006EB9D4 push ebx
    Push(c, c.ebx);  // 006EB9D5 push ebx
    Push(c, c.ebp);  // 006EB9D6 push ebp
    Push(c, c.eax);  // 006EB9D7 push eax
    CallAt(c, R32(0x9221DCu), 0x006EB9DE);  // 006EB9D8 call [0x009221DC]
    c.ecx = R32(c.esp + 0x88u);  // 006EB9DE mov ecx, [esp+0x88]
    c.ebp = c.eax;  // 006EB9E5 mov ebp, eax
    c.eax = c.esi - 0x1u;  // 006EB9E7 lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 006EB9EA add esp, 0x14
    if (c.eax < c.ecx) {  // 006EB9EF jnb 0x006EB9FA
        c.ecx = R32(c.esp + 0x6Cu);  // 006EB9F1 mov ecx, [esp+0x6C]
        c.eax = c.edi + c.ecx * 1;  // 006EB9F5 lea eax, [edi+ecx*1]
        goto loc_006EBA0E;  // 006EB9F8 jmp 0x006EBA0E
    }
    c.edx = c.esi + 0x3u;  // 006EB9FA lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EB9FD push edx
    Push(c, c.esi);  // 006EB9FE push esi
    c.ecx = c.esp + 0x74u;  // 006EB9FF lea ecx, [esp+0x74]
    CallAt(c, 0x0045CAD0, 0x006EBA08);  // 006EBA03 call 0x0045CAD0
    c.eax = R32(c.esp + 0x6Cu);  // 006EBA08 mov eax, [esp+0x6C]
    c.eax = c.eax + c.edi;  // 006EBA0C add eax, edi
loc_006EBA0E:
    c.esi = c.esi + 1u;  // 006EBA0E inc esi
    W32(c.eax, c.ebp);  // 006EBA0F mov [eax], ebp
    c.ecx = R32(c.esp + 0x44u);  // 006EBA11 mov ecx, [esp+0x44]
    c.eax = 0u;  // 006EBA15 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBA17 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBA1A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBA1F setl al
    if (c.eax != c.ebx) goto loc_006EB970;  // 006EBA24 jnz 0x006EB970
    c.eax = R32(0x921FDCu);  // 006EBA2A mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EBA31 jz 0x006EBA38
        c.ecx = c.eax + 0x4u;  // 006EBA33 lea ecx, [eax+0x04]
        goto loc_006EBA3A;  // 006EBA36 jmp 0x006EBA3A
    }
    c.ecx = 0u;  // 006EBA38 xor ecx, ecx
loc_006EBA3A:
    Push(c, 0x81B060u);  // 006EBA3A push 0x81B060
    Push(c, c.ecx);  // 006EBA3F push ecx
    c.ecx = R32(c.ecx);  // 006EBA40 mov ecx, [ecx]
    c.eax = c.esp;  // 006EBA42 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBA44 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBA48 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBA4F);  // 006EBA4A call 0x0011E750
    c.edi = R32(c.esp + 0x7Cu);  // 006EBA4F mov edi, [esp+0x7C]
    c.eax = 0u;  // 006EBA53 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBA55 add esp, 0x08
    c.esi = 0u;  // 006EBA58 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 006EBA5C setnle al
    if (c.eax == c.ebx) goto loc_006EBA9E;  // 006EBA61 jz 0x006EBA9E
    c.ebp = R32(c.esp + 0x6Cu);  // 006EBA63 mov ebp, [esp+0x6C]
loc_006EBA67:
    if (c.esi >= c.edi) {  // 006EBA69 jb 0x006EBA84
        c.eax = c.esi + 0x1u;  // 006EBA6B lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBA6E lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBA71 push edx
        Push(c, c.eax);  // 006EBA72 push eax
        c.ecx = c.esp + 0x74u;  // 006EBA73 lea ecx, [esp+0x74]
        CallAt(c, 0x0045CAD0, 0x006EBA7C);  // 006EBA77 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x6Cu);  // 006EBA7C mov ebp, [esp+0x6C]
        c.edi = R32(c.esp + 0x74u);  // 006EBA80 mov edi, [esp+0x74]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 006EBA84 mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 006EBA88 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBA8F);  // 006EBA89 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBA8F add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBA92 inc esi
    c.eax = 0u;  // 006EBA93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBA97 setl al
    if (c.eax != c.ebx) goto loc_006EBA67;  // 006EBA9C jnz 0x006EBA67
loc_006EBA9E:
    Push(c, 0x81B058u);  // 006EBA9E push 0x81B058
    c.ecx = c.esp + 0x14u;  // 006EBAA3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBAAC);  // 006EBAA7 call 0x0011EB50
    Push(c, c.ebx);  // 006EBAAC push ebx
    c.ecx = c.esp + 0x34u;  // 006EBAAD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006EBAB1 push ecx
    c.eax = 0x93C97595u;  // 006EBAB2 mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBAB7 push eax
    c.edx = c.esp + 0x1Cu;  // 006EBAB8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBABC push edx
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 006EBABD mov byte ptr [esp+0x90], 0x06
    CallAt(c, 0x0011F5D0, 0x006EBACA);  // 006EBAC5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBACA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBACD lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006EBAD1 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D640, 0x006EBADE);  // 006EBAD9 call 0x0011D640
    W32(c.esp + 0x60u, c.ebx);  // 006EBADE mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 006EBAE2 mov [esp+0x64], ebx
    W32(c.esp + 0x68u, c.ebx);  // 006EBAE6 mov [esp+0x68], ebx
    c.ecx = R32(c.esp + 0x38u);  // 006EBAEA mov ecx, [esp+0x38]
    c.eax = 0u;  // 006EBAEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EBAF2 setnle al
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBAF5 mov byte ptr [esp+0x80], 0x07
    if (c.eax == c.ebx) goto loc_006EBBC4;  // 006EBAFF jz 0x006EBBC4
    c.edi = 0u;  // 006EBB05 xor edi, edi
    c.esi = 0x1u;  // 006EBB07 mov esi, 0x01
    c.esp = c.esp;  // 006EBB0C lea esp, [esp]
loc_006EBB10:
    c.ebx = c.esi - 0x1u;  // 006EBB10 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBB15 jnb 0x006EBB1F
        c.eax = R32(c.esp + 0x30u);  // 006EBB17 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 006EBB1B add eax, edi
        goto loc_006EBB34;  // 006EBB1D jmp 0x006EBB34
    }
    c.ecx = c.esi + 0x3u;  // 006EBB1F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBB22 push ecx
    Push(c, c.esi);  // 006EBB23 push esi
    c.ecx = c.esp + 0x38u;  // 006EBB24 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006EBB2D);  // 006EBB28 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006EBB2D mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 006EBB31 lea eax, [edi+edx*1]
loc_006EBB34:
    c.eax = R32(c.eax);  // 006EBB34 mov eax, [eax]
    Push(c, c.ecx);  // 006EBB36 push ecx
    c.ecx = c.esp;  // 006EBB37 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EBB39 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006EBB3D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EBB44);  // 006EBB3F call 0x00191770
    c.ebp = c.eax;  // 006EBB44 mov ebp, eax
    c.eax = R32(c.esp + 0x3Cu);  // 006EBB46 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 006EBB4A add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBB4F jnb 0x006EBB5A
        c.ecx = R32(c.esp + 0x30u);  // 006EBB51 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 006EBB55 lea eax, [edi+ecx*1]
        goto loc_006EBB6E;  // 006EBB58 jmp 0x006EBB6E
    }
    c.edx = c.esi + 0x3u;  // 006EBB5A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBB5D push edx
    Push(c, c.esi);  // 006EBB5E push esi
    c.ecx = c.esp + 0x38u;  // 006EBB5F lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006EBB68);  // 006EBB63 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006EBB68 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 006EBB6C add eax, edi
loc_006EBB6E:
    c.eax = R32(c.eax);  // 006EBB6E mov eax, [eax]
    Push(c, 0x0u);  // 006EBB70 push 0x00
    Push(c, 0x0u);  // 006EBB72 push 0x00
    Push(c, 0x0u);  // 006EBB74 push 0x00
    Push(c, c.ebp);  // 006EBB76 push ebp
    Push(c, c.eax);  // 006EBB77 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBB7E);  // 006EBB78 call [0x009221DC]
    c.ebp = c.eax;  // 006EBB7E mov ebp, eax
    c.eax = R32(c.esp + 0x7Cu);  // 006EBB80 mov eax, [esp+0x7C]
    c.esp = c.esp + 0x14u;  // 006EBB84 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBB89 jnb 0x006EBB94
        c.ecx = R32(c.esp + 0x60u);  // 006EBB8B mov ecx, [esp+0x60]
        c.eax = c.edi + c.ecx * 1;  // 006EBB8F lea eax, [edi+ecx*1]
        goto loc_006EBBA8;  // 006EBB92 jmp 0x006EBBA8
    }
    c.edx = c.esi + 0x3u;  // 006EBB94 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBB97 push edx
    Push(c, c.esi);  // 006EBB98 push esi
    c.ecx = c.esp + 0x68u;  // 006EBB99 lea ecx, [esp+0x68]
    CallAt(c, 0x0045CAD0, 0x006EBBA2);  // 006EBB9D call 0x0045CAD0
    c.eax = R32(c.esp + 0x60u);  // 006EBBA2 mov eax, [esp+0x60]
    c.eax = c.eax + c.edi;  // 006EBBA6 add eax, edi
loc_006EBBA8:
    c.esi = c.esi + 1u;  // 006EBBA8 inc esi
    W32(c.eax, c.ebp);  // 006EBBA9 mov [eax], ebp
    c.ecx = R32(c.esp + 0x38u);  // 006EBBAB mov ecx, [esp+0x38]
    c.eax = 0u;  // 006EBBAF xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBBB1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBBB4 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBBB9 setl al
    if (c.eax != 0) goto loc_006EBB10;  // 006EBBBE jnz 0x006EBB10
loc_006EBBC4:
    Push(c, 0x81B050u);  // 006EBBC4 push 0x81B050
    c.ecx = c.esp + 0x14u;  // 006EBBC9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBBD2);  // 006EBBCD call 0x0011EB50
    c.esi = 0u;  // 006EBBD2 xor esi, esi
    Push(c, c.esi);  // 006EBBD4 push esi
    c.ecx = c.esp + 0x28u;  // 006EBBD5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006EBBD9 push ecx
    c.eax = 0x93C97595u;  // 006EBBDA mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBBDF push eax
    c.edx = c.esp + 0x1Cu;  // 006EBBE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBBE4 push edx
    W8(c.esp + 0x90u, uint8_t(0x8u));  // 006EBBE5 mov byte ptr [esp+0x90], 0x08
    CallAt(c, 0x0011F5D0, 0x006EBBF2);  // 006EBBED call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBBF2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBBF5 lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBBF9 mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011D640, 0x006EBC06);  // 006EBC01 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EBC06 mov eax, [0x00921FDC]
    if (c.eax != c.esi) {  // 006EBC0D jz 0x006EBC14
        c.ecx = c.eax + 0x4u;  // 006EBC0F lea ecx, [eax+0x04]
        goto loc_006EBC16;  // 006EBC12 jmp 0x006EBC16
    }
    c.ecx = 0u;  // 006EBC14 xor ecx, ecx
loc_006EBC16:
    Push(c, 0x81B048u);  // 006EBC16 push 0x81B048
    Push(c, c.ecx);  // 006EBC1B push ecx
    c.ecx = R32(c.ecx);  // 006EBC1C mov ecx, [ecx]
    c.eax = c.esp;  // 006EBC1E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBC20 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBC24 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBC2B);  // 006EBC26 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006EBC2B add esp, 0x08
    W32(c.esp + 0x48u, c.esi);  // 006EBC2E mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 006EBC32 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 006EBC36 mov [esp+0x50], esi
    c.ecx = R32(c.esp + 0x2Cu);  // 006EBC3A mov ecx, [esp+0x2C]
    c.eax = 0u;  // 006EBC3E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006EBC42 setnle al
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBC45 mov byte ptr [esp+0x80], 0x09
    if (c.eax == c.esi) goto loc_006EBD17;  // 006EBC4F jz 0x006EBD17
    c.edi = 0u;  // 006EBC55 xor edi, edi
    c.esi = 0x1u;  // 006EBC57 mov esi, 0x01
    c.esp = c.esp;  // 006EBC5C lea esp, [esp]
loc_006EBC60:
    c.ebx = c.esi - 0x1u;  // 006EBC60 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBC65 jnb 0x006EBC70
        c.edx = R32(c.esp + 0x24u);  // 006EBC67 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 006EBC6B lea eax, [edi+edx*1]
        goto loc_006EBC85;  // 006EBC6E jmp 0x006EBC85
    }
    c.eax = c.esi + 0x3u;  // 006EBC70 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EBC73 push eax
    Push(c, c.esi);  // 006EBC74 push esi
    c.ecx = c.esp + 0x2Cu;  // 006EBC75 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006EBC7E);  // 006EBC79 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006EBC7E mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 006EBC82 lea eax, [edi+ecx*1]
loc_006EBC85:
    c.edx = R32(c.eax);  // 006EBC85 mov edx, [eax]
    Push(c, c.ecx);  // 006EBC87 push ecx
    c.ecx = c.esp;  // 006EBC88 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EBC8A mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 006EBC8E mov [ecx], edx
    CallAt(c, 0x00191770, 0x006EBC95);  // 006EBC90 call 0x00191770
    c.ebp = c.eax;  // 006EBC95 mov ebp, eax
    c.eax = R32(c.esp + 0x30u);  // 006EBC97 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 006EBC9B add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBCA0 jnb 0x006EBCAA
        c.eax = R32(c.esp + 0x24u);  // 006EBCA2 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 006EBCA6 add eax, edi
        goto loc_006EBCBF;  // 006EBCA8 jmp 0x006EBCBF
    }
    c.ecx = c.esi + 0x3u;  // 006EBCAA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBCAD push ecx
    Push(c, c.esi);  // 006EBCAE push esi
    c.ecx = c.esp + 0x2Cu;  // 006EBCAF lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006EBCB8);  // 006EBCB3 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 006EBCB8 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 006EBCBC lea eax, [edi+edx*1]
loc_006EBCBF:
    c.eax = R32(c.eax);  // 006EBCBF mov eax, [eax]
    Push(c, 0x0u);  // 006EBCC1 push 0x00
    Push(c, 0x0u);  // 006EBCC3 push 0x00
    Push(c, 0x0u);  // 006EBCC5 push 0x00
    Push(c, c.ebp);  // 006EBCC7 push ebp
    Push(c, c.eax);  // 006EBCC8 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBCCF);  // 006EBCC9 call [0x009221DC]
    c.ebp = c.eax;  // 006EBCCF mov ebp, eax
    c.eax = R32(c.esp + 0x64u);  // 006EBCD1 mov eax, [esp+0x64]
    c.esp = c.esp + 0x14u;  // 006EBCD5 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBCDA jnb 0x006EBCE4
        c.eax = R32(c.esp + 0x48u);  // 006EBCDC mov eax, [esp+0x48]
        c.eax = c.eax + c.edi;  // 006EBCE0 add eax, edi
        goto loc_006EBCF9;  // 006EBCE2 jmp 0x006EBCF9
    }
    c.ecx = c.esi + 0x3u;  // 006EBCE4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBCE7 push ecx
    Push(c, c.esi);  // 006EBCE8 push esi
    c.ecx = c.esp + 0x50u;  // 006EBCE9 lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x006EBCF2);  // 006EBCED call 0x0045CAD0
    c.edx = R32(c.esp + 0x48u);  // 006EBCF2 mov edx, [esp+0x48]
    c.eax = c.edi + c.edx * 1;  // 006EBCF6 lea eax, [edi+edx*1]
loc_006EBCF9:
    c.esi = c.esi + 1u;  // 006EBCF9 inc esi
    W32(c.eax, c.ebp);  // 006EBCFA mov [eax], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 006EBCFC mov ecx, [esp+0x2C]
    c.edx = 0u;  // 006EBD00 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006EBD02 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006EBD05 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBD0A setl dl
    c.eax = c.edx;  // 006EBD0D mov eax, edx
    if (c.eax != 0) goto loc_006EBC60;  // 006EBD11 jnz 0x006EBC60
loc_006EBD17:
    c.eax = R32(0x921FDCu);  // 006EBD17 mov eax, [0x00921FDC]
    c.ebp = 0u;  // 006EBD1C xor ebp, ebp
    if (c.eax != c.ebp) {  // 006EBD20 jz 0x006EBD27
        c.ecx = c.eax + 0x4u;  // 006EBD22 lea ecx, [eax+0x04]
        goto loc_006EBD29;  // 006EBD25 jmp 0x006EBD29
    }
    c.ecx = 0u;  // 006EBD27 xor ecx, ecx
loc_006EBD29:
    Push(c, 0x81B040u);  // 006EBD29 push 0x81B040
    Push(c, c.ecx);  // 006EBD2E push ecx
    c.ecx = R32(c.ecx);  // 006EBD2F mov ecx, [ecx]
    c.eax = c.esp;  // 006EBD31 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBD33 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBD37 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBD3E);  // 006EBD39 call 0x0011E750
    c.edi = R32(c.esp + 0x70u);  // 006EBD3E mov edi, [esp+0x70]
    c.eax = 0u;  // 006EBD42 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBD44 add esp, 0x08
    c.esi = 0u;  // 006EBD47 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 006EBD4B setnle al
    if (c.eax == c.ebp) goto loc_006EBD8C;  // 006EBD50 jz 0x006EBD8C
    c.ebx = R32(c.esp + 0x60u);  // 006EBD52 mov ebx, [esp+0x60]
loc_006EBD56:
    if (c.esi >= c.edi) {  // 006EBD58 jb 0x006EBD73
        c.eax = c.esi + 0x1u;  // 006EBD5A lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBD5D lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBD60 push edx
        Push(c, c.eax);  // 006EBD61 push eax
        c.ecx = c.esp + 0x68u;  // 006EBD62 lea ecx, [esp+0x68]
        CallAt(c, 0x0045CAD0, 0x006EBD6B);  // 006EBD66 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x60u);  // 006EBD6B mov ebx, [esp+0x60]
        c.edi = R32(c.esp + 0x68u);  // 006EBD6F mov edi, [esp+0x68]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 006EBD73 mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 006EBD76 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBD7D);  // 006EBD77 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBD7D add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBD80 inc esi
    c.eax = 0u;  // 006EBD81 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBD85 setl al
    if (c.eax != c.ebp) goto loc_006EBD56;  // 006EBD8A jnz 0x006EBD56
loc_006EBD8C:
    Push(c, 0x81B038u);  // 006EBD8C push 0x81B038
    c.ecx = c.esp + 0x14u;  // 006EBD91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBD9A);  // 006EBD95 call 0x0011EB50
    Push(c, c.ebp);  // 006EBD9A push ebp
    c.ecx = c.esp + 0x1Cu;  // 006EBD9B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006EBD9F push ecx
    c.eax = 0x93C97595u;  // 006EBDA0 mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBDA5 push eax
    c.edx = c.esp + 0x1Cu;  // 006EBDA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBDAA push edx
    W8(c.esp + 0x90u, uint8_t(0xAu));  // 006EBDAB mov byte ptr [esp+0x90], 0x0A
    CallAt(c, 0x0011F5D0, 0x006EBDB8);  // 006EBDB3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBDB8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBDBB lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBDBF mov byte ptr [esp+0x80], 0x09
    CallAt(c, 0x0011D640, 0x006EBDCC);  // 006EBDC7 call 0x0011D640
    W32(c.esp + 0x54u, c.ebp);  // 006EBDCC mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 006EBDD0 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 006EBDD4 mov [esp+0x5C], ebp
    c.ecx = R32(c.esp + 0x20u);  // 006EBDD8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EBDDC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006EBDE0 setnle al
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 006EBDE3 mov byte ptr [esp+0x80], 0x0B
    if (c.eax == c.ebp) goto loc_006EBEB4;  // 006EBDED jz 0x006EBEB4
    c.edi = 0u;  // 006EBDF3 xor edi, edi
    c.esi = 0x1u;  // 006EBDF5 mov esi, 0x01
    c.ebx = c.ebx;  // 006EBDFA lea ebx, [ebx]
loc_006EBE00:
    c.ebx = c.esi - 0x1u;  // 006EBE00 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBE05 jnb 0x006EBE0F
        c.eax = R32(c.esp + 0x18u);  // 006EBE07 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 006EBE0B add eax, edi
        goto loc_006EBE24;  // 006EBE0D jmp 0x006EBE24
    }
    c.ecx = c.esi + 0x3u;  // 006EBE0F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBE12 push ecx
    Push(c, c.esi);  // 006EBE13 push esi
    c.ecx = c.esp + 0x20u;  // 006EBE14 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006EBE1D);  // 006EBE18 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006EBE1D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 006EBE21 lea eax, [edi+edx*1]
loc_006EBE24:
    c.eax = R32(c.eax);  // 006EBE24 mov eax, [eax]
    Push(c, c.ecx);  // 006EBE26 push ecx
    c.ecx = c.esp;  // 006EBE27 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBE29 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 006EBE2D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EBE34);  // 006EBE2F call 0x00191770
    c.ebp = c.eax;  // 006EBE34 mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 006EBE36 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006EBE3A add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBE3F jnb 0x006EBE4A
        c.ecx = R32(c.esp + 0x18u);  // 006EBE41 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006EBE45 lea eax, [edi+ecx*1]
        goto loc_006EBE5E;  // 006EBE48 jmp 0x006EBE5E
    }
    c.edx = c.esi + 0x3u;  // 006EBE4A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBE4D push edx
    Push(c, c.esi);  // 006EBE4E push esi
    c.ecx = c.esp + 0x20u;  // 006EBE4F lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006EBE58);  // 006EBE53 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006EBE58 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006EBE5C add eax, edi
loc_006EBE5E:
    c.eax = R32(c.eax);  // 006EBE5E mov eax, [eax]
    Push(c, 0x0u);  // 006EBE60 push 0x00
    Push(c, 0x0u);  // 006EBE62 push 0x00
    Push(c, 0x0u);  // 006EBE64 push 0x00
    Push(c, c.ebp);  // 006EBE66 push ebp
    Push(c, c.eax);  // 006EBE67 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBE6E);  // 006EBE68 call [0x009221DC]
    c.ebp = c.eax;  // 006EBE6E mov ebp, eax
    c.eax = R32(c.esp + 0x70u);  // 006EBE70 mov eax, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 006EBE74 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBE79 jnb 0x006EBE84
        c.ecx = R32(c.esp + 0x54u);  // 006EBE7B mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 006EBE7F lea eax, [edi+ecx*1]
        goto loc_006EBE98;  // 006EBE82 jmp 0x006EBE98
    }
    c.edx = c.esi + 0x3u;  // 006EBE84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBE87 push edx
    Push(c, c.esi);  // 006EBE88 push esi
    c.ecx = c.esp + 0x5Cu;  // 006EBE89 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CAD0, 0x006EBE92);  // 006EBE8D call 0x0045CAD0
    c.eax = R32(c.esp + 0x54u);  // 006EBE92 mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 006EBE96 add eax, edi
loc_006EBE98:
    c.esi = c.esi + 1u;  // 006EBE98 inc esi
    W32(c.eax, c.ebp);  // 006EBE99 mov [eax], ebp
    c.ecx = R32(c.esp + 0x20u);  // 006EBE9B mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EBE9F xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBEA1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBEA4 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBEA9 setl al
    if (c.eax != 0) goto loc_006EBE00;  // 006EBEAE jnz 0x006EBE00
loc_006EBEB4:
    c.eax = R32(0x921FDCu);  // 006EBEB4 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EBEBB jz 0x006EBEC2
        c.ecx = c.eax + 0x4u;  // 006EBEBD lea ecx, [eax+0x04]
        goto loc_006EBEC4;  // 006EBEC0 jmp 0x006EBEC4
    }
    c.ecx = 0u;  // 006EBEC2 xor ecx, ecx
loc_006EBEC4:
    Push(c, 0x81B030u);  // 006EBEC4 push 0x81B030
    Push(c, c.ecx);  // 006EBEC9 push ecx
    c.ecx = R32(c.ecx);  // 006EBECA mov ecx, [ecx]
    c.eax = c.esp;  // 006EBECC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006EBECE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006EBED2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBED9);  // 006EBED4 call 0x0011E750
    c.edi = R32(c.esp + 0x58u);  // 006EBED9 mov edi, [esp+0x58]
    c.ebp = R32(c.esp + 0x50u);  // 006EBEDD mov ebp, [esp+0x50]
    c.eax = 0u;  // 006EBEE1 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBEE3 add esp, 0x08
    c.esi = 0u;  // 006EBEE6 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006EBEEA setnle al
    if (c.eax == 0) goto loc_006EBF28;  // 006EBEEF jz 0x006EBF28
loc_006EBEF1:
    if (c.esi >= c.edi) {  // 006EBEF3 jb 0x006EBF0E
        c.eax = c.esi + 0x1u;  // 006EBEF5 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBEF8 lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBEFB push edx
        Push(c, c.eax);  // 006EBEFC push eax
        c.ecx = c.esp + 0x50u;  // 006EBEFD lea ecx, [esp+0x50]
        CallAt(c, 0x0045CAD0, 0x006EBF06);  // 006EBF01 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x48u);  // 006EBF06 mov ebp, [esp+0x48]
        c.edi = R32(c.esp + 0x50u);  // 006EBF0A mov edi, [esp+0x50]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 006EBF0E mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 006EBF12 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBF19);  // 006EBF13 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBF19 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBF1C inc esi
    c.eax = 0u;  // 006EBF1D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBF21 setl al
    if (c.eax != 0) goto loc_006EBEF1;  // 006EBF26 jnz 0x006EBEF1
loc_006EBF28:
    c.edi = R32(c.esp + 0x5Cu);  // 006EBF28 mov edi, [esp+0x5C]
    c.ebx = R32(c.esp + 0x54u);  // 006EBF2C mov ebx, [esp+0x54]
    c.eax = 0u;  // 006EBF30 xor eax, eax
    c.esi = 0u;  // 006EBF32 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006EBF36 setnle al
    if (c.eax == 0) goto loc_006EBF76;  // 006EBF3B jz 0x006EBF76
    c.ecx = c.ecx;  // 006EBF3D lea ecx, [ecx]
loc_006EBF40:
    if (c.esi >= c.edi) {  // 006EBF42 jb 0x006EBF5D
        c.eax = c.esi + 0x1u;  // 006EBF44 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006EBF47 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006EBF4A push ecx
        Push(c, c.eax);  // 006EBF4B push eax
        c.ecx = c.esp + 0x5Cu;  // 006EBF4C lea ecx, [esp+0x5C]
        CallAt(c, 0x0045CAD0, 0x006EBF55);  // 006EBF50 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x54u);  // 006EBF55 mov ebx, [esp+0x54]
        c.edi = R32(c.esp + 0x5Cu);  // 006EBF59 mov edi, [esp+0x5C]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 006EBF5D mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 006EBF60 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBF67);  // 006EBF61 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBF67 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBF6A inc esi
    c.eax = 0u;  // 006EBF6B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBF6F setl al
    if (c.eax != 0) goto loc_006EBF40;  // 006EBF74 jnz 0x006EBF40
loc_006EBF76:
    ua = c.ebx;
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBF78 mov byte ptr [esp+0x80], 0x09
    if (ua != 0) {  // 006EBF80 jz 0x006EBF8B
        Push(c, c.ebx);  // 006EBF82 push ebx
        CallAt(c, 0x002F5E10, 0x006EBF88);  // 006EBF83 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBF88 add esp, 0x04
    }
    ua = c.ebp;
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBF8D mov byte ptr [esp+0x80], 0x07
    if (ua != 0) {  // 006EBF95 jz 0x006EBFA0
        Push(c, c.ebp);  // 006EBF97 push ebp
        CallAt(c, 0x002F5E10, 0x006EBF9D);  // 006EBF98 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBF9D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 006EBFA0 mov eax, [esp+0x60]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006EBFA6 mov byte ptr [esp+0x80], 0x05
    if (ua != 0) {  // 006EBFAE jz 0x006EBFB9
        Push(c, c.eax);  // 006EBFB0 push eax
        CallAt(c, 0x002F5E10, 0x006EBFB6);  // 006EBFB1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFB6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x6Cu);  // 006EBFB9 mov eax, [esp+0x6C]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 006EBFBF mov byte ptr [esp+0x80], 0x03
    if (ua != 0) {  // 006EBFC7 jz 0x006EBFD2
        Push(c, c.eax);  // 006EBFC9 push eax
        CallAt(c, 0x002F5E10, 0x006EBFCF);  // 006EBFCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFCF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 006EBFD2 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 006EBFD8 mov byte ptr [esp+0x80], 0x02
    if (ua != 0) {  // 006EBFE0 jz 0x006EBFEB
        Push(c, c.eax);  // 006EBFE2 push eax
        CallAt(c, 0x002F5E10, 0x006EBFE8);  // 006EBFE3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFE8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 006EBFEB mov eax, [esp+0x24]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 006EBFF1 mov byte ptr [esp+0x80], 0x01
    if (ua != 0) {  // 006EBFF9 jz 0x006EC004
        Push(c, c.eax);  // 006EBFFB push eax
        CallAt(c, 0x002F5E10, 0x006EC001);  // 006EBFFC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC001 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006EC004 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 006EC00A mov byte ptr [esp+0x80], 0x00
    if (ua != 0) {  // 006EC012 jz 0x006EC01D
        Push(c, c.eax);  // 006EC014 push eax
        CallAt(c, 0x002F5E10, 0x006EC01A);  // 006EC015 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC01A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006EC01D mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 006EC023 mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != 0) {  // 006EC02E jz 0x006EC039
        Push(c, c.eax);  // 006EC030 push eax
        CallAt(c, 0x002F5E10, 0x006EC036);  // 006EC031 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC036 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 006EC039 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 006EC03D pop edi
    c.esi = Pop(c);  // 006EC03E pop esi
    c.ebp = Pop(c);  // 006EC03F pop ebp
    W32(c.fs_base, c.ecx);  // 006EC040 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EC047 pop ebx
    c.esp = c.esp + 0x74u;  // 006EC048 add esp, 0x74
    return Ret(c);  // 006EC04B ret
}

// BroLvl_mons1_Event1P47s (006F6500): calls Scr_Wait, the script interface's GScr_GetVehicleNode ("mons1_dynamic1", "targetname", "event1_p47_1"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrEnt_SetTargetname ("p47_1"), the script interface's GScr_GetVehicleNode ("targetname", "event1_p47_2"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's GScr_GetVehicleNode ("targetname", "event1_p47_3"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's GScr_GetVehicleNode ("targetname", "event1_p47_4"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrEnt_SetTargetname ("p47_4"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event1_p47_5"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrEnt_SetTargetname ("p47_5"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrIface_Jump9E8 ("MON_E03L01_CAS_WhatTheHel"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Event2Flybys_1; in an SEH frame, its script strings released
void BroLvl_mons1_Event1P47s(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006F6500 push 0xFFFFFFFF
    Push(c, 0x361B47u);  // 006F6502 push 0x361B47
    c.eax = R32(c.fs_base);  // 006F6507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F650D push eax
    W32(c.fs_base, c.esp);  // 006F650E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006F6515 sub esp, 0x30
    Push(c, c.ebx);  // 006F6518 push ebx
    Push(c, c.ebp);  // 006F6519 push ebp
    Push(c, c.esi);  // 006F651A push esi
    Push(c, c.edi);  // 006F651B push edi
    Push(c, 0x41200000u);  // 006F651C push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006F6526);  // 006F6521 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006F6526 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F652C add esp, 0x04
    Push(c, 0x81A1CCu);  // 006F652F push 0x81A1CC
    c.ecx = c.ecx + 0x480u;  // 006F6534 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x006F653F);  // 006F653A call 0x0011DD20
    Push(c, 0x82DDA8u);  // 006F653F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006F6544 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F654D);  // 006F6548 call 0x0011EB50
    Push(c, 0x81B620u);  // 006F654D push 0x81B620
    c.ecx = c.esp + 0x14u;  // 006F6552 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0x0u);  // 006F6556 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x006F6563);  // 006F655E call 0x0011EB50
    Push(c, 0x0u);  // 006F6563 push 0x00
    Push(c, 0x0u);  // 006F6565 push 0x00
    c.eax = c.esp + 0x20u;  // 006F6567 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006F656B push eax
    c.ecx = c.esp + 0x1Cu;  // 006F656C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006F6570 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 006F6571 mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221D0u), 0x006F657C);  // 006F6576 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006F657C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F657F lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006F6583 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006F6587 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x006F6591);  // 006F658C call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F6591 or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 006F6594 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 006F6598 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F65A1);  // 006F659C call 0x0011D640
    Push(c, 0x7F82B4u);  // 006F65A1 push 0x7F82B4
    c.ecx = c.esp + 0x20u;  // 006F65A6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006F65AF);  // 006F65AA call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006F65AF push 0x7F82B4
    c.ecx = c.esp + 0x14u;  // 006F65B4 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0x2u);  // 006F65B8 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x006F65C5);  // 006F65C0 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 006F65C5 mov bl, 0x03
    Push(c, 0x7F82ACu);  // 006F65C7 push 0x7F82AC
    c.ecx = c.esp + 0x1Cu;  // 006F65CC lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006F65D0 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x006F65D9);  // 006F65D4 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F65D9 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 006F65DC mov edx, [0x00921FDC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F65E2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F65E8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F65EE movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F65F4 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F65FA movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F6600 movss [esp+0x3C], xmm0
    c.eax = R32(c.edx + 0x9F0u);  // 006F6606 mov eax, [edx+0x9F0]
    Push(c, c.eax);  // 006F660C push eax
    c.eax = c.esp + 0x2Cu;  // 006F660D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006F6611 push eax
    c.ecx = c.esp + 0x3Cu;  // 006F6612 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006F6616 push ecx
    c.edx = c.esp + 0x28u;  // 006F6617 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F661B push edx
    c.eax = c.esp + 0x20u;  // 006F661C lea eax, [esp+0x20]
    Push(c, c.eax);  // 006F6620 push eax
    c.ecx = c.esp + 0x2Cu;  // 006F6621 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006F6625 push ecx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006F6626 mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9222FCu), 0x006F6631);  // 006F662B call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 006F6631 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 006F6634 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 006F6638 mov ebp, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006F663A mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x006F6643);  // 006F663E call 0x0011D640
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006F6643 mov byte ptr [esp+0x48], 0x02
    c.ecx = c.esp + 0x10u;  // 006F6648 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006F6651);  // 006F664C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006F6651 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 006F6655 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F665E);  // 006F6659 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 006F665E lea edx, [esp+0x14]
    Push(c, c.edx);  // 006F6662 push edx
    Push(c, c.ebp);  // 006F6663 push ebp
    CallAt(c, R32(0x92287Cu), 0x006F666A);  // 006F6664 call [0x0092287C]
    Push(c, c.ebp);  // 006F666A push ebp
    CallAt(c, R32(0x922880u), 0x006F6671);  // 006F666B call [0x00922880]
    c.esp = c.esp + 0x8u;  // 006F6671 add esp, 0x08
    c.eax = c.esp;  // 006F6674 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F6676 mov [esp+0x28], esp
    Push(c, c.ecx);  // 006F667A push ecx
    W32(c.eax, 0x0u);  // 006F667B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F6681 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F6683 mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 006F6687 mov [eax], ebp
    CallAt(c, 0x00155E50, 0x006F668E);  // 006F6689 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006F668E add esp, 0x08
    Push(c, 0x819AC4u);  // 006F6691 push 0x819AC4
    c.ecx = c.esp + 0x20u;  // 006F6696 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006F669F);  // 006F669A call 0x0011EB50
    Push(c, c.ecx);  // 006F669F push ecx
    c.eax = c.esp + 0x20u;  // 006F66A0 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 006F66A4 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006F66A6 mov [esp+0x28], esp
    Push(c, c.eax);  // 006F66AA push eax
    W32(c.esp + 0x50u, 0x5u);  // 006F66AB mov dword ptr [esp+0x50], 0x05
    CallAt(c, 0x0011D5E0, 0x006F66B8);  // 006F66B3 call 0x0011D5E0
    Push(c, c.ebp);  // 006F66B8 push ebp
    CallAt(c, R32(0x922B54u), 0x006F66BF);  // 006F66B9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006F66BF add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006F66C2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 006F66C6 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F66CF);  // 006F66CA call 0x0011D640
    Push(c, 0x82DDA8u);  // 006F66CF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006F66D4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F66DD);  // 006F66D8 call 0x0011EB50
    c.ebx = 0x6u;  // 006F66DD mov ebx, 0x06
    Push(c, 0x81B610u);  // 006F66E2 push 0x81B610
    c.ecx = c.esp + 0x20u;  // 006F66E7 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 006F66EB mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x006F66F4);  // 006F66EF call 0x0011EB50
    Push(c, 0x0u);  // 006F66F4 push 0x00
    Push(c, 0x0u);  // 006F66F6 push 0x00
    c.ecx = c.esp + 0x20u;  // 006F66F8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F66FC push ecx
    c.edx = c.esp + 0x28u;  // 006F66FD lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F6701 push edx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006F6702 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221D0u), 0x006F670D);  // 006F6707 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006F670D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006F6710 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 006F6714 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 006F6718 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x006F6721);  // 006F671C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F6721 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 006F6725 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F672E);  // 006F6729 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006F672E push 0x7F82B4
    c.ecx = c.esp + 0x14u;  // 006F6733 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F673C);  // 006F6737 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006F673C push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006F6741 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0x8u);  // 006F6745 mov dword ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011EB50, 0x006F6752);  // 006F674D call 0x0011EB50
    Push(c, 0x7F82ACu);  // 006F6752 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006F6757 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 006F675B mov byte ptr [esp+0x4C], 0x09
    CallAt(c, 0x0011EB50, 0x006F6765);  // 006F6760 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F6765 xorps xmm0, xmm0
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 006F6768 mov byte ptr [esp+0x48], 0x0A
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F676D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F6773 movss [esp+0x38], xmm0
    c.eax = R32(0x921FDCu);  // 006F6779 mov eax, [0x00921FDC]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F677E movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F6784 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F678A movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F6790 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x9F0u);  // 006F6796 mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 006F679C push eax
    c.ecx = c.esp + 0x38u;  // 006F679D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F67A1 push ecx
    c.edx = c.esp + 0x30u;  // 006F67A2 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F67A6 push edx
    c.eax = c.esp + 0x1Cu;  // 006F67A7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F67AB push eax
    c.ecx = c.esp + 0x28u;  // 006F67AC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006F67B0 push ecx
    c.edx = c.esp + 0x30u;  // 006F67B1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F67B5 push edx
    CallAt(c, R32(0x9222FCu), 0x006F67BC);  // 006F67B6 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 006F67BC add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006F67BF lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 006F67C3 mov ebx, eax
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 006F67C5 mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011D640, 0x006F67CF);  // 006F67CA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F67CF lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 006F67D3 mov byte ptr [esp+0x48], 0x08
    CallAt(c, 0x0011D640, 0x006F67DD);  // 006F67D8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006F67DD lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 006F67E1 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F67EA);  // 006F67E5 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006F67EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 006F67EE push eax
    Push(c, c.ebx);  // 006F67EF push ebx
    CallAt(c, R32(0x92287Cu), 0x006F67F6);  // 006F67F0 call [0x0092287C]
    Push(c, c.ebx);  // 006F67F6 push ebx
    CallAt(c, R32(0x922880u), 0x006F67FD);  // 006F67F7 call [0x00922880]
    c.esp = c.esp + 0x8u;  // 006F67FD add esp, 0x08
    c.eax = c.esp;  // 006F6800 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F6802 mov [esp+0x28], esp
    Push(c, c.ecx);  // 006F6806 push ecx
    W32(c.eax, 0x0u);  // 006F6807 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F680D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F680F mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 006F6813 mov [eax], ebx
    CallAt(c, 0x00155E50, 0x006F681A);  // 006F6815 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006F681A add esp, 0x08
    Push(c, 0x82DDA8u);  // 006F681D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006F6822 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F682B);  // 006F6826 call 0x0011EB50
    Push(c, 0x81B600u);  // 006F682B push 0x81B600
    c.ecx = c.esp + 0x20u;  // 006F6830 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0xBu);  // 006F6834 mov dword ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x006F6841);  // 006F683C call 0x0011EB50
    Push(c, 0x0u);  // 006F6841 push 0x00
    Push(c, 0x0u);  // 006F6843 push 0x00
    c.ecx = c.esp + 0x20u;  // 006F6845 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F6849 push ecx
    c.edx = c.esp + 0x28u;  // 006F684A lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F684E push edx
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 006F684F mov byte ptr [esp+0x58], 0x0C
    CallAt(c, R32(0x9221D0u), 0x006F685A);  // 006F6854 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006F685A add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006F685D lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 006F6861 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0xBu));  // 006F6865 mov byte ptr [esp+0x48], 0x0B
    CallAt(c, 0x0011D640, 0x006F686F);  // 006F686A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F686F lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 006F6873 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F687C);  // 006F6877 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006F687C push 0x7F82B4
    c.ecx = c.esp + 0x14u;  // 006F6881 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F688A);  // 006F6885 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006F688A push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006F688F lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0xDu);  // 006F6893 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011EB50, 0x006F68A0);  // 006F689B call 0x0011EB50
    W8(c.esp + 0x48u, uint8_t(0xEu));  // 006F68A0 mov byte ptr [esp+0x48], 0x0E
    Push(c, 0x7F82ACu);  // 006F68A5 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006F68AA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006F68B3);  // 006F68AE call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F68B3 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006F68B6 mov eax, [0x00921FDC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F68BB movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F68C1 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F68C7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F68CD movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F68D3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F68D9 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x9F0u);  // 006F68DF mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 006F68E5 push eax
    c.ecx = c.esp + 0x38u;  // 006F68E6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F68EA push ecx
    c.edx = c.esp + 0x30u;  // 006F68EB lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F68EF push edx
    c.eax = c.esp + 0x1Cu;  // 006F68F0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F68F4 push eax
    c.ecx = c.esp + 0x28u;  // 006F68F5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006F68F9 push ecx
    c.edx = c.esp + 0x30u;  // 006F68FA lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F68FE push edx
    W8(c.esp + 0x60u, uint8_t(0xFu));  // 006F68FF mov byte ptr [esp+0x60], 0x0F
    CallAt(c, R32(0x9222FCu), 0x006F690A);  // 006F6904 call [0x009222FC]
    c.edi = c.eax;  // 006F690A mov edi, eax
    c.esp = c.esp + 0x18u;  // 006F690C add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006F690F lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.edi);  // 006F6913 mov [esp+0x24], edi
    W8(c.esp + 0x48u, uint8_t(0xEu));  // 006F6917 mov byte ptr [esp+0x48], 0x0E
    CallAt(c, 0x0011D640, 0x006F6921);  // 006F691C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F6921 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 006F6925 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011D640, 0x006F692F);  // 006F692A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006F692F lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 006F6933 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F693C);  // 006F6937 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006F693C lea eax, [esp+0x14]
    Push(c, c.eax);  // 006F6940 push eax
    Push(c, c.edi);  // 006F6941 push edi
    CallAt(c, R32(0x92287Cu), 0x006F6948);  // 006F6942 call [0x0092287C]
    Push(c, c.edi);  // 006F6948 push edi
    CallAt(c, R32(0x922880u), 0x006F694F);  // 006F6949 call [0x00922880]
    c.esp = c.esp + 0x8u;  // 006F694F add esp, 0x08
    c.eax = c.esp;  // 006F6952 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F6954 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006F6958 push ecx
    W32(c.eax, 0x0u);  // 006F6959 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F695F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F6961 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006F6965 mov [eax], edi
    CallAt(c, 0x00155E50, 0x006F696C);  // 006F6967 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006F696C add esp, 0x08
    Push(c, 0x82DDA8u);  // 006F696F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006F6974 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F697D);  // 006F6978 call 0x0011EB50
    Push(c, 0x81B5F0u);  // 006F697D push 0x81B5F0
    c.ecx = c.esp + 0x20u;  // 006F6982 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x10u);  // 006F6986 mov dword ptr [esp+0x4C], 0x10
    CallAt(c, 0x0011EB50, 0x006F6993);  // 006F698E call 0x0011EB50
    Push(c, 0x0u);  // 006F6993 push 0x00
    Push(c, 0x0u);  // 006F6995 push 0x00
    c.ecx = c.esp + 0x20u;  // 006F6997 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F699B push ecx
    c.edx = c.esp + 0x28u;  // 006F699C lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F69A0 push edx
    W8(c.esp + 0x58u, uint8_t(0x11u));  // 006F69A1 mov byte ptr [esp+0x58], 0x11
    CallAt(c, R32(0x9221D0u), 0x006F69AC);  // 006F69A6 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006F69AC add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006F69AF lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 006F69B3 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 006F69B7 mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011D640, 0x006F69C1);  // 006F69BC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F69C1 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 006F69C5 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F69CE);  // 006F69C9 call 0x0011D640
    Push(c, 0x7F82B4u);  // 006F69CE push 0x7F82B4
    c.ecx = c.esp + 0x14u;  // 006F69D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F69DC);  // 006F69D7 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006F69DC push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006F69E1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0x12u);  // 006F69E5 mov dword ptr [esp+0x4C], 0x12
    CallAt(c, 0x0011EB50, 0x006F69F2);  // 006F69ED call 0x0011EB50
    Push(c, 0x7F82ACu);  // 006F69F2 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006F69F7 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x13u));  // 006F69FB mov byte ptr [esp+0x4C], 0x13
    CallAt(c, 0x0011EB50, 0x006F6A05);  // 006F6A00 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F6A05 xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 006F6A08 mov eax, [0x00921FDC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F6A0D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F6A13 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F6A19 movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F6A1F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F6A25 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F6A2B movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x9F0u);  // 006F6A31 mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 006F6A37 push eax
    c.ecx = c.esp + 0x38u;  // 006F6A38 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F6A3C push ecx
    c.edx = c.esp + 0x30u;  // 006F6A3D lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F6A41 push edx
    c.eax = c.esp + 0x1Cu;  // 006F6A42 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F6A46 push eax
    c.ecx = c.esp + 0x28u;  // 006F6A47 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006F6A4B push ecx
    c.edx = c.esp + 0x30u;  // 006F6A4C lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F6A50 push edx
    W8(c.esp + 0x60u, uint8_t(0x14u));  // 006F6A51 mov byte ptr [esp+0x60], 0x14
    CallAt(c, R32(0x9222FCu), 0x006F6A5C);  // 006F6A56 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 006F6A5C add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006F6A5F lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006F6A63 mov edi, eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 006F6A65 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011D640, 0x006F6A6F);  // 006F6A6A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F6A6F lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x12u));  // 006F6A73 mov byte ptr [esp+0x48], 0x12
    CallAt(c, 0x0011D640, 0x006F6A7D);  // 006F6A78 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006F6A7D lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 006F6A81 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6A8A);  // 006F6A85 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006F6A8A lea eax, [esp+0x14]
    Push(c, c.eax);  // 006F6A8E push eax
    Push(c, c.edi);  // 006F6A8F push edi
    CallAt(c, R32(0x92287Cu), 0x006F6A96);  // 006F6A90 call [0x0092287C]
    Push(c, c.edi);  // 006F6A96 push edi
    CallAt(c, R32(0x922880u), 0x006F6A9D);  // 006F6A97 call [0x00922880]
    c.esp = c.esp + 0x8u;  // 006F6A9D add esp, 0x08
    c.eax = c.esp;  // 006F6AA0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F6AA2 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006F6AA6 push ecx
    W32(c.eax, 0x0u);  // 006F6AA7 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F6AAD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F6AAF mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006F6AB3 mov [eax], edi
    CallAt(c, 0x00155E50, 0x006F6ABA);  // 006F6AB5 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006F6ABA add esp, 0x08
    Push(c, 0x819A70u);  // 006F6ABD push 0x819A70
    c.ecx = c.esp + 0x20u;  // 006F6AC2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006F6ACB);  // 006F6AC6 call 0x0011EB50
    Push(c, c.ecx);  // 006F6ACB push ecx
    c.edx = c.esp + 0x20u;  // 006F6ACC lea edx, [esp+0x20]
    c.ecx = c.esp;  // 006F6AD0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006F6AD2 mov [esp+0x24], esp
    Push(c, c.edx);  // 006F6AD6 push edx
    W32(c.esp + 0x50u, 0x15u);  // 006F6AD7 mov dword ptr [esp+0x50], 0x15
    CallAt(c, 0x0011D5E0, 0x006F6AE4);  // 006F6ADF call 0x0011D5E0
    Push(c, c.edi);  // 006F6AE4 push edi
    CallAt(c, R32(0x922B54u), 0x006F6AEB);  // 006F6AE5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006F6AEB add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006F6AEE lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 006F6AF2 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6AFB);  // 006F6AF6 call 0x0011D640
    Push(c, 0xCu);  // 006F6AFB push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6B03);  // 006F6AFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F6B03 add esp, 0x04
    if (c.eax != 0) {  // 006F6B08 jz 0x006F6B1C
        W32(c.eax, 0x7F5BA0u);  // 006F6B0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D2F60u);  // 006F6B10 mov dword ptr [eax+0x04], 0x6D2F60
        W32(c.eax + 0x8u, c.edi);  // 006F6B17 mov [eax+0x08], edi
        goto loc_006F6B1E;  // 006F6B1A jmp 0x006F6B1E
    }
    c.eax = 0u;  // 006F6B1C xor eax, eax
loc_006F6B1E:
    Push(c, 0x0u);  // 006F6B1E push 0x00
    Push(c, c.eax);  // 006F6B20 push eax
    Push(c, c.edi);  // 006F6B21 push edi
    Push(c, 0x0u);  // 006F6B22 push 0x00
    Push(c, 0x0u);  // 006F6B24 push 0x00
    Push(c, 0x0u);  // 006F6B26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6B2E);  // 006F6B28 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006F6B2E add esp, 0x18
    Push(c, 0x82DDA8u);  // 006F6B31 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006F6B36 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F6B3F);  // 006F6B3A call 0x0011EB50
    Push(c, 0x81B5E0u);  // 006F6B3F push 0x81B5E0
    c.ecx = c.esp + 0x20u;  // 006F6B44 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0x16u);  // 006F6B48 mov dword ptr [esp+0x4C], 0x16
    CallAt(c, 0x0011EB50, 0x006F6B55);  // 006F6B50 call 0x0011EB50
    Push(c, 0x0u);  // 006F6B55 push 0x00
    Push(c, 0x0u);  // 006F6B57 push 0x00
    c.eax = c.esp + 0x20u;  // 006F6B59 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006F6B5D push eax
    c.ecx = c.esp + 0x28u;  // 006F6B5E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006F6B62 push ecx
    W8(c.esp + 0x58u, uint8_t(0x17u));  // 006F6B63 mov byte ptr [esp+0x58], 0x17
    CallAt(c, R32(0x9221D0u), 0x006F6B6E);  // 006F6B68 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006F6B6E add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 006F6B71 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 006F6B75 mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 006F6B79 mov byte ptr [esp+0x48], 0x16
    CallAt(c, 0x0011D640, 0x006F6B83);  // 006F6B7E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F6B83 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 006F6B87 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6B90);  // 006F6B8B call 0x0011D640
    Push(c, 0x7F82B4u);  // 006F6B90 push 0x7F82B4
    c.ecx = c.esp + 0x24u;  // 006F6B95 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006F6B9E);  // 006F6B99 call 0x0011EB50
    Push(c, 0x7F82B4u);  // 006F6B9E push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 006F6BA3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0x18u);  // 006F6BA7 mov dword ptr [esp+0x4C], 0x18
    CallAt(c, 0x0011EB50, 0x006F6BB4);  // 006F6BAF call 0x0011EB50
    Push(c, 0x7F82ACu);  // 006F6BB4 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 006F6BB9 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x19u));  // 006F6BBD mov byte ptr [esp+0x4C], 0x19
    CallAt(c, 0x0011EB50, 0x006F6BC7);  // 006F6BC2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006F6BC7 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 006F6BCA mov edx, [0x00921FDC]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F6BD0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006F6BD6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F6BDC movss [esp+0x3C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006F6BE2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F6BE8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006F6BEE movss [esp+0x30], xmm0
    c.eax = R32(c.edx + 0x9F0u);  // 006F6BF4 mov eax, [edx+0x9F0]
    Push(c, c.eax);  // 006F6BFA push eax
    c.eax = c.esp + 0x38u;  // 006F6BFB lea eax, [esp+0x38]
    Push(c, c.eax);  // 006F6BFF push eax
    c.ecx = c.esp + 0x30u;  // 006F6C00 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006F6C04 push ecx
    c.edx = c.esp + 0x2Cu;  // 006F6C05 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006F6C09 push edx
    c.eax = c.esp + 0x28u;  // 006F6C0A lea eax, [esp+0x28]
    Push(c, c.eax);  // 006F6C0E push eax
    c.ecx = c.esp + 0x30u;  // 006F6C0F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006F6C13 push ecx
    W8(c.esp + 0x60u, uint8_t(0x1Au));  // 006F6C14 mov byte ptr [esp+0x60], 0x1A
    CallAt(c, R32(0x9222FCu), 0x006F6C1F);  // 006F6C19 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 006F6C1F add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006F6C22 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 006F6C26 mov [esp+0x10], eax
    W8(c.esp + 0x48u, uint8_t(0x19u));  // 006F6C2A mov byte ptr [esp+0x48], 0x19
    CallAt(c, 0x0011D640, 0x006F6C34);  // 006F6C2F call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006F6C34 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x18u));  // 006F6C38 mov byte ptr [esp+0x48], 0x18
    CallAt(c, 0x0011D640, 0x006F6C42);  // 006F6C3D call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006F6C42 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 006F6C46 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6C4F);  // 006F6C4A call 0x0011D640
    c.edx = c.esp + 0x14u;  // 006F6C4F lea edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 006F6C53 mov eax, [esp+0x10]
    Push(c, c.edx);  // 006F6C57 push edx
    Push(c, c.eax);  // 006F6C58 push eax
    CallAt(c, R32(0x92287Cu), 0x006F6C5F);  // 006F6C59 call [0x0092287C]
    c.ecx = R32(c.esp + 0x18u);  // 006F6C5F mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F6C63 push ecx
    CallAt(c, R32(0x922880u), 0x006F6C6A);  // 006F6C64 call [0x00922880]
    c.edx = R32(c.esp + 0x1Cu);  // 006F6C6A mov edx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006F6C6E add esp, 0x08
    c.eax = c.esp;  // 006F6C71 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006F6C73 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006F6C77 push ecx
    W32(c.eax, 0x0u);  // 006F6C78 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006F6C7E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006F6C80 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 006F6C84 mov [eax], edx
    CallAt(c, 0x00155E50, 0x006F6C8B);  // 006F6C86 call 0x00155E50
    c.esp = c.esp + 0x8u;  // 006F6C8B add esp, 0x08
    Push(c, 0x819A50u);  // 006F6C8E push 0x819A50
    c.ecx = c.esp + 0x24u;  // 006F6C93 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006F6C9C);  // 006F6C97 call 0x0011EB50
    Push(c, c.ecx);  // 006F6C9C push ecx
    c.eax = c.esp + 0x24u;  // 006F6C9D lea eax, [esp+0x24]
    c.ecx = c.esp;  // 006F6CA1 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006F6CA3 mov [esp+0x20], esp
    Push(c, c.eax);  // 006F6CA7 push eax
    W32(c.esp + 0x50u, 0x1Bu);  // 006F6CA8 mov dword ptr [esp+0x50], 0x1B
    CallAt(c, 0x0011D5E0, 0x006F6CB5);  // 006F6CB0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x14u);  // 006F6CB5 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F6CB9 push ecx
    CallAt(c, R32(0x922B54u), 0x006F6CC0);  // 006F6CBA call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006F6CC0 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006F6CC3 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 006F6CC7 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6CD0);  // 006F6CCB call 0x0011D640
    Push(c, 0xCu);  // 006F6CD0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6CD8);  // 006F6CD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F6CD8 add esp, 0x04
    if (c.eax != 0) {  // 006F6CDD jz 0x006F6CF5
        c.edx = R32(c.esp + 0x10u);  // 006F6CDF mov edx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 006F6CE3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D2F60u);  // 006F6CE9 mov dword ptr [eax+0x04], 0x6D2F60
        W32(c.eax + 0x8u, c.edx);  // 006F6CF0 mov [eax+0x08], edx
        goto loc_006F6CF7;  // 006F6CF3 jmp 0x006F6CF7
    }
    c.eax = 0u;  // 006F6CF5 xor eax, eax
loc_006F6CF7:
    Push(c, 0x0u);  // 006F6CF7 push 0x00
    Push(c, c.eax);  // 006F6CF9 push eax
    c.eax = R32(c.esp + 0x18u);  // 006F6CFA mov eax, [esp+0x18]
    Push(c, c.eax);  // 006F6CFE push eax
    Push(c, 0x0u);  // 006F6CFF push 0x00
    Push(c, 0x0u);  // 006F6D01 push 0x00
    Push(c, 0x0u);  // 006F6D03 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6D0B);  // 006F6D05 call [0x0092216C]
    Push(c, 0x40000000u);  // 006F6D0B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006F6D15);  // 006F6D10 call 0x0011E4F0
    Push(c, 0xCu);  // 006F6D15 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6D1D);  // 006F6D17 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 006F6D1D add esp, 0x20
    if (c.eax != 0) {  // 006F6D22 jz 0x006F6D36
        W32(c.eax, 0x7F5BA0u);  // 006F6D24 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3490u);  // 006F6D2A mov dword ptr [eax+0x04], 0x6D3490
        W32(c.eax + 0x8u, c.edi);  // 006F6D31 mov [eax+0x08], edi
        goto loc_006F6D38;  // 006F6D34 jmp 0x006F6D38
    }
    c.eax = 0u;  // 006F6D36 xor eax, eax
loc_006F6D38:
    Push(c, 0x0u);  // 006F6D38 push 0x00
    Push(c, c.eax);  // 006F6D3A push eax
    Push(c, c.edi);  // 006F6D3B push edi
    Push(c, 0x0u);  // 006F6D3C push 0x00
    Push(c, 0x0u);  // 006F6D3E push 0x00
    Push(c, 0x0u);  // 006F6D40 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6D48);  // 006F6D42 call [0x0092216C]
    Push(c, 0xCu);  // 006F6D48 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6D50);  // 006F6D4A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6D50 add esp, 0x1C
    if (c.eax == 0) return Jump(c, 0x006F6D6D);  // 006F6D55 jz 0x006F6D6D
    c.ecx = R32(c.esp + 0x10u);  // 006F6D57 mov ecx, [esp+0x10]
    W32(c.eax, 0x7F5BA0u);  // 006F6D5B mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x6D3490u);  // 006F6D61 mov dword ptr [eax+0x04], 0x6D3490
    W32(c.eax + 0x8u, c.ecx);  // 006F6D68 mov [eax+0x08], ecx
    goto loc_006F6D6F;  // 006F6D6B jmp 0x006F6D6F
loc_006F6D6F:
    c.edx = R32(c.esp + 0x10u);  // 006F6D6F mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006F6D73 push 0x00
    Push(c, c.eax);  // 006F6D75 push eax
    Push(c, c.edx);  // 006F6D76 push edx
    Push(c, 0x0u);  // 006F6D77 push 0x00
    Push(c, 0x0u);  // 006F6D79 push 0x00
    Push(c, 0x0u);  // 006F6D7B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6D83);  // 006F6D7D call [0x0092216C]
    Push(c, 0x40800000u);  // 006F6D83 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006F6D8D);  // 006F6D88 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006F6D8D add esp, 0x1C
    Push(c, 0x81B5C4u);  // 006F6D90 push 0x81B5C4
    c.ecx = c.esp + 0x24u;  // 006F6D95 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006F6D9E);  // 006F6D99 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F6D9E mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F6DA3 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F6DA9 push eax
    W32(c.esp + 0x4Cu, 0x1Cu);  // 006F6DAA mov dword ptr [esp+0x4C], 0x1C
    CallAt(c, 0x0011DB20, 0x006F6DB7);  // 006F6DB2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F6DB7 add esp, 0x04
    if (c.eax == 0) {  // 006F6DBC jnz 0x006F6DC3
        c.eax = 0x922E94u;  // 006F6DBE mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F6DC3 push 0x2D315AF3
    c.ecx = c.eax;  // 006F6DC8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F6DCF);  // 006F6DCA call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F6DCF mov ecx, [eax+0x08]
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.eax);  // 006F6DD4 mov [esp+0x1C], eax
    if (int32_t(ua) != 0) {  // 006F6DD8 jbe 0x006F6DDE
        c.eax = R32(c.eax);  // 006F6DDA mov eax, [eax]
        goto loc_006F6DEF;  // 006F6DDC jmp 0x006F6DEF
    }
    Push(c, 0x4u);  // 006F6DDE push 0x04
    Push(c, 0x1u);  // 006F6DE0 push 0x01
    c.ecx = c.eax;  // 006F6DE2 mov ecx, eax
    CallAt(c, 0x00015A90, 0x006F6DE9);  // 006F6DE4 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 006F6DE9 mov ecx, [esp+0x1C]
    c.eax = R32(c.ecx);  // 006F6DED mov eax, [ecx]
loc_006F6DEF:
    c.eax = R32(c.eax);  // 006F6DEF mov eax, [eax]
    Push(c, 0x0u);  // 006F6DF1 push 0x00
    Push(c, 0xF7458E42u);  // 006F6DF3 push 0xF7458E42
    c.edx = c.esp + 0x28u;  // 006F6DF8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F6DFC push edx
    Push(c, c.eax);  // 006F6DFD push eax
    CallAt(c, R32(0x92220Cu), 0x006F6E04);  // 006F6DFE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F6E04 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 006F6E07 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.esi);  // 006F6E0B mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006F6E14);  // 006F6E0F call 0x0011D640
    Push(c, 0x41200000u);  // 006F6E14 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006F6E1E);  // 006F6E19 call 0x0011E4F0
    Push(c, 0xCu);  // 006F6E1E push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E26);  // 006F6E20 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006F6E26 add esp, 0x08
    ua = c.eax;
    c.esi = 0x6DECD0u;  // 006F6E2B mov esi, 0x6DECD0
    if (ua != 0) {  // 006F6E30 jz 0x006F6E40
        W32(c.eax, 0x7F5BA0u);  // 006F6E32 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E38 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebp);  // 006F6E3B mov [eax+0x08], ebp
        goto loc_006F6E42;  // 006F6E3E jmp 0x006F6E42
    }
    c.eax = 0u;  // 006F6E40 xor eax, eax
loc_006F6E42:
    Push(c, 0x0u);  // 006F6E42 push 0x00
    Push(c, c.eax);  // 006F6E44 push eax
    Push(c, c.ebp);  // 006F6E45 push ebp
    Push(c, 0x0u);  // 006F6E46 push 0x00
    Push(c, 0x0u);  // 006F6E48 push 0x00
    Push(c, 0x0u);  // 006F6E4A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6E52);  // 006F6E4C call [0x0092216C]
    Push(c, 0xCu);  // 006F6E52 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E5A);  // 006F6E54 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6E5A add esp, 0x1C
    if (c.eax != 0) {  // 006F6E5F jz 0x006F6E6F
        W32(c.eax, 0x7F5BA0u);  // 006F6E61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E67 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebx);  // 006F6E6A mov [eax+0x08], ebx
        goto loc_006F6E71;  // 006F6E6D jmp 0x006F6E71
    }
    c.eax = 0u;  // 006F6E6F xor eax, eax
loc_006F6E71:
    Push(c, 0x0u);  // 006F6E71 push 0x00
    Push(c, c.eax);  // 006F6E73 push eax
    Push(c, c.ebx);  // 006F6E74 push ebx
    Push(c, 0x0u);  // 006F6E75 push 0x00
    Push(c, 0x0u);  // 006F6E77 push 0x00
    Push(c, 0x0u);  // 006F6E79 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6E81);  // 006F6E7B call [0x0092216C]
    Push(c, 0xCu);  // 006F6E81 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6E89);  // 006F6E83 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6E89 add esp, 0x1C
    if (c.eax != 0) {  // 006F6E8E jz 0x006F6EA2
        c.ecx = R32(c.esp + 0x24u);  // 006F6E90 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F5BA0u);  // 006F6E94 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6E9A mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ecx);  // 006F6E9D mov [eax+0x08], ecx
        goto loc_006F6EA4;  // 006F6EA0 jmp 0x006F6EA4
    }
    c.eax = 0u;  // 006F6EA2 xor eax, eax
loc_006F6EA4:
    c.edx = R32(c.esp + 0x24u);  // 006F6EA4 mov edx, [esp+0x24]
    Push(c, 0x0u);  // 006F6EA8 push 0x00
    Push(c, c.eax);  // 006F6EAA push eax
    Push(c, c.edx);  // 006F6EAB push edx
    Push(c, 0x0u);  // 006F6EAC push 0x00
    Push(c, 0x0u);  // 006F6EAE push 0x00
    Push(c, 0x0u);  // 006F6EB0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6EB8);  // 006F6EB2 call [0x0092216C]
    Push(c, 0xCu);  // 006F6EB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6EC0);  // 006F6EBA call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6EC0 add esp, 0x1C
    if (c.eax != 0) {  // 006F6EC5 jz 0x006F6ED5
        W32(c.eax, 0x7F5BA0u);  // 006F6EC7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6ECD mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.edi);  // 006F6ED0 mov [eax+0x08], edi
        goto loc_006F6ED7;  // 006F6ED3 jmp 0x006F6ED7
    }
    c.eax = 0u;  // 006F6ED5 xor eax, eax
loc_006F6ED7:
    Push(c, 0x0u);  // 006F6ED7 push 0x00
    Push(c, c.eax);  // 006F6ED9 push eax
    Push(c, c.edi);  // 006F6EDA push edi
    Push(c, 0x0u);  // 006F6EDB push 0x00
    Push(c, 0x0u);  // 006F6EDD push 0x00
    Push(c, 0x0u);  // 006F6EDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6EE7);  // 006F6EE1 call [0x0092216C]
    Push(c, 0xCu);  // 006F6EE7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006F6EEF);  // 006F6EE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006F6EEF add esp, 0x1C
    if (c.eax != 0) {  // 006F6EF4 jz 0x006F6F08
        c.ecx = R32(c.esp + 0x10u);  // 006F6EF6 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 006F6EFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.esi);  // 006F6F00 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ecx);  // 006F6F03 mov [eax+0x08], ecx
        goto loc_006F6F0A;  // 006F6F06 jmp 0x006F6F0A
    }
    c.eax = 0u;  // 006F6F08 xor eax, eax
loc_006F6F0A:
    c.edx = R32(c.esp + 0x10u);  // 006F6F0A mov edx, [esp+0x10]
    Push(c, 0x0u);  // 006F6F0E push 0x00
    Push(c, c.eax);  // 006F6F10 push eax
    Push(c, c.edx);  // 006F6F11 push edx
    Push(c, 0x0u);  // 006F6F12 push 0x00
    Push(c, 0x0u);  // 006F6F14 push 0x00
    Push(c, 0x0u);  // 006F6F16 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F6F1E);  // 006F6F18 call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 006F6F1E mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 006F6F22 add esp, 0x18
    c.edi = Pop(c);  // 006F6F25 pop edi
    c.esi = Pop(c);  // 006F6F26 pop esi
    c.ebp = Pop(c);  // 006F6F27 pop ebp
    W32(c.fs_base, c.ecx);  // 006F6F28 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F6F2F pop ebx
    c.esp = c.esp + 0x3Cu;  // 006F6F30 add esp, 0x3C
    return Ret(c);  // 006F6F33 ret
}

// BroLvl_mons1_Event5RiverbankMortars_2 (006FC100): calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_water"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), Scr_GetEntArray ("event5_waterMortars2"), Scr_GetEntArray ("event5_waterMortars3"), Scr_GetEntArray ("event5_closeMortars1"), Scr_GetEntArray ("event5_closeMortars2"), Scr_GetEntArray ("event5_riverbank_mortars2"), Scr_GetEntArray ("event5_riverbank_mortars3"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE (3 times), the script interface's GScr_GetEntArray ("event5_mortarRun_halfwayPoint"), ScrWait_NotifyName ("trigger"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE (3 times), the script interface's Scr_QueueNotify, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_WaitTill, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Wait, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free (6 times) (notify hashes 0xFFFFFFFF, 0xDA7D5A0F, 0xDB3BB4D8, 0x6EF0656D, 0x3E800000, 0x3DCCCCCD); sets to 1 the byte +0x74 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_mons1_Event5RiverbankMortars_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 006FC100 push ebp
    c.ebp = c.esp;  // 006FC101 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 006FC103 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 006FC106 push 0xFFFFFFFF
    Push(c, 0x361FDBu);  // 006FC108 push 0x361FDB
    c.eax = R32(c.fs_base);  // 006FC10D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FC113 push eax
    W32(c.fs_base, c.esp);  // 006FC114 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 006FC11B sub esp, 0x60
    Push(c, c.ebx);  // 006FC11E push ebx
    Push(c, c.esi);  // 006FC11F push esi
    c.esi = R32(0x921FDCu);  // 006FC120 mov esi, [0x00921FDC]
    Push(c, c.edi);  // 006FC126 push edi
    c.eax = c.esp + 0xCu;  // 006FC127 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006FC12B push eax
    c.ecx = c.esp + 0x14u;  // 006FC12C lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 006FC130 add esi, 0x2E8
    Push(c, c.ecx);  // 006FC136 push ecx
    c.edi = 0xDA7D5A0Fu;  // 006FC137 mov edi, 0xDA7D5A0F
    c.ecx = c.esi;  // 006FC13C mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006FC13E mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006FC147);  // 006FC142 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC147 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006FC14A mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006FC150 jnz 0x006FC173
        c.edx = R32(0x922EC0u);  // 006FC152 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006FC158 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006FC15C push eax
        c.ecx = c.esp + 0x14u;  // 006FC15D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FC161 push ecx
        c.ecx = c.esi;  // 006FC162 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC164 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006FC168 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006FC171);  // 006FC16C call 0x004608A0
        c.eax = R32(c.eax);  // 006FC171 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 006FC173 mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921FDCu);  // 006FC17A mov esi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FC180 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC184 push edx
    c.eax = c.esp + 0x10u;  // 006FC185 lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 006FC189 add esi, 0x208
    Push(c, c.eax);  // 006FC18F push eax
    c.ecx = c.esi;  // 006FC190 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC192 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC19B);  // 006FC196 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC19B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC19E mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC1A4 jnz 0x006FC1C7
        c.ecx = R32(0x922EC0u);  // 006FC1A6 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 006FC1AC lea edx, [esp+0x18]
        Push(c, c.edx);  // 006FC1B0 push edx
        c.eax = c.esp + 0x14u;  // 006FC1B1 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 006FC1B5 mov [esp+0x20], ecx
        Push(c, c.eax);  // 006FC1B9 push eax
        c.ecx = c.esi;  // 006FC1BA mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC1BC mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x006FC1C5);  // 006FC1C0 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC1C5 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 006FC1C7 mov dword ptr [eax+0x0C], 0x08
    c.esi = R32(0x921FDCu);  // 006FC1CE mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 006FC1D4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FC1D8 push ecx
    c.edx = c.esp + 0x10u;  // 006FC1D9 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 006FC1DD add esi, 0x71C
    Push(c, c.edx);  // 006FC1E3 push edx
    c.ecx = c.esi;  // 006FC1E4 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC1E6 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC1EF);  // 006FC1EA call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC1EF mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC1F2 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC1F8 jnz 0x006FC21A
        c.eax = R32(0x922EC0u);  // 006FC1FA mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 006FC1FF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006FC203 push ecx
        c.edx = c.esp + 0x14u;  // 006FC204 lea edx, [esp+0x14]
        Push(c, c.edx);  // 006FC208 push edx
        c.ecx = c.esi;  // 006FC209 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC20B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 006FC20F mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x006FC218);  // 006FC213 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC218 mov eax, [eax]
    }
    c.ebx = 0u;  // 006FC21A xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006FC21C mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 006FC21F mov ecx, [0x00921FDC]
    Push(c, 0x7F7ABCu);  // 006FC225 push 0x7F7ABC
    c.eax = c.esp + 0x14u;  // 006FC22A lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FC22E push eax
    c.ecx = c.ecx + 0x488u;  // 006FC22F add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 006FC235 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FC23E);  // 006FC239 call 0x00461120
    c.ecx = c.eax;  // 006FC23E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FC245);  // 006FC240 call 0x0011DD20
    c.esi = R32(0x921FDCu);  // 006FC245 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 006FC24B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FC24F push ecx
    c.edx = c.esp + 0x10u;  // 006FC250 lea edx, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 006FC254 add esi, 0x2E8
    c.edi = 0xDB3BB4D8u;  // 006FC25A mov edi, 0xDB3BB4D8
    Push(c, c.edx);  // 006FC25F push edx
    c.ecx = c.esi;  // 006FC260 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC262 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC26B);  // 006FC266 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC26B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC26E mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC274 jnz 0x006FC296
        c.eax = R32(0x922EC0u);  // 006FC276 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 006FC27B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006FC27F push ecx
        c.edx = c.esp + 0x14u;  // 006FC280 lea edx, [esp+0x14]
        Push(c, c.edx);  // 006FC284 push edx
        c.ecx = c.esi;  // 006FC285 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC287 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 006FC28B mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x006FC294);  // 006FC28F call 0x004608A0
        c.eax = R32(c.eax);  // 006FC294 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 006FC296 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921FDCu);  // 006FC29D mov esi, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 006FC2A3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC2A7 push eax
    c.ecx = c.esp + 0x10u;  // 006FC2A8 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 006FC2AC add esi, 0x208
    Push(c, c.ecx);  // 006FC2B2 push ecx
    c.ecx = c.esi;  // 006FC2B3 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC2B5 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC2BE);  // 006FC2B9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC2BE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC2C1 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC2C7 jnz 0x006FC2EA
        c.edx = R32(0x922EC0u);  // 006FC2C9 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006FC2CF lea eax, [esp+0x18]
        Push(c, c.eax);  // 006FC2D3 push eax
        c.ecx = c.esp + 0x14u;  // 006FC2D4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FC2D8 push ecx
        c.ecx = c.esi;  // 006FC2D9 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC2DB mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006FC2DF mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006FC2E8);  // 006FC2E3 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC2E8 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006FC2EA mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921FDCu);  // 006FC2F1 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FC2F7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC2FB push edx
    c.eax = c.esp + 0x10u;  // 006FC2FC lea eax, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 006FC300 add esi, 0x71C
    Push(c, c.eax);  // 006FC306 push eax
    c.ecx = c.esi;  // 006FC307 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC309 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC312);  // 006FC30D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC312 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC315 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC31B jnz 0x006FC33E
        c.ecx = R32(0x922EC0u);  // 006FC31D mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 006FC323 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006FC327 push edx
        c.eax = c.esp + 0x14u;  // 006FC328 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 006FC32C mov [esp+0x20], ecx
        Push(c, c.eax);  // 006FC330 push eax
        c.ecx = c.esi;  // 006FC331 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC333 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x006FC33C);  // 006FC337 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC33C mov eax, [eax]
    }
    Push(c, 0x7F7C7Cu);  // 006FC33E push 0x7F7C7C
    c.ecx = c.esp + 0x14u;  // 006FC343 lea ecx, [esp+0x14]
    W32(c.eax + 0xCu, c.ebx);  // 006FC347 mov [eax+0x0C], ebx
    Push(c, c.ecx);  // 006FC34A push ecx
    c.ecx = R32(0x921FDCu);  // 006FC34B mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x488u;  // 006FC351 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 006FC357 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FC360);  // 006FC35B call 0x00461120
    c.ecx = c.eax;  // 006FC360 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FC367);  // 006FC362 call 0x0011DD20
    c.esi = R32(0x921FDCu);  // 006FC367 mov esi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FC36D lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC371 push edx
    c.eax = c.esp + 0x10u;  // 006FC372 lea eax, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 006FC376 add esi, 0x2E8
    c.edi = 0xB776DB53u;  // 006FC37C mov edi, 0xB776DB53
    Push(c, c.eax);  // 006FC381 push eax
    c.ecx = c.esi;  // 006FC382 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC384 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC38D);  // 006FC388 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC38D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC390 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC396 jnz 0x006FC3B9
        c.ecx = R32(0x922EC0u);  // 006FC398 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 006FC39E lea edx, [esp+0x18]
        Push(c, c.edx);  // 006FC3A2 push edx
        c.eax = c.esp + 0x14u;  // 006FC3A3 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 006FC3A7 mov [esp+0x20], ecx
        Push(c, c.eax);  // 006FC3AB push eax
        c.ecx = c.esi;  // 006FC3AC mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC3AE mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x006FC3B7);  // 006FC3B2 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC3B7 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 006FC3B9 mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921FDCu);  // 006FC3C0 mov esi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 006FC3C6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006FC3CA push ecx
    c.edx = c.esp + 0x10u;  // 006FC3CB lea edx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 006FC3CF add esi, 0x208
    Push(c, c.edx);  // 006FC3D5 push edx
    c.ecx = c.esi;  // 006FC3D6 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC3D8 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC3E1);  // 006FC3DC call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC3E1 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC3E4 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC3EA jnz 0x006FC40C
        c.eax = R32(0x922EC0u);  // 006FC3EC mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 006FC3F1 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006FC3F5 push ecx
        c.edx = c.esp + 0x14u;  // 006FC3F6 lea edx, [esp+0x14]
        Push(c, c.edx);  // 006FC3FA push edx
        c.ecx = c.esi;  // 006FC3FB mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC3FD mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 006FC401 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x006FC40A);  // 006FC405 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC40A mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006FC40C mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921FDCu);  // 006FC413 mov esi, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 006FC419 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC41D push eax
    c.ecx = c.esp + 0x10u;  // 006FC41E lea ecx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 006FC422 add esi, 0x71C
    Push(c, c.ecx);  // 006FC428 push ecx
    c.ecx = c.esi;  // 006FC429 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006FC42B mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006FC434);  // 006FC42F call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FC434 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006FC437 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006FC43D jnz 0x006FC460
        c.edx = R32(0x922EC0u);  // 006FC43F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 006FC445 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006FC449 push eax
        c.ecx = c.esp + 0x14u;  // 006FC44A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FC44E push ecx
        c.ecx = c.esi;  // 006FC44F mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006FC451 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 006FC455 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x006FC45E);  // 006FC459 call 0x004608A0
        c.eax = R32(c.eax);  // 006FC45E mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 006FC460 mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 006FC463 mov ecx, [0x00921FDC]
    Push(c, 0x7F7C7Cu);  // 006FC469 push 0x7F7C7C
    c.edx = c.esp + 0x14u;  // 006FC46E lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FC472 push edx
    c.ecx = c.ecx + 0x488u;  // 006FC473 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 006FC479 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006FC482);  // 006FC47D call 0x00461120
    c.ecx = c.eax;  // 006FC482 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FC489);  // 006FC484 call 0x0011DD20
    W32(c.esp + 0x5Cu, c.ebx);  // 006FC489 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 006FC48D mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 006FC491 mov [esp+0x64], ebx
    W32(c.esp + 0x74u, c.ebx);  // 006FC495 mov [esp+0x74], ebx
    W32(c.esp + 0x50u, c.ebx);  // 006FC499 mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 006FC49D mov [esp+0x54], ebx
    W32(c.esp + 0x58u, c.ebx);  // 006FC4A1 mov [esp+0x58], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006FC4A5 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 006FC4A9 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 006FC4AD mov [esp+0x4C], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006FC4B1 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 006FC4B5 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006FC4B9 mov [esp+0x40], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006FC4BD mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006FC4C1 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006FC4C5 mov [esp+0x34], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006FC4C9 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006FC4CD mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006FC4D1 mov [esp+0x28], ebx
    Push(c, 0x81B448u);  // 006FC4D5 push 0x81B448
    c.ecx = c.esp + 0x10u;  // 006FC4DA lea ecx, [esp+0x10]
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 006FC4DE mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011EB50, 0x006FC4E8);  // 006FC4E3 call 0x0011EB50
    Push(c, c.ebx);  // 006FC4E8 push ebx
    c.ecx = c.esp + 0x60u;  // 006FC4E9 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006FC4ED push ecx
    c.eax = 0xD786B4Cu;  // 006FC4EE mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FC4F3 push eax
    c.edx = c.esp + 0x18u;  // 006FC4F4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC4F8 push edx
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 006FC4F9 mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011F5D0, 0x006FC506);  // 006FC501 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC506 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC509 lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC50D mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC517);  // 006FC512 call 0x0011D640
    Push(c, 0x81B430u);  // 006FC517 push 0x81B430
    c.ecx = c.esp + 0x10u;  // 006FC51C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC525);  // 006FC520 call 0x0011EB50
    Push(c, c.ebx);  // 006FC525 push ebx
    c.ecx = c.esp + 0x54u;  // 006FC526 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 006FC52A push ecx
    c.eax = 0xD786B4Cu;  // 006FC52B mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FC530 push eax
    c.edx = c.esp + 0x18u;  // 006FC531 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC535 push edx
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 006FC536 mov byte ptr [esp+0x84], 0x07
    CallAt(c, 0x0011F5D0, 0x006FC543);  // 006FC53E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC543 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC546 lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC54A mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC554);  // 006FC54F call 0x0011D640
    Push(c, 0x81B418u);  // 006FC554 push 0x81B418
    c.ecx = c.esp + 0x10u;  // 006FC559 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC562);  // 006FC55D call 0x0011EB50
    Push(c, c.ebx);  // 006FC562 push ebx
    c.ecx = c.esp + 0x48u;  // 006FC563 lea ecx, [esp+0x48]
    c.eax = 0xD786B4Cu;  // 006FC567 mov eax, 0xD786B4C
    Push(c, c.ecx);  // 006FC56C push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 006FC56D mov byte ptr [esp+0x7C], 0x08
    Push(c, c.eax);  // 006FC572 push eax
    c.edx = c.esp + 0x18u;  // 006FC573 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC577 push edx
    CallAt(c, 0x0011F5D0, 0x006FC57D);  // 006FC578 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC57D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC580 lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC584 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC58E);  // 006FC589 call 0x0011D640
    Push(c, 0x81B400u);  // 006FC58E push 0x81B400
    c.ecx = c.esp + 0x10u;  // 006FC593 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC59C);  // 006FC597 call 0x0011EB50
    Push(c, c.ebx);  // 006FC59C push ebx
    c.ecx = c.esp + 0x3Cu;  // 006FC59D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006FC5A1 push ecx
    c.eax = 0xD786B4Cu;  // 006FC5A2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FC5A7 push eax
    c.edx = c.esp + 0x18u;  // 006FC5A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC5AC push edx
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 006FC5AD mov byte ptr [esp+0x84], 0x09
    CallAt(c, 0x0011F5D0, 0x006FC5BA);  // 006FC5B5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC5BA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC5BD lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC5C1 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC5CB);  // 006FC5C6 call 0x0011D640
    Push(c, 0x81B494u);  // 006FC5CB push 0x81B494
    c.ecx = c.esp + 0x10u;  // 006FC5D0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC5D9);  // 006FC5D4 call 0x0011EB50
    Push(c, c.ebx);  // 006FC5D9 push ebx
    c.ecx = c.esp + 0x30u;  // 006FC5DA lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006FC5DE push ecx
    c.eax = 0xD786B4Cu;  // 006FC5DF mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FC5E4 push eax
    c.edx = c.esp + 0x18u;  // 006FC5E5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC5E9 push edx
    W8(c.esp + 0x84u, uint8_t(0xAu));  // 006FC5EA mov byte ptr [esp+0x84], 0x0A
    CallAt(c, 0x0011F5D0, 0x006FC5F7);  // 006FC5F2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC5F7 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC5FA lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC5FE mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC608);  // 006FC603 call 0x0011D640
    Push(c, 0x81B478u);  // 006FC608 push 0x81B478
    c.ecx = c.esp + 0x10u;  // 006FC60D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC616);  // 006FC611 call 0x0011EB50
    Push(c, c.ebx);  // 006FC616 push ebx
    c.ecx = c.esp + 0x24u;  // 006FC617 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FC61B push ecx
    c.eax = 0xD786B4Cu;  // 006FC61C mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FC621 push eax
    c.edx = c.esp + 0x18u;  // 006FC622 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006FC626 push edx
    W8(c.esp + 0x84u, uint8_t(0xBu));  // 006FC627 mov byte ptr [esp+0x84], 0x0B
    CallAt(c, 0x0011F5D0, 0x006FC634);  // 006FC62F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FC634 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006FC637 lea ecx, [esp+0x0C]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC63B mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC645);  // 006FC640 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006FC645 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006FC64C jz 0x006FC653
        c.ecx = c.eax + 0x4u;  // 006FC64E lea ecx, [eax+0x04]
        goto loc_006FC655;  // 006FC651 jmp 0x006FC655
    }
    c.ecx = 0u;  // 006FC653 xor ecx, ecx
loc_006FC655:
    c.eax = c.esp + 0x10u;  // 006FC655 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC659 push eax
    c.edx = c.esp + 0x10u;  // 006FC65A lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC65E push edx
    c.eax = c.esp + 0x64u;  // 006FC65F lea eax, [esp+0x64]
    Push(c, c.eax);  // 006FC663 push eax
    Push(c, c.ecx);  // 006FC664 push ecx
    c.ecx = R32(c.ecx);  // 006FC665 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC667 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC669 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC66D push 0x170A90
    Push(c, c.ebx);  // 006FC672 push ebx
    Push(c, c.ebx);  // 006FC673 push ebx
    Push(c, c.ebx);  // 006FC674 push ebx
    c.esi = 0x6EF0656Du;  // 006FC675 mov esi, 0x6EF0656D
    Push(c, c.ebx);  // 006FC67A push ebx
    W32(c.esp + 0x34u, 0xDA7D5A0Fu);  // 006FC67B mov dword ptr [esp+0x34], 0xDA7D5A0F
    W32(c.esp + 0x30u, c.esi);  // 006FC683 mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC687 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC68E);  // 006FC689 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FC68E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FC693 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FC698 jz 0x006FC69F
        c.ecx = c.eax + 0x4u;  // 006FC69A lea ecx, [eax+0x04]
        goto loc_006FC6A1;  // 006FC69D jmp 0x006FC6A1
    }
    c.ecx = 0u;  // 006FC69F xor ecx, ecx
loc_006FC6A1:
    c.edx = c.esp + 0x10u;  // 006FC6A1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC6A5 push edx
    c.eax = c.esp + 0x10u;  // 006FC6A6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC6AA push eax
    c.edx = c.esp + 0x4Cu;  // 006FC6AB lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006FC6AF push edx
    Push(c, c.ecx);  // 006FC6B0 push ecx
    c.ecx = R32(c.ecx);  // 006FC6B1 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC6B3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC6B5 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC6B9 push 0x170A90
    Push(c, c.ebx);  // 006FC6BE push ebx
    Push(c, c.ebx);  // 006FC6BF push ebx
    Push(c, c.ebx);  // 006FC6C0 push ebx
    Push(c, c.ebx);  // 006FC6C1 push ebx
    W32(c.esp + 0x34u, 0xDB3BB4D8u);  // 006FC6C2 mov dword ptr [esp+0x34], 0xDB3BB4D8
    W32(c.esp + 0x30u, c.esi);  // 006FC6CA mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC6CE mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC6D5);  // 006FC6D0 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FC6D5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FC6DA add esp, 0x24
    if (c.eax != c.ebx) {  // 006FC6DF jz 0x006FC6E6
        c.ecx = c.eax + 0x4u;  // 006FC6E1 lea ecx, [eax+0x04]
        goto loc_006FC6E8;  // 006FC6E4 jmp 0x006FC6E8
    }
    c.ecx = 0u;  // 006FC6E6 xor ecx, ecx
loc_006FC6E8:
    c.edx = c.esp + 0x10u;  // 006FC6E8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC6EC push edx
    c.eax = c.esp + 0x10u;  // 006FC6ED lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC6F1 push eax
    c.edx = c.esp + 0x34u;  // 006FC6F2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006FC6F6 push edx
    Push(c, c.ecx);  // 006FC6F7 push ecx
    c.ecx = R32(c.ecx);  // 006FC6F8 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC6FA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC6FC mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC700 push 0x170A90
    Push(c, c.ebx);  // 006FC705 push ebx
    Push(c, c.ebx);  // 006FC706 push ebx
    Push(c, c.ebx);  // 006FC707 push ebx
    Push(c, c.ebx);  // 006FC708 push ebx
    W32(c.esp + 0x34u, c.edi);  // 006FC709 mov [esp+0x34], edi
    W32(c.esp + 0x30u, c.esi);  // 006FC70D mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC711 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC718);  // 006FC713 call 0x0045DEF0
    c.esp = c.esp + 0x24u;  // 006FC718 add esp, 0x24
    Push(c, 0x81BCC8u);  // 006FC71B push 0x81BCC8
    c.ecx = c.esp + 0x10u;  // 006FC720 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006FC729);  // 006FC724 call 0x0011EB50
    Push(c, c.ebx);  // 006FC729 push ebx
    Push(c, c.ebx);  // 006FC72A push ebx
    Push(c, c.ebx);  // 006FC72B push ebx
    c.edx = c.esp + 0x18u;  // 006FC72C lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006FC730 push 0xD786B4C
    Push(c, c.edx);  // 006FC735 push edx
    W8(c.esp + 0x88u, uint8_t(0xCu));  // 006FC736 mov byte ptr [esp+0x88], 0x0C
    CallAt(c, R32(0x9221C4u), 0x006FC744);  // 006FC73E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FC744 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006FC747 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006FC74B mov esi, eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006FC74D mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011D640, 0x006FC757);  // 006FC752 call 0x0011D640
    Push(c, 0x83AA58u);  // 006FC757 push 0x83AA58
    Push(c, c.ecx);  // 006FC75C push ecx
    c.eax = c.esp;  // 006FC75D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC75F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006FC763 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006FC76A);  // 006FC765 call 0x0011E750
    c.eax = R32(0x921FDCu);  // 006FC76A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006FC76F add esp, 0x08
    if (c.eax != c.ebx) {  // 006FC774 jz 0x006FC77B
        c.ecx = c.eax + 0x4u;  // 006FC776 lea ecx, [eax+0x04]
        goto loc_006FC77D;  // 006FC779 jmp 0x006FC77D
    }
    c.ecx = 0u;  // 006FC77B xor ecx, ecx
loc_006FC77D:
    c.eax = c.esp + 0x10u;  // 006FC77D lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC781 push eax
    c.edx = c.esp + 0x10u;  // 006FC782 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC786 push edx
    c.eax = c.esp + 0x58u;  // 006FC787 lea eax, [esp+0x58]
    Push(c, c.eax);  // 006FC78B push eax
    Push(c, c.ecx);  // 006FC78C push ecx
    c.ecx = R32(c.ecx);  // 006FC78D mov ecx, [ecx]
    c.eax = c.esp;  // 006FC78F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC791 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC795 push 0x170A90
    Push(c, c.ebx);  // 006FC79A push ebx
    Push(c, c.ebx);  // 006FC79B push ebx
    Push(c, c.ebx);  // 006FC79C push ebx
    c.esi = 0x6EC0656Du;  // 006FC79D mov esi, 0x6EC0656D
    Push(c, c.ebx);  // 006FC7A2 push ebx
    W32(c.esp + 0x34u, 0xDA7D5A0Fu);  // 006FC7A3 mov dword ptr [esp+0x34], 0xDA7D5A0F
    W32(c.esp + 0x30u, c.esi);  // 006FC7AB mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC7AF mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC7B6);  // 006FC7B1 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FC7B6 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FC7BB add esp, 0x24
    if (c.eax != c.ebx) {  // 006FC7C0 jz 0x006FC7C7
        c.ecx = c.eax + 0x4u;  // 006FC7C2 lea ecx, [eax+0x04]
        goto loc_006FC7C9;  // 006FC7C5 jmp 0x006FC7C9
    }
    c.ecx = 0u;  // 006FC7C7 xor ecx, ecx
loc_006FC7C9:
    c.edx = c.esp + 0x10u;  // 006FC7C9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC7CD push edx
    c.eax = c.esp + 0x10u;  // 006FC7CE lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC7D2 push eax
    c.edx = c.esp + 0x40u;  // 006FC7D3 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006FC7D7 push edx
    Push(c, c.ecx);  // 006FC7D8 push ecx
    c.ecx = R32(c.ecx);  // 006FC7D9 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC7DB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC7DD mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC7E1 push 0x170A90
    Push(c, c.ebx);  // 006FC7E6 push ebx
    Push(c, c.ebx);  // 006FC7E7 push ebx
    Push(c, c.ebx);  // 006FC7E8 push ebx
    Push(c, c.ebx);  // 006FC7E9 push ebx
    W32(c.esp + 0x34u, 0xDB3BB4D8u);  // 006FC7EA mov dword ptr [esp+0x34], 0xDB3BB4D8
    W32(c.esp + 0x30u, c.esi);  // 006FC7F2 mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC7F6 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC7FD);  // 006FC7F8 call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FC7FD mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FC802 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FC807 jz 0x006FC80E
        c.ecx = c.eax + 0x4u;  // 006FC809 lea ecx, [eax+0x04]
        goto loc_006FC810;  // 006FC80C jmp 0x006FC810
    }
    c.ecx = 0u;  // 006FC80E xor ecx, ecx
loc_006FC810:
    c.edx = c.esp + 0x10u;  // 006FC810 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006FC814 push edx
    c.eax = c.esp + 0x10u;  // 006FC815 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006FC819 push eax
    c.edx = c.esp + 0x28u;  // 006FC81A lea edx, [esp+0x28]
    Push(c, c.edx);  // 006FC81E push edx
    Push(c, c.ecx);  // 006FC81F push ecx
    c.ecx = R32(c.ecx);  // 006FC820 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC822 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006FC824 mov [esp+0x28], esp
    Push(c, 0x170A90u);  // 006FC828 push 0x170A90
    Push(c, c.ebx);  // 006FC82D push ebx
    Push(c, c.ebx);  // 006FC82E push ebx
    Push(c, c.ebx);  // 006FC82F push ebx
    Push(c, c.ebx);  // 006FC830 push ebx
    W32(c.esp + 0x34u, c.edi);  // 006FC831 mov [esp+0x34], edi
    W32(c.esp + 0x30u, c.esi);  // 006FC835 mov [esp+0x30], esi
    W32(c.eax, c.ecx);  // 006FC839 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006FC840);  // 006FC83B call 0x0045DEF0
    c.eax = R32(0x921FDCu);  // 006FC840 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006FC845 add esp, 0x24
    if (c.eax != c.ebx) {  // 006FC84A jz 0x006FC851
        c.eax = c.eax + 0x4u;  // 006FC84C add eax, 0x04
        goto loc_006FC853;  // 006FC84F jmp 0x006FC853
    }
    c.eax = 0u;  // 006FC851 xor eax, eax
loc_006FC853:
    c.eax = R32(c.eax);  // 006FC853 mov eax, [eax]
    Push(c, 0x6EF0656Du);  // 006FC855 push 0x6EF0656D
    Push(c, c.eax);  // 006FC85A push eax
    CallAt(c, R32(0x9221A4u), 0x006FC861);  // 006FC85B call [0x009221A4]
    Push(c, 0x3E800000u);  // 006FC861 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FC86B);  // 006FC866 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC86B mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 006FC870 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006FC875 jz 0x006FC87C
        c.ecx = c.eax + 0x4u;  // 006FC877 lea ecx, [eax+0x04]
        goto loc_006FC87E;  // 006FC87A jmp 0x006FC87E
    }
    c.ecx = 0u;  // 006FC87C xor ecx, ecx
loc_006FC87E:
    c.edx = c.esp + 0x5Cu;  // 006FC87E lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006FC882 push edx
    Push(c, c.ecx);  // 006FC883 push ecx
    c.ecx = R32(c.ecx);  // 006FC884 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC886 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC888 mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC88C push 0x6EECE0
    Push(c, c.ebx);  // 006FC891 push ebx
    Push(c, c.ebx);  // 006FC892 push ebx
    Push(c, c.ebx);  // 006FC893 push ebx
    Push(c, c.ebx);  // 006FC894 push ebx
    W32(c.eax, c.ecx);  // 006FC895 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC89C);  // 006FC897 call 0x004B1850
    Push(c, 0x3DCCCCCDu);  // 006FC89C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FC8A6);  // 006FC8A1 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC8A6 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006FC8AB add esp, 0x20
    if (c.eax != c.ebx) {  // 006FC8B0 jz 0x006FC8B7
        c.ecx = c.eax + 0x4u;  // 006FC8B2 lea ecx, [eax+0x04]
        goto loc_006FC8B9;  // 006FC8B5 jmp 0x006FC8B9
    }
    c.ecx = 0u;  // 006FC8B7 xor ecx, ecx
loc_006FC8B9:
    c.edx = c.esp + 0x44u;  // 006FC8B9 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006FC8BD push edx
    Push(c, c.ecx);  // 006FC8BE push ecx
    c.ecx = R32(c.ecx);  // 006FC8BF mov ecx, [ecx]
    c.eax = c.esp;  // 006FC8C1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC8C3 mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC8C7 push 0x6EECE0
    Push(c, c.ebx);  // 006FC8CC push ebx
    Push(c, c.ebx);  // 006FC8CD push ebx
    Push(c, c.ebx);  // 006FC8CE push ebx
    Push(c, c.ebx);  // 006FC8CF push ebx
    W32(c.eax, c.ecx);  // 006FC8D0 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC8D7);  // 006FC8D2 call 0x004B1850
    Push(c, 0x3DCCCCCDu);  // 006FC8D7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FC8E1);  // 006FC8DC call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC8E1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006FC8E6 add esp, 0x20
    if (c.eax != c.ebx) {  // 006FC8EB jz 0x006FC8F2
        c.ecx = c.eax + 0x4u;  // 006FC8ED lea ecx, [eax+0x04]
        goto loc_006FC8F4;  // 006FC8F0 jmp 0x006FC8F4
    }
    c.ecx = 0u;  // 006FC8F2 xor ecx, ecx
loc_006FC8F4:
    c.edx = c.esp + 0x2Cu;  // 006FC8F4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006FC8F8 push edx
    Push(c, c.ecx);  // 006FC8F9 push ecx
    c.ecx = R32(c.ecx);  // 006FC8FA mov ecx, [ecx]
    c.eax = c.esp;  // 006FC8FC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC8FE mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC902 push 0x6EECE0
    Push(c, c.ebx);  // 006FC907 push ebx
    Push(c, c.ebx);  // 006FC908 push ebx
    Push(c, c.ebx);  // 006FC909 push ebx
    Push(c, c.ebx);  // 006FC90A push ebx
    W32(c.eax, c.ecx);  // 006FC90B mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC912);  // 006FC90D call 0x004B1850
    c.eax = R32(0x921FDCu);  // 006FC912 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 006FC917 add esp, 0x1C
    if (c.eax != c.ebx) {  // 006FC91C jz 0x006FC923
        c.ecx = c.eax + 0x4u;  // 006FC91E lea ecx, [eax+0x04]
        goto loc_006FC925;  // 006FC921 jmp 0x006FC925
    }
    c.ecx = 0u;  // 006FC923 xor ecx, ecx
loc_006FC925:
    c.edx = R32(c.ecx);  // 006FC925 mov edx, [ecx]
    c.eax = c.esi;  // 006FC927 mov eax, esi
    Push(c, c.eax);  // 006FC929 push eax
    Push(c, c.ecx);  // 006FC92A push ecx
    c.eax = c.esp;  // 006FC92B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC92D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006FC931 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006FC938);  // 006FC933 call 0x0011E570
    Push(c, 0x3E800000u);  // 006FC938 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FC942);  // 006FC93D call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC942 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 006FC947 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006FC94C jz 0x006FC953
        c.ecx = c.eax + 0x4u;  // 006FC94E lea ecx, [eax+0x04]
        goto loc_006FC955;  // 006FC951 jmp 0x006FC955
    }
    c.ecx = 0u;  // 006FC953 xor ecx, ecx
loc_006FC955:
    c.eax = c.esp + 0x50u;  // 006FC955 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006FC959 push eax
    Push(c, c.ecx);  // 006FC95A push ecx
    c.ecx = R32(c.ecx);  // 006FC95B mov ecx, [ecx]
    c.eax = c.esp;  // 006FC95D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC95F mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC963 push 0x6EECE0
    Push(c, c.ebx);  // 006FC968 push ebx
    Push(c, c.ebx);  // 006FC969 push ebx
    Push(c, c.ebx);  // 006FC96A push ebx
    Push(c, c.ebx);  // 006FC96B push ebx
    W32(c.eax, c.ecx);  // 006FC96C mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC973);  // 006FC96E call 0x004B1850
    Push(c, 0x3DCCCCCDu);  // 006FC973 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FC97D);  // 006FC978 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC97D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006FC982 add esp, 0x20
    if (c.eax != c.ebx) {  // 006FC987 jz 0x006FC98E
        c.ecx = c.eax + 0x4u;  // 006FC989 lea ecx, [eax+0x04]
        goto loc_006FC990;  // 006FC98C jmp 0x006FC990
    }
    c.ecx = 0u;  // 006FC98E xor ecx, ecx
loc_006FC990:
    c.edx = c.esp + 0x38u;  // 006FC990 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006FC994 push edx
    Push(c, c.ecx);  // 006FC995 push ecx
    c.ecx = R32(c.ecx);  // 006FC996 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC998 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC99A mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC99E push 0x6EECE0
    Push(c, c.ebx);  // 006FC9A3 push ebx
    Push(c, c.ebx);  // 006FC9A4 push ebx
    Push(c, c.ebx);  // 006FC9A5 push ebx
    Push(c, c.ebx);  // 006FC9A6 push ebx
    W32(c.eax, c.ecx);  // 006FC9A7 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC9AE);  // 006FC9A9 call 0x004B1850
    Push(c, 0x3DCCCCCDu);  // 006FC9AE push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FC9B8);  // 006FC9B3 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006FC9B8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006FC9BD add esp, 0x20
    if (c.eax != c.ebx) {  // 006FC9C2 jz 0x006FC9C9
        c.ecx = c.eax + 0x4u;  // 006FC9C4 lea ecx, [eax+0x04]
        goto loc_006FC9CB;  // 006FC9C7 jmp 0x006FC9CB
    }
    c.ecx = 0u;  // 006FC9C9 xor ecx, ecx
loc_006FC9CB:
    c.edx = c.esp + 0x20u;  // 006FC9CB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006FC9CF push edx
    Push(c, c.ecx);  // 006FC9D0 push ecx
    c.ecx = R32(c.ecx);  // 006FC9D1 mov ecx, [ecx]
    c.eax = c.esp;  // 006FC9D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006FC9D5 mov [esp+0x20], esp
    Push(c, 0x6EECE0u);  // 006FC9D9 push 0x6EECE0
    Push(c, c.ebx);  // 006FC9DE push ebx
    Push(c, c.ebx);  // 006FC9DF push ebx
    Push(c, c.ebx);  // 006FC9E0 push ebx
    Push(c, c.ebx);  // 006FC9E1 push ebx
    W32(c.eax, c.ecx);  // 006FC9E2 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x006FC9E9);  // 006FC9E4 call 0x004B1850
    c.eax = R32(c.esp + 0x3Cu);  // 006FC9E9 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006FC9ED add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 006FC9F2 mov byte ptr [esp+0x74], 0x04
    if (ua != ub) {  // 006FC9F7 jz 0x006FCA02
        Push(c, c.eax);  // 006FC9F9 push eax
        CallAt(c, 0x002F5E10, 0x006FC9FF);  // 006FC9FA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FC9FF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006FCA02 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 006FCA08 mov byte ptr [esp+0x74], 0x03
    if (ua != ub) {  // 006FCA0D jz 0x006FCA18
        Push(c, c.eax);  // 006FCA0F push eax
        CallAt(c, 0x002F5E10, 0x006FCA15);  // 006FCA10 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FCA15 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 006FCA18 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 006FCA1E mov byte ptr [esp+0x74], 0x02
    if (ua != ub) {  // 006FCA23 jz 0x006FCA2E
        Push(c, c.eax);  // 006FCA25 push eax
        CallAt(c, 0x002F5E10, 0x006FCA2B);  // 006FCA26 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FCA2B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 006FCA2E mov eax, [esp+0x44]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 006FCA34 mov byte ptr [esp+0x74], 0x01
    if (ua != ub) {  // 006FCA39 jz 0x006FCA44
        Push(c, c.eax);  // 006FCA3B push eax
        CallAt(c, 0x002F5E10, 0x006FCA41);  // 006FCA3C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FCA41 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 006FCA44 mov eax, [esp+0x50]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 006FCA4A mov byte ptr [esp+0x74], bl
    if (ua != ub) {  // 006FCA4E jz 0x006FCA59
        Push(c, c.eax);  // 006FCA50 push eax
        CallAt(c, 0x002F5E10, 0x006FCA56);  // 006FCA51 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FCA56 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x5Cu);  // 006FCA59 mov eax, [esp+0x5C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 006FCA5F mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 006FCA67 jz 0x006FCA72
        Push(c, c.eax);  // 006FCA69 push eax
        CallAt(c, 0x002F5E10, 0x006FCA6F);  // 006FCA6A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FCA6F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 006FCA72 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 006FCA76 pop edi
    c.esi = Pop(c);  // 006FCA77 pop esi
    W32(c.fs_base, c.ecx);  // 006FCA78 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FCA7F pop ebx
    c.esp = c.ebp;  // 006FCA80 mov esp, ebp
    c.ebp = Pop(c);  // 006FCA82 pop ebp
    return Ret(c);  // 006FCA83 ret
}

// BroLvl_mons1_JeepsCrash_2 (00718D50): calls Scr_EndOnString ("jeep crash"), Scr_WaitTillOutputEnt_ORAN, ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetScriptNoteworthy ("jeep1"), the script interface's CRT_atoi, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's CRT_atoi, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetScriptNoteworthy ("jeep2"), the script interface's CRT_atoi, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetScriptNoteworthy ("jeep3"), ScrString_KeyOf, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrCall_ScrEnt_GetScriptNoteworthy, ScrString_KeyOf, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, Scr_StartThread_ent_i_PROLOGUE, Scr_Wait, ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetScriptNoteworthy ("jeep4"), ScrString_KeyOf, BroLvl_mons1_GetEntKey2D315AF3, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, ScrCall_ScrEnt_GetScriptNoteworthy, ScrString_KeyOf, BroLvl_mons1_GetEntKey2D315AF3, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, Scr_StartThread_ent_i_PROLOGUE; threads of BroLvl_mons1_JeepCrashSmithDeath; in an SEH frame, its script strings released
void BroLvl_mons1_JeepsCrash_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00718D50 push 0xFFFFFFFF
    Push(c, 0x36347Eu);  // 00718D52 push 0x36347E
    c.eax = R32(c.fs_base);  // 00718D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00718D5D push eax
    W32(c.fs_base, c.esp);  // 00718D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00718D65 sub esp, 0x18
    Push(c, c.ebx);  // 00718D68 push ebx
    Push(c, c.ebp);  // 00718D69 push ebp
    Push(c, c.esi);  // 00718D6A push esi
    c.esi = 0u;  // 00718D6B xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 00718D6D mov [esp+0x10], esi
    c.ecx = R32(0x921FDCu);  // 00718D71 mov ecx, [0x00921FDC]
    ua = c.ecx; ub = c.esi;
    Push(c, c.edi);  // 00718D79 push edi
    W32(c.esp + 0x10u, c.esi);  // 00718D7A mov [esp+0x10], esi
    if (ua != ub) {  // 00718D7E jz 0x00718D85
        c.ecx = c.ecx + 0x4u;  // 00718D80 add ecx, 0x04
        goto loc_00718D87;  // 00718D83 jmp 0x00718D87
    }
    c.ecx = 0u;  // 00718D85 xor ecx, ecx
loc_00718D87:
    Push(c, 0x812CA0u);  // 00718D87 push 0x812CA0
    Push(c, c.ecx);  // 00718D8C push ecx
    c.ecx = R32(c.ecx);  // 00718D8D mov ecx, [ecx]
    c.eax = c.esp;  // 00718D8F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00718D91 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00718D95 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00718D9C);  // 00718D97 call 0x0011D930
    c.ebp = R32(c.esp + 0x40u);  // 00718D9C mov ebp, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 00718DA0 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 00718DA3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00718DA7 push edx
    c.eax = 0xE2A210CFu;  // 00718DA8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00718DAD push eax
    Push(c, c.ecx);  // 00718DAE push ecx
    c.eax = c.esp;  // 00718DAF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00718DB1 mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 00718DB5 mov [eax], ebp
    CallAt(c, 0x004B1590, 0x00718DBC);  // 00718DB7 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 00718DBC add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 00718DBF lea eax, [esp+0x18]
    Push(c, c.eax);  // 00718DC3 push eax
    c.ecx = c.esp + 0x14u;  // 00718DC4 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x00718DCD);  // 00718DC8 call 0x00119EF0
    W32(c.esp + 0x30u, c.esi);  // 00718DCD mov [esp+0x30], esi
    Push(c, 0x800908u);  // 00718DD1 push 0x800908
    c.esi = 0x1u;  // 00718DD6 mov esi, 0x01
    Push(c, c.eax);  // 00718DDB push eax
    W32(c.esp + 0x1Cu, c.esi);  // 00718DDC mov [esp+0x1C], esi
    CallAt(c, 0x0011D7C0, 0x00718DE5);  // 00718DE0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00718DE5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00718DFF;  // 00718DEA jz 0x00718DFF
    c.ecx = R32(0x921FDCu);  // 00718DEC mov ecx, [0x00921FDC]
    if ((uint32_t(R8(c.ecx + 0x83Cu)) & 0x2u) != 0) goto loc_00718DFF;  // 00718DF9 jnz 0x00718DFF
    SetLow8(c.ebx, 0x1u);  // 00718DFB mov bl, 0x01
    goto loc_00718E01;  // 00718DFD jmp 0x00718E01
loc_00718DFF:
    SetLow8(c.ebx, 0u);  // 00718DFF xor bl, bl
loc_00718E01:
    c.edi = c.edi | 0xFFFFFFFFu;  // 00718E01 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00718E04 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00718E08 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718E11);  // 00718E0C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00719024;  // 00718E13 jz 0x00719024
    c.eax = R32(0x921FDCu);  // 00718E19 mov eax, [0x00921FDC]
    c.ebx = R32(c.eax + 0x83Cu);  // 00718E1E mov ebx, [eax+0x83C]
    c.ebp = 0x2u;  // 00718E24 mov ebp, 0x02
    c.edx = c.esp + 0x18u;  // 00718E29 lea edx, [esp+0x18]
    c.ebx = c.ebx | c.ebp;  // 00718E2D or ebx, ebp
    Push(c, c.edx);  // 00718E2F push edx
    c.ecx = c.esp + 0x3Cu;  // 00718E30 lea ecx, [esp+0x3C]
    W32(c.eax + 0x83Cu, c.ebx);  // 00718E34 mov [eax+0x83C], ebx
    CallAt(c, 0x0011A0D0, 0x00718E3F);  // 00718E3A call 0x0011A0D0
    c.eax = R32(c.eax);  // 00718E3F mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, c.esi);  // 00718E43 mov [esp+0x30], esi
    if (ua != 0) {  // 00718E47 jz 0x00718E4E
        c.eax = c.eax + 0x6u;  // 00718E49 add eax, 0x06
        goto loc_00718E50;  // 00718E4C jmp 0x00718E50
    }
    c.eax = 0u;  // 00718E4E xor eax, eax
loc_00718E50:
    Push(c, c.eax);  // 00718E50 push eax
    CallAt(c, R32(0x9229E0u), 0x00718E57);  // 00718E51 call [0x009229E0]
    c.edi = c.eax;  // 00718E57 mov edi, eax
    c.eax = R32(0x921FDCu);  // 00718E59 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 00718E5E mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 00718E64 push eax
    CallAt(c, 0x0011DB20, 0x00718E6A);  // 00718E65 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 00718E6A add esp, 0x08
    if (c.eax == 0) {  // 00718E6F jnz 0x00718E76
        c.eax = 0x922E94u;  // 00718E71 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00718E76 push 0x2D315AF3
    c.ecx = c.eax;  // 00718E7B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00718E82);  // 00718E7D call 0x0045CD50
    c.esi = c.eax;  // 00718E82 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00718E87 jnbe 0x00718E94
        Push(c, 0x6u);  // 00718E89 push 0x06
        Push(c, 0x3u);  // 00718E8B push 0x03
        c.ecx = c.esi;  // 00718E8D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00718E94);  // 00718E8F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00718E94 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 00718E96 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00718E99 add eax, 0x08
    Push(c, 0x18u);  // 00718E9C push 0x18
    CallAt(c, R32(0x922928u), 0x00718EA4);  // 00718E9E call [0x00922928]
    c.ebx = R32(c.esp + 0x40u);  // 00718EA4 mov ebx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 00718EA8 add esp, 0x04
    if (c.eax != 0) {  // 00718EAD jz 0x00718ECE
        c.ecx = R32(c.esp + 0x10u);  // 00718EAF mov ecx, [esp+0x10]
        W32(c.eax, 0x7FFBE4u);  // 00718EB3 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x715B00u);  // 00718EB9 mov dword ptr [eax+0x04], 0x715B00
        W32(c.eax + 0x8u, c.esi);  // 00718EC0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00718EC3 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 00718EC6 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.edi);  // 00718EC9 mov [eax+0x14], edi
        goto loc_00718ED0;  // 00718ECC jmp 0x00718ED0
    }
    c.eax = 0u;  // 00718ECE xor eax, eax
loc_00718ED0:
    Push(c, 0x0u);  // 00718ED0 push 0x00
    Push(c, c.eax);  // 00718ED2 push eax
    Push(c, c.esi);  // 00718ED3 push esi
    Push(c, 0x0u);  // 00718ED4 push 0x00
    Push(c, 0x0u);  // 00718ED6 push 0x00
    Push(c, 0x0u);  // 00718ED8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00718EE0);  // 00718EDA call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00718EE0 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00718EE3 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00718EE6 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00718EEA mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718EF3);  // 00718EEE call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00718EF3 mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x91Du)));  // 00718EF9 mov al, byte ptr [edx+0x91D]
    if ((c.eax & 0xFF) != 0) goto loc_00718FB2;  // 00718F01 jnz 0x00718FB2
    c.eax = c.esp + 0x14u;  // 00718F07 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00718F0B push eax
    c.ecx = c.esp + 0x3Cu;  // 00718F0C lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x00718F15);  // 00718F10 call 0x0011A0D0
    c.eax = R32(c.eax);  // 00718F15 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, c.ebp);  // 00718F19 mov [esp+0x30], ebp
    if (ua != 0) {  // 00718F1D jz 0x00718F24
        c.eax = c.eax + 0x6u;  // 00718F1F add eax, 0x06
        goto loc_00718F26;  // 00718F22 jmp 0x00718F26
    }
    c.eax = 0u;  // 00718F24 xor eax, eax
loc_00718F26:
    Push(c, c.eax);  // 00718F26 push eax
    CallAt(c, R32(0x9229E0u), 0x00718F2D);  // 00718F27 call [0x009229E0]
    c.esp = c.esp + 0x4u;  // 00718F2D add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 00718F30 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00718F34 push ecx
    c.ecx = R32(0x921FDCu);  // 00718F35 mov ecx, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.eax);  // 00718F3B mov [esp+0x1C], eax
    c.edx = c.esp + 0x40u;  // 00718F3F lea edx, [esp+0x40]
    Push(c, c.edx);  // 00718F43 push edx
    c.eax = c.esp + 0x18u;  // 00718F44 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00718F48 push eax
    c.eax = R32(c.ecx + 0xA3Cu);  // 00718F49 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 00718F4F push eax
    CallAt(c, 0x0011DB20, 0x00718F55);  // 00718F50 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00718F55 add esp, 0x04
    if (c.eax == 0) {  // 00718F5A jnz 0x00718F61
        c.eax = 0x922E94u;  // 00718F5C mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00718F61 push 0x2D315AF3
    c.ecx = c.eax;  // 00718F66 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00718F6D);  // 00718F68 call 0x0045CD50
    c.esi = c.eax;  // 00718F6D mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00718F73 jnbe 0x00718F7F
        Push(c, 0x5u);  // 00718F75 push 0x05
        Push(c, c.ebp);  // 00718F77 push ebp
        c.ecx = c.esi;  // 00718F78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00718F7F);  // 00718F7A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00718F7F mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00718F81 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 00718F84 push ecx
    c.ecx = c.esp;  // 00718F85 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00718F87 mov [esp+0x30], esp
    Push(c, 0x70F6C0u);  // 00718F8B push 0x70F6C0
    Push(c, 0x0u);  // 00718F90 push 0x00
    Push(c, 0x0u);  // 00718F92 push 0x00
    c.eax = c.eax + 0x4u;  // 00718F94 add eax, 0x04
    Push(c, 0x0u);  // 00718F97 push 0x00
    Push(c, 0x0u);  // 00718F99 push 0x00
    W32(c.ecx, c.edx);  // 00718F9B mov [ecx], edx
    CallAt(c, 0x00660240, 0x00718FA2);  // 00718F9D call 0x00660240
    c.esp = c.esp + 0x24u;  // 00718FA2 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00718FA5 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 00718FA9 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718FB2);  // 00718FAD call 0x0011D640
loc_00718FB2:
    Push(c, 0x10u);  // 00718FB2 push 0x10
    CallAt(c, R32(0x922928u), 0x00718FBA);  // 00718FB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00718FBA add esp, 0x04
    if (c.eax != 0) {  // 00718FBF jz 0x00718FDA
        c.ecx = R32(c.esp + 0x38u);  // 00718FC1 mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4A1Cu);  // 00718FC5 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x718D50u);  // 00718FCB mov dword ptr [eax+0x04], 0x718D50
        W32(c.eax + 0x8u, c.ecx);  // 00718FD2 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ebx);  // 00718FD5 mov [eax+0x0C], ebx
        goto loc_00718FDC;  // 00718FD8 jmp 0x00718FDC
    }
    c.eax = 0u;  // 00718FDA xor eax, eax
loc_00718FDC:
    c.edx = R32(c.esp + 0x38u);  // 00718FDC mov edx, [esp+0x38]
    Push(c, 0x0u);  // 00718FE0 push 0x00
    Push(c, c.eax);  // 00718FE2 push eax
    Push(c, c.edx);  // 00718FE3 push edx
    Push(c, 0x0u);  // 00718FE4 push 0x00
    Push(c, 0x0u);  // 00718FE6 push 0x00
    Push(c, 0x0u);  // 00718FE8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00718FF0);  // 00718FEA call [0x0092216C]
    Push(c, 0x40000000u);  // 00718FF0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00718FFA);  // 00718FF5 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00718FFA mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x83Cu);  // 00718FFF mov ecx, [eax+0x83C]
    c.esp = c.esp + 0x1Cu;  // 00719005 add esp, 0x1C
    c.ecx = c.ecx & 0xFFFFFFFDu;  // 00719008 and ecx, 0xFFFFFFFD
    W32(c.eax + 0x83Cu, c.ecx);  // 0071900B mov [eax+0x83C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00719011 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00719015 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0071901C pop edi
    c.esi = Pop(c);  // 0071901D pop esi
    c.ebp = Pop(c);  // 0071901E pop ebp
    c.ebx = Pop(c);  // 0071901F pop ebx
    c.esp = c.esp + 0x24u;  // 00719020 add esp, 0x24
    return Ret(c);  // 00719023 ret
loc_00719024:
    c.eax = c.esp + 0x18u;  // 00719024 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00719028 push eax
    c.ecx = c.esp + 0x14u;  // 00719029 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x00719032);  // 0071902D call 0x00119EF0
    Push(c, 0x81A444u);  // 00719032 push 0x81A444
    Push(c, c.eax);  // 00719037 push eax
    W32(c.esp + 0x38u, 0x3u);  // 00719038 mov dword ptr [esp+0x38], 0x03
    W32(c.esp + 0x1Cu, 0x2u);  // 00719040 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D7C0, 0x0071904D);  // 00719048 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0071904D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00719067;  // 00719052 jz 0x00719067
    c.ecx = R32(0x921FDCu);  // 00719054 mov ecx, [0x00921FDC]
    if ((uint32_t(R8(c.ecx + 0x83Cu)) & 0x8u) != 0) goto loc_00719067;  // 00719061 jnz 0x00719067
    SetLow8(c.ebx, 0x1u);  // 00719063 mov bl, 0x01
    goto loc_00719069;  // 00719065 jmp 0x00719069
loc_00719067:
    SetLow8(c.ebx, 0u);  // 00719067 xor bl, bl
loc_00719069:
    c.ecx = c.esp + 0x18u;  // 00719069 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0071906D mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00719076);  // 00719071 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007191BB;  // 00719078 jz 0x007191BB
    c.eax = R32(0x921FDCu);  // 0071907E mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0x83Cu);  // 00719083 mov edi, [eax+0x83C]
    c.edx = c.esp + 0x14u;  // 00719089 lea edx, [esp+0x14]
    c.edi = c.edi | 0x8u;  // 0071908D or edi, 0x08
    Push(c, c.edx);  // 00719090 push edx
    c.ecx = c.esp + 0x3Cu;  // 00719091 lea ecx, [esp+0x3C]
    W32(c.eax + 0x83Cu, c.edi);  // 00719095 mov [eax+0x83C], edi
    CallAt(c, 0x0011A0D0, 0x007190A0);  // 0071909B call 0x0011A0D0
    c.eax = R32(c.eax);  // 007190A0 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x4u);  // 007190A4 mov dword ptr [esp+0x30], 0x04
    if (ua != 0) {  // 007190AC jz 0x007190B3
        c.eax = c.eax + 0x6u;  // 007190AE add eax, 0x06
        goto loc_007190B5;  // 007190B1 jmp 0x007190B5
    }
    c.eax = 0u;  // 007190B3 xor eax, eax
loc_007190B5:
    Push(c, c.eax);  // 007190B5 push eax
    CallAt(c, R32(0x9229E0u), 0x007190BC);  // 007190B6 call [0x009229E0]
    W32(c.esp + 0x1Cu, c.eax);  // 007190BC mov [esp+0x1C], eax
    c.esp = c.esp + 0x4u;  // 007190C0 add esp, 0x04
    c.eax = c.esp + 0x18u;  // 007190C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007190C7 push eax
    c.eax = R32(0x921FDCu);  // 007190C8 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007190CD mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0x40u;  // 007190D3 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007190D7 push ecx
    c.edx = c.esp + 0x18u;  // 007190D8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007190DC push edx
    Push(c, c.eax);  // 007190DD push eax
    CallAt(c, 0x0011DB20, 0x007190E3);  // 007190DE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007190E3 add esp, 0x04
    if (c.eax == 0) {  // 007190E8 jnz 0x007190EF
        c.eax = 0x922E94u;  // 007190EA mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007190EF push 0x2D315AF3
    c.ecx = c.eax;  // 007190F4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007190FB);  // 007190F6 call 0x0045CD50
    c.esi = c.eax;  // 007190FB mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00719101 jnbe 0x0071910E
        Push(c, 0x5u);  // 00719103 push 0x05
        Push(c, 0x2u);  // 00719105 push 0x02
        c.ecx = c.esi;  // 00719107 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0071910E);  // 00719109 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0071910E mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00719110 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 00719113 push ecx
    c.ecx = c.esp;  // 00719114 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00719116 mov [esp+0x30], esp
    Push(c, 0x70F6C0u);  // 0071911A push 0x70F6C0
    Push(c, 0x0u);  // 0071911F push 0x00
    Push(c, 0x0u);  // 00719121 push 0x00
    c.eax = c.eax + 0x4u;  // 00719123 add eax, 0x04
    Push(c, 0x0u);  // 00719126 push 0x00
    Push(c, 0x0u);  // 00719128 push 0x00
    W32(c.ecx, c.edx);  // 0071912A mov [ecx], edx
    CallAt(c, 0x00660240, 0x00719131);  // 0071912C call 0x00660240
    c.esp = c.esp + 0x24u;  // 00719131 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00719134 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00719138 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00719145);  // 00719140 call 0x0011D640
    Push(c, 0x10u);  // 00719145 push 0x10
    CallAt(c, R32(0x922928u), 0x0071914D);  // 00719147 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071914D add esp, 0x04
    if (c.eax != 0) {  // 00719152 jz 0x00719171
        c.ecx = R32(c.esp + 0x38u);  // 00719154 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00719158 mov edx, [esp+0x3C]
        W32(c.eax, 0x7F4A1Cu);  // 0071915C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x718D50u);  // 00719162 mov dword ptr [eax+0x04], 0x718D50
        W32(c.eax + 0x8u, c.ecx);  // 00719169 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 0071916C mov [eax+0x0C], edx
        goto loc_00719173;  // 0071916F jmp 0x00719173
    }
    c.eax = 0u;  // 00719171 xor eax, eax
loc_00719173:
    Push(c, 0x0u);  // 00719173 push 0x00
    Push(c, c.eax);  // 00719175 push eax
    c.eax = R32(c.esp + 0x40u);  // 00719176 mov eax, [esp+0x40]
    Push(c, c.eax);  // 0071917A push eax
    Push(c, 0x0u);  // 0071917B push 0x00
    Push(c, 0x0u);  // 0071917D push 0x00
    Push(c, 0x0u);  // 0071917F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00719187);  // 00719181 call [0x0092216C]
    Push(c, 0x40000000u);  // 00719187 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00719191);  // 0071918C call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00719191 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x83Cu);  // 00719196 mov ecx, [eax+0x83C]
    c.esp = c.esp + 0x1Cu;  // 0071919C add esp, 0x1C
    c.ecx = c.ecx & 0xFFFFFFF7u;  // 0071919F and ecx, 0xFFFFFFF7
    W32(c.eax + 0x83Cu, c.ecx);  // 007191A2 mov [eax+0x83C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 007191A8 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 007191AC mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 007191B3 pop edi
    c.esi = Pop(c);  // 007191B4 pop esi
    c.ebp = Pop(c);  // 007191B5 pop ebp
    c.ebx = Pop(c);  // 007191B6 pop ebx
    c.esp = c.esp + 0x24u;  // 007191B7 add esp, 0x24
    return Ret(c);  // 007191BA ret
loc_007191BB:
    c.ecx = c.esp + 0x18u;  // 007191BB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007191BF push ecx
    c.ecx = c.esp + 0x14u;  // 007191C0 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x007191C9);  // 007191C4 call 0x00119EF0
    Push(c, 0x81A43Cu);  // 007191C9 push 0x81A43C
    Push(c, c.eax);  // 007191CE push eax
    W32(c.esp + 0x38u, 0x5u);  // 007191CF mov dword ptr [esp+0x38], 0x05
    W32(c.esp + 0x1Cu, 0x4u);  // 007191D7 mov dword ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D7C0, 0x007191E4);  // 007191DF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007191E4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007191FE;  // 007191E9 jz 0x007191FE
    c.edx = R32(0x921FDCu);  // 007191EB mov edx, [0x00921FDC]
    if ((uint32_t(R8(c.edx + 0x83Cu)) & 0x20u) != 0) goto loc_007191FE;  // 007191F8 jnz 0x007191FE
    SetLow8(c.ebx, 0x1u);  // 007191FA mov bl, 0x01
    goto loc_00719200;  // 007191FC jmp 0x00719200
loc_007191FE:
    SetLow8(c.ebx, 0u);  // 007191FE xor bl, bl
loc_00719200:
    c.ecx = c.esp + 0x18u;  // 00719200 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00719204 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0071920D);  // 00719208 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0071920F jz 0x007193BA
        c.eax = R32(0x921FDCu);  // 00719215 mov eax, [0x00921FDC]
        W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | 0x20u);  // 0071921A or dword ptr [eax+0x83C], 0x20
        c.eax = c.esp + 0x18u;  // 00719221 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00719225 push eax
        c.ecx = c.esp + 0x3Cu;  // 00719226 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x0071922F);  // 0071922A call 0x0011A0D0
        Push(c, c.eax);  // 0071922F push eax
        c.ecx = c.esp + 0x24u;  // 00719230 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00719234 push ecx
        W32(c.esp + 0x38u, 0x6u);  // 00719235 mov dword ptr [esp+0x38], 0x06
        CallAt(c, 0x0011BA80, 0x00719242);  // 0071923D call 0x0011BA80
        c.ecx = R32(0x921FDCu);  // 00719242 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00719248 add esp, 0x08
        Push(c, c.eax);  // 0071924B push eax
        c.edx = c.esp + 0x40u;  // 0071924C lea edx, [esp+0x40]
        Push(c, c.edx);  // 00719250 push edx
        c.eax = c.esp + 0x18u;  // 00719251 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00719255 push eax
        c.eax = R32(c.ecx + 0x88Cu);  // 00719256 mov eax, [ecx+0x88C]
        Push(c, c.eax);  // 0071925C push eax
        CallAt(c, 0x0011DB20, 0x00719262);  // 0071925D call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00719262 add esp, 0x04
        if (c.eax == 0) {  // 00719267 jnz 0x0071926E
            c.eax = 0x922E94u;  // 00719269 mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 0071926E push 0x2D315AF3
        c.ecx = c.eax;  // 00719273 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0071927A);  // 00719275 call 0x0045CD50
        c.esi = c.eax;  // 0071927A mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x2u) {  // 00719280 jnbe 0x0071928D
            Push(c, 0x6u);  // 00719282 push 0x06
            Push(c, 0x3u);  // 00719284 push 0x03
            c.ecx = c.esi;  // 00719286 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0071928D);  // 00719288 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0071928D mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 0071928F mov edx, [eax+0x08]
        Push(c, c.ecx);  // 00719292 push ecx
        c.ecx = c.esp;  // 00719293 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00719295 mov [esp+0x24], esp
        Push(c, 0x715B00u);  // 00719299 push 0x715B00
        Push(c, 0x0u);  // 0071929E push 0x00
        Push(c, 0x0u);  // 007192A0 push 0x00
        c.eax = c.eax + 0x8u;  // 007192A2 add eax, 0x08
        Push(c, 0x0u);  // 007192A5 push 0x00
        Push(c, 0x0u);  // 007192A7 push 0x00
        W32(c.ecx, c.edx);  // 007192A9 mov [ecx], edx
        CallAt(c, 0x00660240, 0x007192B0);  // 007192AB call 0x00660240
        c.edi = c.edi | 0xFFFFFFFFu;  // 007192B0 or edi, 0xFFFFFFFF
        c.esp = c.esp + 0x24u;  // 007192B3 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 007192B6 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 007192BA mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x007192C3);  // 007192BE call 0x0011D640
        c.eax = c.esp + 0x18u;  // 007192C3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007192C7 push eax
        c.ecx = c.esp + 0x3Cu;  // 007192C8 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x007192D1);  // 007192CC call 0x0011A0D0
        Push(c, c.eax);  // 007192D1 push eax
        c.ecx = c.esp + 0x24u;  // 007192D2 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 007192D6 push ecx
        W32(c.esp + 0x38u, 0x7u);  // 007192D7 mov dword ptr [esp+0x38], 0x07
        CallAt(c, 0x0011BA80, 0x007192E4);  // 007192DF call 0x0011BA80
        c.ecx = R32(0x921FDCu);  // 007192E4 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 007192EA add esp, 0x08
        Push(c, c.eax);  // 007192ED push eax
        c.edx = c.esp + 0x40u;  // 007192EE lea edx, [esp+0x40]
        Push(c, c.edx);  // 007192F2 push edx
        c.eax = c.esp + 0x18u;  // 007192F3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007192F7 push eax
        c.eax = R32(c.ecx + 0x88Cu);  // 007192F8 mov eax, [ecx+0x88C]
        Push(c, c.eax);  // 007192FE push eax
        CallAt(c, 0x0011DB20, 0x00719304);  // 007192FF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00719304 add esp, 0x04
        if (c.eax == 0) {  // 00719309 jnz 0x00719310
            c.eax = 0x922E94u;  // 0071930B mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 00719310 push 0x2D315AF3
        c.ecx = c.eax;  // 00719315 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0071931C);  // 00719317 call 0x0045CD50
        c.esi = c.eax;  // 0071931C mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x1u) {  // 00719322 jnbe 0x0071932F
            Push(c, 0x5u);  // 00719324 push 0x05
            Push(c, 0x2u);  // 00719326 push 0x02
            c.ecx = c.esi;  // 00719328 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0071932F);  // 0071932A call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0071932F mov eax, [esi]
        c.edx = R32(c.eax + 0x4u);  // 00719331 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 00719334 push ecx
        c.ecx = c.esp;  // 00719335 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00719337 mov [esp+0x24], esp
        Push(c, 0x70F6C0u);  // 0071933B push 0x70F6C0
        Push(c, 0x0u);  // 00719340 push 0x00
        Push(c, 0x0u);  // 00719342 push 0x00
        c.eax = c.eax + 0x4u;  // 00719344 add eax, 0x04
        Push(c, 0x0u);  // 00719347 push 0x00
        Push(c, 0x0u);  // 00719349 push 0x00
        W32(c.ecx, c.edx);  // 0071934B mov [ecx], edx
        CallAt(c, 0x00660240, 0x00719352);  // 0071934D call 0x00660240
        c.esp = c.esp + 0x24u;  // 00719352 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00719355 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 00719359 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00719362);  // 0071935D call 0x0011D640
        c.eax = c.esp + 0x3Cu;  // 00719362 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00719366 push eax
        Push(c, c.ecx);  // 00719367 push ecx
        c.ecx = R32(c.esp + 0x40u);  // 00719368 mov ecx, [esp+0x40]
        c.eax = c.esp;  // 0071936C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0071936E mov [esp+0x28], esp
        Push(c, 0x718D50u);  // 00719372 push 0x718D50
        Push(c, 0x0u);  // 00719377 push 0x00
        Push(c, 0x0u);  // 00719379 push 0x00
        Push(c, 0x0u);  // 0071937B push 0x00
        Push(c, 0x0u);  // 0071937D push 0x00
        W32(c.eax, c.ecx);  // 0071937F mov [eax], ecx
        CallAt(c, 0x0045A680, 0x00719386);  // 00719381 call 0x0045A680
        Push(c, 0x40000000u);  // 00719386 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00719390);  // 0071938B call 0x0011E4F0
        c.eax = R32(0x921FDCu);  // 00719390 mov eax, [0x00921FDC]
        c.ecx = R32(c.eax + 0x83Cu);  // 00719395 mov ecx, [eax+0x83C]
        c.esp = c.esp + 0x20u;  // 0071939B add esp, 0x20
        c.ecx = c.ecx & 0xFFFFFFDFu;  // 0071939E and ecx, 0xFFFFFFDF
        W32(c.eax + 0x83Cu, c.ecx);  // 007193A1 mov [eax+0x83C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 007193A7 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 007193AB mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 007193B2 pop edi
        c.esi = Pop(c);  // 007193B3 pop esi
        c.ebp = Pop(c);  // 007193B4 pop ebp
        c.ebx = Pop(c);  // 007193B5 pop ebx
        c.esp = c.esp + 0x24u;  // 007193B6 add esp, 0x24
        return Ret(c);  // 007193B9 ret
    }
    c.edx = c.esp + 0x18u;  // 007193BA lea edx, [esp+0x18]
    Push(c, c.edx);  // 007193BE push edx
    c.ecx = c.esp + 0x14u;  // 007193BF lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x007193C8);  // 007193C3 call 0x00119EF0
    c.ecx = 0x8u;  // 007193C8 mov ecx, 0x08
    Push(c, 0x81A434u);  // 007193CD push 0x81A434
    Push(c, c.eax);  // 007193D2 push eax
    W32(c.esp + 0x38u, c.ecx);  // 007193D3 mov [esp+0x38], ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 007193D7 mov [esp+0x1C], ecx
    CallAt(c, 0x0011D7C0, 0x007193E0);  // 007193DB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007193E0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007193FA;  // 007193E5 jz 0x007193FA
    c.eax = R32(0x921FDCu);  // 007193E7 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 007193EC mov cl, byte ptr [eax+0x83C]
    if (int8_t((c.ecx & 0xFF)) < 0) goto loc_007193FA;  // 007193F4 js 0x007193FA
    SetLow8(c.ebx, 0x1u);  // 007193F6 mov bl, 0x01
    goto loc_007193FC;  // 007193F8 jmp 0x007193FC
loc_007193FA:
    SetLow8(c.ebx, 0u);  // 007193FA xor bl, bl
loc_007193FC:
    c.ecx = c.esp + 0x18u;  // 007193FC lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00719400 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00719409);  // 00719404 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0071940B jz 0x00719536
        c.eax = R32(0x921FDCu);  // 00719411 mov eax, [0x00921FDC]
        W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | 0x80u);  // 00719416 or dword ptr [eax+0x83C], 0x80
        c.ecx = c.esp + 0x18u;  // 00719420 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00719424 push ecx
        c.ecx = c.esp + 0x3Cu;  // 00719425 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x0071942E);  // 00719429 call 0x0011A0D0
        Push(c, c.eax);  // 0071942E push eax
        c.edx = c.esp + 0x24u;  // 0071942F lea edx, [esp+0x24]
        Push(c, c.edx);  // 00719433 push edx
        W32(c.esp + 0x38u, 0x9u);  // 00719434 mov dword ptr [esp+0x38], 0x09
        CallAt(c, 0x0011BA80, 0x00719441);  // 0071943C call 0x0011BA80
        c.edx = R32(0x921FDCu);  // 00719441 mov edx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00719447 add esp, 0x08
        Push(c, c.eax);  // 0071944A push eax
        c.eax = c.esp + 0x40u;  // 0071944B lea eax, [esp+0x40]
        Push(c, c.eax);  // 0071944F push eax
        c.ecx = c.esp + 0x18u;  // 00719450 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00719454 push ecx
        Push(c, 0x2u);  // 00719455 push 0x02
        Push(c, c.ecx);  // 00719457 push ecx
        c.ecx = R32(c.edx + 0xA8Cu);  // 00719458 mov ecx, [edx+0xA8C]
        c.eax = c.esp;  // 0071945E mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00719460 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 00719464 mov [eax], ecx
        CallAt(c, 0x006F31C0, 0x0071946B);  // 00719466 call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 0071946B add esp, 0x04
        c.ecx = c.eax;  // 0071946E mov ecx, eax
        CallAt(c, 0x0045CB70, 0x00719475);  // 00719470 call 0x0045CB70
        c.edx = R32(c.eax);  // 00719475 mov edx, [eax]
        Push(c, c.ecx);  // 00719477 push ecx
        c.ecx = c.esp;  // 00719478 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0071947A mov [esp+0x24], esp
        Push(c, 0x715B00u);  // 0071947E push 0x715B00
        Push(c, 0x0u);  // 00719483 push 0x00
        Push(c, 0x0u);  // 00719485 push 0x00
        Push(c, 0x0u);  // 00719487 push 0x00
        Push(c, 0x0u);  // 00719489 push 0x00
        W32(c.ecx, c.edx);  // 0071948B mov [ecx], edx
        CallAt(c, 0x00660240, 0x00719492);  // 0071948D call 0x00660240
        c.esp = c.esp + 0x24u;  // 00719492 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00719495 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 00719499 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x007194A2);  // 0071949D call 0x0011D640
        c.eax = c.esp + 0x1Cu;  // 007194A2 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 007194A6 push eax
        c.ecx = c.esp + 0x3Cu;  // 007194A7 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x007194B0);  // 007194AB call 0x0011A0D0
        Push(c, c.eax);  // 007194B0 push eax
        c.ecx = c.esp + 0x28u;  // 007194B1 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 007194B5 push ecx
        W32(c.esp + 0x38u, 0xAu);  // 007194B6 mov dword ptr [esp+0x38], 0x0A
        CallAt(c, 0x0011BA80, 0x007194C3);  // 007194BE call 0x0011BA80
        c.esp = c.esp + 0x8u;  // 007194C3 add esp, 0x08
        Push(c, c.eax);  // 007194C6 push eax
        c.edx = c.esp + 0x40u;  // 007194C7 lea edx, [esp+0x40]
        Push(c, c.edx);  // 007194CB push edx
        c.eax = c.esp + 0x18u;  // 007194CC lea eax, [esp+0x18]
        Push(c, c.eax);  // 007194D0 push eax
        Push(c, c.esi);  // 007194D1 push esi
        Push(c, c.ecx);  // 007194D2 push ecx
        c.ecx = R32(0x921FDCu);  // 007194D3 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0xA8Cu);  // 007194D9 mov edx, [ecx+0xA8C]
        c.eax = c.esp;  // 007194DF mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 007194E1 mov [esp+0x4C], esp
        W32(c.eax, c.edx);  // 007194E5 mov [eax], edx
        CallAt(c, 0x006F31C0, 0x007194EC);  // 007194E7 call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 007194EC add esp, 0x04
        c.ecx = c.eax;  // 007194EF mov ecx, eax
        CallAt(c, 0x0045CB70, 0x007194F6);  // 007194F1 call 0x0045CB70
        c.eax = R32(c.eax);  // 007194F6 mov eax, [eax]
        Push(c, c.ecx);  // 007194F8 push ecx
        c.ecx = c.esp;  // 007194F9 mov ecx, esp
        W32(c.esp + 0x48u, c.esp);  // 007194FB mov [esp+0x48], esp
        Push(c, 0x70F6C0u);  // 007194FF push 0x70F6C0
        Push(c, 0x0u);  // 00719504 push 0x00
        W32(c.ecx, c.eax);  // 00719506 mov [ecx], eax
        Push(c, 0x0u);  // 00719508 push 0x00
        Push(c, 0x0u);  // 0071950A push 0x00
        Push(c, 0x0u);  // 0071950C push 0x00
        CallAt(c, 0x00660240, 0x00719513);  // 0071950E call 0x00660240
        c.esp = c.esp + 0x24u;  // 00719513 add esp, 0x24
        c.ecx = c.esp + 0x1Cu;  // 00719516 lea ecx, [esp+0x1C]
        W32(c.esp + 0x30u, c.edi);  // 0071951A mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00719523);  // 0071951E call 0x0011D640
        c.ecx = R32(c.esp + 0x28u);  // 00719523 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 00719527 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0071952E pop edi
        c.esi = Pop(c);  // 0071952F pop esi
        c.ebp = Pop(c);  // 00719530 pop ebp
        c.ebx = Pop(c);  // 00719531 pop ebx
        c.esp = c.esp + 0x24u;  // 00719532 add esp, 0x24
        return Ret(c);  // 00719535 ret
    }
    c.ecx = c.esp + 0x3Cu;  // 00719536 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0071953A push ecx
    Push(c, c.ecx);  // 0071953B push ecx
    c.eax = c.esp;  // 0071953C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0071953E mov [esp+0x40], esp
    Push(c, 0x718D50u);  // 00719542 push 0x718D50
    Push(c, 0x0u);  // 00719547 push 0x00
    Push(c, 0x0u);  // 00719549 push 0x00
    Push(c, 0x0u);  // 0071954B push 0x00
    Push(c, 0x0u);  // 0071954D push 0x00
    W32(c.eax, c.ebp);  // 0071954F mov [eax], ebp
    CallAt(c, 0x0045A680, 0x00719556);  // 00719551 call 0x0045A680
    c.ecx = R32(c.esp + 0x44u);  // 00719556 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 0071955A add esp, 0x1C
    c.edi = Pop(c);  // 0071955D pop edi
    c.esi = Pop(c);  // 0071955E pop esi
    c.ebp = Pop(c);  // 0071955F pop ebp
    W32(c.fs_base, c.ecx);  // 00719560 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00719567 pop ebx
    c.esp = c.esp + 0x24u;  // 00719568 add esp, 0x24
    return Ret(c);  // 0071956B ret
}

// BroLvl_mons1_TruckLoaders (0071C830): calls the script interface's GScr_GetEntArray ("loader1"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_Spawn, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_Spawn, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M") (2 times), the script interface's ScrEnt_SetAnimname ("truck_loader") (2 times), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("loader2"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_Spawn, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_Spawn, the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M") (2 times), the script interface's ScrEnt_SetAnimname ("truck_loader") (2 times), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("delete intro drones"), the script interface's GScr_Delete (4 times); threads of BroLvl_mons1_CrateAttachDetach; in an SEH frame, its script strings released
void BroLvl_mons1_TruckLoaders(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071C830 push 0xFFFFFFFF
    Push(c, 0x36380Eu);  // 0071C832 push 0x36380E
    c.eax = R32(c.fs_base);  // 0071C837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071C83D push eax
    W32(c.fs_base, c.esp);  // 0071C83E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0071C845 sub esp, 0x48
    Push(c, c.ebx);  // 0071C848 push ebx
    Push(c, c.ebp);  // 0071C849 push ebp
    Push(c, c.esi);  // 0071C84A push esi
    Push(c, c.edi);  // 0071C84B push edi
    Push(c, 0x801CE0u);  // 0071C84C push 0x801CE0
    c.ecx = c.esp + 0x14u;  // 0071C851 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071C85A);  // 0071C855 call 0x0011EB50
    Push(c, 0x0u);  // 0071C85A push 0x00
    Push(c, 0x0u);  // 0071C85C push 0x00
    Push(c, 0x0u);  // 0071C85E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0071C860 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0071C864 push 0xD786B4C
    Push(c, c.eax);  // 0071C869 push eax
    W32(c.esp + 0x74u, 0x0u);  // 0071C86A mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x0071C878);  // 0071C872 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0071C878 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071C87B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071C87E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0071C882 mov ebp, eax
    W32(c.esp + 0x60u, c.esi);  // 0071C884 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071C88D);  // 0071C888 call 0x0011D640
    Push(c, 0x83AB98u);  // 0071C88D push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071C892 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071C89B);  // 0071C896 call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 0071C89B lea ecx, [esp+0x40]
    Push(c, c.ebp);  // 0071C89F push ebp
    Push(c, c.ecx);  // 0071C8A0 push ecx
    W32(c.esp + 0x68u, 0x1u);  // 0071C8A1 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x922B20u), 0x0071C8AF);  // 0071C8A9 call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 0071C8AF mov edx, [eax+0x08]
    c.edi = R32(c.eax);  // 0071C8B2 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0071C8B4 mov ebx, [eax+0x04]
    c.eax = c.esp + 0x54u;  // 0071C8B7 lea eax, [esp+0x54]
    Push(c, c.ebp);  // 0071C8BB push ebp
    Push(c, c.eax);  // 0071C8BC push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0071C8BD mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0071C8C7);  // 0071C8C1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071C8C7 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0071C8C9 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071C8CD mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4Cu);  // 0071C8D0 mov ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0071C8D4 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0071C8D5 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0071C8D9 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0071C8DC push ebx
    Push(c, c.edi);  // 0071C8DD push edi
    W32(c.esp + 0x4Cu, c.eax);  // 0071C8DE mov [esp+0x4C], eax
    CallAt(c, R32(0x92249Cu), 0x0071C8E8);  // 0071C8E2 call [0x0092249C]
    Push(c, c.eax);  // 0071C8E8 push eax
    c.edx = c.esp + 0x48u;  // 0071C8E9 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0071C8ED push edx
    c.eax = c.esp + 0x34u;  // 0071C8EE lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071C8F2 push eax
    CallAt(c, R32(0x9222F0u), 0x0071C8F9);  // 0071C8F3 call [0x009222F0]
    c.ebx = c.eax;  // 0071C8F9 mov ebx, eax
    c.esp = c.esp + 0x28u;  // 0071C8FB add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0071C8FE lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 0071C902 mov [esp+0x14], ebx
    W32(c.esp + 0x60u, c.esi);  // 0071C906 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071C90F);  // 0071C90A call 0x0011D640
    LoadSS(c, 0, R32(0x81C7B0u));  // 0071C90F movss xmm0, dword ptr [0x0081C7B0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071C917 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x81C7ACu));  // 0071C91D movss xmm0, dword ptr [0x0081C7AC]
    c.edx = R32(c.esp + 0x28u);  // 0071C925 mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0071C929 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071C92C movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C7A8u));  // 0071C932 movss xmm0, dword ptr [0x0081C7A8]
    c.eax = R32(c.esp + 0x38u);  // 0071C93A mov eax, [esp+0x38]
    c.ecx = c.esp;  // 0071C93E mov ecx, esp
    W32(c.ecx, c.edx);  // 0071C940 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071C942 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0071C948 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 0071C94C mov [ecx+0x04], eax
    Push(c, c.ebx);  // 0071C94F push ebx
    W32(c.ecx + 0x8u, c.edx);  // 0071C950 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0071C959);  // 0071C953 call [0x00922B24]
    LoadSS(c, 0, R32(0x81C7A4u));  // 0071C959 movss xmm0, dword ptr [0x0081C7A4]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071C961 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C7A0u));  // 0071C967 movss xmm0, dword ptr [0x0081C7A0]
    c.ecx = R32(c.esp + 0x38u);  // 0071C96F mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0071C973 add esp, 0x04
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071C976 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C79Cu));  // 0071C97C movss xmm0, dword ptr [0x0081C79C]
    c.edx = R32(c.esp + 0x38u);  // 0071C984 mov edx, [esp+0x38]
    c.eax = c.esp;  // 0071C988 mov eax, esp
    W32(c.eax, c.ecx);  // 0071C98A mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071C98C movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 0071C992 mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0071C996 mov [eax+0x04], edx
    Push(c, c.ebx);  // 0071C999 push ebx
    W32(c.eax + 0x8u, c.ecx);  // 0071C99A mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x0071C9A3);  // 0071C99D call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071C9A3 add esp, 0x10
    Push(c, 0x83AB98u);  // 0071C9A6 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071C9AB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071C9B4);  // 0071C9AF call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 0071C9B4 lea edx, [esp+0x4C]
    Push(c, c.ebp);  // 0071C9B8 push ebp
    Push(c, c.edx);  // 0071C9B9 push edx
    W32(c.esp + 0x68u, 0x2u);  // 0071C9BA mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922B20u), 0x0071C9C8);  // 0071C9C2 call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 0071C9C8 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 0071C9CB mov edx, [eax+0x08]
    c.edi = R32(c.eax);  // 0071C9CE mov edi, [eax]
    c.eax = c.esp + 0x48u;  // 0071C9D0 lea eax, [esp+0x48]
    Push(c, c.ebp);  // 0071C9D4 push ebp
    Push(c, c.eax);  // 0071C9D5 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0071C9D6 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 0071C9DA mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0071C9E4);  // 0071C9DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071C9E4 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0071C9E6 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071C9EA mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x40u);  // 0071C9ED mov ecx, [esp+0x40]
    W32(c.esp + 0x48u, c.edx);  // 0071C9F1 mov [esp+0x48], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0071C9F5 mov edx, [esp+0x3C]
    c.eax = R32(c.eax + 0x8u);  // 0071C9F9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0071C9FC push ecx
    Push(c, c.edx);  // 0071C9FD push edx
    Push(c, c.edi);  // 0071C9FE push edi
    W32(c.esp + 0x58u, c.eax);  // 0071C9FF mov [esp+0x58], eax
    CallAt(c, R32(0x92249Cu), 0x0071CA09);  // 0071CA03 call [0x0092249C]
    Push(c, c.eax);  // 0071CA09 push eax
    c.eax = c.esp + 0x54u;  // 0071CA0A lea eax, [esp+0x54]
    Push(c, c.eax);  // 0071CA0E push eax
    c.ecx = c.esp + 0x34u;  // 0071CA0F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071CA13 push ecx
    CallAt(c, R32(0x9222F0u), 0x0071CA1A);  // 0071CA14 call [0x009222F0]
    c.edi = c.eax;  // 0071CA1A mov edi, eax
    c.esp = c.esp + 0x28u;  // 0071CA1C add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0071CA1F lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0071CA23 mov [esp+0x18], edi
    W32(c.esp + 0x60u, c.esi);  // 0071CA27 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CA30);  // 0071CA2B call 0x0011D640
    LoadSS(c, 0, R32(0x81C798u));  // 0071CA30 movss xmm0, dword ptr [0x0081C798]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071CA38 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x81C794u));  // 0071CA3E movss xmm0, dword ptr [0x0081C794]
    c.eax = R32(c.esp + 0x28u);  // 0071CA46 mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0071CA4A sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CA4D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C790u));  // 0071CA53 movss xmm0, dword ptr [0x0081C790]
    c.ecx = R32(c.esp + 0x38u);  // 0071CA5B mov ecx, [esp+0x38]
    c.edx = c.esp;  // 0071CA5F mov edx, esp
    W32(c.edx, c.eax);  // 0071CA61 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CA63 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0071CA69 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0071CA6D mov [edx+0x04], ecx
    Push(c, c.edi);  // 0071CA70 push edi
    W32(c.edx + 0x8u, c.eax);  // 0071CA71 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0071CA7A);  // 0071CA74 call [0x00922B24]
    LoadSS(c, 0, R32(0x81C78Cu));  // 0071CA7A movss xmm0, dword ptr [0x0081C78C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CA82 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C788u));  // 0071CA88 movss xmm0, dword ptr [0x0081C788]
    c.edx = R32(c.esp + 0x38u);  // 0071CA90 mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CA94 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x81C784u));  // 0071CA9A movss xmm0, dword ptr [0x0081C784]
    c.esp = c.esp + 0x4u;  // 0071CAA2 add esp, 0x04
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CAA5 movss [esp+0x3C], xmm0
    c.ecx = c.esp;  // 0071CAAB mov ecx, esp
    c.eax = R32(c.esp + 0x38u);  // 0071CAAD mov eax, [esp+0x38]
    W32(c.ecx, c.edx);  // 0071CAB1 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0071CAB3 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 0071CAB7 mov [ecx+0x04], eax
    Push(c, c.edi);  // 0071CABA push edi
    W32(c.ecx + 0x8u, c.edx);  // 0071CABB mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0071CAC4);  // 0071CABE call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071CAC4 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071CAC7 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071CACC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CAD5);  // 0071CAD0 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0071CAD5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071CAD9 push eax
    Push(c, c.ebx);  // 0071CADA push ebx
    W32(c.esp + 0x68u, 0x3u);  // 0071CADB mov dword ptr [esp+0x68], 0x03
    CallAt(c, R32(0x922674u), 0x0071CAE9);  // 0071CAE3 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071CAE9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CAEC lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CAF0 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CAF9);  // 0071CAF4 call 0x0011D640
    Push(c, 0x81BE5Cu);  // 0071CAF9 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071CAFE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CB07);  // 0071CB02 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0071CB07 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071CB0B push ecx
    Push(c, c.edi);  // 0071CB0C push edi
    W32(c.esp + 0x68u, 0x4u);  // 0071CB0D mov dword ptr [esp+0x68], 0x04
    CallAt(c, R32(0x922674u), 0x0071CB1B);  // 0071CB15 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071CB1B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CB1E lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CB22 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CB2B);  // 0071CB26 call 0x0011D640
    Push(c, 0x801CD0u);  // 0071CB2B push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0071CB30 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CB39);  // 0071CB34 call 0x0011EB50
    Push(c, c.ecx);  // 0071CB39 push ecx
    c.edx = c.esp + 0x14u;  // 0071CB3A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0071CB3E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071CB40 mov [esp+0x24], esp
    Push(c, c.edx);  // 0071CB44 push edx
    W32(c.esp + 0x68u, 0x5u);  // 0071CB45 mov dword ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D5E0, 0x0071CB52);  // 0071CB4D call 0x0011D5E0
    Push(c, c.ebx);  // 0071CB52 push ebx
    CallAt(c, R32(0x922C44u), 0x0071CB59);  // 0071CB53 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071CB59 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CB5C lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CB60 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CB69);  // 0071CB64 call 0x0011D640
    Push(c, 0x801CD0u);  // 0071CB69 push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0071CB6E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CB77);  // 0071CB72 call 0x0011EB50
    Push(c, c.ecx);  // 0071CB77 push ecx
    c.eax = c.esp + 0x14u;  // 0071CB78 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0071CB7C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071CB7E mov [esp+0x24], esp
    Push(c, c.eax);  // 0071CB82 push eax
    W32(c.esp + 0x68u, 0x6u);  // 0071CB83 mov dword ptr [esp+0x68], 0x06
    CallAt(c, 0x0011D5E0, 0x0071CB90);  // 0071CB8B call 0x0011D5E0
    Push(c, c.edi);  // 0071CB90 push edi
    CallAt(c, R32(0x922C44u), 0x0071CB97);  // 0071CB91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071CB97 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CB9A lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CB9E mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CBA7);  // 0071CBA2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071CBA7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071CBAB push ecx
    c.ecx = c.esp + 0x18u;  // 0071CBAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0071CBB5);  // 0071CBB0 call 0x0011A170
    Push(c, c.eax);  // 0071CBB5 push eax
    c.edx = c.esp + 0x24u;  // 0071CBB6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071CBBA push edx
    W32(c.esp + 0x68u, 0x7u);  // 0071CBBB mov dword ptr [esp+0x68], 0x07
    CallAt(c, 0x0011D8B0, 0x0071CBC8);  // 0071CBC3 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071CBC8 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071CBCE add esp, 0x08
    Push(c, c.eax);  // 0071CBD1 push eax
    c.ecx = c.ecx + 0x238u;  // 0071CBD2 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071CBDD);  // 0071CBD8 call 0x00461120
    Push(c, c.eax);  // 0071CBDD push eax
    Push(c, c.ebx);  // 0071CBDE push ebx
    CallAt(c, R32(0x9225F0u), 0x0071CBE5);  // 0071CBDF call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071CBE5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CBE8 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CBEC mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CBF5);  // 0071CBF0 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0071CBF5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071CBF9 push eax
    c.ecx = c.esp + 0x1Cu;  // 0071CBFA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0071CC03);  // 0071CBFE call 0x0011A170
    Push(c, c.eax);  // 0071CC03 push eax
    c.ecx = c.esp + 0x24u;  // 0071CC04 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071CC08 push ecx
    W32(c.esp + 0x68u, 0x8u);  // 0071CC09 mov dword ptr [esp+0x68], 0x08
    CallAt(c, 0x0011D8B0, 0x0071CC16);  // 0071CC11 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071CC16 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071CC1C add esp, 0x08
    Push(c, c.eax);  // 0071CC1F push eax
    c.ecx = c.ecx + 0x238u;  // 0071CC20 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071CC2B);  // 0071CC26 call 0x00461120
    Push(c, c.eax);  // 0071CC2B push eax
    Push(c, c.edi);  // 0071CC2C push edi
    CallAt(c, R32(0x9225F0u), 0x0071CC33);  // 0071CC2D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071CC33 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CC36 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CC3A mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CC43);  // 0071CC3E call 0x0011D640
    Push(c, 0x10u);  // 0071CC43 push 0x10
    CallAt(c, R32(0x922928u), 0x0071CC4B);  // 0071CC45 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071CC4B add esp, 0x04
    if (c.eax != 0) {  // 0071CC50 jz 0x0071CC6B
        W32(c.eax, 0x7F4A1Cu);  // 0071CC52 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x708A60u);  // 0071CC58 mov dword ptr [eax+0x04], 0x708A60
        W32(c.eax + 0x8u, c.ebx);  // 0071CC5F mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x1u);  // 0071CC62 mov dword ptr [eax+0x0C], 0x01
        goto loc_0071CC6D;  // 0071CC69 jmp 0x0071CC6D
    }
    c.eax = 0u;  // 0071CC6B xor eax, eax
loc_0071CC6D:
    Push(c, 0x0u);  // 0071CC6D push 0x00
    Push(c, c.eax);  // 0071CC6F push eax
    Push(c, c.ebx);  // 0071CC70 push ebx
    Push(c, 0x0u);  // 0071CC71 push 0x00
    Push(c, 0x0u);  // 0071CC73 push 0x00
    Push(c, 0x0u);  // 0071CC75 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071CC7D);  // 0071CC77 call [0x0092216C]
    Push(c, 0x10u);  // 0071CC7D push 0x10
    CallAt(c, R32(0x922928u), 0x0071CC85);  // 0071CC7F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071CC85 add esp, 0x1C
    if (c.eax != 0) {  // 0071CC8A jz 0x0071CCA5
        W32(c.eax, 0x7F4A1Cu);  // 0071CC8C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x708A60u);  // 0071CC92 mov dword ptr [eax+0x04], 0x708A60
        W32(c.eax + 0x8u, c.edi);  // 0071CC99 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 0071CC9C mov dword ptr [eax+0x0C], 0x02
        goto loc_0071CCA7;  // 0071CCA3 jmp 0x0071CCA7
    }
    c.eax = 0u;  // 0071CCA5 xor eax, eax
loc_0071CCA7:
    Push(c, 0x0u);  // 0071CCA7 push 0x00
    Push(c, c.eax);  // 0071CCA9 push eax
    Push(c, c.edi);  // 0071CCAA push edi
    Push(c, 0x0u);  // 0071CCAB push 0x00
    Push(c, 0x0u);  // 0071CCAD push 0x00
    Push(c, 0x0u);  // 0071CCAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071CCB7);  // 0071CCB1 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0071CCB7 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0071CCC1);  // 0071CCBC call 0x0011E4F0
    Push(c, c.ebp);  // 0071CCC1 push ebp
    CallAt(c, R32(0x922540u), 0x0071CCC8);  // 0071CCC2 call [0x00922540]
    Push(c, 0xCu);  // 0071CCC8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071CCD0);  // 0071CCCA call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0071CCD0 add esp, 0x24
    if (c.eax != 0) {  // 0071CCD5 jz 0x0071CCE9
        W32(c.eax, 0x7F5BA0u);  // 0071CCD7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5FE0u);  // 0071CCDD mov dword ptr [eax+0x04], 0x6E5FE0
        W32(c.eax + 0x8u, c.ebx);  // 0071CCE4 mov [eax+0x08], ebx
        goto loc_0071CCEB;  // 0071CCE7 jmp 0x0071CCEB
    }
    c.eax = 0u;  // 0071CCE9 xor eax, eax
loc_0071CCEB:
    Push(c, 0x0u);  // 0071CCEB push 0x00
    Push(c, c.eax);  // 0071CCED push eax
    Push(c, c.ebx);  // 0071CCEE push ebx
    Push(c, 0x0u);  // 0071CCEF push 0x00
    Push(c, 0x0u);  // 0071CCF1 push 0x00
    Push(c, 0x0u);  // 0071CCF3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071CCFB);  // 0071CCF5 call [0x0092216C]
    Push(c, 0xCu);  // 0071CCFB push 0x0C
    CallAt(c, R32(0x922928u), 0x0071CD03);  // 0071CCFD call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071CD03 add esp, 0x1C
    if (c.eax != 0) {  // 0071CD08 jz 0x0071CD1C
        W32(c.eax, 0x7F5BA0u);  // 0071CD0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5FE0u);  // 0071CD10 mov dword ptr [eax+0x04], 0x6E5FE0
        W32(c.eax + 0x8u, c.edi);  // 0071CD17 mov [eax+0x08], edi
        goto loc_0071CD1E;  // 0071CD1A jmp 0x0071CD1E
    }
    c.eax = 0u;  // 0071CD1C xor eax, eax
loc_0071CD1E:
    Push(c, 0x0u);  // 0071CD1E push 0x00
    Push(c, c.eax);  // 0071CD20 push eax
    Push(c, c.edi);  // 0071CD21 push edi
    Push(c, 0x0u);  // 0071CD22 push 0x00
    Push(c, 0x0u);  // 0071CD24 push 0x00
    Push(c, 0x0u);  // 0071CD26 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071CD2E);  // 0071CD28 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071CD2E add esp, 0x18
    Push(c, 0x801CE8u);  // 0071CD31 push 0x801CE8
    c.ecx = c.esp + 0x14u;  // 0071CD36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CD3F);  // 0071CD3A call 0x0011EB50
    Push(c, 0x0u);  // 0071CD3F push 0x00
    Push(c, 0x0u);  // 0071CD41 push 0x00
    Push(c, 0x0u);  // 0071CD43 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0071CD45 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0071CD49 push 0xD786B4C
    Push(c, c.edx);  // 0071CD4E push edx
    W32(c.esp + 0x74u, 0x9u);  // 0071CD4F mov dword ptr [esp+0x74], 0x09
    CallAt(c, R32(0x9221C4u), 0x0071CD5D);  // 0071CD57 call [0x009221C4]
    c.ebx = c.eax;  // 0071CD5D mov ebx, eax
    c.esp = c.esp + 0x14u;  // 0071CD5F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0071CD62 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 0071CD66 mov [esp+0x20], ebx
    W32(c.esp + 0x60u, c.esi);  // 0071CD6A mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CD73);  // 0071CD6E call 0x0011D640
    Push(c, 0x83AB98u);  // 0071CD73 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071CD78 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CD81);  // 0071CD7C call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 0071CD81 lea eax, [esp+0x4C]
    Push(c, c.ebx);  // 0071CD85 push ebx
    Push(c, c.eax);  // 0071CD86 push eax
    W32(c.esp + 0x68u, 0xAu);  // 0071CD87 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x922B20u), 0x0071CD95);  // 0071CD8F call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 0071CD95 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 0071CD98 mov edx, [eax+0x08]
    c.ebp = R32(c.eax);  // 0071CD9B mov ebp, [eax]
    c.eax = c.esp + 0x48u;  // 0071CD9D lea eax, [esp+0x48]
    Push(c, c.ebx);  // 0071CDA1 push ebx
    Push(c, c.eax);  // 0071CDA2 push eax
    W32(c.esp + 0x48u, c.ecx);  // 0071CDA3 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0071CDA7 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0071CDB1);  // 0071CDAB call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071CDB1 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0071CDB3 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071CDB7 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4Cu);  // 0071CDBA mov ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.edx);  // 0071CDBE mov [esp+0x3C], edx
    c.edx = R32(c.esp + 0x48u);  // 0071CDC2 mov edx, [esp+0x48]
    c.eax = R32(c.eax + 0x8u);  // 0071CDC6 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0071CDC9 push ecx
    Push(c, c.edx);  // 0071CDCA push edx
    Push(c, c.ebp);  // 0071CDCB push ebp
    W32(c.esp + 0x4Cu, c.eax);  // 0071CDCC mov [esp+0x4C], eax
    CallAt(c, R32(0x92249Cu), 0x0071CDD6);  // 0071CDD0 call [0x0092249C]
    Push(c, c.eax);  // 0071CDD6 push eax
    c.eax = c.esp + 0x48u;  // 0071CDD7 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0071CDDB push eax
    c.ecx = c.esp + 0x34u;  // 0071CDDC lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071CDE0 push ecx
    CallAt(c, R32(0x9222F0u), 0x0071CDE7);  // 0071CDE1 call [0x009222F0]
    c.ebp = c.eax;  // 0071CDE7 mov ebp, eax
    c.esp = c.esp + 0x28u;  // 0071CDE9 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0071CDEC lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebp);  // 0071CDF0 mov [esp+0x18], ebp
    W32(c.esp + 0x60u, c.esi);  // 0071CDF4 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CDFD);  // 0071CDF8 call 0x0011D640
    LoadSS(c, 0, R32(0x81C780u));  // 0071CDFD movss xmm0, dword ptr [0x0081C780]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071CE05 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x81C77Cu));  // 0071CE0B movss xmm0, dword ptr [0x0081C77C]
    c.eax = R32(c.esp + 0x28u);  // 0071CE13 mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0071CE17 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CE1A movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C778u));  // 0071CE20 movss xmm0, dword ptr [0x0081C778]
    c.ecx = R32(c.esp + 0x38u);  // 0071CE28 mov ecx, [esp+0x38]
    c.edx = c.esp;  // 0071CE2C mov edx, esp
    W32(c.edx, c.eax);  // 0071CE2E mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CE30 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0071CE36 mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0071CE3A mov [edx+0x04], ecx
    Push(c, c.ebp);  // 0071CE3D push ebp
    W32(c.edx + 0x8u, c.eax);  // 0071CE3E mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0071CE47);  // 0071CE41 call [0x00922B24]
    LoadSS(c, 0, R32(0x81C774u));  // 0071CE47 movss xmm0, dword ptr [0x0081C774]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CE4F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C770u));  // 0071CE55 movss xmm0, dword ptr [0x0081C770]
    c.edx = R32(c.esp + 0x38u);  // 0071CE5D mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0071CE61 add esp, 0x04
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CE64 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C76Cu));  // 0071CE6A movss xmm0, dword ptr [0x0081C76C]
    c.eax = R32(c.esp + 0x38u);  // 0071CE72 mov eax, [esp+0x38]
    c.ecx = c.esp;  // 0071CE76 mov ecx, esp
    W32(c.ecx, c.edx);  // 0071CE78 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CE7A movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0071CE80 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 0071CE84 mov [ecx+0x04], eax
    Push(c, c.ebp);  // 0071CE87 push ebp
    W32(c.ecx + 0x8u, c.edx);  // 0071CE88 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0071CE91);  // 0071CE8B call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071CE91 add esp, 0x10
    Push(c, 0x83AB98u);  // 0071CE94 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0071CE99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CEA2);  // 0071CE9D call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 0071CEA2 lea eax, [esp+0x4C]
    Push(c, c.ebx);  // 0071CEA6 push ebx
    Push(c, c.eax);  // 0071CEA7 push eax
    W32(c.esp + 0x68u, 0xBu);  // 0071CEA8 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x922B20u), 0x0071CEB6);  // 0071CEB0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071CEB6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0071CEB8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071CEBB mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0071CEBE mov [esp+0x30], ecx
    c.ecx = c.esp + 0x48u;  // 0071CEC2 lea ecx, [esp+0x48]
    Push(c, c.ebx);  // 0071CEC6 push ebx
    Push(c, c.ecx);  // 0071CEC7 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0071CEC8 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0071CECC mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0071CED6);  // 0071CED0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0071CED6 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0071CED8 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071CEDC mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0071CEDF mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071CEE3 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x40u);  // 0071CEE6 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x3Cu);  // 0071CEEA mov ecx, [esp+0x3C]
    Push(c, c.eax);  // 0071CEEE push eax
    W32(c.esp + 0x50u, c.edx);  // 0071CEEF mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0071CEF3 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 0071CEF7 push ecx
    Push(c, c.edx);  // 0071CEF8 push edx
    CallAt(c, R32(0x92249Cu), 0x0071CEFF);  // 0071CEF9 call [0x0092249C]
    Push(c, c.eax);  // 0071CEFF push eax
    c.eax = c.esp + 0x54u;  // 0071CF00 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0071CF04 push eax
    c.ecx = c.esp + 0x34u;  // 0071CF05 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071CF09 push ecx
    CallAt(c, R32(0x9222F0u), 0x0071CF10);  // 0071CF0A call [0x009222F0]
    c.ebx = c.eax;  // 0071CF10 mov ebx, eax
    c.esp = c.esp + 0x28u;  // 0071CF12 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0071CF15 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 0071CF19 mov [esp+0x1C], ebx
    W32(c.esp + 0x60u, c.esi);  // 0071CF1D mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CF26);  // 0071CF21 call 0x0011D640
    LoadSS(c, 0, R32(0x81C768u));  // 0071CF26 movss xmm0, dword ptr [0x0081C768]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071CF2E movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x81C764u));  // 0071CF34 movss xmm0, dword ptr [0x0081C764]
    c.eax = R32(c.esp + 0x28u);  // 0071CF3C mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0071CF40 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CF43 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C760u));  // 0071CF49 movss xmm0, dword ptr [0x0081C760]
    c.ecx = R32(c.esp + 0x38u);  // 0071CF51 mov ecx, [esp+0x38]
    c.edx = c.esp;  // 0071CF55 mov edx, esp
    W32(c.edx, c.eax);  // 0071CF57 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CF59 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0071CF5F mov eax, [esp+0x3C]
    W32(c.edx + 0x4u, c.ecx);  // 0071CF63 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 0071CF66 push ebx
    W32(c.edx + 0x8u, c.eax);  // 0071CF67 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0071CF70);  // 0071CF6A call [0x00922B24]
    LoadSS(c, 0, R32(0x81C75Cu));  // 0071CF70 movss xmm0, dword ptr [0x0081C75C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CF78 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C758u));  // 0071CF7E movss xmm0, dword ptr [0x0081C758]
    c.edx = R32(c.esp + 0x38u);  // 0071CF86 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0071CF8A add esp, 0x04
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071CF8D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x81C754u));  // 0071CF93 movss xmm0, dword ptr [0x0081C754]
    c.eax = R32(c.esp + 0x38u);  // 0071CF9B mov eax, [esp+0x38]
    c.ecx = c.esp;  // 0071CF9F mov ecx, esp
    W32(c.ecx, c.edx);  // 0071CFA1 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071CFA3 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 0071CFA9 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 0071CFAD mov [ecx+0x04], eax
    Push(c, c.ebx);  // 0071CFB0 push ebx
    W32(c.ecx + 0x8u, c.edx);  // 0071CFB1 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0071CFBA);  // 0071CFB4 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071CFBA add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071CFBD push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071CFC2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CFCB);  // 0071CFC6 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0071CFCB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071CFCF push eax
    Push(c, c.ebp);  // 0071CFD0 push ebp
    W32(c.esp + 0x68u, 0xCu);  // 0071CFD1 mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x922674u), 0x0071CFDF);  // 0071CFD9 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071CFDF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071CFE2 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071CFE6 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071CFEF);  // 0071CFEA call 0x0011D640
    Push(c, 0x81BE5Cu);  // 0071CFEF push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0071CFF4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071CFFD);  // 0071CFF8 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0071CFFD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071D001 push ecx
    Push(c, c.ebx);  // 0071D002 push ebx
    W32(c.esp + 0x68u, 0xDu);  // 0071D003 mov dword ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x922674u), 0x0071D011);  // 0071D00B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071D011 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071D014 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071D018 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071D021);  // 0071D01C call 0x0011D640
    Push(c, 0x801CD0u);  // 0071D021 push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0071D026 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071D02F);  // 0071D02A call 0x0011EB50
    Push(c, c.ecx);  // 0071D02F push ecx
    c.edx = c.esp + 0x14u;  // 0071D030 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0071D034 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0071D036 mov [esp+0x28], esp
    Push(c, c.edx);  // 0071D03A push edx
    W32(c.esp + 0x68u, 0xEu);  // 0071D03B mov dword ptr [esp+0x68], 0x0E
    CallAt(c, 0x0011D5E0, 0x0071D048);  // 0071D043 call 0x0011D5E0
    Push(c, c.ebp);  // 0071D048 push ebp
    CallAt(c, R32(0x922C44u), 0x0071D04F);  // 0071D049 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071D04F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071D052 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071D056 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071D05F);  // 0071D05A call 0x0011D640
    Push(c, 0x801CD0u);  // 0071D05F push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0071D064 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071D06D);  // 0071D068 call 0x0011EB50
    Push(c, c.ecx);  // 0071D06D push ecx
    c.eax = c.esp + 0x14u;  // 0071D06E lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0071D072 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0071D074 mov [esp+0x28], esp
    Push(c, c.eax);  // 0071D078 push eax
    W32(c.esp + 0x68u, 0xFu);  // 0071D079 mov dword ptr [esp+0x68], 0x0F
    CallAt(c, 0x0011D5E0, 0x0071D086);  // 0071D081 call 0x0011D5E0
    Push(c, c.ebx);  // 0071D086 push ebx
    CallAt(c, R32(0x922C44u), 0x0071D08D);  // 0071D087 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071D08D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071D090 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071D094 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071D09D);  // 0071D098 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071D09D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071D0A1 push ecx
    c.ecx = c.esp + 0x1Cu;  // 0071D0A2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0071D0AB);  // 0071D0A6 call 0x0011A170
    Push(c, c.eax);  // 0071D0AB push eax
    c.edx = c.esp + 0x28u;  // 0071D0AC lea edx, [esp+0x28]
    Push(c, c.edx);  // 0071D0B0 push edx
    W32(c.esp + 0x68u, 0x10u);  // 0071D0B1 mov dword ptr [esp+0x68], 0x10
    CallAt(c, 0x0011D8B0, 0x0071D0BE);  // 0071D0B9 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071D0BE mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071D0C4 add esp, 0x08
    Push(c, c.eax);  // 0071D0C7 push eax
    c.ecx = c.ecx + 0x238u;  // 0071D0C8 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071D0D3);  // 0071D0CE call 0x00461120
    Push(c, c.eax);  // 0071D0D3 push eax
    Push(c, c.ebp);  // 0071D0D4 push ebp
    CallAt(c, R32(0x9225F0u), 0x0071D0DB);  // 0071D0D5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071D0DB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071D0DE lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.esi);  // 0071D0E2 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071D0EB);  // 0071D0E6 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0071D0EB lea eax, [esp+0x18]
    Push(c, c.eax);  // 0071D0EF push eax
    c.ecx = c.esp + 0x20u;  // 0071D0F0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011A170, 0x0071D0F9);  // 0071D0F4 call 0x0011A170
    Push(c, c.eax);  // 0071D0F9 push eax
    c.ecx = c.esp + 0x28u;  // 0071D0FA lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071D0FE push ecx
    W32(c.esp + 0x68u, 0x11u);  // 0071D0FF mov dword ptr [esp+0x68], 0x11
    CallAt(c, 0x0011D8B0, 0x0071D10C);  // 0071D107 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071D10C mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071D112 add esp, 0x08
    Push(c, c.eax);  // 0071D115 push eax
    c.ecx = c.ecx + 0x238u;  // 0071D116 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071D121);  // 0071D11C call 0x00461120
    Push(c, c.eax);  // 0071D121 push eax
    Push(c, c.ebx);  // 0071D122 push ebx
    CallAt(c, R32(0x9225F0u), 0x0071D129);  // 0071D123 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071D129 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0071D12C lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 0071D130 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0071D139);  // 0071D134 call 0x0011D640
    Push(c, 0x10u);  // 0071D139 push 0x10
    CallAt(c, R32(0x922928u), 0x0071D141);  // 0071D13B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071D141 add esp, 0x04
    if (c.eax != 0) {  // 0071D146 jz 0x0071D161
        W32(c.eax, 0x7F4A1Cu);  // 0071D148 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x708A60u);  // 0071D14E mov dword ptr [eax+0x04], 0x708A60
        W32(c.eax + 0x8u, c.ebp);  // 0071D155 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0x1u);  // 0071D158 mov dword ptr [eax+0x0C], 0x01
        goto loc_0071D163;  // 0071D15F jmp 0x0071D163
    }
    c.eax = 0u;  // 0071D161 xor eax, eax
loc_0071D163:
    Push(c, 0x0u);  // 0071D163 push 0x00
    Push(c, c.eax);  // 0071D165 push eax
    Push(c, c.ebp);  // 0071D166 push ebp
    Push(c, 0x0u);  // 0071D167 push 0x00
    Push(c, 0x0u);  // 0071D169 push 0x00
    Push(c, 0x0u);  // 0071D16B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071D173);  // 0071D16D call [0x0092216C]
    Push(c, 0x10u);  // 0071D173 push 0x10
    CallAt(c, R32(0x922928u), 0x0071D17B);  // 0071D175 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071D17B add esp, 0x1C
    if (c.eax != 0) {  // 0071D180 jz 0x0071D19B
        W32(c.eax, 0x7F4A1Cu);  // 0071D182 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x708A60u);  // 0071D188 mov dword ptr [eax+0x04], 0x708A60
        W32(c.eax + 0x8u, c.ebx);  // 0071D18F mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x2u);  // 0071D192 mov dword ptr [eax+0x0C], 0x02
        goto loc_0071D19D;  // 0071D199 jmp 0x0071D19D
    }
    c.eax = 0u;  // 0071D19B xor eax, eax
loc_0071D19D:
    Push(c, 0x0u);  // 0071D19D push 0x00
    Push(c, c.eax);  // 0071D19F push eax
    Push(c, c.ebx);  // 0071D1A0 push ebx
    Push(c, 0x0u);  // 0071D1A1 push 0x00
    Push(c, 0x0u);  // 0071D1A3 push 0x00
    Push(c, 0x0u);  // 0071D1A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071D1AD);  // 0071D1A7 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0071D1AD push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0071D1B7);  // 0071D1B2 call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 0071D1B7 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0071D1BB push edx
    CallAt(c, R32(0x922540u), 0x0071D1C2);  // 0071D1BC call [0x00922540]
    Push(c, 0xCu);  // 0071D1C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071D1CA);  // 0071D1C4 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0071D1CA add esp, 0x24
    if (c.eax != 0) {  // 0071D1CF jz 0x0071D1E3
        W32(c.eax, 0x7F5BA0u);  // 0071D1D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5FE0u);  // 0071D1D7 mov dword ptr [eax+0x04], 0x6E5FE0
        W32(c.eax + 0x8u, c.ebp);  // 0071D1DE mov [eax+0x08], ebp
        goto loc_0071D1E5;  // 0071D1E1 jmp 0x0071D1E5
    }
    c.eax = 0u;  // 0071D1E3 xor eax, eax
loc_0071D1E5:
    Push(c, 0x0u);  // 0071D1E5 push 0x00
    Push(c, c.eax);  // 0071D1E7 push eax
    Push(c, c.ebp);  // 0071D1E8 push ebp
    Push(c, 0x0u);  // 0071D1E9 push 0x00
    Push(c, 0x0u);  // 0071D1EB push 0x00
    Push(c, 0x0u);  // 0071D1ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071D1F5);  // 0071D1EF call [0x0092216C]
    Push(c, 0xCu);  // 0071D1F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071D1FD);  // 0071D1F7 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071D1FD add esp, 0x1C
    if (c.eax != 0) {  // 0071D202 jz 0x0071D216
        W32(c.eax, 0x7F5BA0u);  // 0071D204 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5FE0u);  // 0071D20A mov dword ptr [eax+0x04], 0x6E5FE0
        W32(c.eax + 0x8u, c.ebx);  // 0071D211 mov [eax+0x08], ebx
        goto loc_0071D218;  // 0071D214 jmp 0x0071D218
    }
    c.eax = 0u;  // 0071D216 xor eax, eax
loc_0071D218:
    Push(c, 0x0u);  // 0071D218 push 0x00
    Push(c, c.eax);  // 0071D21A push eax
    Push(c, c.ebx);  // 0071D21B push ebx
    Push(c, 0x0u);  // 0071D21C push 0x00
    Push(c, 0x0u);  // 0071D21E push 0x00
    Push(c, 0x0u);  // 0071D220 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071D228);  // 0071D222 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071D228 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071D22D add esp, 0x18
    if (c.eax != 0) {  // 0071D232 jz 0x0071D239
        c.ecx = c.eax + 0x4u;  // 0071D234 lea ecx, [eax+0x04]
        goto loc_0071D23B;  // 0071D237 jmp 0x0071D23B
    }
    c.ecx = 0u;  // 0071D239 xor ecx, ecx
loc_0071D23B:
    Push(c, 0x81C6E8u);  // 0071D23B push 0x81C6E8
    Push(c, c.ecx);  // 0071D240 push ecx
    c.ecx = R32(c.ecx);  // 0071D241 mov ecx, [ecx]
    c.eax = c.esp;  // 0071D243 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0071D245 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0071D249 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0071D250);  // 0071D24B call 0x0011E750
    c.edx = R32(c.esp + 0x1Cu);  // 0071D250 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0071D254 push edx
    CallAt(c, R32(0x922540u), 0x0071D25B);  // 0071D255 call [0x00922540]
    Push(c, c.edi);  // 0071D25B push edi
    CallAt(c, R32(0x922540u), 0x0071D262);  // 0071D25C call [0x00922540]
    Push(c, c.ebp);  // 0071D262 push ebp
    CallAt(c, R32(0x922540u), 0x0071D269);  // 0071D263 call [0x00922540]
    Push(c, c.ebx);  // 0071D269 push ebx
    CallAt(c, R32(0x922540u), 0x0071D270);  // 0071D26A call [0x00922540]
    c.ecx = R32(c.esp + 0x70u);  // 0071D270 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 0071D274 add esp, 0x18
    c.edi = Pop(c);  // 0071D277 pop edi
    c.esi = Pop(c);  // 0071D278 pop esi
    c.ebp = Pop(c);  // 0071D279 pop ebp
    W32(c.fs_base, c.ecx);  // 0071D27A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071D281 pop ebx
    c.esp = c.esp + 0x54u;  // 0071D282 add esp, 0x54
    return Ret(c);  // 0071D285 ret
}

// BroLvl_mons1_BombTruckStuka (0071F120): calls the script interface's GScr_GetEntArray ("mons1_dynamic1", "bomb_truck_trigger", "trigger"), ScrWait_NotifyName, Scr_HashName ("delete intro drones"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "truck_bomber"), the script interface's GScr_SpawnVehicle ("Stuka", "Stuka", "stuka"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetTargetname ("stuka1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetTargetname ("p47_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "truck_bomber_p47_2"), the script interface's GScr_SpawnVehicle ("p47", "p47", "v_p47"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetTargetname ("p47_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("truck1"), the script interface's GScr_GetEntArray ("truck_bomb2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrIface_Jump9E8 ("SQD_SMI_INA_02_Incoming"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, Scr_HashName ("bomb drop1"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("bomb drop3"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40C00000, 0x3FC00000, 0x3F800000, 0x40900000, 0x2D315AF3); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Event2Flybys_2, BroScr_PlaneSpawnWingTurrets_P47, BroLvl_mons1_StukaBombDrop3, BroLvl_mons1_StukaBombDrop; in an SEH frame, its script strings released
void BroLvl_mons1_BombTruckStuka(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071F120 push 0xFFFFFFFF
    Push(c, 0x363A6Du);  // 0071F122 push 0x363A6D
    c.eax = R32(c.fs_base);  // 0071F127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071F12D push eax
    W32(c.fs_base, c.esp);  // 0071F12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0071F135 sub esp, 0x2C
    c.ecx = R32(0x921FDCu);  // 0071F138 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0071F13E push ebx
    Push(c, c.ebp);  // 0071F13F push ebp
    Push(c, c.esi);  // 0071F140 push esi
    Push(c, c.edi);  // 0071F141 push edi
    Push(c, 0x81A1CCu);  // 0071F142 push 0x81A1CC
    c.ecx = c.ecx + 0x480u;  // 0071F147 add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x0071F152);  // 0071F14D call 0x0011DD20
    Push(c, 0x81C970u);  // 0071F152 push 0x81C970
    c.ecx = c.esp + 0x18u;  // 0071F157 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071F160);  // 0071F15B call 0x0011EB50
    Push(c, 0x83AA58u);  // 0071F160 push 0x83AA58
    Push(c, c.ecx);  // 0071F165 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0071F166 mov [esp+0x24], esp
    c.esi = c.esp;  // 0071F16A mov esi, esp
    Push(c, 0x0u);  // 0071F16C push 0x00
    Push(c, 0x0u);  // 0071F16E push 0x00
    Push(c, 0x0u);  // 0071F170 push 0x00
    c.eax = c.esp + 0x28u;  // 0071F172 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0071F176 push 0xD786B4C
    Push(c, c.eax);  // 0071F17B push eax
    W32(c.esp + 0x60u, 0x0u);  // 0071F17C mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x0071F18A);  // 0071F184 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071F18A add esp, 0x14
    W32(c.esi, c.eax);  // 0071F18D mov [esi], eax
    CallAt(c, 0x0011E750, 0x0071F194);  // 0071F18F call 0x0011E750
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0071F194 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0071F197 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071F19A lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0071F19E mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F1A7);  // 0071F1A2 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071F1A7 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071F1AE jz 0x0071F1B5
        c.esi = c.eax + 0x4u;  // 0071F1B0 lea esi, [eax+0x04]
        goto loc_0071F1B7;  // 0071F1B3 jmp 0x0071F1B7
    }
    c.esi = 0u;  // 0071F1B5 xor esi, esi
loc_0071F1B7:
    c.ecx = c.esp + 0x1Cu;  // 0071F1B7 lea ecx, [esp+0x1C]
    Push(c, 0x81C6E8u);  // 0071F1BB push 0x81C6E8
    Push(c, c.ecx);  // 0071F1C0 push ecx
    CallAt(c, 0x0011D890, 0x0071F1C6);  // 0071F1C1 call 0x0011D890
    c.eax = R32(c.eax);  // 0071F1C6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0071F1C8 mov ecx, [esi]
    Push(c, c.eax);  // 0071F1CA push eax
    Push(c, c.ecx);  // 0071F1CB push ecx
    CallAt(c, R32(0x9221A4u), 0x0071F1D2);  // 0071F1CC call [0x009221A4]
    Push(c, 0x40C00000u);  // 0071F1D2 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0071F1DC);  // 0071F1D7 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0071F1DC add esp, 0x14
    Push(c, 0x82DDA8u);  // 0071F1DF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0071F1E4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0071F1ED);  // 0071F1E8 call 0x0011EB50
    Push(c, 0x81C960u);  // 0071F1ED push 0x81C960
    c.ecx = c.esp + 0x18u;  // 0071F1F2 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x1u);  // 0071F1F6 mov dword ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x0071F203);  // 0071F1FE call 0x0011EB50
    Push(c, 0x0u);  // 0071F203 push 0x00
    Push(c, 0x0u);  // 0071F205 push 0x00
    c.edx = c.esp + 0x20u;  // 0071F207 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071F20B push edx
    c.eax = c.esp + 0x20u;  // 0071F20C lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071F210 push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0071F211 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221D0u), 0x0071F21C);  // 0071F216 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071F21C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0071F21F lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0071F223 mov [esp+0x10], eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0071F227 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x0071F231);  // 0071F22C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071F231 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 0071F235 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F23E);  // 0071F239 call 0x0011D640
    Push(c, 0x7F60D0u);  // 0071F23E push 0x7F60D0
    c.ecx = c.esp + 0x20u;  // 0071F243 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F24C);  // 0071F247 call 0x0011EB50
    c.ebx = 0x3u;  // 0071F24C mov ebx, 0x03
    Push(c, 0x7F60D0u);  // 0071F251 push 0x7F60D0
    c.ecx = c.esp + 0x18u;  // 0071F256 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.ebx);  // 0071F25A mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0071F263);  // 0071F25E call 0x0011EB50
    Push(c, 0x7F4970u);  // 0071F263 push 0x7F4970
    c.ecx = c.esp + 0x1Cu;  // 0071F268 lea ecx, [esp+0x1C]
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0071F26C mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x0071F276);  // 0071F271 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071F276 xorps xmm0, xmm0
    c.ecx = R32(0x921FDCu);  // 0071F279 mov ecx, [0x00921FDC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071F27F movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071F285 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071F28B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071F291 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071F297 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071F29D movss [esp+0x38], xmm0
    c.eax = R32(c.ecx + 0x998u);  // 0071F2A3 mov eax, [ecx+0x998]
    Push(c, c.eax);  // 0071F2A9 push eax
    c.edx = c.esp + 0x28u;  // 0071F2AA lea edx, [esp+0x28]
    Push(c, c.edx);  // 0071F2AE push edx
    c.eax = c.esp + 0x38u;  // 0071F2AF lea eax, [esp+0x38]
    Push(c, c.eax);  // 0071F2B3 push eax
    c.ecx = c.esp + 0x28u;  // 0071F2B4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071F2B8 push ecx
    c.edx = c.esp + 0x24u;  // 0071F2B9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0071F2BD push edx
    c.eax = c.esp + 0x2Cu;  // 0071F2BE lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0071F2C2 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 0071F2C3 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9222FCu), 0x0071F2CE);  // 0071F2C8 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0071F2CE add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0071F2D1 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0071F2D5 mov edi, eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0071F2D7 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0071F2E1);  // 0071F2DC call 0x0011D640
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071F2E1 mov byte ptr [esp+0x44], bl
    c.ecx = c.esp + 0x14u;  // 0071F2E5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0071F2EE);  // 0071F2E9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0071F2EE lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071F2F2 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F2FB);  // 0071F2F6 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0071F2FB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0071F2FF push ecx
    Push(c, c.edi);  // 0071F300 push edi
    CallAt(c, R32(0x92287Cu), 0x0071F307);  // 0071F301 call [0x0092287C]
    Push(c, c.edi);  // 0071F307 push edi
    CallAt(c, R32(0x922880u), 0x0071F30E);  // 0071F308 call [0x00922880]
    Push(c, 0xCu);  // 0071F30E push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F316);  // 0071F310 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0071F316 add esp, 0x10
    if (c.eax != 0) {  // 0071F31B jz 0x0071F32F
        W32(c.eax, 0x7F5BA0u);  // 0071F31D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DF850u);  // 0071F323 mov dword ptr [eax+0x04], 0x6DF850
        W32(c.eax + 0x8u, c.edi);  // 0071F32A mov [eax+0x08], edi
        goto loc_0071F331;  // 0071F32D jmp 0x0071F331
    }
    c.eax = 0u;  // 0071F32F xor eax, eax
loc_0071F331:
    Push(c, 0x0u);  // 0071F331 push 0x00
    Push(c, c.eax);  // 0071F333 push eax
    Push(c, c.edi);  // 0071F334 push edi
    Push(c, 0x0u);  // 0071F335 push 0x00
    Push(c, 0x0u);  // 0071F337 push 0x00
    Push(c, 0x0u);  // 0071F339 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F341);  // 0071F33B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071F341 add esp, 0x18
    Push(c, 0x819A90u);  // 0071F344 push 0x819A90
    c.ecx = c.esp + 0x20u;  // 0071F349 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F352);  // 0071F34D call 0x0011EB50
    Push(c, c.ecx);  // 0071F352 push ecx
    c.edx = c.esp + 0x20u;  // 0071F353 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0071F357 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071F359 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0071F35D push edx
    W32(c.esp + 0x4Cu, 0x6u);  // 0071F35E mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D5E0, 0x0071F36B);  // 0071F366 call 0x0011D5E0
    Push(c, c.edi);  // 0071F36B push edi
    CallAt(c, R32(0x922B54u), 0x0071F372);  // 0071F36C call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0071F372 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071F375 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071F379 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F382);  // 0071F37D call 0x0011D640
    Push(c, 0xCu);  // 0071F382 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F38A);  // 0071F384 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071F38A add esp, 0x04
    if (c.eax != 0) {  // 0071F38F jz 0x0071F3A3
        W32(c.eax, 0x7F5BA0u);  // 0071F391 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D32F0u);  // 0071F397 mov dword ptr [eax+0x04], 0x6D32F0
        W32(c.eax + 0x8u, c.edi);  // 0071F39E mov [eax+0x08], edi
        goto loc_0071F3A5;  // 0071F3A1 jmp 0x0071F3A5
    }
    c.eax = 0u;  // 0071F3A3 xor eax, eax
loc_0071F3A5:
    Push(c, 0x0u);  // 0071F3A5 push 0x00
    Push(c, c.eax);  // 0071F3A7 push eax
    Push(c, c.edi);  // 0071F3A8 push edi
    Push(c, 0x0u);  // 0071F3A9 push 0x00
    Push(c, 0x0u);  // 0071F3AB push 0x00
    Push(c, 0x0u);  // 0071F3AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F3B5);  // 0071F3AF call [0x0092216C]
    Push(c, 0x3FC00000u);  // 0071F3B5 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0071F3BF);  // 0071F3BA call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0071F3BF add esp, 0x1C
    Push(c, 0x7F82B4u);  // 0071F3C2 push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 0071F3C7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071F3D0);  // 0071F3CB call 0x0011EB50
    Push(c, 0x7F82B4u);  // 0071F3D0 push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 0071F3D5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0x7u);  // 0071F3D9 mov dword ptr [esp+0x48], 0x07
    CallAt(c, 0x0011EB50, 0x0071F3E6);  // 0071F3E1 call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 0071F3E6 mov bl, 0x08
    Push(c, 0x7F82ACu);  // 0071F3E8 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 0071F3ED lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0071F3F1 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0071F3FA);  // 0071F3F5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071F3FA xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 0071F3FD mov eax, [0x00921FDC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071F402 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071F408 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071F40E movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071F414 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071F41A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071F420 movss [esp+0x2C], xmm0
    c.eax = R32(c.eax + 0x9F0u);  // 0071F426 mov eax, [eax+0x9F0]
    Push(c, c.eax);  // 0071F42C push eax
    c.ecx = c.esp + 0x34u;  // 0071F42D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0071F431 push ecx
    c.edx = c.esp + 0x2Cu;  // 0071F432 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0071F436 push edx
    c.eax = c.esp + 0x20u;  // 0071F437 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071F43B push eax
    c.ecx = c.esp + 0x28u;  // 0071F43C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071F440 push ecx
    c.edx = c.esp + 0x30u;  // 0071F441 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0071F445 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 0071F446 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9222FCu), 0x0071F451);  // 0071F44B call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0071F451 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0071F454 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0071F458 mov esi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071F45A mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071F463);  // 0071F45E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071F463 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0071F467 mov byte ptr [esp+0x44], 0x07
    CallAt(c, 0x0011D640, 0x0071F471);  // 0071F46C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071F471 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0071F475 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F47E);  // 0071F479 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0071F47E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0071F482 push eax
    Push(c, c.esi);  // 0071F483 push esi
    CallAt(c, R32(0x92287Cu), 0x0071F48A);  // 0071F484 call [0x0092287C]
    Push(c, c.esi);  // 0071F48A push esi
    CallAt(c, R32(0x922880u), 0x0071F491);  // 0071F48B call [0x00922880]
    Push(c, 0xCu);  // 0071F491 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F499);  // 0071F493 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0071F499 add esp, 0x10
    if (c.eax != 0) {  // 0071F49E jz 0x0071F4B2
        W32(c.eax, 0x7F5BA0u);  // 0071F4A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DF850u);  // 0071F4A6 mov dword ptr [eax+0x04], 0x6DF850
        W32(c.eax + 0x8u, c.esi);  // 0071F4AD mov [eax+0x08], esi
        goto loc_0071F4B4;  // 0071F4B0 jmp 0x0071F4B4
    }
    c.eax = 0u;  // 0071F4B2 xor eax, eax
loc_0071F4B4:
    Push(c, 0x0u);  // 0071F4B4 push 0x00
    Push(c, c.eax);  // 0071F4B6 push eax
    Push(c, c.esi);  // 0071F4B7 push esi
    Push(c, 0x0u);  // 0071F4B8 push 0x00
    Push(c, 0x0u);  // 0071F4BA push 0x00
    Push(c, 0x0u);  // 0071F4BC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F4C4);  // 0071F4BE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071F4C4 add esp, 0x18
    Push(c, 0x819AC4u);  // 0071F4C7 push 0x819AC4
    c.ecx = c.esp + 0x20u;  // 0071F4CC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F4D5);  // 0071F4D0 call 0x0011EB50
    Push(c, c.ecx);  // 0071F4D5 push ecx
    c.edx = c.esp + 0x20u;  // 0071F4D6 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0071F4DA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071F4DC mov [esp+0x1C], esp
    Push(c, c.edx);  // 0071F4E0 push edx
    W32(c.esp + 0x4Cu, 0xAu);  // 0071F4E1 mov dword ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011D5E0, 0x0071F4EE);  // 0071F4E9 call 0x0011D5E0
    Push(c, c.esi);  // 0071F4EE push esi
    CallAt(c, R32(0x922B54u), 0x0071F4F5);  // 0071F4EF call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0071F4F5 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071F4F8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071F4FC mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F505);  // 0071F500 call 0x0011D640
    Push(c, 0x10u);  // 0071F505 push 0x10
    CallAt(c, R32(0x922928u), 0x0071F50D);  // 0071F507 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071F50D add esp, 0x04
    if (c.eax != 0) {  // 0071F512 jz 0x0071F52D
        W32(c.eax, 0x7F4A1Cu);  // 0071F514 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x155E50u);  // 0071F51A mov dword ptr [eax+0x04], 0x155E50
        W32(c.eax + 0x8u, c.esi);  // 0071F521 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 0071F524 mov dword ptr [eax+0x0C], 0x00
        goto loc_0071F52F;  // 0071F52B jmp 0x0071F52F
    }
    c.eax = 0u;  // 0071F52D xor eax, eax
loc_0071F52F:
    Push(c, 0x0u);  // 0071F52F push 0x00
    Push(c, c.eax);  // 0071F531 push eax
    Push(c, c.esi);  // 0071F532 push esi
    Push(c, 0x0u);  // 0071F533 push 0x00
    Push(c, 0x0u);  // 0071F535 push 0x00
    Push(c, 0x0u);  // 0071F537 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F53F);  // 0071F539 call [0x0092216C]
    Push(c, 0xCu);  // 0071F53F push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F547);  // 0071F541 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071F547 add esp, 0x1C
    if (c.eax != 0) {  // 0071F54C jz 0x0071F560
        W32(c.eax, 0x7F5BA0u);  // 0071F54E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3490u);  // 0071F554 mov dword ptr [eax+0x04], 0x6D3490
        W32(c.eax + 0x8u, c.esi);  // 0071F55B mov [eax+0x08], esi
        goto loc_0071F562;  // 0071F55E jmp 0x0071F562
    }
    c.eax = 0u;  // 0071F560 xor eax, eax
loc_0071F562:
    Push(c, 0x0u);  // 0071F562 push 0x00
    Push(c, c.eax);  // 0071F564 push eax
    Push(c, c.esi);  // 0071F565 push esi
    Push(c, 0x0u);  // 0071F566 push 0x00
    Push(c, 0x0u);  // 0071F568 push 0x00
    Push(c, 0x0u);  // 0071F56A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F572);  // 0071F56C call [0x0092216C]
    Push(c, 0xCu);  // 0071F572 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F57A);  // 0071F574 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071F57A add esp, 0x1C
    if (c.eax != 0) {  // 0071F57F jz 0x0071F593
        W32(c.eax, 0x7F5BA0u);  // 0071F581 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D32F0u);  // 0071F587 mov dword ptr [eax+0x04], 0x6D32F0
        W32(c.eax + 0x8u, c.esi);  // 0071F58E mov [eax+0x08], esi
        goto loc_0071F595;  // 0071F591 jmp 0x0071F595
    }
    c.eax = 0u;  // 0071F593 xor eax, eax
loc_0071F595:
    Push(c, 0x0u);  // 0071F595 push 0x00
    Push(c, c.eax);  // 0071F597 push eax
    Push(c, c.esi);  // 0071F598 push esi
    Push(c, 0x0u);  // 0071F599 push 0x00
    Push(c, 0x0u);  // 0071F59B push 0x00
    Push(c, 0x0u);  // 0071F59D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F5A5);  // 0071F59F call [0x0092216C]
    Push(c, 0x3F800000u);  // 0071F5A5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0071F5AF);  // 0071F5AA call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0071F5AF add esp, 0x1C
    Push(c, 0x82DDA8u);  // 0071F5B2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0071F5B7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0071F5C0);  // 0071F5BB call 0x0011EB50
    c.ebx = 0xBu;  // 0071F5C0 mov ebx, 0x0B
    Push(c, 0x81C94Cu);  // 0071F5C5 push 0x81C94C
    c.ecx = c.esp + 0x20u;  // 0071F5CA lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.ebx);  // 0071F5CE mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0071F5D7);  // 0071F5D2 call 0x0011EB50
    Push(c, 0x0u);  // 0071F5D7 push 0x00
    Push(c, 0x0u);  // 0071F5D9 push 0x00
    c.eax = c.esp + 0x20u;  // 0071F5DB lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071F5DF push eax
    c.ecx = c.esp + 0x28u;  // 0071F5E0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0071F5E4 push ecx
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 0071F5E5 mov byte ptr [esp+0x54], 0x0C
    CallAt(c, R32(0x9221D0u), 0x0071F5F0);  // 0071F5EA call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071F5F0 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071F5F3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0071F5F7 mov [esp+0x10], eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071F5FB mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071F604);  // 0071F5FF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071F604 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 0071F608 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F611);  // 0071F60C call 0x0011D640
    Push(c, 0x7F82B4u);  // 0071F611 push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 0071F616 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071F61F);  // 0071F61A call 0x0011EB50
    Push(c, 0x7F82B4u);  // 0071F61F push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 0071F624 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0xDu);  // 0071F628 mov dword ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011EB50, 0x0071F635);  // 0071F630 call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 0071F635 mov bl, 0x0E
    Push(c, 0x7F82ACu);  // 0071F637 push 0x7F82AC
    c.ecx = c.esp + 0x20u;  // 0071F63C lea ecx, [esp+0x20]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0071F640 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EB50, 0x0071F649);  // 0071F644 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071F649 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 0071F64C mov edx, [0x00921FDC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071F652 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071F658 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071F65E movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071F664 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071F66A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071F670 movss [esp+0x2C], xmm0
    c.eax = R32(c.edx + 0x9F0u);  // 0071F676 mov eax, [edx+0x9F0]
    Push(c, c.eax);  // 0071F67C push eax
    c.eax = c.esp + 0x34u;  // 0071F67D lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071F681 push eax
    c.ecx = c.esp + 0x2Cu;  // 0071F682 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071F686 push ecx
    c.edx = c.esp + 0x20u;  // 0071F687 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071F68B push edx
    c.eax = c.esp + 0x28u;  // 0071F68C lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071F690 push eax
    c.ecx = c.esp + 0x30u;  // 0071F691 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0071F695 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0xFu));  // 0071F696 mov byte ptr [esp+0x5C], 0x0F
    CallAt(c, R32(0x9222FCu), 0x0071F6A1);  // 0071F69B call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0071F6A1 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0071F6A4 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0071F6A8 mov esi, eax
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0071F6AA mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0071F6B3);  // 0071F6AE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071F6B3 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 0071F6B7 mov byte ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011D640, 0x0071F6C1);  // 0071F6BC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071F6C1 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0071F6C5 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F6CE);  // 0071F6C9 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0071F6CE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0071F6D2 push edx
    Push(c, c.esi);  // 0071F6D3 push esi
    CallAt(c, R32(0x92287Cu), 0x0071F6DA);  // 0071F6D4 call [0x0092287C]
    Push(c, c.esi);  // 0071F6DA push esi
    CallAt(c, R32(0x922880u), 0x0071F6E1);  // 0071F6DB call [0x00922880]
    Push(c, 0xCu);  // 0071F6E1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F6E9);  // 0071F6E3 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0071F6E9 add esp, 0x10
    if (c.eax != 0) {  // 0071F6EE jz 0x0071F702
        W32(c.eax, 0x7F5BA0u);  // 0071F6F0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DF850u);  // 0071F6F6 mov dword ptr [eax+0x04], 0x6DF850
        W32(c.eax + 0x8u, c.esi);  // 0071F6FD mov [eax+0x08], esi
        goto loc_0071F704;  // 0071F700 jmp 0x0071F704
    }
    c.eax = 0u;  // 0071F702 xor eax, eax
loc_0071F704:
    Push(c, 0x0u);  // 0071F704 push 0x00
    Push(c, c.eax);  // 0071F706 push eax
    Push(c, c.esi);  // 0071F707 push esi
    Push(c, 0x0u);  // 0071F708 push 0x00
    Push(c, 0x0u);  // 0071F70A push 0x00
    Push(c, 0x0u);  // 0071F70C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F714);  // 0071F70E call [0x0092216C]
    Push(c, 0x10u);  // 0071F714 push 0x10
    CallAt(c, R32(0x922928u), 0x0071F71C);  // 0071F716 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071F71C add esp, 0x1C
    if (c.eax != 0) {  // 0071F721 jz 0x0071F73C
        W32(c.eax, 0x7F4A1Cu);  // 0071F723 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x155E50u);  // 0071F729 mov dword ptr [eax+0x04], 0x155E50
        W32(c.eax + 0x8u, c.esi);  // 0071F730 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 0071F733 mov dword ptr [eax+0x0C], 0x00
        goto loc_0071F73E;  // 0071F73A jmp 0x0071F73E
    }
    c.eax = 0u;  // 0071F73C xor eax, eax
loc_0071F73E:
    Push(c, 0x0u);  // 0071F73E push 0x00
    Push(c, c.eax);  // 0071F740 push eax
    Push(c, c.esi);  // 0071F741 push esi
    Push(c, 0x0u);  // 0071F742 push 0x00
    Push(c, 0x0u);  // 0071F744 push 0x00
    Push(c, 0x0u);  // 0071F746 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F74E);  // 0071F748 call [0x0092216C]
    Push(c, 0xCu);  // 0071F74E push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F756);  // 0071F750 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071F756 add esp, 0x1C
    if (c.eax != 0) {  // 0071F75B jz 0x0071F76F
        W32(c.eax, 0x7F5BA0u);  // 0071F75D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3490u);  // 0071F763 mov dword ptr [eax+0x04], 0x6D3490
        W32(c.eax + 0x8u, c.esi);  // 0071F76A mov [eax+0x08], esi
        goto loc_0071F771;  // 0071F76D jmp 0x0071F771
    }
    c.eax = 0u;  // 0071F76F xor eax, eax
loc_0071F771:
    Push(c, 0x0u);  // 0071F771 push 0x00
    Push(c, c.eax);  // 0071F773 push eax
    Push(c, c.esi);  // 0071F774 push esi
    Push(c, 0x0u);  // 0071F775 push 0x00
    Push(c, 0x0u);  // 0071F777 push 0x00
    Push(c, 0x0u);  // 0071F779 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F781);  // 0071F77B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071F781 add esp, 0x18
    Push(c, 0x819AA4u);  // 0071F784 push 0x819AA4
    c.ecx = c.esp + 0x20u;  // 0071F789 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F792);  // 0071F78D call 0x0011EB50
    Push(c, c.ecx);  // 0071F792 push ecx
    c.eax = c.esp + 0x20u;  // 0071F793 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0071F797 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071F799 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0071F79D push eax
    W32(c.esp + 0x4Cu, 0x10u);  // 0071F79E mov dword ptr [esp+0x4C], 0x10
    CallAt(c, 0x0011D5E0, 0x0071F7AB);  // 0071F7A6 call 0x0011D5E0
    Push(c, c.esi);  // 0071F7AB push esi
    CallAt(c, R32(0x922B54u), 0x0071F7B2);  // 0071F7AC call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0071F7B2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0071F7B5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071F7B9 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F7C2);  // 0071F7BD call 0x0011D640
    Push(c, 0xCu);  // 0071F7C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071F7CA);  // 0071F7C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071F7CA add esp, 0x04
    if (c.eax != 0) {  // 0071F7CF jz 0x0071F7E3
        W32(c.eax, 0x7F5BA0u);  // 0071F7D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D32F0u);  // 0071F7D7 mov dword ptr [eax+0x04], 0x6D32F0
        W32(c.eax + 0x8u, c.esi);  // 0071F7DE mov [eax+0x08], esi
        goto loc_0071F7E5;  // 0071F7E1 jmp 0x0071F7E5
    }
    c.eax = 0u;  // 0071F7E3 xor eax, eax
loc_0071F7E5:
    Push(c, 0x0u);  // 0071F7E5 push 0x00
    Push(c, c.eax);  // 0071F7E7 push eax
    Push(c, c.esi);  // 0071F7E8 push esi
    Push(c, 0x0u);  // 0071F7E9 push 0x00
    Push(c, 0x0u);  // 0071F7EB push 0x00
    Push(c, 0x0u);  // 0071F7ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F7F5);  // 0071F7EF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071F7F5 add esp, 0x18
    Push(c, 0x81C73Cu);  // 0071F7F8 push 0x81C73C
    c.ecx = c.esp + 0x20u;  // 0071F7FD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F806);  // 0071F801 call 0x0011EB50
    Push(c, 0x0u);  // 0071F806 push 0x00
    Push(c, 0x0u);  // 0071F808 push 0x00
    Push(c, 0x0u);  // 0071F80A push 0x00
    c.ecx = c.esp + 0x28u;  // 0071F80C lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0071F810 push 0xD786B4C
    Push(c, c.ecx);  // 0071F815 push ecx
    W32(c.esp + 0x58u, 0x11u);  // 0071F816 mov dword ptr [esp+0x58], 0x11
    CallAt(c, R32(0x9221C4u), 0x0071F824);  // 0071F81E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071F824 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0071F827 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 0071F82B mov ebx, eax
    W32(c.esp + 0x44u, c.ebp);  // 0071F82D mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F836);  // 0071F831 call 0x0011D640
    Push(c, 0x81C940u);  // 0071F836 push 0x81C940
    c.ecx = c.esp + 0x20u;  // 0071F83B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F844);  // 0071F83F call 0x0011EB50
    Push(c, 0x0u);  // 0071F844 push 0x00
    Push(c, 0x0u);  // 0071F846 push 0x00
    Push(c, 0x0u);  // 0071F848 push 0x00
    c.edx = c.esp + 0x28u;  // 0071F84A lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0071F84E push 0xD786B4C
    Push(c, c.edx);  // 0071F853 push edx
    W32(c.esp + 0x58u, 0x12u);  // 0071F854 mov dword ptr [esp+0x58], 0x12
    CallAt(c, R32(0x9221C4u), 0x0071F862);  // 0071F85C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0071F862 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0071F865 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0071F869 mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0071F86B mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F874);  // 0071F86F call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 0071F874 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x14u);  // 0071F87C push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0071F87E movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x0071F88A);  // 0071F884 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071F88A add esp, 0x04
    if (c.eax != 0) {  // 0071F88F jz 0x0071F8AD
        c.ecx = R32(c.esp + 0x1Cu);  // 0071F891 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BCCu);  // 0071F895 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x71EEA0u);  // 0071F89B mov dword ptr [eax+0x04], 0x71EEA0
        W32(c.eax + 0x8u, c.edi);  // 0071F8A2 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0071F8A5 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 0071F8A8 mov [eax+0x10], ecx
        goto loc_0071F8AF;  // 0071F8AB jmp 0x0071F8AF
    }
    c.eax = 0u;  // 0071F8AD xor eax, eax
loc_0071F8AF:
    Push(c, 0x0u);  // 0071F8AF push 0x00
    Push(c, c.eax);  // 0071F8B1 push eax
    Push(c, c.edi);  // 0071F8B2 push edi
    Push(c, 0x0u);  // 0071F8B3 push 0x00
    Push(c, 0x0u);  // 0071F8B5 push 0x00
    Push(c, 0x0u);  // 0071F8B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F8BF);  // 0071F8B9 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB20u));  // 0071F8BF movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x14u);  // 0071F8C7 push 0x14
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071F8C9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x0071F8D5);  // 0071F8CF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0071F8D5 add esp, 0x1C
    if (c.eax != 0) {  // 0071F8DA jz 0x0071F8F8
        c.edx = R32(c.esp + 0x1Cu);  // 0071F8DC mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BCCu);  // 0071F8E0 mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x4u, 0x6D3100u);  // 0071F8E6 mov dword ptr [eax+0x04], 0x6D3100
        W32(c.eax + 0x8u, c.edi);  // 0071F8ED mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0071F8F0 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0071F8F3 mov [eax+0x10], edx
        goto loc_0071F8FA;  // 0071F8F6 jmp 0x0071F8FA
    }
    c.eax = 0u;  // 0071F8F8 xor eax, eax
loc_0071F8FA:
    Push(c, 0x0u);  // 0071F8FA push 0x00
    Push(c, c.eax);  // 0071F8FC push eax
    Push(c, c.edi);  // 0071F8FD push edi
    Push(c, 0x0u);  // 0071F8FE push 0x00
    Push(c, 0x0u);  // 0071F900 push 0x00
    Push(c, 0x0u);  // 0071F902 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071F90A);  // 0071F904 call [0x0092216C]
    Push(c, 0x40900000u);  // 0071F90A push 0x40900000
    CallAt(c, 0x0011E4F0, 0x0071F914);  // 0071F90F call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0071F914 add esp, 0x1C
    Push(c, 0x81C928u);  // 0071F917 push 0x81C928
    c.ecx = c.esp + 0x20u;  // 0071F91C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0071F925);  // 0071F920 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071F925 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 0071F92A mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 0071F930 push eax
    W32(c.esp + 0x48u, 0x13u);  // 0071F931 mov dword ptr [esp+0x48], 0x13
    CallAt(c, 0x0011DB20, 0x0071F93E);  // 0071F939 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0071F93E add esp, 0x04
    if (c.eax == 0) {  // 0071F943 jnz 0x0071F94A
        c.eax = 0x922E94u;  // 0071F945 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0071F94A push 0x2D315AF3
    c.ecx = c.eax;  // 0071F94F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0071F956);  // 0071F951 call 0x0045CD50
    c.esi = c.eax;  // 0071F956 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0071F958 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0071F95D jnbe 0x0071F96A
        Push(c, 0x4u);  // 0071F95F push 0x04
        Push(c, 0x1u);  // 0071F961 push 0x01
        c.ecx = c.esi;  // 0071F963 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0071F96A);  // 0071F965 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0071F96A mov esi, [esi]
    c.esi = R32(c.esi);  // 0071F96C mov esi, [esi]
    Push(c, 0x0u);  // 0071F96E push 0x00
    Push(c, 0x0u);  // 0071F970 push 0x00
    c.ecx = c.esp + 0x24u;  // 0071F972 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0071F976 push ecx
    Push(c, c.esi);  // 0071F977 push esi
    CallAt(c, R32(0x92220Cu), 0x0071F97E);  // 0071F978 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071F97E add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0071F981 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0071F985 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0071F98E);  // 0071F989 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071F98E mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0071F995 jz 0x0071F99C
        c.esi = c.eax + 0x4u;  // 0071F997 lea esi, [eax+0x04]
        goto loc_0071F99E;  // 0071F99A jmp 0x0071F99E
    }
    c.esi = 0u;  // 0071F99C xor esi, esi
loc_0071F99E:
    c.edx = c.esp + 0x1Cu;  // 0071F99E lea edx, [esp+0x1C]
    Push(c, 0x819A98u);  // 0071F9A2 push 0x819A98
    Push(c, c.edx);  // 0071F9A7 push edx
    CallAt(c, 0x0011D890, 0x0071F9AD);  // 0071F9A8 call 0x0011D890
    c.eax = R32(c.eax);  // 0071F9AD mov eax, [eax]
    c.ecx = R32(c.esi);  // 0071F9AF mov ecx, [esi]
    Push(c, c.eax);  // 0071F9B1 push eax
    Push(c, c.ecx);  // 0071F9B2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0071F9B9);  // 0071F9B3 call [0x009221A4]
    Push(c, 0x3F800000u);  // 0071F9B9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0071F9C3);  // 0071F9BE call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0071F9C3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0071F9C8 add esp, 0x14
    if (c.eax != 0) {  // 0071F9CD jz 0x0071F9D4
        c.esi = c.eax + 0x4u;  // 0071F9CF lea esi, [eax+0x04]
        goto loc_0071F9D6;  // 0071F9D2 jmp 0x0071F9D6
    }
    c.esi = 0u;  // 0071F9D4 xor esi, esi
loc_0071F9D6:
    c.edx = c.esp + 0x20u;  // 0071F9D6 lea edx, [esp+0x20]
    Push(c, 0x81C91Cu);  // 0071F9DA push 0x81C91C
    Push(c, c.edx);  // 0071F9DF push edx
    CallAt(c, 0x0011D890, 0x0071F9E5);  // 0071F9E0 call 0x0011D890
    c.eax = R32(c.eax);  // 0071F9E5 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0071F9E7 mov ecx, [esi]
    Push(c, c.eax);  // 0071F9E9 push eax
    Push(c, c.ecx);  // 0071F9EA push ecx
    CallAt(c, R32(0x9221A4u), 0x0071F9F1);  // 0071F9EB call [0x009221A4]
    c.ecx = R32(c.esp + 0x4Cu);  // 0071F9F1 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 0071F9F5 add esp, 0x10
    c.edi = Pop(c);  // 0071F9F8 pop edi
    c.esi = Pop(c);  // 0071F9F9 pop esi
    c.ebp = Pop(c);  // 0071F9FA pop ebp
    W32(c.fs_base, c.ecx);  // 0071F9FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071FA02 pop ebx
    c.esp = c.esp + 0x38u;  // 0071FA03 add esp, 0x38
    return Ret(c);  // 0071FA06 ret
}

// BroLvl_mons1_Event11_88Controller (007213A0): calls the script interface's Scr_QueueNotify ("event11_flak88_", "event11_88explode", "_fxspot", "_bombModel" ...), the script interface's GScr_GetCvarInt ("g_player_maxhealth"), ScrString_CopyAppendInt (3 times), the script interface's GScr_GetEntArray (3 times), the script interface's ScrIface_Alloc ("Event11_88Controller(): couldn't find the88 with targetname ", ".  This is a big problem and will stop progression."), the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, Scr_WaitTill, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("plant_bomb"), the script interface's Ent_SetRefFlagEF, BroLvl_mons1_Wait_6D6A70, the script interface's GScr_GetEntArray, the script interface's GScr_PlaySound ("flak88_exp"), the script interface's GScr_PlaySound ("exp_dirt"), the script interface's ScrEnt_GetOrigin ("axis"), Scr_StartThread_ent_vec_f_str_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS, Scr_Wait, the script interface's GScr_SetModel ("flak88_d1"), the script interface's GScr_Delete, Scr_HashScriptString ("objective 11_", " complete"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x37D92A91, 0x67727567, 0x438B0000, 0x3E4CCCCD); sets to 1 the bytes +0x110, +0x18, +0x10C of an object it holds (the level object for a notify); threads of BroLvl_mons1_ThrowAIs_FromSpot, BroScr_RocketExplosionThread; in an SEH frame, its script strings released
void BroLvl_mons1_Event11_88Controller(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 007213A0 push 0xFFFFFFFF
    Push(c, 0x363CCFu);  // 007213A2 push 0x363CCF
    c.eax = R32(c.fs_base);  // 007213A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007213AD push eax
    W32(c.fs_base, c.esp);  // 007213AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF4u;  // 007213B5 sub esp, 0xF4
    LoadSS(c, 0, R32(0x81CB34u));  // 007213BB movss xmm0, dword ptr [0x0081CB34]
    Push(c, c.ebx);  // 007213C3 push ebx
    Push(c, c.ebp);  // 007213C4 push ebp
    Push(c, c.esi);  // 007213C5 push esi
    Push(c, c.edi);  // 007213C6 push edi
    Push(c, 0x81CB24u);  // 007213C7 push 0x81CB24
    c.ecx = c.esp + 0x30u;  // 007213CC lea ecx, [esp+0x30]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 007213D0 movss [esp+0x6C], xmm0
    CallAt(c, 0x0011EB50, 0x007213DB);  // 007213D6 call 0x0011EB50
    Push(c, 0x81CB10u);  // 007213DB push 0x81CB10
    c.ecx = c.esp + 0x5Cu;  // 007213E0 lea ecx, [esp+0x5C]
    W32(c.esp + 0x110u, 0x0u);  // 007213E4 mov dword ptr [esp+0x110], 0x00
    CallAt(c, 0x0011EB50, 0x007213F4);  // 007213EF call 0x0011EB50
    Push(c, 0x81CB08u);  // 007213F4 push 0x81CB08
    c.ecx = c.esp + 0x54u;  // 007213F9 lea ecx, [esp+0x54]
    W8(c.esp + 0x110u, uint8_t(0x1u));  // 007213FD mov byte ptr [esp+0x110], 0x01
    CallAt(c, 0x0011EB50, 0x0072140A);  // 00721405 call 0x0011EB50
    Push(c, 0x81CAFCu);  // 0072140A push 0x81CAFC
    c.ecx = c.esp + 0x4Cu;  // 0072140F lea ecx, [esp+0x4C]
    W8(c.esp + 0x110u, uint8_t(0x2u));  // 00721413 mov byte ptr [esp+0x110], 0x02
    CallAt(c, 0x0011EB50, 0x00721420);  // 0072141B call 0x0011EB50
    Push(c, 0x81CAF0u);  // 00721420 push 0x81CAF0
    c.ecx = c.esp + 0x44u;  // 00721425 lea ecx, [esp+0x44]
    W8(c.esp + 0x110u, uint8_t(0x3u));  // 00721429 mov byte ptr [esp+0x110], 0x03
    CallAt(c, 0x0011EB50, 0x00721436);  // 00721431 call 0x0011EB50
    Push(c, 0x0u);  // 00721436 push 0x00
    c.ecx = c.esp + 0x24u;  // 00721438 lea ecx, [esp+0x24]
    W8(c.esp + 0x110u, uint8_t(0x4u));  // 0072143C mov byte ptr [esp+0x110], 0x04
    CallAt(c, 0x0011D5D0, 0x00721449);  // 00721444 call 0x0011D5D0
    Push(c, 0x0u);  // 00721449 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0072144B lea ecx, [esp+0x3C]
    W8(c.esp + 0x110u, uint8_t(0x5u));  // 0072144F mov byte ptr [esp+0x110], 0x05
    CallAt(c, 0x0011D5D0, 0x0072145C);  // 00721457 call 0x0011D5D0
    c.eax = R32(0x921FDCu);  // 0072145C mov eax, [0x00921FDC]
    ua = c.eax;
    W8(c.esp + 0x10Cu, uint8_t(0x6u));  // 00721463 mov byte ptr [esp+0x10C], 0x06
    if (ua != 0) {  // 0072146B jz 0x00721472
        c.eax = c.eax + 0x4u;  // 0072146D add eax, 0x04
        goto loc_00721474;  // 00721470 jmp 0x00721474
    }
    c.eax = 0u;  // 00721472 xor eax, eax
loc_00721474:
    c.eax = R32(c.eax);  // 00721474 mov eax, [eax]
    Push(c, 0x37D92A91u);  // 00721476 push 0x37D92A91
    Push(c, c.eax);  // 0072147B push eax
    CallAt(c, R32(0x9221A4u), 0x00721482);  // 0072147C call [0x009221A4]
    Push(c, 0x832FF8u);  // 00721482 push 0x832FF8
    CallAt(c, R32(0x9222DCu), 0x0072148D);  // 00721487 call [0x009222DC]
    c.ecx = R32(0x922EC0u);  // 0072148D mov ecx, [0x00922EC0]
    c.esp = c.esp + 0xCu;  // 00721493 add esp, 0x0C
    if (c.eax != c.ecx) {  // 00721498 jz 0x0072149E
        if (int32_t(c.eax) > 0) goto loc_007214A3;  // 0072149C jnle 0x007214A3
    }
    c.eax = 0x258u;  // 0072149E mov eax, 0x258
loc_007214A3:
    c.ebp = R32(c.esp + 0x118u);  // 007214A3 mov ebp, [esp+0x118]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007214AA cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 007214AE mulss xmm0, [0x0083EB24]
    c.eax = 0u;  // 007214B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x4u)) ? 1u : 0u);  // 007214BB setl al
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 007214BE movss [esp+0x94], xmm0
    if (c.eax == 0) goto loc_00721C14;  // 007214C9 jz 0x00721C14
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC68u));  // 007214CF mulss xmm0, [0x0083EC68]
    c.eax = R32(c.esp + 0x68u);  // 007214D7 mov eax, [esp+0x68]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 007214DB movss xmm1, dword ptr [0x0083EC9C]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 007214E3 movss [esp+0x84], xmm0
    W32(c.esp + 0x24u, c.eax);  // 007214EC mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 007214F0 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 007214F6 movss [esp+0x98], xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 007214FF movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.eax);  // 00721507 mov [esp+0x1C], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0072150B mulss xmm0, [esp+0x1C]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00721511 movss [esp+0x74], xmm1
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00721517 movss [esp+0x7C], xmm0
    c.ebp = c.ebp + 1u;  // 0072151D inc ebp
    SetLow8(c.ebx, 0xDu);  // 0072151E mov bl, 0x0D
loc_00721520:
    Push(c, c.ebp);  // 00721520 push ebp
    c.eax = c.esp + 0x5Cu;  // 00721521 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00721525 push eax
    c.ecx = c.esp + 0x20u;  // 00721526 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0072152A push ecx
    CallAt(c, 0x0011B1C0, 0x00721530);  // 0072152B call 0x0011B1C0
    c.edx = c.esp + 0x5Cu;  // 00721530 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00721534 push edx
    c.eax = c.esp + 0x28u;  // 00721535 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00721539 push eax
    c.ecx = c.esp + 0x38u;  // 0072153A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0072153E push ecx
    W8(c.esp + 0x124u, uint8_t(0x7u));  // 0072153F mov byte ptr [esp+0x124], 0x07
    CallAt(c, 0x0011E340, 0x0072154C);  // 00721547 call 0x0011E340
    c.edx = c.esp + 0x60u;  // 0072154C lea edx, [esp+0x60]
    Push(c, c.edx);  // 00721550 push edx
    c.eax = c.esp + 0x34u;  // 00721551 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00721555 push eax
    c.ecx = c.esp + 0x3Cu;  // 00721556 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0072155A push ecx
    W8(c.esp + 0x130u, uint8_t(0x8u));  // 0072155B mov byte ptr [esp+0x130], 0x08
    CallAt(c, 0x0011E340, 0x00721568);  // 00721563 call 0x0011E340
    Push(c, c.ebp);  // 00721568 push ebp
    c.edx = c.esp + 0x54u;  // 00721569 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0072156D push edx
    c.eax = c.esp + 0x5Cu;  // 0072156E lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00721572 push eax
    W8(c.esp + 0x13Cu, uint8_t(0x9u));  // 00721573 mov byte ptr [esp+0x13C], 0x09
    CallAt(c, 0x0011B1C0, 0x00721580);  // 0072157B call 0x0011B1C0
    c.ecx = c.esp + 0x70u;  // 00721580 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00721584 push ecx
    c.edx = c.esp + 0x60u;  // 00721585 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00721589 push edx
    c.eax = c.esp + 0xC4u;  // 0072158A lea eax, [esp+0xC4]
    Push(c, c.eax);  // 00721591 push eax
    W8(c.esp + 0x148u, uint8_t(0xAu));  // 00721592 mov byte ptr [esp+0x148], 0x0A
    CallAt(c, 0x0011E340, 0x0072159F);  // 0072159A call 0x0011E340
    Push(c, c.ebp);  // 0072159F push ebp
    Push(c, c.eax);  // 007215A0 push eax
    c.ecx = c.esp + 0xA8u;  // 007215A1 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 007215A8 push ecx
    W8(c.esp + 0x154u, uint8_t(0xBu));  // 007215A9 mov byte ptr [esp+0x154], 0x0B
    CallAt(c, 0x0011B1C0, 0x007215B6);  // 007215B1 call 0x0011B1C0
    c.esp = c.esp + 0x48u;  // 007215B6 add esp, 0x48
    c.ecx = c.esp + 0x8Cu;  // 007215B9 lea ecx, [esp+0x8C]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 007215C0 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x007215CC);  // 007215C7 call 0x0011D640
    Push(c, 0x0u);  // 007215CC push 0x00
    Push(c, 0x0u);  // 007215CE push 0x00
    Push(c, 0x0u);  // 007215D0 push 0x00
    c.edx = c.esp + 0x28u;  // 007215D2 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 007215D6 push 0xD786B4C
    Push(c, c.edx);  // 007215DB push edx
    CallAt(c, R32(0x9221C4u), 0x007215E2);  // 007215DC call [0x009221C4]
    Push(c, 0x0u);  // 007215E2 push 0x00
    Push(c, 0x0u);  // 007215E4 push 0x00
    Push(c, 0x0u);  // 007215E6 push 0x00
    W32(c.esp + 0x64u, c.eax);  // 007215E8 mov [esp+0x64], eax
    c.eax = c.esp + 0x50u;  // 007215EC lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 007215F0 push 0xD786B4C
    Push(c, c.eax);  // 007215F5 push eax
    CallAt(c, R32(0x9221C4u), 0x007215FC);  // 007215F6 call [0x009221C4]
    Push(c, 0x0u);  // 007215FC push 0x00
    Push(c, 0x0u);  // 007215FE push 0x00
    Push(c, 0x0u);  // 00721600 push 0x00
    c.ecx = c.esp + 0x98u;  // 00721602 lea ecx, [esp+0x98]
    Push(c, 0xD786B4Cu);  // 00721609 push 0xD786B4C
    Push(c, c.ecx);  // 0072160E push ecx
    c.edi = c.eax;  // 0072160F mov edi, eax
    CallAt(c, R32(0x9221C4u), 0x00721617);  // 00721611 call [0x009221C4]
    c.esp = c.esp + 0x3Cu;  // 00721617 add esp, 0x3C
    c.esi = c.eax;  // 0072161A mov esi, eax
    Push(c, 0x81CAB0u);  // 0072161C push 0x81CAB0
    c.ecx = c.esp + 0x40u;  // 00721621 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0072162A);  // 00721625 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 0072162A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0072162E push edx
    c.eax = c.esp + 0x40u;  // 0072162F lea eax, [esp+0x40]
    Push(c, c.eax);  // 00721633 push eax
    c.ecx = c.esp + 0x98u;  // 00721634 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0072163B push ecx
    W8(c.esp + 0x118u, uint8_t(0xEu));  // 0072163C mov byte ptr [esp+0x118], 0x0E
    CallAt(c, 0x0011E340, 0x00721649);  // 00721644 call 0x0011E340
    Push(c, 0x81CA7Cu);  // 00721649 push 0x81CA7C
    Push(c, c.eax);  // 0072164E push eax
    c.edx = c.esp + 0x80u;  // 0072164F lea edx, [esp+0x80]
    Push(c, c.edx);  // 00721656 push edx
    W8(c.esp + 0x124u, uint8_t(0xFu));  // 00721657 mov byte ptr [esp+0x124], 0x0F
    CallAt(c, 0x0011EEC0, 0x00721664);  // 0072165F call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00721664 add esp, 0x18
    Push(c, c.eax);  // 00721667 push eax
    c.ecx = c.esp + 0x3Cu;  // 00721668 lea ecx, [esp+0x3C]
    W8(c.esp + 0x110u, uint8_t(0x10u));  // 0072166C mov byte ptr [esp+0x110], 0x10
    CallAt(c, 0x0011D600, 0x00721679);  // 00721674 call 0x0011D600
    c.ecx = c.esp + 0x6Cu;  // 00721679 lea ecx, [esp+0x6C]
    W8(c.esp + 0x10Cu, uint8_t(0xFu));  // 0072167D mov byte ptr [esp+0x10C], 0x0F
    CallAt(c, 0x0011D640, 0x0072168A);  // 00721685 call 0x0011D640
    c.ecx = c.esp + 0x90u;  // 0072168A lea ecx, [esp+0x90]
    W8(c.esp + 0x10Cu, uint8_t(0xEu));  // 00721691 mov byte ptr [esp+0x10C], 0x0E
    CallAt(c, 0x0011D640, 0x0072169E);  // 00721699 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 0072169E lea ecx, [esp+0x3C]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 007216A2 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x007216AE);  // 007216A9 call 0x0011D640
    Push(c, 0x10u);  // 007216AE push 0x10
    CallAt(c, R32(0x922928u), 0x007216B6);  // 007216B0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007216B6 add esp, 0x04
    if (c.eax != 0) {  // 007216BB jz 0x007216D8
        W32(c.eax, 0x7F4B00u);  // 007216BD mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x706100u);  // 007216C3 mov dword ptr [eax+0x04], 0x706100
        W32(c.eax + 0x8u, c.edi);  // 007216CA mov [eax+0x08], edi
        c.ecx = R32(0x922E88u);  // 007216CD mov ecx, [0x00922E88]
        W32(c.eax + 0xCu, c.ecx);  // 007216D3 mov [eax+0x0C], ecx
        goto loc_007216DA;  // 007216D6 jmp 0x007216DA
    }
    c.eax = 0u;  // 007216D8 xor eax, eax
loc_007216DA:
    Push(c, 0x0u);  // 007216DA push 0x00
    Push(c, c.eax);  // 007216DC push eax
    Push(c, c.edi);  // 007216DD push edi
    Push(c, 0x0u);  // 007216DE push 0x00
    Push(c, 0x0u);  // 007216E0 push 0x00
    Push(c, 0x0u);  // 007216E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007216EA);  // 007216E4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007216EA add esp, 0x18
    c.eax = 0xEECCCF88u;  // 007216ED mov eax, 0xEECCCF88
    Push(c, c.eax);  // 007216F2 push eax
    Push(c, c.ecx);  // 007216F3 push ecx
    c.eax = c.esp;  // 007216F4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007216F6 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 007216FA mov [eax], edi
    CallAt(c, 0x0011E570, 0x00721701);  // 007216FC call 0x0011E570
    Push(c, 0x1Cu);  // 00721701 push 0x1C
    CallAt(c, R32(0x922928u), 0x00721709);  // 00721703 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00721709 add esp, 0x0C
    if (c.eax != 0) {  // 0072170E jz 0x0072173A
        c.edx = R32(c.esp + 0x74u);  // 00721710 mov edx, [esp+0x74]
        c.ecx = R32(c.esp + 0x98u);  // 00721714 mov ecx, [esp+0x98]
        W32(c.eax, 0x81A420u);  // 0072171B mov dword ptr [eax], 0x81A420
        W32(c.eax + 0x4u, 0x71DAB0u);  // 00721721 mov dword ptr [eax+0x04], 0x71DAB0
        W32(c.eax + 0x8u, c.edi);  // 00721728 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0072172B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edx);  // 0072172E mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00721731 mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t(0x1u));  // 00721734 mov byte ptr [eax+0x18], 0x01
        goto loc_0072173C;  // 00721738 jmp 0x0072173C
    }
    c.eax = 0u;  // 0072173A xor eax, eax
loc_0072173C:
    Push(c, 0x0u);  // 0072173C push 0x00
    Push(c, c.eax);  // 0072173E push eax
    Push(c, c.edi);  // 0072173F push edi
    Push(c, 0x0u);  // 00721740 push 0x00
    Push(c, 0x0u);  // 00721742 push 0x00
    Push(c, 0x0u);  // 00721744 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072174C);  // 00721746 call [0x0092216C]
    Push(c, 0x0u);  // 0072174C push 0x00
    Push(c, 0x0u);  // 0072174E push 0x00
    Push(c, 0x0u);  // 00721750 push 0x00
    c.edx = c.esp + 0x3Cu;  // 00721752 lea edx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 00721756 push 0xD786B4C
    Push(c, c.edx);  // 0072175B push edx
    CallAt(c, R32(0x9221C4u), 0x00721762);  // 0072175C call [0x009221C4]
    c.esp = c.esp + 0x2Cu;  // 00721762 add esp, 0x2C
    Push(c, 0x83B124u);  // 00721765 push 0x83B124
    c.ecx = c.esp + 0x58u;  // 0072176A lea ecx, [esp+0x58]
    c.esi = c.eax;  // 0072176E mov esi, eax
    CallAt(c, 0x0011EB50, 0x00721775);  // 00721770 call 0x0011EB50
    c.eax = c.esp + 0x54u;  // 00721775 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00721779 push eax
    Push(c, c.esi);  // 0072177A push esi
    W8(c.esp + 0x114u, uint8_t(0x11u));  // 0072177B mov byte ptr [esp+0x114], 0x11
    CallAt(c, R32(0x9225B4u), 0x00721789);  // 00721783 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 00721789 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 0072178C lea ecx, [esp+0x54]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 00721790 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x0072179C);  // 00721797 call 0x0011D640
    Push(c, 0x67727567u);  // 0072179C push 0x67727567
    Push(c, c.esi);  // 007217A1 push esi
    CallAt(c, R32(0x9225C0u), 0x007217A8);  // 007217A2 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 007217A8 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007217AB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007217B0 push eax
    Push(c, c.ecx);  // 007217B1 push ecx
    c.eax = c.esp;  // 007217B2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007217B4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 007217B8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007217BF);  // 007217BA call 0x0011E570
    Push(c, c.esi);  // 007217BF push esi
    CallAt(c, R32(0x922540u), 0x007217C6);  // 007217C0 call [0x00922540]
    Push(c, 0xCu);  // 007217C6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007217CE);  // 007217C8 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 007217CE add esp, 0x10
    if (c.eax != 0) {  // 007217D3 jz 0x007217E7
        W32(c.eax, 0x7F5BA0u);  // 007217D5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F3670u);  // 007217DB mov dword ptr [eax+0x04], 0x6F3670
        W32(c.eax + 0x8u, c.edi);  // 007217E2 mov [eax+0x08], edi
        goto loc_007217E9;  // 007217E5 jmp 0x007217E9
    }
    c.eax = 0u;  // 007217E7 xor eax, eax
loc_007217E9:
    Push(c, 0x0u);  // 007217E9 push 0x00
    Push(c, c.eax);  // 007217EB push eax
    Push(c, c.edi);  // 007217EC push edi
    Push(c, 0x0u);  // 007217ED push 0x00
    Push(c, 0x0u);  // 007217EF push 0x00
    Push(c, 0x0u);  // 007217F1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007217F9);  // 007217F3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007217F9 add esp, 0x18
    Push(c, 0x7FFCB4u);  // 007217FC push 0x7FFCB4
    c.ecx = c.esp + 0x50u;  // 00721801 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x0072180A);  // 00721805 call 0x0011EB50
    c.esi = R32(c.esp + 0x44u);  // 0072180A mov esi, [esp+0x44]
    Push(c, 0x0u);  // 0072180E push 0x00
    Push(c, 0x0u);  // 00721810 push 0x00
    Push(c, 0x0u);  // 00721812 push 0x00
    c.ecx = c.esp + 0x58u;  // 00721814 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00721818 push ecx
    Push(c, c.esi);  // 00721819 push esi
    W8(c.esp + 0x120u, uint8_t(0x12u));  // 0072181A mov byte ptr [esp+0x120], 0x12
    CallAt(c, R32(0x9221DCu), 0x00721828);  // 00721822 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00721828 add esp, 0x14
    c.ecx = c.esp + 0x4Cu;  // 0072182B lea ecx, [esp+0x4C]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 0072182F mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x0072183B);  // 00721836 call 0x0011D640
    Push(c, 0x0u);  // 0072183B push 0x00
    Push(c, c.esi);  // 0072183D push esi
    CallAt(c, R32(0x922544u), 0x00721844);  // 0072183E call [0x00922544]
    c.eax = 0x5u;  // 00721844 mov eax, 0x05
    Push(c, c.eax);  // 00721849 push eax
    CallAt(c, 0x006D6A70, 0x0072184F);  // 0072184A call 0x006D6A70
    Push(c, 0x0u);  // 0072184F push 0x00
    Push(c, 0x0u);  // 00721851 push 0x00
    Push(c, 0x0u);  // 00721853 push 0x00
    c.edx = c.esp + 0x3Cu;  // 00721855 lea edx, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 00721859 push 0xD786B4C
    Push(c, c.edx);  // 0072185E push edx
    CallAt(c, R32(0x9221C4u), 0x00721865);  // 0072185F call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00721865 add esp, 0x20
    Push(c, 0x814A80u);  // 00721868 push 0x814A80
    c.ecx = c.esp + 0x60u;  // 0072186D lea ecx, [esp+0x60]
    c.esi = c.eax;  // 00721871 mov esi, eax
    CallAt(c, 0x0011EB50, 0x00721878);  // 00721873 call 0x0011EB50
    Push(c, 0x0u);  // 00721878 push 0x00
    Push(c, 0x0u);  // 0072187A push 0x00
    Push(c, 0x0u);  // 0072187C push 0x00
    c.eax = c.esp + 0x68u;  // 0072187E lea eax, [esp+0x68]
    Push(c, c.eax);  // 00721882 push eax
    Push(c, c.esi);  // 00721883 push esi
    W8(c.esp + 0x120u, uint8_t(0x13u));  // 00721884 mov byte ptr [esp+0x120], 0x13
    CallAt(c, R32(0x9221DCu), 0x00721892);  // 0072188C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00721892 add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 00721895 lea ecx, [esp+0x5C]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 00721899 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x007218A5);  // 007218A0 call 0x0011D640
    Push(c, 0x81CA70u);  // 007218A5 push 0x81CA70
    c.ecx = c.esp + 0x64u;  // 007218AA lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x007218B3);  // 007218AE call 0x0011EB50
    Push(c, 0x0u);  // 007218B3 push 0x00
    Push(c, 0x0u);  // 007218B5 push 0x00
    Push(c, 0x0u);  // 007218B7 push 0x00
    c.ecx = c.esp + 0x6Cu;  // 007218B9 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 007218BD push ecx
    Push(c, c.esi);  // 007218BE push esi
    W8(c.esp + 0x120u, uint8_t(0x14u));  // 007218BF mov byte ptr [esp+0x120], 0x14
    CallAt(c, R32(0x9221DCu), 0x007218CD);  // 007218C7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007218CD add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 007218D0 lea ecx, [esp+0x60]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 007218D4 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x007218E0);  // 007218DB call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007218E0 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007218E7 jz 0x007218F2
        c.eax = c.eax + 0x4u;  // 007218E9 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 007218EC mov [esp+0x10], eax
        goto loc_007218FA;  // 007218F0 jmp 0x007218FA
    }
    W32(c.esp + 0x10u, 0x0u);  // 007218F2 mov dword ptr [esp+0x10], 0x00
loc_007218FA:
    Push(c, 0x83208Cu);  // 007218FA push 0x83208C
    c.ecx = c.esp + 0x8Cu;  // 007218FF lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x0072190B);  // 00721906 call 0x0011EB50
    W32(c.esp + 0x28u, c.eax);  // 0072190B mov [esp+0x28], eax
    c.edx = c.esp + 0xECu;  // 0072190F lea edx, [esp+0xEC]
    Push(c, c.esi);  // 00721916 push esi
    Push(c, c.edx);  // 00721917 push edx
    W8(c.esp + 0x114u, uint8_t(0x15u));  // 00721918 mov byte ptr [esp+0x114], 0x15
    CallAt(c, R32(0x922B20u), 0x00721926);  // 00721920 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00721926 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00721928 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0072192B mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0072192E add esp, 0x08
    W32(c.esp + 0xB4u, c.ecx);  // 00721931 mov [esp+0xB4], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00721938 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0072193C push ecx
    W32(c.esp + 0xBCu, c.edx);  // 0072193D mov [esp+0xBC], edx
    W32(c.esp + 0xC0u, c.eax);  // 00721944 mov [esp+0xC0], eax
    c.edx = c.esp + 0x6Cu;  // 0072194B lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0072194F push edx
    c.eax = c.esp + 0xBCu;  // 00721950 lea eax, [esp+0xBC]
    Push(c, c.eax);  // 00721957 push eax
    Push(c, c.ecx);  // 00721958 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00721959 mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0072195D mov edx, [ecx]
    c.eax = c.esp;  // 0072195F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00721961 mov [esp+0x24], esp
    Push(c, 0x6ED4F0u);  // 00721965 push 0x6ED4F0
    Push(c, 0x0u);  // 0072196A push 0x00
    Push(c, 0x0u);  // 0072196C push 0x00
    Push(c, 0x0u);  // 0072196E push 0x00
    Push(c, 0x0u);  // 00721970 push 0x00
    W32(c.eax, c.edx);  // 00721972 mov [eax], edx
    CallAt(c, 0x0045B220, 0x00721979);  // 00721974 call 0x0045B220
    c.esp = c.esp + 0x24u;  // 00721979 add esp, 0x24
    c.ecx = c.esp + 0x88u;  // 0072197C lea ecx, [esp+0x88]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 00721983 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x0072198F);  // 0072198A call 0x0011D640
    c.eax = c.esp + 0xD4u;  // 0072198F lea eax, [esp+0xD4]
    Push(c, c.esi);  // 00721996 push esi
    Push(c, c.eax);  // 00721997 push eax
    CallAt(c, R32(0x922B20u), 0x0072199E);  // 00721998 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0072199E mov ecx, [eax]
    W32(c.esp + 0xB0u, c.ecx);  // 007219A0 mov [esp+0xB0], ecx
    c.edx = R32(c.eax + 0x4u);  // 007219A7 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x8Cu);  // 007219AA mov ecx, [esp+0x8C]
    W32(c.esp + 0xB4u, c.edx);  // 007219B1 mov [esp+0xB4], edx
    c.eax = R32(c.eax + 0x8u);  // 007219B8 mov eax, [eax+0x08]
    c.edx = R32(c.esp + 0x9Cu);  // 007219BB mov edx, [esp+0x9C]
    Push(c, c.ecx);  // 007219C2 push ecx
    Push(c, c.edx);  // 007219C3 push edx
    W32(c.esp + 0xC0u, c.eax);  // 007219C4 mov [esp+0xC0], eax
    c.eax = c.esp + 0xB8u;  // 007219CB lea eax, [esp+0xB8]
    Push(c, 0x438B0000u);  // 007219D2 push 0x438B0000
    Push(c, c.eax);  // 007219D7 push eax
    CallAt(c, R32(0x922428u), 0x007219DE);  // 007219D8 call [0x00922428]
    c.ecx = c.esp + 0xF8u;  // 007219DE lea ecx, [esp+0xF8]
    Push(c, c.esi);  // 007219E5 push esi
    Push(c, c.ecx);  // 007219E6 push ecx
    CallAt(c, R32(0x922B20u), 0x007219ED);  // 007219E7 call [0x00922B20]
    c.edx = R32(c.eax);  // 007219ED mov edx, [eax]
    W32(c.esp + 0xE0u, c.edx);  // 007219EF mov [esp+0xE0], edx
    c.ecx = R32(c.eax + 0x4u);  // 007219F6 mov ecx, [eax+0x04]
    W32(c.esp + 0xE4u, c.ecx);  // 007219F9 mov [esp+0xE4], ecx
    c.edx = R32(c.eax + 0x8u);  // 00721A00 mov edx, [eax+0x08]
    c.eax = R32(0x921FFCu);  // 00721A03 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 00721A08 push eax
    c.ecx = c.esp + 0x11Cu;  // 00721A09 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 00721A10 push ecx
    W32(c.esp + 0xF0u, c.edx);  // 00721A11 mov [esp+0xF0], edx
    CallAt(c, R32(0x922B20u), 0x00721A1E);  // 00721A18 call [0x00922B20]
    c.edx = R32(c.eax);  // 00721A1E mov edx, [eax]
    W32(c.esp + 0xC4u, c.edx);  // 00721A20 mov [esp+0xC4], edx
    c.ecx = R32(c.eax + 0x4u);  // 00721A27 mov ecx, [eax+0x04]
    W32(c.esp + 0xC8u, c.ecx);  // 00721A2A mov [esp+0xC8], ecx
    c.edx = R32(c.eax + 0x8u);  // 00721A31 mov edx, [eax+0x08]
    c.eax = c.esp + 0xE8u;  // 00721A34 lea eax, [esp+0xE8]
    W32(c.esp + 0xCCu, c.edx);  // 00721A3B mov [esp+0xCC], edx
    Push(c, c.eax);  // 00721A42 push eax
    c.ecx = c.esp + 0xC8u;  // 00721A43 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 00721A4A push ecx
    CallAt(c, R32(0x92226Cu), 0x00721A51);  // 00721A4B call [0x0092226C]
    x87_push(c, double(F(c.esp + 0xACu)));  // 00721A51 fld [esp+0xAC]
    c.esp = c.esp + 0x30u;  // 00721A58 add esp, 0x30
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00721A5B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00721A5D fstp st0
    if (da >= db) {  // 00721A5F jb 0x00721AD0
        Push(c, 0x922E90u);  // 00721A61 push 0x922E90
        c.edx = c.esp + 0x2Cu;  // 00721A66 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00721A6A push edx
        c.eax = c.esp + 0x18u;  // 00721A6B lea eax, [esp+0x18]
        Push(c, c.eax);  // 00721A6F push eax
        c.ecx = 0u;  // 00721A70 xor ecx, ecx
        c.edx = c.esp + 0x8Cu;  // 00721A72 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 00721A79 push edx
        c.eax = c.esp + 0x88u;  // 00721A7A lea eax, [esp+0x88]
        Push(c, c.eax);  // 00721A81 push eax
        c.edx = c.esp + 0x28u;  // 00721A82 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00721A86 push edx
        c.edx = R32(0x921FFCu);  // 00721A87 mov edx, [0x00921FFC]
        Push(c, c.ecx);  // 00721A8D push ecx
        c.eax = c.esp;  // 00721A8E mov eax, esp
        W32(c.esp + 0xE8u, c.esp);  // 00721A90 mov [esp+0xE8], esp
        Push(c, 0x145000u);  // 00721A97 push 0x145000
        Push(c, c.ecx);  // 00721A9C push ecx
        Push(c, c.ecx);  // 00721A9D push ecx
        Push(c, c.ecx);  // 00721A9E push ecx
        Push(c, c.ecx);  // 00721A9F push ecx
        W32(c.esp + 0x58u, c.ecx);  // 00721AA0 mov [esp+0x58], ecx
        W32(c.esp + 0x40u, c.ecx);  // 00721AA4 mov [esp+0x40], ecx
        W32(c.esp + 0xB0u, 0x2u);  // 00721AA8 mov dword ptr [esp+0xB0], 0x02
        W32(c.esp + 0xA8u, 0xAu);  // 00721AB3 mov dword ptr [esp+0xA8], 0x0A
        W32(c.esp + 0x44u, 0x5u);  // 00721ABE mov dword ptr [esp+0x44], 0x05
        W32(c.eax, c.edx);  // 00721AC6 mov [eax], edx
        CallAt(c, 0x0052CC30, 0x00721ACD);  // 00721AC8 call 0x0052CC30
        c.esp = c.esp + 0x30u;  // 00721ACD add esp, 0x30
    }
    Push(c, 0x3E4CCCCDu);  // 00721AD0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00721ADA);  // 00721AD5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00721ADA add esp, 0x04
    Push(c, 0x7FDE28u);  // 00721ADD push 0x7FDE28
    c.ecx = c.esp + 0x38u;  // 00721AE2 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00721AEB);  // 00721AE6 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00721AEB mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x960u);  // 00721AF0 mov eax, [eax+0x960]
    Push(c, c.eax);  // 00721AF6 push eax
    c.ecx = c.esp + 0x38u;  // 00721AF7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00721AFB push ecx
    Push(c, c.edi);  // 00721AFC push edi
    W8(c.esp + 0x118u, uint8_t(0x16u));  // 00721AFD mov byte ptr [esp+0x118], 0x16
    CallAt(c, R32(0x922548u), 0x00721B0B);  // 00721B05 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00721B0B add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 00721B0E lea ecx, [esp+0x34]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 00721B12 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x00721B1E);  // 00721B19 call 0x0011D640
    c.edx = R32(c.esp + 0x44u);  // 00721B1E mov edx, [esp+0x44]
    Push(c, c.edx);  // 00721B22 push edx
    CallAt(c, R32(0x922540u), 0x00721B29);  // 00721B23 call [0x00922540]
    Push(c, c.ebp);  // 00721B29 push ebp
    c.eax = c.esp + 0x78u;  // 00721B2A lea eax, [esp+0x78]
    Push(c, 0x81CA60u);  // 00721B2E push 0x81CA60
    Push(c, c.eax);  // 00721B33 push eax
    CallAt(c, 0x0011A7D0, 0x00721B39);  // 00721B34 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 00721B39 add esp, 0x10
    Push(c, c.eax);  // 00721B3C push eax
    c.ecx = c.esp + 0x24u;  // 00721B3D lea ecx, [esp+0x24]
    W8(c.esp + 0x110u, uint8_t(0x17u));  // 00721B41 mov byte ptr [esp+0x110], 0x17
    CallAt(c, 0x0011D600, 0x00721B4E);  // 00721B49 call 0x0011D600
    c.ecx = c.esp + 0x70u;  // 00721B4E lea ecx, [esp+0x70]
    W8(c.esp + 0x10Cu, uint8_t((c.ebx & 0xFF)));  // 00721B52 mov byte ptr [esp+0x10C], bl
    CallAt(c, 0x0011D640, 0x00721B5E);  // 00721B59 call 0x0011D640
    Push(c, 0x81A44Cu);  // 00721B5E push 0x81A44C
    c.ecx = c.esp + 0x24u;  // 00721B63 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EBC0, 0x00721B6C);  // 00721B67 call 0x0011EBC0
    c.eax = R32(0x921FDCu);  // 00721B6C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00721B73 jz 0x00721B7A
        c.esi = c.eax + 0x4u;  // 00721B75 lea esi, [eax+0x04]
        goto loc_00721B7C;  // 00721B78 jmp 0x00721B7C
    }
    c.esi = 0u;  // 00721B7A xor esi, esi
loc_00721B7C:
    c.ecx = c.esp + 0x20u;  // 00721B7C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00721B80 push ecx
    c.edx = c.esp + 0xD4u;  // 00721B81 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 00721B88 push edx
    CallAt(c, 0x0011D8B0, 0x00721B8E);  // 00721B89 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00721B8E mov eax, [eax]
    c.ecx = R32(c.esi);  // 00721B90 mov ecx, [esi]
    Push(c, c.eax);  // 00721B92 push eax
    Push(c, c.ecx);  // 00721B93 push ecx
    CallAt(c, R32(0x9221A4u), 0x00721B9A);  // 00721B94 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00721B9A add esp, 0x10
    c.ecx = c.esp + 0x64u;  // 00721B9D lea ecx, [esp+0x64]
    W8(c.esp + 0x10Cu, uint8_t(0xAu));  // 00721BA1 mov byte ptr [esp+0x10C], 0x0A
    CallAt(c, 0x0011D640, 0x00721BAE);  // 00721BA9 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00721BAE lea ecx, [esp+0x30]
    W8(c.esp + 0x10Cu, uint8_t(0x9u));  // 00721BB2 mov byte ptr [esp+0x10C], 0x09
    CallAt(c, 0x0011D640, 0x00721BBF);  // 00721BBA call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00721BBF lea ecx, [esp+0x1C]
    W8(c.esp + 0x10Cu, uint8_t(0x8u));  // 00721BC3 mov byte ptr [esp+0x10C], 0x08
    CallAt(c, 0x0011D640, 0x00721BD0);  // 00721BCB call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00721BD0 lea ecx, [esp+0x24]
    W8(c.esp + 0x10Cu, uint8_t(0x7u));  // 00721BD4 mov byte ptr [esp+0x10C], 0x07
    CallAt(c, 0x0011D640, 0x00721BE1);  // 00721BDC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00721BE1 lea ecx, [esp+0x18]
    W8(c.esp + 0x10Cu, uint8_t(0x6u));  // 00721BE5 mov byte ptr [esp+0x10C], 0x06
    CallAt(c, 0x0011D640, 0x00721BF2);  // 00721BED call 0x0011D640
    c.eax = R32(c.esp + 0x118u);  // 00721BF2 mov eax, [esp+0x118]
    c.eax = c.eax + 1u;  // 00721BF9 inc eax
    c.ecx = 0u;  // 00721BFA xor ecx, ecx
    c.ebp = c.ebp + 1u;  // 00721BFC inc ebp
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 00721C00 setl cl
    W32(c.esp + 0x118u, c.eax);  // 00721C03 mov [esp+0x118], eax
    c.eax = c.ecx;  // 00721C0A mov eax, ecx
    if (c.eax != 0) goto loc_00721520;  // 00721C0E jnz 0x00721520
loc_00721C14:
    c.ecx = c.esp + 0x38u;  // 00721C14 lea ecx, [esp+0x38]
    W8(c.esp + 0x10Cu, uint8_t(0x5u));  // 00721C18 mov byte ptr [esp+0x10C], 0x05
    CallAt(c, 0x0011D640, 0x00721C25);  // 00721C20 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00721C25 lea ecx, [esp+0x20]
    W8(c.esp + 0x10Cu, uint8_t(0x4u));  // 00721C29 mov byte ptr [esp+0x10C], 0x04
    CallAt(c, 0x0011D640, 0x00721C36);  // 00721C31 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00721C36 lea ecx, [esp+0x40]
    W8(c.esp + 0x10Cu, uint8_t(0x3u));  // 00721C3A mov byte ptr [esp+0x10C], 0x03
    CallAt(c, 0x0011D640, 0x00721C47);  // 00721C42 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00721C47 lea ecx, [esp+0x48]
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 00721C4B mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D640, 0x00721C58);  // 00721C53 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 00721C58 lea ecx, [esp+0x50]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 00721C5C mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x00721C69);  // 00721C64 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 00721C69 lea ecx, [esp+0x58]
    W8(c.esp + 0x10Cu, uint8_t(0x0u));  // 00721C6D mov byte ptr [esp+0x10C], 0x00
    CallAt(c, 0x0011D640, 0x00721C7A);  // 00721C75 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00721C7A lea ecx, [esp+0x2C]
    W32(c.esp + 0x10Cu, 0xFFFFFFFFu);  // 00721C7E mov dword ptr [esp+0x10C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00721C8E);  // 00721C89 call 0x0011D640
    c.ecx = R32(c.esp + 0x104u);  // 00721C8E mov ecx, [esp+0x104]
    c.edi = Pop(c);  // 00721C95 pop edi
    c.esi = Pop(c);  // 00721C96 pop esi
    c.ebp = Pop(c);  // 00721C97 pop ebp
    W32(c.fs_base, c.ecx);  // 00721C98 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00721C9F pop ebx
    c.esp = c.esp + 0x100u;  // 00721CA0 add esp, 0x100
    return Ret(c);  // 00721CA6 ret
}

// BroLvl_mons1_Event6MillWave2Trucks (0072C290): calls the script interface's GScr_GetVehicleNode ("v_opeltruck_cover_mons", "opel", "targetname", "event6_mill_truckPath2"), the script interface's ScrVehNode_GetAngles ("event6_wave2_truck1"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_DisconnectPaths, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_str_u_u_MONS1_73AE10 ("event6_mill_wave2_truckSpawner"), the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1 ("event6_mill_wave2"), Scr_StartThread_ent_str_str_RespawnerAttributes_i_str_str_MONS1 ("event6_mill_wave2a"), Scr_StartThread_vt0081a360_MONS1 ("sdk_squad", "event5_sdk_path1", "sdk"), Scr_Wait, the script interface's GScr_GetEntArray ("sdk"), the script interface's ScrEnt_SetTargetname ("sdk_1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("quick_mill"), Scr_Wait (2 times), the script interface's Scr_QueueNotify, Mission_Call13BE00_Level ("event6_mill_wave2"), Mission_Call13BE00_Level ("event6_mill_wave2a"), 0x6F5BD0 ("event6_mill_wave2a"), 0x6F5BD0 ("event6_mill_wave2"), 0x6F5BD0 ("event6_mill_wave2_truckSpawner"), the script interface's Scr_QueueNotify, ScrWait_NotifyName ("event6_sdks_dead"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_ReleaseStringB970 (notify hashes 0xFFFFFFFF, 0x8644E118, 0x3E800000, 0x3F800000, 0x7B448ECA, 0x9991D500); sets to 1 the bytes +0x14C, +0x148, +0x148, +0x148, +0x9C4, +0x148 of an object it holds (the level object for a notify); threads of BroLvl_mons1_AttachSSDriver, BroLvl_mons1_EnemySpottedLines, BroLvl_mons1_TruckPassengers5To9, BroLvl_mons1_TruckDeath, BroScr_SpawnerGroupManager, BroLvl_mons1_SpawnVehicleByType, BroScr_Sdkfz222Init, BroLvl_mons1_Event6CompanyLines, BroLvl_mons1_StopShieldAtEndNode, BroLvl_mons1_MillRadioSpot; in an SEH frame, its script strings released
void BroLvl_mons1_Event6MillWave2Trucks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0072C290 push 0xFFFFFFFF
    Push(c, 0x3645A8u);  // 0072C292 push 0x3645A8
    c.eax = R32(c.fs_base);  // 0072C297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072C29D push eax
    W32(c.fs_base, c.esp);  // 0072C29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x130u;  // 0072C2A5 sub esp, 0x130
    Push(c, c.ebx);  // 0072C2AB push ebx
    Push(c, c.ebp);  // 0072C2AC push ebp
    Push(c, c.esi);  // 0072C2AD push esi
    Push(c, c.edi);  // 0072C2AE push edi
    Push(c, 0x81A5ACu);  // 0072C2AF push 0x81A5AC
    c.ecx = c.esp + 0x2Cu;  // 0072C2B4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0072C2BD);  // 0072C2B8 call 0x0011EB50
    c.ebp = 0u;  // 0072C2BD xor ebp, ebp
    Push(c, 0x80E9E0u);  // 0072C2BF push 0x80E9E0
    c.ecx = c.esp + 0x30u;  // 0072C2C4 lea ecx, [esp+0x30]
    W32(c.esp + 0x14Cu, c.ebp);  // 0072C2C8 mov [esp+0x14C], ebp
    CallAt(c, 0x0011EB50, 0x0072C2D4);  // 0072C2CF call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0072C2D4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0072C2D9 lea ecx, [esp+0x18]
    W8(c.esp + 0x14Cu, uint8_t(0x1u));  // 0072C2DD mov byte ptr [esp+0x14C], 0x01
    CallAt(c, 0x0011EB50, 0x0072C2EA);  // 0072C2E5 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 0072C2EA mov bl, 0x02
    Push(c, 0x81D484u);  // 0072C2EC push 0x81D484
    c.ecx = c.esp + 0x24u;  // 0072C2F1 lea ecx, [esp+0x24]
    W8(c.esp + 0x14Cu, uint8_t((c.ebx & 0xFF)));  // 0072C2F5 mov byte ptr [esp+0x14C], bl
    CallAt(c, 0x0011EB50, 0x0072C301);  // 0072C2FC call 0x0011EB50
    Push(c, c.ebp);  // 0072C301 push ebp
    Push(c, c.ebp);  // 0072C302 push ebp
    c.eax = c.esp + 0x1Cu;  // 0072C303 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072C307 push eax
    c.ecx = c.esp + 0x2Cu;  // 0072C308 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0072C30C push ecx
    W8(c.esp + 0x158u, uint8_t(0x3u));  // 0072C30D mov byte ptr [esp+0x158], 0x03
    CallAt(c, R32(0x9221D0u), 0x0072C31B);  // 0072C315 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072C31B add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0072C31E lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0072C322 mov [esp+0x24], eax
    W8(c.esp + 0x148u, uint8_t((c.ebx & 0xFF)));  // 0072C326 mov byte ptr [esp+0x148], bl
    CallAt(c, 0x0011D640, 0x0072C332);  // 0072C32D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072C332 lea ecx, [esp+0x14]
    W8(c.esp + 0x148u, uint8_t(0x1u));  // 0072C336 mov byte ptr [esp+0x148], 0x01
    CallAt(c, 0x0011D640, 0x0072C343);  // 0072C33E call 0x0011D640
    Push(c, 0x81D470u);  // 0072C343 push 0x81D470
    c.ecx = c.esp + 0x18u;  // 0072C348 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072C351);  // 0072C34C call 0x0011EB50
    c.edx = R32(c.esp + 0x24u);  // 0072C351 mov edx, [esp+0x24]
    Push(c, c.edx);  // 0072C355 push edx
    c.eax = c.esp + 0x4Cu;  // 0072C356 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0072C35A push eax
    W8(c.esp + 0x150u, uint8_t(0x4u));  // 0072C35B mov byte ptr [esp+0x150], 0x04
    CallAt(c, R32(0x922AF8u), 0x0072C369);  // 0072C363 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0072C369 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0072C36B mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072C36F mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 0072C372 mov ecx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 0072C376 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0072C37A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0072C37D push ecx
    c.edx = c.esp + 0x60u;  // 0072C37E lea edx, [esp+0x60]
    Push(c, c.edx);  // 0072C382 push edx
    W32(c.esp + 0x48u, c.eax);  // 0072C383 mov [esp+0x48], eax
    CallAt(c, R32(0x922AF0u), 0x0072C38D);  // 0072C387 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072C38D mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0072C38F mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072C393 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072C396 mov ecx, [0x00921FDC]
    W32(c.esp + 0x50u, c.edx);  // 0072C39C mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0072C3A0 mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 0072C3A3 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072C3A7 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072C3AD push eax
    c.edx = c.esp + 0x44u;  // 0072C3AE lea edx, [esp+0x44]
    Push(c, c.edx);  // 0072C3B2 push edx
    c.eax = c.esp + 0x54u;  // 0072C3B3 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0072C3B7 push eax
    c.ecx = c.esp + 0x48u;  // 0072C3B8 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0072C3BC push ecx
    c.edx = c.esp + 0x34u;  // 0072C3BD lea edx, [esp+0x34]
    Push(c, c.edx);  // 0072C3C1 push edx
    c.eax = c.esp + 0x4Cu;  // 0072C3C2 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0072C3C6 push eax
    CallAt(c, R32(0x9222FCu), 0x0072C3CD);  // 0072C3C7 call [0x009222FC]
    c.esi = c.eax;  // 0072C3CD mov esi, eax
    c.esp = c.esp + 0x28u;  // 0072C3CF add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 0072C3D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 0072C3D6 mov [esp+0x20], esi
    W8(c.esp + 0x148u, uint8_t(0x1u));  // 0072C3DA mov byte ptr [esp+0x148], 0x01
    CallAt(c, 0x0011D640, 0x0072C3E7);  // 0072C3E2 call 0x0011D640
    Push(c, 0xCu);  // 0072C3E7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C3EF);  // 0072C3E9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072C3EF add esp, 0x04
    if (c.eax != c.ebp) {  // 0072C3F4 jz 0x0072C408
        W32(c.eax, 0x7F5BA0u);  // 0072C3F6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71E9E0u);  // 0072C3FC mov dword ptr [eax+0x04], 0x71E9E0
        W32(c.eax + 0x8u, c.esi);  // 0072C403 mov [eax+0x08], esi
        goto loc_0072C40A;  // 0072C406 jmp 0x0072C40A
    }
    c.eax = 0u;  // 0072C408 xor eax, eax
loc_0072C40A:
    Push(c, c.ebp);  // 0072C40A push ebp
    Push(c, c.eax);  // 0072C40B push eax
    Push(c, c.esi);  // 0072C40C push esi
    Push(c, c.ebp);  // 0072C40D push ebp
    Push(c, c.ebp);  // 0072C40E push ebp
    Push(c, c.ebp);  // 0072C40F push ebp
    CallAt(c, R32(0x92216Cu), 0x0072C416);  // 0072C410 call [0x0092216C]
    c.ecx = c.esp + 0x3Cu;  // 0072C416 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0072C41A push ecx
    Push(c, c.esi);  // 0072C41B push esi
    CallAt(c, R32(0x92287Cu), 0x0072C422);  // 0072C41C call [0x0092287C]
    Push(c, c.esi);  // 0072C422 push esi
    CallAt(c, R32(0x922880u), 0x0072C429);  // 0072C423 call [0x00922880]
    c.eax = R32(0x921FDCu);  // 0072C429 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0072C42E add esp, 0x24
    if (c.eax != c.ebp) {  // 0072C433 jz 0x0072C43A
        c.eax = c.eax + 0x4u;  // 0072C435 add eax, 0x04
        goto loc_0072C43C;  // 0072C438 jmp 0x0072C43C
    }
    c.eax = 0u;  // 0072C43A xor eax, eax
loc_0072C43C:
    c.edi = R32(c.eax);  // 0072C43C mov edi, [eax]
    Push(c, 0xCu);  // 0072C43E push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C446);  // 0072C440 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072C446 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072C44B jz 0x0072C45F
        W32(c.eax, 0x7F5BA0u);  // 0072C44D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DDAE0u);  // 0072C453 mov dword ptr [eax+0x04], 0x6DDAE0
        W32(c.eax + 0x8u, c.edi);  // 0072C45A mov [eax+0x08], edi
        goto loc_0072C461;  // 0072C45D jmp 0x0072C461
    }
    c.eax = 0u;  // 0072C45F xor eax, eax
loc_0072C461:
    Push(c, c.ebp);  // 0072C461 push ebp
    Push(c, c.eax);  // 0072C462 push eax
    Push(c, c.edi);  // 0072C463 push edi
    Push(c, c.ebp);  // 0072C464 push ebp
    Push(c, c.ebp);  // 0072C465 push ebp
    Push(c, c.ebp);  // 0072C466 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072C46D);  // 0072C467 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072C46D add esp, 0x18
    c.eax = 0x485DE552u;  // 0072C470 mov eax, 0x485DE552
    Push(c, c.eax);  // 0072C475 push eax
    Push(c, c.ecx);  // 0072C476 push ecx
    c.eax = c.esp;  // 0072C477 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072C479 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0072C47D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072C484);  // 0072C47F call 0x0011E570
    Push(c, c.esi);  // 0072C484 push esi
    CallAt(c, R32(0x922570u), 0x0072C48B);  // 0072C485 call [0x00922570]
    c.eax = R32(0x921FDCu);  // 0072C48B mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072C490 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072C495 jz 0x0072C49C
        c.eax = c.eax + 0x4u;  // 0072C497 add eax, 0x04
        goto loc_0072C49E;  // 0072C49A jmp 0x0072C49E
    }
    c.eax = 0u;  // 0072C49C xor eax, eax
loc_0072C49E:
    c.eax = R32(c.eax);  // 0072C49E mov eax, [eax]
    Push(c, 0x8644E118u);  // 0072C4A0 push 0x8644E118
    Push(c, c.eax);  // 0072C4A5 push eax
    CallAt(c, R32(0x9221A4u), 0x0072C4AC);  // 0072C4A6 call [0x009221A4]
    c.edx = R32(0x921FDCu);  // 0072C4AC mov edx, [0x00921FDC]
    W8(c.edx + 0x9C4u, uint8_t(0x0u));  // 0072C4B2 mov byte ptr [edx+0x9C4], 0x00
    c.eax = R32(0x921FDCu);  // 0072C4B9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072C4BE add esp, 0x08
    ua = c.eax; ub = c.ebp;
    c.ecx = c.eax + 0x9C4u;  // 0072C4C3 lea ecx, [eax+0x9C4]
    W32(c.esp + 0x14u, c.ecx);  // 0072C4C9 mov [esp+0x14], ecx
    if (ua != ub) {  // 0072C4CD jz 0x0072C4D4
        c.edi = c.eax + 0x4u;  // 0072C4CF lea edi, [eax+0x04]
        goto loc_0072C4D6;  // 0072C4D2 jmp 0x0072C4D6
    }
    c.edi = 0u;  // 0072C4D4 xor edi, edi
loc_0072C4D6:
    Push(c, 0x81D450u);  // 0072C4D6 push 0x81D450
    c.ecx = c.esp + 0x20u;  // 0072C4DB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0072C4E4);  // 0072C4DF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072C4E4 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA54u;  // 0072C4EA add edx, 0xA54
    Push(c, c.edx);  // 0072C4F0 push edx
    c.ecx = c.esp + 0x18u;  // 0072C4F1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072C4F5 push ecx
    Push(c, c.eax);  // 0072C4F6 push eax
    c.edx = c.esp + 0x2Cu;  // 0072C4F7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072C4FB push edx
    Push(c, c.ecx);  // 0072C4FC push ecx
    c.ecx = R32(c.edi);  // 0072C4FD mov ecx, [edi]
    c.eax = c.esp;  // 0072C4FF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072C501 mov [esp+0x2C], esp
    Push(c, 0x6F0030u);  // 0072C505 push 0x6F0030
    Push(c, c.ebp);  // 0072C50A push ebp
    Push(c, c.ebp);  // 0072C50B push ebp
    Push(c, c.ebp);  // 0072C50C push ebp
    Push(c, c.ebp);  // 0072C50D push ebp
    W8(c.esp + 0x170u, uint8_t(0x5u));  // 0072C50E mov byte ptr [esp+0x170], 0x05
    W32(c.eax, c.ecx);  // 0072C516 mov [eax], ecx
    CallAt(c, 0x0073AE10, 0x0072C51D);  // 0072C518 call 0x0073AE10
    c.esp = c.esp + 0x28u;  // 0072C51D add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0072C520 lea ecx, [esp+0x1C]
    W8(c.esp + 0x148u, uint8_t(0x1u));  // 0072C524 mov byte ptr [esp+0x148], 0x01
    CallAt(c, 0x0011D640, 0x0072C531);  // 0072C52C call 0x0011D640
    Push(c, 0x708u);  // 0072C531 push 0x708
    Push(c, c.esi);  // 0072C536 push esi
    CallAt(c, R32(0x922B94u), 0x0072C53D);  // 0072C537 call [0x00922B94]
    Push(c, 0xCu);  // 0072C53D push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C545);  // 0072C53F call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072C545 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072C54A jz 0x0072C55E
        W32(c.eax, 0x7F5BA0u);  // 0072C54C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E92D0u);  // 0072C552 mov dword ptr [eax+0x04], 0x6E92D0
        W32(c.eax + 0x8u, c.esi);  // 0072C559 mov [eax+0x08], esi
        goto loc_0072C560;  // 0072C55C jmp 0x0072C560
    }
    c.eax = 0u;  // 0072C55E xor eax, eax
loc_0072C560:
    Push(c, c.ebp);  // 0072C560 push ebp
    Push(c, c.eax);  // 0072C561 push eax
    Push(c, c.esi);  // 0072C562 push esi
    Push(c, c.ebp);  // 0072C563 push ebp
    Push(c, c.ebp);  // 0072C564 push ebp
    Push(c, c.ebp);  // 0072C565 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072C56C);  // 0072C566 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072C56C add esp, 0x18
    c.ecx = c.esp + 0x60u;  // 0072C56F lea ecx, [esp+0x60]
    CallAt(c, 0x0011BAC0, 0x0072C578);  // 0072C573 call 0x0011BAC0
    c.eax = R32(0x921FDCu);  // 0072C578 mov eax, [0x00921FDC]
    ua = c.eax; ub = c.ebp;
    LoadSS(c, 0, R32(0x81B248u));  // 0072C57F movss xmm0, dword ptr [0x0081B248]
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C587 mov byte ptr [esp+0x148], 0x06
    W32(c.esp + 0x110u, 0x40u);  // 0072C58F mov dword ptr [esp+0x110], 0x40
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0072C59A movss [esp+0x90], xmm0
    if (ua != ub) {  // 0072C5A3 jz 0x0072C5AA
        c.esi = c.eax + 0x4u;  // 0072C5A5 lea esi, [eax+0x04]
        goto loc_0072C5AC;  // 0072C5A8 jmp 0x0072C5AC
    }
    c.esi = 0u;  // 0072C5AA xor esi, esi
loc_0072C5AC:
    Push(c, 0x81D43Cu);  // 0072C5AC push 0x81D43C
    c.ecx = c.esp + 0x20u;  // 0072C5B1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0072C5BA);  // 0072C5B5 call 0x0011EB50
    Push(c, 0x922E90u);  // 0072C5BA push 0x922E90
    Push(c, 0x922E90u);  // 0072C5BF push 0x922E90
    Push(c, 0x922EBCu);  // 0072C5C4 push 0x922EBC
    c.edx = c.esp + 0x6Cu;  // 0072C5C9 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0072C5CD push edx
    Push(c, 0x922E90u);  // 0072C5CE push 0x922E90
    Push(c, c.eax);  // 0072C5D3 push eax
    Push(c, c.ecx);  // 0072C5D4 push ecx
    c.ecx = R32(c.esi);  // 0072C5D5 mov ecx, [esi]
    c.eax = c.esp;  // 0072C5D7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072C5D9 mov [esp+0x34], esp
    Push(c, 0x158D40u);  // 0072C5DD push 0x158D40
    Push(c, c.ebp);  // 0072C5E2 push ebp
    Push(c, c.ebp);  // 0072C5E3 push ebp
    Push(c, c.ebp);  // 0072C5E4 push ebp
    Push(c, c.ebp);  // 0072C5E5 push ebp
    W8(c.esp + 0x178u, uint8_t(0x7u));  // 0072C5E6 mov byte ptr [esp+0x178], 0x07
    W32(c.eax, c.ecx);  // 0072C5EE mov [eax], ecx
    CallAt(c, 0x0073AEA0, 0x0072C5F5);  // 0072C5F0 call 0x0073AEA0
    c.esp = c.esp + 0x30u;  // 0072C5F5 add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0072C5F8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C5FC mov byte ptr [esp+0x148], 0x06
    CallAt(c, 0x0011D640, 0x0072C609);  // 0072C604 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072C609 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072C610 jz 0x0072C617
        c.esi = c.eax + 0x4u;  // 0072C612 lea esi, [eax+0x04]
        goto loc_0072C619;  // 0072C615 jmp 0x0072C619
    }
    c.esi = 0u;  // 0072C617 xor esi, esi
loc_0072C619:
    Push(c, 0x81D428u);  // 0072C619 push 0x81D428
    c.ecx = c.esp + 0x18u;  // 0072C61E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072C627);  // 0072C622 call 0x0011EB50
    Push(c, 0x922E90u);  // 0072C627 push 0x922E90
    Push(c, 0x922E90u);  // 0072C62C push 0x922E90
    c.edx = c.esp + 0x24u;  // 0072C631 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0072C635 push edx
    c.edx = R32(c.esi);  // 0072C636 mov edx, [esi]
    c.ecx = c.esp + 0x6Cu;  // 0072C638 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0072C63C push ecx
    Push(c, 0x922E90u);  // 0072C63D push 0x922E90
    Push(c, c.eax);  // 0072C642 push eax
    Push(c, c.ecx);  // 0072C643 push ecx
    c.eax = c.esp;  // 0072C644 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072C646 mov [esp+0x34], esp
    Push(c, 0x158D40u);  // 0072C64A push 0x158D40
    Push(c, c.ebp);  // 0072C64F push ebp
    Push(c, c.ebp);  // 0072C650 push ebp
    Push(c, c.ebp);  // 0072C651 push ebp
    Push(c, c.ebp);  // 0072C652 push ebp
    W8(c.esp + 0x178u, uint8_t(0x8u));  // 0072C653 mov byte ptr [esp+0x178], 0x08
    W32(c.esp + 0x4Cu, 0x1u);  // 0072C65B mov dword ptr [esp+0x4C], 0x01
    W32(c.eax, c.edx);  // 0072C663 mov [eax], edx
    CallAt(c, 0x0073AEA0, 0x0072C66A);  // 0072C665 call 0x0073AEA0
    c.esp = c.esp + 0x30u;  // 0072C66A add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 0072C66D lea ecx, [esp+0x14]
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C671 mov byte ptr [esp+0x148], 0x06
    CallAt(c, 0x0011D640, 0x0072C67E);  // 0072C679 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072C67E mov eax, [0x00921FDC]
    W8(c.eax + 0x864u, uint8_t(0x0u));  // 0072C683 mov byte ptr [eax+0x864], 0x00
    c.eax = R32(0x921FDCu);  // 0072C68A mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072C691 jz 0x0072C696
        c.ebp = c.eax + 0x4u;  // 0072C693 lea ebp, [eax+0x04]
    }
    Push(c, 0x81D41Cu);  // 0072C696 push 0x81D41C
    c.ecx = c.esp + 0x1Cu;  // 0072C69B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072C6A4);  // 0072C69F call 0x0011EB50
    c.esi = c.eax;  // 0072C6A4 mov esi, eax
    Push(c, 0x81D408u);  // 0072C6A6 push 0x81D408
    c.ecx = c.esp + 0x24u;  // 0072C6AB lea ecx, [esp+0x24]
    W8(c.esp + 0x14Cu, uint8_t(0x9u));  // 0072C6AF mov byte ptr [esp+0x14C], 0x09
    CallAt(c, 0x0011EB50, 0x0072C6BC);  // 0072C6B7 call 0x0011EB50
    c.edi = c.eax;  // 0072C6BC mov edi, eax
    SetLow8(c.ebx, 0xAu);  // 0072C6BE mov bl, 0x0A
    Push(c, 0x800968u);  // 0072C6C0 push 0x800968
    c.ecx = c.esp + 0x18u;  // 0072C6C5 lea ecx, [esp+0x18]
    W8(c.esp + 0x14Cu, uint8_t((c.ebx & 0xFF)));  // 0072C6C9 mov byte ptr [esp+0x14C], bl
    CallAt(c, 0x0011EB50, 0x0072C6D5);  // 0072C6D0 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072C6D5 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0xA54u;  // 0072C6DB add ecx, 0xA54
    Push(c, c.ecx);  // 0072C6E1 push ecx
    Push(c, c.esi);  // 0072C6E2 push esi
    Push(c, 0x922EBCu);  // 0072C6E3 push 0x922EBC
    Push(c, 0x922EBCu);  // 0072C6E8 push 0x922EBC
    Push(c, 0x922E90u);  // 0072C6ED push 0x922E90
    c.edx = c.esp + 0x30u;  // 0072C6F2 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0072C6F6 push edx
    Push(c, 0x922EA4u);  // 0072C6F7 push 0x922EA4
    Push(c, c.edi);  // 0072C6FC push edi
    Push(c, c.eax);  // 0072C6FD push eax
    Push(c, c.ecx);  // 0072C6FE push ecx
    c.ecx = R32(c.ebp);  // 0072C6FF mov ecx, [ebp]
    c.eax = c.esp;  // 0072C702 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0072C704 mov [esp+0x38], esp
    Push(c, 0x735920u);  // 0072C708 push 0x735920
    Push(c, 0x0u);  // 0072C70D push 0x00
    Push(c, 0x0u);  // 0072C70F push 0x00
    Push(c, 0x0u);  // 0072C711 push 0x00
    Push(c, 0x0u);  // 0072C713 push 0x00
    W8(c.esp + 0x184u, uint8_t(0xBu));  // 0072C715 mov byte ptr [esp+0x184], 0x0B
    W32(c.esp + 0x58u, 0x4B0u);  // 0072C71D mov dword ptr [esp+0x58], 0x4B0
    W32(c.eax, c.ecx);  // 0072C725 mov [eax], ecx
    CallAt(c, 0x0073AA70, 0x0072C72C);  // 0072C727 call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 0072C72C add esp, 0x3C
    c.ecx = c.esp + 0x14u;  // 0072C72F lea ecx, [esp+0x14]
    W8(c.esp + 0x148u, uint8_t((c.ebx & 0xFF)));  // 0072C733 mov byte ptr [esp+0x148], bl
    CallAt(c, 0x0011D640, 0x0072C73F);  // 0072C73A call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0072C73F lea ecx, [esp+0x20]
    W8(c.esp + 0x148u, uint8_t(0x9u));  // 0072C743 mov byte ptr [esp+0x148], 0x09
    CallAt(c, 0x0011D640, 0x0072C750);  // 0072C74B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072C750 lea ecx, [esp+0x18]
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C754 mov byte ptr [esp+0x148], 0x06
    CallAt(c, 0x0011D640, 0x0072C761);  // 0072C75C call 0x0011D640
    Push(c, 0x3E800000u);  // 0072C761 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0072C76B);  // 0072C766 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072C76B add esp, 0x04
    Push(c, 0x800968u);  // 0072C76E push 0x800968
    c.ecx = c.esp + 0x18u;  // 0072C773 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072C77C);  // 0072C777 call 0x0011EB50
    Push(c, 0x0u);  // 0072C77C push 0x00
    Push(c, 0x0u);  // 0072C77E push 0x00
    Push(c, 0x0u);  // 0072C780 push 0x00
    c.edx = c.esp + 0x20u;  // 0072C782 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0072C786 push 0xD786B4C
    Push(c, c.edx);  // 0072C78B push edx
    W8(c.esp + 0x15Cu, uint8_t(0xCu));  // 0072C78C mov byte ptr [esp+0x15C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0072C79A);  // 0072C794 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072C79A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072C79D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0072C7A1 mov esi, eax
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C7A3 mov byte ptr [esp+0x148], 0x06
    CallAt(c, 0x0011D640, 0x0072C7B0);  // 0072C7AB call 0x0011D640
    Push(c, 0x81D148u);  // 0072C7B0 push 0x81D148
    c.ecx = c.esp + 0x18u;  // 0072C7B5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072C7BE);  // 0072C7B9 call 0x0011EB50
    Push(c, c.ecx);  // 0072C7BE push ecx
    W8(c.esp + 0x14Cu, uint8_t(0xDu));  // 0072C7BF mov byte ptr [esp+0x14C], 0x0D
    c.ecx = c.esp;  // 0072C7C7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C7C9 mov [esp+0x14], esp
    c.eax = c.esp + 0x18u;  // 0072C7CD lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072C7D1 push eax
    CallAt(c, 0x0011D5E0, 0x0072C7D7);  // 0072C7D2 call 0x0011D5E0
    Push(c, c.esi);  // 0072C7D7 push esi
    CallAt(c, R32(0x922B54u), 0x0072C7DE);  // 0072C7D8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0072C7DE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0072C7E1 lea ecx, [esp+0x14]
    W8(c.esp + 0x148u, uint8_t(0x6u));  // 0072C7E5 mov byte ptr [esp+0x148], 0x06
    CallAt(c, 0x0011D640, 0x0072C7F2);  // 0072C7ED call 0x0011D640
    Push(c, 0xCu);  // 0072C7F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C7FA);  // 0072C7F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072C7FA add esp, 0x04
    if (c.eax != 0) {  // 0072C7FF jz 0x0072C813
        W32(c.eax, 0x7F5BA0u);  // 0072C801 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EA3F0u);  // 0072C807 mov dword ptr [eax+0x04], 0x6EA3F0
        W32(c.eax + 0x8u, c.esi);  // 0072C80E mov [eax+0x08], esi
        goto loc_0072C815;  // 0072C811 jmp 0x0072C815
    }
    c.eax = 0u;  // 0072C813 xor eax, eax
loc_0072C815:
    Push(c, 0x0u);  // 0072C815 push 0x00
    Push(c, c.eax);  // 0072C817 push eax
    Push(c, c.esi);  // 0072C818 push esi
    Push(c, 0x0u);  // 0072C819 push 0x00
    Push(c, 0x0u);  // 0072C81B push 0x00
    Push(c, 0x0u);  // 0072C81D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072C825);  // 0072C81F call [0x0092216C]
    Push(c, 0x10u);  // 0072C825 push 0x10
    CallAt(c, R32(0x922928u), 0x0072C82D);  // 0072C827 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072C82D add esp, 0x1C
    if (c.eax != 0) {  // 0072C832 jz 0x0072C84D
        W32(c.eax, 0x7F4A1Cu);  // 0072C834 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 0072C83A mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 0072C841 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x578u);  // 0072C844 mov dword ptr [eax+0x0C], 0x578
        goto loc_0072C84F;  // 0072C84B jmp 0x0072C84F
    }
    c.eax = 0u;  // 0072C84D xor eax, eax
loc_0072C84F:
    Push(c, 0x0u);  // 0072C84F push 0x00
    Push(c, c.eax);  // 0072C851 push eax
    Push(c, c.esi);  // 0072C852 push esi
    Push(c, 0x0u);  // 0072C853 push 0x00
    Push(c, 0x0u);  // 0072C855 push 0x00
    Push(c, 0x0u);  // 0072C857 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072C85F);  // 0072C859 call [0x0092216C]
    Push(c, 0xCu);  // 0072C85F push 0x0C
    CallAt(c, R32(0x922928u), 0x0072C867);  // 0072C861 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072C867 add esp, 0x1C
    if (c.eax != 0) {  // 0072C86C jz 0x0072C880
        W32(c.eax, 0x7F5BA0u);  // 0072C86E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DDCF0u);  // 0072C874 mov dword ptr [eax+0x04], 0x6DDCF0
        W32(c.eax + 0x8u, c.esi);  // 0072C87B mov [eax+0x08], esi
        goto loc_0072C882;  // 0072C87E jmp 0x0072C882
    }
    c.eax = 0u;  // 0072C880 xor eax, eax
loc_0072C882:
    Push(c, 0x0u);  // 0072C882 push 0x00
    Push(c, c.eax);  // 0072C884 push eax
    Push(c, c.esi);  // 0072C885 push esi
    Push(c, 0x0u);  // 0072C886 push 0x00
    Push(c, 0x0u);  // 0072C888 push 0x00
    Push(c, 0x0u);  // 0072C88A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072C892);  // 0072C88C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072C892 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072C897 add esp, 0x18
    if (c.eax != 0) {  // 0072C89C jz 0x0072C8A3
        c.ecx = c.eax + 0x4u;  // 0072C89E lea ecx, [eax+0x04]
        goto loc_0072C8A5;  // 0072C8A1 jmp 0x0072C8A5
    }
    c.ecx = 0u;  // 0072C8A3 xor ecx, ecx
loc_0072C8A5:
    c.edi = R32(c.ecx);  // 0072C8A5 mov edi, [ecx]
    Push(c, 0x14u);  // 0072C8A7 push 0x14
    c.ebx = c.eax + 0xA60u;  // 0072C8A9 lea ebx, [eax+0xA60]
    CallAt(c, R32(0x922928u), 0x0072C8B5);  // 0072C8AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072C8B5 add esp, 0x04
    if (c.eax != 0) {  // 0072C8BA jz 0x0072C8D6
        W32(c.eax, 0x7F4A10u);  // 0072C8BC mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6F0FC0u);  // 0072C8C2 mov dword ptr [eax+0x04], 0x6F0FC0
        W32(c.eax + 0x8u, c.edi);  // 0072C8C9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0072C8CC mov [eax+0x0C], esi
        c.ecx = R32(c.ebx);  // 0072C8CF mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 0072C8D1 mov [eax+0x10], ecx
        goto loc_0072C8D8;  // 0072C8D4 jmp 0x0072C8D8
    }
    c.eax = 0u;  // 0072C8D6 xor eax, eax
loc_0072C8D8:
    Push(c, 0x0u);  // 0072C8D8 push 0x00
    Push(c, c.eax);  // 0072C8DA push eax
    Push(c, c.edi);  // 0072C8DB push edi
    Push(c, 0x0u);  // 0072C8DC push 0x00
    Push(c, 0x0u);  // 0072C8DE push 0x00
    Push(c, 0x0u);  // 0072C8E0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072C8E8);  // 0072C8E2 call [0x0092216C]
    Push(c, 0x81D03Cu);  // 0072C8E8 push 0x81D03C
    CallAt(c, R32(0x9222DCu), 0x0072C8F3);  // 0072C8ED call [0x009222DC]
    c.edi = R32(0x921FDCu);  // 0072C8F3 mov edi, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072C8F9 add esp, 0x1C
    c.edi = c.edi + 0x9B4u;  // 0072C8FC add edi, 0x9B4
    if (int32_t(c.eax) <= 0) goto loc_0072C930;  // 0072C904 jle 0x0072C930
    c.esi = 0x5u;  // 0072C906 mov esi, 0x05
    goto loc_0072C910;  // 0072C90B jmp 0x0072C910
loc_0072C910:
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_0072C953;  // 0072C913 jnz 0x0072C953
    Push(c, 0x3F800000u);  // 0072C915 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072C91F);  // 0072C91A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072C91F add esp, 0x04
    c.esi = c.esi - 1u;  // 0072C922 dec esi
    c.eax = 0u;  // 0072C923 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072C927 setnle al
    if (c.eax != 0) goto loc_0072C910;  // 0072C92C jnz 0x0072C910
    goto loc_0072C953;  // 0072C92E jmp 0x0072C953
loc_0072C930:
    c.esi = 0x1Eu;  // 0072C930 mov esi, 0x1E
loc_0072C935:
    if (uint32_t(R8(c.edi)) != 0x0u) goto loc_0072C953;  // 0072C938 jnz 0x0072C953
    Push(c, 0x3F800000u);  // 0072C93A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072C944);  // 0072C93F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072C944 add esp, 0x04
    c.esi = c.esi - 1u;  // 0072C947 dec esi
    c.eax = 0u;  // 0072C948 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072C94C setnle al
    if (c.eax != 0) goto loc_0072C935;  // 0072C951 jnz 0x0072C935
loc_0072C953:
    c.eax = R32(0x921FDCu);  // 0072C953 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072C95A jz 0x0072C961
        c.eax = c.eax + 0x4u;  // 0072C95C add eax, 0x04
        goto loc_0072C963;  // 0072C95F jmp 0x0072C963
    }
    c.eax = 0u;  // 0072C961 xor eax, eax
loc_0072C963:
    c.eax = R32(c.eax);  // 0072C963 mov eax, [eax]
    Push(c, 0x7B448ECAu);  // 0072C965 push 0x7B448ECA
    Push(c, c.eax);  // 0072C96A push eax
    CallAt(c, R32(0x9221A4u), 0x0072C971);  // 0072C96B call [0x009221A4]
    c.edx = R32(0x921FDCu);  // 0072C971 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072C977 add esp, 0x04
    c.ecx = c.esp;  // 0072C97A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C97C mov [esp+0x14], esp
    Push(c, 0x81D43Cu);  // 0072C980 push 0x81D43C
    W8(c.edx + 0x9C4u, uint8_t(0x1u));  // 0072C985 mov byte ptr [edx+0x9C4], 0x01
    CallAt(c, 0x0011EB50, 0x0072C991);  // 0072C98C call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0072C996);  // 0072C991 call 0x0013BFC0
    c.ecx = c.esp;  // 0072C996 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C998 mov [esp+0x14], esp
    Push(c, 0x81D428u);  // 0072C99C push 0x81D428
    CallAt(c, 0x0011EB50, 0x0072C9A6);  // 0072C9A1 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0072C9AB);  // 0072C9A6 call 0x0013BFC0
    c.eax = R32(0x921FDCu);  // 0072C9AB mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 0072C9B0 add esp, 0x04
    if (c.eax != 0) {  // 0072C9B5 jz 0x0072C9BC
        c.esi = c.eax + 0x4u;  // 0072C9B7 lea esi, [eax+0x04]
        goto loc_0072C9BE;  // 0072C9BA jmp 0x0072C9BE
    }
    c.esi = 0u;  // 0072C9BC xor esi, esi
loc_0072C9BE:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072C9BE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072C9C6 push ecx
    c.eax = c.esp;  // 0072C9C7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072C9C9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072C9CD push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072C9CE movss [eax], xmm0
    c.eax = c.esp;  // 0072C9D2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072C9D4 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072C9D8 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072C9D9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072C9DC mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072C9E0 mov eax, esp
    Push(c, c.ecx);  // 0072C9E2 push ecx
    c.ecx = c.esp;  // 0072C9E3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072C9E5 mov [esp+0x20], esp
    Push(c, 0x81D428u);  // 0072C9E9 push 0x81D428
    W32(c.eax, 0x1u);  // 0072C9EE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0072C9F9);  // 0072C9F4 call 0x0011EB50
    Push(c, c.ecx);  // 0072C9F9 push ecx
    c.ecx = c.esp;  // 0072C9FA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072C9FC mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CA00 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0xEu));  // 0072CA05 mov byte ptr [esp+0x160], 0x0E
    CallAt(c, 0x0011D5E0, 0x0072CA12);  // 0072CA0D call 0x0011D5E0
    Push(c, c.ecx);  // 0072CA12 push ecx
    c.ecx = R32(c.esi);  // 0072CA13 mov ecx, [esi]
    c.eax = c.esp;  // 0072CA15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CA17 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0072CA1B mov [eax], ecx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CA1D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CA2A);  // 0072CA25 call 0x006F5BD0
    c.esi = R32(0x921FDCu);  // 0072CA2A mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CA30 add esp, 0x18
    if (c.esi != 0) {  // 0072CA35 jz 0x0072CA3C
        c.esi = c.esi + 0x4u;  // 0072CA37 add esi, 0x04
        goto loc_0072CA3E;  // 0072CA3A jmp 0x0072CA3E
    }
    c.esi = 0u;  // 0072CA3C xor esi, esi
loc_0072CA3E:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072CA3E movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072CA46 push ecx
    c.eax = c.esp;  // 0072CA47 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072CA49 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072CA4D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072CA4E movss [eax], xmm0
    c.eax = c.esp;  // 0072CA52 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CA54 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072CA58 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072CA59 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072CA5C mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072CA60 mov eax, esp
    Push(c, c.ecx);  // 0072CA62 push ecx
    c.ecx = c.esp;  // 0072CA63 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072CA65 mov [esp+0x20], esp
    Push(c, 0x81D43Cu);  // 0072CA69 push 0x81D43C
    W32(c.eax, 0x3u);  // 0072CA6E mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0072CA79);  // 0072CA74 call 0x0011EB50
    Push(c, c.ecx);  // 0072CA79 push ecx
    c.ecx = c.esp;  // 0072CA7A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072CA7C mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CA80 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0xFu));  // 0072CA85 mov byte ptr [esp+0x160], 0x0F
    CallAt(c, 0x0011D5E0, 0x0072CA92);  // 0072CA8D call 0x0011D5E0
    c.edx = R32(c.esi);  // 0072CA92 mov edx, [esi]
    Push(c, c.ecx);  // 0072CA94 push ecx
    c.eax = c.esp;  // 0072CA95 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CA97 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0072CA9B mov [eax], edx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CA9D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CAAA);  // 0072CAA5 call 0x006F5BD0
    c.esi = R32(0x921FDCu);  // 0072CAAA mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CAB0 add esp, 0x18
    if (c.esi != 0) {  // 0072CAB5 jz 0x0072CABC
        c.esi = c.esi + 0x4u;  // 0072CAB7 add esi, 0x04
        goto loc_0072CABE;  // 0072CABA jmp 0x0072CABE
    }
    c.esi = 0u;  // 0072CABC xor esi, esi
loc_0072CABE:
    LoadSS(c, 0, R32(0x83EB20u));  // 0072CABE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0072CAC6 push ecx
    c.eax = c.esp;  // 0072CAC7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0072CAC9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0072CACD push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0072CACE movss [eax], xmm0
    c.eax = c.esp;  // 0072CAD2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CAD4 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0072CAD8 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0072CAD9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 0072CADC mov [esp+0x1C], esp
    c.eax = c.esp;  // 0072CAE0 mov eax, esp
    Push(c, c.ecx);  // 0072CAE2 push ecx
    c.ecx = c.esp;  // 0072CAE3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0072CAE5 mov [esp+0x20], esp
    Push(c, 0x81D450u);  // 0072CAE9 push 0x81D450
    W32(c.eax, 0x1u);  // 0072CAEE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0072CAF9);  // 0072CAF4 call 0x0011EB50
    Push(c, c.ecx);  // 0072CAF9 push ecx
    c.ecx = c.esp;  // 0072CAFA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072CAFC mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072CB00 push 0x922E90
    W8(c.esp + 0x160u, uint8_t(0x10u));  // 0072CB05 mov byte ptr [esp+0x160], 0x10
    CallAt(c, 0x0011D5E0, 0x0072CB12);  // 0072CB0D call 0x0011D5E0
    Push(c, c.ecx);  // 0072CB12 push ecx
    c.ecx = R32(c.esi);  // 0072CB13 mov ecx, [esi]
    c.eax = c.esp;  // 0072CB15 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072CB17 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0072CB1B mov [eax], ecx
    W8(c.esp + 0x160u, uint8_t(0x6u));  // 0072CB1D mov byte ptr [esp+0x160], 0x06
    CallAt(c, 0x006F5BD0, 0x0072CB2A);  // 0072CB25 call 0x006F5BD0
    c.eax = R32(0x921FDCu);  // 0072CB2A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072CB2F add esp, 0x18
    if (c.eax != 0) {  // 0072CB34 jz 0x0072CB3B
        c.eax = c.eax + 0x4u;  // 0072CB36 add eax, 0x04
        goto loc_0072CB3D;  // 0072CB39 jmp 0x0072CB3D
    }
    c.eax = 0u;  // 0072CB3B xor eax, eax
loc_0072CB3D:
    c.eax = R32(c.eax);  // 0072CB3D mov eax, [eax]
    Push(c, 0x9991D500u);  // 0072CB3F push 0x9991D500
    Push(c, c.eax);  // 0072CB44 push eax
    CallAt(c, R32(0x9221A4u), 0x0072CB4B);  // 0072CB45 call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 0072CB4B mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x970u)));  // 0072CB51 mov al, byte ptr [ecx+0x970]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0072CB57 mov dl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x8u;  // 0072CB5D add esp, 0x08
    if ((c.eax & 0xFF) != (c.edx & 0xFF)) {  // 0072CB62 jz 0x0072CB68
        if ((c.eax & 0xFF) != 0) goto loc_0072CB87;  // 0072CB66 jnz 0x0072CB87
    }
    c.edx = R32(c.ecx + 0x4u);  // 0072CB68 mov edx, [ecx+0x04]
    Push(c, 0x81AF4Cu);  // 0072CB6B push 0x81AF4C
    Push(c, c.ecx);  // 0072CB70 push ecx
    c.eax = c.esp;  // 0072CB71 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0072CB73 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0072CB77 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0072CB7E);  // 0072CB79 call 0x0011E750
    c.ecx = R32(0x921FDCu);  // 0072CB7E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072CB84 add esp, 0x08
loc_0072CB87:
    if (c.ecx != 0) {  // 0072CB89 jz 0x0072CB90
        c.eax = c.ecx + 0x4u;  // 0072CB8B lea eax, [ecx+0x04]
        goto loc_0072CB92;  // 0072CB8E jmp 0x0072CB92
    }
    c.eax = 0u;  // 0072CB90 xor eax, eax
loc_0072CB92:
    c.esi = R32(c.eax);  // 0072CB92 mov esi, [eax]
    Push(c, 0xCu);  // 0072CB94 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072CB9C);  // 0072CB96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072CB9C add esp, 0x04
    if (c.eax != 0) {  // 0072CBA1 jz 0x0072CBB5
        W32(c.eax, 0x7F5BA0u);  // 0072CBA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72BF10u);  // 0072CBA9 mov dword ptr [eax+0x04], 0x72BF10
        W32(c.eax + 0x8u, c.esi);  // 0072CBB0 mov [eax+0x08], esi
        goto loc_0072CBB7;  // 0072CBB3 jmp 0x0072CBB7
    }
    c.eax = 0u;  // 0072CBB5 xor eax, eax
loc_0072CBB7:
    Push(c, 0x0u);  // 0072CBB7 push 0x00
    Push(c, c.eax);  // 0072CBB9 push eax
    Push(c, c.esi);  // 0072CBBA push esi
    Push(c, 0x0u);  // 0072CBBB push 0x00
    Push(c, 0x0u);  // 0072CBBD push 0x00
    Push(c, 0x0u);  // 0072CBBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072CBC7);  // 0072CBC1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072CBC7 add esp, 0x18
    c.ecx = c.esp + 0x60u;  // 0072CBCA lea ecx, [esp+0x60]
    W8(c.esp + 0x148u, uint8_t(0x1u));  // 0072CBCE mov byte ptr [esp+0x148], 0x01
    CallAt(c, 0x0052B970, 0x0072CBDB);  // 0072CBD6 call 0x0052B970
    c.ecx = c.esp + 0x2Cu;  // 0072CBDB lea ecx, [esp+0x2C]
    W8(c.esp + 0x148u, uint8_t(0x0u));  // 0072CBDF mov byte ptr [esp+0x148], 0x00
    CallAt(c, 0x0011D640, 0x0072CBEC);  // 0072CBE7 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0072CBEC lea ecx, [esp+0x28]
    W32(c.esp + 0x148u, 0xFFFFFFFFu);  // 0072CBF0 mov dword ptr [esp+0x148], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072CC00);  // 0072CBFB call 0x0011D640
    c.ecx = R32(c.esp + 0x140u);  // 0072CC00 mov ecx, [esp+0x140]
    c.edi = Pop(c);  // 0072CC07 pop edi
    c.esi = Pop(c);  // 0072CC08 pop esi
    c.ebp = Pop(c);  // 0072CC09 pop ebp
    W32(c.fs_base, c.ecx);  // 0072CC0A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072CC11 pop ebx
    c.esp = c.esp + 0x13Cu;  // 0072CC12 add esp, 0x13C
    return Ret(c);  // 0072CC18 ret
}

// BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find_active (00730456): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_vec_f_str_f_MONS1_73C010, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "event5_chain3"), Scr_StartThread_ent_vec_f_str_MONS1, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("event5_axis_group2"), Scr_StartThread_ent_vec_f_str_MONS1_73C0A0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetCvarInt ("quick_mill"), Scr_Wait (2 times), Mission_Call13BE00_Level ("event5_axis_group2"), 0x6F5BD0 ("event5_axis_group2"), the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("MON_E05L13_HAW_LetsMove"), the script interface's Scr_QueueNotify, the script interface's GScr_SaveCheckpoint ("chk_mill_mortars"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0x5D927CA7, 0x3F000000, 0x2F25C88A, 0x40000000, 0x3F800000, 0xBC19E113, 0xFFFFFFFF); sets to 1 the bytes +0x3B, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Event5TruckReturn, BroLvl_mons1_DelaneySpot, BroScr_SpawnerGroupManagerCall, BroLvl_mons1_Event5Battle2P47Flybys, BroLvl_mons1_Event5Battle2StrafeTrucks, BroLvl_mons1_Event5MortarRun; in an SEH frame, its script strings released
void BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find_active(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00730456 lea esp, [esp]
    c.ecx = c.ecx;  // 0073045D lea ecx, [ecx]
loc_00730460:
    c.ecx = R32(0x921FDCu);  // 00730460 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 00730466 mov eax, [ecx+0xA78]
    Push(c, c.eax);  // 0073046C push eax
    CallAt(c, 0x0011DB20, 0x00730472);  // 0073046D call 0x0011DB20
    c.esi = c.eax;  // 00730472 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00730474 add esp, 0x04
    if (c.esi == c.ebp) {  // 00730479 jnz 0x00730480
        c.esi = 0x922E94u;  // 0073047B mov esi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 00730480 push 0x5D927CA7
    c.ecx = c.esi;  // 00730485 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0073048C);  // 00730487 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0073048E jnz 0x007304A2
        c.eax = R32(0x922EC0u);  // 00730490 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00730495 push eax
        Push(c, 0x5D927CA7u);  // 00730496 push 0x5D927CA7
        c.ecx = c.esi;  // 0073049B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x007304A2);  // 0073049D call 0x0011EA10
    }
    if (R32(c.eax) != 0x3u) {  // 007304A5 jz 0x007304B6
        Push(c, 0x3F000000u);  // 007304A7 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x007304B1);  // 007304AC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007304B1 add esp, 0x04
        goto loc_00730460;  // 007304B4 jmp 0x00730460
    }
    c.edx = R32(0x921FDCu);  // 007304B6 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 007304BC mov esi, [edx+0xA78]
    Push(c, 0xCu);  // 007304C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007304CA);  // 007304C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007304CA add esp, 0x04
    if (c.eax != c.ebp) {  // 007304CF jz 0x007304E3
        W32(c.eax, 0x7F5BA0u);  // 007304D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5A70u);  // 007304D7 mov dword ptr [eax+0x04], 0x6E5A70
        W32(c.eax + 0x8u, c.esi);  // 007304DE mov [eax+0x08], esi
        goto loc_007304E5;  // 007304E1 jmp 0x007304E5
    }
    c.eax = 0u;  // 007304E3 xor eax, eax
loc_007304E5:
    Push(c, c.ebp);  // 007304E5 push ebp
    Push(c, c.eax);  // 007304E6 push eax
    Push(c, c.esi);  // 007304E7 push esi
    Push(c, c.ebp);  // 007304E8 push ebp
    Push(c, c.ebp);  // 007304E9 push ebp
    Push(c, c.ebp);  // 007304EA push ebp
    CallAt(c, R32(0x92216Cu), 0x007304F1);  // 007304EB call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007304F1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007304F6 add esp, 0x18
    if (c.eax != c.ebp) {  // 007304FB jz 0x00730502
        c.ecx = c.eax + 0x4u;  // 007304FD lea ecx, [eax+0x04]
        goto loc_00730504;  // 00730500 jmp 0x00730504
    }
    c.ecx = 0u;  // 00730502 xor ecx, ecx
loc_00730504:
    LoadSS(c, 0, R32(0x83EAF8u));  // 00730504 movss xmm0, dword ptr [0x0083EAF8]
    c.edx = c.esp + 0x20u;  // 0073050C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730510 push edx
    c.edx = c.esp + 0x20u;  // 00730511 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730515 push edx
    c.edx = c.esp + 0x1Bu;  // 00730516 lea edx, [esp+0x1B]
    Push(c, c.edx);  // 0073051A push edx
    c.eax = c.eax + 0xA64u;  // 0073051B add eax, 0xA64
    Push(c, c.eax);  // 00730520 push eax
    Push(c, c.ecx);  // 00730521 push ecx
    c.ecx = R32(c.ecx);  // 00730522 mov ecx, [ecx]
    c.eax = c.esp;  // 00730524 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00730526 mov [esp+0x38], esp
    Push(c, 0x6ED8D0u);  // 0073052A push 0x6ED8D0
    Push(c, c.ebp);  // 0073052F push ebp
    Push(c, c.ebp);  // 00730530 push ebp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00730531 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00730537 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebp);  // 0073053F push ebp
    Push(c, c.ebp);  // 00730540 push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00730541 movss [esp+0x44], xmm0
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 00730547 mov byte ptr [esp+0x3B], 0x01
    W32(c.eax, c.ecx);  // 0073054C mov [eax], ecx
    CallAt(c, 0x0073C010, 0x00730553);  // 0073054E call 0x0073C010
    c.edx = R32(0x921FDCu);  // 00730553 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0xA78u);  // 00730559 mov esi, [edx+0xA78]
    Push(c, 0x10u);  // 0073055F push 0x10
    CallAt(c, R32(0x922928u), 0x00730567);  // 00730561 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00730567 add esp, 0x2C
    ua = c.eax; ub = c.ebp;
    c.edi = 0x6EE910u;  // 0073056C mov edi, 0x6EE910
    if (ua != ub) {  // 00730571 jz 0x00730588
        W32(c.eax, 0x7F4B00u);  // 00730573 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 00730579 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0073057C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x57D972BEu);  // 0073057F mov dword ptr [eax+0x0C], 0x57D972BE
        goto loc_0073058A;  // 00730586 jmp 0x0073058A
    }
    c.eax = 0u;  // 00730588 xor eax, eax
loc_0073058A:
    Push(c, c.ebp);  // 0073058A push ebp
    Push(c, c.eax);  // 0073058B push eax
    Push(c, c.esi);  // 0073058C push esi
    Push(c, c.ebp);  // 0073058D push ebp
    Push(c, c.ebp);  // 0073058E push ebp
    Push(c, c.ebp);  // 0073058F push ebp
    CallAt(c, R32(0x92216Cu), 0x00730596);  // 00730590 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00730596 add esp, 0x18
    Push(c, 0x83AECCu);  // 00730599 push 0x83AECC
    c.ecx = c.esp + 0x20u;  // 0073059E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007305A7);  // 007305A2 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 007305A7 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 007305AC mov ecx, [eax+0xA78]
    Push(c, c.ecx);  // 007305B2 push ecx
    c.edx = c.esp + 0x44u;  // 007305B3 lea edx, [esp+0x44]
    Push(c, c.edx);  // 007305B7 push edx
    W8(c.esp + 0x68u, uint8_t(0xFu));  // 007305B8 mov byte ptr [esp+0x68], 0x0F
    CallAt(c, R32(0x922B20u), 0x007305C3);  // 007305BD call [0x00922B20]
    c.ecx = R32(c.eax);  // 007305C3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007305C5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007305C8 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 007305CB mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 007305CF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007305D3 push ecx
    W32(c.esp + 0x44u, c.edx);  // 007305D4 mov [esp+0x44], edx
    Push(c, 0x2F25C88Au);  // 007305D8 push 0x2F25C88A
    c.edx = c.esp + 0x2Cu;  // 007305DD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007305E1 push edx
    Push(c, 0xFu);  // 007305E2 push 0x0F
    W32(c.esp + 0x54u, c.eax);  // 007305E4 mov [esp+0x54], eax
    CallAt(c, R32(0x9222B4u), 0x007305EE);  // 007305E8 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 007305EE add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 007305F1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 007305F5 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x007305FE);  // 007305F9 call 0x0011D640
    Push(c, 0xFu);  // 007305FE push 0x0F
    CallAt(c, R32(0x9222D0u), 0x00730606);  // 00730600 call [0x009222D0]
    Push(c, 0x40000000u);  // 00730606 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00730610);  // 0073060B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00730610 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00730615 add esp, 0x08
    if (c.eax != c.ebp) {  // 0073061A jz 0x00730621
        c.eax = c.eax + 0x4u;  // 0073061C add eax, 0x04
        goto loc_00730623;  // 0073061F jmp 0x00730623
    }
    c.eax = 0u;  // 00730621 xor eax, eax
loc_00730623:
    c.esi = R32(c.eax);  // 00730623 mov esi, [eax]
    Push(c, 0xCu);  // 00730625 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073062D);  // 00730627 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073062D add esp, 0x04
    if (c.eax != c.ebp) {  // 00730632 jz 0x00730646
        W32(c.eax, 0x7F5BA0u);  // 00730634 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DC130u);  // 0073063A mov dword ptr [eax+0x04], 0x6DC130
        W32(c.eax + 0x8u, c.esi);  // 00730641 mov [eax+0x08], esi
        goto loc_00730648;  // 00730644 jmp 0x00730648
    }
    c.eax = 0u;  // 00730646 xor eax, eax
loc_00730648:
    Push(c, c.ebp);  // 00730648 push ebp
    Push(c, c.eax);  // 00730649 push eax
    Push(c, c.esi);  // 0073064A push esi
    Push(c, c.ebp);  // 0073064B push ebp
    Push(c, c.ebp);  // 0073064C push ebp
    Push(c, c.ebp);  // 0073064D push ebp
    CallAt(c, R32(0x92216Cu), 0x00730654);  // 0073064E call [0x0092216C]
    Push(c, 0x40000000u);  // 00730654 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0073065E);  // 00730659 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0073065E mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x858u);  // 00730663 mov esi, [eax+0x858]
    Push(c, 0x10u);  // 00730669 push 0x10
    CallAt(c, R32(0x922928u), 0x00730671);  // 0073066B call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00730671 add esp, 0x20
    if (c.eax != c.ebp) {  // 00730676 jz 0x0073068D
        W32(c.eax, 0x7F4B00u);  // 00730678 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, c.edi);  // 0073067E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00730681 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xFA4F77A1u);  // 00730684 mov dword ptr [eax+0x0C], 0xFA4F77A1
        goto loc_0073068F;  // 0073068B jmp 0x0073068F
    }
    c.eax = 0u;  // 0073068D xor eax, eax
loc_0073068F:
    Push(c, c.ebp);  // 0073068F push ebp
    Push(c, c.eax);  // 00730690 push eax
    Push(c, c.esi);  // 00730691 push esi
    Push(c, c.ebp);  // 00730692 push ebp
    Push(c, c.ebp);  // 00730693 push ebp
    Push(c, c.ebp);  // 00730694 push ebp
    CallAt(c, R32(0x92216Cu), 0x0073069B);  // 00730695 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0073069B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007306A0 add esp, 0x18
    if (c.eax != c.ebp) {  // 007306A5 jz 0x007306AC
        c.eax = c.eax + 0x4u;  // 007306A7 add eax, 0x04
        goto loc_007306AE;  // 007306AA jmp 0x007306AE
    }
    c.eax = 0u;  // 007306AC xor eax, eax
loc_007306AE:
    c.esi = R32(c.eax);  // 007306AE mov esi, [eax]
    Push(c, 0x14u);  // 007306B0 push 0x14
    CallAt(c, R32(0x922928u), 0x007306B8);  // 007306B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007306B8 add esp, 0x04
    if (c.eax != c.ebp) {  // 007306BD jz 0x007306DE
        W32(c.eax, 0x8023C8u);  // 007306BF mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 007306C5 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 007306CC mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 007306CF mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007306D5 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 007306D8 mov byte ptr [eax+0x10], 0x01
        goto loc_007306E0;  // 007306DC jmp 0x007306E0
    }
    c.eax = 0u;  // 007306DE xor eax, eax
loc_007306E0:
    Push(c, c.ebp);  // 007306E0 push ebp
    Push(c, c.eax);  // 007306E1 push eax
    Push(c, c.esi);  // 007306E2 push esi
    Push(c, c.ebp);  // 007306E3 push ebp
    Push(c, c.ebp);  // 007306E4 push ebp
    Push(c, c.ebp);  // 007306E5 push ebp
    CallAt(c, R32(0x92216Cu), 0x007306EC);  // 007306E6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007306EC add esp, 0x18
    Push(c, 0x82DDA8u);  // 007306EF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 007306F4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007306FD);  // 007306F8 call 0x0011EB50
    Push(c, 0x81D6A0u);  // 007306FD push 0x81D6A0
    c.ecx = c.esp + 0x20u;  // 00730702 lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 00730706 mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011EB50, 0x00730710);  // 0073070B call 0x0011EB50
    Push(c, c.ebp);  // 00730710 push ebp
    Push(c, c.ebp);  // 00730711 push ebp
    c.edx = c.esp + 0x20u;  // 00730712 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730716 push edx
    c.eax = c.esp + 0x28u;  // 00730717 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0073071B push eax
    W8(c.esp + 0x70u, uint8_t(0x11u));  // 0073071C mov byte ptr [esp+0x70], 0x11
    CallAt(c, R32(0x9221CCu), 0x00730727);  // 00730721 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00730727 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0073072D mov [esp+0x20], eax
    if (ua == ub) {  // 00730731 jnz 0x00730737
        W32(c.esp + 0x20u, c.ebp);  // 00730733 mov [esp+0x20], ebp
    }
    c.ecx = c.esp + 0x1Cu;  // 00730737 lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t(0x10u));  // 0073073B mov byte ptr [esp+0x60], 0x10
    CallAt(c, 0x0011D640, 0x00730745);  // 00730740 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00730745 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00730749 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00730752);  // 0073074D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00730752 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00730759 jz 0x00730760
        c.ecx = c.eax + 0x4u;  // 0073075B lea ecx, [eax+0x04]
        goto loc_00730762;  // 0073075E jmp 0x00730762
    }
    c.ecx = 0u;  // 00730760 xor ecx, ecx
loc_00730762:
    c.edx = c.esp + 0x20u;  // 00730762 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730766 push edx
    Push(c, 0x921FFCu);  // 00730767 push 0x921FFC
    c.eax = c.eax + 0xA64u;  // 0073076C add eax, 0xA64
    Push(c, c.eax);  // 00730771 push eax
    Push(c, c.ecx);  // 00730772 push ecx
    c.ecx = R32(c.ecx);  // 00730773 mov ecx, [ecx]
    c.eax = c.esp;  // 00730775 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00730777 mov [esp+0x34], esp
    Push(c, 0x6EB2C0u);  // 0073077B push 0x6EB2C0
    Push(c, c.ebp);  // 00730780 push ebp
    Push(c, c.ebp);  // 00730781 push ebp
    Push(c, c.ebp);  // 00730782 push ebp
    Push(c, c.ebp);  // 00730783 push ebp
    W32(c.eax, c.ecx);  // 00730784 mov [eax], ecx
    CallAt(c, 0x0073BEF0, 0x0073078B);  // 00730786 call 0x0073BEF0
    c.ecx = R32(0x921FDCu);  // 0073078B mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 00730791 add esp, 0x24
    if (c.ecx != c.ebp) {  // 00730796 jz 0x0073079D
        c.ecx = c.ecx + 0x4u;  // 00730798 add ecx, 0x04
        goto loc_0073079F;  // 0073079B jmp 0x0073079F
    }
    c.ecx = 0u;  // 0073079D xor ecx, ecx
loc_0073079F:
    c.edx = R32(c.ecx);  // 0073079F mov edx, [ecx]
    c.eax = 0x2649DFBFu;  // 007307A1 mov eax, 0x2649DFBF
    Push(c, c.eax);  // 007307A6 push eax
    Push(c, c.ecx);  // 007307A7 push ecx
    c.eax = c.esp;  // 007307A8 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007307AA mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 007307AE mov [eax], edx
    CallAt(c, 0x0011E570, 0x007307B5);  // 007307B0 call 0x0011E570
    c.esi = R32(0x921FDCu);  // 007307B5 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007307BB add esp, 0x08
    if (c.esi != c.ebp) {  // 007307C0 jz 0x007307C7
        c.esi = c.esi + 0x4u;  // 007307C2 add esi, 0x04
        goto loc_007307C9;  // 007307C5 jmp 0x007307C9
    }
    c.esi = 0u;  // 007307C7 xor esi, esi
loc_007307C9:
    Push(c, 0x81D68Cu);  // 007307C9 push 0x81D68C
    c.ecx = c.esp + 0x24u;  // 007307CE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x007307D7);  // 007307D2 call 0x0011EB50
    Push(c, c.eax);  // 007307D7 push eax
    Push(c, c.ecx);  // 007307D8 push ecx
    c.ecx = R32(c.esi);  // 007307D9 mov ecx, [esi]
    c.eax = c.esp;  // 007307DB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007307DD mov [esp+0x2C], esp
    Push(c, 0x1592D0u);  // 007307E1 push 0x1592D0
    Push(c, c.ebp);  // 007307E6 push ebp
    Push(c, c.ebp);  // 007307E7 push ebp
    Push(c, c.ebp);  // 007307E8 push ebp
    Push(c, c.ebp);  // 007307E9 push ebp
    W8(c.esp + 0x7Cu, uint8_t(0x12u));  // 007307EA mov byte ptr [esp+0x7C], 0x12
    W32(c.eax, c.ecx);  // 007307EF mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x007307F6);  // 007307F1 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 007307F6 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 007307F9 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 007307FD mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00730806);  // 00730801 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00730806 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0073080D jz 0x00730814
        c.ecx = c.eax + 0x4u;  // 0073080F lea ecx, [eax+0x04]
        goto loc_00730816;  // 00730812 jmp 0x00730816
    }
    c.ecx = 0u;  // 00730814 xor ecx, ecx
loc_00730816:
    LoadSS(c, 0, R32(0x83EB20u));  // 00730816 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x20u;  // 0073081E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730822 push edx
    c.edx = c.esp + 0x17u;  // 00730823 lea edx, [esp+0x17]
    Push(c, c.edx);  // 00730827 push edx
    c.eax = c.eax + 0xA64u;  // 00730828 add eax, 0xA64
    Push(c, c.eax);  // 0073082D push eax
    Push(c, c.ecx);  // 0073082E push ecx
    c.ecx = R32(c.ecx);  // 0073082F mov ecx, [ecx]
    c.eax = c.esp;  // 00730831 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00730833 mov [esp+0x34], esp
    Push(c, 0x6EDA80u);  // 00730837 push 0x6EDA80
    Push(c, c.ebp);  // 0073083C push ebp
    Push(c, c.ebp);  // 0073083D push ebp
    Push(c, c.ebp);  // 0073083E push ebp
    Push(c, c.ebp);  // 0073083F push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00730840 movss [esp+0x44], xmm0
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 00730846 mov byte ptr [esp+0x37], 0x00
    W32(c.eax, c.ecx);  // 0073084B mov [eax], ecx
    CallAt(c, 0x0073C0A0, 0x00730852);  // 0073084D call 0x0073C0A0
    c.edx = R32(0x921FDCu);  // 00730852 mov edx, [0x00921FDC]
    LoadSS(c, 0, R32(0x83EB20u));  // 00730858 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.edx + 0xA78u);  // 00730860 mov esi, [edx+0xA78]
    Push(c, 0x14u);  // 00730866 push 0x14
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00730868 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922928u), 0x00730874);  // 0073086E call [0x00922928]
    c.esp = c.esp + 0x28u;  // 00730874 add esp, 0x28
    if (c.eax != c.ebp) {  // 00730879 jz 0x00730898
        c.ecx = R32(c.esp + 0x20u);  // 0073087B mov ecx, [esp+0x20]
        W32(c.eax, 0x7F8FA0u);  // 0073087F mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6DF730u);  // 00730885 mov dword ptr [eax+0x04], 0x6DF730
        W32(c.eax + 0x8u, c.esi);  // 0073088C mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0073088F mov byte ptr [eax+0x0C], 0x00
        W32(c.eax + 0x10u, c.ecx);  // 00730893 mov [eax+0x10], ecx
        goto loc_0073089A;  // 00730896 jmp 0x0073089A
    }
    c.eax = 0u;  // 00730898 xor eax, eax
loc_0073089A:
    Push(c, c.ebp);  // 0073089A push ebp
    Push(c, c.eax);  // 0073089B push eax
    Push(c, c.esi);  // 0073089C push esi
    Push(c, c.ebp);  // 0073089D push ebp
    Push(c, c.ebp);  // 0073089E push ebp
    Push(c, c.ebp);  // 0073089F push ebp
    CallAt(c, R32(0x92216Cu), 0x007308A6);  // 007308A0 call [0x0092216C]
    Push(c, 0x3F800000u);  // 007308A6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007308B0);  // 007308AB call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 007308B0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007308B5 add esp, 0x1C
    if (c.eax != c.ebp) {  // 007308BA jz 0x007308C1
        c.eax = c.eax + 0x4u;  // 007308BC add eax, 0x04
        goto loc_007308C3;  // 007308BF jmp 0x007308C3
    }
    c.eax = 0u;  // 007308C1 xor eax, eax
loc_007308C3:
    c.esi = R32(c.eax);  // 007308C3 mov esi, [eax]
    Push(c, 0xCu);  // 007308C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x007308CD);  // 007308C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007308CD add esp, 0x04
    if (c.eax != c.ebp) {  // 007308D2 jz 0x007308E6
        W32(c.eax, 0x7F5BA0u);  // 007308D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DBDB0u);  // 007308DA mov dword ptr [eax+0x04], 0x6DBDB0
        W32(c.eax + 0x8u, c.esi);  // 007308E1 mov [eax+0x08], esi
        goto loc_007308E8;  // 007308E4 jmp 0x007308E8
    }
    c.eax = 0u;  // 007308E6 xor eax, eax
loc_007308E8:
    Push(c, c.ebp);  // 007308E8 push ebp
    Push(c, c.eax);  // 007308E9 push eax
    Push(c, c.esi);  // 007308EA push esi
    Push(c, c.ebp);  // 007308EB push ebp
    Push(c, c.ebp);  // 007308EC push ebp
    Push(c, c.ebp);  // 007308ED push ebp
    CallAt(c, R32(0x92216Cu), 0x007308F4);  // 007308EE call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007308F4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007308F9 add esp, 0x18
    if (c.eax != c.ebp) {  // 007308FE jz 0x00730905
        c.eax = c.eax + 0x4u;  // 00730900 add eax, 0x04
        goto loc_00730907;  // 00730903 jmp 0x00730907
    }
    c.eax = 0u;  // 00730905 xor eax, eax
loc_00730907:
    c.esi = R32(c.eax);  // 00730907 mov esi, [eax]
    Push(c, 0xCu);  // 00730909 push 0x0C
    CallAt(c, R32(0x922928u), 0x00730911);  // 0073090B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00730911 add esp, 0x04
    if (c.eax != c.ebp) {  // 00730916 jz 0x0073092A
        W32(c.eax, 0x7F5BA0u);  // 00730918 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E31C0u);  // 0073091E mov dword ptr [eax+0x04], 0x6E31C0
        W32(c.eax + 0x8u, c.esi);  // 00730925 mov [eax+0x08], esi
        goto loc_0073092C;  // 00730928 jmp 0x0073092C
    }
    c.eax = 0u;  // 0073092A xor eax, eax
loc_0073092C:
    Push(c, c.ebp);  // 0073092C push ebp
    Push(c, c.eax);  // 0073092D push eax
    Push(c, c.esi);  // 0073092E push esi
    Push(c, c.ebp);  // 0073092F push ebp
    Push(c, c.ebp);  // 00730930 push ebp
    Push(c, c.ebp);  // 00730931 push ebp
    CallAt(c, R32(0x92216Cu), 0x00730938);  // 00730932 call [0x0092216C]
    Push(c, 0x81D03Cu);  // 00730938 push 0x81D03C
    CallAt(c, R32(0x9222DCu), 0x00730943);  // 0073093D call [0x009222DC]
    c.esp = c.esp + 0x1Cu;  // 00730943 add esp, 0x1C
    if (int32_t(c.eax) <= 0) goto loc_0073096B;  // 00730948 jle 0x0073096B
    c.esi = 0x5u;  // 0073094A mov esi, 0x05
loc_00730950:
    Push(c, 0x3F800000u);  // 00730950 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0073095A);  // 00730955 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073095A add esp, 0x04
    c.esi = c.esi - 1u;  // 0073095D dec esi
    c.eax = 0u;  // 0073095E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebp)) ? 1u : 0u);  // 00730962 setnle al
    if (c.eax != c.ebp) goto loc_00730950;  // 00730967 jnz 0x00730950
    goto loc_00730989;  // 00730969 jmp 0x00730989
loc_0073096B:
    c.esi = 0x1Eu;  // 0073096B mov esi, 0x1E
loc_00730970:
    Push(c, 0x3F800000u);  // 00730970 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0073097A);  // 00730975 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0073097A add esp, 0x04
    c.esi = c.esi - 1u;  // 0073097D dec esi
    c.eax = 0u;  // 0073097E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ebp)) ? 1u : 0u);  // 00730982 setnle al
    if (c.eax != c.ebp) goto loc_00730970;  // 00730987 jnz 0x00730970
loc_00730989:
    Push(c, c.ecx);  // 00730989 push ecx
    c.ecx = c.esp;  // 0073098A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0073098C mov [esp+0x28], esp
    Push(c, 0x81D68Cu);  // 00730990 push 0x81D68C
    CallAt(c, 0x0011EB50, 0x0073099A);  // 00730995 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0073099F);  // 0073099A call 0x0013BFC0
    c.esi = R32(0x921FDCu);  // 0073099F mov esi, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 007309A5 add esp, 0x04
    if (c.esi != c.ebp) {  // 007309AA jz 0x007309B1
        c.esi = c.esi + 0x4u;  // 007309AC add esi, 0x04
        goto loc_007309B3;  // 007309AF jmp 0x007309B3
    }
    c.esi = 0u;  // 007309B1 xor esi, esi
loc_007309B3:
    LoadSS(c, 0, R32(0x83EB5Cu));  // 007309B3 movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ecx);  // 007309BB push ecx
    c.eax = c.esp;  // 007309BC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007309BE mov [esp+0x28], esp
    Push(c, c.ecx);  // 007309C2 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007309C3 movss [eax], xmm0
    c.eax = c.esp;  // 007309C7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007309C9 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 007309CD mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 007309D0 mov edx, [0x00922EBC]
    Push(c, c.edx);  // 007309D6 push edx
    Push(c, c.ecx);  // 007309D7 push ecx
    c.ecx = c.esp;  // 007309D8 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 007309DA mov [esp+0x34], esp
    Push(c, 0x81D68Cu);  // 007309DE push 0x81D68C
    CallAt(c, 0x0011EB50, 0x007309E8);  // 007309E3 call 0x0011EB50
    Push(c, c.ecx);  // 007309E8 push ecx
    c.ecx = c.esp;  // 007309E9 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 007309EB mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 007309EF push 0x922E90
    W8(c.esp + 0x78u, uint8_t(0x13u));  // 007309F4 mov byte ptr [esp+0x78], 0x13
    CallAt(c, 0x0011D5E0, 0x007309FE);  // 007309F9 call 0x0011D5E0
    Push(c, c.ecx);  // 007309FE push ecx
    c.ecx = R32(c.esi);  // 007309FF mov ecx, [esi]
    c.eax = c.esp;  // 00730A01 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00730A03 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00730A07 mov [eax], ecx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00730A09 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x006F5BD0, 0x00730A12);  // 00730A0D call 0x006F5BD0
    c.esp = c.esp + 0x18u;  // 00730A12 add esp, 0x18
    Push(c, 0x83AE34u);  // 00730A15 push 0x83AE34
    c.ecx = c.esp + 0x24u;  // 00730A1A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00730A23);  // 00730A1E call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00730A23 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00730A27 push edx
    Push(c, 0xFu);  // 00730A28 push 0x0F
    W8(c.esp + 0x68u, uint8_t(0x14u));  // 00730A2A mov byte ptr [esp+0x68], 0x14
    CallAt(c, R32(0x9222BCu), 0x00730A35);  // 00730A2F call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00730A35 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00730A38 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00730A3C mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00730A45);  // 00730A40 call 0x0011D640
    Push(c, 0x3u);  // 00730A45 push 0x03
    CallAt(c, R32(0x9222D0u), 0x00730A4D);  // 00730A47 call [0x009222D0]
    Push(c, 0xFu);  // 00730A4D push 0x0F
    CallAt(c, R32(0x9222B8u), 0x00730A55);  // 00730A4F call [0x009222B8]
    c.eax = R32(0x921FDCu);  // 00730A55 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00730A5A add esp, 0x08
    if (c.eax != c.ebp) {  // 00730A5F jz 0x00730A66
        c.eax = c.eax + 0x4u;  // 00730A61 add eax, 0x04
        goto loc_00730A68;  // 00730A64 jmp 0x00730A68
    }
    c.eax = 0u;  // 00730A66 xor eax, eax
loc_00730A68:
    c.esi = R32(c.eax);  // 00730A68 mov esi, [eax]
    Push(c, 0xCu);  // 00730A6A push 0x0C
    CallAt(c, R32(0x922928u), 0x00730A72);  // 00730A6C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00730A72 add esp, 0x04
    if (c.eax != c.ebp) {  // 00730A77 jz 0x00730A8B
        W32(c.eax, 0x7F5BA0u);  // 00730A79 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E7AE0u);  // 00730A7F mov dword ptr [eax+0x04], 0x6E7AE0
        W32(c.eax + 0x8u, c.esi);  // 00730A86 mov [eax+0x08], esi
        goto loc_00730A8D;  // 00730A89 jmp 0x00730A8D
    }
    c.eax = 0u;  // 00730A8B xor eax, eax
loc_00730A8D:
    Push(c, c.ebp);  // 00730A8D push ebp
    Push(c, c.eax);  // 00730A8E push eax
    Push(c, c.esi);  // 00730A8F push esi
    Push(c, c.ebp);  // 00730A90 push ebp
    Push(c, c.ebp);  // 00730A91 push ebp
    Push(c, c.ebp);  // 00730A92 push ebp
    CallAt(c, R32(0x92216Cu), 0x00730A99);  // 00730A93 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00730A99 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00730A9F add esp, 0x18
    if (c.ecx != c.ebp) {  // 00730AA4 jz 0x00730AAB
        c.ecx = c.ecx + 0x4u;  // 00730AA6 add ecx, 0x04
        goto loc_00730AAD;  // 00730AA9 jmp 0x00730AAD
    }
    c.ecx = 0u;  // 00730AAB xor ecx, ecx
loc_00730AAD:
    c.eax = 0x27F1E6A9u;  // 00730AAD mov eax, 0x27F1E6A9
    Push(c, c.eax);  // 00730AB2 push eax
    Push(c, c.ecx);  // 00730AB3 push ecx
    c.ecx = R32(c.ecx);  // 00730AB4 mov ecx, [ecx]
    c.eax = c.esp;  // 00730AB6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00730AB8 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00730ABC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00730AC3);  // 00730ABE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00730AC3 add esp, 0x08
    Push(c, 0x81D674u);  // 00730AC6 push 0x81D674
    c.ecx = c.esp + 0x24u;  // 00730ACB lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00730AD4);  // 00730ACF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00730AD4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00730ADA mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 00730AE0 push ebp
    Push(c, c.ebp);  // 00730AE1 push ebp
    c.ecx = c.esp + 0x28u;  // 00730AE2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00730AE6 push ecx
    Push(c, c.eax);  // 00730AE7 push eax
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 00730AE8 mov byte ptr [esp+0x70], 0x15
    CallAt(c, R32(0x92220Cu), 0x00730AF3);  // 00730AED call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00730AF3 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00730AF6 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00730AFA mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00730B03);  // 00730AFE call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00730B03 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00730B0A jz 0x00730B11
        c.eax = c.eax + 0x4u;  // 00730B0C add eax, 0x04
        goto loc_00730B13;  // 00730B0F jmp 0x00730B13
    }
    c.eax = 0u;  // 00730B11 xor eax, eax
loc_00730B13:
    c.eax = R32(c.eax);  // 00730B13 mov eax, [eax]
    Push(c, 0xBC19E113u);  // 00730B15 push 0xBC19E113
    Push(c, c.eax);  // 00730B1A push eax
    CallAt(c, R32(0x9221A4u), 0x00730B21);  // 00730B1B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00730B21 add esp, 0x08
    Push(c, 0x81D660u);  // 00730B24 push 0x81D660
    c.ecx = c.esp + 0x24u;  // 00730B29 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00730B32);  // 00730B2D call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 00730B32 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x60u, uint8_t(0x16u));  // 00730B38 mov byte ptr [esp+0x60], 0x16
    if (ua != ub) {  // 00730B3D jz 0x00730B44
        c.eax = c.eax + 0x6u;  // 00730B3F add eax, 0x06
        goto loc_00730B46;  // 00730B42 jmp 0x00730B46
    }
    c.eax = 0u;  // 00730B44 xor eax, eax
loc_00730B46:
    Push(c, c.eax);  // 00730B46 push eax
    CallAt(c, R32(0x922320u), 0x00730B4D);  // 00730B47 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00730B4D add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 00730B50 lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00730B54 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00730B5D);  // 00730B58 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00730B5D mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00730B64 jz 0x00730B6B
        c.eax = c.eax + 0x4u;  // 00730B66 add eax, 0x04
        goto loc_00730B6D;  // 00730B69 jmp 0x00730B6D
    }
    c.eax = 0u;  // 00730B6B xor eax, eax
loc_00730B6D:
    c.esi = R32(c.eax);  // 00730B6D mov esi, [eax]
    Push(c, 0xCu);  // 00730B6F push 0x0C
    CallAt(c, R32(0x922928u), 0x00730B77);  // 00730B71 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00730B77 add esp, 0x04
    if (c.eax != c.ebp) {  // 00730B7C jz 0x00730B90
        W32(c.eax, 0x7F5BA0u);  // 00730B7E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72EED0u);  // 00730B84 mov dword ptr [eax+0x04], 0x72EED0
        W32(c.eax + 0x8u, c.esi);  // 00730B8B mov [eax+0x08], esi
        goto loc_00730B92;  // 00730B8E jmp 0x00730B92
    }
    c.eax = 0u;  // 00730B90 xor eax, eax
loc_00730B92:
    Push(c, c.ebp);  // 00730B92 push ebp
    Push(c, c.eax);  // 00730B93 push eax
    Push(c, c.esi);  // 00730B94 push esi
    Push(c, c.ebp);  // 00730B95 push ebp
    Push(c, c.ebp);  // 00730B96 push ebp
    Push(c, c.ebp);  // 00730B97 push ebp
    CallAt(c, R32(0x92216Cu), 0x00730B9E);  // 00730B98 call [0x0092216C]
    c.eax = R32(c.esp + 0x40u);  // 00730B9E mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00730BA2 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 00730BA7 mov dword ptr [esp+0x60], 0xFFFFFFFF
    if (ua != ub) {  // 00730BAF jz 0x00730BBA
        Push(c, c.eax);  // 00730BB1 push eax
        CallAt(c, 0x002F5E10, 0x00730BB7);  // 00730BB2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00730BB7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x58u);  // 00730BBA mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00730BBE pop edi
    c.esi = Pop(c);  // 00730BBF pop esi
    c.ebp = Pop(c);  // 00730BC0 pop ebp
    W32(c.fs_base, c.ecx);  // 00730BC1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00730BC8 pop ebx
    c.esp = c.esp + 0x54u;  // 00730BC9 add esp, 0x54
    return Ret(c);  // 00730BCC ret
}

// BroLvl_mons1_Start_Event5Battle2Tracers (00730BD0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event5_battle2_skipto"), the script interface's ScrEnt_GetOrigin, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's Player_Call24EBF0, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("event1_battle1_ruinsBrush1"), the script interface's GScr_GetEntArray ("event1_battle1_ruinsBrush2"), the script interface's GScr_GetEntArray ("event1_battle1_ruinsBrush3"), the script interface's GScr_GetEntArray ("event1_battle1_ruinsBrush7"), the script interface's GScr_Delete (4 times), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode1"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode2"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode3"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode4"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode5"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode6"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode7a"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode7b"), the script interface's GScr_GetEntArray ("event5_battle1_ruinsExplode7c"), the script interface's GScr_Delete (9 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("mill_postcrash_fc_1"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("jeep3_fake"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_NotifyObjectivesComplete, BroLvl_mons1_CheckpointRailWeapons, PtrArray_RemoveValue, the script interface's GScr_GetNode ("targetname", "event5_chain2a"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_SetGoalNodeLoop, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_mons1_Event5Battle2Tracers; in an SEH frame, its script strings released
void BroLvl_mons1_Start_Event5Battle2Tracers(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00730BD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00730BD6 push 0xFFFFFFFF
    Push(c, 0x364978u);  // 00730BD8 push 0x364978
    Push(c, c.eax);  // 00730BDD push eax
    c.eax = R32(0x921FDCu);  // 00730BDE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00730BE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00730BEA sub esp, 0x34
    ua = c.eax;
    Push(c, c.ebx);  // 00730BEF push ebx
    Push(c, c.ebp);  // 00730BF0 push ebp
    Push(c, c.esi);  // 00730BF1 push esi
    Push(c, c.edi);  // 00730BF2 push edi
    if (ua != 0) {  // 00730BF3 jz 0x00730BFA
        c.eax = c.eax + 0x4u;  // 00730BF5 add eax, 0x04
        goto loc_00730BFC;  // 00730BF8 jmp 0x00730BFC
    }
    c.eax = 0u;  // 00730BFA xor eax, eax
loc_00730BFC:
    c.esi = R32(c.eax);  // 00730BFC mov esi, [eax]
    Push(c, 0x10u);  // 00730BFE push 0x10
    CallAt(c, R32(0x922928u), 0x00730C06);  // 00730C00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00730C06 add esp, 0x04
    if (c.eax != 0) {  // 00730C0B jz 0x00730C26
        W32(c.eax, 0x7F4A1Cu);  // 00730C0D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 00730C13 mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 00730C1A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 00730C1D mov dword ptr [eax+0x0C], 0x02
        goto loc_00730C28;  // 00730C24 jmp 0x00730C28
    }
    c.eax = 0u;  // 00730C26 xor eax, eax
loc_00730C28:
    Push(c, 0x0u);  // 00730C28 push 0x00
    Push(c, c.eax);  // 00730C2A push eax
    Push(c, c.esi);  // 00730C2B push esi
    Push(c, 0x0u);  // 00730C2C push 0x00
    Push(c, 0x0u);  // 00730C2E push 0x00
    Push(c, 0x0u);  // 00730C30 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00730C38);  // 00730C32 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00730C38 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00730C3D add esp, 0x18
    if (c.eax != 0) {  // 00730C42 jz 0x00730C49
        c.eax = c.eax + 0x4u;  // 00730C44 add eax, 0x04
        goto loc_00730C4B;  // 00730C47 jmp 0x00730C4B
    }
    c.eax = 0u;  // 00730C49 xor eax, eax
loc_00730C4B:
    c.esi = R32(c.eax);  // 00730C4B mov esi, [eax]
    Push(c, 0xCu);  // 00730C4D push 0x0C
    CallAt(c, R32(0x922928u), 0x00730C55);  // 00730C4F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00730C55 add esp, 0x04
    if (c.eax != 0) {  // 00730C5A jz 0x00730C6E
        W32(c.eax, 0x7F5BA0u);  // 00730C5C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 00730C62 mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 00730C69 mov [eax+0x08], esi
        goto loc_00730C70;  // 00730C6C jmp 0x00730C70
    }
    c.eax = 0u;  // 00730C6E xor eax, eax
loc_00730C70:
    Push(c, 0x0u);  // 00730C70 push 0x00
    Push(c, c.eax);  // 00730C72 push eax
    Push(c, c.esi);  // 00730C73 push esi
    Push(c, 0x0u);  // 00730C74 push 0x00
    Push(c, 0x0u);  // 00730C76 push 0x00
    Push(c, 0x0u);  // 00730C78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00730C80);  // 00730C7A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00730C80 add esp, 0x18
    Push(c, 0x81D790u);  // 00730C83 push 0x81D790
    c.ecx = c.esp + 0x14u;  // 00730C88 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730C91);  // 00730C8C call 0x0011EB50
    Push(c, 0x0u);  // 00730C91 push 0x00
    Push(c, 0x0u);  // 00730C93 push 0x00
    Push(c, 0x0u);  // 00730C95 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00730C97 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730C9B push 0xD786B4C
    Push(c, c.eax);  // 00730CA0 push eax
    W32(c.esp + 0x60u, 0x0u);  // 00730CA1 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x00730CAF);  // 00730CA9 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00730CAF or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00730CB2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730CB5 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00730CB9 mov edi, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730CBB mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730CC4);  // 00730CBF call 0x0011D640
    LoadSS(c, 0, R32(0x83F01Cu));  // 00730CC4 movss xmm0, dword ptr [0x0083F01C]
    Push(c, c.ecx);  // 00730CCC push ecx
    c.eax = c.esp;  // 00730CCD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00730CCF mov [esp+0x2C], esp
    c.ecx = c.esp + 0x3Cu;  // 00730CD3 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00730CD7 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 00730CDD xorps xmm0, xmm0
    Push(c, c.edi);  // 00730CE0 push edi
    Push(c, c.ecx);  // 00730CE1 push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00730CE2 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00730CE8 movss [esp+0x40], xmm0
    W8(c.eax, uint8_t(0x0u));  // 00730CEE mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922B20u), 0x00730CF7);  // 00730CF1 call [0x00922B20]
    Push(c, c.ecx);  // 00730CF7 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00730CF8 mov ecx, [esp+0x3C]
    c.edx = c.esp;  // 00730CFC mov edx, esp
    W32(c.edx, c.ecx);  // 00730CFE mov [edx], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00730D00 mov ecx, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 00730D04 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00730D07 mov ecx, [esp+0x44]
    W32(c.edx + 0x8u, c.ecx);  // 00730D0B mov [edx+0x08], ecx
    c.ecx = R32(c.eax);  // 00730D0E mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 00730D10 sub esp, 0x0C
    c.edx = c.esp;  // 00730D13 mov edx, esp
    W32(c.edx, c.ecx);  // 00730D15 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00730D17 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00730D1A mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00730D1D mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 00730D20 mov [edx+0x08], eax
    CallAt(c, 0x006EF020, 0x00730D28);  // 00730D23 call 0x006EF020
    c.ecx = c.esp + 0x54u;  // 00730D28 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 00730D2C push edi
    Push(c, c.ecx);  // 00730D2D push ecx
    CallAt(c, R32(0x922BA0u), 0x00730D34);  // 00730D2E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00730D34 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00730D36 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00730D3A mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00730D3D mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00730D41 mov edx, [eax+0x08]
    c.ecx = R32(0x921FFCu);  // 00730D44 mov ecx, [0x00921FFC]
    c.eax = c.esp + 0x50u;  // 00730D4A lea eax, [esp+0x50]
    Push(c, c.eax);  // 00730D4E push eax
    Push(c, c.ecx);  // 00730D4F push ecx
    W32(c.esp + 0x60u, c.edx);  // 00730D50 mov [esp+0x60], edx
    CallAt(c, R32(0x9227FCu), 0x00730D5A);  // 00730D54 call [0x009227FC]
    c.edx = R32(0x921FDCu);  // 00730D5A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x978u);  // 00730D60 mov eax, [edx+0x978]
    Push(c, c.eax);  // 00730D66 push eax
    CallAt(c, 0x0011E780, 0x00730D6C);  // 00730D67 call 0x0011E780
    c.esp = c.esp + 0x30u;  // 00730D6C add esp, 0x30
    Push(c, 0x81C0F0u);  // 00730D6F push 0x81C0F0
    c.ecx = c.esp + 0x14u;  // 00730D74 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730D7D);  // 00730D78 call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x1u);  // 00730D7D mov dword ptr [esp+0x4C], 0x01
    Push(c, 0x0u);  // 00730D85 push 0x00
    Push(c, 0x0u);  // 00730D87 push 0x00
    Push(c, 0x0u);  // 00730D89 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00730D8B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730D8F push 0xD786B4C
    Push(c, c.ecx);  // 00730D94 push ecx
    CallAt(c, R32(0x9221C4u), 0x00730D9B);  // 00730D95 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730D9B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730D9E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00730DA2 mov edi, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730DA4 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730DAD);  // 00730DA8 call 0x0011D640
    Push(c, 0x81C0D4u);  // 00730DAD push 0x81C0D4
    c.ecx = c.esp + 0x14u;  // 00730DB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730DBB);  // 00730DB6 call 0x0011EB50
    Push(c, 0x0u);  // 00730DBB push 0x00
    Push(c, 0x0u);  // 00730DBD push 0x00
    Push(c, 0x0u);  // 00730DBF push 0x00
    c.edx = c.esp + 0x1Cu;  // 00730DC1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730DC5 push 0xD786B4C
    Push(c, c.edx);  // 00730DCA push edx
    W32(c.esp + 0x60u, 0x2u);  // 00730DCB mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221C4u), 0x00730DD9);  // 00730DD3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730DD9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730DDC lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00730DE0 mov ebp, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730DE2 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730DEB);  // 00730DE6 call 0x0011D640
    Push(c, 0x81C0B8u);  // 00730DEB push 0x81C0B8
    c.ecx = c.esp + 0x14u;  // 00730DF0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730DF9);  // 00730DF4 call 0x0011EB50
    Push(c, 0x0u);  // 00730DF9 push 0x00
    Push(c, 0x0u);  // 00730DFB push 0x00
    Push(c, 0x0u);  // 00730DFD push 0x00
    c.eax = c.esp + 0x1Cu;  // 00730DFF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730E03 push 0xD786B4C
    Push(c, c.eax);  // 00730E08 push eax
    W32(c.esp + 0x60u, 0x3u);  // 00730E09 mov dword ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x00730E17);  // 00730E11 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730E17 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730E1A lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00730E1E mov ebx, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730E20 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730E29);  // 00730E24 call 0x0011D640
    Push(c, 0x81C048u);  // 00730E29 push 0x81C048
    c.ecx = c.esp + 0x14u;  // 00730E2E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730E37);  // 00730E32 call 0x0011EB50
    Push(c, 0x0u);  // 00730E37 push 0x00
    Push(c, 0x0u);  // 00730E39 push 0x00
    Push(c, 0x0u);  // 00730E3B push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00730E3D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730E41 push 0xD786B4C
    Push(c, c.ecx);  // 00730E46 push ecx
    W32(c.esp + 0x60u, 0x4u);  // 00730E47 mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221C4u), 0x00730E55);  // 00730E4F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730E55 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730E58 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00730E5C mov [esp+0x14], eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730E60 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730E69);  // 00730E64 call 0x0011D640
    Push(c, c.edi);  // 00730E69 push edi
    CallAt(c, R32(0x922540u), 0x00730E70);  // 00730E6A call [0x00922540]
    Push(c, c.ebp);  // 00730E70 push ebp
    CallAt(c, R32(0x922540u), 0x00730E77);  // 00730E71 call [0x00922540]
    Push(c, c.ebx);  // 00730E77 push ebx
    CallAt(c, R32(0x922540u), 0x00730E7E);  // 00730E78 call [0x00922540]
    c.edx = R32(c.esp + 0x20u);  // 00730E7E mov edx, [esp+0x20]
    Push(c, c.edx);  // 00730E82 push edx
    CallAt(c, R32(0x922540u), 0x00730E89);  // 00730E83 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00730E89 add esp, 0x10
    Push(c, 0x81C028u);  // 00730E8C push 0x81C028
    c.ecx = c.esp + 0x14u;  // 00730E91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730E9A);  // 00730E95 call 0x0011EB50
    Push(c, 0x0u);  // 00730E9A push 0x00
    Push(c, 0x0u);  // 00730E9C push 0x00
    W32(c.esp + 0x54u, 0x5u);  // 00730E9E mov dword ptr [esp+0x54], 0x05
    Push(c, 0x0u);  // 00730EA6 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00730EA8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730EAC push 0xD786B4C
    Push(c, c.eax);  // 00730EB1 push eax
    CallAt(c, R32(0x9221C4u), 0x00730EB8);  // 00730EB2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730EB8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730EBB lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00730EBF mov edi, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730EC1 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730ECA);  // 00730EC5 call 0x0011D640
    Push(c, 0x81C008u);  // 00730ECA push 0x81C008
    c.ecx = c.esp + 0x14u;  // 00730ECF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730ED8);  // 00730ED3 call 0x0011EB50
    Push(c, 0x0u);  // 00730ED8 push 0x00
    Push(c, 0x0u);  // 00730EDA push 0x00
    Push(c, 0x0u);  // 00730EDC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00730EDE lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730EE2 push 0xD786B4C
    Push(c, c.ecx);  // 00730EE7 push ecx
    W32(c.esp + 0x60u, 0x6u);  // 00730EE8 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221C4u), 0x00730EF6);  // 00730EF0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730EF6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730EF9 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00730EFD mov ebx, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730EFF mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730F08);  // 00730F03 call 0x0011D640
    Push(c, 0x81BFE8u);  // 00730F08 push 0x81BFE8
    c.ecx = c.esp + 0x14u;  // 00730F0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730F16);  // 00730F11 call 0x0011EB50
    Push(c, 0x0u);  // 00730F16 push 0x00
    Push(c, 0x0u);  // 00730F18 push 0x00
    Push(c, 0x0u);  // 00730F1A push 0x00
    c.edx = c.esp + 0x1Cu;  // 00730F1C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730F20 push 0xD786B4C
    Push(c, c.edx);  // 00730F25 push edx
    W32(c.esp + 0x60u, 0x7u);  // 00730F26 mov dword ptr [esp+0x60], 0x07
    CallAt(c, R32(0x9221C4u), 0x00730F34);  // 00730F2E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730F34 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730F37 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00730F3B mov ebp, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730F3D mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730F46);  // 00730F41 call 0x0011D640
    Push(c, 0x81BFC8u);  // 00730F46 push 0x81BFC8
    c.ecx = c.esp + 0x14u;  // 00730F4B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730F54);  // 00730F4F call 0x0011EB50
    Push(c, 0x0u);  // 00730F54 push 0x00
    Push(c, 0x0u);  // 00730F56 push 0x00
    Push(c, 0x0u);  // 00730F58 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00730F5A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730F5E push 0xD786B4C
    Push(c, c.eax);  // 00730F63 push eax
    W32(c.esp + 0x60u, 0x8u);  // 00730F64 mov dword ptr [esp+0x60], 0x08
    CallAt(c, R32(0x9221C4u), 0x00730F72);  // 00730F6C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730F72 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730F75 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00730F79 mov [esp+0x14], eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730F7D mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730F86);  // 00730F81 call 0x0011D640
    Push(c, 0x81BFA8u);  // 00730F86 push 0x81BFA8
    c.ecx = c.esp + 0x14u;  // 00730F8B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730F94);  // 00730F8F call 0x0011EB50
    Push(c, 0x0u);  // 00730F94 push 0x00
    Push(c, 0x0u);  // 00730F96 push 0x00
    Push(c, 0x0u);  // 00730F98 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00730F9A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730F9E push 0xD786B4C
    Push(c, c.ecx);  // 00730FA3 push ecx
    W32(c.esp + 0x60u, 0x9u);  // 00730FA4 mov dword ptr [esp+0x60], 0x09
    CallAt(c, R32(0x9221C4u), 0x00730FB2);  // 00730FAC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730FB2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730FB5 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00730FB9 mov [esp+0x18], eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730FBD mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00730FC6);  // 00730FC1 call 0x0011D640
    Push(c, 0x81BF88u);  // 00730FC6 push 0x81BF88
    c.ecx = c.esp + 0x14u;  // 00730FCB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00730FD4);  // 00730FCF call 0x0011EB50
    Push(c, 0x0u);  // 00730FD4 push 0x00
    Push(c, 0x0u);  // 00730FD6 push 0x00
    Push(c, 0x0u);  // 00730FD8 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00730FDA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00730FDE push 0xD786B4C
    Push(c, c.edx);  // 00730FE3 push edx
    W32(c.esp + 0x60u, 0xAu);  // 00730FE4 mov dword ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00730FF2);  // 00730FEC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00730FF2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00730FF5 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00730FF9 mov [esp+0x1C], eax
    W32(c.esp + 0x4Cu, c.esi);  // 00730FFD mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00731006);  // 00731001 call 0x0011D640
    Push(c, 0x81BF68u);  // 00731006 push 0x81BF68
    c.ecx = c.esp + 0x14u;  // 0073100B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00731014);  // 0073100F call 0x0011EB50
    Push(c, 0x0u);  // 00731014 push 0x00
    Push(c, 0x0u);  // 00731016 push 0x00
    Push(c, 0x0u);  // 00731018 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0073101A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0073101E push 0xD786B4C
    Push(c, c.eax);  // 00731023 push eax
    W32(c.esp + 0x60u, 0xBu);  // 00731024 mov dword ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00731032);  // 0073102C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00731032 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00731035 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 00731039 mov [esp+0x20], eax
    W32(c.esp + 0x4Cu, c.esi);  // 0073103D mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00731046);  // 00731041 call 0x0011D640
    Push(c, 0x81BF48u);  // 00731046 push 0x81BF48
    c.ecx = c.esp + 0x14u;  // 0073104B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00731054);  // 0073104F call 0x0011EB50
    Push(c, 0x0u);  // 00731054 push 0x00
    Push(c, 0x0u);  // 00731056 push 0x00
    Push(c, 0x0u);  // 00731058 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0073105A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0073105E push 0xD786B4C
    Push(c, c.ecx);  // 00731063 push ecx
    W32(c.esp + 0x60u, 0xCu);  // 00731064 mov dword ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00731072);  // 0073106C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00731072 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00731075 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.eax);  // 00731079 mov [esp+0x24], eax
    W32(c.esp + 0x4Cu, c.esi);  // 0073107D mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00731086);  // 00731081 call 0x0011D640
    Push(c, 0x81BF28u);  // 00731086 push 0x81BF28
    c.ecx = c.esp + 0x14u;  // 0073108B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00731094);  // 0073108F call 0x0011EB50
    Push(c, 0x0u);  // 00731094 push 0x00
    Push(c, 0x0u);  // 00731096 push 0x00
    Push(c, 0x0u);  // 00731098 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0073109A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0073109E push 0xD786B4C
    Push(c, c.edx);  // 007310A3 push edx
    W32(c.esp + 0x60u, 0xDu);  // 007310A4 mov dword ptr [esp+0x60], 0x0D
    CallAt(c, R32(0x9221C4u), 0x007310B2);  // 007310AC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007310B2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007310B5 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 007310B9 mov [esp+0x28], eax
    W32(c.esp + 0x4Cu, c.esi);  // 007310BD mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x007310C6);  // 007310C1 call 0x0011D640
    Push(c, c.edi);  // 007310C6 push edi
    CallAt(c, R32(0x922540u), 0x007310CD);  // 007310C7 call [0x00922540]
    Push(c, c.ebx);  // 007310CD push ebx
    CallAt(c, R32(0x922540u), 0x007310D4);  // 007310CE call [0x00922540]
    Push(c, c.ebp);  // 007310D4 push ebp
    CallAt(c, R32(0x922540u), 0x007310DB);  // 007310D5 call [0x00922540]
    c.eax = R32(c.esp + 0x20u);  // 007310DB mov eax, [esp+0x20]
    Push(c, c.eax);  // 007310DF push eax
    CallAt(c, R32(0x922540u), 0x007310E6);  // 007310E0 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 007310E6 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 007310EA push ecx
    CallAt(c, R32(0x922540u), 0x007310F1);  // 007310EB call [0x00922540]
    c.edx = R32(c.esp + 0x30u);  // 007310F1 mov edx, [esp+0x30]
    Push(c, c.edx);  // 007310F5 push edx
    CallAt(c, R32(0x922540u), 0x007310FC);  // 007310F6 call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 007310FC mov eax, [esp+0x38]
    Push(c, c.eax);  // 00731100 push eax
    CallAt(c, R32(0x922540u), 0x00731107);  // 00731101 call [0x00922540]
    c.ecx = R32(c.esp + 0x40u);  // 00731107 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0073110B push ecx
    CallAt(c, R32(0x922540u), 0x00731112);  // 0073110C call [0x00922540]
    c.edx = R32(c.esp + 0x48u);  // 00731112 mov edx, [esp+0x48]
    Push(c, c.edx);  // 00731116 push edx
    CallAt(c, R32(0x922540u), 0x0073111D);  // 00731117 call [0x00922540]
    c.edi = R32(0x921FFCu);  // 0073111D mov edi, [0x00921FFC]
    Push(c, 0xCu);  // 00731123 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073112B);  // 00731125 call [0x00922928]
    c.ebp = 0u;  // 0073112B xor ebp, ebp
    c.esp = c.esp + 0x28u;  // 0073112D add esp, 0x28
    if (c.eax != c.ebp) {  // 00731132 jz 0x00731146
        W32(c.eax, 0x7F5BA0u);  // 00731134 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DBA90u);  // 0073113A mov dword ptr [eax+0x04], 0x6DBA90
        W32(c.eax + 0x8u, c.edi);  // 00731141 mov [eax+0x08], edi
        goto loc_00731148;  // 00731144 jmp 0x00731148
    }
    c.eax = 0u;  // 00731146 xor eax, eax
loc_00731148:
    Push(c, c.ebp);  // 00731148 push ebp
    Push(c, c.eax);  // 00731149 push eax
    Push(c, c.edi);  // 0073114A push edi
    Push(c, c.ebp);  // 0073114B push ebp
    Push(c, c.ebp);  // 0073114C push ebp
    Push(c, c.ebp);  // 0073114D push ebp
    CallAt(c, R32(0x92216Cu), 0x00731154);  // 0073114E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00731154 add esp, 0x18
    Push(c, 0x81D77Cu);  // 00731157 push 0x81D77C
    c.ecx = c.esp + 0x14u;  // 0073115C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00731165);  // 00731160 call 0x0011EB50
    Push(c, c.ebp);  // 00731165 push ebp
    Push(c, c.ebp);  // 00731166 push ebp
    Push(c, c.ebp);  // 00731167 push ebp
    c.eax = c.esp + 0x1Cu;  // 00731168 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0073116C push 0xD786B4C
    Push(c, c.eax);  // 00731171 push eax
    W32(c.esp + 0x60u, 0xEu);  // 00731172 mov dword ptr [esp+0x60], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00731180);  // 0073117A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00731180 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00731183 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00731187 mov edi, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00731189 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00731192);  // 0073118D call 0x0011D640
    Push(c, c.edi);  // 00731192 push edi
    CallAt(c, R32(0x922540u), 0x00731199);  // 00731193 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00731199 add esp, 0x04
    Push(c, 0x819C78u);  // 0073119C push 0x819C78
    c.ecx = c.esp + 0x14u;  // 007311A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007311AA);  // 007311A5 call 0x0011EB50
    Push(c, c.ebp);  // 007311AA push ebp
    Push(c, c.ebp);  // 007311AB push ebp
    Push(c, c.ebp);  // 007311AC push ebp
    c.ecx = c.esp + 0x1Cu;  // 007311AD lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007311B1 push 0xD786B4C
    Push(c, c.ecx);  // 007311B6 push ecx
    W32(c.esp + 0x60u, 0xFu);  // 007311B7 mov dword ptr [esp+0x60], 0x0F
    CallAt(c, R32(0x9221C4u), 0x007311C5);  // 007311BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007311C5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007311C8 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 007311CC mov ebx, eax
    W32(c.esp + 0x4Cu, c.esi);  // 007311CE mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x007311D7);  // 007311D2 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 007311D7 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 007311DE jz 0x007311E5
        c.eax = c.eax + 0x4u;  // 007311E0 add eax, 0x04
        goto loc_007311E7;  // 007311E3 jmp 0x007311E7
    }
    c.eax = 0u;  // 007311E5 xor eax, eax
loc_007311E7:
    c.edi = R32(c.eax);  // 007311E7 mov edi, [eax]
    Push(c, 0x14u);  // 007311E9 push 0x14
    CallAt(c, R32(0x922928u), 0x007311F1);  // 007311EB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007311F1 add esp, 0x04
    if (c.eax != c.ebp) {  // 007311F6 jz 0x00731214
        W32(c.eax, 0x7F4A88u);  // 007311F8 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x719570u);  // 007311FE mov dword ptr [eax+0x04], 0x719570
        W32(c.eax + 0x8u, c.edi);  // 00731205 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 00731208 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, 0x4B203259u);  // 0073120B mov dword ptr [eax+0x10], 0x4B203259
        goto loc_00731216;  // 00731212 jmp 0x00731216
    }
    c.eax = 0u;  // 00731214 xor eax, eax
loc_00731216:
    Push(c, c.ebp);  // 00731216 push ebp
    Push(c, c.eax);  // 00731217 push eax
    Push(c, c.edi);  // 00731218 push edi
    Push(c, c.ebp);  // 00731219 push ebp
    Push(c, c.ebp);  // 0073121A push ebp
    Push(c, c.ebp);  // 0073121B push ebp
    CallAt(c, R32(0x92216Cu), 0x00731222);  // 0073121C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00731222 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731227 add esp, 0x18
    if (c.eax != c.ebp) {  // 0073122C jz 0x00731233
        c.eax = c.eax + 0x4u;  // 0073122E add eax, 0x04
        goto loc_00731235;  // 00731231 jmp 0x00731235
    }
    c.eax = 0u;  // 00731233 xor eax, eax
loc_00731235:
    c.edi = R32(c.eax);  // 00731235 mov edi, [eax]
    Push(c, 0xCu);  // 00731237 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073123F);  // 00731239 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073123F add esp, 0x04
    if (c.eax != c.ebp) {  // 00731244 jz 0x00731258
        W32(c.eax, 0x7F5BA0u);  // 00731246 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E7280u);  // 0073124C mov dword ptr [eax+0x04], 0x6E7280
        W32(c.eax + 0x8u, c.edi);  // 00731253 mov [eax+0x08], edi
        goto loc_0073125A;  // 00731256 jmp 0x0073125A
    }
    c.eax = 0u;  // 00731258 xor eax, eax
loc_0073125A:
    Push(c, c.ebp);  // 0073125A push ebp
    Push(c, c.eax);  // 0073125B push eax
    Push(c, c.edi);  // 0073125C push edi
    Push(c, c.ebp);  // 0073125D push ebp
    Push(c, c.ebp);  // 0073125E push ebp
    Push(c, c.ebp);  // 0073125F push ebp
    CallAt(c, R32(0x92216Cu), 0x00731266);  // 00731260 call [0x0092216C]
    c.eax = 0x2u;  // 00731266 mov eax, 0x02
    Push(c, c.eax);  // 0073126B push eax
    CallAt(c, 0x006DA9D0, 0x00731271);  // 0073126C call 0x006DA9D0
    CallAt(c, 0x006D6840, 0x00731276);  // 00731271 call 0x006D6840
    c.edx = R32(0x921FDCu);  // 00731276 mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 0073127C mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x18u;  // 00731282 add esp, 0x18
    c.eax = c.esp;  // 00731285 mov eax, esp
    W32(c.eax, c.ecx);  // 00731287 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00731289 mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 0073128F add edx, 0xA64
    W32(c.esp + 0x2Cu, c.esp);  // 00731295 mov [esp+0x2C], esp
    Push(c, c.edx);  // 00731299 push edx
    CallAt(c, 0x0019BA60, 0x0073129F);  // 0073129A call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0073129F add esp, 0x08
    Push(c, 0x82DDA8u);  // 007312A2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 007312A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007312B0);  // 007312AB call 0x0011EB50
    Push(c, 0x81D718u);  // 007312B0 push 0x81D718
    c.ecx = c.esp + 0x14u;  // 007312B5 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x10u);  // 007312B9 mov dword ptr [esp+0x50], 0x10
    CallAt(c, 0x0011EB50, 0x007312C6);  // 007312C1 call 0x0011EB50
    Push(c, c.ebp);  // 007312C6 push ebp
    Push(c, c.ebp);  // 007312C7 push ebp
    c.eax = c.esp + 0x1Cu;  // 007312C8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007312CC push eax
    c.ecx = c.esp + 0x1Cu;  // 007312CD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007312D1 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 007312D2 mov byte ptr [esp+0x5C], 0x11
    CallAt(c, R32(0x9221CCu), 0x007312DD);  // 007312D7 call [0x009221CC]
    c.edi = c.eax;  // 007312DD mov edi, eax
    c.esp = c.esp + 0x10u;  // 007312DF add esp, 0x10
    zf = c.edi == c.esi;  // 007312E2 cmp edi, esi
    c.ecx = c.esp + 0x10u;  // 007312E4 lea ecx, [esp+0x10]
    if (zf) c.edi = c.ebp;  // 007312E8 cmovz edi, ebp
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 007312EB mov byte ptr [esp+0x4C], 0x10
    CallAt(c, 0x0011D640, 0x007312F5);  // 007312F0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007312F5 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.esi);  // 007312F9 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00731302);  // 007312FD call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00731302 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00731309 jz 0x00731310
        c.esi = c.eax + 0x4u;  // 0073130B lea esi, [eax+0x04]
        goto loc_00731312;  // 0073130E jmp 0x00731312
    }
    c.esi = 0u;  // 00731310 xor esi, esi
loc_00731312:
    c.edx = R32(0x921FFCu);  // 00731312 mov edx, [0x00921FFC]
    Push(c, c.edi);  // 00731318 push edi
    Push(c, c.ecx);  // 00731319 push ecx
    c.eax = c.esp;  // 0073131A mov eax, esp
    W32(c.eax, c.edx);  // 0073131C mov [eax], edx
    c.eax = R32(0x921FDCu);  // 0073131E mov eax, [0x00921FDC]
    W32(c.esp + 0x30u, c.esp);  // 00731323 mov [esp+0x30], esp
    c.esp = c.esp - 0xCu;  // 00731327 sub esp, 0x0C
    c.ecx = c.esp;  // 0073132A mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0073132C add eax, 0xA64
    W32(c.esp + 0x3Cu, c.esp);  // 00731331 mov [esp+0x3C], esp
    Push(c, c.eax);  // 00731335 push eax
    W32(c.ecx, c.ebp);  // 00731336 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00731338 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0073133B mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00731343);  // 0073133E call 0x0045C270
    Push(c, c.ecx);  // 00731343 push ecx
    c.ecx = R32(c.esi);  // 00731344 mov ecx, [esi]
    c.eax = c.esp;  // 00731346 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00731348 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0073134C mov [eax], ecx
    CallAt(c, 0x006EB2C0, 0x00731353);  // 0073134E call 0x006EB2C0
    c.eax = R32(0x921FDCu);  // 00731353 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00731358 add esp, 0x18
    if (c.eax != c.ebp) {  // 0073135D jz 0x00731364
        c.eax = c.eax + 0x4u;  // 0073135F add eax, 0x04
        goto loc_00731366;  // 00731362 jmp 0x00731366
    }
    c.eax = 0u;  // 00731364 xor eax, eax
loc_00731366:
    c.esi = R32(c.eax);  // 00731366 mov esi, [eax]
    Push(c, 0xCu);  // 00731368 push 0x0C
    CallAt(c, R32(0x922928u), 0x00731370);  // 0073136A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00731370 add esp, 0x04
    if (c.eax != c.ebp) {  // 00731375 jz 0x00731389
        W32(c.eax, 0x7F5BA0u);  // 00731377 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7026C0u);  // 0073137D mov dword ptr [eax+0x04], 0x7026C0
        W32(c.eax + 0x8u, c.esi);  // 00731384 mov [eax+0x08], esi
        goto loc_0073138B;  // 00731387 jmp 0x0073138B
    }
    c.eax = 0u;  // 00731389 xor eax, eax
loc_0073138B:
    Push(c, c.ebp);  // 0073138B push ebp
    Push(c, c.eax);  // 0073138C push eax
    Push(c, c.esi);  // 0073138D push esi
    Push(c, c.ebp);  // 0073138E push ebp
    Push(c, c.ebp);  // 0073138F push ebp
    Push(c, c.ebp);  // 00731390 push ebp
    CallAt(c, R32(0x92216Cu), 0x00731397);  // 00731391 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00731397 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073139C add esp, 0x18
    if (c.eax != c.ebp) {  // 007313A1 jz 0x007313A8
        c.eax = c.eax + 0x4u;  // 007313A3 add eax, 0x04
        goto loc_007313AA;  // 007313A6 jmp 0x007313AA
    }
    c.eax = 0u;  // 007313A8 xor eax, eax
loc_007313AA:
    c.esi = R32(c.eax);  // 007313AA mov esi, [eax]
    Push(c, 0xCu);  // 007313AC push 0x0C
    CallAt(c, R32(0x922928u), 0x007313B4);  // 007313AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007313B4 add esp, 0x04
    if (c.eax != c.ebp) {  // 007313B9 jz 0x007313CD
        W32(c.eax, 0x7F5BA0u);  // 007313BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72FC40u);  // 007313C1 mov dword ptr [eax+0x04], 0x72FC40
        W32(c.eax + 0x8u, c.esi);  // 007313C8 mov [eax+0x08], esi
        goto loc_007313CF;  // 007313CB jmp 0x007313CF
    }
    c.eax = 0u;  // 007313CD xor eax, eax
loc_007313CF:
    Push(c, c.ebp);  // 007313CF push ebp
    Push(c, c.eax);  // 007313D0 push eax
    Push(c, c.esi);  // 007313D1 push esi
    Push(c, c.ebp);  // 007313D2 push ebp
    Push(c, c.ebp);  // 007313D3 push ebp
    Push(c, c.ebp);  // 007313D4 push ebp
    CallAt(c, R32(0x92216Cu), 0x007313DB);  // 007313D5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 007313DB mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 007313DF add esp, 0x18
    c.edi = Pop(c);  // 007313E2 pop edi
    c.esi = Pop(c);  // 007313E3 pop esi
    c.ebp = Pop(c);  // 007313E4 pop ebp
    W32(c.fs_base, c.ecx);  // 007313E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007313EC pop ebx
    c.esp = c.esp + 0x40u;  // 007313ED add esp, 0x40
    return Ret(c);  // 007313F0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E7AE0) { decomp::BroLvl_mons1_Event5Battle2StrafeTrucks(ctx); }
DECOMP_FUNC(006E98D0) { decomp::BroLvl_mons1_Sdkfz222Fire_2(ctx); }
DECOMP_FUNC(006EB96D) { decomp::BroLvl_mons1_DynArray_Resize_he5d3774f_fx_1(ctx); }
DECOMP_FUNC(006F6500) { decomp::BroLvl_mons1_Event1P47s(ctx); }
DECOMP_FUNC(006FC100) { decomp::BroLvl_mons1_Event5RiverbankMortars_2(ctx); }
DECOMP_FUNC(00718D50) { decomp::BroLvl_mons1_JeepsCrash_2(ctx); }
DECOMP_FUNC(0071C830) { decomp::BroLvl_mons1_TruckLoaders(ctx); }
DECOMP_FUNC(0071F120) { decomp::BroLvl_mons1_BombTruckStuka(ctx); }
DECOMP_FUNC(007213A0) { decomp::BroLvl_mons1_Event11_88Controller(ctx); }
DECOMP_FUNC(0072C290) { decomp::BroLvl_mons1_Event6MillWave2Trucks(ctx); }
DECOMP_FUNC(00730456) { decomp::BroLvl_mons1_ScrIface_Jump9E8_ScriptKeyTable_Find_active(ctx); }
DECOMP_FUNC(00730BD0) { decomp::BroLvl_mons1_Start_Event5Battle2Tracers(ctx); }
