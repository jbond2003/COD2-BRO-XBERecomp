// script / KASSRINE mission section, agent 1 round 71: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_LookupThreadInfoByHash (0054BFC0): a piece of BroLvl_kasserine_Event6SquadPassengers (+0x500); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_kasserine_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0054BFC0 mov eax, [esp+0x04]
    if (c.eax > 0x80CAB64Fu) goto loc_0054CE87;  // 0054BFC9 jnbe 0x0054CE87
    if (c.eax == 0x80CAB64Fu) goto loc_0054C148;  // 0054BFCF jz 0x0054C148
    if (c.eax > 0x33197128u) goto loc_0054C8BA;  // 0054BFDA jnbe 0x0054C8BA
    if (c.eax == 0x33197128u) goto loc_0054C240;  // 0054BFE0 jz 0x0054C240
    if (c.eax > 0x18B0887Bu) goto loc_0054C583;  // 0054BFEB jnbe 0x0054C583
    if (c.eax == 0x18B0887Bu) goto loc_0054C2FF;  // 0054BFF1 jz 0x0054C2FF
    if (c.eax > 0xAA8C328u) goto loc_0054C38F;  // 0054BFFC jnbe 0x0054C38F
    if (c.eax == 0xAA8C328u) goto loc_0054C2FF;  // 0054C002 jz 0x0054C2FF
    if (c.eax > 0x5903940u) goto loc_0054C201;  // 0054C00D jnbe 0x0054C201
    if (c.eax == 0x5903940u) goto loc_0054C148;  // 0054C013 jz 0x0054C148
    if (c.eax > 0x1757A0Eu) goto loc_0054C12A;  // 0054C01E jnbe 0x0054C12A
    if (c.eax == 0x1757A0Eu) goto loc_0054C2BC;  // 0054C024 jz 0x0054C2BC
    if (c.eax > 0x339844u) goto loc_0054C091;  // 0054C02F jnbe 0x0054C091
    if (c.eax == 0x339844u) goto loc_0054C2FF;  // 0054C031 jz 0x0054C2FF
    if (c.eax == 0x1B227u) goto loc_0054CFB7;  // 0054C03C jz 0x0054CFB7
    if (c.eax == 0x30B1C2u) goto loc_0054C054;  // 0054C047 jz 0x0054C054
    if (c.eax != 0x325B53u) goto loc_0054C180;  // 0054C04E jnz 0x0054C180
loc_0054C054:
    c.eax = R32(c.esp + 0x8u);  // 0054C054 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C05A jz 0x0054C062
        W32(c.eax, 0x0u);  // 0054C05C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C062 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C068 jz 0x0054C070
        W32(c.eax, 0x45CFD0u);  // 0054C06A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C070 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C076 jz 0x0054C07E
        W32(c.eax, 0x0u);  // 0054C078 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C07E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C084 jz 0x0054C180
    W32(c.eax, 0x45E330u);  // 0054C08A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0054C090 ret
loc_0054C091:
    if (c.eax == 0x382B25u) goto loc_0054C148;  // 0054C096 jz 0x0054C148
    if (c.eax == 0x38B194u) goto loc_0054C0F1;  // 0054C0A1 jz 0x0054C0F1
    ua = c.eax; ub = 0x398AE8u;  // 0054C0A3 cmp eax, 0x398AE8
loc_0054C0A8:
    if (ua != ub) goto loc_0054C180;  // 0054C0A8 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
    c.eax = R32(c.esp + 0x8u);  // 0054C0AE mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C0B4 jz 0x0054C0BC
        W32(c.eax, 0x0u);  // 0054C0B6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C0BC mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C0C2 jz 0x0054C0CA
        W32(c.eax, 0x458F30u);  // 0054C0C4 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C0CA mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C0D0 jz 0x0054C0D8
        W32(c.eax, 0x0u);  // 0054C0D2 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C0D8 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C0DE jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C0E4 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C0EA ret
loc_0054C0EB:
    if (ua != ub) goto loc_0054C180;  // 0054C0EB jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C0F1:
    c.eax = R32(c.esp + 0x8u);  // 0054C0F1 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C0F7 jz 0x0054C0FF
        W32(c.eax, 0x0u);  // 0054C0F9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C0FF mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C105 jz 0x0054C10D
        W32(c.eax, 0x458F30u);  // 0054C107 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C10D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C113 jz 0x0054C11B
        W32(c.eax, 0x0u);  // 0054C115 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C11B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C121 jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C123 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C129 ret
loc_0054C12A:
    if (c.eax > 0x3375C37u) goto loc_0054C181;  // 0054C12F jnbe 0x0054C181
    if (c.eax == 0x3375C37u) goto loc_0054C148;  // 0054C131 jz 0x0054C148
    if (c.eax == 0x26E8E55u) goto loc_0054C148;  // 0054C138 jz 0x0054C148
    if (c.eax == 0x2D62A20u) goto loc_0054C148;  // 0054C13F jz 0x0054C148
    ua = c.eax; ub = 0x2F1DFC6u;  // 0054C141 cmp eax, 0x2F1DFC6
loc_0054C146:
    if (ua != ub) goto loc_0054C180;  // 0054C146 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C148:
    c.eax = R32(c.esp + 0x8u);  // 0054C148 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C14E jz 0x0054C156
        W32(c.eax, 0x11DA60u);  // 0054C150 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C156 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C15C jz 0x0054C164
        W32(c.eax, 0x458F30u);  // 0054C15E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C164 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C16A jz 0x0054C172
        W32(c.eax, 0x11DA70u);  // 0054C16C mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C172 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C178 jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C17A mov dword ptr [eax], 0x458EC0
loc_0054C180:
    return Ret(c);  // 0054C180 ret
loc_0054C181:
    if (c.eax == 0x5374CC6u) goto loc_0054C1C8;  // 0054C186 jz 0x0054C1C8
    if (c.eax != 0x53FE992u) goto loc_0054C180;  // 0054C18D jnz 0x0054C180
    c.eax = R32(c.esp + 0x8u);  // 0054C18F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C195 jz 0x0054C19D
        W32(c.eax, 0x0u);  // 0054C197 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C19D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C1A3 jz 0x0054C1AB
        W32(c.eax, 0x45E600u);  // 0054C1A5 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C1AB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C1B1 jz 0x0054C1B9
        W32(c.eax, 0x0u);  // 0054C1B3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C1B9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C1BF jz 0x0054C180
    W32(c.eax, 0x45E660u);  // 0054C1C1 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 0054C1C7 ret
loc_0054C1C8:
    c.eax = R32(c.esp + 0x8u);  // 0054C1C8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C1CE jz 0x0054C1D6
        W32(c.eax, 0x0u);  // 0054C1D0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C1D6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C1DC jz 0x0054C1E4
        W32(c.eax, 0x458F30u);  // 0054C1DE mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C1E4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C1EA jz 0x0054C1F2
        W32(c.eax, 0x0u);  // 0054C1EC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C1F2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C1F8 jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C1FA mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C200 ret
loc_0054C201:
    if (c.eax > 0x70009E5u) goto loc_0054C28E;  // 0054C206 jnbe 0x0054C28E
    if (c.eax == 0x70009E5u) goto loc_0054C2BC;  // 0054C20C jz 0x0054C2BC
    if (c.eax > 0x605894Eu) goto loc_0054C27D;  // 0054C217 jnbe 0x0054C27D
    if (c.eax == 0x605894Eu) goto loc_0054C054;  // 0054C219 jz 0x0054C054
    if (c.eax == 0x5A82FEDu) goto loc_0054C148;  // 0054C224 jz 0x0054C148
    if (c.eax == 0x5C4CEB7u) goto loc_0054C054;  // 0054C22F jz 0x0054C054
    ua = c.eax; ub = 0x5D2529Au;  // 0054C235 cmp eax, 0x5D2529A
loc_0054C23A:
    if (ua != ub) goto loc_0054C180;  // 0054C23A jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C240:
    c.eax = R32(c.esp + 0x8u);  // 0054C240 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C246 jz 0x0054C24E
        W32(c.eax, 0x11EFC0u);  // 0054C248 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C24E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C254 jz 0x0054C25C
        W32(c.eax, 0x458E70u);  // 0054C256 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C25C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C262 jz 0x0054C26A
        W32(c.eax, 0x11DAC0u);  // 0054C264 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C26A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C270 jz 0x0054C180
    W32(c.eax, 0x45BC10u);  // 0054C276 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 0054C27C ret
loc_0054C27D:
    if (c.eax == 0x62BEA65u) goto loc_0054C240;  // 0054C282 jz 0x0054C240
    ua = c.eax; ub = 0x6F63273u;  // 0054C284 cmp eax, 0x6F63273
    goto loc_0054C146;  // 0054C289 jmp 0x0054C146
loc_0054C28E:
    if (c.eax > 0x86550BEu) goto loc_0054C33C;  // 0054C293 jnbe 0x0054C33C
    if (c.eax == 0x86550BEu) goto loc_0054C148;  // 0054C299 jz 0x0054C148
    if (c.eax == 0x70B8A34u) goto loc_0054C148;  // 0054C2A4 jz 0x0054C148
    if (c.eax == 0x718B2C3u) goto loc_0054C2FF;  // 0054C2AF jz 0x0054C2FF
    ua = c.eax; ub = 0x7355C08u;  // 0054C2B1 cmp eax, 0x7355C08
loc_0054C2B6:
    if (ua != ub) goto loc_0054C180;  // 0054C2B6 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C2BC:
    c.eax = R32(c.esp + 0x8u);  // 0054C2BC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C2C2 jz 0x0054C2CA
        W32(c.eax, 0x11DA40u);  // 0054C2C4 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C2CA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C2D0 jz 0x0054C2D8
        W32(c.eax, 0x458ED0u);  // 0054C2D2 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C2D8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C2DE jz 0x0054C2E6
        W32(c.eax, 0x11DA90u);  // 0054C2E0 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C2E6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C2EC jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C2F2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C2F8 ret
loc_0054C2F9:
    if (ua != ub) goto loc_0054C180;  // 0054C2F9 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C2FF:
    c.eax = R32(c.esp + 0x8u);  // 0054C2FF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C305 jz 0x0054C30D
        W32(c.eax, 0x0u);  // 0054C307 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C30D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C313 jz 0x0054C31B
        W32(c.eax, 0x458E20u);  // 0054C315 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C31B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C321 jz 0x0054C329
        W32(c.eax, 0x0u);  // 0054C323 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C329 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C32F jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C335 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C33B ret
loc_0054C33C:
    if (c.eax == 0x881AAD6u) goto loc_0054C148;  // 0054C341 jz 0x0054C148
    ua = c.eax; ub = 0x95A5675u;  // 0054C347 cmp eax, 0x95A5675
loc_0054C34C:
    if (ua != ub) goto loc_0054C180;  // 0054C34C jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
    c.eax = R32(c.esp + 0x8u);  // 0054C352 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C358 jz 0x0054C360
        W32(c.eax, 0x0u);  // 0054C35A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C360 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C366 jz 0x0054C36E
        W32(c.eax, 0x458F30u);  // 0054C368 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C36E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C374 jz 0x0054C37C
        W32(c.eax, 0x0u);  // 0054C376 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C37C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C382 jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C388 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C38E ret
loc_0054C38F:
    if (c.eax > 0x14264808u) goto loc_0054C4B9;  // 0054C394 jnbe 0x0054C4B9
    if (c.eax == 0x14264808u) goto loc_0054C2BC;  // 0054C39A jz 0x0054C2BC
    if (c.eax > 0xE22C955u) goto loc_0054C439;  // 0054C3A5 jnbe 0x0054C439
    if (c.eax == 0xE22C955u) goto loc_0054C148;  // 0054C3AB jz 0x0054C148
    if (c.eax <= 0xC4D3FA0u) {  // 0054C3B6 jnbe 0x0054C3DE
        if (c.eax == 0xC4D3FA0u) goto loc_0054C240;  // 0054C3B8 jz 0x0054C240
        if (c.eax == 0xAEDCB08u) goto loc_0054C240;  // 0054C3C3 jz 0x0054C240
        if (c.eax == 0xBC3EFC4u) goto loc_0054C148;  // 0054C3CE jz 0x0054C148
    ua = c.eax; ub = 0xBFD0E20u;  // 0054C3D4 cmp eax, 0xBFD0E20
        goto loc_0054C146;  // 0054C3D9 jmp 0x0054C146
    }
    if (c.eax == 0xCA29C7Fu) goto loc_0054C3FC;  // 0054C3E3 jz 0x0054C3FC
    if (c.eax == 0xCCEE5C1u) goto loc_0054C3FC;  // 0054C3EA jz 0x0054C3FC
    ua = c.eax; ub = 0xD60FB3Du;  // 0054C3EC cmp eax, 0xD60FB3D
    goto loc_0054C714;  // 0054C3F1 jmp 0x0054C714
loc_0054C3F6:
    if (ua != ub) goto loc_0054C180;  // 0054C3F6 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C3FC:
    c.eax = R32(c.esp + 0x8u);  // 0054C3FC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C402 jz 0x0054C40A
        W32(c.eax, 0x0u);  // 0054C404 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C40A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C410 jz 0x0054C418
        W32(c.eax, 0x458F30u);  // 0054C412 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C418 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C41E jz 0x0054C426
        W32(c.eax, 0x0u);  // 0054C420 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C426 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C42C jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C432 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C438 ret
loc_0054C439:
    if (c.eax <= 0xFC14A52u) {  // 0054C43E jnbe 0x0054C466
        if (c.eax == 0xFC14A52u) goto loc_0054C2FF;  // 0054C440 jz 0x0054C2FF
        if (c.eax == 0xE297820u) goto loc_0054C148;  // 0054C44B jz 0x0054C148
        if (c.eax == 0xE625B35u) goto loc_0054C148;  // 0054C456 jz 0x0054C148
    ua = c.eax; ub = 0xF865995u;  // 0054C45C cmp eax, 0xF865995
        goto loc_0054C146;  // 0054C461 jmp 0x0054C146
    }
    if (c.eax == 0xFEDDBEAu) goto loc_0054C148;  // 0054C46B jz 0x0054C148
    if (c.eax != 0x12993A44u) goto loc_0054C180;  // 0054C476 jnz 0x0054C180
    c.eax = R32(c.esp + 0x8u);  // 0054C47C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C482 jz 0x0054C48A
        W32(c.eax, 0x0u);  // 0054C484 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C48A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C490 jz 0x0054C498
        W32(c.eax, 0x45BC20u);  // 0054C492 mov dword ptr [eax], 0x45BC20
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C498 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C49E jz 0x0054C4A6
        W32(c.eax, 0x0u);  // 0054C4A0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C4A6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C4AC jz 0x0054C180
    W32(c.eax, 0x45BC80u);  // 0054C4B2 mov dword ptr [eax], 0x45BC80
    return Ret(c);  // 0054C4B8 ret
loc_0054C4B9:
    if (c.eax <= 0x16E6CF7Eu) {  // 0054C4BE jnbe 0x0054C508
        if (c.eax == 0x16E6CF7Eu) goto loc_0054C240;  // 0054C4C0 jz 0x0054C240
        if (c.eax <= 0x16246D58u) {  // 0054C4CB jnbe 0x0054C4F3
            if (c.eax == 0x16246D58u) goto loc_0054C148;  // 0054C4CD jz 0x0054C148
            if (c.eax == 0x142A3D9Eu) goto loc_0054C240;  // 0054C4D8 jz 0x0054C240
            if (c.eax == 0x147BEB00u) goto loc_0054C148;  // 0054C4E3 jz 0x0054C148
    ua = c.eax; ub = 0x14B95ADAu;  // 0054C4E9 cmp eax, 0x14B95ADA
            goto loc_0054C2F9;  // 0054C4EE jmp 0x0054C2F9
        }
        if (c.eax == 0x1666E7CFu) goto loc_0054C2BC;  // 0054C4F8 jz 0x0054C2BC
    ua = c.eax; ub = 0x166FE566u;  // 0054C4FE cmp eax, 0x166FE566
        goto loc_0054C2B6;  // 0054C503 jmp 0x0054C2B6
    }
    if (c.eax <= 0x1791F035u) {  // 0054C50D jnbe 0x0054C56E
        if (c.eax != 0x1791F035u) {  // 0054C50F jz 0x0054C531
            if (c.eax == 0x17138232u) goto loc_0054C240;  // 0054C516 jz 0x0054C240
            if (c.eax == 0x1751689Cu) goto loc_0054C148;  // 0054C521 jz 0x0054C148
    ua = c.eax; ub = 0x175567A8u;  // 0054C527 cmp eax, 0x175567A8
            goto loc_0054C3F6;  // 0054C52C jmp 0x0054C3F6
        }
        c.eax = R32(c.esp + 0x8u);  // 0054C531 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0054C537 jz 0x0054C53F
            W32(c.eax, 0x0u);  // 0054C539 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0054C53F mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0054C545 jz 0x0054C54D
            W32(c.eax, 0x45E150u);  // 0054C547 mov dword ptr [eax], 0x45E150
        }
        c.eax = R32(c.esp + 0x10u);  // 0054C54D mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0054C553 jz 0x0054C55B
            W32(c.eax, 0x0u);  // 0054C555 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0054C55B mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0054C180;  // 0054C561 jz 0x0054C180
        W32(c.eax, 0x45E330u);  // 0054C567 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0054C56D ret
    }
    if (c.eax == 0x185CAC5Bu) goto loc_0054C148;  // 0054C573 jz 0x0054C148
    ua = c.eax; ub = 0x185DADCAu;  // 0054C579 cmp eax, 0x185DADCA
    goto loc_0054C2F9;  // 0054C57E jmp 0x0054C2F9
loc_0054C583:
    if (c.eax <= 0x25BF26C6u) {  // 0054C588 jnbe 0x0054C6CE
        if (c.eax == 0x25BF26C6u) goto loc_0054C2BC;  // 0054C58E jz 0x0054C2BC
        if (c.eax <= 0x20B11EFCu) {  // 0054C599 jnbe 0x0054C641
            if (c.eax == 0x20B11EFCu) goto loc_0054C148;  // 0054C59F jz 0x0054C148
            if (c.eax <= 0x1CCAAAF3u) {  // 0054C5AA jnbe 0x0054C5FF
                if (c.eax == 0x1CCAAAF3u) goto loc_0054C148;  // 0054C5AC jz 0x0054C148
                if (c.eax <= 0x1A7E7545u) {  // 0054C5B7 jnbe 0x0054C5DF
                    if (c.eax == 0x1A7E7545u) goto loc_0054C240;  // 0054C5B9 jz 0x0054C240
                    if (c.eax == 0x18CD6AF8u) goto loc_0054C148;  // 0054C5C4 jz 0x0054C148
                    if (c.eax == 0x19738AF8u) goto loc_0054C2FF;  // 0054C5CF jz 0x0054C2FF
    ua = c.eax; ub = 0x19A3D654u;  // 0054C5D5 cmp eax, 0x19A3D654
                    goto loc_0054C2F9;  // 0054C5DA jmp 0x0054C2F9
                }
                if (c.eax == 0x1AA720D8u) goto loc_0054C148;  // 0054C5E4 jz 0x0054C148
                if (c.eax == 0x1CC418A4u) goto loc_0054C240;  // 0054C5EF jz 0x0054C240
    ua = c.eax; ub = 0x1CC76848u;  // 0054C5F5 cmp eax, 0x1CC76848
                goto loc_0054C23A;  // 0054C5FA jmp 0x0054C23A
            }
            if (c.eax <= 0x1EA97196u) {  // 0054C604 jnbe 0x0054C62C
                if (c.eax == 0x1EA97196u) goto loc_0054C2FF;  // 0054C606 jz 0x0054C2FF
                if (c.eax == 0x1DE0C645u) goto loc_0054C3FC;  // 0054C611 jz 0x0054C3FC
                if (c.eax == 0x1E0D2E88u) goto loc_0054C240;  // 0054C61C jz 0x0054C240
    ua = c.eax; ub = 0x1E46F957u;  // 0054C622 cmp eax, 0x1E46F957
                goto loc_0054C2F9;  // 0054C627 jmp 0x0054C2F9
            }
            if (c.eax == 0x1EE3F374u) goto loc_0054C148;  // 0054C631 jz 0x0054C148
    ua = c.eax; ub = 0x1FBF2135u;  // 0054C637 cmp eax, 0x1FBF2135
            goto loc_0054C23A;  // 0054C63C jmp 0x0054C23A
        }
        if (c.eax <= 0x227464A0u) {  // 0054C646 jnbe 0x0054C690
            if (c.eax == 0x227464A0u) goto loc_0054C148;  // 0054C648 jz 0x0054C148
            if (c.eax <= 0x22282CA0u) {  // 0054C653 jnbe 0x0054C67B
                if (c.eax == 0x22282CA0u) goto loc_0054C240;  // 0054C655 jz 0x0054C240
                if (c.eax == 0x210B183Cu) goto loc_0054C240;  // 0054C660 jz 0x0054C240
                if (c.eax == 0x217D7784u) goto loc_0054C2FF;  // 0054C66B jz 0x0054C2FF
    ua = c.eax; ub = 0x2181000Bu;  // 0054C671 cmp eax, 0x2181000B
                goto loc_0054C3F6;  // 0054C676 jmp 0x0054C3F6
            }
            if (c.eax == 0x2263CE3Du) goto loc_0054C148;  // 0054C680 jz 0x0054C148
    ua = c.eax; ub = 0x2266F963u;  // 0054C686 cmp eax, 0x2266F963
            goto loc_0054C146;  // 0054C68B jmp 0x0054C146
        }
        if (c.eax <= 0x230139DEu) {  // 0054C695 jnbe 0x0054C6BD
            if (c.eax == 0x230139DEu) goto loc_0054C0F1;  // 0054C697 jz 0x0054C0F1
            if (c.eax == 0x22950D34u) goto loc_0054C240;  // 0054C6A2 jz 0x0054C240
            if (c.eax == 0x2297B461u) goto loc_0054C2BC;  // 0054C6AD jz 0x0054C2BC
    ua = c.eax; ub = 0x22CB4CDDu;  // 0054C6B3 cmp eax, 0x22CB4CDD
            goto loc_0054C23A;  // 0054C6B8 jmp 0x0054C23A
        }
        if (c.eax == 0x236FC839u) goto loc_0054C71A;  // 0054C6C2 jz 0x0054C71A
    ua = c.eax; ub = 0x257ACBA4u;  // 0054C6C4 cmp eax, 0x257ACBA4
        goto loc_0054C146;  // 0054C6C9 jmp 0x0054C146
    }
    if (c.eax > 0x2D7DB3F6u) goto loc_0054C7E7;  // 0054C6D3 jnbe 0x0054C7E7
    if (c.eax == 0x2D7DB3F6u) goto loc_0054C0F1;  // 0054C6D9 jz 0x0054C0F1
    if (c.eax > 0x28667A5Bu) goto loc_0054C76C;  // 0054C6E4 jnbe 0x0054C76C
    if (c.eax == 0x28667A5Bu) goto loc_0054C71A;  // 0054C6EA jz 0x0054C71A
    if (c.eax > 0x27ED5A85u) goto loc_0054C757;  // 0054C6F1 jnbe 0x0054C757
    if (c.eax == 0x27ED5A85u) goto loc_0054C148;  // 0054C6F3 jz 0x0054C148
    if (c.eax == 0x262B2A4Bu) goto loc_0054C2FF;  // 0054C6FE jz 0x0054C2FF
    if (c.eax == 0x2663B762u) goto loc_0054C148;  // 0054C709 jz 0x0054C148
    ua = c.eax; ub = 0x27CC2178u;  // 0054C70F cmp eax, 0x27CC2178
loc_0054C714:
    if (ua != ub) goto loc_0054C180;  // 0054C714 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054C71A:
    c.eax = R32(c.esp + 0x8u);  // 0054C71A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054C720 jz 0x0054C728
        W32(c.eax, 0x0u);  // 0054C722 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054C728 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054C72E jz 0x0054C736
        W32(c.eax, 0x458F30u);  // 0054C730 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054C736 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054C73C jz 0x0054C744
        W32(c.eax, 0x0u);  // 0054C73E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054C744 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054C74A jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054C750 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054C756 ret
loc_0054C757:
    if (c.eax == 0x27F6BBD8u) goto loc_0054C148;  // 0054C75C jz 0x0054C148
    ua = c.eax; ub = 0x2861269Au;  // 0054C762 cmp eax, 0x2861269A
    goto loc_0054C146;  // 0054C767 jmp 0x0054C146
loc_0054C76C:
    if (c.eax <= 0x2CD69A2Au) {  // 0054C771 jnbe 0x0054C7D2
        if (c.eax != 0x2CD69A2Au) {  // 0054C773 jz 0x0054C795
            if (c.eax == 0x28CE30A6u) goto loc_0054C240;  // 0054C77A jz 0x0054C240
            if (c.eax == 0x2A11980Eu) goto loc_0054C240;  // 0054C785 jz 0x0054C240
    ua = c.eax; ub = 0x2AFA5406u;  // 0054C78B cmp eax, 0x2AFA5406
            goto loc_0054C3F6;  // 0054C790 jmp 0x0054C3F6
        }
        c.eax = R32(c.esp + 0x8u);  // 0054C795 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0054C79B jz 0x0054C7A3
            W32(c.eax, 0x0u);  // 0054C79D mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0054C7A3 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0054C7A9 jz 0x0054C7B1
            W32(c.eax, 0x45E270u);  // 0054C7AB mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 0054C7B1 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0054C7B7 jz 0x0054C7BF
            W32(c.eax, 0x0u);  // 0054C7B9 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0054C7BF mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0054C180;  // 0054C7C5 jz 0x0054C180
        W32(c.eax, 0x45E330u);  // 0054C7CB mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0054C7D1 ret
    }
    if (c.eax == 0x2CDBAAD4u) goto loc_0054C2FF;  // 0054C7D7 jz 0x0054C2FF
    ua = c.eax; ub = 0x2D4A70B5u;  // 0054C7DD cmp eax, 0x2D4A70B5
    goto loc_0054C2B6;  // 0054C7E2 jmp 0x0054C2B6
loc_0054C7E7:
    if (c.eax <= 0x2F66B4D8u) {  // 0054C7EC jnbe 0x0054C878
        if (c.eax == 0x2F66B4D8u) goto loc_0054C148;  // 0054C7F2 jz 0x0054C148
        if (c.eax <= 0x2EECEFB8u) {  // 0054C7FD jnbe 0x0054C825
            if (c.eax == 0x2EECEFB8u) goto loc_0054C2FF;  // 0054C7FF jz 0x0054C2FF
            if (c.eax == 0x2DAE9972u) goto loc_0054C240;  // 0054C80A jz 0x0054C240
            if (c.eax == 0x2DF5BA35u) goto loc_0054C148;  // 0054C815 jz 0x0054C148
    ua = c.eax; ub = 0x2EBDBC24u;  // 0054C81B cmp eax, 0x2EBDBC24
            goto loc_0054C146;  // 0054C820 jmp 0x0054C146
        }
        if (c.eax == 0x2F2D9764u) goto loc_0054C148;  // 0054C82A jz 0x0054C148
        if (c.eax != 0x2F31323Bu) goto loc_0054C180;  // 0054C835 jnz 0x0054C180
        c.eax = R32(c.esp + 0x8u);  // 0054C83B mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0054C841 jz 0x0054C849
            W32(c.eax, 0x0u);  // 0054C843 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0054C849 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0054C84F jz 0x0054C857
            W32(c.eax, 0x458F30u);  // 0054C851 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 0054C857 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0054C85D jz 0x0054C865
            W32(c.eax, 0x0u);  // 0054C85F mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0054C865 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0054C180;  // 0054C86B jz 0x0054C180
        W32(c.eax, 0x458EC0u);  // 0054C871 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 0054C877 ret
    }
    if (c.eax <= 0x31AAF853u) {  // 0054C87D jnbe 0x0054C8A5
        if (c.eax == 0x31AAF853u) goto loc_0054C71A;  // 0054C87F jz 0x0054C71A
        if (c.eax == 0x2F68C7A5u) goto loc_0054C71A;  // 0054C88A jz 0x0054C71A
        if (c.eax == 0x30248704u) goto loc_0054C0F1;  // 0054C895 jz 0x0054C0F1
    ua = c.eax; ub = 0x31A2EBC9u;  // 0054C89B cmp eax, 0x31A2EBC9
        goto loc_0054C23A;  // 0054C8A0 jmp 0x0054C23A
    }
    if (c.eax == 0x32222D6Eu) goto loc_0054C148;  // 0054C8AA jz 0x0054C148
    ua = c.eax; ub = 0x32292CF8u;  // 0054C8B0 cmp eax, 0x32292CF8
    goto loc_0054C146;  // 0054C8B5 jmp 0x0054C146
loc_0054C8BA:
    if (c.eax > 0x64D387A6u) goto loc_0054CBCC;  // 0054C8BF jnbe 0x0054CBCC
    if (c.eax == 0x64D387A6u) goto loc_0054C240;  // 0054C8C5 jz 0x0054C240
    if (c.eax <= 0x4CED49F6u) {  // 0054C8D0 jnbe 0x0054CA1A
        if (c.eax == 0x4CED49F6u) goto loc_0054C054;  // 0054C8D6 jz 0x0054C054
        if (c.eax <= 0x41A849D7u) {  // 0054C8E1 jnbe 0x0054C989
            if (c.eax == 0x41A849D7u) goto loc_0054C240;  // 0054C8E7 jz 0x0054C240
            if (c.eax <= 0x3873520Au) {  // 0054C8F2 jnbe 0x0054C947
                if (c.eax == 0x3873520Au) goto loc_0054C2BC;  // 0054C8F4 jz 0x0054C2BC
                if (c.eax <= 0x35EE66AFu) {  // 0054C8FF jnbe 0x0054C927
                    if (c.eax == 0x35EE66AFu) goto loc_0054C2BC;  // 0054C901 jz 0x0054C2BC
                    if (c.eax == 0x33A4EA6Cu) goto loc_0054C148;  // 0054C90C jz 0x0054C148
                    if (c.eax == 0x34314719u) goto loc_0054C2FF;  // 0054C917 jz 0x0054C2FF
    ua = c.eax; ub = 0x358AD77Bu;  // 0054C91D cmp eax, 0x358AD77B
                    goto loc_0054C3F6;  // 0054C922 jmp 0x0054C3F6
                }
                if (c.eax == 0x35F3ABC6u) goto loc_0054C240;  // 0054C92C jz 0x0054C240
                if (c.eax == 0x380A75C4u) goto loc_0054C148;  // 0054C937 jz 0x0054C148
    ua = c.eax; ub = 0x384AD510u;  // 0054C93D cmp eax, 0x384AD510
                goto loc_0054C34C;  // 0054C942 jmp 0x0054C34C
            }
            if (c.eax <= 0x3DBA7DEAu) {  // 0054C94C jnbe 0x0054C974
                if (c.eax == 0x3DBA7DEAu) goto loc_0054C2BC;  // 0054C94E jz 0x0054C2BC
                if (c.eax == 0x3A6C2307u) goto loc_0054C2FF;  // 0054C959 jz 0x0054C2FF
                if (c.eax == 0x3BFCF651u) goto loc_0054C240;  // 0054C964 jz 0x0054C240
    ua = c.eax; ub = 0x3D130364u;  // 0054C96A cmp eax, 0x3D130364
                goto loc_0054C0EB;  // 0054C96F jmp 0x0054C0EB
            }
            if (c.eax == 0x3FD9BE84u) goto loc_0054C3FC;  // 0054C979 jz 0x0054C3FC
    ua = c.eax; ub = 0x41A569D7u;  // 0054C97F cmp eax, 0x41A569D7
            goto loc_0054C2B6;  // 0054C984 jmp 0x0054C2B6
        }
        if (c.eax <= 0x4A3B5A6Cu) {  // 0054C98E jnbe 0x0054C9D8
            if (c.eax == 0x4A3B5A6Cu) goto loc_0054C148;  // 0054C990 jz 0x0054C148
            if (c.eax <= 0x46861906u) {  // 0054C99B jnbe 0x0054C9C3
                if (c.eax == 0x46861906u) goto loc_0054C240;  // 0054C99D jz 0x0054C240
                if (c.eax == 0x4225D5C5u) goto loc_0054C71A;  // 0054C9A8 jz 0x0054C71A
                if (c.eax == 0x42F377F3u) goto loc_0054C3FC;  // 0054C9B3 jz 0x0054C3FC
    ua = c.eax; ub = 0x460BF109u;  // 0054C9B9 cmp eax, 0x460BF109
                goto loc_0054C146;  // 0054C9BE jmp 0x0054C146
            }
            if (c.eax == 0x474F5086u) goto loc_0054C1C8;  // 0054C9C8 jz 0x0054C1C8
    ua = c.eax; ub = 0x484FD687u;  // 0054C9CE cmp eax, 0x484FD687
            goto loc_0054C146;  // 0054C9D3 jmp 0x0054C146
        }
        if (c.eax <= 0x4C5A47B9u) {  // 0054C9DD jnbe 0x0054CA05
            if (c.eax == 0x4C5A47B9u) goto loc_0054C148;  // 0054C9DF jz 0x0054C148
            if (c.eax == 0x4A61E3FBu) goto loc_0054C2FF;  // 0054C9EA jz 0x0054C2FF
            if (c.eax == 0x4AF51227u) goto loc_0054C148;  // 0054C9F5 jz 0x0054C148
    ua = c.eax; ub = 0x4B1FAFE5u;  // 0054C9FB cmp eax, 0x4B1FAFE5
            goto loc_0054C146;  // 0054CA00 jmp 0x0054C146
        }
        if (c.eax == 0x4C7E3571u) goto loc_0054C148;  // 0054CA0A jz 0x0054C148
    ua = c.eax; ub = 0x4C9E9556u;  // 0054CA10 cmp eax, 0x4C9E9556
        goto loc_0054C714;  // 0054CA15 jmp 0x0054C714
    }
    if (c.eax > 0x599FDCF6u) goto loc_0054CB3B;  // 0054CA1F jnbe 0x0054CB3B
    if (c.eax == 0x599FDCF6u) goto loc_0054C148;  // 0054CA25 jz 0x0054C148
    if (c.eax > 0x54E90118u) goto loc_0054CAF9;  // 0054CA30 jnbe 0x0054CAF9
    if (c.eax == 0x54E90118u) goto loc_0054C148;  // 0054CA36 jz 0x0054C148
    if (c.eax > 0x512D9463u) goto loc_0054CAE4;  // 0054CA41 jnbe 0x0054CAE4
    if (c.eax == 0x512D9463u) goto loc_0054CAA7;  // 0054CA47 jz 0x0054CAA7
    if (c.eax == 0x4D917BA7u) goto loc_0054C148;  // 0054CA4E jz 0x0054C148
    if (c.eax == 0x4DE32B74u) goto loc_0054C3FC;  // 0054CA59 jz 0x0054C3FC
    if (c.eax != 0x4F7C0A56u) goto loc_0054C180;  // 0054CA64 jnz 0x0054C180
loc_0054CA6A:
    c.eax = R32(c.esp + 0x8u);  // 0054CA6A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054CA70 jz 0x0054CA78
        W32(c.eax, 0x0u);  // 0054CA72 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054CA78 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054CA7E jz 0x0054CA86
        W32(c.eax, 0x45D030u);  // 0054CA80 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 0054CA86 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054CA8C jz 0x0054CA94
        W32(c.eax, 0x0u);  // 0054CA8E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054CA94 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054CA9A jz 0x0054C180
    W32(c.eax, 0x45E330u);  // 0054CAA0 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0054CAA6 ret
loc_0054CAA7:
    c.eax = R32(c.esp + 0x8u);  // 0054CAA7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054CAAD jz 0x0054CAB5
        W32(c.eax, 0x0u);  // 0054CAAF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054CAB5 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054CABB jz 0x0054CAC3
        W32(c.eax, 0x45E1B0u);  // 0054CABD mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 0054CAC3 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054CAC9 jz 0x0054CAD1
        W32(c.eax, 0x0u);  // 0054CACB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054CAD1 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054CAD7 jz 0x0054C180
    W32(c.eax, 0x45E330u);  // 0054CADD mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0054CAE3 ret
loc_0054CAE4:
    if (c.eax == 0x515816FAu) goto loc_0054C2BC;  // 0054CAE9 jz 0x0054C2BC
    ua = c.eax; ub = 0x521B4BF0u;  // 0054CAEF cmp eax, 0x521B4BF0
    goto loc_0054C146;  // 0054CAF4 jmp 0x0054C146
loc_0054CAF9:
    if (c.eax <= 0x5597AE36u) {  // 0054CAFE jnbe 0x0054CB26
        if (c.eax == 0x5597AE36u) goto loc_0054C2FF;  // 0054CB00 jz 0x0054C2FF
        if (c.eax == 0x552CFCABu) goto loc_0054C2FF;  // 0054CB0B jz 0x0054C2FF
        if (c.eax == 0x5553515Du) goto loc_0054C71A;  // 0054CB16 jz 0x0054C71A
    ua = c.eax; ub = 0x55576ED6u;  // 0054CB1C cmp eax, 0x55576ED6
        goto loc_0054C23A;  // 0054CB21 jmp 0x0054C23A
    }
    if (c.eax == 0x56AED3DAu) goto loc_0054C148;  // 0054CB2B jz 0x0054C148
    ua = c.eax; ub = 0x58489939u;  // 0054CB31 cmp eax, 0x58489939
    goto loc_0054C23A;  // 0054CB36 jmp 0x0054C23A
loc_0054CB3B:
    if (c.eax <= 0x6067ECE3u) {  // 0054CB40 jnbe 0x0054CB8A
        if (c.eax == 0x6067ECE3u) goto loc_0054C148;  // 0054CB42 jz 0x0054C148
        if (c.eax <= 0x5F01D656u) {  // 0054CB4D jnbe 0x0054CB75
            if (c.eax == 0x5F01D656u) goto loc_0054C148;  // 0054CB4F jz 0x0054C148
            if (c.eax == 0x59CB9DD1u) goto loc_0054C3FC;  // 0054CB5A jz 0x0054C3FC
            if (c.eax == 0x5CD3D8B8u) goto loc_0054C148;  // 0054CB65 jz 0x0054C148
    ua = c.eax; ub = 0x5E1A2A0Cu;  // 0054CB6B cmp eax, 0x5E1A2A0C
            goto loc_0054C146;  // 0054CB70 jmp 0x0054C146
        }
        if (c.eax == 0x60046515u) goto loc_0054C148;  // 0054CB7A jz 0x0054C148
    ua = c.eax; ub = 0x602384D4u;  // 0054CB80 cmp eax, 0x602384D4
        goto loc_0054C2F9;  // 0054CB85 jmp 0x0054C2F9
    }
    if (c.eax <= 0x629AFC27u) {  // 0054CB8F jnbe 0x0054CBB7
        if (c.eax == 0x629AFC27u) goto loc_0054C148;  // 0054CB91 jz 0x0054C148
        if (c.eax == 0x60A41C54u) goto loc_0054C148;  // 0054CB9C jz 0x0054C148
        if (c.eax == 0x60D7DF22u) goto loc_0054C148;  // 0054CBA7 jz 0x0054C148
    ua = c.eax; ub = 0x62271501u;  // 0054CBAD cmp eax, 0x62271501
        goto loc_0054C146;  // 0054CBB2 jmp 0x0054C146
    }
    if (c.eax == 0x62B73B4Du) goto loc_0054C2FF;  // 0054CBBC jz 0x0054C2FF
    ua = c.eax; ub = 0x644536D0u;  // 0054CBC2 cmp eax, 0x644536D0
    goto loc_0054C146;  // 0054CBC7 jmp 0x0054C146
loc_0054CBCC:
    if (c.eax <= 0x75C85F71u) {  // 0054CBD1 jnbe 0x0054CD54
        if (c.eax == 0x75C85F71u) goto loc_0054C2FF;  // 0054CBD7 jz 0x0054C2FF
        if (c.eax <= 0x6DCB7C56u) {  // 0054CBE2 jnbe 0x0054CCC3
            if (c.eax == 0x6DCB7C56u) goto loc_0054C1C8;  // 0054CBE8 jz 0x0054C1C8
            if (c.eax <= 0x6937C3B9u) {  // 0054CBF3 jnbe 0x0054CC48
                if (c.eax == 0x6937C3B9u) goto loc_0054C2BC;  // 0054CBF5 jz 0x0054C2BC
                if (c.eax <= 0x66A44409u) {  // 0054CC00 jnbe 0x0054CC28
                    if (c.eax == 0x66A44409u) goto loc_0054C0F1;  // 0054CC02 jz 0x0054C0F1
                    if (c.eax == 0x65637EE2u) goto loc_0054DA38;  // 0054CC0D jz 0x0054DA38
                    if (c.eax == 0x6671D055u) goto loc_0054C71A;  // 0054CC18 jz 0x0054C71A
    ua = c.eax; ub = 0x66973BEEu;  // 0054CC1E cmp eax, 0x66973BEE
                    goto loc_0054C0EB;  // 0054CC23 jmp 0x0054C0EB
                }
                if (c.eax == 0x66DB43F0u) goto loc_0054C2BC;  // 0054CC2D jz 0x0054C2BC
                if (c.eax == 0x677E856Bu) goto loc_0054CAA7;  // 0054CC38 jz 0x0054CAA7
    ua = c.eax; ub = 0x682EA6E9u;  // 0054CC3E cmp eax, 0x682EA6E9
                goto loc_0054C0EB;  // 0054CC43 jmp 0x0054C0EB
            }
            if (c.eax <= 0x6C663F49u) {  // 0054CC4D jnbe 0x0054CCAE
                if (c.eax == 0x6C663F49u) goto loc_0054C2BC;  // 0054CC4F jz 0x0054C2BC
                if (c.eax == 0x6A80EC39u) goto loc_0054C2BC;  // 0054CC5A jz 0x0054C2BC
                if (c.eax != 0x6BD99ABBu) {  // 0054CC65 jz 0x0054CC71
    ua = c.eax; ub = 0x6C663E5Fu;  // 0054CC67 cmp eax, 0x6C663E5F
                    goto loc_0054C2B6;  // 0054CC6C jmp 0x0054C2B6
                }
                c.eax = R32(c.esp + 0x8u);  // 0054CC71 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0054CC77 jz 0x0054CC7F
                    W32(c.eax, 0x0u);  // 0054CC79 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0054CC7F mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0054CC85 jz 0x0054CC8D
                    W32(c.eax, 0x458F30u);  // 0054CC87 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0054CC8D mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0054CC93 jz 0x0054CC9B
                    W32(c.eax, 0x0u);  // 0054CC95 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0054CC9B mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0054C180;  // 0054CCA1 jz 0x0054C180
                W32(c.eax, 0x458EC0u);  // 0054CCA7 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 0054CCAD ret
            }
            if (c.eax == 0x6CFAD87Au) goto loc_0054C240;  // 0054CCB3 jz 0x0054C240
    ua = c.eax; ub = 0x6D482943u;  // 0054CCB9 cmp eax, 0x6D482943
            goto loc_0054C23A;  // 0054CCBE jmp 0x0054C23A
        }
        if (c.eax <= 0x7212D513u) {  // 0054CCC8 jnbe 0x0054CD12
            if (c.eax == 0x7212D513u) goto loc_0054C148;  // 0054CCCA jz 0x0054C148
            if (c.eax <= 0x6FF72745u) {  // 0054CCD5 jnbe 0x0054CCFD
                if (c.eax == 0x6FF72745u) goto loc_0054CFB7;  // 0054CCD7 jz 0x0054CFB7
                if (c.eax == 0x6E62EEDDu) goto loc_0054C2BC;  // 0054CCE2 jz 0x0054C2BC
                if (c.eax == 0x6E688ECDu) goto loc_0054C71A;  // 0054CCED jz 0x0054C71A
    ua = c.eax; ub = 0x6F631B0Eu;  // 0054CCF3 cmp eax, 0x6F631B0E
                goto loc_0054C3F6;  // 0054CCF8 jmp 0x0054C3F6
            }
            if (c.eax == 0x70C2E5BBu) goto loc_0054C148;  // 0054CD02 jz 0x0054C148
    ua = c.eax; ub = 0x7212D405u;  // 0054CD08 cmp eax, 0x7212D405
            goto loc_0054C146;  // 0054CD0D jmp 0x0054C146
        }
        if (c.eax <= 0x747CDE6Cu) {  // 0054CD17 jnbe 0x0054CD3F
            if (c.eax == 0x747CDE6Cu) goto loc_0054C148;  // 0054CD19 jz 0x0054C148
            if (c.eax == 0x72E59FFDu) goto loc_0054C3FC;  // 0054CD24 jz 0x0054C3FC
            if (c.eax == 0x73623F0Du) goto loc_0054C148;  // 0054CD2F jz 0x0054C148
    ua = c.eax; ub = 0x744FCCC2u;  // 0054CD35 cmp eax, 0x744FCCC2
            goto loc_0054C2F9;  // 0054CD3A jmp 0x0054C2F9
        }
        if (c.eax == 0x75545F54u) goto loc_0054C240;  // 0054CD44 jz 0x0054C240
    ua = c.eax; ub = 0x7599373Du;  // 0054CD4A cmp eax, 0x7599373D
        goto loc_0054C146;  // 0054CD4F jmp 0x0054C146
    }
    if (c.eax <= 0x7AEB941Au) {  // 0054CD59 jnbe 0x0054CDF6
        if (c.eax == 0x7AEB941Au) goto loc_0054CFB7;  // 0054CD5F jz 0x0054CFB7
        if (c.eax <= 0x7790B9A1u) {  // 0054CD6A jnbe 0x0054CDB4
            if (c.eax == 0x7790B9A1u) goto loc_0054C148;  // 0054CD6C jz 0x0054C148
            if (c.eax <= 0x77123C0Fu) {  // 0054CD77 jnbe 0x0054CD9F
                if (c.eax == 0x77123C0Fu) goto loc_0054C148;  // 0054CD79 jz 0x0054C148
                if (c.eax == 0x75F8CAEAu) goto loc_0054C240;  // 0054CD84 jz 0x0054C240
                if (c.eax == 0x764918AEu) goto loc_0054C3FC;  // 0054CD8F jz 0x0054C3FC
    ua = c.eax; ub = 0x766FE577u;  // 0054CD95 cmp eax, 0x766FE577
                goto loc_0054C2B6;  // 0054CD9A jmp 0x0054C2B6
            }
            if (c.eax == 0x77123D19u) goto loc_0054C148;  // 0054CDA4 jz 0x0054C148
    ua = c.eax; ub = 0x77749BE9u;  // 0054CDAA cmp eax, 0x77749BE9
            goto loc_0054C146;  // 0054CDAF jmp 0x0054C146
        }
        if (c.eax <= 0x7954A99Eu) {  // 0054CDB9 jnbe 0x0054CDE1
            if (c.eax == 0x7954A99Eu) goto loc_0054C148;  // 0054CDBB jz 0x0054C148
            if (c.eax == 0x77F1E6FAu) goto loc_0054C148;  // 0054CDC6 jz 0x0054C148
            if (c.eax == 0x78063481u) goto loc_0054C148;  // 0054CDD1 jz 0x0054C148
    ua = c.eax; ub = 0x788065EBu;  // 0054CDD7 cmp eax, 0x788065EB
            goto loc_0054C2F9;  // 0054CDDC jmp 0x0054C2F9
        }
        if (c.eax == 0x7A6BF1DDu) goto loc_0054C240;  // 0054CDE6 jz 0x0054C240
    ua = c.eax; ub = 0x7AB1FDF4u;  // 0054CDEC cmp eax, 0x7AB1FDF4
        goto loc_0054C146;  // 0054CDF1 jmp 0x0054C146
    }
    if (c.eax <= 0x7FA1FC35u) {  // 0054CDFB jnbe 0x0054CE45
        if (c.eax == 0x7FA1FC35u) goto loc_0054C148;  // 0054CDFD jz 0x0054C148
        if (c.eax <= 0x7C52AC8Eu) {  // 0054CE08 jnbe 0x0054CE30
            if (c.eax == 0x7C52AC8Eu) goto loc_0054C240;  // 0054CE0A jz 0x0054C240
            if (c.eax == 0x7B1E85BAu) goto loc_0054C148;  // 0054CE15 jz 0x0054C148
            if (c.eax == 0x7B74EA2Fu) goto loc_0054C148;  // 0054CE20 jz 0x0054C148
    ua = c.eax; ub = 0x7BC62F6Eu;  // 0054CE26 cmp eax, 0x7BC62F6E
            goto loc_0054C3F6;  // 0054CE2B jmp 0x0054C3F6
        }
        if (c.eax == 0x7D9F2C49u) goto loc_0054C71A;  // 0054CE35 jz 0x0054C71A
    ua = c.eax; ub = 0x7F3C9F90u;  // 0054CE3B cmp eax, 0x7F3C9F90
        goto loc_0054C146;  // 0054CE40 jmp 0x0054C146
    }
    if (c.eax <= 0x80658B23u) {  // 0054CE4A jnbe 0x0054CE72
        if (c.eax == 0x80658B23u) goto loc_0054C148;  // 0054CE4C jz 0x0054C148
        if (c.eax == 0x8007A3D3u) goto loc_0054C240;  // 0054CE57 jz 0x0054C240
        if (c.eax == 0x8035694Du) goto loc_0054C240;  // 0054CE62 jz 0x0054C240
    ua = c.eax; ub = 0x8064B64Fu;  // 0054CE68 cmp eax, 0x8064B64F
        goto loc_0054C23A;  // 0054CE6D jmp 0x0054C23A
    }
    if (c.eax == 0x807116C4u) goto loc_0054C2BC;  // 0054CE77 jz 0x0054C2BC
    ua = c.eax; ub = 0x80BDB846u;  // 0054CE7D cmp eax, 0x80BDB846
    goto loc_0054C2F9;  // 0054CE82 jmp 0x0054C2F9
loc_0054CE87:
    if (c.eax > 0xB9766E80u) goto loc_0054D46B;  // 0054CE8C jnbe 0x0054D46B
    if (c.eax == 0xB9766E80u) goto loc_0054CFB7;  // 0054CE92 jz 0x0054CFB7
    if (c.eax > 0x9ECCE58Au) goto loc_0054D169;  // 0054CE9D jnbe 0x0054D169
    if (c.eax == 0x9ECCE58Au) goto loc_0054C054;  // 0054CEA3 jz 0x0054C054
    if (c.eax > 0x916AA46Cu) goto loc_0054D036;  // 0054CEAE jnbe 0x0054D036
    if (c.eax == 0x916AA46Cu) goto loc_0054C148;  // 0054CEB4 jz 0x0054C148
    if (c.eax <= 0x85644AAAu) {  // 0054CEBF jnbe 0x0054CF63
        if (c.eax == 0x85644AAAu) goto loc_0054CA6A;  // 0054CEC5 jz 0x0054CA6A
        if (c.eax <= 0x81F1FDCBu) {  // 0054CED0 jnbe 0x0054CF25
            if (c.eax == 0x81F1FDCBu) goto loc_0054C3FC;  // 0054CED2 jz 0x0054C3FC
            if (c.eax <= 0x8135A338u) {  // 0054CEDD jnbe 0x0054CF05
                if (c.eax == 0x8135A338u) goto loc_0054C148;  // 0054CEDF jz 0x0054C148
                if (c.eax == 0x81047339u) goto loc_0054C240;  // 0054CEEA jz 0x0054C240
                if (c.eax == 0x8109A0A9u) goto loc_0054C148;  // 0054CEF5 jz 0x0054C148
    ua = c.eax; ub = 0x810BB259u;  // 0054CEFB cmp eax, 0x810BB259
                goto loc_0054C146;  // 0054CF00 jmp 0x0054C146
            }
            if (c.eax == 0x8166D37Cu) goto loc_0054C2BC;  // 0054CF0A jz 0x0054C2BC
            if (c.eax == 0x8177124Fu) goto loc_0054C148;  // 0054CF15 jz 0x0054C148
    ua = c.eax; ub = 0x81EA0DD3u;  // 0054CF1B cmp eax, 0x81EA0DD3
            goto loc_0054C23A;  // 0054CF20 jmp 0x0054C23A
        }
        if (c.eax <= 0x846E35F4u) {  // 0054CF2A jnbe 0x0054CF52
            if (c.eax == 0x846E35F4u) goto loc_0054C148;  // 0054CF2C jz 0x0054C148
            if (c.eax == 0x83048760u) goto loc_0054C240;  // 0054CF37 jz 0x0054C240
            if (c.eax == 0x838D6A89u) goto loc_0054C2BC;  // 0054CF42 jz 0x0054C2BC
    ua = c.eax; ub = 0x83CCAF2Au;  // 0054CF48 cmp eax, 0x83CCAF2A
            goto loc_0054C2F9;  // 0054CF4D jmp 0x0054C2F9
        }
        if (c.eax == 0x846E4EEAu) goto loc_0054CFB7;  // 0054CF57 jz 0x0054CFB7
    ua = c.eax; ub = 0x8473DD9Du;  // 0054CF59 cmp eax, 0x8473DD9D
        goto loc_0054C146;  // 0054CF5E jmp 0x0054C146
    }
    if (c.eax > 0x8BBE4822u) goto loc_0054CFF4;  // 0054CF68 jnbe 0x0054CFF4
    if (c.eax == 0x8BBE4822u) goto loc_0054C148;  // 0054CF6E jz 0x0054C148
    if (c.eax <= 0x8903EF3Cu) {  // 0054CF79 jnbe 0x0054CFA1
        if (c.eax == 0x8903EF3Cu) goto loc_0054C2FF;  // 0054CF7B jz 0x0054C2FF
        if (c.eax == 0x872C50BFu) goto loc_0054C148;  // 0054CF86 jz 0x0054C148
        if (c.eax == 0x88260B0Du) goto loc_0054C2FF;  // 0054CF91 jz 0x0054C2FF
    ua = c.eax; ub = 0x88C31FB5u;  // 0054CF97 cmp eax, 0x88C31FB5
        goto loc_0054C146;  // 0054CF9C jmp 0x0054C146
    }
    if (c.eax == 0x8969D6D6u) goto loc_0054C054;  // 0054CFA6 jz 0x0054C054
    ua = c.eax; ub = 0x8B05303Fu;  // 0054CFAC cmp eax, 0x8B05303F
loc_0054CFB1:
    if (ua != ub) goto loc_0054C180;  // 0054CFB1 jnz 0x0054C180 (the zero flag of the cmp or test before each way in)
loc_0054CFB7:
    c.eax = R32(c.esp + 0x8u);  // 0054CFB7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054CFBD jz 0x0054CFC5
        W32(c.eax, 0x0u);  // 0054CFBF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054CFC5 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054CFCB jz 0x0054CFD3
        W32(c.eax, 0x458E40u);  // 0054CFCD mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 0054CFD3 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054CFD9 jz 0x0054CFE1
        W32(c.eax, 0x0u);  // 0054CFDB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054CFE1 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054CFE7 jz 0x0054C180
    W32(c.eax, 0x458F20u);  // 0054CFED mov dword ptr [eax], 0x458F20
    return Ret(c);  // 0054CFF3 ret
loc_0054CFF4:
    if (c.eax <= 0x8EF2AD7Cu) {  // 0054CFF9 jnbe 0x0054D021
        if (c.eax == 0x8EF2AD7Cu) goto loc_0054C148;  // 0054CFFB jz 0x0054C148
        if (c.eax == 0x8BBF13FEu) goto loc_0054C148;  // 0054D006 jz 0x0054C148
        if (c.eax == 0x8C05EF86u) goto loc_0054C148;  // 0054D011 jz 0x0054C148
    ua = c.eax; ub = 0x8CB5047Au;  // 0054D017 cmp eax, 0x8CB5047A
        goto loc_0054C3F6;  // 0054D01C jmp 0x0054C3F6
    }
    if (c.eax == 0x900ED884u) goto loc_0054C148;  // 0054D026 jz 0x0054C148
    ua = c.eax; ub = 0x90E6CDC7u;  // 0054D02C cmp eax, 0x90E6CDC7
    goto loc_0054C714;  // 0054D031 jmp 0x0054C714
loc_0054D036:
    if (c.eax <= 0x99CA82D7u) {  // 0054D03B jnbe 0x0054D0D8
        if (c.eax == 0x99CA82D7u) goto loc_0054C240;  // 0054D041 jz 0x0054C240
        if (c.eax <= 0x95EC6A8Du) {  // 0054D04C jnbe 0x0054D096
            if (c.eax == 0x95EC6A8Du) goto loc_0054C148;  // 0054D04E jz 0x0054C148
            if (c.eax <= 0x93C3CF6Cu) {  // 0054D059 jnbe 0x0054D081
                if (c.eax == 0x93C3CF6Cu) goto loc_0054C148;  // 0054D05B jz 0x0054C148
                if (c.eax == 0x93348A05u) goto loc_0054C0F1;  // 0054D066 jz 0x0054C0F1
                if (c.eax == 0x93572AC3u) goto loc_0054C240;  // 0054D071 jz 0x0054C240
    ua = c.eax; ub = 0x93655872u;  // 0054D077 cmp eax, 0x93655872
                goto loc_0054C2B6;  // 0054D07C jmp 0x0054C2B6
            }
            if (c.eax == 0x94CE2DCBu) goto loc_0054C148;  // 0054D086 jz 0x0054C148
    ua = c.eax; ub = 0x95B9EDC3u;  // 0054D08C cmp eax, 0x95B9EDC3
            goto loc_0054C146;  // 0054D091 jmp 0x0054C146
        }
        if (c.eax <= 0x97C82B3Du) {  // 0054D09B jnbe 0x0054D0C3
            if (c.eax == 0x97C82B3Du) goto loc_0054C148;  // 0054D09D jz 0x0054C148
            if (c.eax == 0x96F9883Fu) goto loc_0054C148;  // 0054D0A8 jz 0x0054C148
            if (c.eax == 0x976440C4u) goto loc_0054C240;  // 0054D0B3 jz 0x0054C240
    ua = c.eax; ub = 0x97C730FDu;  // 0054D0B9 cmp eax, 0x97C730FD
            goto loc_0054C3F6;  // 0054D0BE jmp 0x0054C3F6
        }
        if (c.eax == 0x98B54D9Fu) goto loc_0054C2BC;  // 0054D0C8 jz 0x0054C2BC
    ua = c.eax; ub = 0x98D8D171u;  // 0054D0CE cmp eax, 0x98D8D171
        goto loc_0054C2F9;  // 0054D0D3 jmp 0x0054C2F9
    }
    if (c.eax <= 0x9AF3E4C4u) {  // 0054D0DD jnbe 0x0054D127
        if (c.eax == 0x9AF3E4C4u) goto loc_0054C0F1;  // 0054D0DF jz 0x0054C0F1
        if (c.eax <= 0x9A652FCDu) {  // 0054D0EA jnbe 0x0054D112
            if (c.eax == 0x9A652FCDu) goto loc_0054C148;  // 0054D0EC jz 0x0054C148
            if (c.eax == 0x99CB8902u) goto loc_0054C148;  // 0054D0F7 jz 0x0054C148
            if (c.eax == 0x99CCF0CCu) goto loc_0054C148;  // 0054D102 jz 0x0054C148
    ua = c.eax; ub = 0x9A44DF1Eu;  // 0054D108 cmp eax, 0x9A44DF1E
            goto loc_0054C2B6;  // 0054D10D jmp 0x0054C2B6
        }
        if (c.eax == 0x9A7145F5u) goto loc_0054C0F1;  // 0054D117 jz 0x0054C0F1
    ua = c.eax; ub = 0x9AEC9C1Au;  // 0054D11D cmp eax, 0x9AEC9C1A
        goto loc_0054C146;  // 0054D122 jmp 0x0054C146
    }
    if (c.eax <= 0x9DC74345u) {  // 0054D12C jnbe 0x0054D154
        if (c.eax == 0x9DC74345u) goto loc_0054C0F1;  // 0054D12E jz 0x0054C0F1
        if (c.eax == 0x9C0E3C3Du) goto loc_0054C148;  // 0054D139 jz 0x0054C148
        if (c.eax == 0x9C1519ACu) goto loc_0054C240;  // 0054D144 jz 0x0054C240
    ua = c.eax; ub = 0x9CAD0B77u;  // 0054D14A cmp eax, 0x9CAD0B77
        goto loc_0054C146;  // 0054D14F jmp 0x0054C146
    }
    if (c.eax == 0x9E1842ADu) goto loc_0054C2FF;  // 0054D159 jz 0x0054C2FF
    ua = c.eax; ub = 0x9E8B61C4u;  // 0054D15F cmp eax, 0x9E8B61C4
    goto loc_0054C23A;  // 0054D164 jmp 0x0054C23A
loc_0054D169:
    if (c.eax <= 0xAEAE4E0Bu) {  // 0054D16E jnbe 0x0054D338
        if (c.eax != 0xAEAE4E0Bu) {  // 0054D174 jz 0x0054D2FB
            if (c.eax <= 0xA3B8E90Eu) {  // 0054D17F jnbe 0x0054D26A
                if (c.eax == 0xA3B8E90Eu) goto loc_0054C2BC;  // 0054D185 jz 0x0054C2BC
                if (c.eax <= 0xA1763CC1u) {  // 0054D190 jnbe 0x0054D222
                    if (c.eax == 0xA1763CC1u) goto loc_0054C240;  // 0054D196 jz 0x0054C240
                    if (c.eax <= 0xA066A2F6u) {  // 0054D1A1 jnbe 0x0054D202
                        if (c.eax == 0xA066A2F6u) goto loc_0054C240;  // 0054D1A3 jz 0x0054C240
                        if (c.eax != 0x9EF08B23u) {  // 0054D1AE jz 0x0054D1C5
                            if (c.eax == 0x9F19950Cu) goto loc_0054C240;  // 0054D1B5 jz 0x0054C240
    ua = c.eax; ub = 0xA027AABFu;  // 0054D1BB cmp eax, 0xA027AABF
                            goto loc_0054C146;  // 0054D1C0 jmp 0x0054C146
                        }
                        c.eax = R32(c.esp + 0x8u);  // 0054D1C5 mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 0054D1CB jz 0x0054D1D3
                            W32(c.eax, 0x0u);  // 0054D1CD mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 0054D1D3 mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 0054D1D9 jz 0x0054D1E1
                            W32(c.eax, 0x45E1B0u);  // 0054D1DB mov dword ptr [eax], 0x45E1B0
                        }
                        c.eax = R32(c.esp + 0x10u);  // 0054D1E1 mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 0054D1E7 jz 0x0054D1EF
                            W32(c.eax, 0x0u);  // 0054D1E9 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 0054D1EF mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_0054C180;  // 0054D1F5 jz 0x0054C180
                        W32(c.eax, 0x45E330u);  // 0054D1FB mov dword ptr [eax], 0x45E330
                        return Ret(c);  // 0054D201 ret
                    }
                    if (c.eax == 0xA0A79061u) goto loc_0054C148;  // 0054D207 jz 0x0054C148
                    if (c.eax == 0xA1635522u) goto loc_0054C2FF;  // 0054D212 jz 0x0054C2FF
    ua = c.eax; ub = 0xA171373Fu;  // 0054D218 cmp eax, 0xA171373F
                    goto loc_0054C2B6;  // 0054D21D jmp 0x0054C2B6
                }
                if (c.eax <= 0xA287DC52u) {  // 0054D227 jnbe 0x0054D24F
                    if (c.eax == 0xA287DC52u) goto loc_0054C2FF;  // 0054D229 jz 0x0054C2FF
                    if (c.eax == 0xA1930943u) goto loc_0054C148;  // 0054D234 jz 0x0054C148
                    if (c.eax == 0xA22FA6BAu) goto loc_0054C2BC;  // 0054D23F jz 0x0054C2BC
    ua = c.eax; ub = 0xA264FBF5u;  // 0054D245 cmp eax, 0xA264FBF5
                    goto loc_0054C23A;  // 0054D24A jmp 0x0054C23A
                }
                if (c.eax == 0xA31C116Eu) goto loc_0054C148;  // 0054D254 jz 0x0054C148
                if (c.eax != 0xA33A251Du) goto loc_0054C180;  // 0054D25F jnz 0x0054C180
                goto loc_0054C1C8;  // 0054D265 jmp 0x0054C1C8
            }
            if (c.eax <= 0xAA3CDDDEu) {  // 0054D26F jnbe 0x0054D2B9
                if (c.eax == 0xAA3CDDDEu) goto loc_0054C2FF;  // 0054D271 jz 0x0054C2FF
                if (c.eax <= 0xA8CD6CB7u) {  // 0054D27C jnbe 0x0054D2A4
                    if (c.eax == 0xA8CD6CB7u) goto loc_0054C148;  // 0054D27E jz 0x0054C148
                    if (c.eax == 0xA3D681E3u) goto loc_0054C240;  // 0054D289 jz 0x0054C240
                    if (c.eax == 0xA78B2C24u) goto loc_0054DA38;  // 0054D294 jz 0x0054DA38
    ua = c.eax; ub = 0xA7AD4A18u;  // 0054D29A cmp eax, 0xA7AD4A18
                    goto loc_0054C146;  // 0054D29F jmp 0x0054C146
                }
                if (c.eax == 0xA8CE4655u) goto loc_0054C148;  // 0054D2A9 jz 0x0054C148
    ua = c.eax; ub = 0xAA35A0B5u;  // 0054D2AF cmp eax, 0xAA35A0B5
                goto loc_0054C146;  // 0054D2B4 jmp 0x0054C146
            }
            if (c.eax <= 0xAC91E5FBu) {  // 0054D2BE jnbe 0x0054D2E6
                if (c.eax == 0xAC91E5FBu) goto loc_0054C148;  // 0054D2C0 jz 0x0054C148
                if (c.eax == 0xAA7E54B7u) goto loc_0054C148;  // 0054D2CB jz 0x0054C148
                if (c.eax == 0xABC1DF0Au) goto loc_0054C148;  // 0054D2D6 jz 0x0054C148
    ua = c.eax; ub = 0xAC835695u;  // 0054D2DC cmp eax, 0xAC835695
                goto loc_0054C2F9;  // 0054D2E1 jmp 0x0054C2F9
            }
            if (c.eax == 0xAD6D6FD5u) goto loc_0054C148;  // 0054D2EB jz 0x0054C148
    ua = c.eax; ub = 0xAD8F34A0u;  // 0054D2F1 cmp eax, 0xAD8F34A0
            goto loc_0054C146;  // 0054D2F6 jmp 0x0054C146
        }
        c.eax = R32(c.esp + 0x8u);  // 0054D2FB mov eax, [esp+0x08]
        if (c.eax != 0) {  // 0054D301 jz 0x0054D309
            W32(c.eax, 0x0u);  // 0054D303 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0054D309 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0054D30F jz 0x0054D317
            W32(c.eax, 0x45E2D0u);  // 0054D311 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 0054D317 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 0054D31D jz 0x0054D325
            W32(c.eax, 0x0u);  // 0054D31F mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0054D325 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0054C180;  // 0054D32B jz 0x0054C180
        W32(c.eax, 0x45E330u);  // 0054D331 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0054D337 ret
    }
    if (c.eax <= 0xB3845CC4u) {  // 0054D33D jnbe 0x0054D3DA
        if (c.eax == 0xB3845CC4u) goto loc_0054C2BC;  // 0054D343 jz 0x0054C2BC
        if (c.eax <= 0xB0996BDCu) {  // 0054D34E jnbe 0x0054D398
            if (c.eax == 0xB0996BDCu) goto loc_0054C054;  // 0054D350 jz 0x0054C054
            if (c.eax <= 0xAF6FD78Fu) {  // 0054D35B jnbe 0x0054D383
                if (c.eax == 0xAF6FD78Fu) goto loc_0054C71A;  // 0054D35D jz 0x0054C71A
                if (c.eax == 0xAEB1527Du) goto loc_0054C0F1;  // 0054D368 jz 0x0054C0F1
                if (c.eax == 0xAEE44119u) goto loc_0054DA38;  // 0054D373 jz 0x0054DA38
    ua = c.eax; ub = 0xAEE61F94u;  // 0054D379 cmp eax, 0xAEE61F94
                goto loc_0054C23A;  // 0054D37E jmp 0x0054C23A
            }
            if (c.eax == 0xAFF32D79u) goto loc_0054C240;  // 0054D388 jz 0x0054C240
    ua = c.eax; ub = 0xAFF9C3B8u;  // 0054D38E cmp eax, 0xAFF9C3B8
            goto loc_0054C2B6;  // 0054D393 jmp 0x0054C2B6
        }
        if (c.eax <= 0xB2F8556Fu) {  // 0054D39D jnbe 0x0054D3C5
            if (c.eax == 0xB2F8556Fu) goto loc_0054C2FF;  // 0054D39F jz 0x0054C2FF
            if (c.eax == 0xB13F0C5Eu) goto loc_0054C240;  // 0054D3AA jz 0x0054C240
            if (c.eax == 0xB1812439u) goto loc_0054C0F1;  // 0054D3B5 jz 0x0054C0F1
    ua = c.eax; ub = 0xB217897Fu;  // 0054D3BB cmp eax, 0xB217897F
            goto loc_0054CFB1;  // 0054D3C0 jmp 0x0054CFB1
        }
        if (c.eax == 0xB31E91B0u) goto loc_0054C148;  // 0054D3CA jz 0x0054C148
    ua = c.eax; ub = 0xB330B301u;  // 0054D3D0 cmp eax, 0xB330B301
        goto loc_0054C146;  // 0054D3D5 jmp 0x0054C146
    }
    if (c.eax <= 0xB6ABDC5Eu) {  // 0054D3DF jnbe 0x0054D429
        if (c.eax == 0xB6ABDC5Eu) goto loc_0054C240;  // 0054D3E1 jz 0x0054C240
        if (c.eax <= 0xB5EF42C3u) {  // 0054D3EC jnbe 0x0054D414
            if (c.eax == 0xB5EF42C3u) goto loc_0054C148;  // 0054D3EE jz 0x0054C148
            if (c.eax == 0xB42C3B83u) goto loc_0054C148;  // 0054D3F9 jz 0x0054C148
            if (c.eax == 0xB5B3A1F8u) goto loc_0054C148;  // 0054D404 jz 0x0054C148
    ua = c.eax; ub = 0xB5EA7CDFu;  // 0054D40A cmp eax, 0xB5EA7CDF
            goto loc_0054C146;  // 0054D40F jmp 0x0054C146
        }
        if (c.eax == 0xB61A7388u) goto loc_0054C148;  // 0054D419 jz 0x0054C148
    ua = c.eax; ub = 0xB66101F1u;  // 0054D41F cmp eax, 0xB66101F1
        goto loc_0054C146;  // 0054D424 jmp 0x0054C146
    }
    if (c.eax <= 0xB89AEC99u) {  // 0054D42E jnbe 0x0054D456
        if (c.eax == 0xB89AEC99u) goto loc_0054CA6A;  // 0054D430 jz 0x0054CA6A
        if (c.eax == 0xB7F3F874u) goto loc_0054C3FC;  // 0054D43B jz 0x0054C3FC
        if (c.eax == 0xB873524Fu) goto loc_0054C2BC;  // 0054D446 jz 0x0054C2BC
    ua = c.eax; ub = 0xB8826C68u;  // 0054D44C cmp eax, 0xB8826C68
        goto loc_0054C146;  // 0054D451 jmp 0x0054C146
    }
    if (c.eax == 0xB8E86881u) goto loc_0054C0F1;  // 0054D45B jz 0x0054C0F1
    ua = c.eax; ub = 0xB8EAFADDu;  // 0054D461 cmp eax, 0xB8EAFADD
    goto loc_0054C23A;  // 0054D466 jmp 0x0054C23A
loc_0054D46B:
    if (c.eax <= 0xDCE273FBu) {  // 0054D470 jnbe 0x0054D779
        if (c.eax == 0xDCE273FBu) goto loc_0054C3FC;  // 0054D476 jz 0x0054C3FC
        if (c.eax <= 0xC904BB71u) {  // 0054D481 jnbe 0x0054D646
            if (c.eax == 0xC904BB71u) goto loc_0054C148;  // 0054D487 jz 0x0054C148
            if (c.eax <= 0xC0F54BD3u) {  // 0054D492 jnbe 0x0054D53A
                if (c.eax == 0xC0F54BD3u) goto loc_0054C2FF;  // 0054D498 jz 0x0054C2FF
                if (c.eax <= 0xBF1ECAAAu) {  // 0054D4A3 jnbe 0x0054D4F8
                    if (c.eax == 0xBF1ECAAAu) goto loc_0054C240;  // 0054D4A5 jz 0x0054C240
                    if (c.eax <= 0xBB86CAB1u) {  // 0054D4B0 jnbe 0x0054D4D8
                        if (c.eax == 0xBB86CAB1u) goto loc_0054C148;  // 0054D4B2 jz 0x0054C148
                        if (c.eax == 0xB9CA76FBu) goto loc_0054C148;  // 0054D4BD jz 0x0054C148
                        if (c.eax == 0xBAD1EF6Du) goto loc_0054C3FC;  // 0054D4C8 jz 0x0054C3FC
    ua = c.eax; ub = 0xBB50E708u;  // 0054D4CE cmp eax, 0xBB50E708
                        goto loc_0054C3F6;  // 0054D4D3 jmp 0x0054C3F6
                    }
                    if (c.eax == 0xBE149B8Cu) goto loc_0054C2BC;  // 0054D4DD jz 0x0054C2BC
                    if (c.eax == 0xBE5F9A9Fu) goto loc_0054C148;  // 0054D4E8 jz 0x0054C148
    ua = c.eax; ub = 0xBE944753u;  // 0054D4EE cmp eax, 0xBE944753
                    goto loc_0054C2F9;  // 0054D4F3 jmp 0x0054C2F9
                }
                if (c.eax <= 0xC0BB2676u) {  // 0054D4FD jnbe 0x0054D525
                    if (c.eax == 0xC0BB2676u) goto loc_0054C2FF;  // 0054D4FF jz 0x0054C2FF
                    if (c.eax == 0xBF9DC6E4u) goto loc_0054C148;  // 0054D50A jz 0x0054C148
                    if (c.eax == 0xBFC60F36u) goto loc_0054C3FC;  // 0054D515 jz 0x0054C3FC
    ua = c.eax; ub = 0xC07C63AAu;  // 0054D51B cmp eax, 0xC07C63AA
                    goto loc_0054C146;  // 0054D520 jmp 0x0054C146
                }
                if (c.eax == 0xC0F54BD1u) goto loc_0054C2FF;  // 0054D52A jz 0x0054C2FF
    ua = c.eax; ub = 0xC0F54BD2u;  // 0054D530 cmp eax, 0xC0F54BD2
                goto loc_0054C2F9;  // 0054D535 jmp 0x0054C2F9
            }
            if (c.eax <= 0xC51219A9u) {  // 0054D53F jnbe 0x0054D604
                if (c.eax == 0xC51219A9u) goto loc_0054C71A;  // 0054D545 jz 0x0054C71A
                if (c.eax <= 0xC3F4BDFCu) {  // 0054D550 jnbe 0x0054D578
                    if (c.eax == 0xC3F4BDFCu) goto loc_0054DA38;  // 0054D552 jz 0x0054DA38
                    if (c.eax == 0xC0F54BD4u) goto loc_0054C2FF;  // 0054D55D jz 0x0054C2FF
                    if (c.eax == 0xC25F482Cu) goto loc_0054C240;  // 0054D568 jz 0x0054C240
    ua = c.eax; ub = 0xC271A9CFu;  // 0054D56E cmp eax, 0xC271A9CF
                    goto loc_0054C23A;  // 0054D573 jmp 0x0054C23A
                }
                if (c.eax != 0xC4813666u) {  // 0054D57D jz 0x0054D5C7
                    if (c.eax != 0xC511E266u) goto loc_0054C180;  // 0054D584 jnz 0x0054C180
                    c.eax = R32(c.esp + 0x8u);  // 0054D58A mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 0054D590 jz 0x0054D598
                        W32(c.eax, 0x0u);  // 0054D592 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 0054D598 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 0054D59E jz 0x0054D5A6
                        W32(c.eax, 0x458F30u);  // 0054D5A0 mov dword ptr [eax], 0x458F30
                    }
                    c.eax = R32(c.esp + 0x10u);  // 0054D5A6 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 0054D5AC jz 0x0054D5B4
                        W32(c.eax, 0x0u);  // 0054D5AE mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 0054D5B4 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_0054C180;  // 0054D5BA jz 0x0054C180
                    W32(c.eax, 0x458EC0u);  // 0054D5C0 mov dword ptr [eax], 0x458EC0
                    return Ret(c);  // 0054D5C6 ret
                }
                c.eax = R32(c.esp + 0x8u);  // 0054D5C7 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0054D5CD jz 0x0054D5D5
                    W32(c.eax, 0x0u);  // 0054D5CF mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0054D5D5 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0054D5DB jz 0x0054D5E3
                    W32(c.eax, 0x458EF0u);  // 0054D5DD mov dword ptr [eax], 0x458EF0
                }
                c.eax = R32(c.esp + 0x10u);  // 0054D5E3 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0054D5E9 jz 0x0054D5F1
                    W32(c.eax, 0x0u);  // 0054D5EB mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0054D5F1 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0054C180;  // 0054D5F7 jz 0x0054C180
                W32(c.eax, 0x458F20u);  // 0054D5FD mov dword ptr [eax], 0x458F20
                return Ret(c);  // 0054D603 ret
            }
            if (c.eax <= 0xC786FA48u) {  // 0054D609 jnbe 0x0054D631
                if (c.eax == 0xC786FA48u) goto loc_0054C148;  // 0054D60B jz 0x0054C148
                if (c.eax == 0xC548BCB7u) goto loc_0054C054;  // 0054D616 jz 0x0054C054
                if (c.eax == 0xC54B0523u) goto loc_0054C2FF;  // 0054D621 jz 0x0054C2FF
    ua = c.eax; ub = 0xC6C08C3Fu;  // 0054D627 cmp eax, 0xC6C08C3F
                goto loc_0054C146;  // 0054D62C jmp 0x0054C146
            }
            if (c.eax == 0xC8B638D8u) goto loc_0054C2BC;  // 0054D636 jz 0x0054C2BC
    ua = c.eax; ub = 0xC8B639CEu;  // 0054D63C cmp eax, 0xC8B639CE
            goto loc_0054C2B6;  // 0054D641 jmp 0x0054C2B6
        }
        if (c.eax <= 0xD57E151Du) {  // 0054D64B jnbe 0x0054D6E8
            if (c.eax == 0xD57E151Du) goto loc_0054C2FF;  // 0054D651 jz 0x0054C2FF
            if (c.eax <= 0xCD84C908u) {  // 0054D65C jnbe 0x0054D6A6
                if (c.eax == 0xCD84C908u) goto loc_0054C148;  // 0054D65E jz 0x0054C148
                if (c.eax <= 0xCC043125u) {  // 0054D669 jnbe 0x0054D691
                    if (c.eax == 0xCC043125u) goto loc_0054C71A;  // 0054D66B jz 0x0054C71A
                    if (c.eax == 0xCAEBA6A6u) goto loc_0054C3FC;  // 0054D676 jz 0x0054C3FC
                    if (c.eax == 0xCBFBA6D8u) goto loc_0054C148;  // 0054D681 jz 0x0054C148
    ua = c.eax; ub = 0xCBFFAC0Du;  // 0054D687 cmp eax, 0xCBFFAC0D
                    goto loc_0054C3F6;  // 0054D68C jmp 0x0054C3F6
                }
                if (c.eax == 0xCC045C84u) goto loc_0054CFB7;  // 0054D696 jz 0x0054CFB7
    ua = c.eax; ub = 0xCC2BACA1u;  // 0054D69C cmp eax, 0xCC2BACA1
                goto loc_0054C23A;  // 0054D6A1 jmp 0x0054C23A
            }
            if (c.eax <= 0xD1C52A4Fu) {  // 0054D6AB jnbe 0x0054D6D3
                if (c.eax == 0xD1C52A4Fu) goto loc_0054C240;  // 0054D6AD jz 0x0054C240
                if (c.eax == 0xCE29C482u) goto loc_0054C148;  // 0054D6B8 jz 0x0054C148
                if (c.eax == 0xCE8A66F4u) goto loc_0054C2BC;  // 0054D6C3 jz 0x0054C2BC
    ua = c.eax; ub = 0xCF1E52A5u;  // 0054D6C9 cmp eax, 0xCF1E52A5
                goto loc_0054C714;  // 0054D6CE jmp 0x0054C714
            }
            if (c.eax == 0xD4133AF2u) goto loc_0054C148;  // 0054D6D8 jz 0x0054C148
    ua = c.eax; ub = 0xD553F35Au;  // 0054D6DE cmp eax, 0xD553F35A
            goto loc_0054C146;  // 0054D6E3 jmp 0x0054C146
        }
        if (c.eax <= 0xD8DBB2BBu) {  // 0054D6ED jnbe 0x0054D737
            if (c.eax == 0xD8DBB2BBu) goto loc_0054C240;  // 0054D6EF jz 0x0054C240
            if (c.eax <= 0xD82F7174u) {  // 0054D6FA jnbe 0x0054D722
                if (c.eax == 0xD82F7174u) goto loc_0054C3FC;  // 0054D6FC jz 0x0054C3FC
                if (c.eax == 0xD66DCF8Cu) goto loc_0054C148;  // 0054D707 jz 0x0054C148
                if (c.eax == 0xD6EAFAD9u) goto loc_0054C240;  // 0054D712 jz 0x0054C240
    ua = c.eax; ub = 0xD70ABFB1u;  // 0054D718 cmp eax, 0xD70ABFB1
                goto loc_0054C23A;  // 0054D71D jmp 0x0054C23A
            }
            if (c.eax == 0xD850F89Eu) goto loc_0054DA38;  // 0054D727 jz 0x0054DA38
    ua = c.eax; ub = 0xD863C775u;  // 0054D72D cmp eax, 0xD863C775
            goto loc_0054C2F9;  // 0054D732 jmp 0x0054C2F9
        }
        if (c.eax <= 0xD952B5CFu) {  // 0054D73C jnbe 0x0054D764
            if (c.eax == 0xD952B5CFu) goto loc_0054C71A;  // 0054D73E jz 0x0054C71A
            if (c.eax == 0xD8E13E71u) goto loc_0054C2FF;  // 0054D749 jz 0x0054C2FF
            if (c.eax == 0xD91B375Du) goto loc_0054CFB7;  // 0054D754 jz 0x0054CFB7
    ua = c.eax; ub = 0xD91E5C5Bu;  // 0054D75A cmp eax, 0xD91E5C5B
            goto loc_0054C23A;  // 0054D75F jmp 0x0054C23A
        }
        if (c.eax == 0xDA24DBE7u) goto loc_0054C71A;  // 0054D769 jz 0x0054C71A
    ua = c.eax; ub = 0xDBCF23C0u;  // 0054D76F cmp eax, 0xDBCF23C0
        goto loc_0054C2F9;  // 0054D774 jmp 0x0054C2F9
    }
    if (c.eax <= 0xEC05B8E0u) {  // 0054D77E jnbe 0x0054D942
        if (c.eax == 0xEC05B8E0u) goto loc_0054C240;  // 0054D784 jz 0x0054C240
        if (c.eax <= 0xE29137E5u) {  // 0054D78F jnbe 0x0054D874
            if (c.eax == 0xE29137E5u) goto loc_0054C2FF;  // 0054D795 jz 0x0054C2FF
            if (c.eax <= 0xE057503Bu) {  // 0054D7A0 jnbe 0x0054D832
                if (c.eax != 0xE057503Bu) {  // 0054D7A6 jz 0x0054D7F5
                    if (c.eax <= 0xDECA7F50u) {  // 0054D7AD jnbe 0x0054D7D5
                        if (c.eax == 0xDECA7F50u) goto loc_0054C054;  // 0054D7AF jz 0x0054C054
                        if (c.eax == 0xDD7E1820u) goto loc_0054C148;  // 0054D7BA jz 0x0054C148
                        if (c.eax == 0xDDFA2C42u) goto loc_0054C2FF;  // 0054D7C5 jz 0x0054C2FF
    ua = c.eax; ub = 0xDE065107u;  // 0054D7CB cmp eax, 0xDE065107
                        goto loc_0054C146;  // 0054D7D0 jmp 0x0054C146
                    }
                    if (c.eax == 0xDEDBF624u) goto loc_0054C2FF;  // 0054D7DA jz 0x0054C2FF
                    if (c.eax == 0xDF09FD77u) goto loc_0054C2BC;  // 0054D7E5 jz 0x0054C2BC
    ua = c.eax; ub = 0xDFE2186Cu;  // 0054D7EB cmp eax, 0xDFE2186C
                    goto loc_0054C23A;  // 0054D7F0 jmp 0x0054C23A
                }
                c.eax = R32(c.esp + 0x8u);  // 0054D7F5 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0054D7FB jz 0x0054D803
                    W32(c.eax, 0x0u);  // 0054D7FD mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0054D803 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0054D809 jz 0x0054D811
                    W32(c.eax, 0x458F30u);  // 0054D80B mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0054D811 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0054D817 jz 0x0054D81F
                    W32(c.eax, 0x0u);  // 0054D819 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0054D81F mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0054C180;  // 0054D825 jz 0x0054C180
                W32(c.eax, 0x458EC0u);  // 0054D82B mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 0054D831 ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 0054D837 jnbe 0x0054D85F
                if (c.eax == 0xE104FD5Cu) goto loc_0054C054;  // 0054D839 jz 0x0054C054
                if (c.eax == 0xE0B632E1u) goto loc_0054C0F1;  // 0054D844 jz 0x0054C0F1
                if (c.eax == 0xE0B632E2u) goto loc_0054C0F1;  // 0054D84F jz 0x0054C0F1
    ua = c.eax; ub = 0xE0E46B1Du;  // 0054D855 cmp eax, 0xE0E46B1D
                goto loc_0054C23A;  // 0054D85A jmp 0x0054C23A
            }
            if (c.eax == 0xE223AAD3u) goto loc_0054C148;  // 0054D864 jz 0x0054C148
    ua = c.eax; ub = 0xE223C6AAu;  // 0054D86A cmp eax, 0xE223C6AA
            goto loc_0054C2B6;  // 0054D86F jmp 0x0054C2B6
        }
        if (c.eax <= 0xE5D3A68Du) {  // 0054D879 jnbe 0x0054D900
            if (c.eax == 0xE5D3A68Du) goto loc_0054C240;  // 0054D87F jz 0x0054C240
            if (c.eax <= 0xE337F297u) {  // 0054D88A jnbe 0x0054D8EB
                if (c.eax != 0xE337F297u) {  // 0054D88C jz 0x0054D8AE
                    if (c.eax == 0xE2A39A33u) goto loc_0054C054;  // 0054D893 jz 0x0054C054
                    if (c.eax == 0xE2C9CCDDu) goto loc_0054C148;  // 0054D89E jz 0x0054C148
    ua = c.eax; ub = 0xE2E8D8A5u;  // 0054D8A4 cmp eax, 0xE2E8D8A5
                    goto loc_0054CFB1;  // 0054D8A9 jmp 0x0054CFB1
                }
                c.eax = R32(c.esp + 0x8u);  // 0054D8AE mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0054D8B4 jz 0x0054D8BC
                    W32(c.eax, 0x0u);  // 0054D8B6 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0054D8BC mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 0054D8C2 jz 0x0054D8CA
                    W32(c.eax, 0x45E210u);  // 0054D8C4 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 0054D8CA mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0054D8D0 jz 0x0054D8D8
                    W32(c.eax, 0x0u);  // 0054D8D2 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0054D8D8 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0054C180;  // 0054D8DE jz 0x0054C180
                W32(c.eax, 0x45E330u);  // 0054D8E4 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 0054D8EA ret
            }
            if (c.eax == 0xE33CB884u) goto loc_0054C240;  // 0054D8F0 jz 0x0054C240
    ua = c.eax; ub = 0xE5D3774Fu;  // 0054D8F6 cmp eax, 0xE5D3774F
            goto loc_0054C23A;  // 0054D8FB jmp 0x0054C23A
        }
        if (c.eax <= 0xE86F599Au) {  // 0054D905 jnbe 0x0054D92D
            if (c.eax == 0xE86F599Au) goto loc_0054C240;  // 0054D907 jz 0x0054C240
            if (c.eax == 0xE5F891D2u) goto loc_0054C148;  // 0054D912 jz 0x0054C148
            if (c.eax == 0xE6F61FA4u) goto loc_0054C240;  // 0054D91D jz 0x0054C240
    ua = c.eax; ub = 0xE6F61FA7u;  // 0054D923 cmp eax, 0xE6F61FA7
            goto loc_0054C23A;  // 0054D928 jmp 0x0054C23A
        }
        if (c.eax == 0xEA4A313Au) goto loc_0054C148;  // 0054D932 jz 0x0054C148
    ua = c.eax; ub = 0xEC02FC10u;  // 0054D938 cmp eax, 0xEC02FC10
        goto loc_0054C23A;  // 0054D93D jmp 0x0054C23A
    }
    if (c.eax <= 0xEEADF3F2u) {  // 0054D947 jnbe 0x0054D9E4
        if (c.eax == 0xEEADF3F2u) goto loc_0054C71A;  // 0054D94D jz 0x0054C71A
        if (c.eax <= 0xEC2BCFDDu) {  // 0054D958 jnbe 0x0054D9A2
            if (c.eax == 0xEC2BCFDDu) goto loc_0054C240;  // 0054D95A jz 0x0054C240
            if (c.eax <= 0xEC0B8919u) {  // 0054D965 jnbe 0x0054D98D
                if (c.eax == 0xEC0B8919u) goto loc_0054C240;  // 0054D967 jz 0x0054C240
                if (c.eax == 0xEC070BE6u) goto loc_0054C148;  // 0054D972 jz 0x0054C148
                if (c.eax == 0xEC099BBCu) goto loc_0054C240;  // 0054D97D jz 0x0054C240
    ua = c.eax; ub = 0xEC0A1800u;  // 0054D983 cmp eax, 0xEC0A1800
                goto loc_0054C2B6;  // 0054D988 jmp 0x0054C2B6
            }
            if (c.eax == 0xEC0BD591u) goto loc_0054C240;  // 0054D992 jz 0x0054C240
    ua = c.eax; ub = 0xEC299128u;  // 0054D998 cmp eax, 0xEC299128
            goto loc_0054C2F9;  // 0054D99D jmp 0x0054C2F9
        }
        if (c.eax <= 0xEE367AFAu) {  // 0054D9A7 jnbe 0x0054D9CF
            if (c.eax == 0xEE367AFAu) goto loc_0054C148;  // 0054D9A9 jz 0x0054C148
            if (c.eax == 0xEC5D0F65u) goto loc_0054C148;  // 0054D9B4 jz 0x0054C148
            if (c.eax == 0xED6F4CCCu) goto loc_0054C2FF;  // 0054D9BF jz 0x0054C2FF
    ua = c.eax; ub = 0xEDC6DDD3u;  // 0054D9C5 cmp eax, 0xEDC6DDD3
            goto loc_0054C0A8;  // 0054D9CA jmp 0x0054C0A8
        }
        if (c.eax == 0xEE885A52u) goto loc_0054C148;  // 0054D9D4 jz 0x0054C148
    ua = c.eax; ub = 0xEEAD8089u;  // 0054D9DA cmp eax, 0xEEAD8089
        goto loc_0054C714;  // 0054D9DF jmp 0x0054C714
    }
    if (c.eax > 0xF8CB7452u) goto loc_0054DA75;  // 0054D9E9 jnbe 0x0054DA75
    if (c.eax == 0xF8CB7452u) goto loc_0054C240;  // 0054D9EF jz 0x0054C240
    if (c.eax <= 0xF3B8DCE5u) {  // 0054D9FA jnbe 0x0054DA22
        if (c.eax == 0xF3B8DCE5u) goto loc_0054C148;  // 0054D9FC jz 0x0054C148
        if (c.eax == 0xEF260D98u) goto loc_0054C054;  // 0054DA07 jz 0x0054C054
        if (c.eax == 0xEF6522F9u) goto loc_0054C71A;  // 0054DA12 jz 0x0054C71A
    ua = c.eax; ub = 0xF203DF5Eu;  // 0054DA18 cmp eax, 0xF203DF5E
        goto loc_0054C23A;  // 0054DA1D jmp 0x0054C23A
    }
    if (c.eax == 0xF56955A1u) goto loc_0054C148;  // 0054DA27 jz 0x0054C148
    if (c.eax != 0xF8B8E073u) goto loc_0054C180;  // 0054DA32 jnz 0x0054C180
loc_0054DA38:
    c.eax = R32(c.esp + 0x8u);  // 0054DA38 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0054DA3E jz 0x0054DA46
        W32(c.eax, 0x0u);  // 0054DA40 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0054DA46 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0054DA4C jz 0x0054DA54
        W32(c.eax, 0x458F30u);  // 0054DA4E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0054DA54 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0054DA5A jz 0x0054DA62
        W32(c.eax, 0x0u);  // 0054DA5C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0054DA62 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0054C180;  // 0054DA68 jz 0x0054C180
    W32(c.eax, 0x458EC0u);  // 0054DA6E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0054DA74 ret
loc_0054DA75:
    if (c.eax <= 0xFBAC8485u) {  // 0054DA7A jnbe 0x0054DAA2
        if (c.eax == 0xFBAC8485u) goto loc_0054C148;  // 0054DA7C jz 0x0054C148
        if (c.eax == 0xF928FA88u) goto loc_0054C2FF;  // 0054DA87 jz 0x0054C2FF
        if (c.eax == 0xFA79D674u) goto loc_0054C3FC;  // 0054DA92 jz 0x0054C3FC
    ua = c.eax; ub = 0xFA9A8384u;  // 0054DA98 cmp eax, 0xFA9A8384
        goto loc_0054C146;  // 0054DA9D jmp 0x0054C146
    }
    if (c.eax == 0xFD6181BDu) goto loc_0054C148;  // 0054DAA7 jz 0x0054C148
    ua = c.eax; ub = 0xFF7C2A57u;  // 0054DAAD cmp eax, 0xFF7C2A57
    goto loc_0054C23A;  // 0054DAB2 jmp 0x0054C23A
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0054BFC0) { decomp::BroLvl_kasserine_LookupThreadInfoByHash(ctx); }
