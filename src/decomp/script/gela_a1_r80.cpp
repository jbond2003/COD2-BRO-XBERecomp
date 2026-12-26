// script / GELA mission section, agent 1 round 80: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_gela_ExitBeachCleanup_WaitFrames_5BF920 (005BF920): the texts exit beach - delete all vehicles, stop mortars, stop cruisers, delete cruisers, stop event 2 drone death, delete drones, path_event03_shrimp_lci_docked, stop c47s, stop searchlights, stop flak, stop tracers, gela_dyn_vehicles1, gela_dyn_vehicles2; calls Scr_HashName, ScriptString_FromText, Scr_GetArgIntPair, Scr_WaitFrames, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump; the script interface's 0x9221A4; an SEH frame
void BroLvl_gela_ExitBeachCleanup_WaitFrames_5BF920(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005BF920 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BF926 push 0xFFFFFFFF
    Push(c, 0x34F19Du);  // 005BF928 push 0x34F19D
    Push(c, c.eax);  // 005BF92D push eax
    c.eax = R32(0x921EBCu);  // 005BF92E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005BF933 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005BF93A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 005BF93F push esi
    if (ua != 0) {  // 005BF940 jz 0x005BF947
        c.esi = c.eax + 0x4u;  // 005BF942 lea esi, [eax+0x04]
        goto loc_005BF949;  // 005BF945 jmp 0x005BF949
    }
    c.esi = 0u;  // 005BF947 xor esi, esi
loc_005BF949:
    c.eax = c.esp + 0x4u;  // 005BF949 lea eax, [esp+0x04]
    Push(c, 0x808DE4u);  // 005BF94D push 0x808DE4
    Push(c, c.eax);  // 005BF952 push eax
    CallAt(c, 0x0011D890, 0x005BF958);  // 005BF953 call 0x0011D890
    c.eax = R32(c.eax);  // 005BF958 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BF95A mov ecx, [esi]
    Push(c, c.eax);  // 005BF95C push eax
    Push(c, c.ecx);  // 005BF95D push ecx
    CallAt(c, R32(0x9221A4u), 0x005BF964);  // 005BF95E call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BF964 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BF969 add esp, 0x10
    if (c.eax != 0) {  // 005BF96E jz 0x005BF975
        c.esi = c.eax + 0x4u;  // 005BF970 lea esi, [eax+0x04]
        goto loc_005BF977;  // 005BF973 jmp 0x005BF977
    }
    c.esi = 0u;  // 005BF975 xor esi, esi
loc_005BF977:
    c.ecx = c.esp + 0x4u;  // 005BF977 lea ecx, [esp+0x04]
    Push(c, 0x808EE4u);  // 005BF97B push 0x808EE4
    Push(c, c.ecx);  // 005BF980 push ecx
    CallAt(c, 0x0011D890, 0x005BF986);  // 005BF981 call 0x0011D890
    c.eax = R32(c.eax);  // 005BF986 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BF988 mov ecx, [esi]
    Push(c, c.eax);  // 005BF98A push eax
    Push(c, c.ecx);  // 005BF98B push ecx
    CallAt(c, R32(0x9221A4u), 0x005BF992);  // 005BF98C call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BF992 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BF997 add esp, 0x10
    if (c.eax != 0) {  // 005BF99C jz 0x005BF9A3
        c.esi = c.eax + 0x4u;  // 005BF99E lea esi, [eax+0x04]
        goto loc_005BF9A5;  // 005BF9A1 jmp 0x005BF9A5
    }
    c.esi = 0u;  // 005BF9A3 xor esi, esi
loc_005BF9A5:
    c.edx = c.esp + 0x4u;  // 005BF9A5 lea edx, [esp+0x04]
    Push(c, 0x808FB4u);  // 005BF9A9 push 0x808FB4
    Push(c, c.edx);  // 005BF9AE push edx
    CallAt(c, 0x0011D890, 0x005BF9B4);  // 005BF9AF call 0x0011D890
    c.eax = R32(c.eax);  // 005BF9B4 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BF9B6 mov ecx, [esi]
    Push(c, c.eax);  // 005BF9B8 push eax
    Push(c, c.ecx);  // 005BF9B9 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BF9C0);  // 005BF9BA call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BF9C0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BF9C5 add esp, 0x10
    if (c.eax != 0) {  // 005BF9CA jz 0x005BF9D1
        c.esi = c.eax + 0x4u;  // 005BF9CC lea esi, [eax+0x04]
        goto loc_005BF9D3;  // 005BF9CF jmp 0x005BF9D3
    }
    c.esi = 0u;  // 005BF9D1 xor esi, esi
loc_005BF9D3:
    c.eax = c.esp + 0x4u;  // 005BF9D3 lea eax, [esp+0x04]
    Push(c, 0x808D1Cu);  // 005BF9D7 push 0x808D1C
    Push(c, c.eax);  // 005BF9DC push eax
    CallAt(c, 0x0011D890, 0x005BF9E2);  // 005BF9DD call 0x0011D890
    c.eax = R32(c.eax);  // 005BF9E2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BF9E4 mov ecx, [esi]
    Push(c, c.eax);  // 005BF9E6 push eax
    Push(c, c.ecx);  // 005BF9E7 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BF9EE);  // 005BF9E8 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BF9EE mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BF9F3 add esp, 0x10
    if (c.eax != 0) {  // 005BF9F8 jz 0x005BF9FF
        c.esi = c.eax + 0x4u;  // 005BF9FA lea esi, [eax+0x04]
        goto loc_005BFA01;  // 005BF9FD jmp 0x005BFA01
    }
    c.esi = 0u;  // 005BF9FF xor esi, esi
loc_005BFA01:
    c.ecx = c.esp + 0x4u;  // 005BFA01 lea ecx, [esp+0x04]
    Push(c, 0x808F98u);  // 005BFA05 push 0x808F98
    Push(c, c.ecx);  // 005BFA0A push ecx
    CallAt(c, 0x0011D890, 0x005BFA10);  // 005BFA0B call 0x0011D890
    c.eax = R32(c.eax);  // 005BFA10 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFA12 mov ecx, [esi]
    Push(c, c.eax);  // 005BFA14 push eax
    Push(c, c.ecx);  // 005BFA15 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFA1C);  // 005BFA16 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BFA1C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BFA21 add esp, 0x10
    if (c.eax != 0) {  // 005BFA26 jz 0x005BFA2D
        c.esi = c.eax + 0x4u;  // 005BFA28 lea esi, [eax+0x04]
        goto loc_005BFA2F;  // 005BFA2B jmp 0x005BFA2F
    }
    c.esi = 0u;  // 005BFA2D xor esi, esi
loc_005BFA2F:
    c.edx = c.esp + 0x4u;  // 005BFA2F lea edx, [esp+0x04]
    Push(c, 0x808F88u);  // 005BFA33 push 0x808F88
    Push(c, c.edx);  // 005BFA38 push edx
    CallAt(c, 0x0011D890, 0x005BFA3E);  // 005BFA39 call 0x0011D890
    c.eax = R32(c.eax);  // 005BFA3E mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFA40 mov ecx, [esi]
    Push(c, c.eax);  // 005BFA42 push eax
    Push(c, c.ecx);  // 005BFA43 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFA4A);  // 005BFA44 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BFA4A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BFA4F add esp, 0x10
    if (c.eax != 0) {  // 005BFA54 jz 0x005BFA5B
        c.esi = c.eax + 0x4u;  // 005BFA56 lea esi, [eax+0x04]
        goto loc_005BFA5D;  // 005BFA59 jmp 0x005BFA5D
    }
    c.esi = 0u;  // 005BFA5B xor esi, esi
loc_005BFA5D:
    Push(c, c.ecx);  // 005BFA5D push ecx
    c.ecx = c.esp;  // 005BFA5E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005BFA60 mov [esp+0x08], esp
    Push(c, 0x808F68u);  // 005BFA64 push 0x808F68
    CallAt(c, 0x0011EB50, 0x005BFA6E);  // 005BFA69 call 0x0011EB50
    Push(c, c.ecx);  // 005BFA6E push ecx
    c.ecx = R32(c.esi);  // 005BFA6F mov ecx, [esi]
    c.eax = c.esp;  // 005BFA71 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BFA73 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005BFA77 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x005BFA7E);  // 005BFA79 call 0x0013DDF0
    c.eax = R32(0x921EBCu);  // 005BFA7E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005BFA83 add esp, 0x08
    if (c.eax != 0) {  // 005BFA88 jz 0x005BFA8F
        c.esi = c.eax + 0x4u;  // 005BFA8A lea esi, [eax+0x04]
        goto loc_005BFA91;  // 005BFA8D jmp 0x005BFA91
    }
    c.esi = 0u;  // 005BFA8F xor esi, esi
loc_005BFA91:
    c.edx = c.esp + 0x4u;  // 005BFA91 lea edx, [esp+0x04]
    Push(c, 0x808D10u);  // 005BFA95 push 0x808D10
    Push(c, c.edx);  // 005BFA9A push edx
    CallAt(c, 0x0011D890, 0x005BFAA0);  // 005BFA9B call 0x0011D890
    c.eax = R32(c.eax);  // 005BFAA0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFAA2 mov ecx, [esi]
    Push(c, c.eax);  // 005BFAA4 push eax
    Push(c, c.ecx);  // 005BFAA5 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFAAC);  // 005BFAA6 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BFAAC mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BFAB1 add esp, 0x10
    if (c.eax != 0) {  // 005BFAB6 jz 0x005BFABD
        c.esi = c.eax + 0x4u;  // 005BFAB8 lea esi, [eax+0x04]
        goto loc_005BFABF;  // 005BFABB jmp 0x005BFABF
    }
    c.esi = 0u;  // 005BFABD xor esi, esi
loc_005BFABF:
    c.eax = c.esp + 0x4u;  // 005BFABF lea eax, [esp+0x04]
    Push(c, 0x808AF4u);  // 005BFAC3 push 0x808AF4
    Push(c, c.eax);  // 005BFAC8 push eax
    CallAt(c, 0x0011D890, 0x005BFACE);  // 005BFAC9 call 0x0011D890
    c.eax = R32(c.eax);  // 005BFACE mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFAD0 mov ecx, [esi]
    Push(c, c.eax);  // 005BFAD2 push eax
    Push(c, c.ecx);  // 005BFAD3 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFADA);  // 005BFAD4 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BFADA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BFADF add esp, 0x10
    if (c.eax != 0) {  // 005BFAE4 jz 0x005BFAEB
        c.esi = c.eax + 0x4u;  // 005BFAE6 lea esi, [eax+0x04]
        goto loc_005BFAED;  // 005BFAE9 jmp 0x005BFAED
    }
    c.esi = 0u;  // 005BFAEB xor esi, esi
loc_005BFAED:
    c.ecx = c.esp + 0x4u;  // 005BFAED lea ecx, [esp+0x04]
    Push(c, 0x808F5Cu);  // 005BFAF1 push 0x808F5C
    Push(c, c.ecx);  // 005BFAF6 push ecx
    CallAt(c, 0x0011D890, 0x005BFAFC);  // 005BFAF7 call 0x0011D890
    c.eax = R32(c.eax);  // 005BFAFC mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFAFE mov ecx, [esi]
    Push(c, c.eax);  // 005BFB00 push eax
    Push(c, c.ecx);  // 005BFB01 push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFB08);  // 005BFB02 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005BFB08 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005BFB0D add esp, 0x10
    if (c.eax != 0) {  // 005BFB12 jz 0x005BFB19
        c.esi = c.eax + 0x4u;  // 005BFB14 lea esi, [eax+0x04]
        goto loc_005BFB1B;  // 005BFB17 jmp 0x005BFB1B
    }
    c.esi = 0u;  // 005BFB19 xor esi, esi
loc_005BFB1B:
    c.edx = c.esp + 0x8u;  // 005BFB1B lea edx, [esp+0x08]
    Push(c, 0x808B08u);  // 005BFB1F push 0x808B08
    Push(c, c.edx);  // 005BFB24 push edx
    CallAt(c, 0x0011D890, 0x005BFB2A);  // 005BFB25 call 0x0011D890
    c.eax = R32(c.eax);  // 005BFB2A mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BFB2C mov ecx, [esi]
    Push(c, c.eax);  // 005BFB2E push eax
    Push(c, c.ecx);  // 005BFB2F push ecx
    CallAt(c, R32(0x9221A4u), 0x005BFB36);  // 005BFB30 call [0x009221A4]
    Push(c, 0x0u);  // 005BFB36 push 0x00
    CallAt(c, 0x0011E540, 0x005BFB3D);  // 005BFB38 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 005BFB3D add esp, 0x10
    c.ecx = c.esp;  // 005BFB40 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005BFB42 mov [esp+0x08], esp
    Push(c, 0x808F48u);  // 005BFB46 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005BFB50);  // 005BFB4B call 0x0011EB50
    Push(c, c.ecx);  // 005BFB50 push ecx
    c.ecx = c.esp;  // 005BFB51 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005BFB53 mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005BFB57 push 0x808F34
    W32(c.esp + 0x24u, 0x0u);  // 005BFB5C mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x005BFB69);  // 005BFB64 call 0x0011EB50
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005BFB69 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x005BD8D0, 0x005BFB76);  // 005BFB71 call 0x005BD8D0
    c.ecx = R32(c.esp + 0x18u);  // 005BFB76 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005BFB7A add esp, 0x08
    W32(c.fs_base, c.ecx);  // 005BFB7D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BFB84 pop esi
    c.esp = c.esp + 0x18u;  // 005BFB85 add esp, 0x18
    return Ret(c);  // 005BFB88 ret
}

// BroLvl_gela_Wait_5C14E0 (005C14E0): a piece of FUN_005c10c0 (+0x420); the texts BAN_BLO_KEL_Lookout, SQD_HAW_SIT_14_SecondFloo, SQD_KEL_SUP_06_LetEmHaveI, SQD_BLO_INA_01_FindCover, BAN_HAW_KEL_Keepmoving, BAN_BLO_ManImgood, BAN_KEL_HAW_Watchyourl, BAN_HAW_Firethatriflepr; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C, 0x922230; an SEH frame
void BroLvl_gela_Wait_5C14E0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005C14E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005C14E6 push 0xFFFFFFFF
    Push(c, 0x34F3B5u);  // 005C14E8 push 0x34F3B5
    Push(c, c.eax);  // 005C14ED push eax
    c.eax = R32(0x921EBCu);  // 005C14EE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005C14F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C14FA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005C14FF push esi
    if (ua != 0) {  // 005C1500 jz 0x005C1507
        c.eax = c.eax + 0x4u;  // 005C1502 add eax, 0x04
        goto loc_005C1509;  // 005C1505 jmp 0x005C1509
    }
    c.eax = 0u;  // 005C1507 xor eax, eax
loc_005C1509:
    c.eax = R32(c.eax);  // 005C1509 mov eax, [eax]
    Push(c, 0xA93EF4D9u);  // 005C150B push 0xA93EF4D9
    Push(c, c.eax);  // 005C1510 push eax
    CallAt(c, R32(0x922188u), 0x005C1517);  // 005C1511 call [0x00922188]
    Push(c, 0x40A00000u);  // 005C1517 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C1521);  // 005C151C call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C1521 add esp, 0x0C
    Push(c, 0x808948u);  // 005C1524 push 0x808948
    c.ecx = c.esp + 0x8u;  // 005C1529 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1532);  // 005C152D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C1532 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005C1537 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005C153D push 0x00
    Push(c, 0x0u);  // 005C153F push 0x00
    c.ecx = c.esp + 0xCu;  // 005C1541 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1545 push ecx
    Push(c, c.eax);  // 005C1546 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005C1547 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C1555);  // 005C154F call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C1555 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C1558 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C155B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C155F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1568);  // 005C1563 call 0x0011D640
    Push(c, 0x3F800000u);  // 005C1568 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C1573);  // 005C156D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1573 fadd [0x00808880]
    FstpF(c, c.esp);  // 005C1579 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C1581);  // 005C157C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C1581 add esp, 0x04
    Push(c, 0x80895Cu);  // 005C1584 push 0x80895C
    c.ecx = c.esp + 0x8u;  // 005C1589 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1592);  // 005C158D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C1592 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C1598 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C159E push 0x00
    Push(c, 0x0u);  // 005C15A0 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C15A2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C15A6 push ecx
    Push(c, c.eax);  // 005C15A7 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005C15A8 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C15B6);  // 005C15B0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C15B6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C15B9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C15BD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C15C6);  // 005C15C1 call 0x0011D640
    Push(c, 0x40000000u);  // 005C15C6 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C15D1);  // 005C15CB call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C15D1 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C15D7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C15DF);  // 005C15DA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C15DF add esp, 0x04
    Push(c, 0x80926Cu);  // 005C15E2 push 0x80926C
    c.ecx = c.esp + 0x8u;  // 005C15E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C15F0);  // 005C15EB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C15F0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C15F6 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C15FC push 0x00
    Push(c, 0x0u);  // 005C15FE push 0x00
    c.ecx = c.esp + 0xCu;  // 005C1600 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1604 push ecx
    Push(c, c.eax);  // 005C1605 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005C1606 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C1614);  // 005C160E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C1614 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1617 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C161B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1624);  // 005C161F call 0x0011D640
    Push(c, 0x3F800000u);  // 005C1624 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C162F);  // 005C1629 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808880u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C162F fadd [0x00808880]
    FstpF(c, c.esp);  // 005C1635 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C163D);  // 005C1638 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C163D add esp, 0x04
    Push(c, 0x7F5980u);  // 005C1640 push 0x7F5980
    c.ecx = c.esp + 0x8u;  // 005C1645 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C164E);  // 005C1649 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C164E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C1654 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C165A push 0x00
    Push(c, 0x0u);  // 005C165C push 0x00
    c.ecx = c.esp + 0xCu;  // 005C165E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1662 push ecx
    Push(c, c.eax);  // 005C1663 push eax
    W32(c.esp + 0x24u, 0x3u);  // 005C1664 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C1672);  // 005C166C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C1672 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1675 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C1679 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C1682);  // 005C167D call 0x0011D640
    Push(c, 0x40000000u);  // 005C1682 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C168D);  // 005C1687 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C168D fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C1693 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C169B);  // 005C1696 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C169B add esp, 0x04
    Push(c, 0x809254u);  // 005C169E push 0x809254
    c.ecx = c.esp + 0x8u;  // 005C16A3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C16AC);  // 005C16A7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C16AC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C16B2 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C16B8 push 0x00
    Push(c, 0x0u);  // 005C16BA push 0x00
    c.ecx = c.esp + 0xCu;  // 005C16BC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C16C0 push ecx
    Push(c, c.eax);  // 005C16C1 push eax
    W32(c.esp + 0x24u, 0x4u);  // 005C16C2 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C16D0);  // 005C16CA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C16D0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C16D3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C16D7 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C16E0);  // 005C16DB call 0x0011D640
    Push(c, 0x40000000u);  // 005C16E0 push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C16EB);  // 005C16E5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C16EB fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C16F1 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C16F9);  // 005C16F4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C16F9 add esp, 0x04
    Push(c, 0x809020u);  // 005C16FC push 0x809020
    c.ecx = c.esp + 0x8u;  // 005C1701 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C170A);  // 005C1705 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C170A mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005C1710 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005C1716 push 0x00
    Push(c, 0x0u);  // 005C1718 push 0x00
    c.ecx = c.esp + 0xCu;  // 005C171A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C171E push ecx
    Push(c, c.eax);  // 005C171F push eax
    W32(c.esp + 0x24u, 0x5u);  // 005C1720 mov dword ptr [esp+0x24], 0x05
    CallAt(c, R32(0x92220Cu), 0x005C172E);  // 005C1728 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C172E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C1731 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C1735 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C173E);  // 005C1739 call 0x0011D640
    Push(c, 0x40000000u);  // 005C173E push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C1749);  // 005C1743 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C1749 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C174F fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C1757);  // 005C1752 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C1757 add esp, 0x04
    Push(c, 0x80923Cu);  // 005C175A push 0x80923C
    c.ecx = c.esp + 0x8u;  // 005C175F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C1768);  // 005C1763 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C1768 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C176E mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C1774 push 0x00
    W32(c.esp + 0x18u, 0x6u);  // 005C1776 mov dword ptr [esp+0x18], 0x06
    Push(c, 0x0u);  // 005C177E push 0x00
    c.ecx = c.esp + 0xCu;  // 005C1780 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C1784 push ecx
    Push(c, c.eax);  // 005C1785 push eax
    CallAt(c, R32(0x92220Cu), 0x005C178C);  // 005C1786 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C178C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005C178F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005C1793 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C179C);  // 005C1797 call 0x0011D640
    Push(c, 0x40000000u);  // 005C179C push 0x40000000
    CallAt(c, R32(0x922230u), 0x005C17A7);  // 005C17A1 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x805AF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C17A7 fadd [0x00805AF8]
    FstpF(c, c.esp);  // 005C17AD fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C17B5);  // 005C17B0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C17B5 add esp, 0x04
    Push(c, 0x808A80u);  // 005C17B8 push 0x808A80
    c.ecx = c.esp + 0xCu;  // 005C17BD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C17C6);  // 005C17C1 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C17C6 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C17CC mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C17D2 push 0x00
    Push(c, 0x0u);  // 005C17D4 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C17D6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C17DA push ecx
    Push(c, c.eax);  // 005C17DB push eax
    W32(c.esp + 0x24u, 0x7u);  // 005C17DC mov dword ptr [esp+0x24], 0x07
    CallAt(c, R32(0x92220Cu), 0x005C17EA);  // 005C17E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C17EA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C17ED lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005C17F1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005C17FA);  // 005C17F5 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005C17FA mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C17FE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C1805 pop esi
    c.esp = c.esp + 0x14u;  // 005C1806 add esp, 0x14
    return Ret(c);  // 005C1809 ret
}

// BroLvl_gela_Event1FuelDock_WaitLoop_5C985D (005C985D): a piece of BroLvl_gela_Event1FuelDock (+0x2FD); the texts fire_nightsmk_a150_xxlg_a, event2 complete; calls DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Free; the script interface's 0x922568, 0x922B90, 0x922558, 0x9221DC, 0x922540, 0x9221F4; a loop
void BroLvl_gela_Event1FuelDock_WaitLoop_5C985D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005C985D lea ecx, [ecx]
loc_005C9860:
    ua = c.esi; ub = c.edi;
    Push(c, c.ebx);  // 005C9862 push ebx
    Push(c, c.ecx);  // 005C9863 push ecx
    c.eax = c.esp;  // 005C9864 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005C9866 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 005C986A mov [eax], ebp
    if (ua >= ub) {  // 005C986C jb 0x005C9883
        c.eax = c.esi + 0x1u;  // 005C986E lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005C9871 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005C9874 push ecx
        Push(c, c.eax);  // 005C9875 push eax
        c.ecx = c.esp + 0x28u;  // 005C9876 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005C987F);  // 005C987A call 0x00015A90
        c.edi = R32(c.esp + 0x28u);  // 005C987F mov edi, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x20u);  // 005C9883 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 005C9887 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005C988A mov eax, [eax]
    Push(c, c.ecx);  // 005C988C push ecx
    c.ecx = c.esp;  // 005C988D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C988F mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 005C9893 mov [ecx], eax
    CallAt(c, 0x001285E0, 0x005C989A);  // 005C9895 call 0x001285E0
    c.esp = c.esp + 0xCu;  // 005C989A add esp, 0x0C
    c.esi = c.esi + 1u;  // 005C989D inc esi
    c.eax = 0u;  // 005C989E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C98A2 setl al
    if (c.eax != 0) goto loc_005C9860;  // 005C98A7 jnz 0x005C9860
    c.ebx = 0u;  // 005C98A9 xor ebx, ebx
    c.ecx = R32(c.esp + 0x2Cu);  // 005C98AB mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005C98AF xor eax, eax
    c.esi = 0u;  // 005C98B1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005C98B5 setnle al
    if (c.eax == c.ebx) goto loc_005C9901;  // 005C98BA jz 0x005C9901
    c.esp = c.esp;  // 005C98BC lea esp, [esp]
loc_005C98C0:
    if (c.esi < c.ecx) {  // 005C98C2 jnb 0x005C98CD
        c.ecx = R32(c.esp + 0x24u);  // 005C98C4 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 005C98C8 lea eax, [ecx+esi*4]
        goto loc_005C98E5;  // 005C98CB jmp 0x005C98E5
    }
    c.eax = c.esi + 0x1u;  // 005C98CD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C98D0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C98D3 push edx
    Push(c, c.eax);  // 005C98D4 push eax
    c.ecx = c.esp + 0x2Cu;  // 005C98D5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005C98DE);  // 005C98D9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 005C98DE mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 005C98E2 lea eax, [eax+esi*4]
loc_005C98E5:
    c.eax = R32(c.eax);  // 005C98E5 mov eax, [eax]
    Push(c, c.eax);  // 005C98E7 push eax
    CallAt(c, R32(0x922568u), 0x005C98EE);  // 005C98E8 call [0x00922568]
    c.ecx = R32(c.esp + 0x30u);  // 005C98EE mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 005C98F2 add esp, 0x04
    c.esi = c.esi + 1u;  // 005C98F5 inc esi
    c.eax = 0u;  // 005C98F6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005C98FA setl al
    if (c.eax != c.ebx) goto loc_005C98C0;  // 005C98FF jnz 0x005C98C0
loc_005C9901:
    Push(c, 0x3DCCCCCDu);  // 005C9901 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C990B);  // 005C9906 call 0x0011E4F0
    c.eax = 0u;  // 005C990B xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C990D add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9912 setnle al
    if (c.eax == c.ebx) goto loc_005C99CB;  // 005C9917 jz 0x005C99CB
    c.ebp = 0u;  // 005C991D xor ebp, ebp
    c.esi = 0x1u;  // 005C991F mov esi, 0x01
loc_005C9924:
    c.xmm[0] = X86Xmm{};  // 005C9924 xorps xmm0, xmm0
    c.eax = c.esi - 0x1u;  // 005C9927 lea eax, [esi-0x01]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005C992C movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005C9932 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005C9938 movss [esp+0x50], xmm0
    if (ua < ub) {  // 005C993E jnb 0x005C9949
        c.ecx = R32(c.esp + 0x18u);  // 005C9940 mov ecx, [esp+0x18]
        c.ebx = c.ecx + c.ebp * 1;  // 005C9944 lea ebx, [ecx+ebp*1]
        goto loc_005C9962;  // 005C9947 jmp 0x005C9962
    }
    c.edx = c.esi + 0x3u;  // 005C9949 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005C994C push edx
    Push(c, c.esi);  // 005C994D push esi
    c.ecx = c.esp + 0x20u;  // 005C994E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005C9957);  // 005C9952 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005C9957 mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 005C995B mov edi, [esp+0x20]
    c.ebx = c.eax + c.ebp * 1;  // 005C995F lea ebx, [eax+ebp*1]
loc_005C9962:
    c.ecx = R32(c.ebx);  // 005C9962 mov ecx, [ebx]
    Push(c, c.ecx);  // 005C9964 push ecx
    CallAt(c, R32(0x922B90u), 0x005C996B);  // 005C9965 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005C996B add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005C996E cvtsi2ss xmm0, eax
    c.eax = c.esi - 0x1u;  // 005C9972 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 005C9975 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C997A movss [esp+0x10], xmm0
    if (ua >= ub) {  // 005C9980 jb 0x005C999B
        c.edx = c.esi + 0x3u;  // 005C9982 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005C9985 push edx
        Push(c, c.esi);  // 005C9986 push esi
        c.ecx = c.esp + 0x20u;  // 005C9987 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005C9990);  // 005C998B call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 005C9990 mov eax, [esp+0x18]
        c.edi = R32(c.esp + 0x20u);  // 005C9994 mov edi, [esp+0x20]
        c.ebx = c.eax + c.ebp * 1;  // 005C9998 lea ebx, [eax+ebp*1]
    }
    c.edx = R32(c.esp + 0x10u);  // 005C999B mov edx, [esp+0x10]
    c.eax = R32(c.ebx);  // 005C999F mov eax, [ebx]
    c.ecx = c.esp + 0x48u;  // 005C99A1 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005C99A5 push ecx
    Push(c, c.edx);  // 005C99A6 push edx
    Push(c, c.eax);  // 005C99A7 push eax
    CallAt(c, R32(0x922558u), 0x005C99AE);  // 005C99A8 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005C99AE add esp, 0x0C
    c.esi = c.esi + 1u;  // 005C99B1 inc esi
    c.ecx = 0u;  // 005C99B2 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005C99B4 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005C99B7 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 005C99BC setl cl
    c.eax = c.ecx;  // 005C99BF mov eax, ecx
    if (c.eax != 0) goto loc_005C9924;  // 005C99C3 jnz 0x005C9924
    c.ebx = 0u;  // 005C99C9 xor ebx, ebx
loc_005C99CB:
    Push(c, 0x80A490u);  // 005C99CB push 0x80A490
    c.ecx = c.esp + 0x14u;  // 005C99D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C99D9);  // 005C99D4 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 005C99D9 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 005C99DD push ebx
    Push(c, c.ebx);  // 005C99DE push ebx
    Push(c, c.ebx);  // 005C99DF push ebx
    c.edx = c.esp + 0x1Cu;  // 005C99E0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C99E4 push edx
    Push(c, c.eax);  // 005C99E5 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 005C99E6 mov byte ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x9221DCu), 0x005C99F1);  // 005C99EB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C99F1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C99F4 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005C99F8 mov ebp, eax
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005C99FA mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005C9A04);  // 005C99FF call 0x0011D640
    Push(c, 0x40000000u);  // 005C9A04 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C9A0E);  // 005C9A09 call 0x0011E4F0
    c.eax = 0u;  // 005C9A0E xor eax, eax
    c.esp = c.esp + 0x4u;  // 005C9A10 add esp, 0x04
    c.esi = 0u;  // 005C9A13 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 005C9A17 setnle al
    if (c.eax == c.ebx) goto loc_005C9A61;  // 005C9A1C jz 0x005C9A61
    c.edi = c.edi;  // 005C9A1E mov edi, edi
loc_005C9A20:
    if (c.esi < c.edi) {  // 005C9A22 jnb 0x005C9A2D
        c.ecx = R32(c.esp + 0x18u);  // 005C9A24 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 005C9A28 lea eax, [ecx+esi*4]
        goto loc_005C9A49;  // 005C9A2B jmp 0x005C9A49
    }
    c.eax = c.esi + 0x1u;  // 005C9A2D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005C9A30 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005C9A33 push edx
    Push(c, c.eax);  // 005C9A34 push eax
    c.ecx = c.esp + 0x20u;  // 005C9A35 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005C9A3E);  // 005C9A39 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005C9A3E mov eax, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 005C9A42 mov edi, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 005C9A46 lea eax, [eax+esi*4]
loc_005C9A49:
    c.eax = R32(c.eax);  // 005C9A49 mov eax, [eax]
    Push(c, c.eax);  // 005C9A4B push eax
    CallAt(c, R32(0x922540u), 0x005C9A52);  // 005C9A4C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005C9A52 add esp, 0x04
    c.esi = c.esi + 1u;  // 005C9A55 inc esi
    c.eax = 0u;  // 005C9A56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C9A5A setl al
    if (c.eax != c.ebx) goto loc_005C9A20;  // 005C9A5F jnz 0x005C9A20
loc_005C9A61:
    c.eax = R32(0x921EBCu);  // 005C9A61 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005C9A68 jz 0x005C9A6F
        c.ecx = c.eax + 0x4u;  // 005C9A6A lea ecx, [eax+0x04]
        goto loc_005C9A71;  // 005C9A6D jmp 0x005C9A71
    }
    c.ecx = 0u;  // 005C9A6F xor ecx, ecx
loc_005C9A71:
    Push(c, 0x80A480u);  // 005C9A71 push 0x80A480
    Push(c, c.ecx);  // 005C9A76 push ecx
    c.ecx = R32(c.ecx);  // 005C9A77 mov ecx, [ecx]
    c.eax = c.esp;  // 005C9A79 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C9A7B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005C9A7F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005C9A86);  // 005C9A81 call 0x0011E750
    Push(c, c.ebp);  // 005C9A86 push ebp
    CallAt(c, R32(0x9221F4u), 0x005C9A8D);  // 005C9A87 call [0x009221F4]
    c.eax = R32(c.esp + 0x30u);  // 005C9A8D mov eax, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 005C9A91 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005C9A96 mov byte ptr [esp+0x68], 0x01
    if (ua != ub) {  // 005C9A9B jz 0x005C9AA6
        Push(c, c.eax);  // 005C9A9D push eax
        CallAt(c, 0x002F5E10, 0x005C9AA3);  // 005C9A9E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AA3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005C9AA6 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 005C9AAC mov byte ptr [esp+0x68], 0x00
    if (ua != ub) {  // 005C9AB1 jz 0x005C9ABC
        Push(c, c.eax);  // 005C9AB3 push eax
        CallAt(c, 0x002F5E10, 0x005C9AB9);  // 005C9AB4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AB9 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 005C9ABC mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 005C9AC2 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != ub) {  // 005C9ACA jz 0x005C9AD5
        Push(c, c.eax);  // 005C9ACC push eax
        CallAt(c, 0x002F5E10, 0x005C9AD2);  // 005C9ACD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C9AD2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 005C9AD5 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 005C9AD9 pop edi
    c.esi = Pop(c);  // 005C9ADA pop esi
    c.ebp = Pop(c);  // 005C9ADB pop ebp
    W32(c.fs_base, c.ecx);  // 005C9ADC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C9AE3 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005C9AE4 add esp, 0x5C
    return Ret(c);  // 005C9AE7 ret
}

// BroLvl_gela_Event2DevTeam_WaitNotifyLoop_5CB570 (005CB570): the texts npc_evnt02_dev_team, finished spawning; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, ScrField_deathanim, Scr_Free; the script interface's 0x922520, 0x922DF4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event2DevTeam_WaitNotifyLoop_5CB570(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CB570 push 0xFFFFFFFF
    Push(c, 0x34FDFDu);  // 005CB572 push 0x34FDFD
    c.eax = R32(c.fs_base);  // 005CB577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CB57D push eax
    W32(c.fs_base, c.esp);  // 005CB57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005CB585 sub esp, 0x1C
    Push(c, c.ebx);  // 005CB588 push ebx
    Push(c, c.ebp);  // 005CB589 push ebp
    Push(c, c.esi);  // 005CB58A push esi
    Push(c, c.edi);  // 005CB58B push edi
    c.edi = 0u;  // 005CB58C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 005CB58E mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 005CB592 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005CB596 mov [esp+0x28], edi
    c.esi = 0u;  // 005CB59A xor esi, esi
    W32(c.esp + 0x34u, c.edi);  // 005CB59C mov [esp+0x34], edi
    W32(c.esp + 0x14u, c.esi);  // 005CB5A0 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.edi);  // 005CB5A4 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005CB5A8 mov [esp+0x1C], edi
    c.ebx = 0x1u;  // 005CB5AC mov ebx, 0x01
    Push(c, 0x80A81Cu);  // 005CB5B1 push 0x80A81C
    c.ecx = c.esp + 0x14u;  // 005CB5B6 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB5BA mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011EB50, 0x005CB5C3);  // 005CB5BE call 0x0011EB50
    Push(c, c.edi);  // 005CB5C3 push edi
    c.ecx = c.esp + 0x24u;  // 005CB5C4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CB5C8 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CB5C9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CB5CE push eax
    c.edx = c.esp + 0x1Cu;  // 005CB5CF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CB5D3 push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005CB5D4 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x005CB5DE);  // 005CB5D9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CB5DE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CB5E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005CB5E5 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005CB5EE);  // 005CB5E9 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005CB5EE mov ecx, [esp+0x28]
    c.eax = 0u;  // 005CB5F2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005CB5F6 setnle al
    if (c.eax == c.edi) goto loc_005CB77C;  // 005CB5FB jz 0x005CB77C
    c.ebp = 0u;  // 005CB601 xor ebp, ebp
    c.esi = c.ebx;  // 005CB603 mov esi, ebx
loc_005CB605:
    c.ebx = c.esi - 0x1u;  // 005CB605 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005CB60A jnb 0x005CB614
        c.eax = R32(c.esp + 0x20u);  // 005CB60C mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 005CB610 add eax, ebp
        goto loc_005CB629;  // 005CB612 jmp 0x005CB629
    }
    c.ecx = c.esi + 0x3u;  // 005CB614 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CB617 push ecx
    Push(c, c.esi);  // 005CB618 push esi
    c.ecx = c.esp + 0x28u;  // 005CB619 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005CB622);  // 005CB61D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005CB622 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 005CB626 lea eax, [edx+ebp*1]
loc_005CB629:
    c.eax = R32(c.eax);  // 005CB629 mov eax, [eax]
    Push(c, c.edi);  // 005CB62B push edi
    Push(c, c.eax);  // 005CB62C push eax
    CallAt(c, R32(0x922520u), 0x005CB633);  // 005CB62D call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005CB633 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x24u);  // 005CB637 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005CB63B add esp, 0x08
    if (c.ebx < c.eax) {  // 005CB640 jnb 0x005CB64B
        c.eax = R32(c.esp + 0x14u);  // 005CB642 mov eax, [esp+0x14]
        c.edi = c.eax + c.ebp * 1;  // 005CB646 lea edi, [eax+ebp*1]
        goto loc_005CB660;  // 005CB649 jmp 0x005CB660
    }
    c.ecx = c.esi + 0x3u;  // 005CB64B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CB64E push ecx
    Push(c, c.esi);  // 005CB64F push esi
    c.ecx = c.esp + 0x1Cu;  // 005CB650 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005CB659);  // 005CB654 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005CB659 mov edx, [esp+0x14]
    c.edi = c.edx + c.ebp * 1;  // 005CB65D lea edi, [edx+ebp*1]
loc_005CB660:
    c.ecx = R32(c.esp + 0x10u);  // 005CB660 mov ecx, [esp+0x10]
    c.eax = c.edi;  // 005CB664 mov eax, edi
    W32(c.eax, c.ecx);  // 005CB666 mov [eax], ecx
    if (c.ebx >= R32(c.esp + 0x1Cu)) {  // 005CB66C jb 0x005CB683
        c.edx = c.esi + 0x3u;  // 005CB66E lea edx, [esi+0x03]
        Push(c, c.edx);  // 005CB671 push edx
        Push(c, c.esi);  // 005CB672 push esi
        c.ecx = c.esp + 0x1Cu;  // 005CB673 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005CB67C);  // 005CB677 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005CB67C mov eax, [esp+0x14]
        c.edi = c.eax + c.ebp * 1;  // 005CB680 lea edi, [eax+ebp*1]
    }
    Push(c, 0x7F6000u);  // 005CB683 push 0x7F6000
    Push(c, c.ecx);  // 005CB688 push ecx
    c.eax = c.edi;  // 005CB689 mov eax, edi
    c.edx = R32(c.eax);  // 005CB68B mov edx, [eax]
    c.ecx = c.esp;  // 005CB68D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CB68F mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 005CB693 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005CB69A);  // 005CB695 call 0x0011E750
    c.eax = R32(c.esp + 0x24u);  // 005CB69A mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005CB69E add esp, 0x08
    if (c.ebx >= c.eax) {  // 005CB6A3 jb 0x005CB6BA
        c.eax = c.esi + 0x3u;  // 005CB6A5 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005CB6A8 push eax
        Push(c, c.esi);  // 005CB6A9 push esi
        c.ecx = c.esp + 0x1Cu;  // 005CB6AA lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005CB6B3);  // 005CB6AE call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005CB6B3 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005CB6B7 lea edi, [ecx+ebp*1]
    }
    c.eax = c.edi;  // 005CB6BA mov eax, edi
    c.edx = R32(c.eax);  // 005CB6BC mov edx, [eax]
    Push(c, 0x40800000u);  // 005CB6BE push 0x40800000
    Push(c, c.edx);  // 005CB6C3 push edx
    CallAt(c, R32(0x922DF4u), 0x005CB6CA);  // 005CB6C4 call [0x00922DF4]
    c.eax = R32(c.esp + 0x24u);  // 005CB6CA mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005CB6CE add esp, 0x08
    if (c.ebx >= c.eax) {  // 005CB6D3 jb 0x005CB6EA
        c.eax = c.esi + 0x3u;  // 005CB6D5 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005CB6D8 push eax
        Push(c, c.esi);  // 005CB6D9 push esi
        c.ecx = c.esp + 0x1Cu;  // 005CB6DA lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005CB6E3);  // 005CB6DE call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005CB6E3 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.ebp * 1;  // 005CB6E7 lea edi, [ecx+ebp*1]
    }
    Push(c, c.ecx);  // 005CB6EA push ecx
    c.eax = c.edi;  // 005CB6EB mov eax, edi
    c.edx = R32(c.eax);  // 005CB6ED mov edx, [eax]
    c.ecx = c.esp;  // 005CB6EF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005CB6F1 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 005CB6F5 mov [ecx], edx
    CallAt(c, 0x001A3ED0, 0x005CB6FC);  // 005CB6F7 call 0x001A3ED0
    c.ecx = R32(0x8CE7CCu);  // 005CB6FC mov ecx, [0x008CE7CC]
    W32(c.eax, c.ecx);  // 005CB702 mov [eax], ecx
    c.eax = R32(c.esp + 0x20u);  // 005CB704 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005CB708 add esp, 0x04
    if (c.ebx >= c.eax) {  // 005CB70D jb 0x005CB724
        c.edx = c.esi + 0x3u;  // 005CB70F lea edx, [esi+0x03]
        Push(c, c.edx);  // 005CB712 push edx
        Push(c, c.esi);  // 005CB713 push esi
        c.ecx = c.esp + 0x1Cu;  // 005CB714 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005CB71D);  // 005CB718 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005CB71D mov eax, [esp+0x14]
        c.edi = c.eax + c.ebp * 1;  // 005CB721 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 005CB724 mov edi, [edi]
    Push(c, 0xCu);  // 005CB726 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CB72E);  // 005CB728 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CB72E add esp, 0x04
    if (c.eax != 0) {  // 005CB733 jz 0x005CB747
        W32(c.eax, 0x7F5BA0u);  // 005CB735 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF50u);  // 005CB73B mov dword ptr [eax+0x04], 0x5BEF50
        W32(c.eax + 0x8u, c.edi);  // 005CB742 mov [eax+0x08], edi
        goto loc_005CB749;  // 005CB745 jmp 0x005CB749
    }
    c.eax = 0u;  // 005CB747 xor eax, eax
loc_005CB749:
    Push(c, 0x0u);  // 005CB749 push 0x00
    Push(c, c.eax);  // 005CB74B push eax
    Push(c, c.edi);  // 005CB74C push edi
    Push(c, 0x0u);  // 005CB74D push 0x00
    Push(c, 0x0u);  // 005CB74F push 0x00
    Push(c, 0x0u);  // 005CB751 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CB759);  // 005CB753 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 005CB759 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 005CB75D add esp, 0x18
    c.esi = c.esi + 1u;  // 005CB760 inc esi
    c.eax = 0u;  // 005CB761 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005CB763 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005CB766 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005CB76B setl al
    c.edi = 0u;  // 005CB76E xor edi, edi
    if (c.eax != 0) goto loc_005CB605;  // 005CB772 jnz 0x005CB605
    c.esi = R32(c.esp + 0x14u);  // 005CB778 mov esi, [esp+0x14]
loc_005CB77C:
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005CB77E mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 005CB783 jz 0x005CB78E
        Push(c, c.esi);  // 005CB785 push esi
        CallAt(c, 0x002F5E10, 0x005CB78B);  // 005CB786 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB78B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005CB78E mov eax, [esp+0x20]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005CB794 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005CB79C jz 0x005CB7A7
        Push(c, c.eax);  // 005CB79E push eax
        CallAt(c, 0x002F5E10, 0x005CB7A4);  // 005CB79F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB7A4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005CB7A7 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005CB7AB pop edi
    c.esi = Pop(c);  // 005CB7AC pop esi
    c.ebp = Pop(c);  // 005CB7AD pop ebp
    W32(c.fs_base, c.ecx);  // 005CB7AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CB7B5 pop ebx
    c.esp = c.esp + 0x28u;  // 005CB7B6 add esp, 0x28
    return Ret(c);  // 005CB7B9 ret
}

// BroLvl_gela_Event3TrenchD_RunOnLoop_5CD7B0 (005CD7B0): the texts trig_evnt03_trenchD, 355, ent_event03_beachB_bait, ent_event03_pillbox_b_TOs, trig_evnt03_kcheck355, SQD_HAW_MVT_03_KeepMoving; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, BroLvl_gela_SetFriendlyChain, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_Free; the script interface's 0x92268C, 0x92221C, 0x922540, 0x92220C; a loop; an SEH frame
void BroLvl_gela_Event3TrenchD_RunOnLoop_5CD7B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CD7B0 push 0xFFFFFFFF
    Push(c, 0x34FFE9u);  // 005CD7B2 push 0x34FFE9
    c.eax = R32(c.fs_base);  // 005CD7B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CD7BD push eax
    W32(c.fs_base, c.esp);  // 005CD7BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005CD7C5 sub esp, 0x14
    Push(c, c.ebx);  // 005CD7C8 push ebx
    Push(c, c.ebp);  // 005CD7C9 push ebp
    Push(c, c.esi);  // 005CD7CA push esi
    Push(c, c.edi);  // 005CD7CB push edi
    Push(c, c.ecx);  // 005CD7CC push ecx
    c.ecx = c.esp;  // 005CD7CD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CD7CF mov [esp+0x18], esp
    Push(c, 0x80AB58u);  // 005CD7D3 push 0x80AB58
    CallAt(c, 0x0011EB50, 0x005CD7DD);  // 005CD7D8 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CD7E2);  // 005CD7DD call 0x005BD600
    c.ecx = c.esp;  // 005CD7E2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CD7E4 mov [esp+0x18], esp
    Push(c, 0x80AB54u);  // 005CD7E8 push 0x80AB54
    CallAt(c, 0x0011EB50, 0x005CD7F2);  // 005CD7ED call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CD7F7);  // 005CD7F2 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005CD7F7 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005CD7FC mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005CD802 mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005CD808 push ecx
    Push(c, c.eax);  // 005CD809 push eax
    CallAt(c, R32(0x92268Cu), 0x005CD810);  // 005CD80A call [0x0092268C]
    c.ebx = 0u;  // 005CD810 xor ebx, ebx
    c.esp = c.esp + 0xCu;  // 005CD812 add esp, 0x0C
    W32(c.esp + 0x18u, c.ebx);  // 005CD815 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005CD819 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005CD81D mov [esp+0x20], ebx
    Push(c, 0x80AB3Cu);  // 005CD821 push 0x80AB3C
    c.ecx = c.esp + 0x14u;  // 005CD826 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 005CD82A mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x005CD833);  // 005CD82E call 0x0011EB50
    Push(c, c.ebx);  // 005CD833 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005CD834 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CD838 push ecx
    c.eax = 0x93C97595u;  // 005CD839 mov eax, 0x93C97595
    Push(c, c.eax);  // 005CD83E push eax
    c.edx = c.esp + 0x1Cu;  // 005CD83F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CD843 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005CD844 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x005CD84E);  // 005CD849 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD84E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CD851 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CD855 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CD85E);  // 005CD859 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005CD85E mov eax, [esp+0x20]
    c.ecx = 0u;  // 005CD862 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005CD866 setnle cl
    if (c.ecx == c.ebx) goto loc_005CD8F3;  // 005CD86B jz 0x005CD8F3
    c.edi = 0u;  // 005CD871 xor edi, edi
    c.esi = 0x1u;  // 005CD873 mov esi, 0x01
loc_005CD878:
    c.ebp = c.esi - 0x1u;  // 005CD878 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 005CD87D jnb 0x005CD887
        c.eax = R32(c.esp + 0x18u);  // 005CD87F mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CD883 add eax, edi
        goto loc_005CD89C;  // 005CD885 jmp 0x005CD89C
    }
    c.ecx = c.esi + 0x3u;  // 005CD887 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD88A push ecx
    Push(c, c.esi);  // 005CD88B push esi
    c.ecx = c.esp + 0x20u;  // 005CD88C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CD895);  // 005CD890 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CD895 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CD899 lea eax, [edi+edx*1]
loc_005CD89C:
    c.eax = R32(c.eax);  // 005CD89C mov eax, [eax]
    Push(c, c.eax);  // 005CD89E push eax
    CallAt(c, R32(0x92221Cu), 0x005CD8A5);  // 005CD89F call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CD8A5 add esp, 0x04
    if (c.eax == 0) goto loc_005CD8DB;  // 005CD8AA jz 0x005CD8DB
    if (c.ebp < R32(c.esp + 0x20u)) {  // 005CD8B0 jnb 0x005CD8BA
        c.eax = R32(c.esp + 0x18u);  // 005CD8B2 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CD8B6 add eax, edi
        goto loc_005CD8CF;  // 005CD8B8 jmp 0x005CD8CF
    }
    c.ecx = c.esi + 0x3u;  // 005CD8BA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD8BD push ecx
    Push(c, c.esi);  // 005CD8BE push esi
    c.ecx = c.esp + 0x20u;  // 005CD8BF lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CD8C8);  // 005CD8C3 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CD8C8 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CD8CC lea eax, [edi+edx*1]
loc_005CD8CF:
    c.eax = R32(c.eax);  // 005CD8CF mov eax, [eax]
    Push(c, c.eax);  // 005CD8D1 push eax
    CallAt(c, R32(0x922540u), 0x005CD8D8);  // 005CD8D2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005CD8D8 add esp, 0x04
loc_005CD8DB:
    c.eax = R32(c.esp + 0x20u);  // 005CD8DB mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CD8DF inc esi
    c.edx = 0u;  // 005CD8E0 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CD8E2 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CD8E5 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CD8EA setl dl
    c.ecx = c.edx;  // 005CD8ED mov ecx, edx
    if (c.ecx != c.ebx) goto loc_005CD878;  // 005CD8F1 jnz 0x005CD878
loc_005CD8F3:
    Push(c, 0x80AB20u);  // 005CD8F3 push 0x80AB20
    c.ecx = c.esp + 0x14u;  // 005CD8F8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD901);  // 005CD8FC call 0x0011EB50
    Push(c, c.ebx);  // 005CD901 push ebx
    c.ecx = c.esp + 0x1Cu;  // 005CD902 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CD906 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CD907 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CD90C push eax
    c.edx = c.esp + 0x1Cu;  // 005CD90D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CD911 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005CD912 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011F5D0, 0x005CD91C);  // 005CD917 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CD91C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CD91F lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CD923 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CD92C);  // 005CD927 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005CD92C mov ecx, [esp+0x20]
    c.eax = 0u;  // 005CD930 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CD934 setnle al
    if (c.eax == c.ebx) goto loc_005CD9C1;  // 005CD939 jz 0x005CD9C1
    c.edi = 0u;  // 005CD93F xor edi, edi
    c.esi = 0x1u;  // 005CD941 mov esi, 0x01
loc_005CD946:
    c.ebp = c.esi - 0x1u;  // 005CD946 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CD94B jnb 0x005CD955
        c.eax = R32(c.esp + 0x18u);  // 005CD94D mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CD951 add eax, edi
        goto loc_005CD96A;  // 005CD953 jmp 0x005CD96A
    }
    c.ecx = c.esi + 0x3u;  // 005CD955 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD958 push ecx
    Push(c, c.esi);  // 005CD959 push esi
    c.ecx = c.esp + 0x20u;  // 005CD95A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CD963);  // 005CD95E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CD963 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CD967 lea eax, [edi+edx*1]
loc_005CD96A:
    c.eax = R32(c.eax);  // 005CD96A mov eax, [eax]
    Push(c, c.eax);  // 005CD96C push eax
    CallAt(c, R32(0x92221Cu), 0x005CD973);  // 005CD96D call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005CD973 add esp, 0x04
    if (c.eax == 0) goto loc_005CD9A9;  // 005CD978 jz 0x005CD9A9
    if (c.ebp < R32(c.esp + 0x20u)) {  // 005CD97E jnb 0x005CD988
        c.eax = R32(c.esp + 0x18u);  // 005CD980 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CD984 add eax, edi
        goto loc_005CD99D;  // 005CD986 jmp 0x005CD99D
    }
    c.ecx = c.esi + 0x3u;  // 005CD988 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CD98B push ecx
    Push(c, c.esi);  // 005CD98C push esi
    c.ecx = c.esp + 0x20u;  // 005CD98D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CD996);  // 005CD991 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CD996 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CD99A lea eax, [edi+edx*1]
loc_005CD99D:
    c.eax = R32(c.eax);  // 005CD99D mov eax, [eax]
    Push(c, c.eax);  // 005CD99F push eax
    CallAt(c, R32(0x922540u), 0x005CD9A6);  // 005CD9A0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005CD9A6 add esp, 0x04
loc_005CD9A9:
    c.ecx = R32(c.esp + 0x20u);  // 005CD9A9 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CD9AD inc esi
    c.edx = 0u;  // 005CD9AE xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CD9B0 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CD9B3 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CD9B8 setl dl
    c.eax = c.edx;  // 005CD9BB mov eax, edx
    if (c.eax != c.ebx) goto loc_005CD946;  // 005CD9BF jnz 0x005CD946
loc_005CD9C1:
    Push(c, c.ecx);  // 005CD9C1 push ecx
    c.ecx = c.esp;  // 005CD9C2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CD9C4 mov [esp+0x18], esp
    Push(c, 0x80AB08u);  // 005CD9C8 push 0x80AB08
    CallAt(c, 0x0011EB50, 0x005CD9D2);  // 005CD9CD call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CD9D7);  // 005CD9D2 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CD9D7 add esp, 0x04
    Push(c, 0x80AAECu);  // 005CD9DA push 0x80AAEC
    c.ecx = c.esp + 0x14u;  // 005CD9DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CD9E8);  // 005CD9E3 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CD9E8 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CD9ED mov eax, [eax+0x864]
    Push(c, c.ebx);  // 005CD9F3 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CD9F4 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CD9F9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CD9FD push ecx
    Push(c, c.eax);  // 005CD9FE push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 005CD9FF mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x005CDA0A);  // 005CDA04 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CDA0A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CDA0D lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005CDA11 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005CDA1A);  // 005CDA15 call 0x0011D640
    Push(c, c.ecx);  // 005CDA1A push ecx
    c.ecx = c.esp;  // 005CDA1B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CDA1D mov [esp+0x18], esp
    Push(c, 0x80AB54u);  // 005CDA21 push 0x80AB54
    CallAt(c, 0x0011EB50, 0x005CDA2B);  // 005CDA26 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CDA30);  // 005CDA2B call 0x005BD570
    c.eax = R32(c.esp + 0x1Cu);  // 005CDA30 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005CDA34 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005CDA39 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 005CDA41 jz 0x005CDA4C
        Push(c, c.eax);  // 005CDA43 push eax
        CallAt(c, 0x002F5E10, 0x005CDA49);  // 005CDA44 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CDA49 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005CDA4C mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005CDA50 pop edi
    c.esi = Pop(c);  // 005CDA51 pop esi
    c.ebp = Pop(c);  // 005CDA52 pop ebp
    W32(c.fs_base, c.ecx);  // 005CDA53 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CDA5A pop ebx
    c.esp = c.esp + 0x20u;  // 005CDA5B add esp, 0x20
    return Ret(c);  // 005CDA5E ret
}

// BroLvl_gela_Wait_5D1940 (005D1940): a piece of FUN_005d17e0 (+0x160); the texts sometimes, event8_end_battle1, SQD_HAW_SIT_07_Machinegun  , even8_tunnel_battle_door; calls ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, Scr_Wait, BroLvl_gela_WaitTillLoop_5B80A0, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x922928, 0x92216C, 0x922188, 0x92220C, 0x922230, 0x9221C4, 0x9227A8; an SEH frame
void BroLvl_gela_Wait_5D1940(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005D1940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D1946 push 0xFFFFFFFF
    Push(c, 0x350581u);  // 005D1948 push 0x350581
    Push(c, c.eax);  // 005D194D push eax
    c.eax = R32(0x921EBCu);  // 005D194E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D1953 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005D195A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.esi);  // 005D195F push esi
    Push(c, c.edi);  // 005D1960 push edi
    if (ua != 0) {  // 005D1961 jz 0x005D1968
        c.edi = c.eax + 0x4u;  // 005D1963 lea edi, [eax+0x04]
        goto loc_005D196A;  // 005D1966 jmp 0x005D196A
    }
    c.edi = 0u;  // 005D1968 xor edi, edi
loc_005D196A:
    Push(c, 0x7F5CD0u);  // 005D196A push 0x7F5CD0
    c.ecx = c.esp + 0x10u;  // 005D196F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D1978);  // 005D1973 call 0x0011EB50
    c.esi = c.eax;  // 005D1978 mov esi, eax
    Push(c, 0x809658u);  // 005D197A push 0x809658
    c.ecx = c.esp + 0xCu;  // 005D197F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0x0u);  // 005D1983 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x005D1990);  // 005D198B call 0x0011EB50
    Push(c, c.esi);  // 005D1990 push esi
    Push(c, 0x922E90u);  // 005D1991 push 0x922E90
    Push(c, 0x922EBCu);  // 005D1996 push 0x922EBC
    Push(c, 0x922E90u);  // 005D199B push 0x922E90
    Push(c, c.eax);  // 005D19A0 push eax
    Push(c, c.ecx);  // 005D19A1 push ecx
    c.ecx = R32(c.edi);  // 005D19A2 mov ecx, [edi]
    c.eax = c.esp;  // 005D19A4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D19A6 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 005D19AA push 0x159530
    Push(c, 0x0u);  // 005D19AF push 0x00
    Push(c, 0x0u);  // 005D19B1 push 0x00
    Push(c, 0x0u);  // 005D19B3 push 0x00
    Push(c, 0x0u);  // 005D19B5 push 0x00
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005D19B7 mov byte ptr [esp+0x58], 0x01
    W32(c.eax, c.ecx);  // 005D19BC mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x005D19C3);  // 005D19BE call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005D19C3 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005D19C6 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 005D19CA mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x005D19D4);  // 005D19CF call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005D19D4 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 005D19D7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 005D19DB mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005D19E4);  // 005D19DF call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005D19E4 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005D19EB jz 0x005D19F2
        c.eax = c.eax + 0x4u;  // 005D19ED add eax, 0x04
        goto loc_005D19F4;  // 005D19F0 jmp 0x005D19F4
    }
    c.eax = 0u;  // 005D19F2 xor eax, eax
loc_005D19F4:
    c.esi = R32(c.eax);  // 005D19F4 mov esi, [eax]
    Push(c, 0xCu);  // 005D19F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D19FE);  // 005D19F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D19FE add esp, 0x04
    if (c.eax != 0) {  // 005D1A03 jz 0x005D1A17
        W32(c.eax, 0x7F5BA0u);  // 005D1A05 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3EF0u);  // 005D1A0B mov dword ptr [eax+0x04], 0x5C3EF0
        W32(c.eax + 0x8u, c.esi);  // 005D1A12 mov [eax+0x08], esi
        goto loc_005D1A19;  // 005D1A15 jmp 0x005D1A19
    }
    c.eax = 0u;  // 005D1A17 xor eax, eax
loc_005D1A19:
    Push(c, 0x0u);  // 005D1A19 push 0x00
    Push(c, c.eax);  // 005D1A1B push eax
    Push(c, c.esi);  // 005D1A1C push esi
    Push(c, 0x0u);  // 005D1A1D push 0x00
    Push(c, 0x0u);  // 005D1A1F push 0x00
    Push(c, 0x0u);  // 005D1A21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D1A29);  // 005D1A23 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D1A29 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005D1A2E add esp, 0x18
    if (c.eax != 0) {  // 005D1A33 jz 0x005D1A3A
        c.eax = c.eax + 0x4u;  // 005D1A35 add eax, 0x04
        goto loc_005D1A3C;  // 005D1A38 jmp 0x005D1A3C
    }
    c.eax = 0u;  // 005D1A3A xor eax, eax
loc_005D1A3C:
    c.eax = R32(c.eax);  // 005D1A3C mov eax, [eax]
    Push(c, 0xA93EF4D9u);  // 005D1A3E push 0xA93EF4D9
    Push(c, c.eax);  // 005D1A43 push eax
    CallAt(c, R32(0x922188u), 0x005D1A4A);  // 005D1A44 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005D1A4A add esp, 0x08
    Push(c, 0x80B320u);  // 005D1A4D push 0x80B320
    c.ecx = c.esp + 0xCu;  // 005D1A52 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D1A5B);  // 005D1A56 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005D1A5B mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005D1A61 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005D1A67 push 0x00
    Push(c, 0x0u);  // 005D1A69 push 0x00
    c.ecx = c.esp + 0x10u;  // 005D1A6B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005D1A6F push ecx
    Push(c, c.eax);  // 005D1A70 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 005D1A71 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x005D1A7F);  // 005D1A79 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005D1A7F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005D1A82 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 005D1A86 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005D1A8F);  // 005D1A8A call 0x0011D640
    Push(c, 0x4039999Au);  // 005D1A8F push 0x4039999A
    CallAt(c, R32(0x922230u), 0x005D1A9A);  // 005D1A94 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005D1A9A fadd [0x0083EBA8]
    FstpF(c, c.esp);  // 005D1AA0 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D1AA8);  // 005D1AA3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D1AA8 add esp, 0x04
    Push(c, 0x80B304u);  // 005D1AAB push 0x80B304
    c.ecx = c.esp + 0xCu;  // 005D1AB0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D1AB9);  // 005D1AB4 call 0x0011EB50
    Push(c, 0x0u);  // 005D1AB9 push 0x00
    Push(c, 0x0u);  // 005D1ABB push 0x00
    Push(c, 0x0u);  // 005D1ABD push 0x00
    c.edx = c.esp + 0x14u;  // 005D1ABF lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005D1AC3 push 0xD786B4C
    Push(c, c.edx);  // 005D1AC8 push edx
    W32(c.esp + 0x40u, 0x3u);  // 005D1AC9 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D1AD7);  // 005D1AD1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D1AD7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005D1ADA lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005D1ADE mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005D1AE0 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005D1AE9);  // 005D1AE4 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005D1AE9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005D1AEC movss xmm1, dword ptr [0x0083EB64]
    Push(c, 0x3F000000u);  // 005D1AF4 push 0x3F000000
    Push(c, 0x3F000000u);  // 005D1AF9 push 0x3F000000
    Push(c, 0x40000000u);  // 005D1AFE push 0x40000000
    c.eax = c.esp + 0x24u;  // 005D1B03 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D1B07 push eax
    Push(c, c.esi);  // 005D1B08 push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D1B09 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005D1B0F movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D1B15 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227A8u), 0x005D1B21);  // 005D1B1B call [0x009227A8]
    Push(c, 0x40BCCCCDu);  // 005D1B21 push 0x40BCCCCD
    CallAt(c, R32(0x922230u), 0x005D1B2C);  // 005D1B26 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EE38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005D1B2C fadd [0x0083EE38]
    c.esp = c.esp + 0x14u;  // 005D1B32 add esp, 0x14
    FstpF(c, c.esp);  // 005D1B35 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D1B3D);  // 005D1B38 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005D1B3D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D1B42 add esp, 0x04
    if (c.eax != 0) {  // 005D1B47 jz 0x005D1B4E
        c.ecx = c.eax + 0x4u;  // 005D1B49 lea ecx, [eax+0x04]
        goto loc_005D1B50;  // 005D1B4C jmp 0x005D1B50
    }
    c.ecx = 0u;  // 005D1B4E xor ecx, ecx
loc_005D1B50:
    Push(c, c.ecx);  // 005D1B50 push ecx
    c.eax = c.esp;  // 005D1B51 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D1B53 mov [esp+0x18], esp
    Push(c, c.ecx);  // 005D1B57 push ecx
    W32(c.eax, 0x4u);  // 005D1B58 mov dword ptr [eax], 0x04
    c.ecx = R32(c.ecx);  // 005D1B5E mov ecx, [ecx]
    c.eax = c.esp;  // 005D1B60 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D1B62 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D1B66 mov [eax], ecx
    CallAt(c, 0x005B80A0, 0x005D1B6D);  // 005D1B68 call 0x005B80A0
    c.eax = R32(0x921EBCu);  // 005D1B6D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D1B72 add esp, 0x08
    if (c.eax != 0) {  // 005D1B77 jz 0x005D1B7E
        c.esi = c.eax + 0x4u;  // 005D1B79 lea esi, [eax+0x04]
        goto loc_005D1B80;  // 005D1B7C jmp 0x005D1B80
    }
    c.esi = 0u;  // 005D1B7E xor esi, esi
loc_005D1B80:
    Push(c, 0x809658u);  // 005D1B80 push 0x809658
    c.ecx = c.esp + 0x14u;  // 005D1B85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D1B8E);  // 005D1B89 call 0x0011EB50
    c.edx = R32(c.esi);  // 005D1B8E mov edx, [esi]
    Push(c, c.eax);  // 005D1B90 push eax
    Push(c, c.ecx);  // 005D1B91 push ecx
    c.eax = c.esp;  // 005D1B92 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D1B94 mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 005D1B98 push 0x13C0D0
    Push(c, 0x0u);  // 005D1B9D push 0x00
    Push(c, 0x0u);  // 005D1B9F push 0x00
    Push(c, 0x0u);  // 005D1BA1 push 0x00
    Push(c, 0x0u);  // 005D1BA3 push 0x00
    W32(c.esp + 0x48u, 0x4u);  // 005D1BA5 mov dword ptr [esp+0x48], 0x04
    W32(c.eax, c.edx);  // 005D1BAD mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005D1BB4);  // 005D1BAF call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005D1BB4 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005D1BB7 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 005D1BBB mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005D1BC4);  // 005D1BBF call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005D1BC4 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005D1BC8 pop edi
    W32(c.fs_base, c.ecx);  // 005D1BC9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D1BD0 pop esi
    c.esp = c.esp + 0x28u;  // 005D1BD1 add esp, 0x28
    return Ret(c);  // 005D1BD4 ret
}

// BroLvl_gela_Event9ThirdBalcony_WaitNotifyLoop_5D26E0 (005D26E0): the texts event9_friendlies_third_balcony, finished spawning; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, Scr_Free; the script interface's 0x922520, 0x922DF4, 0x92221C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event9ThirdBalcony_WaitNotifyLoop_5D26E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D26E0 push 0xFFFFFFFF
    Push(c, 0x350621u);  // 005D26E2 push 0x350621
    c.eax = R32(c.fs_base);  // 005D26E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D26ED push eax
    W32(c.fs_base, c.esp);  // 005D26EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005D26F5 sub esp, 0x1C
    Push(c, c.ebx);  // 005D26F8 push ebx
    Push(c, c.ebp);  // 005D26F9 push ebp
    Push(c, c.esi);  // 005D26FA push esi
    c.esi = 0u;  // 005D26FB xor esi, esi
    Push(c, c.edi);  // 005D26FD push edi
    W32(c.esp + 0x20u, c.esi);  // 005D26FE mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 005D2702 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 005D2706 mov [esp+0x28], esi
    Push(c, 0x80B3ACu);  // 005D270A push 0x80B3AC
    c.ecx = c.esp + 0x14u;  // 005D270F lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.esi);  // 005D2713 mov [esp+0x38], esi
    CallAt(c, 0x0011EB50, 0x005D271C);  // 005D2717 call 0x0011EB50
    Push(c, c.esi);  // 005D271C push esi
    c.ecx = c.esp + 0x24u;  // 005D271D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D2721 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D2722 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D2727 push eax
    c.edx = c.esp + 0x1Cu;  // 005D2728 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D272C push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005D272D mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x005D2737);  // 005D2732 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D2737 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D273A lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005D273E mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x005D2748);  // 005D2743 call 0x0011D640
    c.edx = 0u;  // 005D2748 xor edx, edx
    W32(c.esp + 0x14u, c.edx);  // 005D274A mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.esi);  // 005D274E mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005D2752 mov [esp+0x1C], esi
    c.ecx = R32(c.esp + 0x28u);  // 005D2756 mov ecx, [esp+0x28]
    c.eax = 0u;  // 005D275A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 005D275E setnle al
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005D2761 mov byte ptr [esp+0x34], 0x02
    if (c.eax == c.esi) goto loc_005D28DF;  // 005D2768 jz 0x005D28DF
    c.ebp = 0u;  // 005D276E xor ebp, ebp
    c.edi = 0x1u;  // 005D2770 mov edi, 0x01
loc_005D2775:
    c.ebx = c.edi - 0x1u;  // 005D2775 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 005D277A jnb 0x005D2784
        c.eax = R32(c.esp + 0x20u);  // 005D277C mov eax, [esp+0x20]
        c.eax = c.eax + c.ebp;  // 005D2780 add eax, ebp
        goto loc_005D2799;  // 005D2782 jmp 0x005D2799
    }
    c.ecx = c.edi + 0x3u;  // 005D2784 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D2787 push ecx
    Push(c, c.edi);  // 005D2788 push edi
    c.ecx = c.esp + 0x28u;  // 005D2789 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005D2792);  // 005D278D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005D2792 mov edx, [esp+0x20]
    c.eax = c.edx + c.ebp * 1;  // 005D2796 lea eax, [edx+ebp*1]
loc_005D2799:
    c.eax = R32(c.eax);  // 005D2799 mov eax, [eax]
    Push(c, c.esi);  // 005D279B push esi
    Push(c, c.eax);  // 005D279C push eax
    CallAt(c, R32(0x922520u), 0x005D27A3);  // 005D279D call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005D27A3 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x24u);  // 005D27A7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D27AB add esp, 0x08
    if (c.ebx < c.eax) {  // 005D27B0 jnb 0x005D27BB
        c.eax = R32(c.esp + 0x14u);  // 005D27B2 mov eax, [esp+0x14]
        c.esi = c.eax + c.ebp * 1;  // 005D27B6 lea esi, [eax+ebp*1]
        goto loc_005D27D0;  // 005D27B9 jmp 0x005D27D0
    }
    c.ecx = c.edi + 0x3u;  // 005D27BB lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D27BE push ecx
    Push(c, c.edi);  // 005D27BF push edi
    c.ecx = c.esp + 0x1Cu;  // 005D27C0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005D27C9);  // 005D27C4 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005D27C9 mov edx, [esp+0x14]
    c.esi = c.edx + c.ebp * 1;  // 005D27CD lea esi, [edx+ebp*1]
loc_005D27D0:
    c.ecx = R32(c.esp + 0x10u);  // 005D27D0 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 005D27D4 mov eax, esi
    W32(c.eax, c.ecx);  // 005D27D6 mov [eax], ecx
    if (c.ebx >= R32(c.esp + 0x1Cu)) {  // 005D27DC jb 0x005D27F3
        c.edx = c.edi + 0x3u;  // 005D27DE lea edx, [edi+0x03]
        Push(c, c.edx);  // 005D27E1 push edx
        Push(c, c.edi);  // 005D27E2 push edi
        c.ecx = c.esp + 0x1Cu;  // 005D27E3 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D27EC);  // 005D27E7 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005D27EC mov eax, [esp+0x14]
        c.esi = c.eax + c.ebp * 1;  // 005D27F0 lea esi, [eax+ebp*1]
    }
    c.eax = c.esi;  // 005D27F3 mov eax, esi
    c.ecx = R32(c.eax);  // 005D27F5 mov ecx, [eax]
    Push(c, 0x40A00000u);  // 005D27F7 push 0x40A00000
    Push(c, c.ecx);  // 005D27FC push ecx
    CallAt(c, R32(0x922DF4u), 0x005D2803);  // 005D27FD call [0x00922DF4]
    c.eax = R32(c.esp + 0x24u);  // 005D2803 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D2807 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005D280C jb 0x005D2823
        c.edx = c.edi + 0x3u;  // 005D280E lea edx, [edi+0x03]
        Push(c, c.edx);  // 005D2811 push edx
        Push(c, c.edi);  // 005D2812 push edi
        c.ecx = c.esp + 0x1Cu;  // 005D2813 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D281C);  // 005D2817 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005D281C mov eax, [esp+0x14]
        c.esi = c.eax + c.ebp * 1;  // 005D2820 lea esi, [eax+ebp*1]
    }
    Push(c, 0x7F6000u);  // 005D2823 push 0x7F6000
    Push(c, c.ecx);  // 005D2828 push ecx
    c.eax = c.esi;  // 005D2829 mov eax, esi
    c.edx = R32(c.eax);  // 005D282B mov edx, [eax]
    c.ecx = c.esp;  // 005D282D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D282F mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 005D2833 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x005D283A);  // 005D2835 call 0x0011E750
    c.eax = R32(c.esp + 0x24u);  // 005D283A mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005D283E add esp, 0x08
    if (c.ebx >= c.eax) {  // 005D2843 jb 0x005D285A
        c.eax = c.edi + 0x3u;  // 005D2845 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005D2848 push eax
        Push(c, c.edi);  // 005D2849 push edi
        c.ecx = c.esp + 0x1Cu;  // 005D284A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D2853);  // 005D284E call 0x00015A90
        c.ecx = R32(c.esp + 0x14u);  // 005D2853 mov ecx, [esp+0x14]
        c.esi = c.ecx + c.ebp * 1;  // 005D2857 lea esi, [ecx+ebp*1]
    }
    c.eax = c.esi;  // 005D285A mov eax, esi
    c.eax = R32(c.eax);  // 005D285C mov eax, [eax]
    Push(c, c.eax);  // 005D285E push eax
    CallAt(c, R32(0x92221Cu), 0x005D2865);  // 005D285F call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005D2865 add esp, 0x04
    if (c.eax == 0) goto loc_005D28BF;  // 005D286A jz 0x005D28BF
    if (c.ebx >= R32(c.esp + 0x1Cu)) {  // 005D2870 jb 0x005D2887
        c.edx = c.edi + 0x3u;  // 005D2872 lea edx, [edi+0x03]
        Push(c, c.edx);  // 005D2875 push edx
        Push(c, c.edi);  // 005D2876 push edi
        c.ecx = c.esp + 0x1Cu;  // 005D2877 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005D2880);  // 005D287B call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005D2880 mov eax, [esp+0x14]
        c.esi = c.eax + c.ebp * 1;  // 005D2884 lea esi, [eax+ebp*1]
    }
    c.esi = R32(c.esi);  // 005D2887 mov esi, [esi]
    Push(c, 0xCu);  // 005D2889 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D2891);  // 005D288B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D2891 add esp, 0x04
    if (c.eax != 0) {  // 005D2896 jz 0x005D28AA
        W32(c.eax, 0x7F5BA0u);  // 005D2898 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C4730u);  // 005D289E mov dword ptr [eax+0x04], 0x5C4730
        W32(c.eax + 0x8u, c.esi);  // 005D28A5 mov [eax+0x08], esi
        goto loc_005D28AC;  // 005D28A8 jmp 0x005D28AC
    }
    c.eax = 0u;  // 005D28AA xor eax, eax
loc_005D28AC:
    Push(c, 0x0u);  // 005D28AC push 0x00
    Push(c, c.eax);  // 005D28AE push eax
    Push(c, c.esi);  // 005D28AF push esi
    Push(c, 0x0u);  // 005D28B0 push 0x00
    Push(c, 0x0u);  // 005D28B2 push 0x00
    Push(c, 0x0u);  // 005D28B4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D28BC);  // 005D28B6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D28BC add esp, 0x18
loc_005D28BF:
    c.ecx = R32(c.esp + 0x28u);  // 005D28BF mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 005D28C3 inc edi
    c.eax = 0u;  // 005D28C4 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005D28C6 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 005D28C9 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005D28CE setl al
    c.esi = 0u;  // 005D28D1 xor esi, esi
    if (c.eax != 0) goto loc_005D2775;  // 005D28D5 jnz 0x005D2775
    c.edx = R32(c.esp + 0x14u);  // 005D28DB mov edx, [esp+0x14]
loc_005D28DF:
    ua = c.edx; ub = c.esi;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005D28E1 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 005D28E6 jz 0x005D28F1
        Push(c, c.edx);  // 005D28E8 push edx
        CallAt(c, 0x002F5E10, 0x005D28EE);  // 005D28E9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D28EE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005D28F1 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005D28F7 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005D28FF jz 0x005D290A
        Push(c, c.eax);  // 005D2901 push eax
        CallAt(c, 0x002F5E10, 0x005D2907);  // 005D2902 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D2907 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005D290A mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005D290E pop edi
    c.esi = Pop(c);  // 005D290F pop esi
    c.ebp = Pop(c);  // 005D2910 pop ebp
    W32(c.fs_base, c.ecx);  // 005D2911 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D2918 pop ebx
    c.esp = c.esp + 0x28u;  // 005D2919 add esp, 0x28
    return Ret(c);  // 005D291C ret
}

// BroLvl_gela_KickDoor_WaitFrames_5D5F20 (005D5F20): the texts targetname, goal, Door_Kick_wood, Door_Kick_Metal; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, ScrWait_NotifyName, DynArray_ReserveInt0_PROLOGUE, Scr_WaitTillArgs, Scr_WaitTill; the script interface's 0x9221C4, 0x9221CC, 0x922DF4, 0x922688, 0x92255C, 0x92222C, 0x922AC0, 0x922AB8, 0x9224C0, 0x9221DC, 0x9227A8, 0x922574, 0x9221A4, 0x92268C; an SEH frame
void BroLvl_gela_KickDoor_WaitFrames_5D5F20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D5F20 push 0xFFFFFFFF
    Push(c, 0x350A5Du);  // 005D5F22 push 0x350A5D
    c.eax = R32(c.fs_base);  // 005D5F27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D5F2D push eax
    W32(c.fs_base, c.esp);  // 005D5F2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005D5F35 sub esp, 0x3C
    Push(c, c.ebx);  // 005D5F38 push ebx
    Push(c, c.ebp);  // 005D5F39 push ebp
    Push(c, c.esi);  // 005D5F3A push esi
    Push(c, c.edi);  // 005D5F3B push edi
    c.edi = 0u;  // 005D5F3C xor edi, edi
    Push(c, c.edi);  // 005D5F3E push edi
    Push(c, c.edi);  // 005D5F3F push edi
    Push(c, c.edi);  // 005D5F40 push edi
    c.eax = c.esp + 0x6Cu;  // 005D5F41 lea eax, [esp+0x6C]
    Push(c, 0xD786B4Cu);  // 005D5F45 push 0xD786B4C
    Push(c, c.eax);  // 005D5F4A push eax
    W32(c.esp + 0x68u, 0x2u);  // 005D5F4B mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D5F59);  // 005D5F53 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D5F59 add esp, 0x14
    Push(c, 0x82DDA8u);  // 005D5F5C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D5F61 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 005D5F65 mov ebx, eax
    CallAt(c, 0x0011EB50, 0x005D5F6C);  // 005D5F67 call 0x0011EB50
    Push(c, c.edi);  // 005D5F6C push edi
    Push(c, c.edi);  // 005D5F6D push edi
    c.ecx = c.esp + 0x1Cu;  // 005D5F6E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D5F72 push ecx
    c.edx = c.esp + 0x70u;  // 005D5F73 lea edx, [esp+0x70]
    Push(c, c.edx);  // 005D5F77 push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005D5F78 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x005D5F83);  // 005D5F7D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D5F83 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 005D5F89 mov [esp+0x10], eax
    if (ua == ub) {  // 005D5F8D jnz 0x005D5F93
        W32(c.esp + 0x10u, c.edi);  // 005D5F8F mov [esp+0x10], edi
    }
    c.ecx = c.esp + 0x14u;  // 005D5F93 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005D5F97 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x005D5FA1);  // 005D5F9C call 0x0011D640
    c.esi = R32(c.esp + 0x5Cu);  // 005D5FA1 mov esi, [esp+0x5C]
    Push(c, 0x41000000u);  // 005D5FA5 push 0x41000000
    Push(c, c.esi);  // 005D5FAA push esi
    W32(c.esp + 0x20u, c.edi);  // 005D5FAB mov [esp+0x20], edi
    CallAt(c, R32(0x922DF4u), 0x005D5FB5);  // 005D5FAF call [0x00922DF4]
    Push(c, c.edi);  // 005D5FB5 push edi
    CallAt(c, 0x0011E540, 0x005D5FBB);  // 005D5FB6 call 0x0011E540
    c.eax = c.esp + 0x1Cu;  // 005D5FBB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D5FBF push eax
    Push(c, c.esi);  // 005D5FC0 push esi
    CallAt(c, R32(0x922688u), 0x005D5FC7);  // 005D5FC1 call [0x00922688]
    c.esp = c.esp + 0x14u;  // 005D5FC7 add esp, 0x14
    Push(c, 0x83AD18u);  // 005D5FCA push 0x83AD18
    Push(c, c.ecx);  // 005D5FCF push ecx
    c.eax = c.esp;  // 005D5FD0 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005D5FD2 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005D5FD6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D5FDD);  // 005D5FD8 call 0x0011E750
    Push(c, c.edi);  // 005D5FDD push edi
    Push(c, c.esi);  // 005D5FDE push esi
    CallAt(c, R32(0x92255Cu), 0x005D5FE5);  // 005D5FDF call [0x0092255C]
    Push(c, 0x2u);  // 005D5FE5 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005D5FED);  // 005D5FE7 call [0x0092222C]
    c.ebp = R32(0x921EBCu);  // 005D5FED mov ebp, [0x00921EBC]
    c.ebp = c.ebp + 0x84Cu;  // 005D5FF3 add ebp, 0x84C
    c.edi = c.eax;  // 005D5FF9 mov edi, eax
    c.eax = R32(c.ebp + 0x8u);  // 005D5FFB mov eax, [ebp+0x08]
    c.esp = c.esp + 0x14u;  // 005D5FFE add esp, 0x14
    if (c.edi >= c.eax) {  // 005D6003 jb 0x005D6014
        c.edx = c.edi + 0x4u;  // 005D6005 lea edx, [edi+0x04]
        Push(c, c.edx);  // 005D6008 push edx
        c.eax = c.edi + 0x1u;  // 005D6009 lea eax, [edi+0x01]
        Push(c, c.eax);  // 005D600C push eax
        c.ecx = c.ebp;  // 005D600D mov ecx, ebp
        CallAt(c, 0x0045D480, 0x005D6014);  // 005D600F call 0x0045D480
    }
    c.ecx = R32(c.ebp);  // 005D6014 mov ecx, [ebp]
    c.edx = R32(c.esp + 0x10u);  // 005D6017 mov edx, [esp+0x10]
    c.eax = c.ecx + c.edi * 4;  // 005D601B lea eax, [ecx+edi*4]
    c.edi = R32(c.eax);  // 005D601E mov edi, [eax]
    Push(c, c.edx);  // 005D6020 push edx
    c.eax = c.esp + 0x38u;  // 005D6021 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005D6025 push eax
    CallAt(c, R32(0x922AC0u), 0x005D602C);  // 005D6026 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 005D602C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 005D602E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D6032 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 005D6035 mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edx);  // 005D6039 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 005D603D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005D6040 push ecx
    c.edx = c.esp + 0x4Cu;  // 005D6041 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005D6045 push edx
    W32(c.esp + 0x34u, c.eax);  // 005D6046 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x005D6050);  // 005D604A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 005D6050 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 005D6052 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D6056 mov edx, [eax+0x04]
    Push(c, c.edi);  // 005D6059 push edi
    W32(c.esp + 0x40u, c.edx);  // 005D605A mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005D605E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 005D6061 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005D6065 push ecx
    c.edx = c.esp + 0x40u;  // 005D6066 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005D606A push edx
    Push(c, 0x54E3B2B6u);  // 005D606B push 0x54E3B2B6
    Push(c, c.esi);  // 005D6070 push esi
    W32(c.esp + 0x54u, c.eax);  // 005D6071 mov [esp+0x54], eax
    CallAt(c, R32(0x9224C0u), 0x005D607B);  // 005D6075 call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 005D607B add esp, 0x20
    c.eax = c.esp;  // 005D607E mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005D6080 mov [esp+0x60], esp
    Push(c, c.ecx);  // 005D6084 push ecx
    W32(c.eax, 0x0u);  // 005D6085 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005D608B mov eax, esp
    W32(c.eax, 0x0u);  // 005D608D mov dword ptr [eax], 0x00
    W32(c.esp + 0x64u, c.esp);  // 005D6093 mov [esp+0x64], esp
    c.eax = 0x34280Bu;  // 005D6097 mov eax, 0x34280B
    Push(c, c.eax);  // 005D609C push eax
    c.ecx = 0x54E3B2B6u;  // 005D609D mov ecx, 0x54E3B2B6
    Push(c, c.ecx);  // 005D60A2 push ecx
    Push(c, c.ecx);  // 005D60A3 push ecx
    c.eax = c.esp;  // 005D60A4 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 005D60A6 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 005D60AA mov [eax], esi
    CallAt(c, 0x0011E650, 0x005D60B1);  // 005D60AC call 0x0011E650
    Push(c, 0x1u);  // 005D60B1 push 0x01
    Push(c, c.esi);  // 005D60B3 push esi
    CallAt(c, R32(0x92255Cu), 0x005D60BA);  // 005D60B4 call [0x0092255C]
    c.eax = R32(c.esp + 0x98u);  // 005D60BA mov eax, [esp+0x98]
    c.esp = c.esp + 0x1Cu;  // 005D60C1 add esp, 0x1C
    ua = c.eax;
    c.ecx = c.esp + 0x5Cu;  // 005D60C6 lea ecx, [esp+0x5C]
    if (ua != 0) {  // 005D60CA jz 0x005D60E8
        Push(c, 0x7F62BCu);  // 005D60CC push 0x7F62BC
        CallAt(c, 0x0011EB50, 0x005D60D6);  // 005D60D1 call 0x0011EB50
        Push(c, 0x0u);  // 005D60D6 push 0x00
        Push(c, 0x0u);  // 005D60D8 push 0x00
        Push(c, 0x0u);  // 005D60DA push 0x00
        c.eax = c.esp + 0x68u;  // 005D60DC lea eax, [esp+0x68]
        W8(c.esp + 0x60u, uint8_t(0x4u));  // 005D60E0 mov byte ptr [esp+0x60], 0x04
        Push(c, c.eax);  // 005D60E5 push eax
        goto loc_005D6102;  // 005D60E6 jmp 0x005D6102
    }
    Push(c, 0x80B694u);  // 005D60E8 push 0x80B694
    CallAt(c, 0x0011EB50, 0x005D60F2);  // 005D60ED call 0x0011EB50
    Push(c, 0x0u);  // 005D60F2 push 0x00
    Push(c, 0x0u);  // 005D60F4 push 0x00
    Push(c, 0x0u);  // 005D60F6 push 0x00
    c.ecx = c.esp + 0x68u;  // 005D60F8 lea ecx, [esp+0x68]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 005D60FC mov byte ptr [esp+0x60], 0x05
    Push(c, c.ecx);  // 005D6101 push ecx
loc_005D6102:
    Push(c, c.ebx);  // 005D6102 push ebx
    CallAt(c, R32(0x9221DCu), 0x005D6109);  // 005D6103 call [0x009221DC]
    c.ecx = c.esp + 0x70u;  // 005D6109 lea ecx, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 005D610D add esp, 0x14
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005D6110 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x005D611A);  // 005D6115 call 0x0011D640
    Push(c, 0x0u);  // 005D611A push 0x00
    Push(c, 0x0u);  // 005D611C push 0x00
    Push(c, 0x3DCCCCCDu);  // 005D611E push 0x3DCCCCCD
    c.edx = c.esp + 0x74u;  // 005D6123 lea edx, [esp+0x74]
    Push(c, c.edx);  // 005D6127 push edx
    Push(c, c.ebx);  // 005D6128 push ebx
    CallAt(c, R32(0x9227A8u), 0x005D612F);  // 005D6129 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005D612F add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 005D6132 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 005D6137 push eax
    Push(c, c.ecx);  // 005D6138 push ecx
    c.eax = c.esp;  // 005D6139 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005D613B mov [esp+0x64], esp
    W32(c.eax, c.ebx);  // 005D613F mov [eax], ebx
    CallAt(c, 0x0011E570, 0x005D6146);  // 005D6141 call 0x0011E570
    Push(c, 0x0u);  // 005D6146 push 0x00
    CallAt(c, 0x0011E540, 0x005D614D);  // 005D6148 call 0x0011E540
    Push(c, c.ebx);  // 005D614D push ebx
    CallAt(c, R32(0x922574u), 0x005D6154);  // 005D614E call [0x00922574]
    Push(c, 0x113DAC43u);  // 005D6154 push 0x113DAC43
    Push(c, c.esi);  // 005D6159 push esi
    CallAt(c, R32(0x9221A4u), 0x005D6160);  // 005D615A call [0x009221A4]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8Cu)));  // 005D6160 mov bl, byte ptr [esp+0x8C]
    c.esp = c.esp + 0x18u;  // 005D6167 add esp, 0x18
    if ((c.ebx & 0xFF) == 0x1u) {  // 005D616D jnz 0x005D6185
        c.eax = R32(0x921EBCu);  // 005D616F mov eax, [0x00921EBC]
        c.eax = R32(c.eax + 0x7F8u);  // 005D6174 mov eax, [eax+0x7F8]
        Push(c, c.eax);  // 005D617A push eax
        Push(c, c.esi);  // 005D617B push esi
        CallAt(c, R32(0x92268Cu), 0x005D6182);  // 005D617C call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 005D6182 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x78u);  // 005D6185 mov eax, [esp+0x78]
    if (c.eax == 0) goto loc_005D61E6;  // 005D618B jz 0x005D61E6
    if ((c.ebx & 0xFF) != 0) goto loc_005D61E6;  // 005D618F jnz 0x005D61E6
    Push(c, 0x82DDA8u);  // 005D6191 push 0x82DDA8
    c.ecx = c.esp + 0x60u;  // 005D6196 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x005D619F);  // 005D619A call 0x0011EB50
    Push(c, 0x0u);  // 005D619F push 0x00
    Push(c, 0x0u);  // 005D61A1 push 0x00
    c.ecx = c.esp + 0x64u;  // 005D61A3 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 005D61A7 push ecx
    c.edx = c.esp + 0x84u;  // 005D61A8 lea edx, [esp+0x84]
    Push(c, c.edx);  // 005D61AF push edx
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 005D61B0 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221CCu), 0x005D61BB);  // 005D61B5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005D61BB add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 005D61C1 jnz 0x005D61C5
        c.eax = 0u;  // 005D61C3 xor eax, eax
    }
    c.ecx = c.esp + 0x5Cu;  // 005D61C5 lea ecx, [esp+0x5C]
    W32(c.esp + 0x18u, c.eax);  // 005D61C9 mov [esp+0x18], eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 005D61CD mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x005D61D7);  // 005D61D2 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 005D61D7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D61DB push eax
    Push(c, c.esi);  // 005D61DC push esi
    CallAt(c, R32(0x922688u), 0x005D61E3);  // 005D61DD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005D61E3 add esp, 0x08
loc_005D61E6:
    c.ecx = c.esp + 0x60u;  // 005D61E6 lea ecx, [esp+0x60]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005D61EA mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x005D61F4);  // 005D61EF call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 005D61F4 lea ecx, [esp+0x64]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005D61F8 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x005D6202);  // 005D61FD call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 005D6202 lea ecx, [esp+0x78]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005D6206 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D6213);  // 005D620E call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 005D6213 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005D6217 pop edi
    c.esi = Pop(c);  // 005D6218 pop esi
    c.ebp = Pop(c);  // 005D6219 pop ebp
    W32(c.fs_base, c.ecx);  // 005D621A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D6221 pop ebx
    c.esp = c.esp + 0x48u;  // 005D6222 add esp, 0x48
    return Ret(c);  // 005D6225 ret
}

// BroLvl_gela_Event3BunkerAPosCheck_WaitFrames_5D96E0 (005D96E0): the texts 305, trig_evnt03_bunkerA_pos_check, trig_evnt03_player_in_bunker, door_event03_0, stop c47s, stop mortars, event2 complete, stop water mines, delete drones, event 2 mg A neutralized, BG_GELA_INT_1; calls ScriptString_FromText, BroLvl_gela_SetFriendlyChain, BroLvl_gela_AnimGuysCall, BroLvl_gela_WaitTriggerOff, BroLvl_gela_GetEntArray_RotateTo_5BDE20, Scr_HashName, Scr_WaitFrames, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x922310; an SEH frame
void BroLvl_gela_Event3BunkerAPosCheck_WaitFrames_5D96E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D96E0 push 0xFFFFFFFF
    Push(c, 0x350D8Du);  // 005D96E2 push 0x350D8D
    c.eax = R32(c.fs_base);  // 005D96E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D96ED push eax
    W32(c.fs_base, c.esp);  // 005D96EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005D96F5 sub esp, 0x14
    Push(c, c.esi);  // 005D96F8 push esi
    Push(c, c.ecx);  // 005D96F9 push ecx
    c.ecx = c.esp;  // 005D96FA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D96FC mov [esp+0x0C], esp
    Push(c, 0x80BB9Cu);  // 005D9700 push 0x80BB9C
    CallAt(c, 0x0011EB50, 0x005D970A);  // 005D9705 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D970F);  // 005D970A call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D970F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D9714 add esp, 0x04
    if (c.eax != 0) {  // 005D9719 jz 0x005D9720
        c.eax = c.eax + 0x4u;  // 005D971B add eax, 0x04
        goto loc_005D9722;  // 005D971E jmp 0x005D9722
    }
    c.eax = 0u;  // 005D9720 xor eax, eax
loc_005D9722:
    c.esi = R32(c.eax);  // 005D9722 mov esi, [eax]
    Push(c, 0xCu);  // 005D9724 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D972C);  // 005D9726 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D972C add esp, 0x04
    if (c.eax != 0) {  // 005D9731 jz 0x005D9745
        W32(c.eax, 0x7F5BA0u);  // 005D9733 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D5D80u);  // 005D9739 mov dword ptr [eax+0x04], 0x5D5D80
        W32(c.eax + 0x8u, c.esi);  // 005D9740 mov [eax+0x08], esi
        goto loc_005D9747;  // 005D9743 jmp 0x005D9747
    }
    c.eax = 0u;  // 005D9745 xor eax, eax
loc_005D9747:
    Push(c, 0x0u);  // 005D9747 push 0x00
    Push(c, c.eax);  // 005D9749 push eax
    Push(c, c.esi);  // 005D974A push esi
    Push(c, 0x0u);  // 005D974B push 0x00
    Push(c, 0x0u);  // 005D974D push 0x00
    Push(c, 0x0u);  // 005D974F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D9757);  // 005D9751 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D9757 add esp, 0x14
    c.ecx = c.esp;  // 005D975A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D975C mov [esp+0x0C], esp
    Push(c, 0x80BB7Cu);  // 005D9760 push 0x80BB7C
    CallAt(c, 0x0011EB50, 0x005D976A);  // 005D9765 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005D976F);  // 005D976A call 0x005D5570
    c.ecx = c.esp;  // 005D976F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005D9771 mov [esp+0x0C], esp
    Push(c, 0x80BB5Cu);  // 005D9775 push 0x80BB5C
    CallAt(c, 0x0011EB50, 0x005D977F);  // 005D977A call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D9784);  // 005D977F call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005D9784 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D9789 add esp, 0x04
    if (c.eax != 0) {  // 005D978E jz 0x005D9795
        c.esi = c.eax + 0x4u;  // 005D9790 lea esi, [eax+0x04]
        goto loc_005D9797;  // 005D9793 jmp 0x005D9797
    }
    c.esi = 0u;  // 005D9795 xor esi, esi
loc_005D9797:
    c.xmm[0] = X86Xmm{};  // 005D9797 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005D979A sub esp, 0x0C
    c.eax = c.esp;  // 005D979D mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D979F movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 005D97A5 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 005D97A9 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005D97AB movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005D97B1 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D97B5 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 005D97BB mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D97BF push ecx
    W32(c.eax + 0x4u, c.edx);  // 005D97C0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005D97C3 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005D97C6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D97C8 mov [esp+0x18], esp
    Push(c, 0x80BB4Cu);  // 005D97CC push 0x80BB4C
    CallAt(c, 0x0011EB50, 0x005D97D6);  // 005D97D1 call 0x0011EB50
    c.edx = R32(c.esi);  // 005D97D6 mov edx, [esi]
    Push(c, c.ecx);  // 005D97D8 push ecx
    c.eax = c.esp;  // 005D97D9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D97DB mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D97DF mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005D97E6);  // 005D97E1 call 0x005BDE20
    c.eax = R32(0x921EBCu);  // 005D97E6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005D97EB add esp, 0x14
    if (c.eax != 0) {  // 005D97F0 jz 0x005D97F7
        c.esi = c.eax + 0x4u;  // 005D97F2 lea esi, [eax+0x04]
        goto loc_005D97F9;  // 005D97F5 jmp 0x005D97F9
    }
    c.esi = 0u;  // 005D97F7 xor esi, esi
loc_005D97F9:
    c.eax = c.esp + 0x8u;  // 005D97F9 lea eax, [esp+0x08]
    Push(c, 0x808D10u);  // 005D97FD push 0x808D10
    Push(c, c.eax);  // 005D9802 push eax
    CallAt(c, 0x0011D890, 0x005D9808);  // 005D9803 call 0x0011D890
    c.eax = R32(c.eax);  // 005D9808 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D980A mov ecx, [esi]
    Push(c, c.eax);  // 005D980C push eax
    Push(c, c.ecx);  // 005D980D push ecx
    CallAt(c, R32(0x9221A4u), 0x005D9814);  // 005D980E call [0x009221A4]
    Push(c, 0x0u);  // 005D9814 push 0x00
    CallAt(c, 0x0011E540, 0x005D981B);  // 005D9816 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005D981B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005D9820 add esp, 0x14
    if (c.eax != 0) {  // 005D9825 jz 0x005D982C
        c.eax = c.eax + 0x4u;  // 005D9827 add eax, 0x04
        goto loc_005D982E;  // 005D982A jmp 0x005D982E
    }
    c.eax = 0u;  // 005D982C xor eax, eax
loc_005D982E:
    LoadSS(c, 0, R32(0x83EEF8u));  // 005D982E movss xmm0, dword ptr [0x0083EEF8]
    c.esi = R32(c.eax);  // 005D9836 mov esi, [eax]
    Push(c, 0x18u);  // 005D9838 push 0x18
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005D983A movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x005D9846);  // 005D9840 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D9846 add esp, 0x04
    if (c.eax != 0) {  // 005D984B jz 0x005D9874
        c.ecx = R32(c.esp + 0x8u);  // 005D984D mov ecx, [esp+0x08]
        W32(c.eax, 0x8023D4u);  // 005D9851 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x5D6C00u);  // 005D9857 mov dword ptr [eax+0x04], 0x5D6C00
        W32(c.eax + 0x8u, c.esi);  // 005D985E mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x8u);  // 005D9861 mov dword ptr [eax+0x0C], 0x08
        W32(c.eax + 0x10u, 0xAu);  // 005D9868 mov dword ptr [eax+0x10], 0x0A
        W32(c.eax + 0x14u, c.ecx);  // 005D986F mov [eax+0x14], ecx
        goto loc_005D9876;  // 005D9872 jmp 0x005D9876
    }
    c.eax = 0u;  // 005D9874 xor eax, eax
loc_005D9876:
    Push(c, 0x0u);  // 005D9876 push 0x00
    Push(c, c.eax);  // 005D9878 push eax
    Push(c, c.esi);  // 005D9879 push esi
    Push(c, 0x0u);  // 005D987A push 0x00
    Push(c, 0x0u);  // 005D987C push 0x00
    Push(c, 0x0u);  // 005D987E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D9886);  // 005D9880 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D9886 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005D988B add esp, 0x18
    if (c.eax != 0) {  // 005D9890 jz 0x005D9897
        c.esi = c.eax + 0x4u;  // 005D9892 lea esi, [eax+0x04]
        goto loc_005D9899;  // 005D9895 jmp 0x005D9899
    }
    c.esi = 0u;  // 005D9897 xor esi, esi
loc_005D9899:
    c.edx = c.esp + 0x8u;  // 005D9899 lea edx, [esp+0x08]
    Push(c, 0x808EE4u);  // 005D989D push 0x808EE4
    Push(c, c.edx);  // 005D98A2 push edx
    CallAt(c, 0x0011D890, 0x005D98A8);  // 005D98A3 call 0x0011D890
    c.eax = R32(c.eax);  // 005D98A8 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D98AA mov ecx, [esi]
    Push(c, c.eax);  // 005D98AC push eax
    Push(c, c.ecx);  // 005D98AD push ecx
    CallAt(c, R32(0x9221A4u), 0x005D98B4);  // 005D98AE call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D98B4 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D98B9 add esp, 0x10
    if (c.eax != 0) {  // 005D98BE jz 0x005D98C5
        c.esi = c.eax + 0x4u;  // 005D98C0 lea esi, [eax+0x04]
        goto loc_005D98C7;  // 005D98C3 jmp 0x005D98C7
    }
    c.esi = 0u;  // 005D98C5 xor esi, esi
loc_005D98C7:
    c.eax = c.esp + 0x8u;  // 005D98C7 lea eax, [esp+0x08]
    Push(c, 0x80A480u);  // 005D98CB push 0x80A480
    Push(c, c.eax);  // 005D98D0 push eax
    CallAt(c, 0x0011D890, 0x005D98D6);  // 005D98D1 call 0x0011D890
    c.eax = R32(c.eax);  // 005D98D6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D98D8 mov ecx, [esi]
    Push(c, c.eax);  // 005D98DA push eax
    Push(c, c.ecx);  // 005D98DB push ecx
    CallAt(c, R32(0x9221A4u), 0x005D98E2);  // 005D98DC call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D98E2 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D98E7 add esp, 0x10
    if (c.eax != 0) {  // 005D98EC jz 0x005D98F3
        c.esi = c.eax + 0x4u;  // 005D98EE lea esi, [eax+0x04]
        goto loc_005D98F5;  // 005D98F1 jmp 0x005D98F5
    }
    c.esi = 0u;  // 005D98F3 xor esi, esi
loc_005D98F5:
    c.ecx = c.esp + 0x8u;  // 005D98F5 lea ecx, [esp+0x08]
    Push(c, 0x80B7C8u);  // 005D98F9 push 0x80B7C8
    Push(c, c.ecx);  // 005D98FE push ecx
    CallAt(c, 0x0011D890, 0x005D9904);  // 005D98FF call 0x0011D890
    c.eax = R32(c.eax);  // 005D9904 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D9906 mov ecx, [esi]
    Push(c, c.eax);  // 005D9908 push eax
    Push(c, c.ecx);  // 005D9909 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D9910);  // 005D990A call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D9910 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D9915 add esp, 0x10
    if (c.eax != 0) {  // 005D991A jz 0x005D9921
        c.esi = c.eax + 0x4u;  // 005D991C lea esi, [eax+0x04]
        goto loc_005D9923;  // 005D991F jmp 0x005D9923
    }
    c.esi = 0u;  // 005D9921 xor esi, esi
loc_005D9923:
    c.edx = c.esp + 0x8u;  // 005D9923 lea edx, [esp+0x08]
    Push(c, 0x808F88u);  // 005D9927 push 0x808F88
    Push(c, c.edx);  // 005D992C push edx
    CallAt(c, 0x0011D890, 0x005D9932);  // 005D992D call 0x0011D890
    c.eax = R32(c.eax);  // 005D9932 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D9934 mov ecx, [esi]
    Push(c, c.eax);  // 005D9936 push eax
    Push(c, c.ecx);  // 005D9937 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D993E);  // 005D9938 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005D993E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005D9943 add esp, 0x10
    if (c.eax != 0) {  // 005D9948 jz 0x005D994F
        c.esi = c.eax + 0x4u;  // 005D994A lea esi, [eax+0x04]
        goto loc_005D9951;  // 005D994D jmp 0x005D9951
    }
    c.esi = 0u;  // 005D994F xor esi, esi
loc_005D9951:
    c.eax = c.esp + 0x8u;  // 005D9951 lea eax, [esp+0x08]
    Push(c, 0x80BA90u);  // 005D9955 push 0x80BA90
    Push(c, c.eax);  // 005D995A push eax
    CallAt(c, 0x0011D890, 0x005D9960);  // 005D995B call 0x0011D890
    c.eax = R32(c.eax);  // 005D9960 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005D9962 mov ecx, [esi]
    Push(c, c.eax);  // 005D9964 push eax
    Push(c, c.ecx);  // 005D9965 push ecx
    CallAt(c, R32(0x9221A4u), 0x005D996C);  // 005D9966 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005D996C add esp, 0x10
    Push(c, 0x80BB3Cu);  // 005D996F push 0x80BB3C
    c.ecx = c.esp + 0x8u;  // 005D9974 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005D997D);  // 005D9978 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 005D997D lea ecx, [esp+0x04]
    Push(c, 0x3F800000u);  // 005D9981 push 0x3F800000
    Push(c, c.ecx);  // 005D9986 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 005D9987 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922310u), 0x005D9995);  // 005D998F call [0x00922310]
    c.esp = c.esp + 0x8u;  // 005D9995 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005D9998 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005D999C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D99A9);  // 005D99A4 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005D99A9 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 005D99AD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D99B4 pop esi
    c.esp = c.esp + 0x20u;  // 005D99B5 add esp, 0x20
    return Ret(c);  // 005D99B8 ret
}

// BroLvl_gela_Event3BunkerBDeadEnd_WaitLoop_5DA550 (005DA550): the texts gela_zone08, 365, trig_evnt03_bunkerB_pos_check2, trig_evnt03_bunkerB_dead_end, door_event03_8, gela_zone01, gela_zone02, gela_zone03, gela_zone04, gela_zone05, gela_zone06, gela_zone07, gela_bunkers, gela_zone09, gela_dyn_vehicles1, gela_dyn_vehicles2, event03_bunker_dead_end, 400; calls ScriptString_FromText, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, BroLvl_gela_SetFriendlyChain, BroLvl_gela_AnimGuysCall, BroLvl_gela_WaitTriggerOff, BroLvl_gela_GetEntArray_RotateTo_5BDE20, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release, BroLvl_gela_Event3BunkerBEnd, Scr_Wait, DynArray_Resize, ScrField_anim_alertness; the script interface's 0x9221A4, 0x922320; a loop; an SEH frame
void BroLvl_gela_Event3BunkerBDeadEnd_WaitLoop_5DA550(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005DA550 push 0xFFFFFFFF
    Push(c, 0x350E4Bu);  // 005DA552 push 0x350E4B
    c.eax = R32(c.fs_base);  // 005DA557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DA55D push eax
    W32(c.fs_base, c.esp);  // 005DA55E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005DA565 sub esp, 0x18
    Push(c, c.esi);  // 005DA568 push esi
    Push(c, c.edi);  // 005DA569 push edi
    Push(c, c.ecx);  // 005DA56A push ecx
    c.ecx = c.esp;  // 005DA56B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA56D mov [esp+0x10], esp
    Push(c, 0x808FC4u);  // 005DA571 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005DA57B);  // 005DA576 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005DA580);  // 005DA57B call 0x005BD7B0
    c.ecx = c.esp;  // 005DA580 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA582 mov [esp+0x10], esp
    Push(c, 0x80B74Cu);  // 005DA586 push 0x80B74C
    CallAt(c, 0x0011EB50, 0x005DA590);  // 005DA58B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DA595);  // 005DA590 call 0x005BD570
    c.ecx = c.esp;  // 005DA595 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA597 mov [esp+0x10], esp
    Push(c, 0x80BDE4u);  // 005DA59B push 0x80BDE4
    CallAt(c, 0x0011EB50, 0x005DA5A5);  // 005DA5A0 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005DA5AA);  // 005DA5A5 call 0x005D5570
    c.ecx = c.esp;  // 005DA5AA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA5AC mov [esp+0x10], esp
    Push(c, 0x80BDC4u);  // 005DA5B0 push 0x80BDC4
    CallAt(c, 0x0011EB50, 0x005DA5BA);  // 005DA5B5 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DA5BF);  // 005DA5BA call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005DA5BF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DA5C4 add esp, 0x04
    if (c.eax != 0) {  // 005DA5C9 jz 0x005DA5D0
        c.esi = c.eax + 0x4u;  // 005DA5CB lea esi, [eax+0x04]
        goto loc_005DA5D2;  // 005DA5CE jmp 0x005DA5D2
    }
    c.esi = 0u;  // 005DA5D0 xor esi, esi
loc_005DA5D2:
    c.xmm[0] = X86Xmm{};  // 005DA5D2 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005DA5D5 sub esp, 0x0C
    c.eax = c.esp;  // 005DA5D8 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DA5DA movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 005DA5E0 mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 005DA5E4 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005DA5E6 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 005DA5EC mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DA5F0 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 005DA5F6 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 005DA5FA push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DA5FB mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DA5FE mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DA601 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DA603 mov [esp+0x1C], esp
    Push(c, 0x80BDB4u);  // 005DA607 push 0x80BDB4
    CallAt(c, 0x0011EB50, 0x005DA611);  // 005DA60C call 0x0011EB50
    c.edx = R32(c.esi);  // 005DA611 mov edx, [esi]
    Push(c, c.ecx);  // 005DA613 push ecx
    c.eax = c.esp;  // 005DA614 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005DA616 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005DA61A mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005DA621);  // 005DA61C call 0x005BDE20
    c.eax = R32(0x921EBCu);  // 005DA621 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005DA626 add esp, 0x14
    if (c.eax != 0) {  // 005DA62B jz 0x005DA632
        c.eax = c.eax + 0x4u;  // 005DA62D add eax, 0x04
        goto loc_005DA634;  // 005DA630 jmp 0x005DA634
    }
    c.eax = 0u;  // 005DA632 xor eax, eax
loc_005DA634:
    c.eax = R32(c.eax);  // 005DA634 mov eax, [eax]
    Push(c, 0x8BAA2E62u);  // 005DA636 push 0x8BAA2E62
    Push(c, c.eax);  // 005DA63B push eax
    CallAt(c, R32(0x9221A4u), 0x005DA642);  // 005DA63C call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005DA642 add esp, 0x04
    c.ecx = c.esp;  // 005DA645 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA647 mov [esp+0x10], esp
    Push(c, 0x80BBA0u);  // 005DA64B push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x005DA655);  // 005DA650 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA65A);  // 005DA655 call 0x005BD860
    c.ecx = c.esp;  // 005DA65A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA65C mov [esp+0x10], esp
    Push(c, 0x80B920u);  // 005DA660 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005DA66A);  // 005DA665 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA66F);  // 005DA66A call 0x005BD860
    c.ecx = c.esp;  // 005DA66F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA671 mov [esp+0x10], esp
    Push(c, 0x80BDA8u);  // 005DA675 push 0x80BDA8
    CallAt(c, 0x0011EB50, 0x005DA67F);  // 005DA67A call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA684);  // 005DA67F call 0x005BD860
    c.ecx = c.esp;  // 005DA684 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA686 mov [esp+0x10], esp
    Push(c, 0x80BBACu);  // 005DA68A push 0x80BBAC
    CallAt(c, 0x0011EB50, 0x005DA694);  // 005DA68F call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA699);  // 005DA694 call 0x005BD860
    c.ecx = c.esp;  // 005DA699 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA69B mov [esp+0x10], esp
    Push(c, 0x80BD9Cu);  // 005DA69F push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x005DA6A9);  // 005DA6A4 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA6AE);  // 005DA6A9 call 0x005BD860
    c.ecx = c.esp;  // 005DA6AE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA6B0 mov [esp+0x10], esp
    Push(c, 0x80BCE0u);  // 005DA6B4 push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x005DA6BE);  // 005DA6B9 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA6C3);  // 005DA6BE call 0x005BD860
    c.ecx = c.esp;  // 005DA6C3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA6C5 mov [esp+0x10], esp
    Push(c, 0x80BCD4u);  // 005DA6C9 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x005DA6D3);  // 005DA6CE call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA6D8);  // 005DA6D3 call 0x005BD860
    c.ecx = c.esp;  // 005DA6D8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA6DA mov [esp+0x10], esp
    Push(c, 0x80A3B0u);  // 005DA6DE push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005DA6E8);  // 005DA6E3 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005DA6ED);  // 005DA6E8 call 0x005BD860
    c.ecx = c.esp;  // 005DA6ED mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA6EF mov [esp+0x10], esp
    Push(c, 0x8091F4u);  // 005DA6F3 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005DA6FD);  // 005DA6F8 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005DA702);  // 005DA6FD call 0x005BD800
    c.ecx = c.esp;  // 005DA702 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005DA704 mov [esp+0x10], esp
    Push(c, 0x808F48u);  // 005DA708 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005DA712);  // 005DA70D call 0x0011EB50
    Push(c, c.ecx);  // 005DA712 push ecx
    c.ecx = c.esp;  // 005DA713 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DA715 mov [esp+0x18], esp
    Push(c, 0x808F34u);  // 005DA719 push 0x808F34
    W32(c.esp + 0x34u, 0x0u);  // 005DA71E mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x005DA72B);  // 005DA726 call 0x0011EB50
    c.esi = c.esi | 0xFFFFFFFFu;  // 005DA72B or esi, 0xFFFFFFFF
    W32(c.esp + 0x30u, c.esi);  // 005DA72E mov [esp+0x30], esi
    CallAt(c, 0x005BD8D0, 0x005DA737);  // 005DA732 call 0x005BD8D0
    c.esp = c.esp + 0x8u;  // 005DA737 add esp, 0x08
    Push(c, 0x80BD84u);  // 005DA73A push 0x80BD84
    c.ecx = c.esp + 0xCu;  // 005DA73F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005DA748);  // 005DA743 call 0x0011EB50
    c.eax = R32(c.eax);  // 005DA748 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x1u);  // 005DA74C mov dword ptr [esp+0x28], 0x01
    if (ua != 0) {  // 005DA754 jz 0x005DA75B
        c.eax = c.eax + 0x6u;  // 005DA756 add eax, 0x06
        goto loc_005DA75D;  // 005DA759 jmp 0x005DA75D
    }
    c.eax = 0u;  // 005DA75B xor eax, eax
loc_005DA75D:
    Push(c, c.eax);  // 005DA75D push eax
    CallAt(c, R32(0x922320u), 0x005DA764);  // 005DA75E call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005DA764 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 005DA767 lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 005DA76B mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x005DA774);  // 005DA76F call 0x0011D640
    CallAt(c, 0x005CDC90, 0x005DA779);  // 005DA774 call 0x005CDC90
    Push(c, 0x3F800000u);  // 005DA779 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005DA783);  // 005DA77E call 0x0011E4F0
    c.ecx = c.esp;  // 005DA783 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DA785 mov [esp+0x14], esp
    Push(c, 0x7F7680u);  // 005DA789 push 0x7F7680
    CallAt(c, 0x0011EB50, 0x005DA793);  // 005DA78E call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DA798);  // 005DA793 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DA798 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DA79D mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005DA7A3 add esp, 0x04
    c.esi = 0u;  // 005DA7A6 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005DA7FF;  // 005DA7AA jle 0x005DA7FF
    c.esp = c.esp;  // 005DA7AC lea esp, [esp]
loc_005DA7B0:
    c.edi = c.eax + 0x8ACu;  // 005DA7B0 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005DA7B9 jnb 0x005DA7C2
        c.eax = R32(c.edi);  // 005DA7BB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005DA7BD lea eax, [eax+esi*4]
        goto loc_005DA7D6;  // 005DA7C0 jmp 0x005DA7D6
    }
    c.eax = c.esi + 0x1u;  // 005DA7C2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DA7C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DA7C8 push ecx
    Push(c, c.eax);  // 005DA7C9 push eax
    c.ecx = c.edi;  // 005DA7CA mov ecx, edi
    CallAt(c, 0x00015A90, 0x005DA7D1);  // 005DA7CC call 0x00015A90
    c.edx = R32(c.edi);  // 005DA7D1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005DA7D3 lea eax, [edx+esi*4]
loc_005DA7D6:
    c.eax = R32(c.eax);  // 005DA7D6 mov eax, [eax]
    Push(c, c.ecx);  // 005DA7D8 push ecx
    c.ecx = c.esp;  // 005DA7D9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DA7DB mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 005DA7DF mov [ecx], eax
    CallAt(c, 0x00190070, 0x005DA7E6);  // 005DA7E1 call 0x00190070
    W32(c.eax, 0xC028584Cu);  // 005DA7E6 mov dword ptr [eax], 0xC028584C
    c.eax = R32(0x921EBCu);  // 005DA7EC mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005DA7F1 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005DA7F7 add esp, 0x04
    c.esi = c.esi + 1u;  // 005DA7FA inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005DA7B0;  // 005DA7FD jl 0x005DA7B0
loc_005DA7FF:
    c.ecx = R32(c.esp + 0x20u);  // 005DA7FF mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005DA803 pop edi
    W32(c.fs_base, c.ecx);  // 005DA804 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005DA80B pop esi
    c.esp = c.esp + 0x24u;  // 005DA80C add esp, 0x24
    return Ret(c);  // 005DA80F ret
}

// BroLvl_gela_CheckpointBunkerDeadEnd_WaitFrames_5DE1C0 (005DE1C0): the texts r_zfar, pos_checkpoint_bunker_dead_end, clear_squad_array, ent_evnt03_bunkerB_pipes_wall, ent_evnt03_bunkerB_pipes_wall_d, ent_event03_bunkerB_bomb, active; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, BroLvl_gela_PositionArray, Scr_GetArgStrings, DynArray_Resize, BroLvl_gela_Wait_5D66B0; the script interface's 0x9222E8, 0x9221C4, 0x922540, 0x922568, 0x922564, 0x922570, 0x9222B4, 0x9222D0, 0x9222D4; an SEH frame
void BroLvl_gela_CheckpointBunkerDeadEnd_WaitFrames_5DE1C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DE1C0 push 0xFFFFFFFF
    Push(c, 0x351296u);  // 005DE1C2 push 0x351296
    c.eax = R32(c.fs_base);  // 005DE1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DE1CD push eax
    W32(c.fs_base, c.esp);  // 005DE1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005DE1D5 sub esp, 0x28
    Push(c, c.ebx);  // 005DE1D8 push ebx
    Push(c, c.ebp);  // 005DE1D9 push ebp
    Push(c, c.esi);  // 005DE1DA push esi
    Push(c, c.edi);  // 005DE1DB push edi
    Push(c, 0x2000u);  // 005DE1DC push 0x2000
    Push(c, 0x83C34Cu);  // 005DE1E1 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005DE1EC);  // 005DE1E6 call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005DE1EC add esp, 0x08
    Push(c, 0x80C388u);  // 005DE1EF push 0x80C388
    c.ecx = c.esp + 0x14u;  // 005DE1F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE1FD);  // 005DE1F8 call 0x0011EB50
    Push(c, 0x0u);  // 005DE1FD push 0x00
    Push(c, 0x0u);  // 005DE1FF push 0x00
    Push(c, 0x0u);  // 005DE201 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005DE203 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DE207 push 0xD786B4C
    Push(c, c.eax);  // 005DE20C push eax
    W32(c.esp + 0x54u, 0x0u);  // 005DE20D mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x005DE21B);  // 005DE215 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005DE21B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005DE21E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DE221 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005DE225 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005DE227 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE230);  // 005DE22B call 0x0011D640
    Push(c, 0x0u);  // 005DE230 push 0x00
    CallAt(c, 0x0011E540, 0x005DE237);  // 005DE232 call 0x0011E540
    LoadSS(c, 0, R32(0x922EACu));  // 005DE237 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 005DE23F add esp, 0x04
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DE242 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 005DE248 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DE24C push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005DE24D movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 005DE253 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DE257 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 005DE25D mov eax, [esp+0x20]
    Push(c, c.edx);  // 005DE261 push edx
    Push(c, c.eax);  // 005DE262 push eax
    Push(c, c.ecx);  // 005DE263 push ecx
    c.eax = c.esp;  // 005DE264 mov eax, esp
    W32(c.eax, c.esi);  // 005DE266 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005DE26D);  // 005DE268 call 0x005C7440
    Push(c, 0x0u);  // 005DE26D push 0x00
    CallAt(c, 0x0011E540, 0x005DE274);  // 005DE26F call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005DE274 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005DE27A mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 005DE280 push eax
    CallAt(c, R32(0x922540u), 0x005DE287);  // 005DE281 call [0x00922540]
    c.edx = R32(0x921EBCu);  // 005DE287 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A4u);  // 005DE28D mov eax, [edx+0x8A4]
    Push(c, c.eax);  // 005DE293 push eax
    CallAt(c, R32(0x922540u), 0x005DE29A);  // 005DE294 call [0x00922540]
    Push(c, 0x0u);  // 005DE29A push 0x00
    CallAt(c, 0x0011E540, 0x005DE2A1);  // 005DE29C call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005DE2A1 add esp, 0x20
    Push(c, 0x80A2ECu);  // 005DE2A4 push 0x80A2EC
    c.ecx = c.esp + 0x14u;  // 005DE2A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE2B2);  // 005DE2AD call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005DE2B2 mov ecx, [0x00921EBC]
    Push(c, 0x0u);  // 005DE2B8 push 0x00
    c.ecx = c.ecx + 0x8ACu;  // 005DE2BA add ecx, 0x8AC
    Push(c, c.ecx);  // 005DE2C0 push ecx
    c.eax = 0x2D36ED4Eu;  // 005DE2C1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DE2C6 push eax
    c.edx = c.esp + 0x1Cu;  // 005DE2C7 lea edx, [esp+0x1C]
    c.edi = 0x1u;  // 005DE2CB mov edi, 0x01
    Push(c, c.edx);  // 005DE2D0 push edx
    W32(c.esp + 0x50u, c.edi);  // 005DE2D1 mov [esp+0x50], edi
    CallAt(c, 0x0011F5D0, 0x005DE2DA);  // 005DE2D5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DE2DA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DE2DD lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 005DE2E1 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE2EA);  // 005DE2E5 call 0x0011D640
    Push(c, 0x0u);  // 005DE2EA push 0x00
    CallAt(c, 0x0011E540, 0x005DE2F1);  // 005DE2EC call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005DE2F1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DE2F7 mov eax, [esi+0x8B4]
    c.esp = c.esp + 0x4u;  // 005DE2FD add esp, 0x04
    c.esi = c.esi + 0x8ACu;  // 005DE300 add esi, 0x8AC
    if (int32_t(c.eax) == 0) {  // 005DE308 jnbe 0x005DE314
        Push(c, 0x4u);  // 005DE30A push 0x04
        Push(c, c.edi);  // 005DE30C push edi
        c.ecx = c.esi;  // 005DE30D mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE314);  // 005DE30F call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005DE314 mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005DE319 mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005DE31B mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005DE321 mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005DE323 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DE329 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DE32F add esi, 0x8AC
    ua = c.eax; ub = c.edi;
    c.ebx = 0x2u;  // 005DE337 mov ebx, 0x02
    if (ua <= ub) {  // 005DE33C jnbe 0x005DE348
        Push(c, 0x5u);  // 005DE33E push 0x05
        Push(c, c.ebx);  // 005DE340 push ebx
        c.ecx = c.esi;  // 005DE341 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE348);  // 005DE343 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DE348 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005DE34A mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005DE350 mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005DE356 add eax, 0x04
    W32(c.eax, c.ecx);  // 005DE359 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005DE35B mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DE361 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DE367 add esi, 0x8AC
    if (c.eax <= c.ebx) {  // 005DE36F jnbe 0x005DE37C
        Push(c, 0x6u);  // 005DE371 push 0x06
        Push(c, 0x3u);  // 005DE373 push 0x03
        c.ecx = c.esi;  // 005DE375 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE37C);  // 005DE377 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DE37C mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005DE37E mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x840u);  // 005DE384 mov ecx, [edx+0x840]
    c.eax = c.eax + 0x8u;  // 005DE38A add eax, 0x08
    W32(c.eax, c.ecx);  // 005DE38D mov [eax], ecx
    Push(c, 0x80AB8Cu);  // 005DE38F push 0x80AB8C
    c.ecx = c.esp + 0x14u;  // 005DE394 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE39D);  // 005DE398 call 0x0011EB50
    Push(c, 0x0u);  // 005DE39D push 0x00
    Push(c, 0x0u);  // 005DE39F push 0x00
    Push(c, 0x0u);  // 005DE3A1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005DE3A3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DE3A7 push 0xD786B4C
    Push(c, c.edx);  // 005DE3AC push edx
    W32(c.esp + 0x54u, c.ebx);  // 005DE3AD mov [esp+0x54], ebx
    CallAt(c, R32(0x9221C4u), 0x005DE3B7);  // 005DE3B1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DE3B7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DE3BA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005DE3BE mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005DE3C0 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE3C9);  // 005DE3C4 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005DE3C9 push 0x80AB6C
    c.ecx = c.esp + 0x14u;  // 005DE3CE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE3D7);  // 005DE3D2 call 0x0011EB50
    Push(c, 0x0u);  // 005DE3D7 push 0x00
    Push(c, 0x0u);  // 005DE3D9 push 0x00
    Push(c, 0x0u);  // 005DE3DB push 0x00
    c.eax = c.esp + 0x1Cu;  // 005DE3DD lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DE3E1 push 0xD786B4C
    Push(c, c.eax);  // 005DE3E6 push eax
    W32(c.esp + 0x54u, 0x3u);  // 005DE3E7 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x005DE3F5);  // 005DE3EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DE3F5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DE3F8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005DE3FC mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005DE3FE mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE407);  // 005DE402 call 0x0011D640
    Push(c, 0x80AC74u);  // 005DE407 push 0x80AC74
    c.ecx = c.esp + 0x14u;  // 005DE40C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE415);  // 005DE410 call 0x0011EB50
    Push(c, 0x0u);  // 005DE415 push 0x00
    Push(c, 0x0u);  // 005DE417 push 0x00
    Push(c, 0x0u);  // 005DE419 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005DE41B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DE41F push 0xD786B4C
    Push(c, c.ecx);  // 005DE424 push ecx
    W32(c.esp + 0x54u, 0x4u);  // 005DE425 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221C4u), 0x005DE433);  // 005DE42D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DE433 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DE436 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005DE43A mov ebx, eax
    W32(c.esp + 0x40u, c.ebp);  // 005DE43C mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE445);  // 005DE440 call 0x0011D640
    Push(c, c.ebx);  // 005DE445 push ebx
    CallAt(c, R32(0x922568u), 0x005DE44C);  // 005DE446 call [0x00922568]
    Push(c, c.edi);  // 005DE44C push edi
    CallAt(c, R32(0x922568u), 0x005DE453);  // 005DE44D call [0x00922568]
    Push(c, c.esi);  // 005DE453 push esi
    CallAt(c, R32(0x922564u), 0x005DE45A);  // 005DE454 call [0x00922564]
    Push(c, c.esi);  // 005DE45A push esi
    CallAt(c, R32(0x922570u), 0x005DE461);  // 005DE45B call [0x00922570]
    Push(c, c.edi);  // 005DE461 push edi
    CallAt(c, R32(0x922570u), 0x005DE468);  // 005DE462 call [0x00922570]
    c.esp = c.esp + 0x14u;  // 005DE468 add esp, 0x14
    Push(c, 0x83AECCu);  // 005DE46B push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 005DE470 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DE479);  // 005DE474 call 0x0011EB50
    LoadSS(c, 0, R32(0x80C384u));  // 005DE479 movss xmm0, dword ptr [0x0080C384]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005DE481 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x80C380u));  // 005DE487 movss xmm0, dword ptr [0x0080C380]
    c.edx = R32(c.esp + 0x20u);  // 005DE48F mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005DE493 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808C74u));  // 005DE499 movss xmm0, dword ptr [0x00808C74]
    c.eax = R32(c.esp + 0x24u);  // 005DE4A1 mov eax, [esp+0x24]
    W32(c.esp + 0x40u, 0x5u);  // 005DE4A5 mov dword ptr [esp+0x40], 0x05
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DE4AD movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.edx);  // 005DE4B3 mov [esp+0x2C], edx
    c.ecx = R32(c.esp + 0x28u);  // 005DE4B7 mov ecx, [esp+0x28]
    c.edx = c.esp + 0x2Cu;  // 005DE4BB lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005DE4BF push edx
    W32(c.esp + 0x34u, c.eax);  // 005DE4C0 mov [esp+0x34], eax
    Push(c, 0x93F347F8u);  // 005DE4C4 push 0x93F347F8
    c.eax = c.esp + 0x1Cu;  // 005DE4C9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005DE4CD push eax
    Push(c, 0x1u);  // 005DE4CE push 0x01
    W32(c.esp + 0x44u, c.ecx);  // 005DE4D0 mov [esp+0x44], ecx
    CallAt(c, R32(0x9222B4u), 0x005DE4DA);  // 005DE4D4 call [0x009222B4]
    c.esp = c.esp + 0x10u;  // 005DE4DA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DE4DD lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 005DE4E1 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005DE4EA);  // 005DE4E5 call 0x0011D640
    Push(c, 0x1u);  // 005DE4EA push 0x01
    CallAt(c, R32(0x9222D0u), 0x005DE4F2);  // 005DE4EC call [0x009222D0]
    Push(c, 0x1u);  // 005DE4F2 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005DE4FA);  // 005DE4F4 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005DE4FA add esp, 0x08
    CallAt(c, 0x005D66B0, 0x005DE502);  // 005DE4FD call 0x005D66B0
    c.ecx = R32(c.esp + 0x38u);  // 005DE502 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005DE506 pop edi
    c.esi = Pop(c);  // 005DE507 pop esi
    c.ebp = Pop(c);  // 005DE508 pop ebp
    W32(c.fs_base, c.ecx);  // 005DE509 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DE510 pop ebx
    c.esp = c.esp + 0x34u;  // 005DE511 add esp, 0x34
    return Ret(c);  // 005DE514 ret
}

// BroLvl_gela_Event3PillboxC_RunOnLoop_5DFE30 (005DFE30): the texts trig_evnt03_pillboxC_spawn, npc_event03_pillbox_c_blocker, trig_evnt03_kcheck350, 355, SQD_HAW_MVT_10_SquadMoveI, door_event03_6; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain, BroLvl_gela_GetEntArray_RotateTo, Scr_Free; the script interface's 0x922210, 0x922D4C, 0x9222CC, 0x9222D4, 0x92268C, 0x92220C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event3PillboxC_RunOnLoop_5DFE30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DFE30 push 0xFFFFFFFF
    Push(c, 0x3513C0u);  // 005DFE32 push 0x3513C0
    c.eax = R32(c.fs_base);  // 005DFE37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DFE3D push eax
    W32(c.fs_base, c.esp);  // 005DFE3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005DFE45 sub esp, 0x1C
    Push(c, c.ebx);  // 005DFE48 push ebx
    Push(c, c.ebp);  // 005DFE49 push ebp
    Push(c, c.esi);  // 005DFE4A push esi
    Push(c, c.edi);  // 005DFE4B push edi
    Push(c, c.ecx);  // 005DFE4C push ecx
    c.ecx = c.esp;  // 005DFE4D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DFE4F mov [esp+0x14], esp
    Push(c, 0x80C67Cu);  // 005DFE53 push 0x80C67C
    CallAt(c, 0x0011EB50, 0x005DFE5D);  // 005DFE58 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DFE62);  // 005DFE5D call 0x005BD600
    c.ebx = 0u;  // 005DFE62 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 005DFE64 add esp, 0x04
    W32(c.esp + 0x14u, c.ebx);  // 005DFE67 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005DFE6B mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005DFE6F mov [esp+0x1C], ebx
    Push(c, 0x80C65Cu);  // 005DFE73 push 0x80C65C
    c.ecx = c.esp + 0x14u;  // 005DFE78 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebx);  // 005DFE7C mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x005DFE85);  // 005DFE80 call 0x0011EB50
    Push(c, c.ebx);  // 005DFE85 push ebx
    c.ecx = c.esp + 0x18u;  // 005DFE86 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DFE8A push ecx
    c.eax = 0x93C97595u;  // 005DFE8B mov eax, 0x93C97595
    Push(c, c.eax);  // 005DFE90 push eax
    c.edx = c.esp + 0x1Cu;  // 005DFE91 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DFE95 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005DFE96 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x005DFEA0);  // 005DFE9B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DFEA0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DFEA3 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005DFEA7 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005DFEB0);  // 005DFEAB call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005DFEB0 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 005DFEB4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005DFEB8 setnle al
    if (c.eax == c.ebx) goto loc_005DFF4B;  // 005DFEBD jz 0x005DFF4B
    c.edi = 0u;  // 005DFEC3 xor edi, edi
    c.esi = 0x1u;  // 005DFEC5 mov esi, 0x01
    c.ebx = c.ebx;  // 005DFECA lea ebx, [ebx]
loc_005DFED0:
    c.ebp = c.esi - 0x1u;  // 005DFED0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005DFED5 jnb 0x005DFEDF
        c.eax = R32(c.esp + 0x14u);  // 005DFED7 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005DFEDB add eax, edi
        goto loc_005DFEF4;  // 005DFEDD jmp 0x005DFEF4
    }
    c.ecx = c.esi + 0x3u;  // 005DFEDF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DFEE2 push ecx
    Push(c, c.esi);  // 005DFEE3 push esi
    c.ecx = c.esp + 0x1Cu;  // 005DFEE4 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005DFEED);  // 005DFEE8 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005DFEED mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005DFEF1 lea eax, [edi+edx*1]
loc_005DFEF4:
    c.eax = R32(c.eax);  // 005DFEF4 mov eax, [eax]
    Push(c, c.eax);  // 005DFEF6 push eax
    CallAt(c, R32(0x922210u), 0x005DFEFD);  // 005DFEF7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005DFEFD add esp, 0x04
    if (c.eax == 0) goto loc_005DFF35;  // 005DFF02 jz 0x005DFF35
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 005DFF08 jnb 0x005DFF12
        c.eax = R32(c.esp + 0x14u);  // 005DFF0A mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005DFF0E add eax, edi
        goto loc_005DFF27;  // 005DFF10 jmp 0x005DFF27
    }
    c.ecx = c.esi + 0x3u;  // 005DFF12 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DFF15 push ecx
    Push(c, c.esi);  // 005DFF16 push esi
    c.ecx = c.esp + 0x1Cu;  // 005DFF17 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005DFF20);  // 005DFF1B call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005DFF20 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 005DFF24 lea eax, [edi+edx*1]
loc_005DFF27:
    c.eax = R32(c.eax);  // 005DFF27 mov eax, [eax]
    Push(c, 0x1u);  // 005DFF29 push 0x01
    Push(c, c.eax);  // 005DFF2B push eax
    CallAt(c, R32(0x922D4Cu), 0x005DFF32);  // 005DFF2C call [0x00922D4C]
    c.esp = c.esp + 0x8u;  // 005DFF32 add esp, 0x08
loc_005DFF35:
    c.ecx = R32(c.esp + 0x1Cu);  // 005DFF35 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 005DFF39 inc esi
    c.eax = 0u;  // 005DFF3A xor eax, eax
    c.edi = c.edi + 0x4u;  // 005DFF3C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005DFF3F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005DFF44 setl al
    if (c.eax != c.ebx) goto loc_005DFED0;  // 005DFF49 jnz 0x005DFED0
loc_005DFF4B:
    Push(c, c.ecx);  // 005DFF4B push ecx
    c.ecx = c.esp;  // 005DFF4C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DFF4E mov [esp+0x14], esp
    Push(c, 0x80C644u);  // 005DFF52 push 0x80C644
    CallAt(c, 0x0011EB50, 0x005DFF5C);  // 005DFF57 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DFF61);  // 005DFF5C call 0x005C30F0
    LoadSS(c, 0, R32(0x80C640u));  // 005DFF61 movss xmm0, dword ptr [0x0080C640]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005DFF69 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x80C63Cu));  // 005DFF6F movss xmm0, dword ptr [0x0080C63C]
    c.eax = c.esp + 0x24u;  // 005DFF77 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005DFF7B push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005DFF7C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x808C40u));  // 005DFF82 movss xmm0, dword ptr [0x00808C40]
    Push(c, 0x1u);  // 005DFF8A push 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005DFF8C movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222CCu), 0x005DFF98);  // 005DFF92 call [0x009222CC]
    Push(c, 0x1u);  // 005DFF98 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005DFFA0);  // 005DFF9A call [0x009222D4]
    c.esp = c.esp + 0xCu;  // 005DFFA0 add esp, 0x0C
    c.ecx = c.esp;  // 005DFFA3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DFFA5 mov [esp+0x14], esp
    Push(c, 0x80AB54u);  // 005DFFA9 push 0x80AB54
    CallAt(c, 0x0011EB50, 0x005DFFB3);  // 005DFFAE call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DFFB8);  // 005DFFB3 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DFFB8 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005DFFBD mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005DFFC3 mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005DFFC9 push ecx
    Push(c, c.eax);  // 005DFFCA push eax
    CallAt(c, R32(0x92268Cu), 0x005DFFD1);  // 005DFFCB call [0x0092268C]
    c.esp = c.esp + 0xCu;  // 005DFFD1 add esp, 0x0C
    Push(c, 0x80B804u);  // 005DFFD4 push 0x80B804
    c.ecx = c.esp + 0x14u;  // 005DFFD9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DFFE2);  // 005DFFDD call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005DFFE2 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005DFFE8 mov eax, [ecx+0x864]
    Push(c, c.ebx);  // 005DFFEE push ebx
    Push(c, 0x9BCFE79Fu);  // 005DFFEF push 0x9BCFE79F
    c.edx = c.esp + 0x18u;  // 005DFFF4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005DFFF8 push edx
    Push(c, c.eax);  // 005DFFF9 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005DFFFA mov byte ptr [esp+0x44], 0x02
    CallAt(c, R32(0x92220Cu), 0x005E0005);  // 005DFFFF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E0005 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E0008 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005E000C mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005E0015);  // 005E0010 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E0015 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E001C jz 0x005E0023
        c.esi = c.eax + 0x4u;  // 005E001E lea esi, [eax+0x04]
        goto loc_005E0025;  // 005E0021 jmp 0x005E0025
    }
    c.esi = 0u;  // 005E0023 xor esi, esi
loc_005E0025:
    c.xmm[0] = X86Xmm{};  // 005E0025 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005E0028 movss xmm1, dword ptr [0x0083EFCC]
    c.esp = c.esp - 0xCu;  // 005E0030 sub esp, 0x0C
    c.eax = c.esp;  // 005E0033 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E0035 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 005E003B mov ecx, [esp+0x2C]
    W32(c.eax, c.ecx);  // 005E003F mov [eax], ecx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005E0041 movss [esp+0x30], xmm1
    c.edx = R32(c.esp + 0x30u);  // 005E0047 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E004B movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 005E0051 mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 005E0055 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005E0056 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E0059 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005E005C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005E005E mov [esp+0x20], esp
    Push(c, 0x80C62Cu);  // 005E0062 push 0x80C62C
    CallAt(c, 0x0011EB50, 0x005E006C);  // 005E0067 call 0x0011EB50
    c.edx = R32(c.esi);  // 005E006C mov edx, [esi]
    Push(c, c.ecx);  // 005E006E push ecx
    c.eax = c.esp;  // 005E006F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E0071 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005E0075 mov [eax], edx
    CallAt(c, 0x005BDD90, 0x005E007C);  // 005E0077 call 0x005BDD90
    c.esp = c.esp + 0x10u;  // 005E007C add esp, 0x10
    c.ecx = c.esp;  // 005E007F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E0081 mov [esp+0x14], esp
    Push(c, 0x80AB54u);  // 005E0085 push 0x80AB54
    CallAt(c, 0x0011EB50, 0x005E008F);  // 005E008A call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005E0094);  // 005E008F call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005E0094 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005E0099 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005E009F mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005E00A5 push ecx
    Push(c, c.eax);  // 005E00A6 push eax
    CallAt(c, R32(0x92268Cu), 0x005E00AD);  // 005E00A7 call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005E00AD mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005E00B2 add esp, 0x0C
    if (c.eax != c.ebx) {  // 005E00B7 jz 0x005E00BE
        c.eax = c.eax + 0x4u;  // 005E00B9 add eax, 0x04
        goto loc_005E00C0;  // 005E00BC jmp 0x005E00C0
    }
    c.eax = 0u;  // 005E00BE xor eax, eax
loc_005E00C0:
    c.esi = R32(c.eax);  // 005E00C0 mov esi, [eax]
    Push(c, 0xCu);  // 005E00C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E00CA);  // 005E00C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E00CA add esp, 0x04
    if (c.eax != c.ebx) {  // 005E00CF jz 0x005E00E3
        W32(c.eax, 0x7F5BA0u);  // 005E00D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DA490u);  // 005E00D7 mov dword ptr [eax+0x04], 0x5DA490
        W32(c.eax + 0x8u, c.esi);  // 005E00DE mov [eax+0x08], esi
        goto loc_005E00E5;  // 005E00E1 jmp 0x005E00E5
    }
    c.eax = 0u;  // 005E00E3 xor eax, eax
loc_005E00E5:
    Push(c, c.ebx);  // 005E00E5 push ebx
    Push(c, c.eax);  // 005E00E6 push eax
    Push(c, c.esi);  // 005E00E7 push esi
    Push(c, c.ebx);  // 005E00E8 push ebx
    Push(c, c.ebx);  // 005E00E9 push ebx
    Push(c, c.ebx);  // 005E00EA push ebx
    CallAt(c, R32(0x92216Cu), 0x005E00F1);  // 005E00EB call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 005E00F1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005E00F5 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005E00FA mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005E0102 jz 0x005E010D
        Push(c, c.eax);  // 005E0104 push eax
        CallAt(c, 0x002F5E10, 0x005E010A);  // 005E0105 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E010A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005E010D mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005E0111 pop edi
    c.esi = Pop(c);  // 005E0112 pop esi
    c.ebp = Pop(c);  // 005E0113 pop ebp
    W32(c.fs_base, c.ecx);  // 005E0114 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E011B pop ebx
    c.esp = c.esp + 0x28u;  // 005E011C add esp, 0x28
    return Ret(c);  // 005E011F ret
}

// BroLvl_gela_Event3BunkerBMg_WaitTill_5E0120 (005E0120): the texts trig_evnt03_bunkerB_mg, SQD_KEL_SPD_08_ImTakingFi, gela_zone08, trig_evnt03_bunkerB_bomb, door_event03_8, npc_event03_bunkerb_behind_door, ent_event03_bunkerB_bomb, ent_evnt03_bunkerB_pipes_wall_d, trig_evnt03_kcheck365, SQD_HAW_MVT_07_MoveUp; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, BroScr_TriggerOff, BroLvl_gela_GetEntArray_RotateTo, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_WaitTill, BroLvl_gela_Event3BunkerBDeadEnd; the script interface's 0x92220C, 0x9221C4, 0x922928, 0x92216C, 0x922520, 0x922568; an SEH frame
void BroLvl_gela_Event3BunkerBMg_WaitTill_5E0120(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E0120 push 0xFFFFFFFF
    Push(c, 0x3513FAu);  // 005E0122 push 0x3513FA
    c.eax = R32(c.fs_base);  // 005E0127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E012D push eax
    W32(c.fs_base, c.esp);  // 005E012E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005E0135 sub esp, 0x18
    Push(c, c.ebx);  // 005E0138 push ebx
    Push(c, c.esi);  // 005E0139 push esi
    Push(c, c.edi);  // 005E013A push edi
    Push(c, c.ecx);  // 005E013B push ecx
    c.ecx = c.esp;  // 005E013C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E013E mov [esp+0x10], esp
    Push(c, 0x80C6ECu);  // 005E0142 push 0x80C6EC
    CallAt(c, 0x0011EB50, 0x005E014C);  // 005E0147 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E0151);  // 005E014C call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005E0151 add esp, 0x04
    Push(c, 0x80C6D0u);  // 005E0154 push 0x80C6D0
    c.ecx = c.esp + 0x10u;  // 005E0159 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E0162);  // 005E015D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005E0162 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005E0167 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005E016D push 0x00
    Push(c, 0x9BCFE79Fu);  // 005E016F push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005E0174 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E0178 push ecx
    Push(c, c.eax);  // 005E0179 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 005E017A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x92220Cu), 0x005E0188);  // 005E0182 call [0x0092220C]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005E0188 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005E018B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005E018E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebx);  // 005E0192 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E019B);  // 005E0196 call 0x0011D640
    Push(c, c.ecx);  // 005E019B push ecx
    c.ecx = c.esp;  // 005E019C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E019E mov [esp+0x10], esp
    Push(c, 0x808FC4u);  // 005E01A2 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005E01AC);  // 005E01A7 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E01B1);  // 005E01AC call 0x005BD7B0
    c.esp = c.esp + 0x4u;  // 005E01B1 add esp, 0x04
    Push(c, 0x80AC90u);  // 005E01B4 push 0x80AC90
    c.ecx = c.esp + 0x10u;  // 005E01B9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E01C2);  // 005E01BD call 0x0011EB50
    Push(c, c.ecx);  // 005E01C2 push ecx
    W32(c.esp + 0x18u, c.esp);  // 005E01C3 mov [esp+0x18], esp
    c.esi = c.esp;  // 005E01C7 mov esi, esp
    Push(c, 0x0u);  // 005E01C9 push 0x00
    Push(c, 0x0u);  // 005E01CB push 0x00
    Push(c, 0x0u);  // 005E01CD push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E01CF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E01D3 push 0xD786B4C
    Push(c, c.edx);  // 005E01D8 push edx
    W32(c.esp + 0x44u, 0x1u);  // 005E01D9 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x005E01E7);  // 005E01E1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E01E7 add esp, 0x14
    W32(c.esi, c.eax);  // 005E01EA mov [esi], eax
    CallAt(c, 0x0019B830, 0x005E01F1);  // 005E01EC call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005E01F1 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005E01F4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebx);  // 005E01F8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E0201);  // 005E01FC call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E0201 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E0208 jz 0x005E020F
        c.eax = c.eax + 0x4u;  // 005E020A add eax, 0x04
        goto loc_005E0211;  // 005E020D jmp 0x005E0211
    }
    c.eax = 0u;  // 005E020F xor eax, eax
loc_005E0211:
    c.esi = R32(c.eax);  // 005E0211 mov esi, [eax]
    Push(c, 0xCu);  // 005E0213 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E021B);  // 005E0215 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E021B add esp, 0x04
    if (c.eax != 0) {  // 005E0220 jz 0x005E0234
        W32(c.eax, 0x7F5BA0u);  // 005E0222 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CDA60u);  // 005E0228 mov dword ptr [eax+0x04], 0x5CDA60
        W32(c.eax + 0x8u, c.esi);  // 005E022F mov [eax+0x08], esi
        goto loc_005E0236;  // 005E0232 jmp 0x005E0236
    }
    c.eax = 0u;  // 005E0234 xor eax, eax
loc_005E0236:
    Push(c, 0x0u);  // 005E0236 push 0x00
    Push(c, c.eax);  // 005E0238 push eax
    Push(c, c.esi);  // 005E0239 push esi
    Push(c, 0x0u);  // 005E023A push 0x00
    Push(c, 0x0u);  // 005E023C push 0x00
    Push(c, 0x0u);  // 005E023E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0246);  // 005E0240 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E0246 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E024B add esp, 0x18
    if (c.eax != 0) {  // 005E0250 jz 0x005E0257
        c.esi = c.eax + 0x4u;  // 005E0252 lea esi, [eax+0x04]
        goto loc_005E0259;  // 005E0255 jmp 0x005E0259
    }
    c.esi = 0u;  // 005E0257 xor esi, esi
loc_005E0259:
    c.xmm[0] = X86Xmm{};  // 005E0259 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005E025C movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp - 0xCu;  // 005E0264 sub esp, 0x0C
    c.eax = c.esp;  // 005E0267 mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E0269 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 005E026F mov ecx, [esp+0x24]
    W32(c.eax, c.ecx);  // 005E0273 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 005E0275 movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 005E027B mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E027F movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 005E0285 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E0289 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005E028A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E028D mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005E0290 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E0292 mov [esp+0x24], esp
    Push(c, 0x80BDB4u);  // 005E0296 push 0x80BDB4
    CallAt(c, 0x0011EB50, 0x005E02A0);  // 005E029B call 0x0011EB50
    c.edx = R32(c.esi);  // 005E02A0 mov edx, [esi]
    Push(c, c.ecx);  // 005E02A2 push ecx
    c.eax = c.esp;  // 005E02A3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E02A5 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005E02A9 mov [eax], edx
    CallAt(c, 0x005BDD90, 0x005E02B0);  // 005E02AB call 0x005BDD90
    c.esp = c.esp + 0x14u;  // 005E02B0 add esp, 0x14
    Push(c, 0x80C6B0u);  // 005E02B3 push 0x80C6B0
    c.ecx = c.esp + 0x10u;  // 005E02B8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E02C1);  // 005E02BC call 0x0011EB50
    Push(c, 0x0u);  // 005E02C1 push 0x00
    Push(c, 0x0u);  // 005E02C3 push 0x00
    Push(c, 0x0u);  // 005E02C5 push 0x00
    c.eax = c.esp + 0x18u;  // 005E02C7 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E02CB push 0xD786B4C
    Push(c, c.eax);  // 005E02D0 push eax
    W32(c.esp + 0x40u, 0x2u);  // 005E02D1 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x005E02DF);  // 005E02D9 call [0x009221C4]
    Push(c, 0x0u);  // 005E02DF push 0x00
    Push(c, c.eax);  // 005E02E1 push eax
    CallAt(c, R32(0x922520u), 0x005E02E8);  // 005E02E2 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005E02E8 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 005E02EB lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebx);  // 005E02EF mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E02F8);  // 005E02F3 call 0x0011D640
    Push(c, 0x80AC74u);  // 005E02F8 push 0x80AC74
    c.ecx = c.esp + 0x10u;  // 005E02FD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E0306);  // 005E0301 call 0x0011EB50
    Push(c, 0x0u);  // 005E0306 push 0x00
    Push(c, 0x0u);  // 005E0308 push 0x00
    Push(c, 0x0u);  // 005E030A push 0x00
    c.ecx = c.esp + 0x18u;  // 005E030C lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E0310 push 0xD786B4C
    Push(c, c.ecx);  // 005E0315 push ecx
    W32(c.esp + 0x40u, 0x3u);  // 005E0316 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x005E0324);  // 005E031E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E0324 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005E0327 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005E032B mov esi, eax
    W32(c.esp + 0x2Cu, c.ebx);  // 005E032D mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E0336);  // 005E0331 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005E0336 push 0x80AB6C
    c.ecx = c.esp + 0x10u;  // 005E033B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E0344);  // 005E033F call 0x0011EB50
    Push(c, 0x0u);  // 005E0344 push 0x00
    Push(c, 0x0u);  // 005E0346 push 0x00
    Push(c, 0x0u);  // 005E0348 push 0x00
    c.edx = c.esp + 0x18u;  // 005E034A lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E034E push 0xD786B4C
    Push(c, c.edx);  // 005E0353 push edx
    W32(c.esp + 0x40u, 0x4u);  // 005E0354 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x005E0362);  // 005E035C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E0362 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005E0365 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005E0369 mov edi, eax
    W32(c.esp + 0x2Cu, c.ebx);  // 005E036B mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E0374);  // 005E036F call 0x0011D640
    Push(c, c.esi);  // 005E0374 push esi
    CallAt(c, R32(0x922568u), 0x005E037B);  // 005E0375 call [0x00922568]
    Push(c, c.edi);  // 005E037B push edi
    CallAt(c, R32(0x922568u), 0x005E0382);  // 005E037C call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005E0382 add esp, 0x04
    c.ecx = c.esp;  // 005E0385 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E0387 mov [esp+0x18], esp
    Push(c, 0x80C698u);  // 005E038B push 0x80C698
    CallAt(c, 0x0011EB50, 0x005E0395);  // 005E0390 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005E039A);  // 005E0395 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005E039A add esp, 0x04
    Push(c, 0x809448u);  // 005E039D push 0x809448
    c.ecx = c.esp + 0x14u;  // 005E03A2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E03AB);  // 005E03A6 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005E03AB mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005E03B0 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005E03B6 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005E03B8 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005E03BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E03C1 push ecx
    Push(c, c.eax);  // 005E03C2 push eax
    W32(c.esp + 0x3Cu, 0x5u);  // 005E03C3 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x92220Cu), 0x005E03D1);  // 005E03CB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E03D1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E03D4 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 005E03D8 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D640, 0x005E03E1);  // 005E03DC call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005E03E1 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005E03E7 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005E03EC push eax
    Push(c, c.ecx);  // 005E03ED push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005E03EE mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005E03F4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E03F6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005E03FA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E0401);  // 005E03FC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005E0401 add esp, 0x08
    CallAt(c, 0x005DA550, 0x005E0409);  // 005E0404 call 0x005DA550
    c.ecx = R32(c.esp + 0x24u);  // 005E0409 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005E040D pop edi
    c.esi = Pop(c);  // 005E040E pop esi
    W32(c.fs_base, c.ecx);  // 005E040F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E0416 pop ebx
    c.esp = c.esp + 0x24u;  // 005E0417 add esp, 0x24
    return Ret(c);  // 005E041A ret
}

// BroLvl_gela_Event5Start_RunOn_5E05E0 (005E05E0): the texts gela_zone08, trig_evnt05_start, trig_evnt04_smoke, gela_bunkers, gela_dyn_vehicles1, gela_dyn_vehicles2; calls ScriptString_FromText, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0, ScriptString_Release, BroLvl_gela_WaitTriggerOff, BroScr_TriggerOff, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event5Start_RunOn_5E05E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E05E0 push 0xFFFFFFFF
    Push(c, 0x35143Eu);  // 005E05E2 push 0x35143E
    c.eax = R32(c.fs_base);  // 005E05E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E05ED push eax
    W32(c.fs_base, c.esp);  // 005E05EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005E05F5 sub esp, 0x08
    c.eax = R32(0x921EBCu);  // 005E05F8 mov eax, [0x00921EBC]
    Push(c, c.ebx);  // 005E05FD push ebx
    Push(c, c.esi);  // 005E05FE push esi
    Push(c, c.edi);  // 005E05FF push edi
    Push(c, c.ecx);  // 005E0600 push ecx
    c.ecx = c.esp;  // 005E0601 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E0603 mov [esp+0x10], esp
    Push(c, 0x808FC4u);  // 005E0607 push 0x808FC4
    W8(c.eax + 0x85Cu, uint8_t(0x0u));  // 005E060C mov byte ptr [eax+0x85C], 0x00
    CallAt(c, 0x0011EB50, 0x005E0618);  // 005E0613 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E061D);  // 005E0618 call 0x005BD7B0
    c.esp = c.esp + 0x4u;  // 005E061D add esp, 0x04
    Push(c, 0x80C728u);  // 005E0620 push 0x80C728
    c.ecx = c.esp + 0x10u;  // 005E0625 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E062E);  // 005E0629 call 0x0011EB50
    Push(c, 0x0u);  // 005E062E push 0x00
    Push(c, 0x0u);  // 005E0630 push 0x00
    Push(c, 0x0u);  // 005E0632 push 0x00
    c.ecx = c.esp + 0x18u;  // 005E0634 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005E0638 push 0xD786B4C
    Push(c, c.ecx);  // 005E063D push ecx
    W32(c.esp + 0x30u, 0x0u);  // 005E063E mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E064C);  // 005E0646 call [0x009221C4]
    Push(c, c.eax);  // 005E064C push eax
    CallAt(c, R32(0x922214u), 0x005E0653);  // 005E064D call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005E0653 add esp, 0x18
    SetLow8(c.ebx, (c.eax != 0) ? 1u : 0u);  // 005E0658 setnz bl
    c.esi = c.esi | 0xFFFFFFFFu;  // 005E065B or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 005E065E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 005E0662 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005E066B);  // 005E0666 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005E0864;  // 005E066D jz 0x005E0864
    Push(c, c.ecx);  // 005E0673 push ecx
    c.ecx = c.esp;  // 005E0674 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E0676 mov [esp+0x10], esp
    Push(c, 0x80C728u);  // 005E067A push 0x80C728
    CallAt(c, 0x0011EB50, 0x005E0684);  // 005E067F call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E0689);  // 005E0684 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005E0689 add esp, 0x04
    Push(c, 0x80BF74u);  // 005E068C push 0x80BF74
    c.ecx = c.esp + 0x10u;  // 005E0691 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E069A);  // 005E0695 call 0x0011EB50
    Push(c, c.ecx);  // 005E069A push ecx
    W32(c.esp + 0x14u, c.esp);  // 005E069B mov [esp+0x14], esp
    c.edi = c.esp;  // 005E069F mov edi, esp
    Push(c, 0x0u);  // 005E06A1 push 0x00
    Push(c, 0x0u);  // 005E06A3 push 0x00
    Push(c, 0x0u);  // 005E06A5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E06A7 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E06AB push 0xD786B4C
    Push(c, c.edx);  // 005E06B0 push edx
    W32(c.esp + 0x34u, 0x1u);  // 005E06B1 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x005E06BF);  // 005E06B9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E06BF add esp, 0x14
    W32(c.edi, c.eax);  // 005E06C2 mov [edi], eax
    CallAt(c, 0x0019B830, 0x005E06C9);  // 005E06C4 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005E06C9 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005E06CC lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 005E06D0 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005E06D9);  // 005E06D4 call 0x0011D640
    Push(c, c.ecx);  // 005E06D9 push ecx
    c.ecx = c.esp;  // 005E06DA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E06DC mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005E06E0 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005E06EA);  // 005E06E5 call 0x0011EB50
    Push(c, c.ecx);  // 005E06EA push ecx
    c.ecx = c.esp;  // 005E06EB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E06ED mov [esp+0x14], esp
    Push(c, 0x808FC4u);  // 005E06F1 push 0x808FC4
    W32(c.esp + 0x28u, 0x2u);  // 005E06F6 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x005E0703);  // 005E06FE call 0x0011EB50
    W32(c.esp + 0x24u, c.esi);  // 005E0703 mov [esp+0x24], esi
    CallAt(c, 0x005BD8D0, 0x005E070C);  // 005E0707 call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005E070C add esp, 0x04
    c.ecx = c.esp;  // 005E070F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E0711 mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005E0715 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005E071F);  // 005E071A call 0x0011EB50
    Push(c, c.ecx);  // 005E071F push ecx
    c.ecx = c.esp;  // 005E0720 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E0722 mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005E0726 push 0x808F34
    W32(c.esp + 0x28u, 0x3u);  // 005E072B mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011EB50, 0x005E0738);  // 005E0733 call 0x0011EB50
    W32(c.esp + 0x24u, c.esi);  // 005E0738 mov [esp+0x24], esi
    CallAt(c, 0x005BD8D0, 0x005E0741);  // 005E073C call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005E0741 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E0746 add esp, 0x08
    if (c.eax != 0) {  // 005E074B jz 0x005E0752
        c.eax = c.eax + 0x4u;  // 005E074D add eax, 0x04
        goto loc_005E0754;  // 005E0750 jmp 0x005E0754
    }
    c.eax = 0u;  // 005E0752 xor eax, eax
loc_005E0754:
    c.esi = R32(c.eax);  // 005E0754 mov esi, [eax]
    Push(c, 0xCu);  // 005E0756 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E075E);  // 005E0758 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E075E add esp, 0x04
    if (c.eax != 0) {  // 005E0763 jz 0x005E0777
        W32(c.eax, 0x7F5BA0u);  // 005E0765 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CED20u);  // 005E076B mov dword ptr [eax+0x04], 0x5CED20
        W32(c.eax + 0x8u, c.esi);  // 005E0772 mov [eax+0x08], esi
        goto loc_005E0779;  // 005E0775 jmp 0x005E0779
    }
    c.eax = 0u;  // 005E0777 xor eax, eax
loc_005E0779:
    Push(c, 0x0u);  // 005E0779 push 0x00
    Push(c, c.eax);  // 005E077B push eax
    Push(c, c.esi);  // 005E077C push esi
    Push(c, 0x0u);  // 005E077D push 0x00
    Push(c, 0x0u);  // 005E077F push 0x00
    Push(c, 0x0u);  // 005E0781 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0789);  // 005E0783 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E0789 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E078E add esp, 0x18
    if (c.eax != 0) {  // 005E0793 jz 0x005E079A
        c.eax = c.eax + 0x4u;  // 005E0795 add eax, 0x04
        goto loc_005E079C;  // 005E0798 jmp 0x005E079C
    }
    c.eax = 0u;  // 005E079A xor eax, eax
loc_005E079C:
    c.esi = R32(c.eax);  // 005E079C mov esi, [eax]
    Push(c, 0xCu);  // 005E079E push 0x0C
    CallAt(c, R32(0x922928u), 0x005E07A6);  // 005E07A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E07A6 add esp, 0x04
    if (c.eax != 0) {  // 005E07AB jz 0x005E07BF
        W32(c.eax, 0x7F5BA0u);  // 005E07AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CEE90u);  // 005E07B3 mov dword ptr [eax+0x04], 0x5CEE90
        W32(c.eax + 0x8u, c.esi);  // 005E07BA mov [eax+0x08], esi
        goto loc_005E07C1;  // 005E07BD jmp 0x005E07C1
    }
    c.eax = 0u;  // 005E07BF xor eax, eax
loc_005E07C1:
    Push(c, 0x0u);  // 005E07C1 push 0x00
    Push(c, c.eax);  // 005E07C3 push eax
    Push(c, c.esi);  // 005E07C4 push esi
    Push(c, 0x0u);  // 005E07C5 push 0x00
    Push(c, 0x0u);  // 005E07C7 push 0x00
    Push(c, 0x0u);  // 005E07C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E07D1);  // 005E07CB call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E07D1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E07D6 add esp, 0x18
    if (c.eax != 0) {  // 005E07DB jz 0x005E07E2
        c.eax = c.eax + 0x4u;  // 005E07DD add eax, 0x04
        goto loc_005E07E4;  // 005E07E0 jmp 0x005E07E4
    }
    c.eax = 0u;  // 005E07E2 xor eax, eax
loc_005E07E4:
    c.esi = R32(c.eax);  // 005E07E4 mov esi, [eax]
    Push(c, 0xCu);  // 005E07E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E07EE);  // 005E07E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E07EE add esp, 0x04
    if (c.eax != 0) {  // 005E07F3 jz 0x005E0807
        W32(c.eax, 0x7F5BA0u);  // 005E07F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3560u);  // 005E07FB mov dword ptr [eax+0x04], 0x5C3560
        W32(c.eax + 0x8u, c.esi);  // 005E0802 mov [eax+0x08], esi
        goto loc_005E0809;  // 005E0805 jmp 0x005E0809
    }
    c.eax = 0u;  // 005E0807 xor eax, eax
loc_005E0809:
    Push(c, 0x0u);  // 005E0809 push 0x00
    Push(c, c.eax);  // 005E080B push eax
    Push(c, c.esi);  // 005E080C push esi
    Push(c, 0x0u);  // 005E080D push 0x00
    Push(c, 0x0u);  // 005E080F push 0x00
    Push(c, 0x0u);  // 005E0811 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0819);  // 005E0813 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E0819 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E081E add esp, 0x18
    if (c.eax != 0) {  // 005E0823 jz 0x005E082A
        c.eax = c.eax + 0x4u;  // 005E0825 add eax, 0x04
        goto loc_005E082C;  // 005E0828 jmp 0x005E082C
    }
    c.eax = 0u;  // 005E082A xor eax, eax
loc_005E082C:
    c.esi = R32(c.eax);  // 005E082C mov esi, [eax]
    Push(c, 0xCu);  // 005E082E push 0x0C
    CallAt(c, R32(0x922928u), 0x005E0836);  // 005E0830 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E0836 add esp, 0x04
    if (c.eax != 0) {  // 005E083B jz 0x005E084F
        W32(c.eax, 0x7F5BA0u);  // 005E083D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DB1C0u);  // 005E0843 mov dword ptr [eax+0x04], 0x5DB1C0
        W32(c.eax + 0x8u, c.esi);  // 005E084A mov [eax+0x08], esi
        goto loc_005E0851;  // 005E084D jmp 0x005E0851
    }
    c.eax = 0u;  // 005E084F xor eax, eax
loc_005E0851:
    Push(c, 0x0u);  // 005E0851 push 0x00
    Push(c, c.eax);  // 005E0853 push eax
    Push(c, c.esi);  // 005E0854 push esi
    Push(c, 0x0u);  // 005E0855 push 0x00
    Push(c, 0x0u);  // 005E0857 push 0x00
    Push(c, 0x0u);  // 005E0859 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0861);  // 005E085B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E0861 add esp, 0x18
loc_005E0864:
    c.ecx = R32(c.esp + 0x14u);  // 005E0864 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005E0868 pop edi
    c.esi = Pop(c);  // 005E0869 pop esi
    W32(c.fs_base, c.ecx);  // 005E086A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E0871 pop ebx
    c.esp = c.esp + 0x14u;  // 005E0872 add esp, 0x14
    return Ret(c);  // 005E0875 ret
}

// BroLvl_gela_Event6Gate_Wait_5E0880 (005E0880): the texts event6_gate_left, event6_gate_right, event6_open_gate, event6_gate_open, stop magic bullet shield, 620; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_gela_RunOn_5DDA30, BroLvl_gela_GetEntArray_RotateTo, Scr_HashName, BroLvl_gela_SetFriendlyChain; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_gela_Event6Gate_Wait_5E0880(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E0880 push 0xFFFFFFFF
    Push(c, 0x351468u);  // 005E0882 push 0x351468
    c.eax = R32(c.fs_base);  // 005E0887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E088D push eax
    W32(c.fs_base, c.esp);  // 005E088E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005E0895 sub esp, 0x14
    Push(c, c.esi);  // 005E0898 push esi
    Push(c, c.edi);  // 005E0899 push edi
    Push(c, 0x80C024u);  // 005E089A push 0x80C024
    c.ecx = c.esp + 0xCu;  // 005E089F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E08A8);  // 005E08A3 call 0x0011EB50
    Push(c, 0x0u);  // 005E08A8 push 0x00
    Push(c, 0x0u);  // 005E08AA push 0x00
    Push(c, 0x0u);  // 005E08AC push 0x00
    c.eax = c.esp + 0x14u;  // 005E08AE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005E08B2 push 0xD786B4C
    Push(c, c.eax);  // 005E08B7 push eax
    W32(c.esp + 0x38u, 0x0u);  // 005E08B8 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E08C6);  // 005E08C0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E08C6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E08C9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005E08CC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 005E08D0 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E08D9);  // 005E08D4 call 0x0011D640
    Push(c, 0x80C010u);  // 005E08D9 push 0x80C010
    c.ecx = c.esp + 0xCu;  // 005E08DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E08E7);  // 005E08E2 call 0x0011EB50
    Push(c, 0x0u);  // 005E08E7 push 0x00
    Push(c, 0x0u);  // 005E08E9 push 0x00
    Push(c, 0x0u);  // 005E08EB push 0x00
    c.ecx = c.esp + 0x14u;  // 005E08ED lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005E08F1 push 0xD786B4C
    Push(c, c.ecx);  // 005E08F6 push ecx
    W32(c.esp + 0x38u, 0x1u);  // 005E08F7 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x005E0905);  // 005E08FF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E0905 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005E0908 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 005E090C mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E0915);  // 005E0910 call 0x0011D640
    Push(c, 0x80C754u);  // 005E0915 push 0x80C754
    c.ecx = c.esp + 0xCu;  // 005E091A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0923);  // 005E091E call 0x0011EB50
    Push(c, 0x0u);  // 005E0923 push 0x00
    Push(c, 0x0u);  // 005E0925 push 0x00
    Push(c, 0x0u);  // 005E0927 push 0x00
    c.edx = c.esp + 0x14u;  // 005E0929 lea edx, [esp+0x14]
    Push(c, 0xC4D3FA0u);  // 005E092D push 0xC4D3FA0
    Push(c, c.edx);  // 005E0932 push edx
    W32(c.esp + 0x38u, 0x2u);  // 005E0933 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x005E0941);  // 005E093B call [0x009221C4]
    Push(c, 0x0u);  // 005E0941 push 0x00
    Push(c, c.eax);  // 005E0943 push eax
    CallAt(c, R32(0x922520u), 0x005E094A);  // 005E0944 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005E094A add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 005E094D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005E0951 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 005E0953 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E095C);  // 005E0957 call 0x0011D640
    Push(c, 0xCu);  // 005E095C push 0x0C
    CallAt(c, R32(0x922928u), 0x005E0964);  // 005E095E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E0964 add esp, 0x04
    if (c.eax != 0) {  // 005E0969 jz 0x005E097D
        W32(c.eax, 0x7F5BA0u);  // 005E096B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005E0971 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005E0978 mov [eax+0x08], esi
        goto loc_005E097F;  // 005E097B jmp 0x005E097F
    }
    c.eax = 0u;  // 005E097D xor eax, eax
loc_005E097F:
    Push(c, 0x0u);  // 005E097F push 0x00
    Push(c, c.eax);  // 005E0981 push eax
    Push(c, c.esi);  // 005E0982 push esi
    Push(c, 0x0u);  // 005E0983 push 0x00
    Push(c, 0x0u);  // 005E0985 push 0x00
    Push(c, 0x0u);  // 005E0987 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E098F);  // 005E0989 call [0x0092216C]
    Push(c, 0x3F000000u);  // 005E098F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005E0999);  // 005E0994 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 005E0999 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7D1534u));  // 005E099C movss xmm1, dword ptr [0x007D1534]
    c.esp = c.esp + 0x1Cu;  // 005E09A4 add esp, 0x1C
    c.eax = 0u;  // 005E09A7 xor eax, eax
    Push(c, c.eax);  // 005E09A9 push eax
    c.esp = c.esp - 0xCu;  // 005E09AA sub esp, 0x0C
    c.eax = c.esp;  // 005E09AD mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E09AF movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 005E09B5 mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 005E09B9 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005E09BB movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 005E09C1 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E09C5 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 005E09CB mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 005E09CF push ecx
    W32(c.eax + 0x4u, c.edx);  // 005E09D0 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E09D3 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005E09D6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E09D8 mov [esp+0x1C], esp
    Push(c, 0x80C740u);  // 005E09DC push 0x80C740
    CallAt(c, 0x0011EB50, 0x005E09E6);  // 005E09E1 call 0x0011EB50
    Push(c, c.ecx);  // 005E09E6 push ecx
    c.ecx = c.esp;  // 005E09E7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E09E9 mov [esp+0x24], esp
    Push(c, 0x80C024u);  // 005E09ED push 0x80C024
    W32(c.esp + 0x40u, 0x3u);  // 005E09F2 mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x005E09FF);  // 005E09FA call 0x0011EB50
    Push(c, c.ecx);  // 005E09FF push ecx
    c.eax = c.esp;  // 005E0A00 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E0A02 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005E0A06 mov [eax], esi
    W32(c.esp + 0x40u, c.edi);  // 005E0A08 mov [esp+0x40], edi
    CallAt(c, 0x005DDA30, 0x005E0A11);  // 005E0A0C call 0x005DDA30
    c.eax = R32(0x921EBCu);  // 005E0A11 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005E0A16 add esp, 0x1C
    if (c.eax != 0) {  // 005E0A1B jz 0x005E0A22
        c.edi = c.eax + 0x4u;  // 005E0A1D lea edi, [eax+0x04]
        goto loc_005E0A24;  // 005E0A20 jmp 0x005E0A24
    }
    c.edi = 0u;  // 005E0A22 xor edi, edi
loc_005E0A24:
    c.xmm[0] = X86Xmm{};  // 005E0A24 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F014u));  // 005E0A27 movss xmm1, dword ptr [0x0083F014]
    c.esp = c.esp - 0xCu;  // 005E0A2F sub esp, 0x0C
    c.edx = c.esp;  // 005E0A32 mov edx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005E0A34 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 005E0A3A mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 005E0A3E movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 005E0A44 mov ecx, [esp+0x20]
    W32(c.edx, c.eax);  // 005E0A48 mov [edx], eax
    Push(c, c.ecx);  // 005E0A4A push ecx
    W32(c.edx + 0x4u, c.ecx);  // 005E0A4B mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E0A4E movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005E0A54 mov eax, [esp+0x28]
    c.ecx = c.esp;  // 005E0A58 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E0A5A mov [esp+0x1C], esp
    Push(c, 0x80C010u);  // 005E0A5E push 0x80C010
    W32(c.edx + 0x8u, c.eax);  // 005E0A63 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x005E0A6B);  // 005E0A66 call 0x0011EB50
    Push(c, c.ecx);  // 005E0A6B push ecx
    c.ecx = R32(c.edi);  // 005E0A6C mov ecx, [edi]
    c.eax = c.esp;  // 005E0A6E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005E0A70 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005E0A74 mov [eax], ecx
    CallAt(c, 0x005BDD90, 0x005E0A7B);  // 005E0A76 call 0x005BDD90
    Push(c, 0x40000000u);  // 005E0A7B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005E0A85);  // 005E0A80 call 0x0011E4F0
    c.edx = c.esp + 0x24u;  // 005E0A85 lea edx, [esp+0x24]
    Push(c, 0x7F64F4u);  // 005E0A89 push 0x7F64F4
    Push(c, c.edx);  // 005E0A8E push edx
    CallAt(c, 0x0011D890, 0x005E0A94);  // 005E0A8F call 0x0011D890
    c.eax = R32(c.eax);  // 005E0A94 mov eax, [eax]
    Push(c, c.eax);  // 005E0A96 push eax
    Push(c, c.esi);  // 005E0A97 push esi
    CallAt(c, R32(0x9221A4u), 0x005E0A9E);  // 005E0A98 call [0x009221A4]
    Push(c, 0x3F800000u);  // 005E0A9E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005E0AA8);  // 005E0AA3 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB20u));  // 005E0AA8 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x14u);  // 005E0AB0 push 0x14
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E0AB2 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x005E0ABE);  // 005E0AB8 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 005E0ABE add esp, 0x30
    if (c.eax != 0) {  // 005E0AC3 jz 0x005E0AE2
        c.ecx = R32(c.esp + 0x8u);  // 005E0AC5 mov ecx, [esp+0x08]
        W32(c.eax, 0x7F8FA0u);  // 005E0AC9 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x5D50E0u);  // 005E0ACF mov dword ptr [eax+0x04], 0x5D50E0
        W32(c.eax + 0x8u, c.esi);  // 005E0AD6 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005E0AD9 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 005E0ADD mov [eax+0x10], ecx
        goto loc_005E0AE4;  // 005E0AE0 jmp 0x005E0AE4
    }
    c.eax = 0u;  // 005E0AE2 xor eax, eax
loc_005E0AE4:
    Push(c, 0x0u);  // 005E0AE4 push 0x00
    Push(c, c.eax);  // 005E0AE6 push eax
    Push(c, c.esi);  // 005E0AE7 push esi
    Push(c, 0x0u);  // 005E0AE8 push 0x00
    Push(c, 0x0u);  // 005E0AEA push 0x00
    Push(c, 0x0u);  // 005E0AEC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0AF4);  // 005E0AEE call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005E0AF4 add esp, 0x14
    c.ecx = c.esp;  // 005E0AF7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E0AF9 mov [esp+0x10], esp
    Push(c, 0x80C73Cu);  // 005E0AFD push 0x80C73C
    CallAt(c, 0x0011EB50, 0x005E0B07);  // 005E0B02 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005E0B0C);  // 005E0B07 call 0x005BD570
    c.ecx = R32(c.esp + 0x20u);  // 005E0B0C mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005E0B10 add esp, 0x04
    c.edi = Pop(c);  // 005E0B13 pop edi
    W32(c.fs_base, c.ecx);  // 005E0B14 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005E0B1B pop esi
    c.esp = c.esp + 0x20u;  // 005E0B1C add esp, 0x20
    return Ret(c);  // 005E0B1F ret
}

// BroLvl_gela_Event10CellarExit_WaitLoop_5E0B20 (005E0B20): the texts event11_door1, event10_end_open_door, event10_kick_door, BG_GELA_TOWN, event10_cellar_exit, 1100; calls ScriptString_FromText, ScriptString_Release, BroLvl_gela_WaitTriggerOff, BroLvl_gela_RunOn_5DDA30, Scr_Wait, BroLvl_gela_SetFriendlyChain, Scr_WaitTill; the script interface's 0x9221C4, 0x922574, 0x922308, 0x92268C, 0x922320, 0x9221A4, 0x92255C, 0x9227A8; a loop; an SEH frame
void BroLvl_gela_Event10CellarExit_WaitLoop_5E0B20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005E0B20 push 0xFFFFFFFF
    Push(c, 0x351492u);  // 005E0B22 push 0x351492
    c.eax = R32(c.fs_base);  // 005E0B27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E0B2D push eax
    W32(c.fs_base, c.esp);  // 005E0B2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005E0B35 sub esp, 0x20
    Push(c, c.esi);  // 005E0B38 push esi
    Push(c, c.edi);  // 005E0B39 push edi
    Push(c, 0x80C790u);  // 005E0B3A push 0x80C790
    c.ecx = c.esp + 0xCu;  // 005E0B3F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0B48);  // 005E0B43 call 0x0011EB50
    Push(c, 0x0u);  // 005E0B48 push 0x00
    Push(c, 0x0u);  // 005E0B4A push 0x00
    Push(c, 0x0u);  // 005E0B4C push 0x00
    c.eax = c.esp + 0x14u;  // 005E0B4E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005E0B52 push 0xD786B4C
    Push(c, c.eax);  // 005E0B57 push eax
    W32(c.esp + 0x44u, 0x0u);  // 005E0B58 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E0B66);  // 005E0B60 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005E0B66 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E0B69 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005E0B6C lea ecx, [esp+0x08]
    c.edi = c.eax;  // 005E0B70 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 005E0B72 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005E0B7B);  // 005E0B76 call 0x0011D640
    Push(c, c.ecx);  // 005E0B7B push ecx
    c.ecx = c.esp;  // 005E0B7C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005E0B7E mov [esp+0x0C], esp
    Push(c, 0x80A20Cu);  // 005E0B82 push 0x80A20C
    CallAt(c, 0x0011EB50, 0x005E0B8C);  // 005E0B87 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E0B91);  // 005E0B8C call 0x005BD600
    c.xmm[0] = X86Xmm{};  // 005E0B91 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFC8u));  // 005E0B94 movss xmm1, dword ptr [0x0083EFC8]
    c.esp = c.esp + 0x4u;  // 005E0B9C add esp, 0x04
    c.eax = 0x1u;  // 005E0B9F mov eax, 0x01
    Push(c, c.eax);  // 005E0BA4 push eax
    c.esp = c.esp - 0xCu;  // 005E0BA5 sub esp, 0x0C
    c.ecx = c.esp;  // 005E0BA8 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005E0BAA movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 005E0BB0 mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 005E0BB4 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 005E0BB6 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 005E0BBC mov eax, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 005E0BC0 mov [ecx+0x04], eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E0BC3 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 005E0BC9 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 005E0BCD push ecx
    W32(c.ecx + 0x8u, c.edx);  // 005E0BCE mov [ecx+0x08], edx
    c.ecx = c.esp;  // 005E0BD1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E0BD3 mov [esp+0x1C], esp
    Push(c, 0x80C77Cu);  // 005E0BD7 push 0x80C77C
    CallAt(c, 0x0011EB50, 0x005E0BE1);  // 005E0BDC call 0x0011EB50
    Push(c, c.ecx);  // 005E0BE1 push ecx
    c.ecx = c.esp;  // 005E0BE2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E0BE4 mov [esp+0x24], esp
    Push(c, 0x80C790u);  // 005E0BE8 push 0x80C790
    W32(c.esp + 0x4Cu, 0x1u);  // 005E0BED mov dword ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x005E0BFA);  // 005E0BF5 call 0x0011EB50
    Push(c, c.ecx);  // 005E0BFA push ecx
    c.ecx = R32(0x921EBCu);  // 005E0BFB mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005E0C01 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005E0C07 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E0C09 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005E0C0D mov [eax], edx
    W32(c.esp + 0x4Cu, c.esi);  // 005E0C0F mov [esp+0x4C], esi
    CallAt(c, 0x005DDA30, 0x005E0C18);  // 005E0C13 call 0x005DDA30
    Push(c, c.edi);  // 005E0C18 push edi
    CallAt(c, R32(0x922574u), 0x005E0C1F);  // 005E0C19 call [0x00922574]
    c.esp = c.esp + 0x20u;  // 005E0C1F add esp, 0x20
    Push(c, 0x8087A4u);  // 005E0C22 push 0x8087A4
    c.ecx = c.esp + 0xCu;  // 005E0C27 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0C30);  // 005E0C2B call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 005E0C30 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005E0C34 push eax
    W32(c.esp + 0x34u, 0x2u);  // 005E0C35 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922308u), 0x005E0C43);  // 005E0C3D call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005E0C43 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 005E0C46 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.esi);  // 005E0C4A mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005E0C53);  // 005E0C4E call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E0C53 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005E0C58 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005E0C5E mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005E0C64 push ecx
    Push(c, c.eax);  // 005E0C65 push eax
    CallAt(c, R32(0x92268Cu), 0x005E0C6C);  // 005E0C66 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 005E0C6C add esp, 0x08
    Push(c, 0x80C768u);  // 005E0C6F push 0x80C768
    c.ecx = c.esp + 0xCu;  // 005E0C74 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005E0C7D);  // 005E0C78 call 0x0011EB50
    c.eax = R32(c.eax);  // 005E0C7D mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x3u);  // 005E0C81 mov dword ptr [esp+0x30], 0x03
    if (ua != 0) {  // 005E0C89 jz 0x005E0C90
        c.eax = c.eax + 0x6u;  // 005E0C8B add eax, 0x06
        goto loc_005E0C92;  // 005E0C8E jmp 0x005E0C92
    }
    c.eax = 0u;  // 005E0C90 xor eax, eax
loc_005E0C92:
    Push(c, c.eax);  // 005E0C92 push eax
    CallAt(c, R32(0x922320u), 0x005E0C99);  // 005E0C93 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005E0C99 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 005E0C9C lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.esi);  // 005E0CA0 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005E0CA9);  // 005E0CA4 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E0CA9 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E0CB0 jz 0x005E0CB7
        c.eax = c.eax + 0x4u;  // 005E0CB2 add eax, 0x04
        goto loc_005E0CB9;  // 005E0CB5 jmp 0x005E0CB9
    }
    c.eax = 0u;  // 005E0CB7 xor eax, eax
loc_005E0CB9:
    c.eax = R32(c.eax);  // 005E0CB9 mov eax, [eax]
    Push(c, 0x602615Au);  // 005E0CBB push 0x602615A
    Push(c, c.eax);  // 005E0CC0 push eax
    CallAt(c, R32(0x9221A4u), 0x005E0CC7);  // 005E0CC1 call [0x009221A4]
    Push(c, 0x40A00000u);  // 005E0CC7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005E0CD1);  // 005E0CCC call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005E0CD1 add esp, 0x08
    c.ecx = c.esp;  // 005E0CD4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005E0CD6 mov [esp+0x10], esp
    Push(c, 0x832FE4u);  // 005E0CDA push 0x832FE4
    CallAt(c, 0x0011EB50, 0x005E0CE4);  // 005E0CDF call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005E0CE9);  // 005E0CE4 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005E0CE9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E0CEE add esp, 0x04
    if (c.eax != 0) {  // 005E0CF3 jz 0x005E0CFA
        c.eax = c.eax + 0x4u;  // 005E0CF5 add eax, 0x04
        goto loc_005E0CFC;  // 005E0CF8 jmp 0x005E0CFC
    }
    c.eax = 0u;  // 005E0CFA xor eax, eax
loc_005E0CFC:
    c.eax = R32(c.eax);  // 005E0CFC mov eax, [eax]
    Push(c, 0x1A5D99A1u);  // 005E0CFE push 0x1A5D99A1
    Push(c, c.eax);  // 005E0D03 push eax
    CallAt(c, R32(0x9221A4u), 0x005E0D0A);  // 005E0D04 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E0D0A mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005E0D0F mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005E0D15 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005E0D17 add esp, 0x08
    c.esi = 0u;  // 005E0D1A xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005E0D1E setnle dl
    c.ecx = c.edx;  // 005E0D21 mov ecx, edx
    if (c.ecx == 0) goto loc_005E0D52;  // 005E0D25 jz 0x005E0D52
loc_005E0D27:
    c.eax = R32(c.eax + 0x7F8u);  // 005E0D27 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 005E0D2D push 0x01
    Push(c, c.eax);  // 005E0D2F push eax
    CallAt(c, R32(0x92255Cu), 0x005E0D36);  // 005E0D30 call [0x0092255C]
    c.eax = R32(0x921EBCu);  // 005E0D36 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005E0D3B mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x8u;  // 005E0D41 add esp, 0x08
    c.edx = 0u;  // 005E0D44 xor edx, edx
    c.esi = c.esi + 1u;  // 005E0D46 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005E0D49 setl dl
    c.ecx = c.edx;  // 005E0D4C mov ecx, edx
    if (c.ecx != 0) goto loc_005E0D27;  // 005E0D50 jnz 0x005E0D27
loc_005E0D52:
    c.eax = R32(c.eax + 0x4u);  // 005E0D52 mov eax, [eax+0x04]
    Push(c, 0x9EBA2046u);  // 005E0D55 push 0x9EBA2046
    Push(c, c.eax);  // 005E0D5A push eax
    CallAt(c, R32(0x9221A4u), 0x005E0D61);  // 005E0D5B call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E0D61 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E0D66 add esp, 0x08
    if (c.eax != 0) {  // 005E0D6B jz 0x005E0D72
        c.ecx = c.eax + 0x4u;  // 005E0D6D lea ecx, [eax+0x04]
        goto loc_005E0D74;  // 005E0D70 jmp 0x005E0D74
    }
    c.ecx = 0u;  // 005E0D72 xor ecx, ecx
loc_005E0D74:
    c.eax = 0x733B761Cu;  // 005E0D74 mov eax, 0x733B761C
    Push(c, c.eax);  // 005E0D79 push eax
    Push(c, c.ecx);  // 005E0D7A push ecx
    c.ecx = R32(c.ecx);  // 005E0D7B mov ecx, [ecx]
    c.eax = c.esp;  // 005E0D7D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005E0D7F mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005E0D83 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E0D8A);  // 005E0D85 call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 005E0D8A xorps xmm0, xmm0
    Push(c, 0x3F000000u);  // 005E0D8D push 0x3F000000
    Push(c, 0x3F000000u);  // 005E0D92 push 0x3F000000
    Push(c, 0x40000000u);  // 005E0D97 push 0x40000000
    c.edx = c.esp + 0x30u;  // 005E0D9C lea edx, [esp+0x30]
    Push(c, c.edx);  // 005E0DA0 push edx
    Push(c, c.edi);  // 005E0DA1 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E0DA2 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E0DA8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E0DAE movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227A8u), 0x005E0DBA);  // 005E0DB4 call [0x009227A8]
    c.ecx = R32(c.esp + 0x44u);  // 005E0DBA mov ecx, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 005E0DBE add esp, 0x1C
    c.edi = Pop(c);  // 005E0DC1 pop edi
    W32(c.fs_base, c.ecx);  // 005E0DC2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005E0DC9 pop esi
    c.esp = c.esp + 0x2Cu;  // 005E0DCA add esp, 0x2C
    return Ret(c);  // 005E0DCD ret
}

// BroLvl_gela_Event10CellarExit_WaitTill_5E0DD0 (005E0DD0): a piece of BroLvl_gela_Event10CellarExit (+0x2B0); the texts sometimes, event11_wave1_infantry, quick11, start; calls Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, ScrValue_GetString22D8, ScriptString_Equals, Scr_Wait, BroLvl_gela_WaitTillLoop_5BAEC0, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x922230, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_gela_Event10CellarExit_WaitTill_5E0DD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005E0DD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005E0DD6 push 0xFFFFFFFF
    Push(c, 0x3514C4u);  // 005E0DD8 push 0x3514C4
    Push(c, c.eax);  // 005E0DDD push eax
    c.eax = R32(0x921EBCu);  // 005E0DDE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005E0DE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005E0DEA sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 005E0DEF push ebx
    Push(c, c.esi);  // 005E0DF0 push esi
    Push(c, c.edi);  // 005E0DF1 push edi
    if (ua != 0) {  // 005E0DF2 jz 0x005E0DF9
        c.ecx = c.eax + 0x4u;  // 005E0DF4 lea ecx, [eax+0x04]
        goto loc_005E0DFB;  // 005E0DF7 jmp 0x005E0DFB
    }
    c.ecx = 0u;  // 005E0DF9 xor ecx, ecx
loc_005E0DFB:
    c.eax = 0x1DA5DB7Cu;  // 005E0DFB mov eax, 0x1DA5DB7C
    Push(c, c.eax);  // 005E0E00 push eax
    Push(c, c.ecx);  // 005E0E01 push ecx
    c.ecx = R32(c.ecx);  // 005E0E02 mov ecx, [ecx]
    c.eax = c.esp;  // 005E0E04 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E0E06 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005E0E0A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E0E11);  // 005E0E0C call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005E0E11 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E0E16 add esp, 0x08
    if (c.eax != 0) {  // 005E0E1B jz 0x005E0E22
        c.edi = c.eax + 0x4u;  // 005E0E1D lea edi, [eax+0x04]
        goto loc_005E0E24;  // 005E0E20 jmp 0x005E0E24
    }
    c.edi = 0u;  // 005E0E22 xor edi, edi
loc_005E0E24:
    Push(c, 0x7F5CD0u);  // 005E0E24 push 0x7F5CD0
    c.ecx = c.esp + 0x14u;  // 005E0E29 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E0E32);  // 005E0E2D call 0x0011EB50
    c.esi = c.eax;  // 005E0E32 mov esi, eax
    Push(c, 0x80C7A8u);  // 005E0E34 push 0x80C7A8
    c.ecx = c.esp + 0x10u;  // 005E0E39 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x0u);  // 005E0E3D mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x005E0E4A);  // 005E0E45 call 0x0011EB50
    c.edx = R32(c.edi);  // 005E0E4A mov edx, [edi]
    Push(c, c.esi);  // 005E0E4C push esi
    Push(c, 0x922E90u);  // 005E0E4D push 0x922E90
    Push(c, 0x922EBCu);  // 005E0E52 push 0x922EBC
    Push(c, 0x922E90u);  // 005E0E57 push 0x922E90
    Push(c, c.eax);  // 005E0E5C push eax
    Push(c, c.ecx);  // 005E0E5D push ecx
    c.eax = c.esp;  // 005E0E5E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005E0E60 mov [esp+0x30], esp
    Push(c, 0x159530u);  // 005E0E64 push 0x159530
    Push(c, 0x0u);  // 005E0E69 push 0x00
    Push(c, 0x0u);  // 005E0E6B push 0x00
    Push(c, 0x0u);  // 005E0E6D push 0x00
    Push(c, 0x0u);  // 005E0E6F push 0x00
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005E0E71 mov byte ptr [esp+0x50], 0x01
    W32(c.eax, c.edx);  // 005E0E76 mov [eax], edx
    CallAt(c, 0x0045AF50, 0x005E0E7D);  // 005E0E78 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005E0E7D add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005E0E80 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 005E0E84 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x005E0E8E);  // 005E0E89 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E0E8E or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005E0E91 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 005E0E95 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E0E9E);  // 005E0E99 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 005E0E9E lea eax, [esp+0x10]
    Push(c, 0x80C7A0u);  // 005E0EA2 push 0x80C7A0
    Push(c, c.eax);  // 005E0EA7 push eax
    CallAt(c, 0x0011A6B0, 0x005E0EAD);  // 005E0EA8 call 0x0011A6B0
    Push(c, 0x82C0E0u);  // 005E0EAD push 0x82C0E0
    Push(c, c.eax);  // 005E0EB2 push eax
    W32(c.esp + 0x34u, 0x2u);  // 005E0EB3 mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D7C0, 0x005E0EC0);  // 005E0EBB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E0EC0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E0EC3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E0EC7 mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 005E0EC9 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E0ED2);  // 005E0ECD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E0ED4 jz 0x005E0EF2
        Push(c, 0x411E6666u);  // 005E0ED6 push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E0EE1);  // 005E0EDB call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E0EE1 fadd [0x0083ECE8]
        FstpF(c, c.esp);  // 005E0EE7 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E0EEF);  // 005E0EEA call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E0EEF add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 005E0EF2 lea ecx, [esp+0x10]
    Push(c, 0x80C7A0u);  // 005E0EF6 push 0x80C7A0
    Push(c, c.ecx);  // 005E0EFB push ecx
    CallAt(c, 0x0011A6B0, 0x005E0F01);  // 005E0EFC call 0x0011A6B0
    Push(c, 0x82E098u);  // 005E0F01 push 0x82E098
    Push(c, c.eax);  // 005E0F06 push eax
    W32(c.esp + 0x34u, 0x3u);  // 005E0F07 mov dword ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D7C0, 0x005E0F14);  // 005E0F0F call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E0F14 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E0F17 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E0F1B mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 005E0F1D mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E0F26);  // 005E0F21 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005E0F76;  // 005E0F28 jz 0x005E0F76
    Push(c, 0x3FA66666u);  // 005E0F2A push 0x3FA66666
    CallAt(c, R32(0x922230u), 0x005E0F35);  // 005E0F2F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E0F35 fadd [0x0083EB98]
    FstpF(c, c.esp);  // 005E0F3B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005E0F43);  // 005E0F3E call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E0F43 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E0F48 add esp, 0x04
    if (c.eax != 0) {  // 005E0F4D jz 0x005E0F54
        c.ecx = c.eax + 0x4u;  // 005E0F4F lea ecx, [eax+0x04]
        goto loc_005E0F56;  // 005E0F52 jmp 0x005E0F56
    }
    c.ecx = 0u;  // 005E0F54 xor ecx, ecx
loc_005E0F56:
    Push(c, c.ecx);  // 005E0F56 push ecx
    c.eax = c.esp;  // 005E0F57 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E0F59 mov [esp+0x1C], esp
    W32(c.eax, 0x3u);  // 005E0F5D mov dword ptr [eax], 0x03
    c.edx = R32(c.ecx);  // 005E0F63 mov edx, [ecx]
    Push(c, c.ecx);  // 005E0F65 push ecx
    c.eax = c.esp;  // 005E0F66 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005E0F68 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005E0F6C mov [eax], edx
    CallAt(c, 0x005BAEC0, 0x005E0F73);  // 005E0F6E call 0x005BAEC0
    c.esp = c.esp + 0x8u;  // 005E0F73 add esp, 0x08
loc_005E0F76:
    c.eax = R32(0x921EBCu);  // 005E0F76 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E0F7D jz 0x005E0F84
        c.eax = c.eax + 0x4u;  // 005E0F7F add eax, 0x04
        goto loc_005E0F86;  // 005E0F82 jmp 0x005E0F86
    }
    c.eax = 0u;  // 005E0F84 xor eax, eax
loc_005E0F86:
    c.esi = R32(c.eax);  // 005E0F86 mov esi, [eax]
    Push(c, 0xCu);  // 005E0F88 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E0F90);  // 005E0F8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E0F90 add esp, 0x04
    if (c.eax != 0) {  // 005E0F95 jz 0x005E0FA9
        W32(c.eax, 0x7F5BA0u);  // 005E0F97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD1C0u);  // 005E0F9D mov dword ptr [eax+0x04], 0x5DD1C0
        W32(c.eax + 0x8u, c.esi);  // 005E0FA4 mov [eax+0x08], esi
        goto loc_005E0FAB;  // 005E0FA7 jmp 0x005E0FAB
    }
    c.eax = 0u;  // 005E0FA9 xor eax, eax
loc_005E0FAB:
    Push(c, 0x0u);  // 005E0FAB push 0x00
    Push(c, c.eax);  // 005E0FAD push eax
    Push(c, c.esi);  // 005E0FAE push esi
    Push(c, 0x0u);  // 005E0FAF push 0x00
    Push(c, 0x0u);  // 005E0FB1 push 0x00
    Push(c, 0x0u);  // 005E0FB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E0FBB);  // 005E0FB5 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E0FBB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E0FC0 add esp, 0x18
    if (c.eax != 0) {  // 005E0FC5 jz 0x005E0FCC
        c.eax = c.eax + 0x4u;  // 005E0FC7 add eax, 0x04
        goto loc_005E0FCE;  // 005E0FCA jmp 0x005E0FCE
    }
    c.eax = 0u;  // 005E0FCC xor eax, eax
loc_005E0FCE:
    c.esi = R32(c.eax);  // 005E0FCE mov esi, [eax]
    Push(c, 0xCu);  // 005E0FD0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E0FD8);  // 005E0FD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E0FD8 add esp, 0x04
    if (c.eax != 0) {  // 005E0FDD jz 0x005E0FF1
        W32(c.eax, 0x7F5BA0u);  // 005E0FDF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8EC0u);  // 005E0FE5 mov dword ptr [eax+0x04], 0x5B8EC0
        W32(c.eax + 0x8u, c.esi);  // 005E0FEC mov [eax+0x08], esi
        goto loc_005E0FF3;  // 005E0FEF jmp 0x005E0FF3
    }
    c.eax = 0u;  // 005E0FF1 xor eax, eax
loc_005E0FF3:
    Push(c, 0x0u);  // 005E0FF3 push 0x00
    Push(c, c.eax);  // 005E0FF5 push eax
    Push(c, c.esi);  // 005E0FF6 push esi
    Push(c, 0x0u);  // 005E0FF7 push 0x00
    Push(c, 0x0u);  // 005E0FF9 push 0x00
    Push(c, 0x0u);  // 005E0FFB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E1003);  // 005E0FFD call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E1003 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E1008 add esp, 0x18
    if (c.eax != 0) {  // 005E100D jz 0x005E1014
        c.esi = c.eax + 0x4u;  // 005E100F lea esi, [eax+0x04]
        goto loc_005E1016;  // 005E1012 jmp 0x005E1016
    }
    c.esi = 0u;  // 005E1014 xor esi, esi
loc_005E1016:
    Push(c, 0x80C7A8u);  // 005E1016 push 0x80C7A8
    c.ecx = c.esp + 0x18u;  // 005E101B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E1024);  // 005E101F call 0x0011EB50
    Push(c, c.eax);  // 005E1024 push eax
    Push(c, c.ecx);  // 005E1025 push ecx
    c.ecx = R32(c.esi);  // 005E1026 mov ecx, [esi]
    c.eax = c.esp;  // 005E1028 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005E102A mov [esp+0x20], esp
    Push(c, 0x13C0D0u);  // 005E102E push 0x13C0D0
    Push(c, 0x0u);  // 005E1033 push 0x00
    Push(c, 0x0u);  // 005E1035 push 0x00
    Push(c, 0x0u);  // 005E1037 push 0x00
    Push(c, 0x0u);  // 005E1039 push 0x00
    W32(c.esp + 0x40u, 0x4u);  // 005E103B mov dword ptr [esp+0x40], 0x04
    W32(c.eax, c.ecx);  // 005E1043 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005E104A);  // 005E1045 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E104A add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005E104D lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 005E1051 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005E105A);  // 005E1055 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E105A mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E1061 jz 0x005E1068
        c.eax = c.eax + 0x4u;  // 005E1063 add eax, 0x04
        goto loc_005E106A;  // 005E1066 jmp 0x005E106A
    }
    c.eax = 0u;  // 005E1068 xor eax, eax
loc_005E106A:
    c.edx = R32(c.eax);  // 005E106A mov edx, [eax]
    Push(c, 0x5604F011u);  // 005E106C push 0x5604F011
    Push(c, c.edx);  // 005E1071 push edx
    CallAt(c, R32(0x9221A4u), 0x005E1078);  // 005E1072 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E1078 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E107D add esp, 0x08
    if (c.eax != 0) {  // 005E1082 jz 0x005E1089
        c.eax = c.eax + 0x4u;  // 005E1084 add eax, 0x04
        goto loc_005E108B;  // 005E1087 jmp 0x005E108B
    }
    c.eax = 0u;  // 005E1089 xor eax, eax
loc_005E108B:
    c.eax = R32(c.eax);  // 005E108B mov eax, [eax]
    Push(c, 0x22E40067u);  // 005E108D push 0x22E40067
    Push(c, c.eax);  // 005E1092 push eax
    CallAt(c, R32(0x9221A4u), 0x005E1099);  // 005E1093 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 005E1099 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005E109D add esp, 0x08
    c.edi = Pop(c);  // 005E10A0 pop edi
    c.esi = Pop(c);  // 005E10A1 pop esi
    W32(c.fs_base, c.ecx);  // 005E10A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E10A9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005E10AA add esp, 0x1C
    return Ret(c);  // 005E10AD ret
}

// BroLvl_gela_Event11Wave3Infantry_WaitLoop_5E10B0 (005E10B0): the texts event11_wave3_infantry, sometimes; calls Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Copy; the script interface's 0x922188, 0x922B20, 0x922524, 0x922268, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_Event11Wave3Infantry_WaitLoop_5E10B0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005E10B0 push 0xFFFFFFFF
    Push(c, 0x351501u);  // 005E10B2 push 0x351501
    c.eax = R32(c.fs_base);  // 005E10B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E10BD push eax
    W32(c.fs_base, c.esp);  // 005E10BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005E10C5 sub esp, 0x3C
    Push(c, c.ebx);  // 005E10C8 push ebx
    Push(c, c.ebp);  // 005E10C9 push ebp
    Push(c, c.esi);  // 005E10CA push esi
    c.esi = R32(c.esp + 0x58u);  // 005E10CB mov esi, [esp+0x58]
    Push(c, c.edi);  // 005E10CF push edi
    Push(c, 0x6730AE8u);  // 005E10D0 push 0x6730AE8
    Push(c, c.esi);  // 005E10D5 push esi
    CallAt(c, R32(0x922188u), 0x005E10DC);  // 005E10D6 call [0x00922188]
    c.eax = c.esp + 0x48u;  // 005E10DC lea eax, [esp+0x48]
    Push(c, c.esi);  // 005E10E0 push esi
    Push(c, c.eax);  // 005E10E1 push eax
    CallAt(c, R32(0x922B20u), 0x005E10E8);  // 005E10E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E10E8 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E10EA movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x38u, c.ecx);  // 005E10F2 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E10F6 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005E10F9 mov ecx, [0x00921EBC]
    W32(c.esp + 0x3Cu, c.edx);  // 005E10FF mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005E1103 mov eax, [eax+0x08]
    c.edx = c.esp + 0x2Cu;  // 005E1106 lea edx, [esp+0x2C]
    W32(c.esp + 0x40u, c.eax);  // 005E110A mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005E110E mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005E1114 push edx
    Push(c, c.eax);  // 005E1115 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E1116 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E111C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E1122 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922524u), 0x005E112E);  // 005E1128 call [0x00922524]
    c.eax = R32(c.esp + 0x34u);  // 005E112E mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 005E1132 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 005E1136 mov edx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.eax);  // 005E113A mov [esp+0x4C], eax
    c.eax = c.esp + 0x40u;  // 005E113E lea eax, [esp+0x40]
    W32(c.esp + 0x50u, c.ecx);  // 005E1142 mov [esp+0x50], ecx
    Push(c, c.eax);  // 005E1146 push eax
    c.ecx = c.esp + 0x50u;  // 005E1147 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005E114B push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 005E114C mov [esp+0x5C], edx
    CallAt(c, R32(0x922268u), 0x005E1156);  // 005E1150 call [0x00922268]
    x87_push(c, double(F(0x7F7BF8u)));  // 005E1156 fld [0x007F7BF8]
    c.esp = c.esp + 0x20u;  // 005E115C add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005E115F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005E1161 fstp st0
    if (da > db) goto loc_005E1207;  // 005E1163 jnbe 0x005E1207
    c.esp = c.esp;  // 005E1169 lea esp, [esp]
loc_005E1170:
    Push(c, 0x3F800000u);  // 005E1170 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005E117A);  // 005E1175 call 0x0011E4F0
    c.edx = c.esp + 0x44u;  // 005E117A lea edx, [esp+0x44]
    Push(c, c.esi);  // 005E117E push esi
    Push(c, c.edx);  // 005E117F push edx
    CallAt(c, R32(0x922B20u), 0x005E1186);  // 005E1180 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E1186 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E1188 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.ecx);  // 005E1190 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E1194 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005E1197 mov ecx, [0x00921EBC]
    W32(c.esp + 0x38u, c.edx);  // 005E119D mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005E11A1 mov eax, [eax+0x08]
    c.edx = c.esp + 0x28u;  // 005E11A4 lea edx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.eax);  // 005E11A8 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005E11AC mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005E11B2 push edx
    Push(c, c.eax);  // 005E11B3 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E11B4 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005E11BA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E11C0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922524u), 0x005E11CC);  // 005E11C6 call [0x00922524]
    c.eax = R32(c.esp + 0x30u);  // 005E11CC mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 005E11D0 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 005E11D4 mov edx, [esp+0x38]
    W32(c.esp + 0x48u, c.eax);  // 005E11D8 mov [esp+0x48], eax
    c.eax = c.esp + 0x3Cu;  // 005E11DC lea eax, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.ecx);  // 005E11E0 mov [esp+0x4C], ecx
    Push(c, c.eax);  // 005E11E4 push eax
    c.ecx = c.esp + 0x4Cu;  // 005E11E5 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005E11E9 push ecx
    W32(c.esp + 0x58u, c.edx);  // 005E11EA mov [esp+0x58], edx
    CallAt(c, R32(0x922268u), 0x005E11F4);  // 005E11EE call [0x00922268]
    x87_push(c, double(F(0x7F7BF8u)));  // 005E11F4 fld [0x007F7BF8]
    c.esp = c.esp + 0x1Cu;  // 005E11FA add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005E11FD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005E11FF fstp st0
    if (!(da > db)) goto loc_005E1170;  // 005E1201 jbe 0x005E1170
loc_005E1207:
    c.eax = R32(0x921EBCu);  // 005E1207 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E120E jz 0x005E1215
        c.esi = c.eax + 0x4u;  // 005E1210 lea esi, [eax+0x04]
        goto loc_005E1217;  // 005E1213 jmp 0x005E1217
    }
    c.esi = 0u;  // 005E1215 xor esi, esi
loc_005E1217:
    Push(c, 0x80C7C0u);  // 005E1217 push 0x80C7C0
    c.ecx = c.esp + 0x60u;  // 005E121C lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x005E1225);  // 005E1220 call 0x0011EB50
    c.edx = R32(c.esi);  // 005E1225 mov edx, [esi]
    Push(c, c.eax);  // 005E1227 push eax
    Push(c, c.ecx);  // 005E1228 push ecx
    c.eax = c.esp;  // 005E1229 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E122B mov [esp+0x18], esp
    Push(c, 0x13C0D0u);  // 005E122F push 0x13C0D0
    Push(c, 0x0u);  // 005E1234 push 0x00
    Push(c, 0x0u);  // 005E1236 push 0x00
    Push(c, 0x0u);  // 005E1238 push 0x00
    Push(c, 0x0u);  // 005E123A push 0x00
    W32(c.esp + 0x70u, 0x0u);  // 005E123C mov dword ptr [esp+0x70], 0x00
    W32(c.eax, c.edx);  // 005E1244 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005E124B);  // 005E1246 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E124B add esp, 0x1C
    c.ecx = c.esp + 0x5Cu;  // 005E124E lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005E1252 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E125F);  // 005E125A call 0x0011D640
    c.ebx = 0x1u;  // 005E125F mov ebx, 0x01
loc_005E1264:
    Push(c, 0x40A00000u);  // 005E1264 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005E126E);  // 005E1269 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E126E mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E1273 add esp, 0x04
    if (c.eax != 0) {  // 005E1278 jz 0x005E127F
        c.eax = c.eax + 0x4u;  // 005E127A add eax, 0x04
        goto loc_005E1281;  // 005E127D jmp 0x005E1281
    }
    c.eax = 0u;  // 005E127F xor eax, eax
loc_005E1281:
    c.esi = R32(c.eax);  // 005E1281 mov esi, [eax]
    Push(c, 0xCu);  // 005E1283 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E128B);  // 005E1285 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E128B add esp, 0x04
    if (c.eax != 0) {  // 005E1290 jz 0x005E12A4
        W32(c.eax, 0x7F5BA0u);  // 005E1292 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD1C0u);  // 005E1298 mov dword ptr [eax+0x04], 0x5DD1C0
        W32(c.eax + 0x8u, c.esi);  // 005E129F mov [eax+0x08], esi
        goto loc_005E12A6;  // 005E12A2 jmp 0x005E12A6
    }
    c.eax = 0u;  // 005E12A4 xor eax, eax
loc_005E12A6:
    Push(c, 0x0u);  // 005E12A6 push 0x00
    Push(c, c.eax);  // 005E12A8 push eax
    Push(c, c.esi);  // 005E12A9 push esi
    Push(c, 0x0u);  // 005E12AA push 0x00
    Push(c, 0x0u);  // 005E12AC push 0x00
    Push(c, 0x0u);  // 005E12AE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E12B6);  // 005E12B0 call [0x0092216C]
    Push(c, 0x41880000u);  // 005E12B6 push 0x41880000
    CallAt(c, 0x0011E4F0, 0x005E12C0);  // 005E12BB call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E12C0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005E12C5 add esp, 0x1C
    if (c.eax != 0) {  // 005E12CA jz 0x005E12D1
        c.edi = c.eax + 0x4u;  // 005E12CC lea edi, [eax+0x04]
        goto loc_005E12D3;  // 005E12CF jmp 0x005E12D3
    }
    c.edi = 0u;  // 005E12D1 xor edi, edi
loc_005E12D3:
    Push(c, 0x7F5CD0u);  // 005E12D3 push 0x7F5CD0
    c.ecx = c.esp + 0x14u;  // 005E12D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E12E1);  // 005E12DC call 0x0011EB50
    c.esi = c.eax;  // 005E12E1 mov esi, eax
    Push(c, 0x80C7C0u);  // 005E12E3 push 0x80C7C0
    c.ecx = c.esp + 0x60u;  // 005E12E8 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, c.ebx);  // 005E12EC mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x005E12F5);  // 005E12F0 call 0x0011EB50
    Push(c, c.esi);  // 005E12F5 push esi
    Push(c, 0x922E90u);  // 005E12F6 push 0x922E90
    Push(c, 0x922EBCu);  // 005E12FB push 0x922EBC
    Push(c, 0x922E90u);  // 005E1300 push 0x922E90
    Push(c, c.eax);  // 005E1305 push eax
    Push(c, c.ecx);  // 005E1306 push ecx
    c.ecx = R32(c.edi);  // 005E1307 mov ecx, [edi]
    c.eax = c.esp;  // 005E1309 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005E130B mov [esp+0x30], esp
    Push(c, 0x159530u);  // 005E130F push 0x159530
    Push(c, 0x0u);  // 005E1314 push 0x00
    Push(c, 0x0u);  // 005E1316 push 0x00
    Push(c, 0x0u);  // 005E1318 push 0x00
    Push(c, 0x0u);  // 005E131A push 0x00
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 005E131C mov byte ptr [esp+0x80], 0x02
    W32(c.eax, c.ecx);  // 005E1324 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x005E132B);  // 005E1326 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005E132B add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 005E132E lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005E1332 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005E133B);  // 005E1336 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E133B lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005E133F mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E134C);  // 005E1347 call 0x0011D640
    Push(c, 0x41000000u);  // 005E134C push 0x41000000
    CallAt(c, 0x0011E4F0, 0x005E1356);  // 005E1351 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E1356 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E135B add esp, 0x04
    if (c.eax != 0) {  // 005E1360 jz 0x005E1367
        c.esi = c.eax + 0x4u;  // 005E1362 lea esi, [eax+0x04]
        goto loc_005E1369;  // 005E1365 jmp 0x005E1369
    }
    c.esi = 0u;  // 005E1367 xor esi, esi
loc_005E1369:
    Push(c, 0x80C7C0u);  // 005E1369 push 0x80C7C0
    c.ecx = c.esp + 0x18u;  // 005E136E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E1377);  // 005E1372 call 0x0011EB50
    c.ebp = c.eax;  // 005E1377 mov ebp, eax
    c.edi = R32(c.esi);  // 005E1379 mov edi, [esi]
    Push(c, 0x10u);  // 005E137B push 0x10
    W32(c.esp + 0x58u, 0x3u);  // 005E137D mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x922928u), 0x005E138B);  // 005E1385 call [0x00922928]
    c.esi = c.eax;  // 005E138B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E138D add esp, 0x04
    W32(c.esp + 0x18u, c.esi);  // 005E1390 mov [esp+0x18], esi
    if (c.esi != 0) {  // 005E1396 jz 0x005E13B8
        W32(c.esi, 0x7F4A40u);  // 005E1398 mov dword ptr [esi], 0x7F4A40
        W32(c.esi + 0x4u, 0x13C0D0u);  // 005E139E mov dword ptr [esi+0x04], 0x13C0D0
        Push(c, c.ebp);  // 005E13A5 push ebp
        c.ecx = c.esi + 0xCu;  // 005E13A6 lea ecx, [esi+0x0C]
        W8(c.esp + 0x58u, uint8_t(0x5u));  // 005E13A9 mov byte ptr [esp+0x58], 0x05
        W32(c.esi + 0x8u, c.edi);  // 005E13AE mov [esi+0x08], edi
        CallAt(c, 0x0011D5E0, 0x005E13B6);  // 005E13B1 call 0x0011D5E0
        goto loc_005E13BA;  // 005E13B6 jmp 0x005E13BA
    }
    c.esi = 0u;  // 005E13B8 xor esi, esi
loc_005E13BA:
    Push(c, 0x0u);  // 005E13BA push 0x00
    Push(c, c.esi);  // 005E13BC push esi
    Push(c, c.edi);  // 005E13BD push edi
    Push(c, 0x0u);  // 005E13BE push 0x00
    Push(c, 0x0u);  // 005E13C0 push 0x00
    Push(c, 0x0u);  // 005E13C2 push 0x00
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 005E13C4 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x92216Cu), 0x005E13CF);  // 005E13C9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E13CF add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005E13D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005E13D6 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E13E3);  // 005E13DE call 0x0011D640
    goto loc_005E1264;  // 005E13E3 jmp 0x005E1264
}

// BroLvl_gela_Event11TankBomb_Wait_5E1AC0 (005E1AC0): the texts event11_italy_tank1, stopwatch, event11_bomb, vehicle_explode, event11_wave3_infantry; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x9221C4, 0x92248C, 0x922A48, 0x922A50, 0x922A58, 0x922A60, 0x922900, 0x9221A4, 0x92291C, 0x9221DC, 0x922B20, 0x922558, 0x922568, 0x922230, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event11TankBomb_Wait_5E1AC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E1AC0 push 0xFFFFFFFF
    Push(c, 0x3515C7u);  // 005E1AC2 push 0x3515C7
    c.eax = R32(c.fs_base);  // 005E1AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E1ACD push eax
    W32(c.fs_base, c.esp);  // 005E1ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005E1AD5 sub esp, 0x24
    Push(c, c.ebx);  // 005E1AD8 push ebx
    Push(c, c.esi);  // 005E1AD9 push esi
    Push(c, c.edi);  // 005E1ADA push edi
    Push(c, 0x80C87Cu);  // 005E1ADB push 0x80C87C
    c.ecx = c.esp + 0x14u;  // 005E1AE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E1AE9);  // 005E1AE4 call 0x0011EB50
    Push(c, 0x0u);  // 005E1AE9 push 0x00
    Push(c, 0x0u);  // 005E1AEB push 0x00
    Push(c, 0x0u);  // 005E1AED push 0x00
    c.eax = c.esp + 0x1Cu;  // 005E1AEF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E1AF3 push 0xD786B4C
    Push(c, c.eax);  // 005E1AF8 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 005E1AF9 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005E1B07);  // 005E1B01 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E1B07 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005E1B0A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E1B0D lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E1B11 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 005E1B13 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005E1B1C);  // 005E1B17 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E1B1C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E1B20 push ecx
    W32(c.esp + 0x10u, c.edi);  // 005E1B21 mov [esp+0x10], edi
    CallAt(c, R32(0x92248Cu), 0x005E1B2B);  // 005E1B25 call [0x0092248C]
    c.eax = R32(c.eax);  // 005E1B2B mov eax, [eax]
    Push(c, 0x32u);  // 005E1B2D push 0x32
    Push(c, c.eax);  // 005E1B2F push eax
    W32(c.esp + 0x18u, c.eax);  // 005E1B30 mov [esp+0x18], eax
    CallAt(c, R32(0x922A48u), 0x005E1B3A);  // 005E1B34 call [0x00922A48]
    c.edx = R32(c.esp + 0x18u);  // 005E1B3A mov edx, [esp+0x18]
    Push(c, 0xF0u);  // 005E1B3E push 0xF0
    Push(c, c.edx);  // 005E1B43 push edx
    CallAt(c, R32(0x922A50u), 0x005E1B4A);  // 005E1B44 call [0x00922A50]
    c.eax = R32(c.esp + 0x20u);  // 005E1B4A mov eax, [esp+0x20]
    Push(c, 0x1u);  // 005E1B4E push 0x01
    Push(c, c.eax);  // 005E1B50 push eax
    CallAt(c, R32(0x922A58u), 0x005E1B57);  // 005E1B51 call [0x00922A58]
    c.ecx = R32(c.esp + 0x28u);  // 005E1B57 mov ecx, [esp+0x28]
    Push(c, 0x1u);  // 005E1B5B push 0x01
    Push(c, c.ecx);  // 005E1B5D push ecx
    CallAt(c, R32(0x922A60u), 0x005E1B64);  // 005E1B5E call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 005E1B64 add esp, 0x24
    Push(c, 0x7F6484u);  // 005E1B67 push 0x7F6484
    c.ecx = c.esp + 0x14u;  // 005E1B6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E1B75);  // 005E1B70 call 0x0011EB50
    Push(c, 0x40u);  // 005E1B75 push 0x40
    Push(c, 0x40u);  // 005E1B77 push 0x40
    c.edx = c.esp + 0x18u;  // 005E1B79 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E1B7D push edx
    Push(c, 0x42700000u);  // 005E1B7E push 0x42700000
    c.eax = c.esp + 0x1Cu;  // 005E1B83 lea eax, [esp+0x1C]
    Push(c, 0x40A00000u);  // 005E1B87 push 0x40A00000
    Push(c, c.eax);  // 005E1B8C push eax
    W32(c.esp + 0x50u, 0x1u);  // 005E1B8D mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x922900u), 0x005E1B9B);  // 005E1B95 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 005E1B9B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005E1B9E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005E1BA2 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005E1BAB);  // 005E1BA6 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E1BAB mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E1BB2 jz 0x005E1BB9
        c.eax = c.eax + 0x4u;  // 005E1BB4 add eax, 0x04
        goto loc_005E1BBB;  // 005E1BB7 jmp 0x005E1BBB
    }
    c.eax = 0u;  // 005E1BB9 xor eax, eax
loc_005E1BBB:
    c.eax = R32(c.eax);  // 005E1BBB mov eax, [eax]
    Push(c, 0xFAD7DBFEu);  // 005E1BBD push 0xFAD7DBFE
    Push(c, c.eax);  // 005E1BC2 push eax
    CallAt(c, R32(0x9221A4u), 0x005E1BC9);  // 005E1BC3 call [0x009221A4]
    Push(c, 0x40A00000u);  // 005E1BC9 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005E1BD3);  // 005E1BCE call 0x0011E4F0
    c.ecx = c.esp + 0x18u;  // 005E1BD3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E1BD7 push ecx
    CallAt(c, R32(0x92291Cu), 0x005E1BDE);  // 005E1BD8 call [0x0092291C]
    c.esp = c.esp + 0x10u;  // 005E1BDE add esp, 0x10
    Push(c, 0x80C894u);  // 005E1BE1 push 0x80C894
    c.ecx = c.esp + 0x14u;  // 005E1BE6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E1BEF);  // 005E1BEA call 0x0011EB50
    Push(c, 0x0u);  // 005E1BEF push 0x00
    Push(c, 0x0u);  // 005E1BF1 push 0x00
    Push(c, 0x0u);  // 005E1BF3 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005E1BF5 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E1BF9 push 0xD786B4C
    Push(c, c.edx);  // 005E1BFE push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 005E1BFF mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x005E1C0D);  // 005E1C07 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E1C0D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E1C10 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005E1C14 mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 005E1C16 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005E1C1F);  // 005E1C1A call 0x0011D640
    Push(c, 0x7F4E40u);  // 005E1C1F push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 005E1C24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E1C2D);  // 005E1C28 call 0x0011EB50
    Push(c, 0x0u);  // 005E1C2D push 0x00
    Push(c, 0x0u);  // 005E1C2F push 0x00
    Push(c, 0x0u);  // 005E1C31 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005E1C33 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E1C37 push eax
    Push(c, c.esi);  // 005E1C38 push esi
    W32(c.esp + 0x4Cu, 0x3u);  // 005E1C39 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005E1C47);  // 005E1C41 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E1C47 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E1C4A lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005E1C4E mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005E1C57);  // 005E1C52 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005E1C57 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 005E1C5B push esi
    Push(c, c.ecx);  // 005E1C5C push ecx
    CallAt(c, R32(0x922B20u), 0x005E1C63);  // 005E1C5D call [0x00922B20]
    c.edx = R32(c.eax);  // 005E1C63 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 005E1C65 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E1C69 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 005E1C6C mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E1C70 mov edx, [eax+0x08]
    c.eax = c.esp + 0x20u;  // 005E1C73 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E1C77 push eax
    Push(c, 0x461C4000u);  // 005E1C78 push 0x461C4000
    Push(c, c.esi);  // 005E1C7D push esi
    W32(c.esp + 0x34u, c.edx);  // 005E1C7E mov [esp+0x34], edx
    CallAt(c, R32(0x922558u), 0x005E1C88);  // 005E1C82 call [0x00922558]
    Push(c, c.ebx);  // 005E1C88 push ebx
    CallAt(c, R32(0x922568u), 0x005E1C8F);  // 005E1C89 call [0x00922568]
    Push(c, 0x40533333u);  // 005E1C8F push 0x40533333
    CallAt(c, R32(0x922230u), 0x005E1C9A);  // 005E1C94 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x80C890u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E1C9A fadd [0x0080C890]
    c.esp = c.esp + 0x18u;  // 005E1CA0 add esp, 0x18
    FstpF(c, c.esp);  // 005E1CA3 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005E1CAB);  // 005E1CA6 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E1CAB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E1CB0 add esp, 0x04
    if (c.eax != 0) {  // 005E1CB5 jz 0x005E1CBC
        c.esi = c.eax + 0x4u;  // 005E1CB7 lea esi, [eax+0x04]
        goto loc_005E1CBE;  // 005E1CBA jmp 0x005E1CBE
    }
    c.esi = 0u;  // 005E1CBC xor esi, esi
loc_005E1CBE:
    Push(c, 0x80C7C0u);  // 005E1CBE push 0x80C7C0
    c.ecx = c.esp + 0x14u;  // 005E1CC3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E1CCC);  // 005E1CC7 call 0x0011EB50
    Push(c, c.eax);  // 005E1CCC push eax
    Push(c, c.ecx);  // 005E1CCD push ecx
    c.ecx = R32(c.esi);  // 005E1CCE mov ecx, [esi]
    c.eax = c.esp;  // 005E1CD0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E1CD2 mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 005E1CD6 push 0x13C0D0
    Push(c, 0x0u);  // 005E1CDB push 0x00
    Push(c, 0x0u);  // 005E1CDD push 0x00
    Push(c, 0x0u);  // 005E1CDF push 0x00
    Push(c, 0x0u);  // 005E1CE1 push 0x00
    W32(c.esp + 0x54u, 0x4u);  // 005E1CE3 mov dword ptr [esp+0x54], 0x04
    W32(c.eax, c.ecx);  // 005E1CEB mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005E1CF2);  // 005E1CED call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E1CF2 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005E1CF5 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 005E1CF9 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x005E1D02);  // 005E1CFD call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E1D02 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E1D09 jz 0x005E1D10
        c.eax = c.eax + 0x4u;  // 005E1D0B add eax, 0x04
        goto loc_005E1D12;  // 005E1D0E jmp 0x005E1D12
    }
    c.eax = 0u;  // 005E1D10 xor eax, eax
loc_005E1D12:
    c.esi = R32(c.eax);  // 005E1D12 mov esi, [eax]
    Push(c, 0xCu);  // 005E1D14 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E1D1C);  // 005E1D16 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E1D1C add esp, 0x04
    if (c.eax != 0) {  // 005E1D21 jz 0x005E1D35
        W32(c.eax, 0x7F5BA0u);  // 005E1D23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD1C0u);  // 005E1D29 mov dword ptr [eax+0x04], 0x5DD1C0
        W32(c.eax + 0x8u, c.esi);  // 005E1D30 mov [eax+0x08], esi
        goto loc_005E1D37;  // 005E1D33 jmp 0x005E1D37
    }
    c.eax = 0u;  // 005E1D35 xor eax, eax
loc_005E1D37:
    Push(c, 0x0u);  // 005E1D37 push 0x00
    Push(c, c.eax);  // 005E1D39 push eax
    Push(c, c.esi);  // 005E1D3A push esi
    Push(c, 0x0u);  // 005E1D3B push 0x00
    Push(c, 0x0u);  // 005E1D3D push 0x00
    Push(c, 0x0u);  // 005E1D3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E1D47);  // 005E1D41 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E1D47 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E1D4C add esp, 0x18
    if (c.eax != 0) {  // 005E1D51 jz 0x005E1D58
        c.eax = c.eax + 0x4u;  // 005E1D53 add eax, 0x04
        goto loc_005E1D5A;  // 005E1D56 jmp 0x005E1D5A
    }
    c.eax = 0u;  // 005E1D58 xor eax, eax
loc_005E1D5A:
    c.edx = R32(c.eax);  // 005E1D5A mov edx, [eax]
    Push(c, 0x26E40067u);  // 005E1D5C push 0x26E40067
    Push(c, c.edx);  // 005E1D61 push edx
    CallAt(c, R32(0x9221A4u), 0x005E1D68);  // 005E1D62 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E1D68 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E1D6D add esp, 0x08
    if (c.eax != 0) {  // 005E1D72 jz 0x005E1D79
        c.eax = c.eax + 0x4u;  // 005E1D74 add eax, 0x04
        goto loc_005E1D7B;  // 005E1D77 jmp 0x005E1D7B
    }
    c.eax = 0u;  // 005E1D79 xor eax, eax
loc_005E1D7B:
    c.esi = R32(c.eax);  // 005E1D7B mov esi, [eax]
    Push(c, 0xCu);  // 005E1D7D push 0x0C
    CallAt(c, R32(0x922928u), 0x005E1D85);  // 005E1D7F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E1D85 add esp, 0x04
    if (c.eax != 0) {  // 005E1D8A jz 0x005E1D9E
        W32(c.eax, 0x7F5BA0u);  // 005E1D8C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D3CE0u);  // 005E1D92 mov dword ptr [eax+0x04], 0x5D3CE0
        W32(c.eax + 0x8u, c.esi);  // 005E1D99 mov [eax+0x08], esi
        goto loc_005E1DA0;  // 005E1D9C jmp 0x005E1DA0
    }
    c.eax = 0u;  // 005E1D9E xor eax, eax
loc_005E1DA0:
    Push(c, 0x0u);  // 005E1DA0 push 0x00
    Push(c, c.eax);  // 005E1DA2 push eax
    Push(c, c.esi);  // 005E1DA3 push esi
    Push(c, 0x0u);  // 005E1DA4 push 0x00
    Push(c, 0x0u);  // 005E1DA6 push 0x00
    Push(c, 0x0u);  // 005E1DA8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E1DB0);  // 005E1DAA call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 005E1DB0 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005E1DB4 add esp, 0x18
    c.edi = Pop(c);  // 005E1DB7 pop edi
    c.esi = Pop(c);  // 005E1DB8 pop esi
    W32(c.fs_base, c.ecx);  // 005E1DB9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E1DC0 pop ebx
    c.esp = c.esp + 0x30u;  // 005E1DC1 add esp, 0x30
    return Ret(c);  // 005E1DC4 ret
}

// BroLvl_gela_WaitTillLoop_5EBF40 (005EBF40): a piece of FUN_005ebd80 (+0x1C0); the texts stop mortar anim loop, fire, mf_20_mortar_w, mortar_fire; calls Scr_EndOnString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitTillLoop_5EBF40(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005EBF40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005EBF46 push 0xFFFFFFFF
    Push(c, 0x351E17u);  // 005EBF48 push 0x351E17
    Push(c, c.eax);  // 005EBF4D push eax
    W32(c.fs_base, c.esp);  // 005EBF4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 005EBF55 sub esp, 0xA4
    Push(c, c.ebx);  // 005EBF5B push ebx
    Push(c, c.ebp);  // 005EBF5C push ebp
    Push(c, c.esi);  // 005EBF5D push esi
    c.esi = R32(c.esp + 0xC0u);  // 005EBF5E mov esi, [esp+0xC0]
    Push(c, c.edi);  // 005EBF65 push edi
    Push(c, 0xCE270885u);  // 005EBF66 push 0xCE270885
    Push(c, c.esi);  // 005EBF6B push esi
    CallAt(c, R32(0x922188u), 0x005EBF72);  // 005EBF6C call [0x00922188]
    c.eax = R32(0x921EBCu);  // 005EBF72 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EBF77 add esp, 0x08
    if (c.eax != 0) {  // 005EBF7C jz 0x005EBF83
        c.ecx = c.eax + 0x4u;  // 005EBF7E lea ecx, [eax+0x04]
        goto loc_005EBF85;  // 005EBF81 jmp 0x005EBF85
    }
    c.ecx = 0u;  // 005EBF83 xor ecx, ecx
loc_005EBF85:
    Push(c, 0x80C5C8u);  // 005EBF85 push 0x80C5C8
    Push(c, c.ecx);  // 005EBF8A push ecx
    c.ecx = R32(c.ecx);  // 005EBF8B mov ecx, [ecx]
    c.eax = c.esp;  // 005EBF8D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005EBF8F mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005EBF93 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005EBF9A);  // 005EBF95 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005EBF9A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EBF9F add esp, 0x08
    if (c.eax != 0) {  // 005EBFA4 jz 0x005EBFAB
        c.eax = c.eax + 0x4u;  // 005EBFA6 add eax, 0x04
        goto loc_005EBFAD;  // 005EBFA9 jmp 0x005EBFAD
    }
    c.eax = 0u;  // 005EBFAB xor eax, eax
loc_005EBFAD:
    c.eax = R32(c.eax);  // 005EBFAD mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005EBFAF push 0xDE7C9214
    Push(c, c.eax);  // 005EBFB4 push eax
    CallAt(c, R32(0x922188u), 0x005EBFBB);  // 005EBFB5 call [0x00922188]
    c.ebp = R32(c.esp + 0xD8u);  // 005EBFBB mov ebp, [esp+0xD8]
    c.edi = R32(c.esp + 0xD4u);  // 005EBFC2 mov edi, [esp+0xD4]
    c.eax = 0xF887FE53u;  // 005EBFC9 mov eax, 0xF887FE53
    W32(c.esp + 0x34u, 0xBFF89FDAu);  // 005EBFCE mov dword ptr [esp+0x34], 0xBFF89FDA
    W32(c.esp + 0x30u, c.eax);  // 005EBFD6 mov [esp+0x30], eax
    W32(c.esp + 0x2Cu, 0xBFFF281Au);  // 005EBFDA mov dword ptr [esp+0x2C], 0xBFFF281A
    W32(c.esp + 0x38u, c.eax);  // 005EBFE2 mov [esp+0x38], eax
loc_005EBFE6:
    c.ecx = R32(0x921EBCu);  // 005EBFE6 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EBFEC add esp, 0x08
    c.edx = c.esp + 0x28u;  // 005EBFEF lea edx, [esp+0x28]
    Push(c, c.edx);  // 005EBFF3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 005EBFF4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005EBFFF);  // 005EBFFA call 0x004641E0
    c.ebx = c.eax;  // 005EBFFF mov ebx, eax
    c.eax = c.esp + 0x2Cu;  // 005EC001 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005EC005 push eax
    c.ecx = c.esp + 0x20u;  // 005EC006 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005EC00A push ecx
    c.ecx = c.ebx;  // 005EC00B mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x005EC012);  // 005EC00D call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 005EC012 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005EC015 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 005EC01B jnz 0x005EC047
        c.edx = c.esp + 0x3Cu;  // 005EC01D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 005EC021 push edx
        c.eax = c.esp + 0x80u;  // 005EC022 lea eax, [esp+0x80]
        Push(c, c.eax);  // 005EC029 push eax
        c.ecx = c.ebx;  // 005EC02A mov ecx, ebx
        W32(c.esp + 0x44u, 0xBFF89FDAu);  // 005EC02C mov dword ptr [esp+0x44], 0xBFF89FDA
        W32(c.esp + 0x48u, 0x0u);  // 005EC034 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x005EC041);  // 005EC03C call 0x004608A0
        c.eax = R32(c.eax);  // 005EC041 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 005EC043 mov [esp+0x1C], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 005EC047 mov ebx, [eax+0x0C]
    c.ecx = c.esp + 0x9Cu;  // 005EC04A lea ecx, [esp+0x9C]
    Push(c, c.edi);  // 005EC051 push edi
    Push(c, c.ecx);  // 005EC052 push ecx
    CallAt(c, R32(0x922BA0u), 0x005EC059);  // 005EC053 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005EC059 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 005EC05B mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 005EC05F mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 005EC062 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 005EC066 mov edx, [eax+0x08]
    c.eax = c.esp + 0x8Cu;  // 005EC069 lea eax, [esp+0x8C]
    Push(c, c.edi);  // 005EC070 push edi
    Push(c, c.eax);  // 005EC071 push eax
    W32(c.esp + 0x74u, c.edx);  // 005EC072 mov [esp+0x74], edx
    CallAt(c, R32(0x922B20u), 0x005EC07C);  // 005EC076 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005EC07C mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 005EC07E mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 005EC082 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 005EC085 push ebx
    W32(c.esp + 0x80u, c.edx);  // 005EC086 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 005EC08D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 005EC090 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 005EC094 push ecx
    c.edx = c.esp + 0x80u;  // 005EC095 lea edx, [esp+0x80]
    Push(c, c.edx);  // 005EC09C push edx
    Push(c, 0x54E3B2B6u);  // 005EC09D push 0x54E3B2B6
    Push(c, c.esi);  // 005EC0A2 push esi
    W32(c.esp + 0x94u, c.eax);  // 005EC0A3 mov [esp+0x94], eax
    CallAt(c, R32(0x9224C0u), 0x005EC0B0);  // 005EC0AA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005EC0B0 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005EC0B3 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EC0B8 push eax
    Push(c, c.ecx);  // 005EC0B9 push ecx
    c.eax = c.esp;  // 005EC0BA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC0BC mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC0C0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005EC0C7);  // 005EC0C2 call 0x0011E570
    c.ecx = R32(0x921EBCu);  // 005EC0C7 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EC0CD add esp, 0x08
    c.eax = c.esp + 0x30u;  // 005EC0D0 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005EC0D4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC0D5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005EC0E0);  // 005EC0DB call 0x004641E0
    c.ecx = c.esp + 0x24u;  // 005EC0E0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005EC0E4 push ecx
    c.ebx = c.eax;  // 005EC0E5 mov ebx, eax
    c.edx = c.esp + 0x1Cu;  // 005EC0E7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EC0EB push edx
    c.ecx = c.ebx;  // 005EC0EC mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x005EC0F3);  // 005EC0EE call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 005EC0F3 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x18u);  // 005EC0F6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 005EC0FC jnz 0x005EC125
        c.eax = c.esp + 0x34u;  // 005EC0FE lea eax, [esp+0x34]
        Push(c, c.eax);  // 005EC102 push eax
        c.ecx = c.esp + 0x78u;  // 005EC103 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 005EC107 push ecx
        c.ecx = c.ebx;  // 005EC108 mov ecx, ebx
        W32(c.esp + 0x3Cu, 0xBFFF281Au);  // 005EC10A mov dword ptr [esp+0x3C], 0xBFFF281A
        W32(c.esp + 0x40u, 0x0u);  // 005EC112 mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x004608A0, 0x005EC11F);  // 005EC11A call 0x004608A0
        c.eax = R32(c.eax);  // 005EC11F mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 005EC121 mov [esp+0x18], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 005EC125 mov ebx, [eax+0x0C]
    c.edx = c.esp + 0x90u;  // 005EC128 lea edx, [esp+0x90]
    Push(c, c.edi);  // 005EC12F push edi
    Push(c, c.edx);  // 005EC130 push edx
    CallAt(c, R32(0x922BA0u), 0x005EC137);  // 005EC131 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005EC137 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 005EC139 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005EC13D mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 005EC140 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 005EC144 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xB0u;  // 005EC147 lea ecx, [esp+0xB0]
    Push(c, c.edi);  // 005EC14E push edi
    Push(c, c.ecx);  // 005EC14F push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EC150 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x005EC15A);  // 005EC154 call [0x00922B20]
    c.edx = R32(c.eax);  // 005EC15A mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 005EC15C mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 005EC160 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 005EC163 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 005EC167 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 005EC16A push ebx
    c.eax = c.esp + 0x58u;  // 005EC16B lea eax, [esp+0x58]
    Push(c, c.eax);  // 005EC16F push eax
    c.ecx = c.esp + 0x68u;  // 005EC170 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005EC174 push ecx
    Push(c, 0x54E3B2B6u);  // 005EC175 push 0x54E3B2B6
    Push(c, c.esi);  // 005EC17A push esi
    W32(c.esp + 0x7Cu, c.edx);  // 005EC17B mov [esp+0x7C], edx
    CallAt(c, R32(0x9224C0u), 0x005EC185);  // 005EC17F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005EC185 add esp, 0x24
    Push(c, 0x82C09Cu);  // 005EC188 push 0x82C09C
    Push(c, c.ecx);  // 005EC18D push ecx
    c.eax = c.esp;  // 005EC18E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC190 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC194 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005EC19B);  // 005EC196 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005EC19B add esp, 0x08
    Push(c, 0x809370u);  // 005EC19E push 0x809370
    c.ecx = c.esp + 0x14u;  // 005EC1A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EC1AC);  // 005EC1A7 call 0x0011EB50
    Push(c, 0x0u);  // 005EC1AC push 0x00
    Push(c, 0x0u);  // 005EC1AE push 0x00
    Push(c, 0x0u);  // 005EC1B0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005EC1B2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EC1B6 push edx
    Push(c, c.ebp);  // 005EC1B7 push ebp
    W32(c.esp + 0xD0u, 0x0u);  // 005EC1B8 mov dword ptr [esp+0xD0], 0x00
    CallAt(c, R32(0x9221DCu), 0x005EC1C9);  // 005EC1C3 call [0x009221DC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005EC1C9 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005EC1CC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005EC1CF lea ecx, [esp+0x10]
    W32(c.esp + 0xBCu, c.ebx);  // 005EC1D3 mov [esp+0xBC], ebx
    CallAt(c, 0x0011D640, 0x005EC1DF);  // 005EC1DA call 0x0011D640
    Push(c, 0x80CFA8u);  // 005EC1DF push 0x80CFA8
    c.ecx = c.esp + 0x18u;  // 005EC1E4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005EC1ED);  // 005EC1E8 call 0x0011EB50
    Push(c, 0x0u);  // 005EC1ED push 0x00
    Push(c, 0x0u);  // 005EC1EF push 0x00
    Push(c, 0x0u);  // 005EC1F1 push 0x00
    c.eax = c.esp + 0x20u;  // 005EC1F3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005EC1F7 push eax
    Push(c, c.ebp);  // 005EC1F8 push ebp
    W32(c.esp + 0xD0u, 0x1u);  // 005EC1F9 mov dword ptr [esp+0xD0], 0x01
    CallAt(c, R32(0x9221DCu), 0x005EC20A);  // 005EC204 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005EC20A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005EC20D lea ecx, [esp+0x14]
    W32(c.esp + 0xBCu, c.ebx);  // 005EC211 mov [esp+0xBC], ebx
    CallAt(c, 0x0011D640, 0x005EC21D);  // 005EC218 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EC21D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EC222 push eax
    Push(c, c.ecx);  // 005EC223 push ecx
    c.eax = c.esp;  // 005EC224 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC226 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC22A mov [eax], esi
    CallAt(c, 0x0011E570, 0x005EC231);  // 005EC22C call 0x0011E570
    goto loc_005EBFE6;  // 005EC231 jmp 0x005EBFE6
}

// BroLvl_gela_Event8EncounterA_WaitTill_5F4000 (005F4000): the texts trig_evnt08_encounterA, GEL_E08L01_HAW_OnMeWereHe_b, SQD_HAW_SIT_03_BehindTheW, SQD_HAW_SIT_01_Armor, event8_corner_house_door, 810; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_Wait, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call, BroLvl_gela_SetFriendlyChain; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x92220C, 0x9227A8, 0x922574; an SEH frame
void BroLvl_gela_Event8EncounterA_WaitTill_5F4000(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F4000 push 0xFFFFFFFF
    Push(c, 0x35242Bu);  // 005F4002 push 0x35242B
    c.eax = R32(c.fs_base);  // 005F4007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F400D push eax
    W32(c.fs_base, c.esp);  // 005F400E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005F4015 sub esp, 0x1C
    Push(c, c.esi);  // 005F4018 push esi
    Push(c, c.edi);  // 005F4019 push edi
    Push(c, 0x809608u);  // 005F401A push 0x809608
    c.ecx = c.esp + 0xCu;  // 005F401F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F4028);  // 005F4023 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005F4028 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005F402D push eax
    Push(c, c.ecx);  // 005F402E push ecx
    W32(c.esp + 0x18u, c.esp);  // 005F402F mov [esp+0x18], esp
    c.esi = c.esp;  // 005F4033 mov esi, esp
    Push(c, 0x0u);  // 005F4035 push 0x00
    Push(c, 0x0u);  // 005F4037 push 0x00
    Push(c, 0x0u);  // 005F4039 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005F403B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005F403F push 0xD786B4C
    Push(c, c.eax);  // 005F4044 push eax
    W32(c.esp + 0x48u, 0x0u);  // 005F4045 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x005F4053);  // 005F404D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F4053 add esp, 0x14
    W32(c.esi, c.eax);  // 005F4056 mov [esi], eax
    CallAt(c, 0x0011E570, 0x005F405D);  // 005F4058 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F405D or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005F4060 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005F4063 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 005F4067 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005F4070);  // 005F406B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F4070 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F4077 jz 0x005F407E
        c.eax = c.eax + 0x4u;  // 005F4079 add eax, 0x04
        goto loc_005F4080;  // 005F407C jmp 0x005F4080
    }
    c.eax = 0u;  // 005F407E xor eax, eax
loc_005F4080:
    c.esi = R32(c.eax);  // 005F4080 mov esi, [eax]
    Push(c, 0xCu);  // 005F4082 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F408A);  // 005F4084 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F408A add esp, 0x04
    if (c.eax != 0) {  // 005F408F jz 0x005F40A3
        W32(c.eax, 0x7F5BA0u);  // 005F4091 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0C60u);  // 005F4097 mov dword ptr [eax+0x04], 0x5C0C60
        W32(c.eax + 0x8u, c.esi);  // 005F409E mov [eax+0x08], esi
        goto loc_005F40A5;  // 005F40A1 jmp 0x005F40A5
    }
    c.eax = 0u;  // 005F40A3 xor eax, eax
loc_005F40A5:
    Push(c, 0x0u);  // 005F40A5 push 0x00
    Push(c, c.eax);  // 005F40A7 push eax
    Push(c, c.esi);  // 005F40A8 push esi
    Push(c, 0x0u);  // 005F40A9 push 0x00
    Push(c, 0x0u);  // 005F40AB push 0x00
    Push(c, 0x0u);  // 005F40AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F40B5);  // 005F40AF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005F40B5 add esp, 0x18
    Push(c, 0x8095ECu);  // 005F40B8 push 0x8095EC
    c.ecx = c.esp + 0xCu;  // 005F40BD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F40C6);  // 005F40C1 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F40C6 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005F40CC mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005F40D2 push 0x00
    Push(c, 0x0u);  // 005F40D4 push 0x00
    c.edx = c.esp + 0x10u;  // 005F40D6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F40DA push edx
    Push(c, c.eax);  // 005F40DB push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 005F40DC mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x005F40EA);  // 005F40E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F40EA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005F40ED lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 005F40F1 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005F40FA);  // 005F40F5 call 0x0011D640
    Push(c, 0x3F800000u);  // 005F40FA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F4104);  // 005F40FF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F4104 add esp, 0x04
    Push(c, 0x8095D0u);  // 005F4107 push 0x8095D0
    c.ecx = c.esp + 0xCu;  // 005F410C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F4115);  // 005F4110 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F4115 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005F411A mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005F4120 push 0x00
    Push(c, 0x0u);  // 005F4122 push 0x00
    c.ecx = c.esp + 0x10u;  // 005F4124 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F4128 push ecx
    Push(c, c.eax);  // 005F4129 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 005F412A mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x005F4138);  // 005F4132 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F4138 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005F413B lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 005F413F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005F4148);  // 005F4143 call 0x0011D640
    Push(c, 0x40000000u);  // 005F4148 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005F4152);  // 005F414D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F4152 add esp, 0x04
    Push(c, 0x808850u);  // 005F4155 push 0x808850
    c.ecx = c.esp + 0xCu;  // 005F415A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F4163);  // 005F415E call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F4163 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F4169 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005F416F push 0x00
    Push(c, 0x0u);  // 005F4171 push 0x00
    c.ecx = c.esp + 0x10u;  // 005F4173 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005F4177 push ecx
    Push(c, c.eax);  // 005F4178 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 005F4179 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x005F4187);  // 005F4181 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F4187 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005F418A lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 005F418E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005F4197);  // 005F4192 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F4197 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x8u;  // 005F419D lea edx, [esp+0x08]
    Push(c, c.edx);  // 005F41A1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 005F41A2 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x73629B4u);  // 005F41A8 mov dword ptr [esp+0x14], 0x73629B4
    W32(c.esp + 0xCu, 0xC54429A9u);  // 005F41B0 mov dword ptr [esp+0x0C], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F41BD);  // 005F41B8 call 0x004641E0
    c.esi = c.eax;  // 005F41BD mov esi, eax
    c.eax = c.esp + 0x10u;  // 005F41BF lea eax, [esp+0x10]
    Push(c, c.eax);  // 005F41C3 push eax
    c.ecx = c.esp + 0xCu;  // 005F41C4 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F41C8 push ecx
    c.ecx = c.esi;  // 005F41C9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F41D0);  // 005F41CB call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F41D0 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x8u);  // 005F41D3 mov ecx, [esp+0x08]
    if (c.ecx == c.eax) {  // 005F41D9 jnz 0x005F41FE
        c.edx = c.esp + 0x10u;  // 005F41DB lea edx, [esp+0x10]
        Push(c, c.edx);  // 005F41DF push edx
        c.eax = c.esp + 0xCu;  // 005F41E0 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005F41E4 push eax
        c.ecx = c.esi;  // 005F41E5 mov ecx, esi
        W32(c.esp + 0x18u, 0x73629B4u);  // 005F41E7 mov dword ptr [esp+0x18], 0x73629B4
        W32(c.esp + 0x1Cu, 0x0u);  // 005F41EF mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005F41FC);  // 005F41F7 call 0x004608A0
        c.ecx = R32(c.eax);  // 005F41FC mov ecx, [eax]
    }
    c.edx = R32(0x8C98B4u);  // 005F41FE mov edx, [0x008C98B4]
    Push(c, 0x1u);  // 005F4204 push 0x01
    W32(c.ecx + 0xCu, c.edx);  // 005F4206 mov [ecx+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F420E);  // 005F4209 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F420E mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F4214 add esp, 0x04
    if (c.ecx != 0) {  // 005F4219 jz 0x005F4220
        c.edx = c.ecx + 0x4u;  // 005F421B lea edx, [ecx+0x04]
        goto loc_005F4222;  // 005F421E jmp 0x005F4222
    }
    c.edx = 0u;  // 005F4220 xor edx, edx
loc_005F4222:
    c.eax = 0x73629B4u;  // 005F4222 mov eax, 0x73629B4
    Push(c, c.eax);  // 005F4227 push eax
    Push(c, c.ecx);  // 005F4228 push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F4229 mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F422F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F4231 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005F4235 mov [eax], ecx
    c.edx = R32(c.edx);  // 005F4237 mov edx, [edx]
    Push(c, c.ecx);  // 005F4239 push ecx
    c.eax = c.esp;  // 005F423A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F423C mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005F4240 mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F4247);  // 005F4242 call 0x005DBD90
    c.esp = c.esp + 0xCu;  // 005F4247 add esp, 0x0C
    Push(c, 0x8091ACu);  // 005F424A push 0x8091AC
    c.ecx = c.esp + 0xCu;  // 005F424F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005F4258);  // 005F4253 call 0x0011EB50
    Push(c, 0x0u);  // 005F4258 push 0x00
    Push(c, 0x0u);  // 005F425A push 0x00
    Push(c, 0x0u);  // 005F425C push 0x00
    c.eax = c.esp + 0x14u;  // 005F425E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 005F4262 push 0xD786B4C
    Push(c, c.eax);  // 005F4267 push eax
    W32(c.esp + 0x40u, 0x4u);  // 005F4268 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x005F4276);  // 005F4270 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005F4276 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005F4279 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005F427D mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005F427F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x005F4288);  // 005F4283 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005F4288 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x808914u));  // 005F428B movss xmm1, dword ptr [0x00808914]
    Push(c, 0x3F000000u);  // 005F4293 push 0x3F000000
    Push(c, 0x3F000000u);  // 005F4298 push 0x3F000000
    Push(c, 0x40000000u);  // 005F429D push 0x40000000
    c.ecx = c.esp + 0x24u;  // 005F42A2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F42A6 push ecx
    Push(c, c.esi);  // 005F42A7 push esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F42A8 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 005F42AE movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F42B4 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227A8u), 0x005F42C0);  // 005F42BA call [0x009227A8]
    Push(c, c.esi);  // 005F42C0 push esi
    CallAt(c, R32(0x922574u), 0x005F42C7);  // 005F42C1 call [0x00922574]
    c.esp = c.esp + 0x14u;  // 005F42C7 add esp, 0x14
    c.ecx = c.esp;  // 005F42CA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F42CC mov [esp+0x14], esp
    Push(c, 0x8091A8u);  // 005F42D0 push 0x8091A8
    CallAt(c, 0x0011EB50, 0x005F42DA);  // 005F42D5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005F42DF);  // 005F42DA call 0x005BD570
    c.ecx = R32(c.esp + 0x28u);  // 005F42DF mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005F42E3 add esp, 0x04
    c.edi = Pop(c);  // 005F42E6 pop edi
    W32(c.fs_base, c.ecx);  // 005F42E7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F42EE pop esi
    c.esp = c.esp + 0x28u;  // 005F42EF add esp, 0x28
    return Ret(c);  // 005F42F2 ret
}

// BroLvl_gela_WaitFrames_5F66F0 (005F66F0): calls Scr_GetArgStrings, Scr_WaitFrames, DynArray_Resize, BroScr_PutGunInHand, Scr_Free, ScriptString_Release; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_WaitFrames_5F66F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005F66F0 push 0xFFFFFFFF
    Push(c, 0x3525FEu);  // 005F66F2 push 0x3525FE
    c.eax = R32(c.fs_base);  // 005F66F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F66FD push eax
    W32(c.fs_base, c.esp);  // 005F66FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005F6705 sub esp, 0x14
    Push(c, c.ebx);  // 005F6708 push ebx
    Push(c, c.ebp);  // 005F6709 push ebp
    Push(c, c.esi);  // 005F670A push esi
    Push(c, c.edi);  // 005F670B push edi
    c.esi = 0u;  // 005F670C xor esi, esi
    W32(c.esp + 0x2Cu, c.esi);  // 005F670E mov [esp+0x2C], esi
    W32(c.esp + 0x18u, c.esi);  // 005F6712 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005F6716 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 005F671A mov [esp+0x20], esi
    Push(c, c.esi);  // 005F671E push esi
    c.ecx = c.esp + 0x1Cu;  // 005F671F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F6723 push ecx
    c.eax = 0xD786B4Cu;  // 005F6724 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005F6729 push eax
    c.edx = c.esp + 0x40u;  // 005F672A lea edx, [esp+0x40]
    Push(c, c.edx);  // 005F672E push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005F672F mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011F5D0, 0x005F6739);  // 005F6734 call 0x0011F5D0
    Push(c, c.esi);  // 005F6739 push esi
    Push(c, c.esi);  // 005F673A push esi
    Push(c, c.esi);  // 005F673B push esi
    c.eax = c.esp + 0x54u;  // 005F673C lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 005F6740 push 0xD786B4C
    Push(c, c.eax);  // 005F6745 push eax
    CallAt(c, R32(0x9221C4u), 0x005F674C);  // 005F6746 call [0x009221C4]
    Push(c, c.esi);  // 005F674C push esi
    Push(c, c.esi);  // 005F674D push esi
    Push(c, c.esi);  // 005F674E push esi
    c.ecx = c.esp + 0x6Cu;  // 005F674F lea ecx, [esp+0x6C]
    Push(c, 0xD786B4Cu);  // 005F6753 push 0xD786B4C
    Push(c, c.ecx);  // 005F6758 push ecx
    c.ebp = c.eax;  // 005F6759 mov ebp, eax
    CallAt(c, R32(0x9221C4u), 0x005F6761);  // 005F675B call [0x009221C4]
    Push(c, c.esi);  // 005F6761 push esi
    Push(c, c.esi);  // 005F6762 push esi
    Push(c, c.esi);  // 005F6763 push esi
    c.edx = c.esp + 0x84u;  // 005F6764 lea edx, [esp+0x84]
    Push(c, 0xD786B4Cu);  // 005F676B push 0xD786B4C
    Push(c, c.edx);  // 005F6770 push edx
    c.ebx = c.eax;  // 005F6771 mov ebx, eax
    CallAt(c, R32(0x9221C4u), 0x005F6779);  // 005F6773 call [0x009221C4]
    c.esp = c.esp + 0x4Cu;  // 005F6779 add esp, 0x4C
    Push(c, c.esi);  // 005F677C push esi
    W32(c.esp + 0x14u, c.eax);  // 005F677D mov [esp+0x14], eax
    CallAt(c, 0x0011E540, 0x005F6786);  // 005F6781 call 0x0011E540
    c.eax = R32(c.esp + 0x24u);  // 005F6786 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005F678A add esp, 0x04
    if (c.eax <= c.esi) {  // 005F678F jnbe 0x005F679E
        Push(c, 0x4u);  // 005F6791 push 0x04
        Push(c, 0x1u);  // 005F6793 push 0x01
        c.ecx = c.esp + 0x20u;  // 005F6795 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005F679E);  // 005F6799 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005F679E mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 005F67A2 mov eax, [eax]
    Push(c, c.esi);  // 005F67A4 push esi
    Push(c, c.eax);  // 005F67A5 push eax
    CallAt(c, R32(0x922520u), 0x005F67AC);  // 005F67A6 call [0x00922520]
    c.edi = c.eax;  // 005F67AC mov edi, eax
    c.eax = R32(c.esp + 0x28u);  // 005F67AE mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005F67B2 add esp, 0x08
    if (c.eax <= 0x1u) {  // 005F67B8 jnbe 0x005F67C7
        Push(c, 0x5u);  // 005F67BA push 0x05
        Push(c, 0x2u);  // 005F67BC push 0x02
        c.ecx = c.esp + 0x20u;  // 005F67BE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005F67C7);  // 005F67C2 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005F67C7 mov eax, [esp+0x18]
    c.eax = c.eax + 0x4u;  // 005F67CB add eax, 0x04
    c.eax = R32(c.eax);  // 005F67CE mov eax, [eax]
    Push(c, c.esi);  // 005F67D0 push esi
    Push(c, c.eax);  // 005F67D1 push eax
    CallAt(c, R32(0x922520u), 0x005F67D8);  // 005F67D2 call [0x00922520]
    Push(c, 0x0u);  // 005F67D8 push 0x00
    c.esi = c.eax;  // 005F67DA mov esi, eax
    CallAt(c, 0x0011E540, 0x005F67E1);  // 005F67DC call 0x0011E540
    c.esp = c.esp + 0xCu;  // 005F67E1 add esp, 0x0C
    c.eax = 0x36B1A5u;  // 005F67E4 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005F67E9 push eax
    Push(c, c.ecx);  // 005F67EA push ecx
    c.eax = c.esp;  // 005F67EB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F67ED mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 005F67F1 mov [eax], edi
    CallAt(c, 0x001AD3F0, 0x005F67F8);  // 005F67F3 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005F67F8 add esp, 0x08
    c.eax = 0x36B1A5u;  // 005F67FB mov eax, 0x36B1A5
    Push(c, c.eax);  // 005F6800 push eax
    Push(c, c.ecx);  // 005F6801 push ecx
    c.eax = c.esp;  // 005F6802 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005F6804 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005F6808 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x005F680F);  // 005F680A call 0x001AD3F0
    Push(c, 0x18u);  // 005F680F push 0x18
    CallAt(c, R32(0x922928u), 0x005F6817);  // 005F6811 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005F6817 add esp, 0x0C
    if (c.eax != 0) {  // 005F681C jz 0x005F6839
        W32(c.eax, 0x7FFB6Cu);  // 005F681E mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x5EBF40u);  // 005F6824 mov dword ptr [eax+0x04], 0x5EBF40
        W32(c.eax + 0x8u, c.edi);  // 005F682B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005F682E mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 005F6831 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebp);  // 005F6834 mov [eax+0x14], ebp
        goto loc_005F683B;  // 005F6837 jmp 0x005F683B
    }
    c.eax = 0u;  // 005F6839 xor eax, eax
loc_005F683B:
    Push(c, 0x0u);  // 005F683B push 0x00
    Push(c, c.eax);  // 005F683D push eax
    Push(c, c.edi);  // 005F683E push edi
    Push(c, 0x0u);  // 005F683F push 0x00
    Push(c, 0x0u);  // 005F6841 push 0x00
    Push(c, 0x0u);  // 005F6843 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F684B);  // 005F6845 call [0x0092216C]
    Push(c, 0x18u);  // 005F684B push 0x18
    CallAt(c, R32(0x922928u), 0x005F6853);  // 005F684D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F6853 add esp, 0x1C
    if (c.eax != 0) {  // 005F6858 jz 0x005F6879
        c.ecx = R32(c.esp + 0x10u);  // 005F685A mov ecx, [esp+0x10]
        W32(c.eax, 0x7FFB6Cu);  // 005F685E mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x5EC240u);  // 005F6864 mov dword ptr [eax+0x04], 0x5EC240
        W32(c.eax + 0x8u, c.esi);  // 005F686B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005F686E mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 005F6871 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 005F6874 mov [eax+0x14], ebp
        goto loc_005F687B;  // 005F6877 jmp 0x005F687B
    }
    c.eax = 0u;  // 005F6879 xor eax, eax
loc_005F687B:
    Push(c, 0x0u);  // 005F687B push 0x00
    Push(c, c.eax);  // 005F687D push eax
    Push(c, c.esi);  // 005F687E push esi
    Push(c, 0x0u);  // 005F687F push 0x00
    Push(c, 0x0u);  // 005F6881 push 0x00
    Push(c, 0x0u);  // 005F6883 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F688B);  // 005F6885 call [0x0092216C]
    Push(c, 0xCu);  // 005F688B push 0x0C
    CallAt(c, R32(0x922928u), 0x005F6893);  // 005F688D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F6893 add esp, 0x1C
    if (c.eax != 0) {  // 005F6898 jz 0x005F68AC
        W32(c.eax, 0x7F5BA0u);  // 005F689A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C8090u);  // 005F68A0 mov dword ptr [eax+0x04], 0x5C8090
        W32(c.eax + 0x8u, c.edi);  // 005F68A7 mov [eax+0x08], edi
        goto loc_005F68AE;  // 005F68AA jmp 0x005F68AE
    }
    c.eax = 0u;  // 005F68AC xor eax, eax
loc_005F68AE:
    Push(c, 0x0u);  // 005F68AE push 0x00
    Push(c, c.eax);  // 005F68B0 push eax
    Push(c, c.edi);  // 005F68B1 push edi
    Push(c, 0x0u);  // 005F68B2 push 0x00
    Push(c, 0x0u);  // 005F68B4 push 0x00
    Push(c, 0x0u);  // 005F68B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F68BE);  // 005F68B8 call [0x0092216C]
    Push(c, 0xCu);  // 005F68BE push 0x0C
    CallAt(c, R32(0x922928u), 0x005F68C6);  // 005F68C0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F68C6 add esp, 0x1C
    if (c.eax != 0) {  // 005F68CB jz 0x005F68DF
        W32(c.eax, 0x7F5BA0u);  // 005F68CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C81F0u);  // 005F68D3 mov dword ptr [eax+0x04], 0x5C81F0
        W32(c.eax + 0x8u, c.esi);  // 005F68DA mov [eax+0x08], esi
        goto loc_005F68E1;  // 005F68DD jmp 0x005F68E1
    }
    c.eax = 0u;  // 005F68DF xor eax, eax
loc_005F68E1:
    Push(c, 0x0u);  // 005F68E1 push 0x00
    Push(c, c.eax);  // 005F68E3 push eax
    Push(c, c.esi);  // 005F68E4 push esi
    Push(c, 0x0u);  // 005F68E5 push 0x00
    Push(c, 0x0u);  // 005F68E7 push 0x00
    Push(c, 0x0u);  // 005F68E9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F68F1);  // 005F68EB call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 005F68F1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005F68F5 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005F68FA mov byte ptr [esp+0x2C], 0x03
    if (ua != 0) {  // 005F68FF jz 0x005F690A
        Push(c, c.eax);  // 005F6901 push eax
        CallAt(c, 0x002F5E10, 0x005F6907);  // 005F6902 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F6907 add esp, 0x04
    }
    c.ecx = c.esp + 0x34u;  // 005F690A lea ecx, [esp+0x34]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 005F690E mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x005F6918);  // 005F6913 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 005F6918 lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005F691C mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x005F6926);  // 005F6921 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 005F6926 lea ecx, [esp+0x3C]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 005F692A mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x005F6934);  // 005F692F call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 005F6934 lea ecx, [esp+0x40]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005F6938 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F6945);  // 005F6940 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005F6945 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005F6949 pop edi
    c.esi = Pop(c);  // 005F694A pop esi
    c.ebp = Pop(c);  // 005F694B pop ebp
    W32(c.fs_base, c.ecx);  // 005F694C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F6953 pop ebx
    c.esp = c.esp + 0x20u;  // 005F6954 add esp, 0x20
    return Ret(c);  // 005F6957 ret
}

// BroLvl_gela_Event3PillboxB_RunOn_5F83E0 (005F83E0): the texts trig_evnt03_pillbxB, GEL_ADDL05_HAW_Takeouttha, ent_event03_beachB_bait, pos_event03_mortar_pos_1, pos_event03_mortar_pos_0, pos_event03_mortar_fx, ent_event03_mortar_team, trig_evnt03_kcheck340, 340; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, FUN_005f66f0, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain; the script interface's 0x92220C, 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x9222CC, 0x9222D4; an SEH frame
void BroLvl_gela_Event3PillboxB_RunOn_5F83E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005F83E0 push 0xFFFFFFFF
    Push(c, 0x3527C1u);  // 005F83E2 push 0x3527C1
    c.eax = R32(c.fs_base);  // 005F83E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F83ED push eax
    W32(c.fs_base, c.esp);  // 005F83EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005F83F5 sub esp, 0x1C
    Push(c, c.esi);  // 005F83F8 push esi
    Push(c, c.ecx);  // 005F83F9 push ecx
    c.ecx = c.esp;  // 005F83FA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005F83FC mov [esp+0x08], esp
    Push(c, 0x80D5B0u);  // 005F8400 push 0x80D5B0
    CallAt(c, 0x0011EB50, 0x005F840A);  // 005F8405 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005F840F);  // 005F840A call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005F840F add esp, 0x04
    Push(c, 0x80D594u);  // 005F8412 push 0x80D594
    c.ecx = c.esp + 0x8u;  // 005F8417 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005F8420);  // 005F841B call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F8420 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005F8425 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005F842B push 0x00
    Push(c, 0x9BCFE79Fu);  // 005F842D push 0x9BCFE79F
    c.ecx = c.esp + 0xCu;  // 005F8432 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F8436 push ecx
    Push(c, c.eax);  // 005F8437 push eax
    W32(c.esp + 0x38u, 0x0u);  // 005F8438 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x92220Cu), 0x005F8446);  // 005F8440 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F8446 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005F8449 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005F844D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F845A);  // 005F8455 call 0x0011D640
    Push(c, 0x80AB3Cu);  // 005F845A push 0x80AB3C
    c.ecx = c.esp + 0x8u;  // 005F845F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005F8468);  // 005F8463 call 0x0011EB50
    Push(c, 0x0u);  // 005F8468 push 0x00
    Push(c, 0x0u);  // 005F846A push 0x00
    Push(c, 0x0u);  // 005F846C push 0x00
    c.edx = c.esp + 0x10u;  // 005F846E lea edx, [esp+0x10]
    Push(c, 0x93C97595u);  // 005F8472 push 0x93C97595
    Push(c, c.edx);  // 005F8477 push edx
    W32(c.esp + 0x3Cu, 0x1u);  // 005F8478 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005F8486);  // 005F8480 call [0x009221C4]
    Push(c, 0x0u);  // 005F8486 push 0x00
    Push(c, c.eax);  // 005F8488 push eax
    CallAt(c, R32(0x922520u), 0x005F848F);  // 005F8489 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005F848F add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 005F8492 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005F8496 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005F8498 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005F84A5);  // 005F84A0 call 0x0011D640
    Push(c, 0xCu);  // 005F84A5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F84AD);  // 005F84A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F84AD add esp, 0x04
    if (c.eax != 0) {  // 005F84B2 jz 0x005F84C6
        W32(c.eax, 0x7F5BA0u);  // 005F84B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005F84BA mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005F84C1 mov [eax+0x08], esi
        goto loc_005F84C8;  // 005F84C4 jmp 0x005F84C8
    }
    c.eax = 0u;  // 005F84C6 xor eax, eax
loc_005F84C8:
    Push(c, 0x0u);  // 005F84C8 push 0x00
    Push(c, c.eax);  // 005F84CA push eax
    Push(c, c.esi);  // 005F84CB push esi
    Push(c, 0x0u);  // 005F84CC push 0x00
    Push(c, 0x0u);  // 005F84CE push 0x00
    Push(c, 0x0u);  // 005F84D0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F84D8);  // 005F84D2 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F84D8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F84DD add esp, 0x18
    if (c.eax != 0) {  // 005F84E2 jz 0x005F84E9
        c.eax = c.eax + 0x4u;  // 005F84E4 add eax, 0x04
        goto loc_005F84EB;  // 005F84E7 jmp 0x005F84EB
    }
    c.eax = 0u;  // 005F84E9 xor eax, eax
loc_005F84EB:
    c.esi = R32(c.eax);  // 005F84EB mov esi, [eax]
    Push(c, 0xCu);  // 005F84ED push 0x0C
    CallAt(c, R32(0x922928u), 0x005F84F5);  // 005F84EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F84F5 add esp, 0x04
    if (c.eax != 0) {  // 005F84FA jz 0x005F850E
        W32(c.eax, 0x7F5BA0u);  // 005F84FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DA2D0u);  // 005F8502 mov dword ptr [eax+0x04], 0x5DA2D0
        W32(c.eax + 0x8u, c.esi);  // 005F8509 mov [eax+0x08], esi
        goto loc_005F8510;  // 005F850C jmp 0x005F8510
    }
    c.eax = 0u;  // 005F850E xor eax, eax
loc_005F8510:
    Push(c, 0x0u);  // 005F8510 push 0x00
    Push(c, c.eax);  // 005F8512 push eax
    Push(c, c.esi);  // 005F8513 push esi
    Push(c, 0x0u);  // 005F8514 push 0x00
    Push(c, 0x0u);  // 005F8516 push 0x00
    Push(c, 0x0u);  // 005F8518 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F8520);  // 005F851A call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005F8520 add esp, 0x14
    c.ecx = c.esp;  // 005F8523 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005F8525 mov [esp+0x08], esp
    Push(c, 0x80D578u);  // 005F8529 push 0x80D578
    CallAt(c, 0x0011EB50, 0x005F8533);  // 005F852E call 0x0011EB50
    Push(c, c.ecx);  // 005F8533 push ecx
    c.ecx = c.esp;  // 005F8534 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005F8536 mov [esp+0x10], esp
    Push(c, 0x80D55Cu);  // 005F853A push 0x80D55C
    W32(c.esp + 0x34u, 0x2u);  // 005F853F mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x005F854C);  // 005F8547 call 0x0011EB50
    Push(c, c.ecx);  // 005F854C push ecx
    c.ecx = c.esp;  // 005F854D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005F854F mov [esp+0x18], esp
    Push(c, 0x80AA74u);  // 005F8553 push 0x80AA74
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005F8558 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x005F8562);  // 005F855D call 0x0011EB50
    Push(c, c.ecx);  // 005F8562 push ecx
    c.ecx = c.esp;  // 005F8563 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005F8565 mov [esp+0x20], esp
    Push(c, 0x80AA8Cu);  // 005F8569 push 0x80AA8C
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005F856E mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x005F8578);  // 005F8573 call 0x0011EB50
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005F8578 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x005F66F0, 0x005F8585);  // 005F8580 call 0x005F66F0
    c.eax = R32(0x921EBCu);  // 005F8585 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005F858A add esp, 0x10
    if (c.eax != 0) {  // 005F858F jz 0x005F8596
        c.eax = c.eax + 0x4u;  // 005F8591 add eax, 0x04
        goto loc_005F8598;  // 005F8594 jmp 0x005F8598
    }
    c.eax = 0u;  // 005F8596 xor eax, eax
loc_005F8598:
    c.esi = R32(c.eax);  // 005F8598 mov esi, [eax]
    Push(c, 0xCu);  // 005F859A push 0x0C
    CallAt(c, R32(0x922928u), 0x005F85A2);  // 005F859C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F85A2 add esp, 0x04
    if (c.eax != 0) {  // 005F85A7 jz 0x005F85BB
        W32(c.eax, 0x7F5BA0u);  // 005F85A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CD100u);  // 005F85AF mov dword ptr [eax+0x04], 0x5CD100
        W32(c.eax + 0x8u, c.esi);  // 005F85B6 mov [eax+0x08], esi
        goto loc_005F85BD;  // 005F85B9 jmp 0x005F85BD
    }
    c.eax = 0u;  // 005F85BB xor eax, eax
loc_005F85BD:
    Push(c, 0x0u);  // 005F85BD push 0x00
    Push(c, c.eax);  // 005F85BF push eax
    Push(c, c.esi);  // 005F85C0 push esi
    Push(c, 0x0u);  // 005F85C1 push 0x00
    Push(c, 0x0u);  // 005F85C3 push 0x00
    Push(c, 0x0u);  // 005F85C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F85CD);  // 005F85C7 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F85CD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005F85D2 add esp, 0x18
    if (c.eax != 0) {  // 005F85D7 jz 0x005F85DE
        c.eax = c.eax + 0x4u;  // 005F85D9 add eax, 0x04
        goto loc_005F85E0;  // 005F85DC jmp 0x005F85E0
    }
    c.eax = 0u;  // 005F85DE xor eax, eax
loc_005F85E0:
    c.esi = R32(c.eax);  // 005F85E0 mov esi, [eax]
    Push(c, 0xCu);  // 005F85E2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F85EA);  // 005F85E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F85EA add esp, 0x04
    if (c.eax != 0) {  // 005F85EF jz 0x005F8603
        W32(c.eax, 0x7F5BA0u);  // 005F85F1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E8360u);  // 005F85F7 mov dword ptr [eax+0x04], 0x5E8360
        W32(c.eax + 0x8u, c.esi);  // 005F85FE mov [eax+0x08], esi
        goto loc_005F8605;  // 005F8601 jmp 0x005F8605
    }
    c.eax = 0u;  // 005F8603 xor eax, eax
loc_005F8605:
    Push(c, 0x0u);  // 005F8605 push 0x00
    Push(c, c.eax);  // 005F8607 push eax
    Push(c, c.esi);  // 005F8608 push esi
    Push(c, 0x0u);  // 005F8609 push 0x00
    Push(c, 0x0u);  // 005F860B push 0x00
    Push(c, 0x0u);  // 005F860D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F8615);  // 005F860F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005F8615 add esp, 0x14
    c.ecx = c.esp;  // 005F8618 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F861A mov [esp+0x14], esp
    Push(c, 0x80D544u);  // 005F861E push 0x80D544
    CallAt(c, 0x0011EB50, 0x005F8628);  // 005F8623 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005F862D);  // 005F8628 call 0x005C30F0
    LoadSS(c, 0, R32(0x80D540u));  // 005F862D movss xmm0, dword ptr [0x0080D540]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005F8635 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x80D53Cu));  // 005F863B movss xmm0, dword ptr [0x0080D53C]
    c.eax = c.esp + 0x18u;  // 005F8643 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005F8647 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005F8648 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F198u));  // 005F864E movss xmm0, dword ptr [0x0083F198]
    Push(c, 0x1u);  // 005F8656 push 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005F8658 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222CCu), 0x005F8664);  // 005F865E call [0x009222CC]
    Push(c, 0x1u);  // 005F8664 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005F866C);  // 005F8666 call [0x009222D4]
    c.esp = c.esp + 0xCu;  // 005F866C add esp, 0x0C
    c.ecx = c.esp;  // 005F866F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F8671 mov [esp+0x14], esp
    Push(c, 0x80C614u);  // 005F8675 push 0x80C614
    CallAt(c, 0x0011EB50, 0x005F867F);  // 005F867A call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005F8684);  // 005F867F call 0x005BD570
    c.ecx = R32(c.esp + 0x24u);  // 005F8684 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005F8688 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 005F868B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005F8692 pop esi
    c.esp = c.esp + 0x28u;  // 005F8693 add esp, 0x28
    return Ret(c);  // 005F8696 ret
}

// BroLvl_gela_WaitTillLoop_5EC240 (005EC240): a piece of FUN_005ebd80 (+0x1C0); the texts stop mortar anim loop, fire, mf_20_mortar_w, mortar_fire; calls Scr_EndOnString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_gela_WaitTillLoop_5EBF40, 0x005EBF40, of GELA)
void BroLvl_gela_WaitTillLoop_5EC240(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005EC240 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005EC246 push 0xFFFFFFFF
    Push(c, 0x351E37u);  // 005EC248 push 0x351E37
    Push(c, c.eax);  // 005EC24D push eax
    W32(c.fs_base, c.esp);  // 005EC24E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 005EC255 sub esp, 0xA4
    Push(c, c.ebx);  // 005EC25B push ebx
    Push(c, c.ebp);  // 005EC25C push ebp
    Push(c, c.esi);  // 005EC25D push esi
    c.esi = R32(c.esp + 0xC0u);  // 005EC25E mov esi, [esp+0xC0]
    Push(c, c.edi);  // 005EC265 push edi
    Push(c, 0xCE270885u);  // 005EC266 push 0xCE270885
    Push(c, c.esi);  // 005EC26B push esi
    CallAt(c, R32(0x922188u), 0x005EC272);  // 005EC26C call [0x00922188]
    c.eax = R32(0x921EBCu);  // 005EC272 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EC277 add esp, 0x08
    if (c.eax != 0) {  // 005EC27C jz 0x005EC283
        c.ecx = c.eax + 0x4u;  // 005EC27E lea ecx, [eax+0x04]
        goto loc_005EC285;  // 005EC281 jmp 0x005EC285
    }
    c.ecx = 0u;  // 005EC283 xor ecx, ecx
loc_005EC285:
    Push(c, 0x80C5C8u);  // 005EC285 push 0x80C5C8
    Push(c, c.ecx);  // 005EC28A push ecx
    c.ecx = R32(c.ecx);  // 005EC28B mov ecx, [ecx]
    c.eax = c.esp;  // 005EC28D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005EC28F mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005EC293 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005EC29A);  // 005EC295 call 0x0011D930
    c.eax = R32(0x921EBCu);  // 005EC29A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EC29F add esp, 0x08
    if (c.eax != 0) {  // 005EC2A4 jz 0x005EC2AB
        c.eax = c.eax + 0x4u;  // 005EC2A6 add eax, 0x04
        goto loc_005EC2AD;  // 005EC2A9 jmp 0x005EC2AD
    }
    c.eax = 0u;  // 005EC2AB xor eax, eax
loc_005EC2AD:
    c.eax = R32(c.eax);  // 005EC2AD mov eax, [eax]
    Push(c, 0xDE7C9214u);  // 005EC2AF push 0xDE7C9214
    Push(c, c.eax);  // 005EC2B4 push eax
    CallAt(c, R32(0x922188u), 0x005EC2BB);  // 005EC2B5 call [0x00922188]
    c.ebp = R32(c.esp + 0xD8u);  // 005EC2BB mov ebp, [esp+0xD8]
    c.edi = R32(c.esp + 0xD4u);  // 005EC2C2 mov edi, [esp+0xD4]
    c.eax = 0xEE178CEAu;  // 005EC2C9 mov eax, 0xEE178CEA
    W32(c.esp + 0x34u, 0x69888A9Fu);  // 005EC2CE mov dword ptr [esp+0x34], 0x69888A9F
    W32(c.esp + 0x30u, c.eax);  // 005EC2D6 mov [esp+0x30], eax
    W32(c.esp + 0x2Cu, 0x698F3D5Fu);  // 005EC2DA mov dword ptr [esp+0x2C], 0x698F3D5F
    W32(c.esp + 0x38u, c.eax);  // 005EC2E2 mov [esp+0x38], eax
loc_005EC2E6:
    c.ecx = R32(0x921EBCu);  // 005EC2E6 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EC2EC add esp, 0x08
    c.edx = c.esp + 0x28u;  // 005EC2EF lea edx, [esp+0x28]
    Push(c, c.edx);  // 005EC2F3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 005EC2F4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005EC2FF);  // 005EC2FA call 0x004641E0
    c.ebx = c.eax;  // 005EC2FF mov ebx, eax
    c.eax = c.esp + 0x2Cu;  // 005EC301 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005EC305 push eax
    c.ecx = c.esp + 0x20u;  // 005EC306 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005EC30A push ecx
    c.ecx = c.ebx;  // 005EC30B mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x005EC312);  // 005EC30D call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 005EC312 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005EC315 mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 005EC31B jnz 0x005EC347
        c.edx = c.esp + 0x3Cu;  // 005EC31D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 005EC321 push edx
        c.eax = c.esp + 0x80u;  // 005EC322 lea eax, [esp+0x80]
        Push(c, c.eax);  // 005EC329 push eax
        c.ecx = c.ebx;  // 005EC32A mov ecx, ebx
        W32(c.esp + 0x44u, 0x69888A9Fu);  // 005EC32C mov dword ptr [esp+0x44], 0x69888A9F
        W32(c.esp + 0x48u, 0x0u);  // 005EC334 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x004608A0, 0x005EC341);  // 005EC33C call 0x004608A0
        c.eax = R32(c.eax);  // 005EC341 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 005EC343 mov [esp+0x1C], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 005EC347 mov ebx, [eax+0x0C]
    c.ecx = c.esp + 0x9Cu;  // 005EC34A lea ecx, [esp+0x9C]
    Push(c, c.edi);  // 005EC351 push edi
    Push(c, c.ecx);  // 005EC352 push ecx
    CallAt(c, R32(0x922BA0u), 0x005EC359);  // 005EC353 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005EC359 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 005EC35B mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 005EC35F mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 005EC362 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 005EC366 mov edx, [eax+0x08]
    c.eax = c.esp + 0x8Cu;  // 005EC369 lea eax, [esp+0x8C]
    Push(c, c.edi);  // 005EC370 push edi
    Push(c, c.eax);  // 005EC371 push eax
    W32(c.esp + 0x74u, c.edx);  // 005EC372 mov [esp+0x74], edx
    CallAt(c, R32(0x922B20u), 0x005EC37C);  // 005EC376 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005EC37C mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 005EC37E mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 005EC382 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 005EC385 push ebx
    W32(c.esp + 0x80u, c.edx);  // 005EC386 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 005EC38D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 005EC390 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 005EC394 push ecx
    c.edx = c.esp + 0x80u;  // 005EC395 lea edx, [esp+0x80]
    Push(c, c.edx);  // 005EC39C push edx
    Push(c, 0x54E3B2B6u);  // 005EC39D push 0x54E3B2B6
    Push(c, c.esi);  // 005EC3A2 push esi
    W32(c.esp + 0x94u, c.eax);  // 005EC3A3 mov [esp+0x94], eax
    CallAt(c, R32(0x9224C0u), 0x005EC3B0);  // 005EC3AA call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005EC3B0 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005EC3B3 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EC3B8 push eax
    Push(c, c.ecx);  // 005EC3B9 push ecx
    c.eax = c.esp;  // 005EC3BA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC3BC mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC3C0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005EC3C7);  // 005EC3C2 call 0x0011E570
    c.ecx = R32(0x921EBCu);  // 005EC3C7 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005EC3CD add esp, 0x08
    c.eax = c.esp + 0x30u;  // 005EC3D0 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005EC3D4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC3D5 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005EC3E0);  // 005EC3DB call 0x004641E0
    c.ecx = c.esp + 0x24u;  // 005EC3E0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005EC3E4 push ecx
    c.ebx = c.eax;  // 005EC3E5 mov ebx, eax
    c.edx = c.esp + 0x1Cu;  // 005EC3E7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EC3EB push edx
    c.ecx = c.ebx;  // 005EC3EC mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x005EC3F3);  // 005EC3EE call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 005EC3F3 mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0x18u);  // 005EC3F6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 005EC3FC jnz 0x005EC425
        c.eax = c.esp + 0x34u;  // 005EC3FE lea eax, [esp+0x34]
        Push(c, c.eax);  // 005EC402 push eax
        c.ecx = c.esp + 0x78u;  // 005EC403 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 005EC407 push ecx
        c.ecx = c.ebx;  // 005EC408 mov ecx, ebx
        W32(c.esp + 0x3Cu, 0x698F3D5Fu);  // 005EC40A mov dword ptr [esp+0x3C], 0x698F3D5F
        W32(c.esp + 0x40u, 0x0u);  // 005EC412 mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x004608A0, 0x005EC41F);  // 005EC41A call 0x004608A0
        c.eax = R32(c.eax);  // 005EC41F mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 005EC421 mov [esp+0x18], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 005EC425 mov ebx, [eax+0x0C]
    c.edx = c.esp + 0x90u;  // 005EC428 lea edx, [esp+0x90]
    Push(c, c.edi);  // 005EC42F push edi
    Push(c, c.edx);  // 005EC430 push edx
    CallAt(c, R32(0x922BA0u), 0x005EC437);  // 005EC431 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005EC437 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 005EC439 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005EC43D mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 005EC440 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 005EC444 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xB0u;  // 005EC447 lea ecx, [esp+0xB0]
    Push(c, c.edi);  // 005EC44E push edi
    Push(c, c.ecx);  // 005EC44F push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EC450 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x005EC45A);  // 005EC454 call [0x00922B20]
    c.edx = R32(c.eax);  // 005EC45A mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 005EC45C mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 005EC460 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 005EC463 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 005EC467 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 005EC46A push ebx
    c.eax = c.esp + 0x58u;  // 005EC46B lea eax, [esp+0x58]
    Push(c, c.eax);  // 005EC46F push eax
    c.ecx = c.esp + 0x68u;  // 005EC470 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005EC474 push ecx
    Push(c, 0x54E3B2B6u);  // 005EC475 push 0x54E3B2B6
    Push(c, c.esi);  // 005EC47A push esi
    W32(c.esp + 0x7Cu, c.edx);  // 005EC47B mov [esp+0x7C], edx
    CallAt(c, R32(0x9224C0u), 0x005EC485);  // 005EC47F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005EC485 add esp, 0x24
    Push(c, 0x82C09Cu);  // 005EC488 push 0x82C09C
    Push(c, c.ecx);  // 005EC48D push ecx
    c.eax = c.esp;  // 005EC48E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC490 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC494 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005EC49B);  // 005EC496 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005EC49B add esp, 0x08
    Push(c, 0x809370u);  // 005EC49E push 0x809370
    c.ecx = c.esp + 0x14u;  // 005EC4A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EC4AC);  // 005EC4A7 call 0x0011EB50
    Push(c, 0x0u);  // 005EC4AC push 0x00
    Push(c, 0x0u);  // 005EC4AE push 0x00
    Push(c, 0x0u);  // 005EC4B0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005EC4B2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EC4B6 push edx
    Push(c, c.ebp);  // 005EC4B7 push ebp
    W32(c.esp + 0xD0u, 0x0u);  // 005EC4B8 mov dword ptr [esp+0xD0], 0x00
    CallAt(c, R32(0x9221DCu), 0x005EC4C9);  // 005EC4C3 call [0x009221DC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005EC4C9 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005EC4CC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005EC4CF lea ecx, [esp+0x10]
    W32(c.esp + 0xBCu, c.ebx);  // 005EC4D3 mov [esp+0xBC], ebx
    CallAt(c, 0x0011D640, 0x005EC4DF);  // 005EC4DA call 0x0011D640
    Push(c, 0x80CFA8u);  // 005EC4DF push 0x80CFA8
    c.ecx = c.esp + 0x18u;  // 005EC4E4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005EC4ED);  // 005EC4E8 call 0x0011EB50
    Push(c, 0x0u);  // 005EC4ED push 0x00
    Push(c, 0x0u);  // 005EC4EF push 0x00
    Push(c, 0x0u);  // 005EC4F1 push 0x00
    c.eax = c.esp + 0x20u;  // 005EC4F3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005EC4F7 push eax
    Push(c, c.ebp);  // 005EC4F8 push ebp
    W32(c.esp + 0xD0u, 0x1u);  // 005EC4F9 mov dword ptr [esp+0xD0], 0x01
    CallAt(c, R32(0x9221DCu), 0x005EC50A);  // 005EC504 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005EC50A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005EC50D lea ecx, [esp+0x14]
    W32(c.esp + 0xBCu, c.ebx);  // 005EC511 mov [esp+0xBC], ebx
    CallAt(c, 0x0011D640, 0x005EC51D);  // 005EC518 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005EC51D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005EC522 push eax
    Push(c, c.ecx);  // 005EC523 push ecx
    c.eax = c.esp;  // 005EC524 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005EC526 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005EC52A mov [eax], esi
    CallAt(c, 0x0011E570, 0x005EC531);  // 005EC52C call 0x0011E570
    goto loc_005EC2E6;  // 005EC531 jmp 0x005EC2E6
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BF920) { decomp::BroLvl_gela_ExitBeachCleanup_WaitFrames_5BF920(ctx); }
DECOMP_FUNC(005C14E0) { decomp::BroLvl_gela_Wait_5C14E0(ctx); }
DECOMP_FUNC(005C985D) { decomp::BroLvl_gela_Event1FuelDock_WaitLoop_5C985D(ctx); }
DECOMP_FUNC(005CB570) { decomp::BroLvl_gela_Event2DevTeam_WaitNotifyLoop_5CB570(ctx); }
DECOMP_FUNC(005CD7B0) { decomp::BroLvl_gela_Event3TrenchD_RunOnLoop_5CD7B0(ctx); }
DECOMP_FUNC(005D1940) { decomp::BroLvl_gela_Wait_5D1940(ctx); }
DECOMP_FUNC(005D26E0) { decomp::BroLvl_gela_Event9ThirdBalcony_WaitNotifyLoop_5D26E0(ctx); }
DECOMP_FUNC(005D5F20) { decomp::BroLvl_gela_KickDoor_WaitFrames_5D5F20(ctx); }
DECOMP_FUNC(005D96E0) { decomp::BroLvl_gela_Event3BunkerAPosCheck_WaitFrames_5D96E0(ctx); }
DECOMP_FUNC(005DA550) { decomp::BroLvl_gela_Event3BunkerBDeadEnd_WaitLoop_5DA550(ctx); }
DECOMP_FUNC(005DE1C0) { decomp::BroLvl_gela_CheckpointBunkerDeadEnd_WaitFrames_5DE1C0(ctx); }
DECOMP_FUNC(005DFE30) { decomp::BroLvl_gela_Event3PillboxC_RunOnLoop_5DFE30(ctx); }
DECOMP_FUNC(005E0120) { decomp::BroLvl_gela_Event3BunkerBMg_WaitTill_5E0120(ctx); }
DECOMP_FUNC(005E05E0) { decomp::BroLvl_gela_Event5Start_RunOn_5E05E0(ctx); }
DECOMP_FUNC(005E0880) { decomp::BroLvl_gela_Event6Gate_Wait_5E0880(ctx); }
DECOMP_FUNC(005E0B20) { decomp::BroLvl_gela_Event10CellarExit_WaitLoop_5E0B20(ctx); }
DECOMP_FUNC(005E0DD0) { decomp::BroLvl_gela_Event10CellarExit_WaitTill_5E0DD0(ctx); }
DECOMP_FUNC(005E10B0) { decomp::BroLvl_gela_Event11Wave3Infantry_WaitLoop_5E10B0(ctx); }
DECOMP_FUNC(005E1AC0) { decomp::BroLvl_gela_Event11TankBomb_Wait_5E1AC0(ctx); }
DECOMP_FUNC(005EBF40) { decomp::BroLvl_gela_WaitTillLoop_5EBF40(ctx); }
DECOMP_FUNC(005F4000) { decomp::BroLvl_gela_Event8EncounterA_WaitTill_5F4000(ctx); }
DECOMP_FUNC(005F66F0) { decomp::BroLvl_gela_WaitFrames_5F66F0(ctx); }
DECOMP_FUNC(005F83E0) { decomp::BroLvl_gela_Event3PillboxB_RunOn_5F83E0(ctx); }
DECOMP_FUNC(005EC240) { decomp::BroLvl_gela_WaitTillLoop_5EC240(ctx); }
