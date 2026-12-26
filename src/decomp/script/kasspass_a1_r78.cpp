// script / KASSPASS mission section, agent 1 round 78: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_ObjectivesDestroyTanksFoxholes_Wait_4EB3C0 (004EB3C0): the texts activate destroy tanks objective, destroy tanks with halftrack objective complete, activate get to foxholes objective, get to foxholes complete, get to foxholes 2 complete, activate meet tank commander objective; calls Scr_HashName, Scr_Wait; the script interface's 0x9221A4
void BroLvl_kasserine_pass_ObjectivesDestroyTanksFoxholes_Wait_4EB3C0(X86Context& c) {
    Push(c, c.ecx);  // 004EB3C0 push ecx
    c.eax = R32(0x921DBCu);  // 004EB3C1 mov eax, [0x00921DBC]
    Push(c, c.esi);  // 004EB3C6 push esi
    W32(c.eax + 0x930u, 0x0u);  // 004EB3C7 mov dword ptr [eax+0x930], 0x00
    c.esi = R32(0x921DBCu);  // 004EB3D1 mov esi, [0x00921DBC]
    c.ecx = c.esp + 0x4u;  // 004EB3D7 lea ecx, [esp+0x04]
    Push(c, 0x7FF8CCu);  // 004EB3DB push 0x7FF8CC
    Push(c, c.ecx);  // 004EB3E0 push ecx
    c.esi = c.esi + 0x4u;  // 004EB3E1 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004EB3E9);  // 004EB3E4 call 0x0011D890
    c.edx = R32(c.eax);  // 004EB3E9 mov edx, [eax]
    c.eax = R32(c.esi);  // 004EB3EB mov eax, [esi]
    Push(c, c.edx);  // 004EB3ED push edx
    Push(c, c.eax);  // 004EB3EE push eax
    CallAt(c, R32(0x9221A4u), 0x004EB3F5);  // 004EB3EF call [0x009221A4]
    Push(c, 0x0u);  // 004EB3F5 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB3FC);  // 004EB3F7 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB3FC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB401 add esp, 0x14
    if (c.eax != 0) {  // 004EB406 jz 0x004EB40D
        c.eax = c.eax + 0x4u;  // 004EB408 add eax, 0x04
        goto loc_004EB40F;  // 004EB40B jmp 0x004EB40F
    }
    c.eax = 0u;  // 004EB40D xor eax, eax
loc_004EB40F:
    c.ecx = R32(c.eax);  // 004EB40F mov ecx, [eax]
    Push(c, 0x342781BDu);  // 004EB411 push 0x342781BD
    Push(c, c.ecx);  // 004EB416 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB41D);  // 004EB417 call [0x009221A4]
    Push(c, 0x0u);  // 004EB41D push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB424);  // 004EB41F call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB424 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB429 add esp, 0x0C
    if (c.eax != 0) {  // 004EB42E jz 0x004EB435
        c.esi = c.eax + 0x4u;  // 004EB430 lea esi, [eax+0x04]
        goto loc_004EB437;  // 004EB433 jmp 0x004EB437
    }
    c.esi = 0u;  // 004EB435 xor esi, esi
loc_004EB437:
    c.edx = c.esp + 0x4u;  // 004EB437 lea edx, [esp+0x04]
    Push(c, 0x7FF89Cu);  // 004EB43B push 0x7FF89C
    Push(c, c.edx);  // 004EB440 push edx
    CallAt(c, 0x0011D890, 0x004EB446);  // 004EB441 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB446 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB448 mov ecx, [esi]
    Push(c, c.eax);  // 004EB44A push eax
    Push(c, c.ecx);  // 004EB44B push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB452);  // 004EB44C call [0x009221A4]
    Push(c, 0x0u);  // 004EB452 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB459);  // 004EB454 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB459 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB45E add esp, 0x14
    if (c.eax != 0) {  // 004EB463 jz 0x004EB46A
        c.esi = c.eax + 0x4u;  // 004EB465 lea esi, [eax+0x04]
        goto loc_004EB46C;  // 004EB468 jmp 0x004EB46C
    }
    c.esi = 0u;  // 004EB46A xor esi, esi
loc_004EB46C:
    c.edx = c.esp + 0x4u;  // 004EB46C lea edx, [esp+0x04]
    Push(c, 0x7FF878u);  // 004EB470 push 0x7FF878
    Push(c, c.edx);  // 004EB475 push edx
    CallAt(c, 0x0011D890, 0x004EB47B);  // 004EB476 call 0x0011D890
    c.eax = R32(c.eax);  // 004EB47B mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB47D mov ecx, [esi]
    Push(c, c.eax);  // 004EB47F push eax
    Push(c, c.ecx);  // 004EB480 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB487);  // 004EB481 call [0x009221A4]
    Push(c, 0x0u);  // 004EB487 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB48E);  // 004EB489 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB48E mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB493 add esp, 0x14
    if (c.eax != 0) {  // 004EB498 jz 0x004EB49F
        c.esi = c.eax + 0x4u;  // 004EB49A lea esi, [eax+0x04]
        goto loc_004EB4A1;  // 004EB49D jmp 0x004EB4A1
    }
    c.esi = 0u;  // 004EB49F xor esi, esi
loc_004EB4A1:
    c.edx = c.esp + 0x4u;  // 004EB4A1 lea edx, [esp+0x04]
    Push(c, 0x7FF85Cu);  // 004EB4A5 push 0x7FF85C
    Push(c, c.edx);  // 004EB4AA push edx
    CallAt(c, 0x0011D890, 0x004EB4B0);  // 004EB4AB call 0x0011D890
    c.eax = R32(c.eax);  // 004EB4B0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EB4B2 mov ecx, [esi]
    Push(c, c.eax);  // 004EB4B4 push eax
    Push(c, c.ecx);  // 004EB4B5 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EB4BC);  // 004EB4B6 call [0x009221A4]
    Push(c, 0x0u);  // 004EB4BC push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB4C3);  // 004EB4BE call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB4C3 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB4C8 add esp, 0x14
    if (c.eax != 0) {  // 004EB4CD jz 0x004EB4D4
        c.eax = c.eax + 0x4u;  // 004EB4CF add eax, 0x04
        goto loc_004EB4D6;  // 004EB4D2 jmp 0x004EB4D6
    }
    c.eax = 0u;  // 004EB4D4 xor eax, eax
loc_004EB4D6:
    c.edx = R32(c.eax);  // 004EB4D6 mov edx, [eax]
    Push(c, 0xDFBABEE1u);  // 004EB4D8 push 0xDFBABEE1
    Push(c, c.edx);  // 004EB4DD push edx
    CallAt(c, R32(0x9221A4u), 0x004EB4E4);  // 004EB4DE call [0x009221A4]
    Push(c, 0x0u);  // 004EB4E4 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB4EB);  // 004EB4E6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB4EB mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EB4F0 add esp, 0x0C
    if (c.eax != 0) {  // 004EB4F5 jz 0x004EB4FC
        c.esi = c.eax + 0x4u;  // 004EB4F7 lea esi, [eax+0x04]
        goto loc_004EB4FE;  // 004EB4FA jmp 0x004EB4FE
    }
    c.esi = 0u;  // 004EB4FC xor esi, esi
loc_004EB4FE:
    c.eax = c.esp + 0x4u;  // 004EB4FE lea eax, [esp+0x04]
    Push(c, 0x7FF840u);  // 004EB502 push 0x7FF840
    Push(c, c.eax);  // 004EB507 push eax
    CallAt(c, 0x0011D890, 0x004EB50D);  // 004EB508 call 0x0011D890
    c.ecx = R32(c.eax);  // 004EB50D mov ecx, [eax]
    c.edx = R32(c.esi);  // 004EB50F mov edx, [esi]
    Push(c, c.ecx);  // 004EB511 push ecx
    Push(c, c.edx);  // 004EB512 push edx
    CallAt(c, R32(0x9221A4u), 0x004EB519);  // 004EB513 call [0x009221A4]
    Push(c, 0x0u);  // 004EB519 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EB520);  // 004EB51B call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EB520 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EB525 add esp, 0x14
    if (c.eax != 0) {  // 004EB52A jz 0x004EB531
        c.esi = c.eax + 0x4u;  // 004EB52C lea esi, [eax+0x04]
        goto loc_004EB533;  // 004EB52F jmp 0x004EB533
    }
    c.esi = 0u;  // 004EB531 xor esi, esi
loc_004EB533:
    c.eax = c.esp + 0x4u;  // 004EB533 lea eax, [esp+0x04]
    Push(c, 0x7FF818u);  // 004EB537 push 0x7FF818
    Push(c, c.eax);  // 004EB53C push eax
    CallAt(c, 0x0011D890, 0x004EB542);  // 004EB53D call 0x0011D890
    c.ecx = R32(c.eax);  // 004EB542 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004EB544 mov edx, [esi]
    Push(c, c.ecx);  // 004EB546 push ecx
    Push(c, c.edx);  // 004EB547 push edx
    CallAt(c, R32(0x9221A4u), 0x004EB54E);  // 004EB548 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004EB54E add esp, 0x10
    c.esi = Pop(c);  // 004EB551 pop esi
    c.ecx = Pop(c);  // 004EB552 pop ecx
    return Ret(c);  // 004EB553 ret
}

// BroLvl_kasserine_pass_ObjectivesMeetCommander_Wait_4EEB40 (004EEB40): the texts activate meet tank commander objective, meet tank commander objective complete, activate follow denley to engineers objective, follow denley to engineers objective complete; calls BroLvl_kasserine_pass_Wait_4EEAD0, Scr_Wait, Scr_HashName; the script interface's 0x9221A4
void BroLvl_kasserine_pass_ObjectivesMeetCommander_Wait_4EEB40(X86Context& c) {
    Push(c, c.esi);  // 004EEB40 push esi
    Push(c, c.ecx);  // 004EEB41 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004EEB42 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004EEB46 mov eax, esp
    W32(c.eax, c.ecx);  // 004EEB48 mov [eax], ecx
    CallAt(c, 0x004EEAD0, 0x004EEB4F);  // 004EEB4A call 0x004EEAD0
    Push(c, 0x0u);  // 004EEB4F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEB56);  // 004EEB51 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEB56 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004EEB5B add esp, 0x08
    if (c.eax != 0) {  // 004EEB60 jz 0x004EEB67
        c.eax = c.eax + 0x4u;  // 004EEB62 add eax, 0x04
        goto loc_004EEB69;  // 004EEB65 jmp 0x004EEB69
    }
    c.eax = 0u;  // 004EEB67 xor eax, eax
loc_004EEB69:
    c.edx = R32(c.eax);  // 004EEB69 mov edx, [eax]
    Push(c, 0x8B89C996u);  // 004EEB6B push 0x8B89C996
    Push(c, c.edx);  // 004EEB70 push edx
    CallAt(c, R32(0x9221A4u), 0x004EEB77);  // 004EEB71 call [0x009221A4]
    Push(c, 0x0u);  // 004EEB77 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEB7E);  // 004EEB79 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEB7E mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EEB83 add esp, 0x0C
    if (c.eax != 0) {  // 004EEB88 jz 0x004EEB8F
        c.eax = c.eax + 0x4u;  // 004EEB8A add eax, 0x04
        goto loc_004EEB91;  // 004EEB8D jmp 0x004EEB91
    }
    c.eax = 0u;  // 004EEB8F xor eax, eax
loc_004EEB91:
    c.eax = R32(c.eax);  // 004EEB91 mov eax, [eax]
    Push(c, 0xDFBABEE1u);  // 004EEB93 push 0xDFBABEE1
    Push(c, c.eax);  // 004EEB98 push eax
    CallAt(c, R32(0x9221A4u), 0x004EEB9F);  // 004EEB99 call [0x009221A4]
    Push(c, 0x0u);  // 004EEB9F push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEBA6);  // 004EEBA1 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEBA6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EEBAB add esp, 0x0C
    if (c.eax != 0) {  // 004EEBB0 jz 0x004EEBB7
        c.eax = c.eax + 0x4u;  // 004EEBB2 add eax, 0x04
        goto loc_004EEBB9;  // 004EEBB5 jmp 0x004EEBB9
    }
    c.eax = 0u;  // 004EEBB7 xor eax, eax
loc_004EEBB9:
    c.ecx = R32(c.eax);  // 004EEBB9 mov ecx, [eax]
    Push(c, 0x8B890996u);  // 004EEBBB push 0x8B890996
    Push(c, c.ecx);  // 004EEBC0 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEBC7);  // 004EEBC1 call [0x009221A4]
    Push(c, 0x0u);  // 004EEBC7 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEBCE);  // 004EEBC9 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEBCE mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 004EEBD3 add esp, 0x0C
    if (c.eax != 0) {  // 004EEBD8 jz 0x004EEBDF
        c.esi = c.eax + 0x4u;  // 004EEBDA lea esi, [eax+0x04]
        goto loc_004EEBE1;  // 004EEBDD jmp 0x004EEBE1
    }
    c.esi = 0u;  // 004EEBDF xor esi, esi
loc_004EEBE1:
    c.edx = c.esp + 0x8u;  // 004EEBE1 lea edx, [esp+0x08]
    Push(c, 0x7FF818u);  // 004EEBE5 push 0x7FF818
    Push(c, c.edx);  // 004EEBEA push edx
    CallAt(c, 0x0011D890, 0x004EEBF0);  // 004EEBEB call 0x0011D890
    c.eax = R32(c.eax);  // 004EEBF0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EEBF2 mov ecx, [esi]
    Push(c, c.eax);  // 004EEBF4 push eax
    Push(c, c.ecx);  // 004EEBF5 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEBFC);  // 004EEBF6 call [0x009221A4]
    Push(c, 0x0u);  // 004EEBFC push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEC03);  // 004EEBFE call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEC03 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EEC08 add esp, 0x14
    if (c.eax != 0) {  // 004EEC0D jz 0x004EEC14
        c.esi = c.eax + 0x4u;  // 004EEC0F lea esi, [eax+0x04]
        goto loc_004EEC16;  // 004EEC12 jmp 0x004EEC16
    }
    c.esi = 0u;  // 004EEC14 xor esi, esi
loc_004EEC16:
    c.edx = c.esp + 0x8u;  // 004EEC16 lea edx, [esp+0x08]
    Push(c, 0x7FF950u);  // 004EEC1A push 0x7FF950
    Push(c, c.edx);  // 004EEC1F push edx
    CallAt(c, 0x0011D890, 0x004EEC25);  // 004EEC20 call 0x0011D890
    c.eax = R32(c.eax);  // 004EEC25 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EEC27 mov ecx, [esi]
    Push(c, c.eax);  // 004EEC29 push eax
    Push(c, c.ecx);  // 004EEC2A push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEC31);  // 004EEC2B call [0x009221A4]
    Push(c, 0x0u);  // 004EEC31 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEC38);  // 004EEC33 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEC38 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EEC3D add esp, 0x14
    if (c.eax != 0) {  // 004EEC42 jz 0x004EEC49
        c.esi = c.eax + 0x4u;  // 004EEC44 lea esi, [eax+0x04]
        goto loc_004EEC4B;  // 004EEC47 jmp 0x004EEC4B
    }
    c.esi = 0u;  // 004EEC49 xor esi, esi
loc_004EEC4B:
    c.edx = c.esp + 0x8u;  // 004EEC4B lea edx, [esp+0x08]
    Push(c, 0x7FF920u);  // 004EEC4F push 0x7FF920
    Push(c, c.edx);  // 004EEC54 push edx
    CallAt(c, 0x0011D890, 0x004EEC5A);  // 004EEC55 call 0x0011D890
    c.eax = R32(c.eax);  // 004EEC5A mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EEC5C mov ecx, [esi]
    Push(c, c.eax);  // 004EEC5E push eax
    Push(c, c.ecx);  // 004EEC5F push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEC66);  // 004EEC60 call [0x009221A4]
    Push(c, 0x0u);  // 004EEC66 push 0x00
    CallAt(c, 0x0011E4F0, 0x004EEC6D);  // 004EEC68 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004EEC6D mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004EEC72 add esp, 0x14
    if (c.eax != 0) {  // 004EEC77 jz 0x004EEC7E
        c.esi = c.eax + 0x4u;  // 004EEC79 lea esi, [eax+0x04]
        goto loc_004EEC80;  // 004EEC7C jmp 0x004EEC80
    }
    c.esi = 0u;  // 004EEC7E xor esi, esi
loc_004EEC80:
    c.edx = c.esp + 0x8u;  // 004EEC80 lea edx, [esp+0x08]
    Push(c, 0x7FF8F0u);  // 004EEC84 push 0x7FF8F0
    Push(c, c.edx);  // 004EEC89 push edx
    CallAt(c, 0x0011D890, 0x004EEC8F);  // 004EEC8A call 0x0011D890
    c.eax = R32(c.eax);  // 004EEC8F mov eax, [eax]
    c.ecx = R32(c.esi);  // 004EEC91 mov ecx, [esi]
    Push(c, c.eax);  // 004EEC93 push eax
    Push(c, c.ecx);  // 004EEC94 push ecx
    CallAt(c, R32(0x9221A4u), 0x004EEC9B);  // 004EEC95 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004EEC9B add esp, 0x10
    c.esi = Pop(c);  // 004EEC9E pop esi
    return Ret(c);  // 004EEC9F ret
}

// BroLvl_kasserine_pass_WaitNotifyLoop_4FF970 (004FF970): the texts trigger, axis; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x922530, 0x9223D0, 0x922220, 0x922210, 0x922D74; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitNotifyLoop_4FF970(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FF970 push 0xFFFFFFFF
    Push(c, 0x34707Au);  // 004FF972 push 0x34707A
    c.eax = R32(c.fs_base);  // 004FF977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF97D push eax
    W32(c.fs_base, c.esp);  // 004FF97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004FF985 sub esp, 0x14
    Push(c, c.ebx);  // 004FF988 push ebx
    Push(c, c.ebp);  // 004FF989 push ebp
    Push(c, c.esi);  // 004FF98A push esi
    c.esi = R32(c.esp + 0x30u);  // 004FF98B mov esi, [esp+0x30]
    Push(c, c.edi);  // 004FF98F push edi
    Push(c, 0x83AA58u);  // 004FF990 push 0x83AA58
    Push(c, c.ecx);  // 004FF995 push ecx
    c.eax = c.esp;  // 004FF996 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004FF998 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004FF99C mov [eax], esi
    CallAt(c, 0x0011E750, 0x004FF9A3);  // 004FF99E call 0x0011E750
    c.ebx = 0u;  // 004FF9A3 xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004FF9A5 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 004FF9A9 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 004FF9AD mov [esp+0x28], ebx
    c.eax = R32(0x921DD0u);  // 004FF9B1 mov eax, [0x00921DD0]
    Push(c, c.esi);  // 004FF9B6 push esi
    Push(c, c.eax);  // 004FF9B7 push eax
    W32(c.esp + 0x3Cu, c.ebx);  // 004FF9B8 mov [esp+0x3C], ebx
    CallAt(c, R32(0x922530u), 0x004FF9C2);  // 004FF9BC call [0x00922530]
    c.esp = c.esp + 0x10u;  // 004FF9C2 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_004FFB01;  // 004FF9C7 jz 0x004FFB01
    c.ecx = c.ecx;  // 004FF9CD lea ecx, [ecx]
loc_004FF9D0:
    Push(c, 0x83208Cu);  // 004FF9D0 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 004FF9D5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FF9DE);  // 004FF9D9 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004FF9DE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004FF9E2 push ecx
    c.edx = c.esp + 0x1Cu;  // 004FF9E3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004FF9E7 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004FF9E8 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9223D0u), 0x004FF9F3);  // 004FF9ED call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 004FF9F3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004FF9F6 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004FF9FA mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004FFA03);  // 004FF9FE call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 004FFA03 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004FFA07 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004FFA0B setnle al
    if (c.eax == c.ebx) goto loc_004FFADF;  // 004FFA10 jz 0x004FFADF
    c.edi = 0u;  // 004FFA16 xor edi, edi
    c.esi = 0x1u;  // 004FFA18 mov esi, 0x01
    c.ecx = c.ecx;  // 004FFA1D lea ecx, [ecx]
loc_004FFA20:
    c.ebp = c.esi - 0x1u;  // 004FFA20 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004FFA25 jnb 0x004FFA2F
        c.eax = R32(c.esp + 0x18u);  // 004FFA27 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004FFA2B add eax, edi
        goto loc_004FFA44;  // 004FFA2D jmp 0x004FFA44
    }
    c.ecx = c.esi + 0x3u;  // 004FFA2F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004FFA32 push ecx
    Push(c, c.esi);  // 004FFA33 push esi
    c.ecx = c.esp + 0x20u;  // 004FFA34 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004FFA3D);  // 004FFA38 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004FFA3D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004FFA41 lea eax, [edi+edx*1]
loc_004FFA44:
    c.eax = R32(c.eax);  // 004FFA44 mov eax, [eax]
    Push(c, c.eax);  // 004FFA46 push eax
    CallAt(c, R32(0x922220u), 0x004FFA4D);  // 004FFA47 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 004FFA4D add esp, 0x04
    if (c.eax == 0) goto loc_004FFAC1;  // 004FFA52 jz 0x004FFAC1
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004FFA58 jnb 0x004FFA62
        c.eax = R32(c.esp + 0x18u);  // 004FFA5A mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004FFA5E add eax, edi
        goto loc_004FFA77;  // 004FFA60 jmp 0x004FFA77
    }
    c.ecx = c.esi + 0x3u;  // 004FFA62 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004FFA65 push ecx
    Push(c, c.esi);  // 004FFA66 push esi
    c.ecx = c.esp + 0x20u;  // 004FFA67 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004FFA70);  // 004FFA6B call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004FFA70 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004FFA74 lea eax, [edi+edx*1]
loc_004FFA77:
    c.eax = R32(c.eax);  // 004FFA77 mov eax, [eax]
    Push(c, c.eax);  // 004FFA79 push eax
    CallAt(c, R32(0x922210u), 0x004FFA80);  // 004FFA7A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004FFA80 add esp, 0x04
    if (c.eax == 0) goto loc_004FFAC1;  // 004FFA85 jz 0x004FFAC1
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004FFA8B jnb 0x004FFA95
        c.eax = R32(c.esp + 0x18u);  // 004FFA8D mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004FFA91 add eax, edi
        goto loc_004FFAAA;  // 004FFA93 jmp 0x004FFAAA
    }
    c.ecx = c.esi + 0x3u;  // 004FFA95 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004FFA98 push ecx
    Push(c, c.esi);  // 004FFA99 push esi
    c.ecx = c.esp + 0x20u;  // 004FFA9A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004FFAA3);  // 004FFA9E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004FFAA3 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004FFAA7 lea eax, [edi+edx*1]
loc_004FFAAA:
    c.edx = R32(0x921DD0u);  // 004FFAAA mov edx, [0x00921DD0]
    Push(c, c.ecx);  // 004FFAB0 push ecx
    c.ecx = c.esp;  // 004FFAB1 mov ecx, esp
    W32(c.ecx, c.edx);  // 004FFAB3 mov [ecx], edx
    c.eax = R32(c.eax);  // 004FFAB5 mov eax, [eax]
    Push(c, c.eax);  // 004FFAB7 push eax
    CallAt(c, R32(0x922D74u), 0x004FFABE);  // 004FFAB8 call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 004FFABE add esp, 0x08
loc_004FFAC1:
    c.ecx = R32(c.esp + 0x20u);  // 004FFAC1 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 004FFAC5 inc esi
    c.eax = 0u;  // 004FFAC6 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004FFAC8 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004FFACB lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004FFAD0 setl al
    if (c.eax != c.ebx) goto loc_004FFA20;  // 004FFAD5 jnz 0x004FFA20
    c.esi = R32(c.esp + 0x34u);  // 004FFADB mov esi, [esp+0x34]
loc_004FFADF:
    Push(c, 0x3F000000u);  // 004FFADF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004FFAE9);  // 004FFAE4 call 0x0011E4F0
    c.eax = R32(0x921DD0u);  // 004FFAE9 mov eax, [0x00921DD0]
    Push(c, c.esi);  // 004FFAEE push esi
    Push(c, c.eax);  // 004FFAEF push eax
    CallAt(c, R32(0x922530u), 0x004FFAF6);  // 004FFAF0 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 004FFAF6 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_004FF9D0;  // 004FFAFB jnz 0x004FF9D0
loc_004FFB01:
    c.eax = R32(c.esp + 0x18u);  // 004FFB01 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004FFB07 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 004FFB0F jz 0x004FFB1A
        Push(c, c.eax);  // 004FFB11 push eax
        CallAt(c, 0x002F5E10, 0x004FFB17);  // 004FFB12 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FFB17 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 004FFB1A mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004FFB1E pop edi
    c.esi = Pop(c);  // 004FFB1F pop esi
    c.ebp = Pop(c);  // 004FFB20 pop ebp
    W32(c.fs_base, c.ecx);  // 004FFB21 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FFB28 pop ebx
    c.esp = c.esp + 0x20u;  // 004FFB29 add esp, 0x20
    return Ret(c);  // 004FFB2C ret
}

// BroLvl_kasserine_pass_RunOn_500042 (00500042): a piece of FUN_00500000 (+0x42); the texts script_origin; calls FUN_004f95e0, ScriptString_FromText, ScriptString_Release; the script interface's 0x922BA0, 0x922290, 0x922B20, 0x9222F0, 0x9228CC
void BroLvl_kasserine_pass_RunOn_500042(X86Context& c) {
    Push(c, c.eax);  // 00500042 push eax
    c.esi = R32(c.esp + 0x80u);  // 00500043 mov esi, [esp+0x80]
    Push(c, c.ecx);  // 0050004A push ecx
    c.eax = c.esp;  // 0050004B mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050004D mov byte ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 00500050 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.esp);  // 00500058 mov [esp+0x10], esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0050005C movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00500062 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00500066 push ecx
    Push(c, c.ecx);  // 00500067 push ecx
    c.eax = c.esp;  // 00500068 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0050006A mov byte ptr [eax], 0x00
    W32(c.esp + 0x18u, c.esp);  // 0050006D mov [esp+0x18], esp
    Push(c, c.ecx);  // 00500071 push ecx
    c.eax = c.esp;  // 00500072 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00500074 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x1u));  // 00500078 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0050007B push ecx
    c.eax = c.esp;  // 0050007C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0050007E mov [esp+0x20], esp
    Push(c, c.ecx);  // 00500082 push ecx
    W32(c.eax, c.edx);  // 00500083 mov [eax], edx
    c.eax = c.esp;  // 00500085 mov eax, esp
    W32(c.esp + 0x9Cu, c.esp);  // 00500087 mov [esp+0x9C], esp
    W32(c.eax, c.esi);  // 0050008E mov [eax], esi
    CallAt(c, 0x004F95E0, 0x00500095);  // 00500090 call 0x004F95E0
    c.eax = c.esp + 0x70u;  // 00500095 lea eax, [esp+0x70]
    Push(c, c.esi);  // 00500099 push esi
    Push(c, c.eax);  // 0050009A push eax
    CallAt(c, R32(0x922BA0u), 0x005000A1);  // 0050009B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005000A1 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005000A3 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 005000AB mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005000AF mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005000B2 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005000B6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 005000B9 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005000BD push ecx
    c.edx = c.esp + 0x34u;  // 005000BE lea edx, [esp+0x34]
    Push(c, c.edx);  // 005000C2 push edx
    W32(c.esp + 0x58u, c.eax);  // 005000C3 mov [esp+0x58], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005000C7 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005000CD movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005000D3 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922290u), 0x005000DF);  // 005000D9 call [0x00922290]
    c.edx = R32(c.esp + 0x40u);  // 005000DF mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 005000E3 movss xmm0, dword ptr [0x0083EB9C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005000EB mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 005000EF mov eax, [esp+0x38]
    W32(c.esp + 0x4Cu, c.edx);  // 005000F3 mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 005000F7 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005000FD mulss xmm1, xmm0
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 00500101 movss [esp+0xAC], xmm1
    W32(c.esp + 0x48u, c.ecx);  // 0050010A mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0050010E movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00500114 mulss xmm1, xmm0
    W32(c.esp + 0x44u, c.eax);  // 00500118 mov [esp+0x44], eax
    W32(c.esp + 0xA8u, c.xmm[1].u[0]);  // 0050011C movss [esp+0xA8], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00500125 movss xmm1, dword ptr [esp+0x44]
    c.eax = c.esp + 0x8Cu;  // 0050012B lea eax, [esp+0x8C]
    Push(c, c.esi);  // 00500132 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00500133 mulss xmm1, xmm0
    Push(c, c.eax);  // 00500137 push eax
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 00500138 movss [esp+0x7C], xmm1
    CallAt(c, R32(0x922B20u), 0x00500144);  // 0050013E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00500144 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00500146 mov edx, [eax+0x04]
    c.esp = c.esp + 0x34u;  // 00500149 add esp, 0x34
    W32(c.esp + 0x18u, c.ecx);  // 0050014C mov [esp+0x18], ecx
    c.eax = R32(c.eax + 0x8u);  // 00500150 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00500153 movss xmm2, dword ptr [esp+0x18]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x48u));  // 00500159 addss xmm2, [esp+0x48]
    W32(c.esp + 0x1Cu, c.edx);  // 0050015F mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00500163 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x7Cu));  // 00500169 addss xmm1, [esp+0x7C]
    W32(c.esp + 0x20u, c.eax);  // 0050016F mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00500173 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 00500179 addss xmm0, [esp+0x80]
    Push(c, 0x83AB88u);  // 00500182 push 0x83AB88
    c.ecx = c.esp + 0x84u;  // 00500187 lea ecx, [esp+0x84]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 0050018E movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00500194 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050019A movss [esp+0x3C], xmm0
    CallAt(c, 0x0011EB50, 0x005001A5);  // 005001A0 call 0x0011EB50
    Push(c, 0x0u);  // 005001A5 push 0x00
    c.ecx = c.esp + 0x34u;  // 005001A7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005001AB push ecx
    c.edx = c.esp + 0x88u;  // 005001AC lea edx, [esp+0x88]
    Push(c, c.edx);  // 005001B3 push edx
    W32(c.esp + 0x80u, 0x0u);  // 005001B4 mov dword ptr [esp+0x80], 0x00
    CallAt(c, R32(0x9222F0u), 0x005001C5);  // 005001BF call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005001C5 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 005001C8 lea ecx, [esp+0x80]
    c.edi = c.eax;  // 005001CF mov edi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 005001D1 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005001DE);  // 005001D9 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005001DE xorps xmm0, xmm0
    c.eax = c.esp + 0x3Cu;  // 005001E1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005001E5 push eax
    Push(c, c.edi);  // 005001E6 push edi
    Push(c, c.esi);  // 005001E7 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005001E8 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005001EE movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005001F4 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9228CCu), 0x00500200);  // 005001FA call [0x009228CC]
    c.ecx = R32(c.esp + 0x78u);  // 00500200 mov ecx, [esp+0x78]
    c.esp = c.esp + 0xCu;  // 00500204 add esp, 0x0C
    c.edi = Pop(c);  // 00500207 pop edi
    W32(c.fs_base, c.ecx);  // 00500208 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050020F pop esi
    c.esp = c.esp + 0x70u;  // 00500210 add esp, 0x70
    return Ret(c);  // 00500213 ret
}

// BroLvl_kasserine_pass_SpawnTierGuys_WaitTillLoop_5061EA (005061EA): a piece of BroLvl_kasserine_pass_SpawnTierGuys (+0xAA); the texts targetname, finished spawning; calls ScriptString_FromText, DynArray_Resize, ScrHandle_GetString2B48, ScrArray_AppendEntityList, ScriptString_Release, Scr_HashName, Scr_WaitTill, DynArray_ReserveInt0_PROLOGUE, Scr_Free; the script interface's 0x922B88, 0x922520, 0x922688; a loop
void BroLvl_kasserine_pass_SpawnTierGuys_WaitTillLoop_5061EA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 005061EA lea ebx, [ebx]
loc_005061F0:
    Push(c, 0x82DDA8u);  // 005061F0 push 0x82DDA8
    c.ecx = c.esp + 0x48u;  // 005061F5 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005061FE);  // 005061F9 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00506202 mov byte ptr [esp+0x3C], 0x03
    if (ua >= ub) {  // 00506207 jb 0x0050621A
        c.ecx = c.ebp + 0x4u;  // 00506209 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 0050620C push ecx
        c.edx = c.ebp + 0x1u;  // 0050620D lea edx, [ebp+0x01]
        Push(c, c.edx);  // 00506210 push edx
        c.ecx = c.esp + 0x24u;  // 00506211 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0050621A);  // 00506215 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0050621A mov eax, [esp+0x1C]
    c.edx = c.esp + 0x10u;  // 0050621E lea edx, [esp+0x10]
    c.ecx = c.eax + c.ebp * 4;  // 00506222 lea ecx, [eax+ebp*4]
    Push(c, c.edx);  // 00506225 push edx
    CallAt(c, 0x00119E50, 0x0050622B);  // 00506226 call 0x00119E50
    c.ecx = c.esp + 0x28u;  // 0050622B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0050622F push ecx
    c.edx = c.esp + 0x48u;  // 00506230 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00506234 push edx
    Push(c, c.eax);  // 00506235 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00506236 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F1B0, 0x00506240);  // 0050623B call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00506240 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00506243 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00506247 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00506251);  // 0050624C call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00506251 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00506255 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0050625F);  // 0050625A call 0x0011D640
loc_0050625F:
    c.esi = 0u;  // 0050625F xor esi, esi
loc_00506261:
    if (c.ebp >= R32(c.esp + 0x24u)) {  // 00506265 jb 0x00506278
        c.ecx = c.ebp + 0x4u;  // 00506267 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 0050626A push ecx
        c.edx = c.ebp + 0x1u;  // 0050626B lea edx, [ebp+0x01]
        Push(c, c.edx);  // 0050626E push edx
        c.ecx = c.esp + 0x24u;  // 0050626F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00506278);  // 00506273 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00506278 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax + c.ebp * 4);  // 0050627C mov ecx, [eax+ebp*4]
    c.eax = c.eax + c.ebp * 4;  // 0050627F lea eax, [eax+ebp*4]
    Push(c, c.ecx);  // 00506282 push ecx
    CallAt(c, R32(0x922B88u), 0x00506289);  // 00506283 call [0x00922B88]
    c.edx = 0u;  // 00506289 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0050628B add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00506290 setnle dl
    c.eax = c.edx;  // 00506293 mov eax, edx
    if (c.eax != c.ebx) {  // 00506297 jz 0x0050632A
        if (c.ebp >= R32(c.esp + 0x24u)) {  // 005062A1 jb 0x005062B4
            c.ecx = c.ebp + 0x4u;  // 005062A3 lea ecx, [ebp+0x04]
            Push(c, c.ecx);  // 005062A6 push ecx
            c.edx = c.ebp + 0x1u;  // 005062A7 lea edx, [ebp+0x01]
            Push(c, c.edx);  // 005062AA push edx
            c.ecx = c.esp + 0x24u;  // 005062AB lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x005062B4);  // 005062AF call 0x00015A90
        }
        c.eax = R32(c.esp + 0x1Cu);  // 005062B4 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebp * 4;  // 005062B8 lea eax, [eax+ebp*4]
        c.eax = R32(c.eax);  // 005062BB mov eax, [eax]
        Push(c, c.ebx);  // 005062BD push ebx
        Push(c, c.eax);  // 005062BE push eax
        CallAt(c, R32(0x922520u), 0x005062C5);  // 005062BF call [0x00922520]
        c.ecx = c.esp + 0x1Cu;  // 005062C5 lea ecx, [esp+0x1C]
        Push(c, 0x7F6000u);  // 005062C9 push 0x7F6000
        Push(c, c.ecx);  // 005062CE push ecx
        c.edi = c.eax;  // 005062CF mov edi, eax
        CallAt(c, 0x0011D890, 0x005062D6);  // 005062D1 call 0x0011D890
        c.edx = R32(c.eax);  // 005062D6 mov edx, [eax]
        c.esp = c.esp + 0x10u;  // 005062D8 add esp, 0x10
        Push(c, c.edx);  // 005062DB push edx
        Push(c, c.ecx);  // 005062DC push ecx
        c.eax = c.esp;  // 005062DD mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005062DF mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 005062E3 mov [eax], edi
        CallAt(c, 0x0011E570, 0x005062EA);  // 005062E5 call 0x0011E570
        c.eax = R32(c.esp + 0x38u);  // 005062EA mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 005062EE add esp, 0x08
        if (c.esi >= c.eax) {  // 005062F3 jb 0x00506306
            c.ecx = c.esi + 0x4u;  // 005062F5 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 005062F8 push ecx
            c.edx = c.esi + 0x1u;  // 005062F9 lea edx, [esi+0x01]
            Push(c, c.edx);  // 005062FC push edx
            c.ecx = c.esp + 0x30u;  // 005062FD lea ecx, [esp+0x30]
            CallAt(c, 0x0045D480, 0x00506306);  // 00506301 call 0x0045D480
        }
        c.eax = R32(c.esp + 0x28u);  // 00506306 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 0050630A lea eax, [eax+esi*4]
        Push(c, c.eax);  // 0050630D push eax
        Push(c, c.edi);  // 0050630E push edi
        CallAt(c, R32(0x922688u), 0x00506315);  // 0050630F call [0x00922688]
        c.eax = R32(c.esp + 0x38u);  // 00506315 mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 00506319 add esp, 0x08
        c.esi = c.esi + 1u;  // 0050631C inc esi
        if (int32_t(c.esi) <= int32_t(c.eax)) goto loc_00506261;  // 0050631F jle 0x00506261
        goto loc_0050625F;  // 00506325 jmp 0x0050625F
    }
    c.edx = R32(c.esp + 0x24u);  // 0050632A mov edx, [esp+0x24]
    c.ebp = c.ebp + 1u;  // 0050632E inc ebp
    c.eax = 0u;  // 0050632F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00506333 setl al
    if (c.eax != c.ebx) goto loc_005061F0;  // 00506338 jnz 0x005061F0
    c.eax = R32(c.esp + 0x28u);  // 0050633E mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00506344 mov byte ptr [esp+0x3C], bl
    if (ua != ub) {  // 00506348 jz 0x00506353
        Push(c, c.eax);  // 0050634A push eax
        CallAt(c, 0x002F5E10, 0x00506350);  // 0050634B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506350 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00506353 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00506359 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00506361 jz 0x0050636C
        Push(c, c.eax);  // 00506363 push eax
        CallAt(c, 0x002F5E10, 0x00506369);  // 00506364 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506369 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0050636C mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00506370 pop edi
    c.esi = Pop(c);  // 00506371 pop esi
    c.ebp = Pop(c);  // 00506372 pop ebp
    W32(c.fs_base, c.ecx);  // 00506373 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050637A pop ebx
    c.esp = c.esp + 0x30u;  // 0050637B add esp, 0x30
    return Ret(c);  // 0050637E ret
}

// BroLvl_kasserine_pass_Wait_526090 (00526090): the texts e9_sdk; calls ScriptString_FromText, ScriptString_Release, BroScr_SpawnVehicleFromEnt, Scr_Wait; the script interface's 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_pass_Wait_526090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00526090 push 0xFFFFFFFF
    Push(c, 0x348D1Au);  // 00526092 push 0x348D1A
    c.eax = R32(c.fs_base);  // 00526097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052609D push eax
    W32(c.fs_base, c.esp);  // 0052609E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005260A5 sub esp, 0x08
    Push(c, c.esi);  // 005260A8 push esi
    Push(c, 0x8005ECu);  // 005260A9 push 0x8005EC
    c.ecx = c.esp + 0x8u;  // 005260AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005260B7);  // 005260B2 call 0x0011EB50
    Push(c, 0x0u);  // 005260B7 push 0x00
    Push(c, 0x0u);  // 005260B9 push 0x00
    Push(c, 0x0u);  // 005260BB push 0x00
    c.eax = c.esp + 0x10u;  // 005260BD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005260C1 push 0xD786B4C
    Push(c, c.eax);  // 005260C6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005260C7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005260D5);  // 005260CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005260D5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005260D8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005260DC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005260DE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005260EB);  // 005260E6 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 005260EB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x844u);  // 005260F1 mov edx, [ecx+0x844]
    Push(c, c.edx);  // 005260F7 push edx
    Push(c, c.ecx);  // 005260F8 push ecx
    c.ecx = c.esp;  // 005260F9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005260FB mov [esp+0x10], esp
    Push(c, 0x8005ECu);  // 005260FF push 0x8005EC
    CallAt(c, 0x0011EB50, 0x00526109);  // 00526104 call 0x0011EB50
    Push(c, c.ecx);  // 00526109 push ecx
    c.eax = c.esp;  // 0052610A mov eax, esp
    W32(c.eax, c.esi);  // 0052610C mov [eax], esi
    c.eax = c.esp + 0x10u;  // 0052610E lea eax, [esp+0x10]
    W32(c.esp + 0x14u, c.esp);  // 00526112 mov [esp+0x14], esp
    Push(c, c.eax);  // 00526116 push eax
    CallAt(c, 0x00133EB0, 0x0052611C);  // 00526117 call 0x00133EB0
    c.ecx = R32(c.eax);  // 0052611C mov ecx, [eax]
    c.edx = R32(0x921DBCu);  // 0052611E mov edx, [0x00921DBC]
    W32(c.edx + 0x8BCu, c.ecx);  // 00526124 mov [edx+0x8BC], ecx
    c.eax = R32(0x921DBCu);  // 0052612A mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x8BCu);  // 0052612F mov esi, [eax+0x8BC]
    Push(c, 0x10u);  // 00526135 push 0x10
    CallAt(c, R32(0x922928u), 0x0052613D);  // 00526137 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0052613D add esp, 0x14
    if (c.eax != 0) {  // 00526142 jz 0x0052615D
        W32(c.eax, 0x7F4A1Cu);  // 00526144 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 0052614A mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 00526151 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xEA60u);  // 00526154 mov dword ptr [eax+0x0C], 0xEA60
        goto loc_0052615F;  // 0052615B jmp 0x0052615F
    }
    c.eax = 0u;  // 0052615D xor eax, eax
loc_0052615F:
    Push(c, 0x0u);  // 0052615F push 0x00
    Push(c, c.eax);  // 00526161 push eax
    Push(c, c.esi);  // 00526162 push esi
    Push(c, 0x0u);  // 00526163 push 0x00
    Push(c, 0x0u);  // 00526165 push 0x00
    Push(c, 0x0u);  // 00526167 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052616F);  // 00526169 call [0x0092216C]
    Push(c, 0x0u);  // 0052616F push 0x00
    CallAt(c, 0x0011E4F0, 0x00526176);  // 00526171 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 00526176 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x8BCu);  // 0052617C mov esi, [ecx+0x8BC]
    Push(c, 0xCu);  // 00526182 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052618A);  // 00526184 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0052618A add esp, 0x20
    if (c.eax != 0) {  // 0052618F jz 0x005261A3
        W32(c.eax, 0x7F5BA0u);  // 00526191 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00526197 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 0052619E mov [eax+0x08], esi
        goto loc_005261A5;  // 005261A1 jmp 0x005261A5
    }
    c.eax = 0u;  // 005261A3 xor eax, eax
loc_005261A5:
    Push(c, 0x0u);  // 005261A5 push 0x00
    Push(c, c.eax);  // 005261A7 push eax
    Push(c, c.esi);  // 005261A8 push esi
    Push(c, 0x0u);  // 005261A9 push 0x00
    Push(c, 0x0u);  // 005261AB push 0x00
    Push(c, 0x0u);  // 005261AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005261B5);  // 005261AF call [0x0092216C]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 005261B5 movss xmm0, dword ptr [0x007BD0C8]
    c.edx = R32(0x921DBCu);  // 005261BD mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x8BCu);  // 005261C3 mov esi, [edx+0x8BC]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005261C9 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 005261CF movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x18u);  // 005261D7 push 0x18
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005261D9 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x005261E5);  // 005261DF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005261E5 add esp, 0x1C
    if (c.eax != 0) {  // 005261EA jz 0x00526213
        c.ecx = R32(c.esp + 0x4u);  // 005261EC mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 005261F0 mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A04u);  // 005261F4 mov dword ptr [eax], 0x7F4A04
        W32(c.eax + 0x4u, 0x4F6F00u);  // 005261FA mov dword ptr [eax+0x04], 0x4F6F00
        W32(c.eax + 0x8u, c.esi);  // 00526201 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x12Cu);  // 00526204 mov dword ptr [eax+0x0C], 0x12C
        W32(c.eax + 0x10u, c.ecx);  // 0052620B mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 0052620E mov [eax+0x14], edx
        goto loc_00526215;  // 00526211 jmp 0x00526215
    }
    c.eax = 0u;  // 00526213 xor eax, eax
loc_00526215:
    Push(c, 0x0u);  // 00526215 push 0x00
    Push(c, c.eax);  // 00526217 push eax
    Push(c, c.esi);  // 00526218 push esi
    Push(c, 0x0u);  // 00526219 push 0x00
    Push(c, 0x0u);  // 0052621B push 0x00
    Push(c, 0x0u);  // 0052621D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00526225);  // 0052621F call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00526225 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052622A add esp, 0x18
    if (c.eax != 0) {  // 0052622F jz 0x00526236
        c.eax = c.eax + 0x4u;  // 00526231 add eax, 0x04
        goto loc_00526238;  // 00526234 jmp 0x00526238
    }
    c.eax = 0u;  // 00526236 xor eax, eax
loc_00526238:
    c.esi = R32(c.eax);  // 00526238 mov esi, [eax]
    Push(c, 0xCu);  // 0052623A push 0x0C
    CallAt(c, R32(0x922928u), 0x00526242);  // 0052623C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00526242 add esp, 0x04
    if (c.eax != 0) {  // 00526247 jz 0x0052625B
        W32(c.eax, 0x7F5BA0u);  // 00526249 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x523E50u);  // 0052624F mov dword ptr [eax+0x04], 0x523E50
        W32(c.eax + 0x8u, c.esi);  // 00526256 mov [eax+0x08], esi
        goto loc_0052625D;  // 00526259 jmp 0x0052625D
    }
    c.eax = 0u;  // 0052625B xor eax, eax
loc_0052625D:
    Push(c, 0x0u);  // 0052625D push 0x00
    Push(c, c.eax);  // 0052625F push eax
    Push(c, c.esi);  // 00526260 push esi
    Push(c, 0x0u);  // 00526261 push 0x00
    Push(c, 0x0u);  // 00526263 push 0x00
    Push(c, 0x0u);  // 00526265 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052626D);  // 00526267 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0052626D mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00526271 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00526274 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0052627B pop esi
    c.esp = c.esp + 0x14u;  // 0052627C add esp, 0x14
    return Ret(c);  // 0052627F ret
}

// BroLvl_kasserine_pass_RunOn_52A2D0 (0052A2D0): the texts engineers_chk5; calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait, BroLvl_kasserine_pass_Event5Fences_2, ScriptString_FromText, BroScr_GetFriendlyChainNode; the script interface's 0x92268C, 0x922618, 0x922928, 0x92216C
void BroLvl_kasserine_pass_RunOn_52A2D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921DBCu);  // 0052A2D0 mov eax, [0x00921DBC]
    c.esp = c.esp - 0x8u;  // 0052A2D5 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0052A2DA push esi
    if (ua != 0) {  // 0052A2DB jz 0x0052A2E2
        c.ecx = c.eax + 0x4u;  // 0052A2DD lea ecx, [eax+0x04]
        goto loc_0052A2E4;  // 0052A2E0 jmp 0x0052A2E4
    }
    c.ecx = 0u;  // 0052A2E2 xor ecx, ecx
loc_0052A2E4:
    Push(c, c.ecx);  // 0052A2E4 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0052A2E5 mov [esp+0x08], esp
    c.ecx = R32(c.ecx);  // 0052A2E9 mov ecx, [ecx]
    c.eax = c.esp;  // 0052A2EB mov eax, esp
    W32(c.eax, c.ecx);  // 0052A2ED mov [eax], ecx
    CallAt(c, 0x004EEF50, 0x0052A2F4);  // 0052A2EF call 0x004EEF50
    CallAt(c, 0x00508310, 0x0052A2F9);  // 0052A2F4 call 0x00508310
    c.edx = R32(0x921DD0u);  // 0052A2F9 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 0052A2FF mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0052A304 mov ecx, [eax+0x974]
    Push(c, c.edx);  // 0052A30A push edx
    Push(c, c.ecx);  // 0052A30B push ecx
    CallAt(c, R32(0x92268Cu), 0x0052A312);  // 0052A30C call [0x0092268C]
    c.edx = R32(0x921DD0u);  // 0052A312 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 0052A318 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x848u);  // 0052A31D mov ecx, [eax+0x848]
    Push(c, c.edx);  // 0052A323 push edx
    Push(c, c.ecx);  // 0052A324 push ecx
    CallAt(c, R32(0x92268Cu), 0x0052A32B);  // 0052A325 call [0x0092268C]
    c.esp = c.esp + 0x10u;  // 0052A32B add esp, 0x10
    c.ecx = c.esp;  // 0052A32E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0052A330 mov [esp+0x0C], esp
    Push(c, 0x80229Cu);  // 0052A334 push 0x80229C
    CallAt(c, 0x0011EB50, 0x0052A33E);  // 0052A339 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0052A33E lea edx, [esp+0x08]
    Push(c, c.edx);  // 0052A342 push edx
    CallAt(c, 0x001AA3B0, 0x0052A348);  // 0052A343 call 0x001AA3B0
    c.ecx = R32(0x921DBCu);  // 0052A348 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 0052A34E mov edx, [ecx+0x848]
    c.eax = c.esp + 0xCu;  // 0052A354 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0052A358 push eax
    Push(c, c.edx);  // 0052A359 push edx
    CallAt(c, R32(0x922618u), 0x0052A360);  // 0052A35A call [0x00922618]
    c.eax = R32(0x921DBCu);  // 0052A360 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0052A365 add esp, 0x10
    if (c.eax != 0) {  // 0052A36A jz 0x0052A371
        c.eax = c.eax + 0x4u;  // 0052A36C add eax, 0x04
        goto loc_0052A373;  // 0052A36F jmp 0x0052A373
    }
    c.eax = 0u;  // 0052A371 xor eax, eax
loc_0052A373:
    c.esi = R32(c.eax);  // 0052A373 mov esi, [eax]
    Push(c, 0xCu);  // 0052A375 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052A37D);  // 0052A377 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052A37D add esp, 0x04
    if (c.eax != 0) {  // 0052A382 jz 0x0052A396
        W32(c.eax, 0x7F5BA0u);  // 0052A384 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 0052A38A mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 0052A391 mov [eax+0x08], esi
        goto loc_0052A398;  // 0052A394 jmp 0x0052A398
    }
    c.eax = 0u;  // 0052A396 xor eax, eax
loc_0052A398:
    Push(c, 0x0u);  // 0052A398 push 0x00
    Push(c, c.eax);  // 0052A39A push eax
    Push(c, c.esi);  // 0052A39B push esi
    Push(c, 0x0u);  // 0052A39C push 0x00
    Push(c, 0x0u);  // 0052A39E push 0x00
    Push(c, 0x0u);  // 0052A3A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052A3A8);  // 0052A3A2 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052A3A8 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052A3AD add esp, 0x18
    if (c.eax != 0) {  // 0052A3B2 jz 0x0052A3B9
        c.eax = c.eax + 0x4u;  // 0052A3B4 add eax, 0x04
        goto loc_0052A3BB;  // 0052A3B7 jmp 0x0052A3BB
    }
    c.eax = 0u;  // 0052A3B9 xor eax, eax
loc_0052A3BB:
    c.esi = R32(c.eax);  // 0052A3BB mov esi, [eax]
    Push(c, 0xCu);  // 0052A3BD push 0x0C
    CallAt(c, R32(0x922928u), 0x0052A3C5);  // 0052A3BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052A3C5 add esp, 0x04
    if (c.eax != 0) {  // 0052A3CA jz 0x0052A3DE
        W32(c.eax, 0x7F5BA0u);  // 0052A3CC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503080u);  // 0052A3D2 mov dword ptr [eax+0x04], 0x503080
        W32(c.eax + 0x8u, c.esi);  // 0052A3D9 mov [eax+0x08], esi
        goto loc_0052A3E0;  // 0052A3DC jmp 0x0052A3E0
    }
    c.eax = 0u;  // 0052A3DE xor eax, eax
loc_0052A3E0:
    Push(c, 0x0u);  // 0052A3E0 push 0x00
    Push(c, c.eax);  // 0052A3E2 push eax
    Push(c, c.esi);  // 0052A3E3 push esi
    Push(c, 0x0u);  // 0052A3E4 push 0x00
    Push(c, 0x0u);  // 0052A3E6 push 0x00
    Push(c, 0x0u);  // 0052A3E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052A3F0);  // 0052A3EA call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052A3F0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052A3F5 add esp, 0x18
    if (c.eax != 0) {  // 0052A3FA jz 0x0052A401
        c.eax = c.eax + 0x4u;  // 0052A3FC add eax, 0x04
        goto loc_0052A403;  // 0052A3FF jmp 0x0052A403
    }
    c.eax = 0u;  // 0052A401 xor eax, eax
loc_0052A403:
    c.esi = R32(c.eax);  // 0052A403 mov esi, [eax]
    Push(c, 0xCu);  // 0052A405 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052A40D);  // 0052A407 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052A40D add esp, 0x04
    if (c.eax != 0) {  // 0052A412 jz 0x0052A426
        W32(c.eax, 0x7F5BA0u);  // 0052A414 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5297E0u);  // 0052A41A mov dword ptr [eax+0x04], 0x5297E0
        W32(c.eax + 0x8u, c.esi);  // 0052A421 mov [eax+0x08], esi
        goto loc_0052A428;  // 0052A424 jmp 0x0052A428
    }
    c.eax = 0u;  // 0052A426 xor eax, eax
loc_0052A428:
    Push(c, 0x0u);  // 0052A428 push 0x00
    Push(c, c.eax);  // 0052A42A push eax
    Push(c, c.esi);  // 0052A42B push esi
    Push(c, 0x0u);  // 0052A42C push 0x00
    Push(c, 0x0u);  // 0052A42E push 0x00
    Push(c, 0x0u);  // 0052A430 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052A438);  // 0052A432 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052A438 add esp, 0x18
    c.esi = Pop(c);  // 0052A43B pop esi
    c.esp = c.esp + 0x8u;  // 0052A43C add esp, 0x08
    return Ret(c);  // 0052A43F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EB3C0) { decomp::BroLvl_kasserine_pass_ObjectivesDestroyTanksFoxholes_Wait_4EB3C0(ctx); }
DECOMP_FUNC(004EEB40) { decomp::BroLvl_kasserine_pass_ObjectivesMeetCommander_Wait_4EEB40(ctx); }
DECOMP_FUNC(004FF970) { decomp::BroLvl_kasserine_pass_WaitNotifyLoop_4FF970(ctx); }
DECOMP_FUNC(00500042) { decomp::BroLvl_kasserine_pass_RunOn_500042(ctx); }
DECOMP_FUNC(005061EA) { decomp::BroLvl_kasserine_pass_SpawnTierGuys_WaitTillLoop_5061EA(ctx); }
DECOMP_FUNC(00526090) { decomp::BroLvl_kasserine_pass_Wait_526090(ctx); }
DECOMP_FUNC(0052A2D0) { decomp::BroLvl_kasserine_pass_RunOn_52A2D0(ctx); }
