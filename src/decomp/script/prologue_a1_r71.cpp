// script / PROLOGUE mission section, agent 1 round 71: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_prologue_LookupThreadInfoByHash (0043FCD0): a piece of FUN_0043fbd0 (+0x100); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_prologue_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0043FCD0 mov eax, [esp+0x04]
    if (c.eax > 0x807116C4u) goto loc_00440BA8;  // 0043FCD9 jnbe 0x00440BA8
    if (c.eax == 0x807116C4u) goto loc_0043FF6B;  // 0043FCDF jz 0x0043FF6B
    if (c.eax > 0x30248704u) goto loc_0044052E;  // 0043FCEA jnbe 0x0044052E
    if (c.eax == 0x30248704u) goto loc_00440388;  // 0043FCF0 jz 0x00440388
    if (c.eax > 0x17138232u) goto loc_0044019C;  // 0043FCFB jnbe 0x0044019C
    if (c.eax == 0x17138232u) goto loc_0043FF11;  // 0043FD01 jz 0x0043FF11
    if (c.eax > 0x95A5675u) goto loc_0043FFE7;  // 0043FD0C jnbe 0x0043FFE7
    if (c.eax == 0x95A5675u) goto loc_0044062B;  // 0043FD12 jz 0x0044062B
    if (c.eax > 0x5903940u) goto loc_0043FED2;  // 0043FD1D jnbe 0x0043FED2
    if (c.eax == 0x5903940u) goto loc_0043FE09;  // 0043FD23 jz 0x0043FE09
    if (c.eax > 0x1757A0Eu) goto loc_0043FDEB;  // 0043FD2E jnbe 0x0043FDEB
    if (c.eax == 0x1757A0Eu) goto loc_0043FF6B;  // 0043FD34 jz 0x0043FF6B
    if (c.eax > 0x339844u) goto loc_0043FD99;  // 0043FD3F jnbe 0x0043FD99
    if (c.eax == 0x339844u) goto loc_00440D19;  // 0043FD41 jz 0x00440D19
    if (c.eax == 0x1B227u) goto loc_00441148;  // 0043FD4C jz 0x00441148
    if (c.eax == 0x30B1C2u) goto loc_0043FD60;  // 0043FD57 jz 0x0043FD60
    ua = c.eax; ub = 0x325B53u;  // 0043FD59 cmp eax, 0x325B53
loc_0043FD5E:
    if (ua != ub) goto loc_0043FD98;  // 0043FD5E jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0043FD60:
    c.eax = R32(c.esp + 0x8u);  // 0043FD60 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FD66 jz 0x0043FD6E
        W32(c.eax, 0x0u);  // 0043FD68 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FD6E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FD74 jz 0x0043FD7C
        W32(c.eax, 0x45CFD0u);  // 0043FD76 mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FD7C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FD82 jz 0x0043FD8A
        W32(c.eax, 0x0u);  // 0043FD84 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FD8A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FD90 jz 0x0043FD98
    W32(c.eax, 0x45E330u);  // 0043FD92 mov dword ptr [eax], 0x45E330
loc_0043FD98:
    return Ret(c);  // 0043FD98 ret
loc_0043FD99:
    if (c.eax == 0x382B25u) goto loc_0043FE09;  // 0043FD9E jz 0x0043FE09
    if (c.eax == 0x38B194u) goto loc_00440388;  // 0043FDA5 jz 0x00440388
    ua = c.eax; ub = 0x398AE8u;  // 0043FDAB cmp eax, 0x398AE8
loc_0043FDB0:
    if (ua != ub) goto loc_0043FD98;  // 0043FDB0 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0043FDB2:
    c.eax = R32(c.esp + 0x8u);  // 0043FDB2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FDB8 jz 0x0043FDC0
        W32(c.eax, 0x0u);  // 0043FDBA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FDC0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FDC6 jz 0x0043FDCE
        W32(c.eax, 0x458F30u);  // 0043FDC8 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FDCE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FDD4 jz 0x0043FDDC
        W32(c.eax, 0x0u);  // 0043FDD6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FDDC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FDE2 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 0043FDE4 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0043FDEA ret
loc_0043FDEB:
    if (c.eax > 0x3375C37u) goto loc_0043FE46;  // 0043FDF0 jnbe 0x0043FE46
    if (c.eax == 0x3375C37u) goto loc_0043FE09;  // 0043FDF2 jz 0x0043FE09
    if (c.eax == 0x26E8E55u) goto loc_0043FE09;  // 0043FDF9 jz 0x0043FE09
    if (c.eax == 0x2D62A20u) goto loc_0043FE09;  // 0043FE00 jz 0x0043FE09
    ua = c.eax; ub = 0x2F1DFC6u;  // 0043FE02 cmp eax, 0x2F1DFC6
loc_0043FE07:
    if (ua != ub) goto loc_0043FD98;  // 0043FE07 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0043FE09:
    c.eax = R32(c.esp + 0x8u);  // 0043FE09 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FE0F jz 0x0043FE17
        W32(c.eax, 0x11DA60u);  // 0043FE11 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FE17 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FE1D jz 0x0043FE25
        W32(c.eax, 0x458F30u);  // 0043FE1F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FE25 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FE2B jz 0x0043FE33
        W32(c.eax, 0x11DA70u);  // 0043FE2D mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FE33 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FE39 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 0043FE3F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0043FE45 ret
loc_0043FE46:
    if (c.eax == 0x5374CC6u) goto loc_0043FE95;  // 0043FE4B jz 0x0043FE95
    if (c.eax != 0x53FE992u) goto loc_0043FD98;  // 0043FE52 jnz 0x0043FD98
    c.eax = R32(c.esp + 0x8u);  // 0043FE58 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FE5E jz 0x0043FE66
        W32(c.eax, 0x0u);  // 0043FE60 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FE66 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FE6C jz 0x0043FE74
        W32(c.eax, 0x45E600u);  // 0043FE6E mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FE74 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FE7A jz 0x0043FE82
        W32(c.eax, 0x0u);  // 0043FE7C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FE82 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FE88 jz 0x0043FD98
    W32(c.eax, 0x45E660u);  // 0043FE8E mov dword ptr [eax], 0x45E660
    return Ret(c);  // 0043FE94 ret
loc_0043FE95:
    c.eax = R32(c.esp + 0x8u);  // 0043FE95 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FE9B jz 0x0043FEA3
        W32(c.eax, 0x0u);  // 0043FE9D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FEA3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FEA9 jz 0x0043FEB1
        W32(c.eax, 0x458F30u);  // 0043FEAB mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FEB1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FEB7 jz 0x0043FEBF
        W32(c.eax, 0x0u);  // 0043FEB9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FEBF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FEC5 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 0043FECB mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0043FED1 ret
loc_0043FED2:
    if (c.eax > 0x70B8A34u) goto loc_0043FFA8;  // 0043FED7 jnbe 0x0043FFA8
    if (c.eax == 0x70B8A34u) goto loc_0043FE09;  // 0043FEDD jz 0x0043FE09
    if (c.eax > 0x605894Eu) goto loc_0043FF4E;  // 0043FEE8 jnbe 0x0043FF4E
    if (c.eax == 0x605894Eu) goto loc_0043FD60;  // 0043FEEA jz 0x0043FD60
    if (c.eax == 0x5A82FEDu) goto loc_0043FE09;  // 0043FEF5 jz 0x0043FE09
    if (c.eax == 0x5C4CEB7u) goto loc_0043FD60;  // 0043FF00 jz 0x0043FD60
    ua = c.eax; ub = 0x5D2529Au;  // 0043FF06 cmp eax, 0x5D2529A
loc_0043FF0B:
    if (ua != ub) goto loc_0043FD98;  // 0043FF0B jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0043FF11:
    c.eax = R32(c.esp + 0x8u);  // 0043FF11 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FF17 jz 0x0043FF1F
        W32(c.eax, 0x11EFC0u);  // 0043FF19 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FF1F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FF25 jz 0x0043FF2D
        W32(c.eax, 0x458E70u);  // 0043FF27 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FF2D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FF33 jz 0x0043FF3B
        W32(c.eax, 0x11DAC0u);  // 0043FF35 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FF3B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FF41 jz 0x0043FD98
    W32(c.eax, 0x45BC10u);  // 0043FF47 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 0043FF4D ret
loc_0043FF4E:
    if (c.eax == 0x62BEA65u) goto loc_0043FF11;  // 0043FF53 jz 0x0043FF11
    if (c.eax == 0x6F63273u) goto loc_0043FE09;  // 0043FF5A jz 0x0043FE09
    ua = c.eax; ub = 0x70009E5u;  // 0043FF60 cmp eax, 0x70009E5
loc_0043FF65:
    if (ua != ub) goto loc_0043FD98;  // 0043FF65 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0043FF6B:
    c.eax = R32(c.esp + 0x8u);  // 0043FF6B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0043FF71 jz 0x0043FF79
        W32(c.eax, 0x11DA40u);  // 0043FF73 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 0043FF79 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0043FF7F jz 0x0043FF87
        W32(c.eax, 0x458ED0u);  // 0043FF81 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 0043FF87 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0043FF8D jz 0x0043FF95
        W32(c.eax, 0x11DA90u);  // 0043FF8F mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 0043FF95 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0043FF9B jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 0043FFA1 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0043FFA7 ret
loc_0043FFA8:
    if (c.eax <= 0x7C43E15u) {  // 0043FFAD jnbe 0x0043FFD2
        if (c.eax == 0x7C43E15u) goto loc_0044007C;  // 0043FFAF jz 0x0044007C
        if (c.eax == 0x718B2C3u) goto loc_00440D19;  // 0043FFBA jz 0x00440D19
        if (c.eax == 0x726AFFBu) goto loc_0044007C;  // 0043FFC5 jz 0x0044007C
    ua = c.eax; ub = 0x7355C08u;  // 0043FFCB cmp eax, 0x7355C08
        goto loc_0043FF65;  // 0043FFD0 jmp 0x0043FF65
    }
    if (c.eax == 0x86550BEu) goto loc_0043FE09;  // 0043FFD7 jz 0x0043FE09
    ua = c.eax; ub = 0x881AAD6u;  // 0043FFDD cmp eax, 0x881AAD6
    goto loc_0043FE07;  // 0043FFE2 jmp 0x0043FE07
loc_0043FFE7:
    if (c.eax > 0xE625B35u) goto loc_004400CE;  // 0043FFEC jnbe 0x004400CE
    if (c.eax == 0xE625B35u) goto loc_0043FE09;  // 0043FFF2 jz 0x0043FE09
    if (c.eax <= 0xC4D3FA0u) {  // 0043FFFD jnbe 0x00440052
        if (c.eax == 0xC4D3FA0u) goto loc_0043FF11;  // 0043FFFF jz 0x0043FF11
        if (c.eax <= 0xB6525DFu) {  // 0044000A jnbe 0x00440032
            if (c.eax == 0xB6525DFu) goto loc_0043FE09;  // 0044000C jz 0x0043FE09
            if (c.eax == 0xAA8C328u) goto loc_00440D19;  // 00440017 jz 0x00440D19
            if (c.eax == 0xAEDCB08u) goto loc_0043FF11;  // 00440022 jz 0x0043FF11
    ua = c.eax; ub = 0xAFF1238u;  // 00440028 cmp eax, 0xAFF1238
            goto loc_00440D13;  // 0044002D jmp 0x00440D13
        }
        if (c.eax == 0xB74E4E8u) goto loc_0043FE09;  // 00440037 jz 0x0043FE09
        if (c.eax == 0xBC3EFC4u) goto loc_0043FE09;  // 00440042 jz 0x0043FE09
    ua = c.eax; ub = 0xBFD0E20u;  // 00440048 cmp eax, 0xBFD0E20
        goto loc_0043FE07;  // 0044004D jmp 0x0043FE07
    }
    if (c.eax > 0xD60FB3Du) goto loc_004400B9;  // 00440057 jnbe 0x004400B9
    if (c.eax == 0xD60FB3Du) goto loc_0044007C;  // 00440059 jz 0x0044007C
    if (c.eax == 0xCA29C7Fu) goto loc_004405C0;  // 00440060 jz 0x004405C0
    if (c.eax == 0xCCEE5C1u) goto loc_004405C0;  // 0044006B jz 0x004405C0
    ua = c.eax; ub = 0xD60D0AEu;  // 00440071 cmp eax, 0xD60D0AE
loc_00440076:
    if (ua != ub) goto loc_0043FD98;  // 00440076 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_0044007C:
    c.eax = R32(c.esp + 0x8u);  // 0044007C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440082 jz 0x0044008A
        W32(c.eax, 0x0u);  // 00440084 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0044008A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00440090 jz 0x00440098
        W32(c.eax, 0x458F30u);  // 00440092 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00440098 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0044009E jz 0x004400A6
        W32(c.eax, 0x0u);  // 004400A0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004400A6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 004400AC jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 004400B2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004400B8 ret
loc_004400B9:
    if (c.eax == 0xE22C955u) goto loc_0043FE09;  // 004400BE jz 0x0043FE09
    ua = c.eax; ub = 0xE297820u;  // 004400C4 cmp eax, 0xE297820
    goto loc_0043FE07;  // 004400C9 jmp 0x0043FE07
loc_004400CE:
    if (c.eax <= 0x147BEB00u) {  // 004400D3 jnbe 0x0044015A
        if (c.eax == 0x147BEB00u) goto loc_0043FE09;  // 004400D9 jz 0x0043FE09
        if (c.eax <= 0x12993A44u) {  // 004400E4 jnbe 0x00440145
            if (c.eax != 0x12993A44u) {  // 004400E6 jz 0x00440108
                if (c.eax == 0xF865995u) goto loc_0043FE09;  // 004400ED jz 0x0043FE09
                if (c.eax == 0xFC14A52u) goto loc_00440D19;  // 004400F8 jz 0x00440D19
    ua = c.eax; ub = 0xFEDDBEAu;  // 004400FE cmp eax, 0xFEDDBEA
                goto loc_0043FE07;  // 00440103 jmp 0x0043FE07
            }
            c.eax = R32(c.esp + 0x8u);  // 00440108 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 0044010E jz 0x00440116
                W32(c.eax, 0x0u);  // 00440110 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00440116 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0044011C jz 0x00440124
                W32(c.eax, 0x45BC20u);  // 0044011E mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 00440124 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0044012A jz 0x00440132
                W32(c.eax, 0x0u);  // 0044012C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00440132 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0043FD98;  // 00440138 jz 0x0043FD98
            W32(c.eax, 0x45BC80u);  // 0044013E mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 00440144 ret
        }
        if (c.eax == 0x14264808u) goto loc_0043FF6B;  // 0044014A jz 0x0043FF6B
    ua = c.eax; ub = 0x142A3D9Eu;  // 00440150 cmp eax, 0x142A3D9E
        goto loc_0043FF0B;  // 00440155 jmp 0x0043FF0B
    }
    if (c.eax <= 0x166CB1DFu) {  // 0044015F jnbe 0x00440187
        if (c.eax == 0x166CB1DFu) goto loc_0043FE09;  // 00440161 jz 0x0043FE09
        if (c.eax == 0x14B95ADAu) goto loc_00440D19;  // 0044016C jz 0x00440D19
        if (c.eax == 0x16246D58u) goto loc_0043FE09;  // 00440177 jz 0x0043FE09
    ua = c.eax; ub = 0x1666E7CFu;  // 0044017D cmp eax, 0x1666E7CF
        goto loc_0043FF65;  // 00440182 jmp 0x0043FF65
    }
    if (c.eax == 0x166FE566u) goto loc_0043FF6B;  // 0044018C jz 0x0043FF6B
    ua = c.eax; ub = 0x16E6CF7Eu;  // 00440192 cmp eax, 0x16E6CF7E
    goto loc_0043FF0B;  // 00440197 jmp 0x0043FF0B
loc_0044019C:
    if (c.eax <= 0x22950D34u) {  // 004401A1 jnbe 0x00440338
        if (c.eax == 0x22950D34u) goto loc_0043FF11;  // 004401A7 jz 0x0043FF11
        if (c.eax <= 0x1CCAAAF3u) {  // 004401B2 jnbe 0x0044029C
            if (c.eax == 0x1CCAAAF3u) goto loc_0043FE09;  // 004401B8 jz 0x0043FE09
            if (c.eax <= 0x19157D61u) {  // 004401C3 jnbe 0x0044025A
                if (c.eax == 0x19157D61u) goto loc_00441148;  // 004401C9 jz 0x00441148
                if (c.eax <= 0x185CAC5Bu) {  // 004401D4 jnbe 0x0044023A
                    if (c.eax == 0x185CAC5Bu) goto loc_0043FE09;  // 004401D6 jz 0x0043FE09
                    if (c.eax == 0x1751689Cu) goto loc_0043FE09;  // 004401E1 jz 0x0043FE09
                    if (c.eax == 0x175567A8u) goto loc_004405C0;  // 004401EC jz 0x004405C0
                    if (c.eax != 0x1791F035u) goto loc_0043FD98;  // 004401F7 jnz 0x0043FD98
                    c.eax = R32(c.esp + 0x8u);  // 004401FD mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00440203 jz 0x0044020B
                        W32(c.eax, 0x0u);  // 00440205 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 0044020B mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00440211 jz 0x00440219
                        W32(c.eax, 0x45E150u);  // 00440213 mov dword ptr [eax], 0x45E150
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00440219 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 0044021F jz 0x00440227
                        W32(c.eax, 0x0u);  // 00440221 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 00440227 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_0043FD98;  // 0044022D jz 0x0043FD98
                    W32(c.eax, 0x45E330u);  // 00440233 mov dword ptr [eax], 0x45E330
                    return Ret(c);  // 00440239 ret
                }
                if (c.eax == 0x185DADCAu) goto loc_00440D19;  // 0044023F jz 0x00440D19
                if (c.eax == 0x18B0887Bu) goto loc_00440D19;  // 0044024A jz 0x00440D19
    ua = c.eax; ub = 0x18CD6AF8u;  // 00440250 cmp eax, 0x18CD6AF8
                goto loc_0043FE07;  // 00440255 jmp 0x0043FE07
            }
            if (c.eax <= 0x1AA720D8u) {  // 0044025F jnbe 0x00440287
                if (c.eax == 0x1AA720D8u) goto loc_0043FE09;  // 00440261 jz 0x0043FE09
                if (c.eax == 0x19738AF8u) goto loc_00440D19;  // 0044026C jz 0x00440D19
                if (c.eax == 0x19A3D654u) goto loc_00440D19;  // 00440277 jz 0x00440D19
    ua = c.eax; ub = 0x1A7E7545u;  // 0044027D cmp eax, 0x1A7E7545
                goto loc_0043FF0B;  // 00440282 jmp 0x0043FF0B
            }
            if (c.eax == 0x1CC418A4u) goto loc_0043FF11;  // 0044028C jz 0x0043FF11
    ua = c.eax; ub = 0x1CC76848u;  // 00440292 cmp eax, 0x1CC76848
            goto loc_0043FF0B;  // 00440297 jmp 0x0043FF0B
        }
        if (c.eax <= 0x210B183Cu) {  // 004402A1 jnbe 0x004402F6
            if (c.eax == 0x210B183Cu) goto loc_0043FF11;  // 004402A3 jz 0x0043FF11
            if (c.eax <= 0x1EA97196u) {  // 004402AE jnbe 0x004402D6
                if (c.eax == 0x1EA97196u) goto loc_00440D19;  // 004402B0 jz 0x00440D19
                if (c.eax == 0x1DE0C645u) goto loc_004405C0;  // 004402BB jz 0x004405C0
                if (c.eax == 0x1E0D2E88u) goto loc_0043FF11;  // 004402C6 jz 0x0043FF11
    ua = c.eax; ub = 0x1E46F957u;  // 004402CC cmp eax, 0x1E46F957
                goto loc_00440D13;  // 004402D1 jmp 0x00440D13
            }
            if (c.eax == 0x1EE3F374u) goto loc_0043FE09;  // 004402DB jz 0x0043FE09
            if (c.eax == 0x1FBF2135u) goto loc_0043FF11;  // 004402E6 jz 0x0043FF11
    ua = c.eax; ub = 0x20B11EFCu;  // 004402EC cmp eax, 0x20B11EFC
            goto loc_0043FE07;  // 004402F1 jmp 0x0043FE07
        }
        if (c.eax <= 0x2263CE3Du) {  // 004402FB jnbe 0x00440323
            if (c.eax == 0x2263CE3Du) goto loc_0043FE09;  // 004402FD jz 0x0043FE09
            if (c.eax == 0x217D7784u) goto loc_00440D19;  // 00440308 jz 0x00440D19
            if (c.eax == 0x2181000Bu) goto loc_004405C0;  // 00440313 jz 0x004405C0
    ua = c.eax; ub = 0x22282CA0u;  // 00440319 cmp eax, 0x22282CA0
            goto loc_0043FF0B;  // 0044031E jmp 0x0043FF0B
        }
        if (c.eax == 0x2266F963u) goto loc_0043FE09;  // 00440328 jz 0x0043FE09
    ua = c.eax; ub = 0x227464A0u;  // 0044032E cmp eax, 0x227464A0
        goto loc_0043FE07;  // 00440333 jmp 0x0043FE07
    }
    if (c.eax > 0x2A11980Eu) goto loc_00440427;  // 0044033D jnbe 0x00440427
    if (c.eax == 0x2A11980Eu) goto loc_0043FF11;  // 00440343 jz 0x0043FF11
    if (c.eax > 0x2663B762u) goto loc_004403E5;  // 0044034E jnbe 0x004403E5
    if (c.eax == 0x2663B762u) goto loc_0043FE09;  // 00440354 jz 0x0043FE09
    if (c.eax > 0x236FC839u) goto loc_004403C5;  // 0044035F jnbe 0x004403C5
    if (c.eax == 0x236FC839u) goto loc_0044007C;  // 00440361 jz 0x0044007C
    if (c.eax == 0x2297B461u) goto loc_0043FF6B;  // 0044036C jz 0x0043FF6B
    if (c.eax == 0x22CB4CDDu) goto loc_0043FF11;  // 00440377 jz 0x0043FF11
    ua = c.eax; ub = 0x230139DEu;  // 0044037D cmp eax, 0x230139DE
loc_00440382:
    if (ua != ub) goto loc_0043FD98;  // 00440382 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_00440388:
    c.eax = R32(c.esp + 0x8u);  // 00440388 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0044038E jz 0x00440396
        W32(c.eax, 0x0u);  // 00440390 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440396 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0044039C jz 0x004403A4
        W32(c.eax, 0x458F30u);  // 0044039E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004403A4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004403AA jz 0x004403B2
        W32(c.eax, 0x0u);  // 004403AC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004403B2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 004403B8 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 004403BE mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004403C4 ret
loc_004403C5:
    if (c.eax == 0x257ACBA4u) goto loc_0043FE09;  // 004403CA jz 0x0043FE09
    if (c.eax == 0x25BF26C6u) goto loc_0043FF6B;  // 004403D5 jz 0x0043FF6B
    ua = c.eax; ub = 0x262B2A4Bu;  // 004403DB cmp eax, 0x262B2A4B
    goto loc_00440D13;  // 004403E0 jmp 0x00440D13
loc_004403E5:
    if (c.eax <= 0x2861269Au) {  // 004403EA jnbe 0x00440412
        if (c.eax == 0x2861269Au) goto loc_0043FE09;  // 004403EC jz 0x0043FE09
        if (c.eax == 0x27CC2178u) goto loc_0044007C;  // 004403F7 jz 0x0044007C
        if (c.eax == 0x27ED5A85u) goto loc_0043FE09;  // 00440402 jz 0x0043FE09
    ua = c.eax; ub = 0x27F6BBD8u;  // 00440408 cmp eax, 0x27F6BBD8
        goto loc_0043FE07;  // 0044040D jmp 0x0043FE07
    }
    if (c.eax == 0x28667A5Bu) goto loc_0044007C;  // 00440417 jz 0x0044007C
    ua = c.eax; ub = 0x28CE30A6u;  // 0044041D cmp eax, 0x28CE30A6
    goto loc_0043FF0B;  // 00440422 jmp 0x0043FF0B
loc_00440427:
    if (c.eax <= 0x2DF5BA35u) {  // 0044042C jnbe 0x004404B3
        if (c.eax == 0x2DF5BA35u) goto loc_0043FE09;  // 00440432 jz 0x0043FE09
        if (c.eax <= 0x2D4A70B5u) {  // 0044043D jnbe 0x0044049E
            if (c.eax == 0x2D4A70B5u) goto loc_0043FF6B;  // 0044043F jz 0x0043FF6B
            if (c.eax == 0x2AFA5406u) goto loc_004405C0;  // 0044044A jz 0x004405C0
            if (c.eax != 0x2CD69A2Au) {  // 00440455 jz 0x00440461
    ua = c.eax; ub = 0x2CDBAAD4u;  // 00440457 cmp eax, 0x2CDBAAD4
                goto loc_00440D13;  // 0044045C jmp 0x00440D13
            }
            c.eax = R32(c.esp + 0x8u);  // 00440461 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00440467 jz 0x0044046F
                W32(c.eax, 0x0u);  // 00440469 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 0044046F mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00440475 jz 0x0044047D
                W32(c.eax, 0x45E270u);  // 00440477 mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 0044047D mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00440483 jz 0x0044048B
                W32(c.eax, 0x0u);  // 00440485 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 0044048B mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0043FD98;  // 00440491 jz 0x0043FD98
            W32(c.eax, 0x45E330u);  // 00440497 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 0044049D ret
        }
        if (c.eax == 0x2D7DB3F6u) goto loc_00440388;  // 004404A3 jz 0x00440388
    ua = c.eax; ub = 0x2DAE9972u;  // 004404A9 cmp eax, 0x2DAE9972
        goto loc_0043FF0B;  // 004404AE jmp 0x0043FF0B
    }
    if (c.eax <= 0x2F31323Bu) {  // 004404B8 jnbe 0x00440519
        if (c.eax != 0x2F31323Bu) {  // 004404BA jz 0x004404DC
            if (c.eax == 0x2EBDBC24u) goto loc_0043FE09;  // 004404C1 jz 0x0043FE09
            if (c.eax == 0x2EECEFB8u) goto loc_00440D19;  // 004404CC jz 0x00440D19
    ua = c.eax; ub = 0x2F2D9764u;  // 004404D2 cmp eax, 0x2F2D9764
            goto loc_0043FE07;  // 004404D7 jmp 0x0043FE07
        }
        c.eax = R32(c.esp + 0x8u);  // 004404DC mov eax, [esp+0x08]
        if (c.eax != 0) {  // 004404E2 jz 0x004404EA
            W32(c.eax, 0x0u);  // 004404E4 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 004404EA mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 004404F0 jz 0x004404F8
            W32(c.eax, 0x458F30u);  // 004404F2 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 004404F8 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 004404FE jz 0x00440506
            W32(c.eax, 0x0u);  // 00440500 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00440506 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0043FD98;  // 0044050C jz 0x0043FD98
        W32(c.eax, 0x458EC0u);  // 00440512 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 00440518 ret
    }
    if (c.eax == 0x2F66B4D8u) goto loc_0043FE09;  // 0044051E jz 0x0043FE09
    ua = c.eax; ub = 0x2F68C7A5u;  // 00440524 cmp eax, 0x2F68C7A5
    goto loc_00440076;  // 00440529 jmp 0x00440076
loc_0044052E:
    if (c.eax > 0x629AFC27u) goto loc_00440899;  // 00440533 jnbe 0x00440899
    if (c.eax == 0x629AFC27u) goto loc_0043FE09;  // 00440539 jz 0x0043FE09
    if (c.eax > 0x4C5A47B9u) goto loc_00440719;  // 00440544 jnbe 0x00440719
    if (c.eax == 0x4C5A47B9u) goto loc_0043FE09;  // 0044054A jz 0x0043FE09
    if (c.eax > 0x3DBA7DEAu) goto loc_0044067D;  // 00440555 jnbe 0x0044067D
    if (c.eax == 0x3DBA7DEAu) goto loc_0043FF6B;  // 0044055B jz 0x0043FF6B
    if (c.eax > 0x35EE66AFu) goto loc_004405FD;  // 00440566 jnbe 0x004405FD
    if (c.eax == 0x35EE66AFu) goto loc_0043FF6B;  // 0044056C jz 0x0043FF6B
    if (c.eax <= 0x33197128u) {  // 00440577 jnbe 0x0044059F
        if (c.eax == 0x33197128u) goto loc_0043FF11;  // 00440579 jz 0x0043FF11
        if (c.eax == 0x31AAF853u) goto loc_0044007C;  // 00440584 jz 0x0044007C
        if (c.eax == 0x32222D6Eu) goto loc_0043FE09;  // 0044058F jz 0x0043FE09
    ua = c.eax; ub = 0x32292CF8u;  // 00440595 cmp eax, 0x32292CF8
        goto loc_0043FE07;  // 0044059A jmp 0x0043FE07
    }
    if (c.eax == 0x33A4EA6Cu) goto loc_0043FE09;  // 004405A4 jz 0x0043FE09
    if (c.eax == 0x34314719u) goto loc_00440D19;  // 004405AF jz 0x00440D19
    ua = c.eax; ub = 0x358AD77Bu;  // 004405B5 cmp eax, 0x358AD77B
loc_004405BA:
    if (ua != ub) goto loc_0043FD98;  // 004405BA jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_004405C0:
    c.eax = R32(c.esp + 0x8u);  // 004405C0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004405C6 jz 0x004405CE
        W32(c.eax, 0x0u);  // 004405C8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004405CE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004405D4 jz 0x004405DC
        W32(c.eax, 0x458F30u);  // 004405D6 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004405DC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004405E2 jz 0x004405EA
        W32(c.eax, 0x0u);  // 004405E4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004405EA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 004405F0 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 004405F6 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004405FC ret
loc_004405FD:
    if (c.eax > 0x3873520Au) goto loc_00440668;  // 00440602 jnbe 0x00440668
    if (c.eax == 0x3873520Au) goto loc_0043FF6B;  // 00440604 jz 0x0043FF6B
    if (c.eax == 0x35F3ABC6u) goto loc_0043FF11;  // 0044060F jz 0x0043FF11
    if (c.eax == 0x380A75C4u) goto loc_0043FE09;  // 0044061A jz 0x0043FE09
    if (c.eax != 0x384AD510u) goto loc_0043FD98;  // 00440625 jnz 0x0043FD98
loc_0044062B:
    c.eax = R32(c.esp + 0x8u);  // 0044062B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440631 jz 0x00440639
        W32(c.eax, 0x0u);  // 00440633 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440639 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0044063F jz 0x00440647
        W32(c.eax, 0x458F30u);  // 00440641 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00440647 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0044064D jz 0x00440655
        W32(c.eax, 0x0u);  // 0044064F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00440655 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 0044065B jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 00440661 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00440667 ret
loc_00440668:
    if (c.eax == 0x3BFCF651u) goto loc_0043FF11;  // 0044066D jz 0x0043FF11
    ua = c.eax; ub = 0x3D130364u;  // 00440673 cmp eax, 0x3D130364
    goto loc_00440382;  // 00440678 jmp 0x00440382
loc_0044067D:
    if (c.eax <= 0x460BF109u) {  // 00440682 jnbe 0x004406D7
        if (c.eax == 0x460BF109u) goto loc_0043FE09;  // 00440684 jz 0x0043FE09
        if (c.eax <= 0x41A849D7u) {  // 0044068F jnbe 0x004406B7
            if (c.eax == 0x41A849D7u) goto loc_0043FF11;  // 00440691 jz 0x0043FF11
            if (c.eax == 0x3FD9BE84u) goto loc_004405C0;  // 0044069C jz 0x004405C0
            if (c.eax == 0x408E5187u) goto loc_0043FE09;  // 004406A7 jz 0x0043FE09
    ua = c.eax; ub = 0x41A569D7u;  // 004406AD cmp eax, 0x41A569D7
            goto loc_0043FF65;  // 004406B2 jmp 0x0043FF65
        }
        if (c.eax == 0x4225D5C5u) goto loc_0044007C;  // 004406BC jz 0x0044007C
        if (c.eax == 0x42F377F3u) goto loc_004405C0;  // 004406C7 jz 0x004405C0
    ua = c.eax; ub = 0x434381BDu;  // 004406CD cmp eax, 0x434381BD
        goto loc_0043FDB0;  // 004406D2 jmp 0x0043FDB0
    }
    if (c.eax <= 0x4A3B5A6Cu) {  // 004406DC jnbe 0x00440704
        if (c.eax == 0x4A3B5A6Cu) goto loc_0043FE09;  // 004406DE jz 0x0043FE09
        if (c.eax == 0x46861906u) goto loc_0043FF11;  // 004406E9 jz 0x0043FF11
        if (c.eax == 0x474F5086u) goto loc_0043FE95;  // 004406F4 jz 0x0043FE95
    ua = c.eax; ub = 0x484FD687u;  // 004406FA cmp eax, 0x484FD687
        goto loc_0043FE07;  // 004406FF jmp 0x0043FE07
    }
    if (c.eax == 0x4AF51227u) goto loc_0043FE09;  // 00440709 jz 0x0043FE09
    ua = c.eax; ub = 0x4B1FAFE5u;  // 0044070F cmp eax, 0x4B1FAFE5
    goto loc_0043FE07;  // 00440714 jmp 0x0043FE07
loc_00440719:
    if (c.eax > 0x56AED3DAu) goto loc_00440808;  // 0044071E jnbe 0x00440808
    if (c.eax == 0x56AED3DAu) goto loc_0043FE09;  // 00440724 jz 0x0043FE09
    if (c.eax > 0x515816FAu) goto loc_004407C6;  // 0044072F jnbe 0x004407C6
    if (c.eax == 0x515816FAu) goto loc_0043FF6B;  // 00440735 jz 0x0043FF6B
    if (c.eax <= 0x4D917BA7u) {  // 00440740 jnbe 0x00440768
        if (c.eax == 0x4D917BA7u) goto loc_0043FE09;  // 00440742 jz 0x0043FE09
        if (c.eax == 0x4C7E3571u) goto loc_0043FE09;  // 0044074D jz 0x0043FE09
        if (c.eax == 0x4C9E9556u) goto loc_0044007C;  // 00440758 jz 0x0044007C
    ua = c.eax; ub = 0x4CED49F6u;  // 0044075E cmp eax, 0x4CED49F6
        goto loc_0043FD5E;  // 00440763 jmp 0x0043FD5E
    }
    if (c.eax == 0x4DE32B74u) goto loc_004405C0;  // 0044076D jz 0x004405C0
    if (c.eax == 0x4F7C0A56u) goto loc_00440CBF;  // 00440778 jz 0x00440CBF
    if (c.eax != 0x512D9463u) goto loc_0043FD98;  // 00440783 jnz 0x0043FD98
loc_00440789:
    c.eax = R32(c.esp + 0x8u);  // 00440789 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0044078F jz 0x00440797
        W32(c.eax, 0x0u);  // 00440791 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440797 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0044079D jz 0x004407A5
        W32(c.eax, 0x45E1B0u);  // 0044079F mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 004407A5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004407AB jz 0x004407B3
        W32(c.eax, 0x0u);  // 004407AD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004407B3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 004407B9 jz 0x0043FD98
    W32(c.eax, 0x45E330u);  // 004407BF mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004407C5 ret
loc_004407C6:
    if (c.eax <= 0x5553515Du) {  // 004407CB jnbe 0x004407F3
        if (c.eax == 0x5553515Du) goto loc_0044007C;  // 004407CD jz 0x0044007C
        if (c.eax == 0x521B4BF0u) goto loc_0043FE09;  // 004407D8 jz 0x0043FE09
        if (c.eax == 0x54E90118u) goto loc_0043FE09;  // 004407E3 jz 0x0043FE09
    ua = c.eax; ub = 0x552CFCABu;  // 004407E9 cmp eax, 0x552CFCAB
        goto loc_00440D13;  // 004407EE jmp 0x00440D13
    }
    if (c.eax == 0x555635D6u) goto loc_0043FF11;  // 004407F8 jz 0x0043FF11
    ua = c.eax; ub = 0x55576ED6u;  // 004407FE cmp eax, 0x55576ED6
    goto loc_0043FF0B;  // 00440803 jmp 0x0043FF0B
loc_00440808:
    if (c.eax <= 0x5F01D656u) {  // 0044080D jnbe 0x00440857
        if (c.eax == 0x5F01D656u) goto loc_0043FE09;  // 0044080F jz 0x0043FE09
        if (c.eax <= 0x5CD3D8B8u) {  // 0044081A jnbe 0x00440842
            if (c.eax == 0x5CD3D8B8u) goto loc_0043FE09;  // 0044081C jz 0x0043FE09
            if (c.eax == 0x58489939u) goto loc_0043FF11;  // 00440827 jz 0x0043FF11
            if (c.eax == 0x599FDCF6u) goto loc_0043FE09;  // 00440832 jz 0x0043FE09
    ua = c.eax; ub = 0x59CB9DD1u;  // 00440838 cmp eax, 0x59CB9DD1
            goto loc_004405BA;  // 0044083D jmp 0x004405BA
        }
        if (c.eax == 0x5D927CA7u) goto loc_0043FE09;  // 00440847 jz 0x0043FE09
    ua = c.eax; ub = 0x5E1A2A0Cu;  // 0044084D cmp eax, 0x5E1A2A0C
        goto loc_0043FE07;  // 00440852 jmp 0x0043FE07
    }
    if (c.eax <= 0x60A41C54u) {  // 0044085C jnbe 0x00440884
        if (c.eax == 0x60A41C54u) goto loc_0043FE09;  // 0044085E jz 0x0043FE09
        if (c.eax == 0x60046515u) goto loc_0043FE09;  // 00440869 jz 0x0043FE09
        if (c.eax == 0x602384D4u) goto loc_00440D19;  // 00440874 jz 0x00440D19
    ua = c.eax; ub = 0x6067ECE3u;  // 0044087A cmp eax, 0x6067ECE3
        goto loc_0043FE07;  // 0044087F jmp 0x0043FE07
    }
    if (c.eax == 0x60D7DF22u) goto loc_0043FE09;  // 00440889 jz 0x0043FE09
    ua = c.eax; ub = 0x62271501u;  // 0044088F cmp eax, 0x62271501
    goto loc_0043FE07;  // 00440894 jmp 0x0043FE07
loc_00440899:
    if (c.eax <= 0x7599373Du) {  // 0044089E jnbe 0x00440A2C
        if (c.eax == 0x7599373Du) goto loc_0043FE09;  // 004408A4 jz 0x0043FE09
        if (c.eax <= 0x6CFAD87Au) {  // 004408AF jnbe 0x00440990
            if (c.eax == 0x6CFAD87Au) goto loc_0043FF11;  // 004408B5 jz 0x0043FF11
            if (c.eax <= 0x677E856Bu) {  // 004408C0 jnbe 0x00440915
                if (c.eax == 0x677E856Bu) goto loc_00440789;  // 004408C2 jz 0x00440789
                if (c.eax <= 0x6671D055u) {  // 004408CD jnbe 0x004408F5
                    if (c.eax == 0x6671D055u) goto loc_0044007C;  // 004408CF jz 0x0044007C
                    if (c.eax == 0x644536D0u) goto loc_0043FE09;  // 004408DA jz 0x0043FE09
                    if (c.eax == 0x64D387A6u) goto loc_0043FF11;  // 004408E5 jz 0x0043FF11
    ua = c.eax; ub = 0x65637EE2u;  // 004408EB cmp eax, 0x65637EE2
                    goto loc_00440FCD;  // 004408F0 jmp 0x00440FCD
                }
                if (c.eax == 0x66973BEEu) goto loc_00440388;  // 004408FA jz 0x00440388
                if (c.eax == 0x66A44409u) goto loc_00440388;  // 00440905 jz 0x00440388
    ua = c.eax; ub = 0x66DB43F0u;  // 0044090B cmp eax, 0x66DB43F0
                goto loc_0043FF65;  // 00440910 jmp 0x0043FF65
            }
            if (c.eax <= 0x6BD99ABBu) {  // 0044091A jnbe 0x0044097B
                if (c.eax != 0x6BD99ABBu) {  // 0044091C jz 0x0044093E
                    if (c.eax == 0x682EA6E9u) goto loc_00440388;  // 00440923 jz 0x00440388
                    if (c.eax == 0x6937C3B9u) goto loc_0043FF6B;  // 0044092E jz 0x0043FF6B
    ua = c.eax; ub = 0x6A80EC39u;  // 00440934 cmp eax, 0x6A80EC39
                    goto loc_0043FF65;  // 00440939 jmp 0x0043FF65
                }
                c.eax = R32(c.esp + 0x8u);  // 0044093E mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00440944 jz 0x0044094C
                    W32(c.eax, 0x0u);  // 00440946 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0044094C mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00440952 jz 0x0044095A
                    W32(c.eax, 0x458F30u);  // 00440954 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0044095A mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00440960 jz 0x00440968
                    W32(c.eax, 0x0u);  // 00440962 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00440968 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0043FD98;  // 0044096E jz 0x0043FD98
                W32(c.eax, 0x458EC0u);  // 00440974 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 0044097A ret
            }
            if (c.eax == 0x6C663E5Fu) goto loc_0043FF6B;  // 00440980 jz 0x0043FF6B
    ua = c.eax; ub = 0x6C663F49u;  // 00440986 cmp eax, 0x6C663F49
            goto loc_0043FF65;  // 0044098B jmp 0x0043FF65
        }
        if (c.eax <= 0x714CEA67u) {  // 00440995 jnbe 0x004409EA
            if (c.eax == 0x714CEA67u) goto loc_0043FDB2;  // 00440997 jz 0x0043FDB2
            if (c.eax <= 0x6E688ECDu) {  // 004409A2 jnbe 0x004409CA
                if (c.eax == 0x6E688ECDu) goto loc_0044007C;  // 004409A4 jz 0x0044007C
                if (c.eax == 0x6D482943u) goto loc_0043FF11;  // 004409AF jz 0x0043FF11
                if (c.eax == 0x6DCB7C56u) goto loc_0043FE95;  // 004409BA jz 0x0043FE95
    ua = c.eax; ub = 0x6E62EEDDu;  // 004409C0 cmp eax, 0x6E62EEDD
                goto loc_0043FF65;  // 004409C5 jmp 0x0043FF65
            }
            if (c.eax == 0x6F631B0Eu) goto loc_004405C0;  // 004409CF jz 0x004405C0
            if (c.eax == 0x6FF72745u) goto loc_00441148;  // 004409DA jz 0x00441148
    ua = c.eax; ub = 0x70C2E5BBu;  // 004409E0 cmp eax, 0x70C2E5BB
            goto loc_0043FE07;  // 004409E5 jmp 0x0043FE07
        }
        if (c.eax <= 0x73623F0Du) {  // 004409EF jnbe 0x00440A17
            if (c.eax == 0x73623F0Du) goto loc_0043FE09;  // 004409F1 jz 0x0043FE09
            if (c.eax == 0x7212D405u) goto loc_0043FE09;  // 004409FC jz 0x0043FE09
            if (c.eax == 0x7212D513u) goto loc_0043FE09;  // 00440A07 jz 0x0043FE09
    ua = c.eax; ub = 0x72E59FFDu;  // 00440A0D cmp eax, 0x72E59FFD
            goto loc_004405BA;  // 00440A12 jmp 0x004405BA
        }
        if (c.eax == 0x747CDE6Cu) goto loc_0043FE09;  // 00440A1C jz 0x0043FE09
    ua = c.eax; ub = 0x75545F54u;  // 00440A22 cmp eax, 0x75545F54
        goto loc_0043FF0B;  // 00440A27 jmp 0x0043FF0B
    }
    if (c.eax > 0x7AB1FDF4u) goto loc_00440B17;  // 00440A31 jnbe 0x00440B17
    if (c.eax == 0x7AB1FDF4u) goto loc_0043FE09;  // 00440A37 jz 0x0043FE09
    if (c.eax <= 0x7790B9A1u) {  // 00440A42 jnbe 0x00440A97
        if (c.eax == 0x7790B9A1u) goto loc_0043FE09;  // 00440A44 jz 0x0043FE09
        if (c.eax <= 0x766FE577u) {  // 00440A4F jnbe 0x00440A77
            if (c.eax == 0x766FE577u) goto loc_0043FF6B;  // 00440A51 jz 0x0043FF6B
            if (c.eax == 0x75C85F71u) goto loc_00440D19;  // 00440A5C jz 0x00440D19
            if (c.eax == 0x75F8CAEAu) goto loc_0043FF11;  // 00440A67 jz 0x0043FF11
    ua = c.eax; ub = 0x764918AEu;  // 00440A6D cmp eax, 0x764918AE
            goto loc_004405BA;  // 00440A72 jmp 0x004405BA
        }
        if (c.eax == 0x77123C0Fu) goto loc_0043FE09;  // 00440A7C jz 0x0043FE09
        if (c.eax == 0x77123D19u) goto loc_0043FE09;  // 00440A87 jz 0x0043FE09
    ua = c.eax; ub = 0x77749BE9u;  // 00440A8D cmp eax, 0x77749BE9
        goto loc_0043FE07;  // 00440A92 jmp 0x0043FE07
    }
    if (c.eax > 0x788065EBu) goto loc_00440B02;  // 00440A9C jnbe 0x00440B02
    if (c.eax == 0x788065EBu) goto loc_00440D19;  // 00440A9E jz 0x00440D19
    if (c.eax == 0x77F1E6FAu) goto loc_0043FE09;  // 00440AA9 jz 0x0043FE09
    if (c.eax == 0x78063481u) goto loc_0043FE09;  // 00440AB4 jz 0x0043FE09
    if (c.eax != 0x78250ED9u) goto loc_0043FD98;  // 00440ABF jnz 0x0043FD98
loc_00440AC5:
    c.eax = R32(c.esp + 0x8u);  // 00440AC5 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440ACB jz 0x00440AD3
        W32(c.eax, 0x0u);  // 00440ACD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440AD3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00440AD9 jz 0x00440AE1
        W32(c.eax, 0x45E1B0u);  // 00440ADB mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00440AE1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00440AE7 jz 0x00440AEF
        W32(c.eax, 0x0u);  // 00440AE9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00440AEF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 00440AF5 jz 0x0043FD98
    W32(c.eax, 0x45E330u);  // 00440AFB mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00440B01 ret
loc_00440B02:
    if (c.eax == 0x7954A99Eu) goto loc_0043FE09;  // 00440B07 jz 0x0043FE09
    ua = c.eax; ub = 0x7A6BF1DDu;  // 00440B0D cmp eax, 0x7A6BF1DD
    goto loc_0043FF0B;  // 00440B12 jmp 0x0043FF0B
loc_00440B17:
    if (c.eax <= 0x7F3C9F90u) {  // 00440B1C jnbe 0x00440B66
        if (c.eax == 0x7F3C9F90u) goto loc_0043FE09;  // 00440B1E jz 0x0043FE09
        if (c.eax <= 0x7BC62F6Eu) {  // 00440B29 jnbe 0x00440B51
            if (c.eax == 0x7BC62F6Eu) goto loc_004405C0;  // 00440B2B jz 0x004405C0
            if (c.eax == 0x7AEB941Au) goto loc_00441148;  // 00440B36 jz 0x00441148
            if (c.eax == 0x7B1E85BAu) goto loc_0043FE09;  // 00440B41 jz 0x0043FE09
    ua = c.eax; ub = 0x7B74EA2Fu;  // 00440B47 cmp eax, 0x7B74EA2F
            goto loc_0043FE07;  // 00440B4C jmp 0x0043FE07
        }
        if (c.eax == 0x7C52AC8Eu) goto loc_0043FF11;  // 00440B56 jz 0x0043FF11
    ua = c.eax; ub = 0x7D9F2C49u;  // 00440B5C cmp eax, 0x7D9F2C49
        goto loc_00440076;  // 00440B61 jmp 0x00440076
    }
    if (c.eax <= 0x8035694Du) {  // 00440B6B jnbe 0x00440B93
        if (c.eax == 0x8035694Du) goto loc_0043FF11;  // 00440B6D jz 0x0043FF11
        if (c.eax == 0x7FA1FC35u) goto loc_0043FE09;  // 00440B78 jz 0x0043FE09
        if (c.eax == 0x80044F23u) goto loc_0043FDB2;  // 00440B83 jz 0x0043FDB2
    ua = c.eax; ub = 0x8007A3D3u;  // 00440B89 cmp eax, 0x8007A3D3
        goto loc_0043FF0B;  // 00440B8E jmp 0x0043FF0B
    }
    if (c.eax == 0x8064B64Fu) goto loc_0043FF11;  // 00440B98 jz 0x0043FF11
    ua = c.eax; ub = 0x80658B23u;  // 00440B9E cmp eax, 0x80658B23
    goto loc_0043FE07;  // 00440BA3 jmp 0x0043FE07
loc_00440BA8:
    if (c.eax > 0xB9766E80u) goto loc_0044122B;  // 00440BAD jnbe 0x0044122B
    if (c.eax == 0xB9766E80u) goto loc_00441148;  // 00440BB3 jz 0x00441148
    if (c.eax > 0x9ECCE58Au) goto loc_00440ED6;  // 00440BBE jnbe 0x00440ED6
    if (c.eax == 0x9ECCE58Au) goto loc_0043FD60;  // 00440BC4 jz 0x0043FD60
    if (c.eax > 0x900ED884u) goto loc_00440D98;  // 00440BCF jnbe 0x00440D98
    if (c.eax == 0x900ED884u) goto loc_0043FE09;  // 00440BD5 jz 0x0043FE09
    if (c.eax <= 0x846E4EEAu) {  // 00440BE0 jnbe 0x00440C88
        if (c.eax == 0x846E4EEAu) goto loc_00441148;  // 00440BE6 jz 0x00441148
        if (c.eax <= 0x8177124Fu) {  // 00440BF1 jnbe 0x00440C46
            if (c.eax == 0x8177124Fu) goto loc_0043FE09;  // 00440BF3 jz 0x0043FE09
            if (c.eax <= 0x8109A0A9u) {  // 00440BFE jnbe 0x00440C26
                if (c.eax == 0x8109A0A9u) goto loc_0043FE09;  // 00440C00 jz 0x0043FE09
                if (c.eax == 0x80BDB846u) goto loc_00440D19;  // 00440C0B jz 0x00440D19
                if (c.eax == 0x80CAB64Fu) goto loc_0043FE09;  // 00440C16 jz 0x0043FE09
    ua = c.eax; ub = 0x81047339u;  // 00440C1C cmp eax, 0x81047339
                goto loc_0043FF0B;  // 00440C21 jmp 0x0043FF0B
            }
            if (c.eax == 0x810BB259u) goto loc_0043FE09;  // 00440C2B jz 0x0043FE09
            if (c.eax == 0x8135A338u) goto loc_0043FE09;  // 00440C36 jz 0x0043FE09
    ua = c.eax; ub = 0x8166D37Cu;  // 00440C3C cmp eax, 0x8166D37C
            goto loc_0043FF65;  // 00440C41 jmp 0x0043FF65
        }
        if (c.eax <= 0x838D6A89u) {  // 00440C4B jnbe 0x00440C73
            if (c.eax == 0x838D6A89u) goto loc_0043FF6B;  // 00440C4D jz 0x0043FF6B
            if (c.eax == 0x81EA0DD3u) goto loc_0043FF11;  // 00440C58 jz 0x0043FF11
            if (c.eax == 0x81F1FDCBu) goto loc_004405C0;  // 00440C63 jz 0x004405C0
    ua = c.eax; ub = 0x83048760u;  // 00440C69 cmp eax, 0x83048760
            goto loc_0043FF0B;  // 00440C6E jmp 0x0043FF0B
        }
        if (c.eax == 0x83CCAF2Au) goto loc_00440D19;  // 00440C78 jz 0x00440D19
    ua = c.eax; ub = 0x846E35F4u;  // 00440C7E cmp eax, 0x846E35F4
        goto loc_0043FE07;  // 00440C83 jmp 0x0043FE07
    }
    if (c.eax > 0x8969D6D6u) goto loc_00440D56;  // 00440C8D jnbe 0x00440D56
    if (c.eax == 0x8969D6D6u) goto loc_0043FD60;  // 00440C93 jz 0x0043FD60
    if (c.eax > 0x872C50BFu) goto loc_00440CFC;  // 00440C9E jnbe 0x00440CFC
    if (c.eax == 0x872C50BFu) goto loc_0043FE09;  // 00440CA0 jz 0x0043FE09
    if (c.eax == 0x8473DD9Du) goto loc_0043FE09;  // 00440CAB jz 0x0043FE09
    if (c.eax == 0x85644AAAu) goto loc_00440CBF;  // 00440CB6 jz 0x00440CBF
    ua = c.eax; ub = 0x871ACD84u;  // 00440CB8 cmp eax, 0x871ACD84
    goto loc_00440D13;  // 00440CBD jmp 0x00440D13
loc_00440CBF:
    c.eax = R32(c.esp + 0x8u);  // 00440CBF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440CC5 jz 0x00440CCD
        W32(c.eax, 0x0u);  // 00440CC7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440CCD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00440CD3 jz 0x00440CDB
        W32(c.eax, 0x45D030u);  // 00440CD5 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 00440CDB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00440CE1 jz 0x00440CE9
        W32(c.eax, 0x0u);  // 00440CE3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00440CE9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 00440CEF jz 0x0043FD98
    W32(c.eax, 0x45E330u);  // 00440CF5 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00440CFB ret
loc_00440CFC:
    if (c.eax == 0x88260B0Du) goto loc_00440D19;  // 00440D01 jz 0x00440D19
    if (c.eax == 0x88C31FB5u) goto loc_0043FE09;  // 00440D08 jz 0x0043FE09
    ua = c.eax; ub = 0x8903EF3Cu;  // 00440D0E cmp eax, 0x8903EF3C
loc_00440D13:
    if (ua != ub) goto loc_0043FD98;  // 00440D13 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_00440D19:
    c.eax = R32(c.esp + 0x8u);  // 00440D19 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440D1F jz 0x00440D27
        W32(c.eax, 0x0u);  // 00440D21 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440D27 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00440D2D jz 0x00440D35
        W32(c.eax, 0x458E20u);  // 00440D2F mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 00440D35 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00440D3B jz 0x00440D43
        W32(c.eax, 0x0u);  // 00440D3D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00440D43 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 00440D49 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 00440D4F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00440D55 ret
loc_00440D56:
    if (c.eax <= 0x8C05EF86u) {  // 00440D5B jnbe 0x00440D83
        if (c.eax == 0x8C05EF86u) goto loc_0043FE09;  // 00440D5D jz 0x0043FE09
        if (c.eax == 0x8B05303Fu) goto loc_00441148;  // 00440D68 jz 0x00441148
        if (c.eax == 0x8BBE4822u) goto loc_0043FE09;  // 00440D73 jz 0x0043FE09
    ua = c.eax; ub = 0x8BBF13FEu;  // 00440D79 cmp eax, 0x8BBF13FE
        goto loc_0043FE07;  // 00440D7E jmp 0x0043FE07
    }
    if (c.eax == 0x8CB5047Au) goto loc_004405C0;  // 00440D88 jz 0x004405C0
    ua = c.eax; ub = 0x8EF2AD7Cu;  // 00440D8E cmp eax, 0x8EF2AD7C
    goto loc_0043FE07;  // 00440D93 jmp 0x0043FE07
loc_00440D98:
    if (c.eax <= 0x98D8D171u) {  // 00440D9D jnbe 0x00440E45
        if (c.eax == 0x98D8D171u) goto loc_00440D19;  // 00440DA3 jz 0x00440D19
        if (c.eax <= 0x95B9EDC3u) {  // 00440DAE jnbe 0x00440E03
            if (c.eax == 0x95B9EDC3u) goto loc_0043FE09;  // 00440DB0 jz 0x0043FE09
            if (c.eax <= 0x93572AC3u) {  // 00440DBB jnbe 0x00440DE3
                if (c.eax == 0x93572AC3u) goto loc_0043FF11;  // 00440DBD jz 0x0043FF11
                if (c.eax == 0x90E6CDC7u) goto loc_0044007C;  // 00440DC8 jz 0x0044007C
                if (c.eax == 0x916AA46Cu) goto loc_0043FE09;  // 00440DD3 jz 0x0043FE09
    ua = c.eax; ub = 0x93348A05u;  // 00440DD9 cmp eax, 0x93348A05
                goto loc_00440382;  // 00440DDE jmp 0x00440382
            }
            if (c.eax == 0x93655872u) goto loc_0043FF6B;  // 00440DE8 jz 0x0043FF6B
            if (c.eax == 0x93C3CF6Cu) goto loc_0043FE09;  // 00440DF3 jz 0x0043FE09
    ua = c.eax; ub = 0x94CE2DCBu;  // 00440DF9 cmp eax, 0x94CE2DCB
            goto loc_0043FE07;  // 00440DFE jmp 0x0043FE07
        }
        if (c.eax <= 0x97C730FDu) {  // 00440E08 jnbe 0x00440E30
            if (c.eax == 0x97C730FDu) goto loc_004405C0;  // 00440E0A jz 0x004405C0
            if (c.eax == 0x95EC6A8Du) goto loc_0043FE09;  // 00440E15 jz 0x0043FE09
            if (c.eax == 0x96F9883Fu) goto loc_0043FE09;  // 00440E20 jz 0x0043FE09
    ua = c.eax; ub = 0x976440C4u;  // 00440E26 cmp eax, 0x976440C4
            goto loc_0043FF0B;  // 00440E2B jmp 0x0043FF0B
        }
        if (c.eax == 0x97C82B3Du) goto loc_0043FE09;  // 00440E35 jz 0x0043FE09
    ua = c.eax; ub = 0x98B54D9Fu;  // 00440E3B cmp eax, 0x98B54D9F
        goto loc_0043FF65;  // 00440E40 jmp 0x0043FF65
    }
    if (c.eax <= 0x9AEC9C1Au) {  // 00440E4A jnbe 0x00440E94
        if (c.eax == 0x9AEC9C1Au) goto loc_0043FE09;  // 00440E4C jz 0x0043FE09
        if (c.eax <= 0x9A44DF1Eu) {  // 00440E57 jnbe 0x00440E7F
            if (c.eax == 0x9A44DF1Eu) goto loc_0043FF6B;  // 00440E59 jz 0x0043FF6B
            if (c.eax == 0x99CA82D7u) goto loc_0043FF11;  // 00440E64 jz 0x0043FF11
            if (c.eax == 0x99CB8902u) goto loc_0043FE09;  // 00440E6F jz 0x0043FE09
    ua = c.eax; ub = 0x99CCF0CCu;  // 00440E75 cmp eax, 0x99CCF0CC
            goto loc_0043FE07;  // 00440E7A jmp 0x0043FE07
        }
        if (c.eax == 0x9A652FCDu) goto loc_0043FE09;  // 00440E84 jz 0x0043FE09
    ua = c.eax; ub = 0x9A7145F5u;  // 00440E8A cmp eax, 0x9A7145F5
        goto loc_00440382;  // 00440E8F jmp 0x00440382
    }
    if (c.eax <= 0x9CAD0B77u) {  // 00440E99 jnbe 0x00440EC1
        if (c.eax == 0x9CAD0B77u) goto loc_0043FE09;  // 00440E9B jz 0x0043FE09
        if (c.eax == 0x9AF3E4C4u) goto loc_00440388;  // 00440EA6 jz 0x00440388
        if (c.eax == 0x9C0E3C3Du) goto loc_0043FE09;  // 00440EB1 jz 0x0043FE09
    ua = c.eax; ub = 0x9C1519ACu;  // 00440EB7 cmp eax, 0x9C1519AC
        goto loc_0043FF0B;  // 00440EBC jmp 0x0043FF0B
    }
    if (c.eax == 0x9DC74345u) goto loc_00440388;  // 00440EC6 jz 0x00440388
    ua = c.eax; ub = 0x9E8B61C4u;  // 00440ECC cmp eax, 0x9E8B61C4
    goto loc_0043FF0B;  // 00440ED1 jmp 0x0043FF0B
loc_00440ED6:
    if (c.eax > 0xAD8F34A0u) goto loc_00441072;  // 00440EDB jnbe 0x00441072
    if (c.eax == 0xAD8F34A0u) goto loc_0043FE09;  // 00440EE1 jz 0x0043FE09
    if (c.eax <= 0xA3D681E3u) {  // 00440EEC jnbe 0x00440F94
        if (c.eax == 0xA3D681E3u) goto loc_0043FF11;  // 00440EF2 jz 0x0043FF11
        if (c.eax <= 0xA1930943u) {  // 00440EFD jnbe 0x00440F52
            if (c.eax == 0xA1930943u) goto loc_0043FE09;  // 00440EFF jz 0x0043FE09
            if (c.eax <= 0xA066A2F6u) {  // 00440F0A jnbe 0x00440F32
                if (c.eax == 0xA066A2F6u) goto loc_0043FF11;  // 00440F0C jz 0x0043FF11
                if (c.eax == 0x9EF08B23u) goto loc_00440AC5;  // 00440F17 jz 0x00440AC5
                if (c.eax == 0x9F19950Cu) goto loc_0043FF11;  // 00440F22 jz 0x0043FF11
    ua = c.eax; ub = 0xA027AABFu;  // 00440F28 cmp eax, 0xA027AABF
                goto loc_0043FE07;  // 00440F2D jmp 0x0043FE07
            }
            if (c.eax == 0xA0A79061u) goto loc_0043FE09;  // 00440F37 jz 0x0043FE09
            if (c.eax == 0xA171373Fu) goto loc_0043FF6B;  // 00440F42 jz 0x0043FF6B
    ua = c.eax; ub = 0xA1763CC1u;  // 00440F48 cmp eax, 0xA1763CC1
            goto loc_0043FF0B;  // 00440F4D jmp 0x0043FF0B
        }
        if (c.eax <= 0xA31C116Eu) {  // 00440F57 jnbe 0x00440F7F
            if (c.eax == 0xA31C116Eu) goto loc_0043FE09;  // 00440F59 jz 0x0043FE09
            if (c.eax == 0xA22FA6BAu) goto loc_0043FF6B;  // 00440F64 jz 0x0043FF6B
            if (c.eax == 0xA264FBF5u) goto loc_0043FF11;  // 00440F6F jz 0x0043FF11
    ua = c.eax; ub = 0xA287DC52u;  // 00440F75 cmp eax, 0xA287DC52
            goto loc_00440D13;  // 00440F7A jmp 0x00440D13
        }
        if (c.eax == 0xA33A251Du) goto loc_0043FE95;  // 00440F84 jz 0x0043FE95
    ua = c.eax; ub = 0xA3B8E90Eu;  // 00440F8A cmp eax, 0xA3B8E90E
        goto loc_0043FF65;  // 00440F8F jmp 0x0043FF65
    }
    if (c.eax > 0xAA3CDDDEu) goto loc_00441030;  // 00440F99 jnbe 0x00441030
    if (c.eax == 0xAA3CDDDEu) goto loc_00440D19;  // 00440F9F jz 0x00440D19
    if (c.eax > 0xA7AD4A18u) goto loc_00441010;  // 00440FAA jnbe 0x00441010
    if (c.eax == 0xA7AD4A18u) goto loc_0043FE09;  // 00440FAC jz 0x0043FE09
    if (c.eax == 0xA587F48Au) goto loc_0043FE95;  // 00440FB7 jz 0x0043FE95
    if (c.eax == 0xA58909FBu) goto loc_0043FE09;  // 00440FC2 jz 0x0043FE09
    ua = c.eax; ub = 0xA78B2C24u;  // 00440FC8 cmp eax, 0xA78B2C24
loc_00440FCD:
    if (ua != ub) goto loc_0043FD98;  // 00440FCD jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_00440FD3:
    c.eax = R32(c.esp + 0x8u);  // 00440FD3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00440FD9 jz 0x00440FE1
        W32(c.eax, 0x0u);  // 00440FDB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00440FE1 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00440FE7 jz 0x00440FEF
        W32(c.eax, 0x458F30u);  // 00440FE9 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00440FEF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00440FF5 jz 0x00440FFD
        W32(c.eax, 0x0u);  // 00440FF7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00440FFD mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 00441003 jz 0x0043FD98
    W32(c.eax, 0x458EC0u);  // 00441009 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0044100F ret
loc_00441010:
    if (c.eax == 0xA8CD6CB7u) goto loc_0043FE09;  // 00441015 jz 0x0043FE09
    if (c.eax == 0xA8CE4655u) goto loc_0043FE09;  // 00441020 jz 0x0043FE09
    ua = c.eax; ub = 0xAA35A0B5u;  // 00441026 cmp eax, 0xAA35A0B5
    goto loc_0043FE07;  // 0044102B jmp 0x0043FE07
loc_00441030:
    if (c.eax <= 0xAC91E5FBu) {  // 00441035 jnbe 0x0044105D
        if (c.eax == 0xAC91E5FBu) goto loc_0043FE09;  // 00441037 jz 0x0043FE09
        if (c.eax == 0xAA7E54B7u) goto loc_0043FE09;  // 00441042 jz 0x0043FE09
        if (c.eax == 0xABC1DF0Au) goto loc_0043FE09;  // 0044104D jz 0x0043FE09
    ua = c.eax; ub = 0xAC835695u;  // 00441053 cmp eax, 0xAC835695
        goto loc_00440D13;  // 00441058 jmp 0x00440D13
    }
    if (c.eax == 0xAC9B3DFBu) goto loc_0043FF6B;  // 00441062 jz 0x0043FF6B
    ua = c.eax; ub = 0xAD6D6FD5u;  // 00441068 cmp eax, 0xAD6D6FD5
    goto loc_0043FE07;  // 0044106D jmp 0x0043FE07
loc_00441072:
    if (c.eax > 0xB3845CC4u) goto loc_0044119A;  // 00441077 jnbe 0x0044119A
    if (c.eax == 0xB3845CC4u) goto loc_0043FF6B;  // 0044107D jz 0x0043FF6B
    if (c.eax <= 0xB0996BDCu) {  // 00441088 jnbe 0x0044111A
        if (c.eax == 0xB0996BDCu) goto loc_0043FD60;  // 0044108E jz 0x0043FD60
        if (c.eax <= 0xAEE61F94u) {  // 00441099 jnbe 0x004410FA
            if (c.eax == 0xAEE61F94u) goto loc_0043FF11;  // 0044109B jz 0x0043FF11
            if (c.eax != 0xAEAE4E0Bu) {  // 004410A6 jz 0x004410BD
                if (c.eax == 0xAEB1527Du) goto loc_00440388;  // 004410AD jz 0x00440388
    ua = c.eax; ub = 0xAEE44119u;  // 004410B3 cmp eax, 0xAEE44119
                goto loc_00440FCD;  // 004410B8 jmp 0x00440FCD
            }
            c.eax = R32(c.esp + 0x8u);  // 004410BD mov eax, [esp+0x08]
            if (c.eax != 0) {  // 004410C3 jz 0x004410CB
                W32(c.eax, 0x0u);  // 004410C5 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 004410CB mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 004410D1 jz 0x004410D9
                W32(c.eax, 0x45E2D0u);  // 004410D3 mov dword ptr [eax], 0x45E2D0
            }
            c.eax = R32(c.esp + 0x10u);  // 004410D9 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 004410DF jz 0x004410E7
                W32(c.eax, 0x0u);  // 004410E1 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 004410E7 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0043FD98;  // 004410ED jz 0x0043FD98
            W32(c.eax, 0x45E330u);  // 004410F3 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 004410F9 ret
        }
        if (c.eax == 0xAF6FD78Fu) goto loc_0044007C;  // 004410FF jz 0x0044007C
        if (c.eax == 0xAFF32D79u) goto loc_0043FF11;  // 0044110A jz 0x0043FF11
    ua = c.eax; ub = 0xAFF9C3B8u;  // 00441110 cmp eax, 0xAFF9C3B8
        goto loc_0043FF65;  // 00441115 jmp 0x0043FF65
    }
    if (c.eax > 0xB2F8556Fu) goto loc_00441185;  // 0044111F jnbe 0x00441185
    if (c.eax == 0xB2F8556Fu) goto loc_00440D19;  // 00441121 jz 0x00440D19
    if (c.eax == 0xB13F0C5Eu) goto loc_0043FF11;  // 0044112C jz 0x0043FF11
    if (c.eax == 0xB1812439u) goto loc_00440388;  // 00441137 jz 0x00440388
    ua = c.eax; ub = 0xB217897Fu;  // 0044113D cmp eax, 0xB217897F
loc_00441142:
    if (ua != ub) goto loc_0043FD98;  // 00441142 jnz 0x0043FD98 (the zero flag of the cmp or test before each way in)
loc_00441148:
    c.eax = R32(c.esp + 0x8u);  // 00441148 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0044114E jz 0x00441156
        W32(c.eax, 0x0u);  // 00441150 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00441156 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0044115C jz 0x00441164
        W32(c.eax, 0x458E40u);  // 0044115E mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00441164 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0044116A jz 0x00441172
        W32(c.eax, 0x0u);  // 0044116C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00441172 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0043FD98;  // 00441178 jz 0x0043FD98
    W32(c.eax, 0x458F20u);  // 0044117E mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00441184 ret
loc_00441185:
    if (c.eax == 0xB31E91B0u) goto loc_0043FE09;  // 0044118A jz 0x0043FE09
    ua = c.eax; ub = 0xB330B301u;  // 00441190 cmp eax, 0xB330B301
    goto loc_0043FE07;  // 00441195 jmp 0x0043FE07
loc_0044119A:
    if (c.eax <= 0xB6ABDC5Eu) {  // 0044119F jnbe 0x004411E9
        if (c.eax == 0xB6ABDC5Eu) goto loc_0043FF11;  // 004411A1 jz 0x0043FF11
        if (c.eax <= 0xB5EF42C3u) {  // 004411AC jnbe 0x004411D4
            if (c.eax == 0xB5EF42C3u) goto loc_0043FE09;  // 004411AE jz 0x0043FE09
            if (c.eax == 0xB42C3B83u) goto loc_0043FE09;  // 004411B9 jz 0x0043FE09
            if (c.eax == 0xB5B3A1F8u) goto loc_0043FE09;  // 004411C4 jz 0x0043FE09
    ua = c.eax; ub = 0xB5EA7CDFu;  // 004411CA cmp eax, 0xB5EA7CDF
            goto loc_0043FE07;  // 004411CF jmp 0x0043FE07
        }
        if (c.eax == 0xB61A7388u) goto loc_0043FE09;  // 004411D9 jz 0x0043FE09
    ua = c.eax; ub = 0xB66101F1u;  // 004411DF cmp eax, 0xB66101F1
        goto loc_0043FE07;  // 004411E4 jmp 0x0043FE07
    }
    if (c.eax <= 0xB89AEC99u) {  // 004411EE jnbe 0x00441216
        if (c.eax == 0xB89AEC99u) goto loc_00440CBF;  // 004411F0 jz 0x00440CBF
        if (c.eax == 0xB7F3F874u) goto loc_004405C0;  // 004411FB jz 0x004405C0
        if (c.eax == 0xB873524Fu) goto loc_0043FF6B;  // 00441206 jz 0x0043FF6B
    ua = c.eax; ub = 0xB8826C68u;  // 0044120C cmp eax, 0xB8826C68
        goto loc_0043FE07;  // 00441211 jmp 0x0043FE07
    }
    if (c.eax == 0xB8E86881u) goto loc_00440388;  // 0044121B jz 0x00440388
    ua = c.eax; ub = 0xB8EAFADDu;  // 00441221 cmp eax, 0xB8EAFADD
    goto loc_0043FF0B;  // 00441226 jmp 0x0043FF0B
loc_0044122B:
    if (c.eax <= 0xDDFA2C42u) {  // 00441230 jnbe 0x0044154A
        if (c.eax == 0xDDFA2C42u) goto loc_00440D19;  // 00441236 jz 0x00440D19
        if (c.eax <= 0xCAEBA6A6u) {  // 00441241 jnbe 0x0044140C
            if (c.eax == 0xCAEBA6A6u) goto loc_004405C0;  // 00441247 jz 0x004405C0
            if (c.eax <= 0xC0F54BD4u) {  // 00441252 jnbe 0x004412FA
                if (c.eax == 0xC0F54BD4u) goto loc_00440D19;  // 00441258 jz 0x00440D19
                if (c.eax <= 0xBF9DC6E4u) {  // 00441263 jnbe 0x004412B8
                    if (c.eax == 0xBF9DC6E4u) goto loc_0043FE09;  // 00441265 jz 0x0043FE09
                    if (c.eax <= 0xBE149B8Cu) {  // 00441270 jnbe 0x00441298
                        if (c.eax == 0xBE149B8Cu) goto loc_0043FF6B;  // 00441272 jz 0x0043FF6B
                        if (c.eax == 0xBAD1EF6Du) goto loc_004405C0;  // 0044127D jz 0x004405C0
                        if (c.eax == 0xBB50E708u) goto loc_004405C0;  // 00441288 jz 0x004405C0
    ua = c.eax; ub = 0xBB86CAB1u;  // 0044128E cmp eax, 0xBB86CAB1
                        goto loc_0043FE07;  // 00441293 jmp 0x0043FE07
                    }
                    if (c.eax == 0xBE5F9A9Fu) goto loc_0043FE09;  // 0044129D jz 0x0043FE09
                    if (c.eax == 0xBE944753u) goto loc_00440D19;  // 004412A8 jz 0x00440D19
    ua = c.eax; ub = 0xBF1ECAAAu;  // 004412AE cmp eax, 0xBF1ECAAA
                    goto loc_0043FF0B;  // 004412B3 jmp 0x0043FF0B
                }
                if (c.eax <= 0xC0F54BD1u) {  // 004412BD jnbe 0x004412E5
                    if (c.eax == 0xC0F54BD1u) goto loc_00440D19;  // 004412BF jz 0x00440D19
                    if (c.eax == 0xBFC60F36u) goto loc_004405C0;  // 004412CA jz 0x004405C0
                    if (c.eax == 0xC07C63AAu) goto loc_0043FE09;  // 004412D5 jz 0x0043FE09
    ua = c.eax; ub = 0xC0BB2676u;  // 004412DB cmp eax, 0xC0BB2676
                    goto loc_00440D13;  // 004412E0 jmp 0x00440D13
                }
                if (c.eax == 0xC0F54BD2u) goto loc_00440D19;  // 004412EA jz 0x00440D19
    ua = c.eax; ub = 0xC0F54BD3u;  // 004412F0 cmp eax, 0xC0F54BD3
                goto loc_00440D13;  // 004412F5 jmp 0x00440D13
            }
            if (c.eax <= 0xC548BCB7u) {  // 004412FF jnbe 0x004413CA
                if (c.eax == 0xC548BCB7u) goto loc_0043FD60;  // 00441305 jz 0x0043FD60
                if (c.eax <= 0xC4813666u) {  // 00441310 jnbe 0x00441371
                    if (c.eax != 0xC4813666u) {  // 00441312 jz 0x00441334
                        if (c.eax == 0xC25F482Cu) goto loc_0043FF11;  // 00441319 jz 0x0043FF11
                        if (c.eax == 0xC271A9CFu) goto loc_0043FF11;  // 00441324 jz 0x0043FF11
    ua = c.eax; ub = 0xC3F4BDFCu;  // 0044132A cmp eax, 0xC3F4BDFC
                        goto loc_00440FCD;  // 0044132F jmp 0x00440FCD
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00441334 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 0044133A jz 0x00441342
                        W32(c.eax, 0x0u);  // 0044133C mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00441342 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00441348 jz 0x00441350
                        W32(c.eax, 0x458EF0u);  // 0044134A mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00441350 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00441356 jz 0x0044135E
                        W32(c.eax, 0x0u);  // 00441358 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 0044135E mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_0043FD98;  // 00441364 jz 0x0043FD98
                    W32(c.eax, 0x458F20u);  // 0044136A mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 00441370 ret
                }
                if (c.eax != 0xC511E266u) {  // 00441376 jz 0x0044138D
                    if (c.eax == 0xC51219A9u) goto loc_0044007C;  // 0044137D jz 0x0044007C
    ua = c.eax; ub = 0xC5121AEEu;  // 00441383 cmp eax, 0xC5121AEE
                    goto loc_0043FD5E;  // 00441388 jmp 0x0043FD5E
                }
                c.eax = R32(c.esp + 0x8u);  // 0044138D mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00441393 jz 0x0044139B
                    W32(c.eax, 0x0u);  // 00441395 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0044139B mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004413A1 jz 0x004413A9
                    W32(c.eax, 0x458F30u);  // 004413A3 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 004413A9 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004413AF jz 0x004413B7
                    W32(c.eax, 0x0u);  // 004413B1 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004413B7 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0043FD98;  // 004413BD jz 0x0043FD98
                W32(c.eax, 0x458EC0u);  // 004413C3 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 004413C9 ret
            }
            if (c.eax <= 0xC8B638D8u) {  // 004413CF jnbe 0x004413F7
                if (c.eax == 0xC8B638D8u) goto loc_0043FF6B;  // 004413D1 jz 0x0043FF6B
                if (c.eax == 0xC54B0523u) goto loc_00440D19;  // 004413DC jz 0x00440D19
                if (c.eax == 0xC6C08C3Fu) goto loc_0043FE09;  // 004413E7 jz 0x0043FE09
    ua = c.eax; ub = 0xC786FA48u;  // 004413ED cmp eax, 0xC786FA48
                goto loc_0043FE07;  // 004413F2 jmp 0x0043FE07
            }
            if (c.eax == 0xC8B639CEu) goto loc_0043FF6B;  // 004413FC jz 0x0043FF6B
    ua = c.eax; ub = 0xC904BB71u;  // 00441402 cmp eax, 0xC904BB71
            goto loc_0043FE07;  // 00441407 jmp 0x0043FE07
        }
        if (c.eax <= 0xD6EAFAD9u) {  // 00441411 jnbe 0x004414B9
            if (c.eax == 0xD6EAFAD9u) goto loc_0043FF11;  // 00441417 jz 0x0043FF11
            if (c.eax <= 0xCE8A66F4u) {  // 00441422 jnbe 0x00441477
                if (c.eax == 0xCE8A66F4u) goto loc_0043FF6B;  // 00441424 jz 0x0043FF6B
                if (c.eax <= 0xCC045C84u) {  // 0044142F jnbe 0x00441457
                    if (c.eax == 0xCC045C84u) goto loc_00441148;  // 00441431 jz 0x00441148
                    if (c.eax == 0xCBFBA6D8u) goto loc_0043FE09;  // 0044143C jz 0x0043FE09
                    if (c.eax == 0xCBFFAC0Du) goto loc_004405C0;  // 00441447 jz 0x004405C0
    ua = c.eax; ub = 0xCC043125u;  // 0044144D cmp eax, 0xCC043125
                    goto loc_00440076;  // 00441452 jmp 0x00440076
                }
                if (c.eax == 0xCC2BACA1u) goto loc_0043FF11;  // 0044145C jz 0x0043FF11
                if (c.eax == 0xCD84C908u) goto loc_0043FE09;  // 00441467 jz 0x0043FE09
    ua = c.eax; ub = 0xCE29C482u;  // 0044146D cmp eax, 0xCE29C482
                goto loc_0043FE07;  // 00441472 jmp 0x0043FE07
            }
            if (c.eax <= 0xD553F35Au) {  // 0044147C jnbe 0x004414A4
                if (c.eax == 0xD553F35Au) goto loc_0043FE09;  // 0044147E jz 0x0043FE09
                if (c.eax == 0xCF1E52A5u) goto loc_0044007C;  // 00441489 jz 0x0044007C
                if (c.eax == 0xD1C52A4Fu) goto loc_0043FF11;  // 00441494 jz 0x0043FF11
    ua = c.eax; ub = 0xD4133AF2u;  // 0044149A cmp eax, 0xD4133AF2
                goto loc_0043FE07;  // 0044149F jmp 0x0043FE07
            }
            if (c.eax == 0xD57E151Du) goto loc_00440D19;  // 004414A9 jz 0x00440D19
    ua = c.eax; ub = 0xD66DCF8Cu;  // 004414AF cmp eax, 0xD66DCF8C
            goto loc_0043FE07;  // 004414B4 jmp 0x0043FE07
        }
        if (c.eax <= 0xD91E5C5Bu) {  // 004414BE jnbe 0x00441508
            if (c.eax == 0xD91E5C5Bu) goto loc_0043FF11;  // 004414C0 jz 0x0043FF11
            if (c.eax <= 0xD8DBB2BBu) {  // 004414CB jnbe 0x004414F3
                if (c.eax == 0xD8DBB2BBu) goto loc_0043FF11;  // 004414CD jz 0x0043FF11
                if (c.eax == 0xD70ABFB1u) goto loc_0043FF11;  // 004414D8 jz 0x0043FF11
                if (c.eax == 0xD82F7174u) goto loc_004405C0;  // 004414E3 jz 0x004405C0
    ua = c.eax; ub = 0xD850F89Eu;  // 004414E9 cmp eax, 0xD850F89E
                goto loc_00440FCD;  // 004414EE jmp 0x00440FCD
            }
            if (c.eax == 0xD8E13E71u) goto loc_00440D19;  // 004414F8 jz 0x00440D19
    ua = c.eax; ub = 0xD91B375Du;  // 004414FE cmp eax, 0xD91B375D
            goto loc_00441142;  // 00441503 jmp 0x00441142
        }
        if (c.eax <= 0xDBCF23C0u) {  // 0044150D jnbe 0x00441535
            if (c.eax == 0xDBCF23C0u) goto loc_00440D19;  // 0044150F jz 0x00440D19
            if (c.eax == 0xD952B5CFu) goto loc_0044007C;  // 0044151A jz 0x0044007C
            if (c.eax == 0xDA24DBE7u) goto loc_0044007C;  // 00441525 jz 0x0044007C
    ua = c.eax; ub = 0xDBC2AA3Cu;  // 0044152B cmp eax, 0xDBC2AA3C
            goto loc_00440D13;  // 00441530 jmp 0x00440D13
        }
        if (c.eax == 0xDCE273FBu) goto loc_004405C0;  // 0044153A jz 0x004405C0
    ua = c.eax; ub = 0xDD7E1820u;  // 00441540 cmp eax, 0xDD7E1820
        goto loc_0043FE07;  // 00441545 jmp 0x0043FE07
    }
    if (c.eax <= 0xEC099BBCu) {  // 0044154F jnbe 0x00441713
        if (c.eax == 0xEC099BBCu) goto loc_0043FF11;  // 00441555 jz 0x0043FF11
        if (c.eax <= 0xE2C9CCDDu) {  // 00441560 jnbe 0x00441645
            if (c.eax == 0xE2C9CCDDu) goto loc_0043FE09;  // 00441566 jz 0x0043FE09
            if (c.eax <= 0xE0B632E2u) {  // 00441571 jnbe 0x00441603
                if (c.eax == 0xE0B632E2u) goto loc_00440388;  // 00441577 jz 0x00440388
                if (c.eax <= 0xDF09FD77u) {  // 00441582 jnbe 0x004415AA
                    if (c.eax == 0xDF09FD77u) goto loc_0043FF6B;  // 00441584 jz 0x0043FF6B
                    if (c.eax == 0xDE065107u) goto loc_0043FE09;  // 0044158F jz 0x0043FE09
                    if (c.eax == 0xDECA7F50u) goto loc_0043FD60;  // 0044159A jz 0x0043FD60
    ua = c.eax; ub = 0xDEDBF624u;  // 004415A0 cmp eax, 0xDEDBF624
                    goto loc_00440D13;  // 004415A5 jmp 0x00440D13
                }
                if (c.eax == 0xDFE2186Cu) goto loc_0043FF11;  // 004415AF jz 0x0043FF11
                if (c.eax != 0xE057503Bu) {  // 004415BA jz 0x004415C6
    ua = c.eax; ub = 0xE0B632E1u;  // 004415BC cmp eax, 0xE0B632E1
                    goto loc_00440382;  // 004415C1 jmp 0x00440382
                }
                c.eax = R32(c.esp + 0x8u);  // 004415C6 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004415CC jz 0x004415D4
                    W32(c.eax, 0x0u);  // 004415CE mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004415D4 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004415DA jz 0x004415E2
                    W32(c.eax, 0x458F30u);  // 004415DC mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 004415E2 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004415E8 jz 0x004415F0
                    W32(c.eax, 0x0u);  // 004415EA mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004415F0 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0043FD98;  // 004415F6 jz 0x0043FD98
                W32(c.eax, 0x458EC0u);  // 004415FC mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00441602 ret
            }
            if (c.eax <= 0xE223C6AAu) {  // 00441608 jnbe 0x00441630
                if (c.eax == 0xE223C6AAu) goto loc_0043FF6B;  // 0044160A jz 0x0043FF6B
                if (c.eax == 0xE0E46B1Du) goto loc_0043FF11;  // 00441615 jz 0x0043FF11
                if (c.eax == 0xE104FD5Cu) goto loc_0043FD60;  // 00441620 jz 0x0043FD60
    ua = c.eax; ub = 0xE223AAD3u;  // 00441626 cmp eax, 0xE223AAD3
                goto loc_0043FE07;  // 0044162B jmp 0x0043FE07
            }
            if (c.eax == 0xE29137E5u) goto loc_00440D19;  // 00441635 jz 0x00440D19
    ua = c.eax; ub = 0xE2A39A33u;  // 0044163B cmp eax, 0xE2A39A33
            goto loc_0043FD5E;  // 00441640 jmp 0x0043FD5E
        }
        if (c.eax <= 0xE6F61FA4u) {  // 0044164A jnbe 0x004416D1
            if (c.eax == 0xE6F61FA4u) goto loc_0043FF11;  // 00441650 jz 0x0043FF11
            if (c.eax <= 0xE5D3774Fu) {  // 0044165B jnbe 0x004416BC
                if (c.eax == 0xE5D3774Fu) goto loc_0043FF11;  // 0044165D jz 0x0043FF11
                if (c.eax == 0xE2E8D8A5u) goto loc_00441148;  // 00441668 jz 0x00441148
                if (c.eax != 0xE337F297u) {  // 00441673 jz 0x0044167F
    ua = c.eax; ub = 0xE33CB884u;  // 00441675 cmp eax, 0xE33CB884
                    goto loc_0043FF0B;  // 0044167A jmp 0x0043FF0B
                }
                c.eax = R32(c.esp + 0x8u);  // 0044167F mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00441685 jz 0x0044168D
                    W32(c.eax, 0x0u);  // 00441687 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0044168D mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00441693 jz 0x0044169B
                    W32(c.eax, 0x45E210u);  // 00441695 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 0044169B mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004416A1 jz 0x004416A9
                    W32(c.eax, 0x0u);  // 004416A3 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004416A9 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0043FD98;  // 004416AF jz 0x0043FD98
                W32(c.eax, 0x45E330u);  // 004416B5 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 004416BB ret
            }
            if (c.eax == 0xE5D3A68Du) goto loc_0043FF11;  // 004416C1 jz 0x0043FF11
    ua = c.eax; ub = 0xE5F891D2u;  // 004416C7 cmp eax, 0xE5F891D2
            goto loc_0043FE07;  // 004416CC jmp 0x0043FE07
        }
        if (c.eax <= 0xEC02FC10u) {  // 004416D6 jnbe 0x004416FE
            if (c.eax == 0xEC02FC10u) goto loc_0043FF11;  // 004416D8 jz 0x0043FF11
            if (c.eax == 0xE6F61FA7u) goto loc_0043FF11;  // 004416E3 jz 0x0043FF11
            if (c.eax == 0xE86F599Au) goto loc_0043FF11;  // 004416EE jz 0x0043FF11
    ua = c.eax; ub = 0xEA4A313Au;  // 004416F4 cmp eax, 0xEA4A313A
            goto loc_0043FE07;  // 004416F9 jmp 0x0043FE07
        }
        if (c.eax == 0xEC05B8E0u) goto loc_0043FF11;  // 00441703 jz 0x0043FF11
    ua = c.eax; ub = 0xEC070BE6u;  // 00441709 cmp eax, 0xEC070BE6
        goto loc_0043FE07;  // 0044170E jmp 0x0043FE07
    }
    if (c.eax <= 0xF1FEA246u) {  // 00441718 jnbe 0x004417C0
        if (c.eax == 0xF1FEA246u) goto loc_00440D19;  // 0044171E jz 0x00440D19
        if (c.eax <= 0xEDC6DDD3u) {  // 00441729 jnbe 0x0044177E
            if (c.eax == 0xEDC6DDD3u) goto loc_0043FDB2;  // 0044172B jz 0x0043FDB2
            if (c.eax <= 0xEC299128u) {  // 00441736 jnbe 0x0044175E
                if (c.eax == 0xEC299128u) goto loc_00440D19;  // 00441738 jz 0x00440D19
                if (c.eax == 0xEC0A1800u) goto loc_0043FF6B;  // 00441743 jz 0x0043FF6B
                if (c.eax == 0xEC0B8919u) goto loc_0043FF11;  // 0044174E jz 0x0043FF11
    ua = c.eax; ub = 0xEC0BD591u;  // 00441754 cmp eax, 0xEC0BD591
                goto loc_0043FF0B;  // 00441759 jmp 0x0043FF0B
            }
            if (c.eax == 0xEC2BCFDDu) goto loc_0043FF11;  // 00441763 jz 0x0043FF11
            if (c.eax == 0xEC5D0F65u) goto loc_0043FE09;  // 0044176E jz 0x0043FE09
    ua = c.eax; ub = 0xED6F4CCCu;  // 00441774 cmp eax, 0xED6F4CCC
            goto loc_00440D13;  // 00441779 jmp 0x00440D13
        }
        if (c.eax <= 0xEEADF3F2u) {  // 00441783 jnbe 0x004417AB
            if (c.eax == 0xEEADF3F2u) goto loc_0044007C;  // 00441785 jz 0x0044007C
            if (c.eax == 0xEE367AFAu) goto loc_0043FE09;  // 00441790 jz 0x0043FE09
            if (c.eax == 0xEE885A52u) goto loc_0043FE09;  // 0044179B jz 0x0043FE09
    ua = c.eax; ub = 0xEEAD8089u;  // 004417A1 cmp eax, 0xEEAD8089
            goto loc_00440076;  // 004417A6 jmp 0x00440076
        }
        if (c.eax == 0xEF260D98u) goto loc_0043FD60;  // 004417B0 jz 0x0043FD60
    ua = c.eax; ub = 0xEF6522F9u;  // 004417B6 cmp eax, 0xEF6522F9
        goto loc_00440076;  // 004417BB jmp 0x00440076
    }
    if (c.eax <= 0xFA79D674u) {  // 004417C5 jnbe 0x0044180F
        if (c.eax == 0xFA79D674u) goto loc_004405C0;  // 004417C7 jz 0x004405C0
        if (c.eax <= 0xF895A04Cu) {  // 004417D2 jnbe 0x004417FA
            if (c.eax == 0xF895A04Cu) goto loc_004405C0;  // 004417D4 jz 0x004405C0
            if (c.eax == 0xF203DF5Eu) goto loc_0043FF11;  // 004417DF jz 0x0043FF11
            if (c.eax == 0xF3B8DCE5u) goto loc_0043FE09;  // 004417EA jz 0x0043FE09
    ua = c.eax; ub = 0xF56955A1u;  // 004417F0 cmp eax, 0xF56955A1
            goto loc_0043FE07;  // 004417F5 jmp 0x0043FE07
        }
        if (c.eax == 0xF8B8E073u) goto loc_00440FD3;  // 004417FF jz 0x00440FD3
    ua = c.eax; ub = 0xF8CB7452u;  // 00441805 cmp eax, 0xF8CB7452
        goto loc_0043FF0B;  // 0044180A jmp 0x0043FF0B
    }
    if (c.eax <= 0xFD6181BDu) {  // 00441814 jnbe 0x0044183C
        if (c.eax == 0xFD6181BDu) goto loc_0043FE09;  // 00441816 jz 0x0043FE09
        if (c.eax == 0xFA9A8384u) goto loc_0043FE09;  // 00441821 jz 0x0043FE09
        if (c.eax == 0xFBAC8485u) goto loc_0043FE09;  // 0044182C jz 0x0043FE09
    ua = c.eax; ub = 0xFD2768EAu;  // 00441832 cmp eax, 0xFD2768EA
        goto loc_0043FDB0;  // 00441837 jmp 0x0043FDB0
    }
    if (c.eax == 0xFE9BB316u) goto loc_0043FD60;  // 00441841 jz 0x0043FD60
    ua = c.eax; ub = 0xFF7C2A57u;  // 00441847 cmp eax, 0xFF7C2A57
    goto loc_0043FF0B;  // 0044184C jmp 0x0043FF0B
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0043FCD0) { decomp::BroLvl_prologue_LookupThreadInfoByHash(ctx); }
