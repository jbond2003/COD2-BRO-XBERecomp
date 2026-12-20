// script / PIANLUPO mission section, agent 2 round 33: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_EndOnString_ScrWait_NotifyName_death (00604330): calls Scr_EndOnString ("death"), ScrWait_NotifyName ("remove 6b planes"), the script interface's GScr_Delete
void BroLvl_pianlupo_EndOnString_ScrWait_NotifyName_death(X86Context& c) {
    Push(c, c.esi);  // 00604330 push esi
    c.esi = R32(c.esp + 0x8u);  // 00604331 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 00604335 push 0x831F60
    Push(c, c.ecx);  // 0060433A push ecx
    c.eax = c.esp;  // 0060433B mov eax, esp
    W32(c.eax, c.esi);  // 0060433D mov [eax], esi
    CallAt(c, 0x0011D930, 0x00604344);  // 0060433F call 0x0011D930
    c.eax = R32(0x921F04u);  // 00604344 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00604349 add esp, 0x08
    if (c.eax != 0) {  // 0060434E jz 0x00604355
        c.eax = c.eax + 0x4u;  // 00604350 add eax, 0x04
        goto loc_00604357;  // 00604353 jmp 0x00604357
    }
    c.eax = 0u;  // 00604355 xor eax, eax
loc_00604357:
    c.eax = R32(c.eax);  // 00604357 mov eax, [eax]
    Push(c, 0x80DE9Cu);  // 00604359 push 0x80DE9C
    Push(c, c.ecx);  // 0060435E push ecx
    c.ecx = c.esp;  // 0060435F mov ecx, esp
    W32(c.ecx, c.eax);  // 00604361 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00604368);  // 00604363 call 0x0011E750
    Push(c, c.esi);  // 00604368 push esi
    CallAt(c, R32(0x922540u), 0x0060436F);  // 00604369 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0060436F add esp, 0x0C
    c.esi = Pop(c);  // 00604372 pop esi
    return Ret(c);  // 00604373 ret
}

// BroLvl_pianlupo_GetEntArray_ActorUseTurret_ev8_bunker_mg (006047F5): calls the script interface's GScr_GetEntArray ("ev8_bunker_mg"), the script interface's Scr_ActorUseTurret, Scr_Wait
void BroLvl_pianlupo_GetEntArray_ActorUseTurret_ev8_bunker_mg(X86Context& c) {
    c.esp = c.esp;  // 006047F5 lea esp, [esp]
    c.esp = c.esp;  // 006047FC lea esp, [esp]
loc_00604800:
    Push(c, 0x80DF00u);  // 00604800 push 0x80DF00
    c.ecx = c.esp + 0x10u;  // 00604805 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060480E);  // 00604809 call 0x0011EB50
    Push(c, 0x0u);  // 0060480E push 0x00
    Push(c, 0x0u);  // 00604810 push 0x00
    Push(c, 0x0u);  // 00604812 push 0x00
    c.edx = c.esp + 0x18u;  // 00604814 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00604818 push 0xD786B4C
    Push(c, c.edx);  // 0060481D push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0060481E mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0060482C);  // 00604826 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0060482C mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x880u);  // 00604832 mov ecx, [ecx+0x880]
    Push(c, c.eax);  // 00604838 push eax
    Push(c, c.ecx);  // 00604839 push ecx
    CallAt(c, R32(0x92272Cu), 0x00604840);  // 0060483A call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00604840 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00604843 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00604847 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00604854);  // 0060484F call 0x0011D640
    Push(c, 0x40400000u);  // 00604854 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0060485E);  // 00604859 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060485E add esp, 0x04
    goto loc_00604800;  // 00604861 jmp 0x00604800
}

// BroLvl_pianlupo_EndOn_GetOrigin (00606D30): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_WaitFrames
void BroLvl_pianlupo_EndOn_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00606D30 sub esp, 0x18
    Push(c, c.esi);  // 00606D33 push esi
    Push(c, c.edi);  // 00606D34 push edi
    c.edi = R32(c.esp + 0x24u);  // 00606D35 mov edi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 00606D39 push 0x6730AE8
    Push(c, c.edi);  // 00606D3E push edi
    CallAt(c, R32(0x922188u), 0x00606D45);  // 00606D3F call [0x00922188]
    c.esi = R32(c.esp + 0x30u);  // 00606D45 mov esi, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00606D49 add esp, 0x08
    c.esp = c.esp;  // 00606D4C lea esp, [esp]
loc_00606D50:
    c.eax = c.esp + 0x14u;  // 00606D50 lea eax, [esp+0x14]
    Push(c, c.edi);  // 00606D54 push edi
    Push(c, c.eax);  // 00606D55 push eax
    CallAt(c, R32(0x922B20u), 0x00606D5C);  // 00606D56 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606D5C mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00606D5E mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00606D62 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 00606D65 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 00606D69 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00606D6D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00606D70 push ecx
    Push(c, c.esi);  // 00606D71 push esi
    W32(c.esp + 0x20u, c.eax);  // 00606D72 mov [esp+0x20], eax
    CallAt(c, R32(0x9222CCu), 0x00606D7C);  // 00606D76 call [0x009222CC]
    Push(c, 0x0u);  // 00606D7C push 0x00
    CallAt(c, 0x0011E540, 0x00606D83);  // 00606D7E call 0x0011E540
    c.esp = c.esp + 0x14u;  // 00606D83 add esp, 0x14
    goto loc_00606D50;  // 00606D86 jmp 0x00606D50
}

// BroLvl_pianlupo_Wait_MusicPlay_60A4A0 (0060A4A0): calls Scr_Wait, the script interface's GScr_MusicPlay ("bg_mons_1"); in an SEH frame, its script strings released (the same code as BroLvl_tunisia_Wait_MusicPlay, 0x004B43B0, of TUNISIA)
void BroLvl_pianlupo_Wait_MusicPlay_60A4A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060A4A0 push 0xFFFFFFFF
    Push(c, 0x35377Eu);  // 0060A4A2 push 0x35377E
    c.eax = R32(c.fs_base);  // 0060A4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060A4AD push eax
    W32(c.fs_base, c.esp);  // 0060A4AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060A4B5 push ecx
    Push(c, 0x3F800000u);  // 0060A4B6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060A4C0);  // 0060A4BB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060A4C0 add esp, 0x04
    Push(c, 0x80E5D0u);  // 0060A4C3 push 0x80E5D0
    c.ecx = c.esp + 0x4u;  // 0060A4C8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0060A4D1);  // 0060A4CC call 0x0011EB50
    c.eax = c.esp;  // 0060A4D1 lea eax, [esp]
    Push(c, c.eax);  // 0060A4D4 push eax
    W32(c.esp + 0x10u, 0x0u);  // 0060A4D5 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x0060A4E3);  // 0060A4DD call [0x00922308]
    c.esp = c.esp + 0x4u;  // 0060A4E3 add esp, 0x04
    c.ecx = c.esp;  // 0060A4E6 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0060A4E9 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060A4F6);  // 0060A4F1 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0060A4F6 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060A4FA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060A501 add esp, 0x10
    return Ret(c);  // 0060A504 ret
}

// BroLvl_pianlupo_Wait_PlaySoundWithNotify_SQD_DEN_CHA_01_NiceShooti (0060FA00): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_CHA_01_NiceShooti"); in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_PlaySoundWithNotify_SQD_DEN_CHA_01_NiceShooti(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060FA00 push 0xFFFFFFFF
    Push(c, 0x353D9Cu);  // 0060FA02 push 0x353D9C
    c.eax = R32(c.fs_base);  // 0060FA07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060FA0D push eax
    W32(c.fs_base, c.esp);  // 0060FA0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060FA15 push ecx
    Push(c, 0x40000000u);  // 0060FA16 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0060FA20);  // 0060FA1B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060FA20 add esp, 0x04
    Push(c, 0x80ED64u);  // 0060FA23 push 0x80ED64
    c.ecx = c.esp + 0x4u;  // 0060FA28 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0060FA31);  // 0060FA2C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0060FA31 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0060FA36 mov eax, [eax+0x960]
    Push(c, 0x0u);  // 0060FA3C push 0x00
    Push(c, 0x0u);  // 0060FA3E push 0x00
    c.ecx = c.esp + 0x8u;  // 0060FA40 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0060FA44 push ecx
    Push(c, c.eax);  // 0060FA45 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0060FA46 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0060FA54);  // 0060FA4E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0060FA54 add esp, 0x10
    c.ecx = c.esp;  // 0060FA57 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0060FA5A mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060FA67);  // 0060FA62 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0060FA67 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0060FA6B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0060FA72 add esp, 0x10
    return Ret(c);  // 0060FA75 ret
}

// BroLvl_pianlupo_GetEntArray_Wait_script_vehicle (00624D90): calls Scr_GetEntArray ("script_vehicle"), Scr_Wait; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetEntArray_Wait_script_vehicle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00624D90 push 0xFFFFFFFF
    Push(c, 0x355182u);  // 00624D92 push 0x355182
    c.eax = R32(c.fs_base);  // 00624D97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00624D9D push eax
    W32(c.fs_base, c.esp);  // 00624D9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00624DA5 sub esp, 0x10
    Push(c, c.ebx);  // 00624DA8 push ebx
    c.ebx = 0u;  // 00624DA9 xor ebx, ebx
    Push(c, c.esi);  // 00624DAB push esi
    W32(c.esp + 0xCu, c.ebx);  // 00624DAC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00624DB0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00624DB4 mov [esp+0x14], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00624DB8 mov [esp+0x20], ebx
    c.esi = 0xA106E9BDu;  // 00624DBC mov esi, 0xA106E9BD
loc_00624DC1:
    Push(c, 0x83AB78u);  // 00624DC1 push 0x83AB78
    c.ecx = c.esp + 0xCu;  // 00624DC6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00624DCF);  // 00624DCA call 0x0011EB50
    Push(c, c.ebx);  // 00624DCF push ebx
    c.eax = c.esp + 0x10u;  // 00624DD0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00624DD4 push eax
    c.ecx = c.esp + 0x10u;  // 00624DD5 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 00624DD9 push esi
    Push(c, c.ecx);  // 00624DDA push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00624DDB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00624DE5);  // 00624DE0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00624DE5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00624DE8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00624DEC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00624DF5);  // 00624DF0 call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00624DF5 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00624DFF);  // 00624DFA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00624DFF add esp, 0x04
    goto loc_00624DC1;  // 00624E02 jmp 0x00624DC1
}

// BroLvl_pianlupo_GetAI_Wait_axis_624E10 (00624E10): calls the script interface's GScr_GetAI ("axis"), Scr_Wait; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetAI_Wait_axis_624E10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00624E10 push 0xFFFFFFFF
    Push(c, 0x35519Cu);  // 00624E12 push 0x35519C
    c.eax = R32(c.fs_base);  // 00624E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00624E1D push eax
    W32(c.fs_base, c.esp);  // 00624E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00624E25 sub esp, 0x10
    Push(c, c.ebx);  // 00624E28 push ebx
    c.ebx = 0u;  // 00624E29 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 00624E2B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00624E2F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00624E33 mov [esp+0x10], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00624E37 mov [esp+0x1C], ebx
    goto loc_00624E40;  // 00624E3B jmp 0x00624E40
loc_00624E40:
    Push(c, 0x83208Cu);  // 00624E40 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 00624E45 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00624E4E);  // 00624E49 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00624E4E lea eax, [esp+0x04]
    Push(c, c.eax);  // 00624E52 push eax
    c.ecx = c.esp + 0xCu;  // 00624E53 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00624E57 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00624E58 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x00624E63);  // 00624E5D call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00624E63 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00624E66 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00624E6A mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00624E73);  // 00624E6E call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00624E73 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00624E7D);  // 00624E78 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00624E7D add esp, 0x04
    goto loc_00624E40;  // 00624E80 jmp 0x00624E40
}

// BroLvl_pianlupo_GetAI_Wait_axis (00624E3D): calls the script interface's GScr_GetAI ("axis"), Scr_Wait; sets to 1 the byte +0x24 of an object it holds (the level object for a notify)
void BroLvl_pianlupo_GetAI_Wait_axis(X86Context& c) {
    c.ecx = c.ecx;  // 00624E3D lea ecx, [ecx]
loc_00624E40:
    Push(c, 0x83208Cu);  // 00624E40 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 00624E45 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00624E4E);  // 00624E49 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00624E4E lea eax, [esp+0x04]
    Push(c, c.eax);  // 00624E52 push eax
    c.ecx = c.esp + 0xCu;  // 00624E53 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00624E57 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00624E58 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x00624E63);  // 00624E5D call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00624E63 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00624E66 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00624E6A mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00624E73);  // 00624E6E call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00624E73 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00624E7D);  // 00624E78 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00624E7D add esp, 0x04
    goto loc_00624E40;  // 00624E80 jmp 0x00624E40
}

// BroLvl_pianlupo_Call (00627250): calls 0x626DD0
void BroLvl_pianlupo_Call(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00627250 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00627254 push eax
    Push(c, c.ecx);  // 00627255 push ecx
    c.ecx = R32(0x922E84u);  // 00627256 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0062725C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0062725E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00627262 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 00627264 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 0062726A push edx
    Push(c, c.ecx);  // 0062726B push ecx
    c.ecx = c.esp;  // 0062726C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062726E mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 00627272 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0062727C);  // 00627277 call 0x0011D5E0
    c.eax = R32(c.esp + 0x18u);  // 0062727C mov eax, [esp+0x18]
    Push(c, c.eax);  // 00627280 push eax
    Push(c, c.ecx);  // 00627281 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00627282 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00627286 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00627288 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0062728C mov [eax], ecx
    CallAt(c, 0x00626DD0, 0x00627293);  // 0062728E call 0x00626DD0
    c.esp = c.esp + 0x18u;  // 00627293 add esp, 0x18
    return Ret(c);  // 00627296 ret
}

// BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone (00627AB0): calls DynArray_ReserveString_PROLOGUE, the script interface's GScr_FindZone, a tail jump to Scr_WaitOnObject
void BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone(X86Context& c) {
    Push(c, c.esi);  // 00627AB0 push esi
    c.esi = R32(0x921F04u);  // 00627AB1 mov esi, [0x00921F04]
    c.eax = R32(c.esi + 0x984u);  // 00627AB7 mov eax, [esi+0x984]
    c.esi = c.esi + 0x97Cu;  // 00627ABD add esi, 0x97C
    Push(c, c.edi);  // 00627AC3 push edi
    c.edi = R32(c.esp + 0xCu);  // 00627AC4 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 00627ACA jb 0x00627ADB
        c.ecx = c.edi + 0x4u;  // 00627ACC lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00627ACF push ecx
        c.edx = c.edi + 0x1u;  // 00627AD0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 00627AD3 push edx
        c.ecx = c.esi;  // 00627AD4 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00627ADB);  // 00627AD6 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 00627ADB mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 00627ADD lea eax, [eax+edi*4]
    Push(c, c.eax);  // 00627AE0 push eax
    CallAt(c, R32(0x922494u), 0x00627AE7);  // 00627AE1 call [0x00922494]
    c.ecx = R32(0x921F04u);  // 00627AE7 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00627AED add esp, 0x04
    W32(c.ecx + 0x844u, c.eax);  // 00627AF0 mov [ecx+0x844], eax
    c.edx = R32(0x921F04u);  // 00627AF6 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x844u);  // 00627AFC mov eax, [edx+0x844]
    c.edi = Pop(c);  // 00627B02 pop edi
    c.esi = Pop(c);  // 00627B03 pop esi
    W32(c.esp + 0x4u, c.eax);  // 00627B04 mov [esp+0x04], eax
    return Jump(c, 0x0011E780);  // 00627B08 jmp 0x0011E780
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00604330) { decomp::BroLvl_pianlupo_EndOnString_ScrWait_NotifyName_death(ctx); }
DECOMP_FUNC(006047F5) { decomp::BroLvl_pianlupo_GetEntArray_ActorUseTurret_ev8_bunker_mg(ctx); }
DECOMP_FUNC(00606D30) { decomp::BroLvl_pianlupo_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(0060A4A0) { decomp::BroLvl_pianlupo_Wait_MusicPlay_60A4A0(ctx); }
DECOMP_FUNC(0060FA00) { decomp::BroLvl_pianlupo_Wait_PlaySoundWithNotify_SQD_DEN_CHA_01_NiceShooti(ctx); }
DECOMP_FUNC(00624D90) { decomp::BroLvl_pianlupo_GetEntArray_Wait_script_vehicle(ctx); }
DECOMP_FUNC(00624E10) { decomp::BroLvl_pianlupo_GetAI_Wait_axis_624E10(ctx); }
DECOMP_FUNC(00624E3D) { decomp::BroLvl_pianlupo_GetAI_Wait_axis(ctx); }
DECOMP_FUNC(00627250) { decomp::BroLvl_pianlupo_Call(ctx); }
DECOMP_FUNC(00627AB0) { decomp::BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone(ctx); }
