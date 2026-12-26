// script / GELA mission section, agent 2 round 32: gela level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_gela_GetFunctionByHash (005E1ED0): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_gela_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 005E1ED0 mov eax, [esp+0x04]
    if (c.eax > 0x80BDB846u) goto loc_005E2DC8;  // 005E1ED9 jnbe 0x005E2DC8
    if (c.eax == 0x80BDB846u) goto loc_005E246E;  // 005E1EDF jz 0x005E246E
    if (c.eax > 0x30248704u) goto loc_005E2784;  // 005E1EEA jnbe 0x005E2784
    if (c.eax == 0x30248704u) goto loc_005E202E;  // 005E1EF0 jz 0x005E202E
    if (c.eax > 0x175567A8u) goto loc_005E2415;  // 005E1EFB jnbe 0x005E2415
    if (c.eax == 0x175567A8u) goto loc_005E2982;  // 005E1F01 jz 0x005E2982
    if (c.eax > 0x881AAD6u) goto loc_005E2228;  // 005E1F0C jnbe 0x005E2228
    if (c.eax == 0x881AAD6u) goto loc_005E20CE;  // 005E1F12 jz 0x005E20CE
    if (c.eax > 0x5374CC6u) goto loc_005E215A;  // 005E1F1D jnbe 0x005E215A
    if (c.eax == 0x5374CC6u) goto loc_005E211D;  // 005E1F23 jz 0x005E211D
    if (c.eax > 0x398AE8u) goto loc_005E20A8;  // 005E1F2E jnbe 0x005E20A8
    if (c.eax == 0x398AE8u) goto loc_005E206B;  // 005E1F34 jz 0x005E206B
    if (c.eax > 0x325B53u) goto loc_005E200D;  // 005E1F3F jnbe 0x005E200D
    if (c.eax == 0x325B53u) goto loc_005E1F60;  // 005E1F45 jz 0x005E1F60
    if (c.eax == 0x1B227u) goto loc_005E1FD4;  // 005E1F4C jz 0x005E1FD4
    if (c.eax == 0x1CD93u) goto loc_005E1F99;  // 005E1F57 jz 0x005E1F99
    zf = c.eax == 0x30B1C2u;  // 005E1F59 cmp eax, 0x30B1C2
loc_005E1F5E:
    if (!zf) goto loc_005E1F98;  // 005E1F5E jnz 0x005E1F98
loc_005E1F60:
    c.eax = R32(c.esp + 0x8u);  // 005E1F60 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E1F66 jz 0x005E1F6E
        W32(c.eax, 0x0u);  // 005E1F68 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E1F6E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E1F74 jz 0x005E1F7C
        W32(c.eax, 0x45CFD0u);  // 005E1F76 mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 005E1F7C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E1F82 jz 0x005E1F8A
        W32(c.eax, 0x0u);  // 005E1F84 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E1F8A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E1F90 jz 0x005E1F98
    W32(c.eax, 0x45E330u);  // 005E1F92 mov dword ptr [eax], 0x45E330
loc_005E1F98:
    return Ret(c);  // 005E1F98 ret
loc_005E1F99:
    c.eax = R32(c.esp + 0x8u);  // 005E1F99 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E1F9F jz 0x005E1FA7
        W32(c.eax, 0x0u);  // 005E1FA1 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E1FA7 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E1FAD jz 0x005E1FB5
        W32(c.eax, 0x45D030u);  // 005E1FAF mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 005E1FB5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E1FBB jz 0x005E1FC3
        W32(c.eax, 0x0u);  // 005E1FBD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E1FC3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E1FC9 jz 0x005E1F98
    W32(c.eax, 0x45E330u);  // 005E1FCB mov dword ptr [eax], 0x45E330
    return Ret(c);  // 005E1FD1 ret
loc_005E1FD2:
    if (!zf) goto loc_005E1F98;  // 005E1FD2 jnz 0x005E1F98
loc_005E1FD4:
    c.eax = R32(c.esp + 0x8u);  // 005E1FD4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E1FDA jz 0x005E1FE2
        W32(c.eax, 0x0u);  // 005E1FDC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E1FE2 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E1FE8 jz 0x005E1FF0
        W32(c.eax, 0x458E40u);  // 005E1FEA mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 005E1FF0 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E1FF6 jz 0x005E1FFE
        W32(c.eax, 0x0u);  // 005E1FF8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E1FFE mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E2004 jz 0x005E1F98
    W32(c.eax, 0x458F20u);  // 005E2006 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 005E200C ret
loc_005E200D:
    if (c.eax == 0x339844u) goto loc_005E246E;  // 005E2012 jz 0x005E246E
    if (c.eax == 0x382B25u) goto loc_005E20CE;  // 005E201D jz 0x005E20CE
    zf = c.eax == 0x38B194u;  // 005E2023 cmp eax, 0x38B194
loc_005E2028:
    if (!zf) goto loc_005E1F98;  // 005E2028 jnz 0x005E1F98
loc_005E202E:
    c.eax = R32(c.esp + 0x8u);  // 005E202E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2034 jz 0x005E203C
        W32(c.eax, 0x0u);  // 005E2036 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E203C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E2042 jz 0x005E204A
        W32(c.eax, 0x458F30u);  // 005E2044 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E204A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E2050 jz 0x005E2058
        W32(c.eax, 0x0u);  // 005E2052 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2058 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E205E jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E2064 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E206A ret
loc_005E206B:
    c.eax = R32(c.esp + 0x8u);  // 005E206B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2071 jz 0x005E2079
        W32(c.eax, 0x0u);  // 005E2073 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E2079 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E207F jz 0x005E2087
        W32(c.eax, 0x458F30u);  // 005E2081 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E2087 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E208D jz 0x005E2095
        W32(c.eax, 0x0u);  // 005E208F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2095 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E209B jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E20A1 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E20A7 ret
loc_005E20A8:
    if (c.eax > 0x2F1DFC6u) goto loc_005E210B;  // 005E20AD jnbe 0x005E210B
    if (c.eax == 0x2F1DFC6u) goto loc_005E20CE;  // 005E20AF jz 0x005E20CE
    if (c.eax == 0x1757A0Eu) goto loc_005E23C3;  // 005E20B6 jz 0x005E23C3
    if (c.eax == 0x26E8E55u) goto loc_005E20CE;  // 005E20C1 jz 0x005E20CE
    zf = c.eax == 0x2D62A20u;  // 005E20C3 cmp eax, 0x2D62A20
loc_005E20C8:
    if (!zf) goto loc_005E1F98;  // 005E20C8 jnz 0x005E1F98
loc_005E20CE:
    c.eax = R32(c.esp + 0x8u);  // 005E20CE mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E20D4 jz 0x005E20DC
        W32(c.eax, 0x11DA60u);  // 005E20D6 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 005E20DC mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E20E2 jz 0x005E20EA
        W32(c.eax, 0x458F30u);  // 005E20E4 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E20EA mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E20F0 jz 0x005E20F8
        W32(c.eax, 0x11DA70u);  // 005E20F2 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 005E20F8 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E20FE jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E2104 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E210A ret
loc_005E210B:
    if (c.eax == 0x3375C37u) goto loc_005E20CE;  // 005E2110 jz 0x005E20CE
    zf = c.eax == 0x4F6B3C6u;  // 005E2112 cmp eax, 0x4F6B3C6
loc_005E2117:
    if (!zf) goto loc_005E1F98;  // 005E2117 jnz 0x005E1F98
loc_005E211D:
    c.eax = R32(c.esp + 0x8u);  // 005E211D mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2123 jz 0x005E212B
        W32(c.eax, 0x0u);  // 005E2125 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E212B mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E2131 jz 0x005E2139
        W32(c.eax, 0x458F30u);  // 005E2133 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E2139 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E213F jz 0x005E2147
        W32(c.eax, 0x0u);  // 005E2141 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2147 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E214D jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E2153 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E2159 ret
loc_005E215A:
    if (c.eax <= 0x62BEA65u) {  // 005E215F jnbe 0x005E21E6
        if (c.eax == 0x62BEA65u) goto loc_005E3635;  // 005E2165 jz 0x005E3635
        if (c.eax <= 0x5C4CEB7u) {  // 005E2170 jnbe 0x005E21D1
            if (c.eax == 0x5C4CEB7u) goto loc_005E1F60;  // 005E2172 jz 0x005E1F60
            if (c.eax != 0x53FE992u) {  // 005E217D jz 0x005E2194
                if (c.eax == 0x5903940u) goto loc_005E20CE;  // 005E2184 jz 0x005E20CE
                zf = c.eax == 0x5A82FEDu;  // 005E218A cmp eax, 0x5A82FED
                goto loc_005E20C8;  // 005E218F jmp 0x005E20C8
            }
            c.eax = R32(c.esp + 0x8u);  // 005E2194 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 005E219A jz 0x005E21A2
                W32(c.eax, 0x0u);  // 005E219C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 005E21A2 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 005E21A8 jz 0x005E21B0
                W32(c.eax, 0x45E600u);  // 005E21AA mov dword ptr [eax], 0x45E600
            }
            c.eax = R32(c.esp + 0x10u);  // 005E21B0 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 005E21B6 jz 0x005E21BE
                W32(c.eax, 0x0u);  // 005E21B8 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 005E21BE mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_005E1F98;  // 005E21C4 jz 0x005E1F98
            W32(c.eax, 0x45E660u);  // 005E21CA mov dword ptr [eax], 0x45E660
            return Ret(c);  // 005E21D0 ret
        }
        if (c.eax == 0x5D2529Au) goto loc_005E3635;  // 005E21D6 jz 0x005E3635
        zf = c.eax == 0x605894Eu;  // 005E21DC cmp eax, 0x605894E
        goto loc_005E1F5E;  // 005E21E1 jmp 0x005E1F5E
    }
    if (c.eax <= 0x718B2C3u) {  // 005E21EB jnbe 0x005E2213
        if (c.eax == 0x718B2C3u) goto loc_005E246E;  // 005E21ED jz 0x005E246E
        if (c.eax == 0x6F63273u) goto loc_005E20CE;  // 005E21F8 jz 0x005E20CE
        if (c.eax == 0x70009E5u) goto loc_005E23C3;  // 005E2203 jz 0x005E23C3
        zf = c.eax == 0x70B8A34u;  // 005E2209 cmp eax, 0x70B8A34
        goto loc_005E20C8;  // 005E220E jmp 0x005E20C8
    }
    if (c.eax == 0x7355C08u) goto loc_005E23C3;  // 005E2218 jz 0x005E23C3
    zf = c.eax == 0x86550BEu;  // 005E221E cmp eax, 0x86550BE
    goto loc_005E20C8;  // 005E2223 jmp 0x005E20C8
loc_005E2228:
    if (c.eax > 0xF865995u) goto loc_005E2308;  // 005E222D jnbe 0x005E2308
    if (c.eax == 0xF865995u) goto loc_005E20CE;  // 005E2233 jz 0x005E20CE
    if (c.eax <= 0xC4D3FA0u) {  // 005E223E jnbe 0x005E2288
        if (c.eax == 0xC4D3FA0u) goto loc_005E3635;  // 005E2240 jz 0x005E3635
        if (c.eax <= 0xB74E4E8u) {  // 005E224B jnbe 0x005E2273
            if (c.eax == 0xB74E4E8u) goto loc_005E20CE;  // 005E224D jz 0x005E20CE
            if (c.eax == 0x95A5675u) goto loc_005E283A;  // 005E2258 jz 0x005E283A
            if (c.eax == 0xAA8C328u) goto loc_005E246E;  // 005E2263 jz 0x005E246E
            zf = c.eax == 0xAEDCB08u;  // 005E2269 cmp eax, 0xAEDCB08
            goto loc_005E362F;  // 005E226E jmp 0x005E362F
        }
        if (c.eax == 0xBC3EFC4u) goto loc_005E20CE;  // 005E2278 jz 0x005E20CE
        zf = c.eax == 0xBFD0E20u;  // 005E227E cmp eax, 0xBFD0E20
        goto loc_005E20C8;  // 005E2283 jmp 0x005E20C8
    }
    if (c.eax > 0xE22C955u) goto loc_005E22F3;  // 005E228D jnbe 0x005E22F3
    if (c.eax == 0xE22C955u) goto loc_005E20CE;  // 005E228F jz 0x005E20CE
    if (c.eax == 0xCA29C7Fu) goto loc_005E2982;  // 005E229A jz 0x005E2982
    if (c.eax == 0xCCEE5C1u) goto loc_005E2982;  // 005E22A5 jz 0x005E2982
    zf = c.eax == 0xD60FB3Du;  // 005E22AB cmp eax, 0xD60FB3D
loc_005E22B0:
    if (!zf) goto loc_005E1F98;  // 005E22B0 jnz 0x005E1F98
loc_005E22B6:
    c.eax = R32(c.esp + 0x8u);  // 005E22B6 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E22BC jz 0x005E22C4
        W32(c.eax, 0x0u);  // 005E22BE mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E22C4 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E22CA jz 0x005E22D2
        W32(c.eax, 0x458F30u);  // 005E22CC mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E22D2 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E22D8 jz 0x005E22E0
        W32(c.eax, 0x0u);  // 005E22DA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E22E0 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E22E6 jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E22EC mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E22F2 ret
loc_005E22F3:
    if (c.eax == 0xE297820u) goto loc_005E20CE;  // 005E22F8 jz 0x005E20CE
    zf = c.eax == 0xE625B35u;  // 005E22FE cmp eax, 0xE625B35
    goto loc_005E20C8;  // 005E2303 jmp 0x005E20C8
loc_005E2308:
    if (c.eax <= 0x14B95ADAu) {  // 005E230D jnbe 0x005E2399
        if (c.eax == 0x14B95ADAu) goto loc_005E246E;  // 005E2313 jz 0x005E246E
        if (c.eax <= 0x14264808u) {  // 005E231E jnbe 0x005E2384
            if (c.eax == 0x14264808u) goto loc_005E23C3;  // 005E2320 jz 0x005E23C3
            if (c.eax == 0xFC14A52u) goto loc_005E246E;  // 005E232B jz 0x005E246E
            if (c.eax == 0xFEDDBEAu) goto loc_005E20CE;  // 005E2336 jz 0x005E20CE
            if (c.eax != 0x12993A44u) goto loc_005E1F98;  // 005E2341 jnz 0x005E1F98
            c.eax = R32(c.esp + 0x8u);  // 005E2347 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 005E234D jz 0x005E2355
                W32(c.eax, 0x0u);  // 005E234F mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 005E2355 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 005E235B jz 0x005E2363
                W32(c.eax, 0x45BC20u);  // 005E235D mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 005E2363 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 005E2369 jz 0x005E2371
                W32(c.eax, 0x0u);  // 005E236B mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 005E2371 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_005E1F98;  // 005E2377 jz 0x005E1F98
            W32(c.eax, 0x45BC80u);  // 005E237D mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 005E2383 ret
        }
        if (c.eax == 0x142A3D9Eu) goto loc_005E3635;  // 005E2389 jz 0x005E3635
        zf = c.eax == 0x147BEB00u;  // 005E238F cmp eax, 0x147BEB00
        goto loc_005E20C8;  // 005E2394 jmp 0x005E20C8
    }
    if (c.eax > 0x16E6CF7Eu) goto loc_005E2400;  // 005E239E jnbe 0x005E2400
    if (c.eax == 0x16E6CF7Eu) goto loc_005E3635;  // 005E23A0 jz 0x005E3635
    if (c.eax == 0x16246D58u) goto loc_005E20CE;  // 005E23AB jz 0x005E20CE
    if (c.eax == 0x1666E7CFu) goto loc_005E23C3;  // 005E23B6 jz 0x005E23C3
    zf = c.eax == 0x166FE566u;  // 005E23B8 cmp eax, 0x166FE566
loc_005E23BD:
    if (!zf) goto loc_005E1F98;  // 005E23BD jnz 0x005E1F98
loc_005E23C3:
    c.eax = R32(c.esp + 0x8u);  // 005E23C3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E23C9 jz 0x005E23D1
        W32(c.eax, 0x11DA40u);  // 005E23CB mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 005E23D1 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E23D7 jz 0x005E23DF
        W32(c.eax, 0x458ED0u);  // 005E23D9 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 005E23DF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E23E5 jz 0x005E23ED
        W32(c.eax, 0x11DA90u);  // 005E23E7 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 005E23ED mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E23F3 jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E23F9 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E23FF ret
loc_005E2400:
    if (c.eax == 0x17138232u) goto loc_005E3635;  // 005E2405 jz 0x005E3635
    zf = c.eax == 0x1751689Cu;  // 005E240B cmp eax, 0x1751689C
    goto loc_005E20C8;  // 005E2410 jmp 0x005E20C8
loc_005E2415:
    if (c.eax > 0x22CB4CDDu) goto loc_005E25DB;  // 005E241A jnbe 0x005E25DB
    if (c.eax == 0x22CB4CDDu) goto loc_005E3635;  // 005E2420 jz 0x005E3635
    if (c.eax > 0x1E46F957u) goto loc_005E254A;  // 005E242B jnbe 0x005E254A
    if (c.eax == 0x1E46F957u) goto loc_005E246E;  // 005E2431 jz 0x005E246E
    if (c.eax > 0x1A7E7545u) goto loc_005E2508;  // 005E2438 jnbe 0x005E2508
    if (c.eax == 0x1A7E7545u) goto loc_005E3635;  // 005E243E jz 0x005E3635
    if (c.eax > 0x18B0887Bu) goto loc_005E24E8;  // 005E2449 jnbe 0x005E24E8
    if (c.eax == 0x18B0887Bu) goto loc_005E246E;  // 005E244F jz 0x005E246E
    if (c.eax == 0x1791F035u) goto loc_005E24AB;  // 005E2456 jz 0x005E24AB
    if (c.eax == 0x185CAC5Bu) goto loc_005E20CE;  // 005E245D jz 0x005E20CE
    zf = c.eax == 0x185DADCAu;  // 005E2463 cmp eax, 0x185DADCA
loc_005E2468:
    if (!zf) goto loc_005E1F98;  // 005E2468 jnz 0x005E1F98
loc_005E246E:
    c.eax = R32(c.esp + 0x8u);  // 005E246E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2474 jz 0x005E247C
        W32(c.eax, 0x0u);  // 005E2476 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E247C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E2482 jz 0x005E248A
        W32(c.eax, 0x458E20u);  // 005E2484 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 005E248A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E2490 jz 0x005E2498
        W32(c.eax, 0x0u);  // 005E2492 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2498 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E249E jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E24A4 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E24AA ret
loc_005E24AB:
    c.eax = R32(c.esp + 0x8u);  // 005E24AB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E24B1 jz 0x005E24B9
        W32(c.eax, 0x0u);  // 005E24B3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E24B9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E24BF jz 0x005E24C7
        W32(c.eax, 0x45E150u);  // 005E24C1 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 005E24C7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E24CD jz 0x005E24D5
        W32(c.eax, 0x0u);  // 005E24CF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E24D5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E24DB jz 0x005E1F98
    W32(c.eax, 0x45E330u);  // 005E24E1 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 005E24E7 ret
loc_005E24E8:
    if (c.eax == 0x18CD6AF8u) goto loc_005E20CE;  // 005E24ED jz 0x005E20CE
    if (c.eax == 0x19738AF8u) goto loc_005E246E;  // 005E24F8 jz 0x005E246E
    zf = c.eax == 0x19A3D654u;  // 005E24FE cmp eax, 0x19A3D654
    goto loc_005E2468;  // 005E2503 jmp 0x005E2468
loc_005E2508:
    if (c.eax <= 0x1CCAAAF3u) {  // 005E250D jnbe 0x005E2535
        if (c.eax == 0x1CCAAAF3u) goto loc_005E20CE;  // 005E250F jz 0x005E20CE
        if (c.eax == 0x1AA720D8u) goto loc_005E20CE;  // 005E251A jz 0x005E20CE
        if (c.eax == 0x1CC418A4u) goto loc_005E3635;  // 005E2525 jz 0x005E3635
        zf = c.eax == 0x1CC76848u;  // 005E252B cmp eax, 0x1CC76848
        goto loc_005E362F;  // 005E2530 jmp 0x005E362F
    }
    if (c.eax == 0x1DE0C645u) goto loc_005E2982;  // 005E253A jz 0x005E2982
    zf = c.eax == 0x1E0D2E88u;  // 005E2540 cmp eax, 0x1E0D2E88
    goto loc_005E362F;  // 005E2545 jmp 0x005E362F
loc_005E254A:
    if (c.eax <= 0x2181000Bu) {  // 005E254F jnbe 0x005E2599
        if (c.eax == 0x2181000Bu) goto loc_005E2982;  // 005E2551 jz 0x005E2982
        if (c.eax <= 0x20B11EFCu) {  // 005E255C jnbe 0x005E2584
            if (c.eax == 0x20B11EFCu) goto loc_005E20CE;  // 005E255E jz 0x005E20CE
            if (c.eax == 0x1EA97196u) goto loc_005E246E;  // 005E2569 jz 0x005E246E
            if (c.eax == 0x1EE3F374u) goto loc_005E20CE;  // 005E2574 jz 0x005E20CE
            zf = c.eax == 0x1FBF2135u;  // 005E257A cmp eax, 0x1FBF2135
            goto loc_005E362F;  // 005E257F jmp 0x005E362F
        }
        if (c.eax == 0x210B183Cu) goto loc_005E3635;  // 005E2589 jz 0x005E3635
        zf = c.eax == 0x217D7784u;  // 005E258F cmp eax, 0x217D7784
        goto loc_005E2468;  // 005E2594 jmp 0x005E2468
    }
    if (c.eax <= 0x227464A0u) {  // 005E259E jnbe 0x005E25C6
        if (c.eax == 0x227464A0u) goto loc_005E20CE;  // 005E25A0 jz 0x005E20CE
        if (c.eax == 0x22282CA0u) goto loc_005E3635;  // 005E25AB jz 0x005E3635
        if (c.eax == 0x2263CE3Du) goto loc_005E20CE;  // 005E25B6 jz 0x005E20CE
        zf = c.eax == 0x2266F963u;  // 005E25BC cmp eax, 0x2266F963
        goto loc_005E20C8;  // 005E25C1 jmp 0x005E20C8
    }
    if (c.eax == 0x22950D34u) goto loc_005E3635;  // 005E25CB jz 0x005E3635
    zf = c.eax == 0x2297B461u;  // 005E25D1 cmp eax, 0x2297B461
    goto loc_005E23BD;  // 005E25D6 jmp 0x005E23BD
loc_005E25DB:
    if (c.eax <= 0x2AFA5406u) {  // 005E25E0 jnbe 0x005E267D
        if (c.eax == 0x2AFA5406u) goto loc_005E2982;  // 005E25E6 jz 0x005E2982
        if (c.eax <= 0x27CC2178u) {  // 005E25F1 jnbe 0x005E263B
            if (c.eax == 0x27CC2178u) goto loc_005E22B6;  // 005E25F3 jz 0x005E22B6
            if (c.eax <= 0x25BF26C6u) {  // 005E25FE jnbe 0x005E2626
                if (c.eax == 0x25BF26C6u) goto loc_005E23C3;  // 005E2600 jz 0x005E23C3
                if (c.eax == 0x230139DEu) goto loc_005E202E;  // 005E260B jz 0x005E202E
                if (c.eax == 0x236FC839u) goto loc_005E22B6;  // 005E2616 jz 0x005E22B6
                zf = c.eax == 0x257ACBA4u;  // 005E261C cmp eax, 0x257ACBA4
                goto loc_005E20C8;  // 005E2621 jmp 0x005E20C8
            }
            if (c.eax == 0x262B2A4Bu) goto loc_005E246E;  // 005E262B jz 0x005E246E
            zf = c.eax == 0x2663B762u;  // 005E2631 cmp eax, 0x2663B762
            goto loc_005E20C8;  // 005E2636 jmp 0x005E20C8
        }
        if (c.eax <= 0x28667A5Bu) {  // 005E2640 jnbe 0x005E2668
            if (c.eax == 0x28667A5Bu) goto loc_005E22B6;  // 005E2642 jz 0x005E22B6
            if (c.eax == 0x27ED5A85u) goto loc_005E20CE;  // 005E264D jz 0x005E20CE
            if (c.eax == 0x27F6BBD8u) goto loc_005E20CE;  // 005E2658 jz 0x005E20CE
            zf = c.eax == 0x2861269Au;  // 005E265E cmp eax, 0x2861269A
            goto loc_005E20C8;  // 005E2663 jmp 0x005E20C8
        }
        if (c.eax == 0x28CE30A6u) goto loc_005E3635;  // 005E266D jz 0x005E3635
        zf = c.eax == 0x2A11980Eu;  // 005E2673 cmp eax, 0x2A11980E
        goto loc_005E362F;  // 005E2678 jmp 0x005E362F
    }
    if (c.eax <= 0x2DF5BA35u) {  // 005E2682 jnbe 0x005E2709
        if (c.eax == 0x2DF5BA35u) goto loc_005E20CE;  // 005E2688 jz 0x005E20CE
        if (c.eax <= 0x2D4A70B5u) {  // 005E2693 jnbe 0x005E26F4
            if (c.eax == 0x2D4A70B5u) goto loc_005E23C3;  // 005E2695 jz 0x005E23C3
            if (c.eax != 0x2CD69A2Au) {  // 005E26A0 jz 0x005E26B7
                if (c.eax == 0x2CD7FBD6u) goto loc_005E202E;  // 005E26A7 jz 0x005E202E
                zf = c.eax == 0x2CDBAAD4u;  // 005E26AD cmp eax, 0x2CDBAAD4
                goto loc_005E2468;  // 005E26B2 jmp 0x005E2468
            }
            c.eax = R32(c.esp + 0x8u);  // 005E26B7 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 005E26BD jz 0x005E26C5
                W32(c.eax, 0x0u);  // 005E26BF mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 005E26C5 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 005E26CB jz 0x005E26D3
                W32(c.eax, 0x45E270u);  // 005E26CD mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 005E26D3 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 005E26D9 jz 0x005E26E1
                W32(c.eax, 0x0u);  // 005E26DB mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 005E26E1 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_005E1F98;  // 005E26E7 jz 0x005E1F98
            W32(c.eax, 0x45E330u);  // 005E26ED mov dword ptr [eax], 0x45E330
            return Ret(c);  // 005E26F3 ret
        }
        if (c.eax == 0x2D7DB3F6u) goto loc_005E202E;  // 005E26F9 jz 0x005E202E
        zf = c.eax == 0x2DAE9972u;  // 005E26FF cmp eax, 0x2DAE9972
        goto loc_005E362F;  // 005E2704 jmp 0x005E362F
    }
    if (c.eax <= 0x2F31323Bu) {  // 005E270E jnbe 0x005E276F
        if (c.eax != 0x2F31323Bu) {  // 005E2710 jz 0x005E2732
            if (c.eax == 0x2EBDBC24u) goto loc_005E20CE;  // 005E2717 jz 0x005E20CE
            if (c.eax == 0x2EECEFB8u) goto loc_005E246E;  // 005E2722 jz 0x005E246E
            zf = c.eax == 0x2F2D9764u;  // 005E2728 cmp eax, 0x2F2D9764
            goto loc_005E20C8;  // 005E272D jmp 0x005E20C8
        }
        c.eax = R32(c.esp + 0x8u);  // 005E2732 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 005E2738 jz 0x005E2740
            W32(c.eax, 0x0u);  // 005E273A mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 005E2740 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 005E2746 jz 0x005E274E
            W32(c.eax, 0x458F30u);  // 005E2748 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 005E274E mov eax, [esp+0x10]
        if (c.eax != 0) {  // 005E2754 jz 0x005E275C
            W32(c.eax, 0x0u);  // 005E2756 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 005E275C mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_005E1F98;  // 005E2762 jz 0x005E1F98
        W32(c.eax, 0x458EC0u);  // 005E2768 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 005E276E ret
    }
    if (c.eax == 0x2F66B4D8u) goto loc_005E20CE;  // 005E2774 jz 0x005E20CE
    zf = c.eax == 0x2F68C7A5u;  // 005E277A cmp eax, 0x2F68C7A5
    goto loc_005E22B0;  // 005E277F jmp 0x005E22B0
loc_005E2784:
    if (c.eax > 0x629AFC27u) goto loc_005E2ACB;  // 005E2789 jnbe 0x005E2ACB
    if (c.eax == 0x629AFC27u) goto loc_005E20CE;  // 005E278F jz 0x005E20CE
    if (c.eax > 0x4B1FAFE5u) goto loc_005E291D;  // 005E279A jnbe 0x005E291D
    if (c.eax == 0x4B1FAFE5u) goto loc_005E20CE;  // 005E27A0 jz 0x005E20CE
    if (c.eax > 0x3D130364u) goto loc_005E288C;  // 005E27AB jnbe 0x005E288C
    if (c.eax == 0x3D130364u) goto loc_005E202E;  // 005E27B1 jz 0x005E202E
    if (c.eax <= 0x358AD77Bu) {  // 005E27BC jnbe 0x005E2811
        if (c.eax == 0x358AD77Bu) goto loc_005E2982;  // 005E27BE jz 0x005E2982
        if (c.eax <= 0x33197128u) {  // 005E27C9 jnbe 0x005E27F1
            if (c.eax == 0x33197128u) goto loc_005E3635;  // 005E27CB jz 0x005E3635
            if (c.eax == 0x31AAF853u) goto loc_005E22B6;  // 005E27D6 jz 0x005E22B6
            if (c.eax == 0x32222D6Eu) goto loc_005E20CE;  // 005E27E1 jz 0x005E20CE
            zf = c.eax == 0x32292CF8u;  // 005E27E7 cmp eax, 0x32292CF8
            goto loc_005E20C8;  // 005E27EC jmp 0x005E20C8
        }
        if (c.eax == 0x33227998u) goto loc_005E246E;  // 005E27F6 jz 0x005E246E
        if (c.eax == 0x33A4EA6Cu) goto loc_005E20CE;  // 005E2801 jz 0x005E20CE
        zf = c.eax == 0x34314719u;  // 005E2807 cmp eax, 0x34314719
        goto loc_005E2468;  // 005E280C jmp 0x005E2468
    }
    if (c.eax > 0x384AD510u) goto loc_005E2877;  // 005E2816 jnbe 0x005E2877
    if (c.eax == 0x384AD510u) goto loc_005E283A;  // 005E2818 jz 0x005E283A
    if (c.eax == 0x35EE66AFu) goto loc_005E23C3;  // 005E281F jz 0x005E23C3
    if (c.eax == 0x35F3ABC6u) goto loc_005E3635;  // 005E282A jz 0x005E3635
    zf = c.eax == 0x380A75C4u;  // 005E2830 cmp eax, 0x380A75C4
    goto loc_005E20C8;  // 005E2835 jmp 0x005E20C8
loc_005E283A:
    c.eax = R32(c.esp + 0x8u);  // 005E283A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2840 jz 0x005E2848
        W32(c.eax, 0x0u);  // 005E2842 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E2848 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E284E jz 0x005E2856
        W32(c.eax, 0x458F30u);  // 005E2850 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E2856 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E285C jz 0x005E2864
        W32(c.eax, 0x0u);  // 005E285E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2864 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E286A jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E2870 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E2876 ret
loc_005E2877:
    if (c.eax == 0x3873520Au) goto loc_005E23C3;  // 005E287C jz 0x005E23C3
    zf = c.eax == 0x3BFCF651u;  // 005E2882 cmp eax, 0x3BFCF651
    goto loc_005E362F;  // 005E2887 jmp 0x005E362F
loc_005E288C:
    if (c.eax <= 0x42F377F3u) {  // 005E2891 jnbe 0x005E28DB
        if (c.eax == 0x42F377F3u) goto loc_005E2982;  // 005E2893 jz 0x005E2982
        if (c.eax <= 0x41A569D7u) {  // 005E289E jnbe 0x005E28C6
            if (c.eax == 0x41A569D7u) goto loc_005E23C3;  // 005E28A0 jz 0x005E23C3
            if (c.eax == 0x3DBA7DEAu) goto loc_005E23C3;  // 005E28AB jz 0x005E23C3
            if (c.eax == 0x3FD9BE84u) goto loc_005E2982;  // 005E28B6 jz 0x005E2982
            zf = c.eax == 0x408E5187u;  // 005E28BC cmp eax, 0x408E5187
            goto loc_005E20C8;  // 005E28C1 jmp 0x005E20C8
        }
        if (c.eax == 0x41A849D7u) goto loc_005E3635;  // 005E28CB jz 0x005E3635
        zf = c.eax == 0x4225D5C5u;  // 005E28D1 cmp eax, 0x4225D5C5
        goto loc_005E22B0;  // 005E28D6 jmp 0x005E22B0
    }
    if (c.eax <= 0x484FD687u) {  // 005E28E0 jnbe 0x005E2908
        if (c.eax == 0x484FD687u) goto loc_005E20CE;  // 005E28E2 jz 0x005E20CE
        if (c.eax == 0x460BF109u) goto loc_005E20CE;  // 005E28ED jz 0x005E20CE
        if (c.eax == 0x46861906u) goto loc_005E3635;  // 005E28F8 jz 0x005E3635
        zf = c.eax == 0x474F5086u;  // 005E28FE cmp eax, 0x474F5086
        goto loc_005E2117;  // 005E2903 jmp 0x005E2117
    }
    if (c.eax == 0x4A3B5A6Cu) goto loc_005E20CE;  // 005E290D jz 0x005E20CE
    zf = c.eax == 0x4AF51227u;  // 005E2913 cmp eax, 0x4AF51227
    goto loc_005E20C8;  // 005E2918 jmp 0x005E20C8
loc_005E291D:
    if (c.eax > 0x55576ED6u) goto loc_005E2A3A;  // 005E2922 jnbe 0x005E2A3A
    if (c.eax == 0x55576ED6u) goto loc_005E3635;  // 005E2928 jz 0x005E3635
    if (c.eax > 0x4F7C0A56u) goto loc_005E29BF;  // 005E2933 jnbe 0x005E29BF
    if (c.eax == 0x4F7C0A56u) goto loc_005E1F99;  // 005E2939 jz 0x005E1F99
    if (c.eax <= 0x4CED49F6u) {  // 005E2944 jnbe 0x005E296C
        if (c.eax == 0x4CED49F6u) goto loc_005E1F60;  // 005E2946 jz 0x005E1F60
        if (c.eax == 0x4C5A47B9u) goto loc_005E20CE;  // 005E2951 jz 0x005E20CE
        if (c.eax == 0x4C7E3571u) goto loc_005E20CE;  // 005E295C jz 0x005E20CE
        zf = c.eax == 0x4C9E9556u;  // 005E2962 cmp eax, 0x4C9E9556
        goto loc_005E22B0;  // 005E2967 jmp 0x005E22B0
    }
    if (c.eax == 0x4D917BA7u) goto loc_005E20CE;  // 005E2971 jz 0x005E20CE
    zf = c.eax == 0x4DE32B74u;  // 005E2977 cmp eax, 0x4DE32B74
loc_005E297C:
    if (!zf) goto loc_005E1F98;  // 005E297C jnz 0x005E1F98
loc_005E2982:
    c.eax = R32(c.esp + 0x8u);  // 005E2982 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2988 jz 0x005E2990
        W32(c.eax, 0x0u);  // 005E298A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E2990 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E2996 jz 0x005E299E
        W32(c.eax, 0x458F30u);  // 005E2998 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E299E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E29A4 jz 0x005E29AC
        W32(c.eax, 0x0u);  // 005E29A6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E29AC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E29B2 jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E29B8 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E29BE ret
loc_005E29BF:
    if (c.eax > 0x54E90118u) goto loc_005E2A25;  // 005E29C4 jnbe 0x005E2A25
    if (c.eax == 0x54E90118u) goto loc_005E20CE;  // 005E29C6 jz 0x005E20CE
    if (c.eax == 0x512D9463u) goto loc_005E29E8;  // 005E29D1 jz 0x005E29E8
    if (c.eax == 0x515816FAu) goto loc_005E23C3;  // 005E29D8 jz 0x005E23C3
    zf = c.eax == 0x521B4BF0u;  // 005E29DE cmp eax, 0x521B4BF0
    goto loc_005E20C8;  // 005E29E3 jmp 0x005E20C8
loc_005E29E8:
    c.eax = R32(c.esp + 0x8u);  // 005E29E8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E29EE jz 0x005E29F6
        W32(c.eax, 0x0u);  // 005E29F0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E29F6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E29FC jz 0x005E2A04
        W32(c.eax, 0x45E1B0u);  // 005E29FE mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 005E2A04 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E2A0A jz 0x005E2A12
        W32(c.eax, 0x0u);  // 005E2A0C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2A12 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E2A18 jz 0x005E1F98
    W32(c.eax, 0x45E330u);  // 005E2A1E mov dword ptr [eax], 0x45E330
    return Ret(c);  // 005E2A24 ret
loc_005E2A25:
    if (c.eax == 0x552CFCABu) goto loc_005E246E;  // 005E2A2A jz 0x005E246E
    zf = c.eax == 0x5553515Du;  // 005E2A30 cmp eax, 0x5553515D
    goto loc_005E22B0;  // 005E2A35 jmp 0x005E22B0
loc_005E2A3A:
    if (c.eax <= 0x5F01D656u) {  // 005E2A3F jnbe 0x005E2A89
        if (c.eax == 0x5F01D656u) goto loc_005E20CE;  // 005E2A41 jz 0x005E20CE
        if (c.eax <= 0x59CB9DD1u) {  // 005E2A4C jnbe 0x005E2A74
            if (c.eax == 0x59CB9DD1u) goto loc_005E2982;  // 005E2A4E jz 0x005E2982
            if (c.eax == 0x56AED3DAu) goto loc_005E20CE;  // 005E2A59 jz 0x005E20CE
            if (c.eax == 0x58489939u) goto loc_005E3635;  // 005E2A64 jz 0x005E3635
            zf = c.eax == 0x599FDCF6u;  // 005E2A6A cmp eax, 0x599FDCF6
            goto loc_005E20C8;  // 005E2A6F jmp 0x005E20C8
        }
        if (c.eax == 0x5CD3D8B8u) goto loc_005E20CE;  // 005E2A79 jz 0x005E20CE
        zf = c.eax == 0x5E1A2A0Cu;  // 005E2A7F cmp eax, 0x5E1A2A0C
        goto loc_005E20C8;  // 005E2A84 jmp 0x005E20C8
    }
    if (c.eax <= 0x60A41C54u) {  // 005E2A8E jnbe 0x005E2AB6
        if (c.eax == 0x60A41C54u) goto loc_005E20CE;  // 005E2A90 jz 0x005E20CE
        if (c.eax == 0x60046515u) goto loc_005E20CE;  // 005E2A9B jz 0x005E20CE
        if (c.eax == 0x602384D4u) goto loc_005E246E;  // 005E2AA6 jz 0x005E246E
        zf = c.eax == 0x6067ECE3u;  // 005E2AAC cmp eax, 0x6067ECE3
        goto loc_005E20C8;  // 005E2AB1 jmp 0x005E20C8
    }
    if (c.eax == 0x60D7DF22u) goto loc_005E20CE;  // 005E2ABB jz 0x005E20CE
    zf = c.eax == 0x62271501u;  // 005E2AC1 cmp eax, 0x62271501
    goto loc_005E20C8;  // 005E2AC6 jmp 0x005E20C8
loc_005E2ACB:
    if (c.eax > 0x7599373Du) goto loc_005E2C95;  // 005E2AD0 jnbe 0x005E2C95
    if (c.eax == 0x7599373Du) goto loc_005E20CE;  // 005E2AD6 jz 0x005E20CE
    if (c.eax > 0x6CFAD87Au) goto loc_005E2C04;  // 005E2AE1 jnbe 0x005E2C04
    if (c.eax == 0x6CFAD87Au) goto loc_005E3635;  // 005E2AE7 jz 0x005E3635
    if (c.eax > 0x677E856Bu) goto loc_005E2B89;  // 005E2AF2 jnbe 0x005E2B89
    if (c.eax == 0x677E856Bu) goto loc_005E29E8;  // 005E2AF8 jz 0x005E29E8
    if (c.eax > 0x6671D055u) goto loc_005E2B69;  // 005E2B03 jnbe 0x005E2B69
    if (c.eax == 0x6671D055u) goto loc_005E22B6;  // 005E2B05 jz 0x005E22B6
    if (c.eax == 0x644536D0u) goto loc_005E20CE;  // 005E2B10 jz 0x005E20CE
    if (c.eax == 0x64D387A6u) goto loc_005E3635;  // 005E2B1B jz 0x005E3635
    zf = c.eax == 0x65637EE2u;  // 005E2B21 cmp eax, 0x65637EE2
loc_005E2B26:
    if (!zf) goto loc_005E1F98;  // 005E2B26 jnz 0x005E1F98
loc_005E2B2C:
    c.eax = R32(c.esp + 0x8u);  // 005E2B2C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E2B32 jz 0x005E2B3A
        W32(c.eax, 0x0u);  // 005E2B34 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 005E2B3A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E2B40 jz 0x005E2B48
        W32(c.eax, 0x458F30u);  // 005E2B42 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 005E2B48 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E2B4E jz 0x005E2B56
        W32(c.eax, 0x0u);  // 005E2B50 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 005E2B56 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E2B5C jz 0x005E1F98
    W32(c.eax, 0x458EC0u);  // 005E2B62 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 005E2B68 ret
loc_005E2B69:
    if (c.eax == 0x66973BEEu) goto loc_005E202E;  // 005E2B6E jz 0x005E202E
    if (c.eax == 0x66A44409u) goto loc_005E202E;  // 005E2B79 jz 0x005E202E
    zf = c.eax == 0x66DB43F0u;  // 005E2B7F cmp eax, 0x66DB43F0
    goto loc_005E23BD;  // 005E2B84 jmp 0x005E23BD
loc_005E2B89:
    if (c.eax <= 0x6BD99ABBu) {  // 005E2B8E jnbe 0x005E2BEF
        if (c.eax != 0x6BD99ABBu) {  // 005E2B90 jz 0x005E2BB2
            if (c.eax == 0x682EA6E9u) goto loc_005E202E;  // 005E2B97 jz 0x005E202E
            if (c.eax == 0x6937C3B9u) goto loc_005E23C3;  // 005E2BA2 jz 0x005E23C3
            zf = c.eax == 0x6A80EC39u;  // 005E2BA8 cmp eax, 0x6A80EC39
            goto loc_005E23BD;  // 005E2BAD jmp 0x005E23BD
        }
        c.eax = R32(c.esp + 0x8u);  // 005E2BB2 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 005E2BB8 jz 0x005E2BC0
            W32(c.eax, 0x0u);  // 005E2BBA mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 005E2BC0 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 005E2BC6 jz 0x005E2BCE
            W32(c.eax, 0x458F30u);  // 005E2BC8 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 005E2BCE mov eax, [esp+0x10]
        if (c.eax != 0) {  // 005E2BD4 jz 0x005E2BDC
            W32(c.eax, 0x0u);  // 005E2BD6 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 005E2BDC mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_005E1F98;  // 005E2BE2 jz 0x005E1F98
        W32(c.eax, 0x458EC0u);  // 005E2BE8 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 005E2BEE ret
    }
    if (c.eax == 0x6C663E5Fu) goto loc_005E23C3;  // 005E2BF4 jz 0x005E23C3
    zf = c.eax == 0x6C663F49u;  // 005E2BFA cmp eax, 0x6C663F49
    goto loc_005E23BD;  // 005E2BFF jmp 0x005E23BD
loc_005E2C04:
    if (c.eax <= 0x70C2E5BBu) {  // 005E2C09 jnbe 0x005E2C53
        if (c.eax == 0x70C2E5BBu) goto loc_005E20CE;  // 005E2C0B jz 0x005E20CE
        if (c.eax <= 0x6E688ECDu) {  // 005E2C16 jnbe 0x005E2C3E
            if (c.eax == 0x6E688ECDu) goto loc_005E22B6;  // 005E2C18 jz 0x005E22B6
            if (c.eax == 0x6D482943u) goto loc_005E3635;  // 005E2C23 jz 0x005E3635
            if (c.eax == 0x6DCB7C56u) goto loc_005E211D;  // 005E2C2E jz 0x005E211D
            zf = c.eax == 0x6E62EEDDu;  // 005E2C34 cmp eax, 0x6E62EEDD
            goto loc_005E23BD;  // 005E2C39 jmp 0x005E23BD
        }
        if (c.eax == 0x6F631B0Eu) goto loc_005E2982;  // 005E2C43 jz 0x005E2982
        zf = c.eax == 0x6FF72745u;  // 005E2C49 cmp eax, 0x6FF72745
        goto loc_005E1FD2;  // 005E2C4E jmp 0x005E1FD2
    }
    if (c.eax <= 0x73623F0Du) {  // 005E2C58 jnbe 0x005E2C80
        if (c.eax == 0x73623F0Du) goto loc_005E20CE;  // 005E2C5A jz 0x005E20CE
        if (c.eax == 0x7212D405u) goto loc_005E20CE;  // 005E2C65 jz 0x005E20CE
        if (c.eax == 0x7212D513u) goto loc_005E20CE;  // 005E2C70 jz 0x005E20CE
        zf = c.eax == 0x72E59FFDu;  // 005E2C76 cmp eax, 0x72E59FFD
        goto loc_005E297C;  // 005E2C7B jmp 0x005E297C
    }
    if (c.eax == 0x747CDE6Cu) goto loc_005E20CE;  // 005E2C85 jz 0x005E20CE
    zf = c.eax == 0x75545F54u;  // 005E2C8B cmp eax, 0x75545F54
    goto loc_005E362F;  // 005E2C90 jmp 0x005E362F
loc_005E2C95:
    if (c.eax <= 0x7AB1FDF4u) {  // 005E2C9A jnbe 0x005E2D37
        if (c.eax == 0x7AB1FDF4u) goto loc_005E20CE;  // 005E2CA0 jz 0x005E20CE
        if (c.eax <= 0x77749BE9u) {  // 005E2CAB jnbe 0x005E2CF5
            if (c.eax == 0x77749BE9u) goto loc_005E20CE;  // 005E2CAD jz 0x005E20CE
            if (c.eax <= 0x766FE577u) {  // 005E2CB8 jnbe 0x005E2CE0
                if (c.eax == 0x766FE577u) goto loc_005E23C3;  // 005E2CBA jz 0x005E23C3
                if (c.eax == 0x75C85F71u) goto loc_005E246E;  // 005E2CC5 jz 0x005E246E
                if (c.eax == 0x75F8CAEAu) goto loc_005E3635;  // 005E2CD0 jz 0x005E3635
                zf = c.eax == 0x764918AEu;  // 005E2CD6 cmp eax, 0x764918AE
                goto loc_005E297C;  // 005E2CDB jmp 0x005E297C
            }
            if (c.eax == 0x77123C0Fu) goto loc_005E20CE;  // 005E2CE5 jz 0x005E20CE
            zf = c.eax == 0x77123D19u;  // 005E2CEB cmp eax, 0x77123D19
            goto loc_005E20C8;  // 005E2CF0 jmp 0x005E20C8
        }
        if (c.eax <= 0x788065EBu) {  // 005E2CFA jnbe 0x005E2D22
            if (c.eax == 0x788065EBu) goto loc_005E246E;  // 005E2CFC jz 0x005E246E
            if (c.eax == 0x7790B9A1u) goto loc_005E20CE;  // 005E2D07 jz 0x005E20CE
            if (c.eax == 0x77F1E6FAu) goto loc_005E20CE;  // 005E2D12 jz 0x005E20CE
            zf = c.eax == 0x78063481u;  // 005E2D18 cmp eax, 0x78063481
            goto loc_005E20C8;  // 005E2D1D jmp 0x005E20C8
        }
        if (c.eax == 0x7954A99Eu) goto loc_005E20CE;  // 005E2D27 jz 0x005E20CE
        zf = c.eax == 0x7A6BF1DDu;  // 005E2D2D cmp eax, 0x7A6BF1DD
        goto loc_005E362F;  // 005E2D32 jmp 0x005E362F
    }
    if (c.eax <= 0x7F3C9F90u) {  // 005E2D3C jnbe 0x005E2D86
        if (c.eax == 0x7F3C9F90u) goto loc_005E20CE;  // 005E2D3E jz 0x005E20CE
        if (c.eax <= 0x7BC62F6Eu) {  // 005E2D49 jnbe 0x005E2D71
            if (c.eax == 0x7BC62F6Eu) goto loc_005E2982;  // 005E2D4B jz 0x005E2982
            if (c.eax == 0x7AEB941Au) goto loc_005E1FD4;  // 005E2D56 jz 0x005E1FD4
            if (c.eax == 0x7B1E85BAu) goto loc_005E20CE;  // 005E2D61 jz 0x005E20CE
            zf = c.eax == 0x7B74EA2Fu;  // 005E2D67 cmp eax, 0x7B74EA2F
            goto loc_005E20C8;  // 005E2D6C jmp 0x005E20C8
        }
        if (c.eax == 0x7C52AC8Eu) goto loc_005E3635;  // 005E2D76 jz 0x005E3635
        zf = c.eax == 0x7D9F2C49u;  // 005E2D7C cmp eax, 0x7D9F2C49
        goto loc_005E22B0;  // 005E2D81 jmp 0x005E22B0
    }
    if (c.eax <= 0x8064B64Fu) {  // 005E2D8B jnbe 0x005E2DB3
        if (c.eax == 0x8064B64Fu) goto loc_005E3635;  // 005E2D8D jz 0x005E3635
        if (c.eax == 0x7FA1FC35u) goto loc_005E20CE;  // 005E2D98 jz 0x005E20CE
        if (c.eax == 0x8007A3D3u) goto loc_005E3635;  // 005E2DA3 jz 0x005E3635
        zf = c.eax == 0x8035694Du;  // 005E2DA9 cmp eax, 0x8035694D
        goto loc_005E362F;  // 005E2DAE jmp 0x005E362F
    }
    if (c.eax == 0x80658B23u) goto loc_005E20CE;  // 005E2DB8 jz 0x005E20CE
    zf = c.eax == 0x807116C4u;  // 005E2DBE cmp eax, 0x807116C4
    goto loc_005E23BD;  // 005E2DC3 jmp 0x005E23BD
loc_005E2DC8:
    if (c.eax <= 0xBAD1EF6Du) {  // 005E2DCD jnbe 0x005E336F
        if (c.eax == 0xBAD1EF6Du) goto loc_005E2982;  // 005E2DD3 jz 0x005E2982
        if (c.eax <= 0x9ECCE58Au) {  // 005E2DDE jnbe 0x005E306C
            if (c.eax == 0x9ECCE58Au) goto loc_005E1F60;  // 005E2DE4 jz 0x005E1F60
            if (c.eax <= 0x90E6CDC7u) {  // 005E2DEF jnbe 0x005E2F39
                if (c.eax == 0x90E6CDC7u) goto loc_005E22B6;  // 005E2DF5 jz 0x005E22B6
                if (c.eax <= 0x8473DD9Du) {  // 005E2E00 jnbe 0x005E2EA8
                    if (c.eax == 0x8473DD9Du) goto loc_005E20CE;  // 005E2E06 jz 0x005E20CE
                    if (c.eax <= 0x81EA0DD3u) {  // 005E2E11 jnbe 0x005E2E66
                        if (c.eax == 0x81EA0DD3u) goto loc_005E3635;  // 005E2E13 jz 0x005E3635
                        if (c.eax <= 0x810BB259u) {  // 005E2E1E jnbe 0x005E2E46
                            if (c.eax == 0x810BB259u) goto loc_005E20CE;  // 005E2E20 jz 0x005E20CE
                            if (c.eax == 0x80CAB64Fu) goto loc_005E20CE;  // 005E2E2B jz 0x005E20CE
                            if (c.eax == 0x81047339u) goto loc_005E3635;  // 005E2E36 jz 0x005E3635
                            zf = c.eax == 0x8109A0A9u;  // 005E2E3C cmp eax, 0x8109A0A9
                            goto loc_005E20C8;  // 005E2E41 jmp 0x005E20C8
                        }
                        if (c.eax == 0x8135A338u) goto loc_005E20CE;  // 005E2E4B jz 0x005E20CE
                        if (c.eax == 0x8166D37Cu) goto loc_005E23C3;  // 005E2E56 jz 0x005E23C3
                        zf = c.eax == 0x8177124Fu;  // 005E2E5C cmp eax, 0x8177124F
                        goto loc_005E20C8;  // 005E2E61 jmp 0x005E20C8
                    }
                    if (c.eax <= 0x83CCAF2Au) {  // 005E2E6B jnbe 0x005E2E93
                        if (c.eax == 0x83CCAF2Au) goto loc_005E246E;  // 005E2E6D jz 0x005E246E
                        if (c.eax == 0x81F1FDCBu) goto loc_005E2982;  // 005E2E78 jz 0x005E2982
                        if (c.eax == 0x83048760u) goto loc_005E3635;  // 005E2E83 jz 0x005E3635
                        zf = c.eax == 0x838D6A89u;  // 005E2E89 cmp eax, 0x838D6A89
                        goto loc_005E23BD;  // 005E2E8E jmp 0x005E23BD
                    }
                    if (c.eax == 0x846E35F4u) goto loc_005E20CE;  // 005E2E98 jz 0x005E20CE
                    zf = c.eax == 0x846E4EEAu;  // 005E2E9E cmp eax, 0x846E4EEA
                    goto loc_005E1FD2;  // 005E2EA3 jmp 0x005E1FD2
                }
                if (c.eax <= 0x8B05303Fu) {  // 005E2EAD jnbe 0x005E2EF7
                    if (c.eax == 0x8B05303Fu) goto loc_005E1FD4;  // 005E2EAF jz 0x005E1FD4
                    if (c.eax <= 0x88C31FB5u) {  // 005E2EBA jnbe 0x005E2EE2
                        if (c.eax == 0x88C31FB5u) goto loc_005E20CE;  // 005E2EBC jz 0x005E20CE
                        if (c.eax == 0x85644AAAu) goto loc_005E1F99;  // 005E2EC7 jz 0x005E1F99
                        if (c.eax == 0x872C50BFu) goto loc_005E20CE;  // 005E2ED2 jz 0x005E20CE
                        zf = c.eax == 0x88260B0Du;  // 005E2ED8 cmp eax, 0x88260B0D
                        goto loc_005E2468;  // 005E2EDD jmp 0x005E2468
                    }
                    if (c.eax == 0x8903EF3Cu) goto loc_005E246E;  // 005E2EE7 jz 0x005E246E
                    zf = c.eax == 0x8969D6D6u;  // 005E2EED cmp eax, 0x8969D6D6
                    goto loc_005E1F5E;  // 005E2EF2 jmp 0x005E1F5E
                }
                if (c.eax <= 0x8CB5047Au) {  // 005E2EFC jnbe 0x005E2F24
                    if (c.eax == 0x8CB5047Au) goto loc_005E2982;  // 005E2EFE jz 0x005E2982
                    if (c.eax == 0x8BBE4822u) goto loc_005E20CE;  // 005E2F09 jz 0x005E20CE
                    if (c.eax == 0x8BBF13FEu) goto loc_005E20CE;  // 005E2F14 jz 0x005E20CE
                    zf = c.eax == 0x8C05EF86u;  // 005E2F1A cmp eax, 0x8C05EF86
                    goto loc_005E20C8;  // 005E2F1F jmp 0x005E20C8
                }
                if (c.eax == 0x8EF2AD7Cu) goto loc_005E20CE;  // 005E2F29 jz 0x005E20CE
                zf = c.eax == 0x900ED884u;  // 005E2F2F cmp eax, 0x900ED884
                goto loc_005E20C8;  // 005E2F34 jmp 0x005E20C8
            }
            if (c.eax <= 0x98D8D171u) {  // 005E2F3E jnbe 0x005E2FDB
                if (c.eax == 0x98D8D171u) goto loc_005E246E;  // 005E2F44 jz 0x005E246E
                if (c.eax <= 0x95B9EDC3u) {  // 005E2F4F jnbe 0x005E2F99
                    if (c.eax == 0x95B9EDC3u) goto loc_005E20CE;  // 005E2F51 jz 0x005E20CE
                    if (c.eax <= 0x93655872u) {  // 005E2F5C jnbe 0x005E2F84
                        if (c.eax == 0x93655872u) goto loc_005E23C3;  // 005E2F5E jz 0x005E23C3
                        if (c.eax == 0x916AA46Cu) goto loc_005E20CE;  // 005E2F69 jz 0x005E20CE
                        if (c.eax == 0x93348A05u) goto loc_005E202E;  // 005E2F74 jz 0x005E202E
                        zf = c.eax == 0x93572AC3u;  // 005E2F7A cmp eax, 0x93572AC3
                        goto loc_005E362F;  // 005E2F7F jmp 0x005E362F
                    }
                    if (c.eax == 0x93C3CF6Cu) goto loc_005E20CE;  // 005E2F89 jz 0x005E20CE
                    zf = c.eax == 0x94CE2DCBu;  // 005E2F8F cmp eax, 0x94CE2DCB
                    goto loc_005E20C8;  // 005E2F94 jmp 0x005E20C8
                }
                if (c.eax <= 0x97C730FDu) {  // 005E2F9E jnbe 0x005E2FC6
                    if (c.eax == 0x97C730FDu) goto loc_005E2982;  // 005E2FA0 jz 0x005E2982
                    if (c.eax == 0x95EC6A8Du) goto loc_005E20CE;  // 005E2FAB jz 0x005E20CE
                    if (c.eax == 0x96F9883Fu) goto loc_005E20CE;  // 005E2FB6 jz 0x005E20CE
                    zf = c.eax == 0x976440C4u;  // 005E2FBC cmp eax, 0x976440C4
                    goto loc_005E362F;  // 005E2FC1 jmp 0x005E362F
                }
                if (c.eax == 0x97C82B3Du) goto loc_005E20CE;  // 005E2FCB jz 0x005E20CE
                zf = c.eax == 0x98B54D9Fu;  // 005E2FD1 cmp eax, 0x98B54D9F
                goto loc_005E23BD;  // 005E2FD6 jmp 0x005E23BD
            }
            if (c.eax <= 0x9AEC9C1Au) {  // 005E2FE0 jnbe 0x005E302A
                if (c.eax == 0x9AEC9C1Au) goto loc_005E20CE;  // 005E2FE2 jz 0x005E20CE
                if (c.eax <= 0x9A44DF1Eu) {  // 005E2FED jnbe 0x005E3015
                    if (c.eax == 0x9A44DF1Eu) goto loc_005E23C3;  // 005E2FEF jz 0x005E23C3
                    if (c.eax == 0x99CA82D7u) goto loc_005E3635;  // 005E2FFA jz 0x005E3635
                    if (c.eax == 0x99CB8902u) goto loc_005E20CE;  // 005E3005 jz 0x005E20CE
                    zf = c.eax == 0x99CCF0CCu;  // 005E300B cmp eax, 0x99CCF0CC
                    goto loc_005E20C8;  // 005E3010 jmp 0x005E20C8
                }
                if (c.eax == 0x9A652FCDu) goto loc_005E20CE;  // 005E301A jz 0x005E20CE
                zf = c.eax == 0x9A7145F5u;  // 005E3020 cmp eax, 0x9A7145F5
                goto loc_005E2028;  // 005E3025 jmp 0x005E2028
            }
            if (c.eax <= 0x9CAD0B77u) {  // 005E302F jnbe 0x005E3057
                if (c.eax == 0x9CAD0B77u) goto loc_005E20CE;  // 005E3031 jz 0x005E20CE
                if (c.eax == 0x9AF3E4C4u) goto loc_005E202E;  // 005E303C jz 0x005E202E
                if (c.eax == 0x9C0E3C3Du) goto loc_005E20CE;  // 005E3047 jz 0x005E20CE
                zf = c.eax == 0x9C1519ACu;  // 005E304D cmp eax, 0x9C1519AC
                goto loc_005E362F;  // 005E3052 jmp 0x005E362F
            }
            if (c.eax == 0x9DC74345u) goto loc_005E202E;  // 005E305C jz 0x005E202E
            zf = c.eax == 0x9E8B61C4u;  // 005E3062 cmp eax, 0x9E8B61C4
            goto loc_005E362F;  // 005E3067 jmp 0x005E362F
        }
        if (c.eax <= 0xAEB1527Du) {  // 005E3071 jnbe 0x005E3236
            if (c.eax == 0xAEB1527Du) goto loc_005E202E;  // 005E3077 jz 0x005E202E
            if (c.eax <= 0xA3D681E3u) {  // 005E3082 jnbe 0x005E3167
                if (c.eax == 0xA3D681E3u) goto loc_005E3635;  // 005E3088 jz 0x005E3635
                if (c.eax <= 0xA1930943u) {  // 005E3093 jnbe 0x005E3125
                    if (c.eax == 0xA1930943u) goto loc_005E20CE;  // 005E3099 jz 0x005E20CE
                    if (c.eax <= 0xA066A2F6u) {  // 005E30A4 jnbe 0x005E3105
                        if (c.eax == 0xA066A2F6u) goto loc_005E3635;  // 005E30A6 jz 0x005E3635
                        if (c.eax != 0x9EF08B23u) {  // 005E30B1 jz 0x005E30C8
                            if (c.eax == 0x9F19950Cu) goto loc_005E3635;  // 005E30B8 jz 0x005E3635
                            zf = c.eax == 0xA027AABFu;  // 005E30BE cmp eax, 0xA027AABF
                            goto loc_005E20C8;  // 005E30C3 jmp 0x005E20C8
                        }
                        c.eax = R32(c.esp + 0x8u);  // 005E30C8 mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 005E30CE jz 0x005E30D6
                            W32(c.eax, 0x0u);  // 005E30D0 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 005E30D6 mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 005E30DC jz 0x005E30E4
                            W32(c.eax, 0x45E1B0u);  // 005E30DE mov dword ptr [eax], 0x45E1B0
                        }
                        c.eax = R32(c.esp + 0x10u);  // 005E30E4 mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 005E30EA jz 0x005E30F2
                            W32(c.eax, 0x0u);  // 005E30EC mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 005E30F2 mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_005E1F98;  // 005E30F8 jz 0x005E1F98
                        W32(c.eax, 0x45E330u);  // 005E30FE mov dword ptr [eax], 0x45E330
                        return Ret(c);  // 005E3104 ret
                    }
                    if (c.eax == 0xA0A79061u) goto loc_005E20CE;  // 005E310A jz 0x005E20CE
                    if (c.eax == 0xA171373Fu) goto loc_005E23C3;  // 005E3115 jz 0x005E23C3
                    zf = c.eax == 0xA1763CC1u;  // 005E311B cmp eax, 0xA1763CC1
                    goto loc_005E362F;  // 005E3120 jmp 0x005E362F
                }
                if (c.eax <= 0xA31C116Eu) {  // 005E312A jnbe 0x005E3152
                    if (c.eax == 0xA31C116Eu) goto loc_005E20CE;  // 005E312C jz 0x005E20CE
                    if (c.eax == 0xA22FA6BAu) goto loc_005E23C3;  // 005E3137 jz 0x005E23C3
                    if (c.eax == 0xA264FBF5u) goto loc_005E3635;  // 005E3142 jz 0x005E3635
                    zf = c.eax == 0xA287DC52u;  // 005E3148 cmp eax, 0xA287DC52
                    goto loc_005E2468;  // 005E314D jmp 0x005E2468
                }
                if (c.eax == 0xA33A251Du) goto loc_005E211D;  // 005E3157 jz 0x005E211D
                zf = c.eax == 0xA3B8E90Eu;  // 005E315D cmp eax, 0xA3B8E90E
                goto loc_005E23BD;  // 005E3162 jmp 0x005E23BD
            }
            if (c.eax <= 0xAA7E54B7u) {  // 005E316C jnbe 0x005E31B6
                if (c.eax == 0xAA7E54B7u) goto loc_005E20CE;  // 005E316E jz 0x005E20CE
                if (c.eax <= 0xA8CE4655u) {  // 005E3179 jnbe 0x005E31A1
                    if (c.eax == 0xA8CE4655u) goto loc_005E20CE;  // 005E317B jz 0x005E20CE
                    if (c.eax == 0xA78B2C24u) goto loc_005E2B2C;  // 005E3186 jz 0x005E2B2C
                    if (c.eax == 0xA7AD4A18u) goto loc_005E20CE;  // 005E3191 jz 0x005E20CE
                    zf = c.eax == 0xA8CD6CB7u;  // 005E3197 cmp eax, 0xA8CD6CB7
                    goto loc_005E20C8;  // 005E319C jmp 0x005E20C8
                }
                if (c.eax == 0xAA35A0B5u) goto loc_005E20CE;  // 005E31A6 jz 0x005E20CE
                zf = c.eax == 0xAA3CDDDEu;  // 005E31AC cmp eax, 0xAA3CDDDE
                goto loc_005E2468;  // 005E31B1 jmp 0x005E2468
            }
            if (c.eax <= 0xAD6D6FD5u) {  // 005E31BB jnbe 0x005E31E3
                if (c.eax == 0xAD6D6FD5u) goto loc_005E20CE;  // 005E31BD jz 0x005E20CE
                if (c.eax == 0xABC1DF0Au) goto loc_005E20CE;  // 005E31C8 jz 0x005E20CE
                if (c.eax == 0xAC835695u) goto loc_005E246E;  // 005E31D3 jz 0x005E246E
                zf = c.eax == 0xAC91E5FBu;  // 005E31D9 cmp eax, 0xAC91E5FB
                goto loc_005E20C8;  // 005E31DE jmp 0x005E20C8
            }
            if (c.eax == 0xAD8F34A0u) goto loc_005E20CE;  // 005E31E8 jz 0x005E20CE
            if (c.eax != 0xAEAE4E0Bu) goto loc_005E1F98;  // 005E31F3 jnz 0x005E1F98
            c.eax = R32(c.esp + 0x8u);  // 005E31F9 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 005E31FF jz 0x005E3207
                W32(c.eax, 0x0u);  // 005E3201 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 005E3207 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 005E320D jz 0x005E3215
                W32(c.eax, 0x45E2D0u);  // 005E320F mov dword ptr [eax], 0x45E2D0
            }
            c.eax = R32(c.esp + 0x10u);  // 005E3215 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 005E321B jz 0x005E3223
                W32(c.eax, 0x0u);  // 005E321D mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 005E3223 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_005E1F98;  // 005E3229 jz 0x005E1F98
            W32(c.eax, 0x45E330u);  // 005E322F mov dword ptr [eax], 0x45E330
            return Ret(c);  // 005E3235 ret
        }
        if (c.eax <= 0xB42C3B83u) {  // 005E323B jnbe 0x005E32D8
            if (c.eax == 0xB42C3B83u) goto loc_005E20CE;  // 005E3241 jz 0x005E20CE
            if (c.eax <= 0xB13F0C5Eu) {  // 005E324C jnbe 0x005E3296
                if (c.eax == 0xB13F0C5Eu) goto loc_005E3635;  // 005E324E jz 0x005E3635
                if (c.eax <= 0xAFF32D79u) {  // 005E3259 jnbe 0x005E3281
                    if (c.eax == 0xAFF32D79u) goto loc_005E3635;  // 005E325B jz 0x005E3635
                    if (c.eax == 0xAEE44119u) goto loc_005E2B2C;  // 005E3266 jz 0x005E2B2C
                    if (c.eax == 0xAEE61F94u) goto loc_005E3635;  // 005E3271 jz 0x005E3635
                    zf = c.eax == 0xAF6FD78Fu;  // 005E3277 cmp eax, 0xAF6FD78F
                    goto loc_005E22B0;  // 005E327C jmp 0x005E22B0
                }
                if (c.eax == 0xAFF9C3B8u) goto loc_005E23C3;  // 005E3286 jz 0x005E23C3
                zf = c.eax == 0xB0996BDCu;  // 005E328C cmp eax, 0xB0996BDC
                goto loc_005E1F5E;  // 005E3291 jmp 0x005E1F5E
            }
            if (c.eax <= 0xB31E91B0u) {  // 005E329B jnbe 0x005E32C3
                if (c.eax == 0xB31E91B0u) goto loc_005E20CE;  // 005E329D jz 0x005E20CE
                if (c.eax == 0xB1812439u) goto loc_005E202E;  // 005E32A8 jz 0x005E202E
                if (c.eax == 0xB217897Fu) goto loc_005E1FD4;  // 005E32B3 jz 0x005E1FD4
                zf = c.eax == 0xB2F8556Fu;  // 005E32B9 cmp eax, 0xB2F8556F
                goto loc_005E2468;  // 005E32BE jmp 0x005E2468
            }
            if (c.eax == 0xB330B301u) goto loc_005E20CE;  // 005E32C8 jz 0x005E20CE
            zf = c.eax == 0xB3845CC4u;  // 005E32CE cmp eax, 0xB3845CC4
            goto loc_005E23BD;  // 005E32D3 jmp 0x005E23BD
        }
        if (c.eax <= 0xB7F3F874u) {  // 005E32DD jnbe 0x005E3327
            if (c.eax == 0xB7F3F874u) goto loc_005E2982;  // 005E32DF jz 0x005E2982
            if (c.eax <= 0xB61A7388u) {  // 005E32EA jnbe 0x005E3312
                if (c.eax == 0xB61A7388u) goto loc_005E20CE;  // 005E32EC jz 0x005E20CE
                if (c.eax == 0xB5B3A1F8u) goto loc_005E20CE;  // 005E32F7 jz 0x005E20CE
                if (c.eax == 0xB5EA7CDFu) goto loc_005E20CE;  // 005E3302 jz 0x005E20CE
                zf = c.eax == 0xB5EF42C3u;  // 005E3308 cmp eax, 0xB5EF42C3
                goto loc_005E20C8;  // 005E330D jmp 0x005E20C8
            }
            if (c.eax == 0xB66101F1u) goto loc_005E20CE;  // 005E3317 jz 0x005E20CE
            zf = c.eax == 0xB6ABDC5Eu;  // 005E331D cmp eax, 0xB6ABDC5E
            goto loc_005E362F;  // 005E3322 jmp 0x005E362F
        }
        if (c.eax <= 0xB8E86881u) {  // 005E332C jnbe 0x005E335A
            if (c.eax == 0xB8E86881u) goto loc_005E202E;  // 005E332E jz 0x005E202E
            if (c.eax == 0xB873524Fu) goto loc_005E23C3;  // 005E3339 jz 0x005E23C3
            if (c.eax == 0xB8826C68u) goto loc_005E20CE;  // 005E3344 jz 0x005E20CE
            if (c.eax != 0xB89AEC99u) goto loc_005E1F98;  // 005E334F jnz 0x005E1F98
            goto loc_005E1F99;  // 005E3355 jmp 0x005E1F99
        }
        if (c.eax == 0xB8EAFADDu) goto loc_005E3635;  // 005E335F jz 0x005E3635
        zf = c.eax == 0xB9766E80u;  // 005E3365 cmp eax, 0xB9766E80
        goto loc_005E1FD2;  // 005E336A jmp 0x005E1FD2
    }
    if (c.eax > 0xDD7E1820u) goto loc_005E36B0;  // 005E3374 jnbe 0x005E36B0
    if (c.eax == 0xDD7E1820u) goto loc_005E20CE;  // 005E337A jz 0x005E20CE
    if (c.eax <= 0xCAEBA6A6u) {  // 005E3385 jnbe 0x005E354E
        if (c.eax == 0xCAEBA6A6u) goto loc_005E2982;  // 005E338B jz 0x005E2982
        if (c.eax <= 0xC25F482Cu) {  // 005E3396 jnbe 0x005E343E
            if (c.eax == 0xC25F482Cu) goto loc_005E3635;  // 005E339C jz 0x005E3635
            if (c.eax <= 0xBFC60F36u) {  // 005E33A7 jnbe 0x005E33FC
                if (c.eax == 0xBFC60F36u) goto loc_005E2982;  // 005E33A9 jz 0x005E2982
                if (c.eax <= 0xBE5F9A9Fu) {  // 005E33B4 jnbe 0x005E33DC
                    if (c.eax == 0xBE5F9A9Fu) goto loc_005E20CE;  // 005E33B6 jz 0x005E20CE
                    if (c.eax == 0xBB50E708u) goto loc_005E2982;  // 005E33C1 jz 0x005E2982
                    if (c.eax == 0xBB86CAB1u) goto loc_005E20CE;  // 005E33CC jz 0x005E20CE
                    zf = c.eax == 0xBE149B8Cu;  // 005E33D2 cmp eax, 0xBE149B8C
                    goto loc_005E23BD;  // 005E33D7 jmp 0x005E23BD
                }
                if (c.eax == 0xBE944753u) goto loc_005E246E;  // 005E33E1 jz 0x005E246E
                if (c.eax == 0xBF1ECAAAu) goto loc_005E3635;  // 005E33EC jz 0x005E3635
                zf = c.eax == 0xBF9DC6E4u;  // 005E33F2 cmp eax, 0xBF9DC6E4
                goto loc_005E20C8;  // 005E33F7 jmp 0x005E20C8
            }
            if (c.eax <= 0xC0F54BD2u) {  // 005E3401 jnbe 0x005E3429
                if (c.eax == 0xC0F54BD2u) goto loc_005E246E;  // 005E3403 jz 0x005E246E
                if (c.eax == 0xC07C63AAu) goto loc_005E20CE;  // 005E340E jz 0x005E20CE
                if (c.eax == 0xC0BB2676u) goto loc_005E246E;  // 005E3419 jz 0x005E246E
                zf = c.eax == 0xC0F54BD1u;  // 005E341F cmp eax, 0xC0F54BD1
                goto loc_005E2468;  // 005E3424 jmp 0x005E2468
            }
            if (c.eax == 0xC0F54BD3u) goto loc_005E246E;  // 005E342E jz 0x005E246E
            zf = c.eax == 0xC0F54BD4u;  // 005E3434 cmp eax, 0xC0F54BD4
            goto loc_005E2468;  // 005E3439 jmp 0x005E2468
        }
        if (c.eax <= 0xC54B0523u) {  // 005E3443 jnbe 0x005E350C
            if (c.eax == 0xC54B0523u) goto loc_005E246E;  // 005E3449 jz 0x005E246E
            if (c.eax <= 0xC511E266u) {  // 005E3454 jnbe 0x005E34F7
                if (c.eax != 0xC511E266u) {  // 005E345A jz 0x005E34BA
                    if (c.eax == 0xC271A9CFu) goto loc_005E3635;  // 005E3461 jz 0x005E3635
                    if (c.eax == 0xC3F4BDFCu) goto loc_005E2B2C;  // 005E346C jz 0x005E2B2C
                    if (c.eax != 0xC4813666u) goto loc_005E1F98;  // 005E3477 jnz 0x005E1F98
                    c.eax = R32(c.esp + 0x8u);  // 005E347D mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 005E3483 jz 0x005E348B
                        W32(c.eax, 0x0u);  // 005E3485 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 005E348B mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 005E3491 jz 0x005E3499
                        W32(c.eax, 0x458EF0u);  // 005E3493 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 005E3499 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 005E349F jz 0x005E34A7
                        W32(c.eax, 0x0u);  // 005E34A1 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 005E34A7 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_005E1F98;  // 005E34AD jz 0x005E1F98
                    W32(c.eax, 0x458F20u);  // 005E34B3 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 005E34B9 ret
                }
                c.eax = R32(c.esp + 0x8u);  // 005E34BA mov eax, [esp+0x08]
                if (c.eax != 0) {  // 005E34C0 jz 0x005E34C8
                    W32(c.eax, 0x0u);  // 005E34C2 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 005E34C8 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 005E34CE jz 0x005E34D6
                    W32(c.eax, 0x458F30u);  // 005E34D0 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 005E34D6 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 005E34DC jz 0x005E34E4
                    W32(c.eax, 0x0u);  // 005E34DE mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 005E34E4 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_005E1F98;  // 005E34EA jz 0x005E1F98
                W32(c.eax, 0x458EC0u);  // 005E34F0 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 005E34F6 ret
            }
            if (c.eax == 0xC51219A9u) goto loc_005E22B6;  // 005E34FC jz 0x005E22B6
            zf = c.eax == 0xC548BCB7u;  // 005E3502 cmp eax, 0xC548BCB7
            goto loc_005E1F5E;  // 005E3507 jmp 0x005E1F5E
        }
        if (c.eax <= 0xC8B639CEu) {  // 005E3511 jnbe 0x005E3539
            if (c.eax == 0xC8B639CEu) goto loc_005E23C3;  // 005E3513 jz 0x005E23C3
            if (c.eax == 0xC6C08C3Fu) goto loc_005E20CE;  // 005E351E jz 0x005E20CE
            if (c.eax == 0xC786FA48u) goto loc_005E20CE;  // 005E3529 jz 0x005E20CE
            zf = c.eax == 0xC8B638D8u;  // 005E352F cmp eax, 0xC8B638D8
            goto loc_005E23BD;  // 005E3534 jmp 0x005E23BD
        }
        if (c.eax == 0xC8CE86D6u) goto loc_005E246E;  // 005E353E jz 0x005E246E
        zf = c.eax == 0xC904BB71u;  // 005E3544 cmp eax, 0xC904BB71
        goto loc_005E20C8;  // 005E3549 jmp 0x005E20C8
    }
    if (c.eax <= 0xD57E151Du) {  // 005E3553 jnbe 0x005E35EC
        if (c.eax == 0xD57E151Du) goto loc_005E246E;  // 005E3559 jz 0x005E246E
        if (c.eax <= 0xCE29C482u) {  // 005E3564 jnbe 0x005E35AE
            if (c.eax == 0xCE29C482u) goto loc_005E20CE;  // 005E3566 jz 0x005E20CE
            if (c.eax <= 0xCC045C84u) {  // 005E3571 jnbe 0x005E3599
                if (c.eax == 0xCC045C84u) goto loc_005E1FD4;  // 005E3573 jz 0x005E1FD4
                if (c.eax == 0xCBFBA6D8u) goto loc_005E20CE;  // 005E357E jz 0x005E20CE
                if (c.eax == 0xCBFFAC0Du) goto loc_005E2982;  // 005E3589 jz 0x005E2982
                zf = c.eax == 0xCC043125u;  // 005E358F cmp eax, 0xCC043125
                goto loc_005E22B0;  // 005E3594 jmp 0x005E22B0
            }
            if (c.eax == 0xCC2BACA1u) goto loc_005E3635;  // 005E359E jz 0x005E3635
            zf = c.eax == 0xCD84C908u;  // 005E35A4 cmp eax, 0xCD84C908
            goto loc_005E20C8;  // 005E35A9 jmp 0x005E20C8
        }
        if (c.eax <= 0xD1C52A4Fu) {  // 005E35B3 jnbe 0x005E35D7
            if (c.eax == 0xD1C52A4Fu) goto loc_005E3635;  // 005E35B5 jz 0x005E3635
            if (c.eax == 0xCE8A66F4u) goto loc_005E23C3;  // 005E35BC jz 0x005E23C3
            if (c.eax == 0xCF1E52A5u) goto loc_005E22B6;  // 005E35C7 jz 0x005E22B6
            zf = c.eax == 0xCF5A61C0u;  // 005E35CD cmp eax, 0xCF5A61C0
            goto loc_005E2117;  // 005E35D2 jmp 0x005E2117
        }
        if (c.eax == 0xD4133AF2u) goto loc_005E20CE;  // 005E35DC jz 0x005E20CE
        zf = c.eax == 0xD553F35Au;  // 005E35E2 cmp eax, 0xD553F35A
        goto loc_005E20C8;  // 005E35E7 jmp 0x005E20C8
    }
    if (c.eax > 0xD8E13E71u) goto loc_005E3672;  // 005E35F1 jnbe 0x005E3672
    if (c.eax == 0xD8E13E71u) goto loc_005E246E;  // 005E35F3 jz 0x005E246E
    if (c.eax <= 0xD82F7174u) {  // 005E35FE jnbe 0x005E361F
        if (c.eax == 0xD82F7174u) goto loc_005E2982;  // 005E3600 jz 0x005E2982
        if (c.eax == 0xD66DCF8Cu) goto loc_005E20CE;  // 005E360B jz 0x005E20CE
        if (c.eax == 0xD6EAFAD9u) goto loc_005E3635;  // 005E3616 jz 0x005E3635
        zf = c.eax == 0xD70ABFB1u;  // 005E3618 cmp eax, 0xD70ABFB1
        goto loc_005E362F;  // 005E361D jmp 0x005E362F
    }
    if (c.eax == 0xD850F89Eu) goto loc_005E2B2C;  // 005E3624 jz 0x005E2B2C
    zf = c.eax == 0xD8DBB2BBu;  // 005E362A cmp eax, 0xD8DBB2BB
loc_005E362F:
    if (!zf) goto loc_005E1F98;  // 005E362F jnz 0x005E1F98
loc_005E3635:
    c.eax = R32(c.esp + 0x8u);  // 005E3635 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 005E363B jz 0x005E3643
        W32(c.eax, 0x11EFC0u);  // 005E363D mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 005E3643 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 005E3649 jz 0x005E3651
        W32(c.eax, 0x458E70u);  // 005E364B mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 005E3651 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 005E3657 jz 0x005E365F
        W32(c.eax, 0x11DAC0u);  // 005E3659 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 005E365F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_005E1F98;  // 005E3665 jz 0x005E1F98
    W32(c.eax, 0x45BC10u);  // 005E366B mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 005E3671 ret
loc_005E3672:
    if (c.eax <= 0xDA24DBE7u) {  // 005E3677 jnbe 0x005E369B
        if (c.eax == 0xDA24DBE7u) goto loc_005E22B6;  // 005E3679 jz 0x005E22B6
        if (c.eax == 0xD91B375Du) goto loc_005E1FD4;  // 005E3684 jz 0x005E1FD4
        if (c.eax == 0xD91E5C5Bu) goto loc_005E3635;  // 005E368F jz 0x005E3635
        zf = c.eax == 0xD952B5CFu;  // 005E3691 cmp eax, 0xD952B5CF
        goto loc_005E22B0;  // 005E3696 jmp 0x005E22B0
    }
    if (c.eax == 0xDBCF23C0u) goto loc_005E246E;  // 005E36A0 jz 0x005E246E
    zf = c.eax == 0xDCE273FBu;  // 005E36A6 cmp eax, 0xDCE273FB
    goto loc_005E297C;  // 005E36AB jmp 0x005E297C
loc_005E36B0:
    if (c.eax <= 0xEC05B8E0u) {  // 005E36B5 jnbe 0x005E386E
        if (c.eax == 0xEC05B8E0u) goto loc_005E3635;  // 005E36BB jz 0x005E3635
        if (c.eax <= 0xE29137E5u) {  // 005E36C6 jnbe 0x005E37A0
            if (c.eax == 0xE29137E5u) goto loc_005E246E;  // 005E36CC jz 0x005E246E
            if (c.eax <= 0xE057503Bu) {  // 005E36D7 jnbe 0x005E375E
                if (c.eax != 0xE057503Bu) {  // 005E36DD jz 0x005E3721
                    if (c.eax <= 0xDEDBF624u) {  // 005E36E4 jnbe 0x005E370C
                        if (c.eax == 0xDEDBF624u) goto loc_005E246E;  // 005E36E6 jz 0x005E246E
                        if (c.eax == 0xDDFA2C42u) goto loc_005E246E;  // 005E36F1 jz 0x005E246E
                        if (c.eax == 0xDE065107u) goto loc_005E20CE;  // 005E36FC jz 0x005E20CE
                        zf = c.eax == 0xDECA7F50u;  // 005E3702 cmp eax, 0xDECA7F50
                        goto loc_005E1F5E;  // 005E3707 jmp 0x005E1F5E
                    }
                    if (c.eax == 0xDF09FD77u) goto loc_005E23C3;  // 005E3711 jz 0x005E23C3
                    zf = c.eax == 0xDFE2186Cu;  // 005E3717 cmp eax, 0xDFE2186C
                    goto loc_005E362F;  // 005E371C jmp 0x005E362F
                }
                c.eax = R32(c.esp + 0x8u);  // 005E3721 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 005E3727 jz 0x005E372F
                    W32(c.eax, 0x0u);  // 005E3729 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 005E372F mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 005E3735 jz 0x005E373D
                    W32(c.eax, 0x458F30u);  // 005E3737 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 005E373D mov eax, [esp+0x10]
                if (c.eax != 0) {  // 005E3743 jz 0x005E374B
                    W32(c.eax, 0x0u);  // 005E3745 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 005E374B mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_005E1F98;  // 005E3751 jz 0x005E1F98
                W32(c.eax, 0x458EC0u);  // 005E3757 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 005E375D ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 005E3763 jnbe 0x005E378B
                if (c.eax == 0xE104FD5Cu) goto loc_005E1F60;  // 005E3765 jz 0x005E1F60
                if (c.eax == 0xE0B632E1u) goto loc_005E202E;  // 005E3770 jz 0x005E202E
                if (c.eax == 0xE0B632E2u) goto loc_005E202E;  // 005E377B jz 0x005E202E
                zf = c.eax == 0xE0E46B1Du;  // 005E3781 cmp eax, 0xE0E46B1D
                goto loc_005E362F;  // 005E3786 jmp 0x005E362F
            }
            if (c.eax == 0xE223AAD3u) goto loc_005E20CE;  // 005E3790 jz 0x005E20CE
            zf = c.eax == 0xE223C6AAu;  // 005E3796 cmp eax, 0xE223C6AA
            goto loc_005E23BD;  // 005E379B jmp 0x005E23BD
        }
        if (c.eax <= 0xE5D3A68Du) {  // 005E37A5 jnbe 0x005E382C
            if (c.eax == 0xE5D3A68Du) goto loc_005E3635;  // 005E37AB jz 0x005E3635
            if (c.eax <= 0xE337F297u) {  // 005E37B6 jnbe 0x005E3817
                if (c.eax != 0xE337F297u) {  // 005E37B8 jz 0x005E37DA
                    if (c.eax == 0xE2A39A33u) goto loc_005E1F60;  // 005E37BF jz 0x005E1F60
                    if (c.eax == 0xE2C9CCDDu) goto loc_005E20CE;  // 005E37CA jz 0x005E20CE
                    zf = c.eax == 0xE2E8D8A5u;  // 005E37D0 cmp eax, 0xE2E8D8A5
                    goto loc_005E1FD2;  // 005E37D5 jmp 0x005E1FD2
                }
                c.eax = R32(c.esp + 0x8u);  // 005E37DA mov eax, [esp+0x08]
                if (c.eax != 0) {  // 005E37E0 jz 0x005E37E8
                    W32(c.eax, 0x0u);  // 005E37E2 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 005E37E8 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 005E37EE jz 0x005E37F6
                    W32(c.eax, 0x45E210u);  // 005E37F0 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 005E37F6 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 005E37FC jz 0x005E3804
                    W32(c.eax, 0x0u);  // 005E37FE mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 005E3804 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_005E1F98;  // 005E380A jz 0x005E1F98
                W32(c.eax, 0x45E330u);  // 005E3810 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 005E3816 ret
            }
            if (c.eax == 0xE33CB884u) goto loc_005E3635;  // 005E381C jz 0x005E3635
            zf = c.eax == 0xE5D3774Fu;  // 005E3822 cmp eax, 0xE5D3774F
            goto loc_005E362F;  // 005E3827 jmp 0x005E362F
        }
        if (c.eax <= 0xE86F599Au) {  // 005E3831 jnbe 0x005E3859
            if (c.eax == 0xE86F599Au) goto loc_005E3635;  // 005E3833 jz 0x005E3635
            if (c.eax == 0xE5F891D2u) goto loc_005E20CE;  // 005E383E jz 0x005E20CE
            if (c.eax == 0xE6F61FA4u) goto loc_005E3635;  // 005E3849 jz 0x005E3635
            zf = c.eax == 0xE6F61FA7u;  // 005E384F cmp eax, 0xE6F61FA7
            goto loc_005E362F;  // 005E3854 jmp 0x005E362F
        }
        if (c.eax == 0xEA4A313Au) goto loc_005E20CE;  // 005E385E jz 0x005E20CE
        zf = c.eax == 0xEC02FC10u;  // 005E3864 cmp eax, 0xEC02FC10
        goto loc_005E362F;  // 005E3869 jmp 0x005E362F
    }
    if (c.eax <= 0xEEADF3F2u) {  // 005E3873 jnbe 0x005E3916
        if (c.eax == 0xEEADF3F2u) goto loc_005E22B6;  // 005E3879 jz 0x005E22B6
        if (c.eax <= 0xEC2BCFDDu) {  // 005E3884 jnbe 0x005E38CE
            if (c.eax == 0xEC2BCFDDu) goto loc_005E3635;  // 005E3886 jz 0x005E3635
            if (c.eax <= 0xEC0B8919u) {  // 005E3891 jnbe 0x005E38B9
                if (c.eax == 0xEC0B8919u) goto loc_005E3635;  // 005E3893 jz 0x005E3635
                if (c.eax == 0xEC070BE6u) goto loc_005E20CE;  // 005E389E jz 0x005E20CE
                if (c.eax == 0xEC099BBCu) goto loc_005E3635;  // 005E38A9 jz 0x005E3635
                zf = c.eax == 0xEC0A1800u;  // 005E38AF cmp eax, 0xEC0A1800
                goto loc_005E23BD;  // 005E38B4 jmp 0x005E23BD
            }
            if (c.eax == 0xEC0BD591u) goto loc_005E3635;  // 005E38BE jz 0x005E3635
            zf = c.eax == 0xEC299128u;  // 005E38C4 cmp eax, 0xEC299128
            goto loc_005E2468;  // 005E38C9 jmp 0x005E2468
        }
        if (c.eax <= 0xEE367AFAu) {  // 005E38D3 jnbe 0x005E3901
            if (c.eax == 0xEE367AFAu) goto loc_005E20CE;  // 005E38D5 jz 0x005E20CE
            if (c.eax == 0xEC5D0F65u) goto loc_005E20CE;  // 005E38E0 jz 0x005E20CE
            if (c.eax == 0xED6F4CCCu) goto loc_005E246E;  // 005E38EB jz 0x005E246E
            if (c.eax != 0xEDC6DDD3u) goto loc_005E1F98;  // 005E38F6 jnz 0x005E1F98
            goto loc_005E206B;  // 005E38FC jmp 0x005E206B
        }
        if (c.eax == 0xEE885A52u) goto loc_005E20CE;  // 005E3906 jz 0x005E20CE
        zf = c.eax == 0xEEAD8089u;  // 005E390C cmp eax, 0xEEAD8089
        goto loc_005E22B0;  // 005E3911 jmp 0x005E22B0
    }
    if (c.eax <= 0xF8CB7452u) {  // 005E391B jnbe 0x005E3965
        if (c.eax == 0xF8CB7452u) goto loc_005E3635;  // 005E391D jz 0x005E3635
        if (c.eax <= 0xF3B8DCE5u) {  // 005E3928 jnbe 0x005E3950
            if (c.eax == 0xF3B8DCE5u) goto loc_005E20CE;  // 005E392A jz 0x005E20CE
            if (c.eax == 0xEF260D98u) goto loc_005E1F60;  // 005E3935 jz 0x005E1F60
            if (c.eax == 0xEF6522F9u) goto loc_005E22B6;  // 005E3940 jz 0x005E22B6
            zf = c.eax == 0xF203DF5Eu;  // 005E3946 cmp eax, 0xF203DF5E
            goto loc_005E362F;  // 005E394B jmp 0x005E362F
        }
        if (c.eax == 0xF56955A1u) goto loc_005E20CE;  // 005E3955 jz 0x005E20CE
        zf = c.eax == 0xF8B8E073u;  // 005E395B cmp eax, 0xF8B8E073
        goto loc_005E2B26;  // 005E3960 jmp 0x005E2B26
    }
    if (c.eax <= 0xFD6181BDu) {  // 005E396A jnbe 0x005E3992
        if (c.eax == 0xFD6181BDu) goto loc_005E20CE;  // 005E396C jz 0x005E20CE
        if (c.eax == 0xFA79D674u) goto loc_005E2982;  // 005E3977 jz 0x005E2982
        if (c.eax == 0xFA9A8384u) goto loc_005E20CE;  // 005E3982 jz 0x005E20CE
        zf = c.eax == 0xFBAC8485u;  // 005E3988 cmp eax, 0xFBAC8485
        goto loc_005E20C8;  // 005E398D jmp 0x005E20C8
    }
    if (c.eax == 0xFE9BB316u) goto loc_005E1F60;  // 005E3997 jz 0x005E1F60
    zf = c.eax == 0xFF7C2A57u;  // 005E399D cmp eax, 0xFF7C2A57
    goto loc_005E362F;  // 005E39A2 jmp 0x005E362F
}

// BroLvl_gela_ScrEnt_GetTarget_GetOrigin (005E39B0): calls ScrCall_ScrEnt_GetTarget, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_gela_ScrEnt_GetTarget_GetOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 005E39B0 push 0xFFFFFFFF
    Push(c, 0x351666u);  // 005E39B2 push 0x351666
    c.eax = R32(c.fs_base);  // 005E39B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E39BD push eax
    W32(c.fs_base, c.esp);  // 005E39BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x138u;  // 005E39C5 sub esp, 0x138
    Push(c, c.ebx);  // 005E39CB push ebx
    Push(c, c.ebp);  // 005E39CC push ebp
    Push(c, c.esi);  // 005E39CD push esi
    Push(c, c.edi);  // 005E39CE push edi
    c.eax = c.esp + 0x1Cu;  // 005E39CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E39D3 push eax
    c.ecx = c.esp + 0x15Cu;  // 005E39D4 lea ecx, [esp+0x15C]
    CallAt(c, 0x00119E50, 0x005E39E0);  // 005E39DB call 0x00119E50
    c.ecx = R32(c.eax);  // 005E39E0 mov ecx, [eax]
    c.ebx = 0u;  // 005E39E2 xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.esp + 0x1Cu;  // 005E39E6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 005E39EA setz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005E39F4);  // 005E39EF call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) goto loc_005E4398;  // 005E39F8 jnz 0x005E4398
    c.esi = R32(c.esp + 0x158u);  // 005E39FE mov esi, [esp+0x158]
    c.ecx = c.esp + 0x90u;  // 005E3A05 lea ecx, [esp+0x90]
    Push(c, c.esi);  // 005E3A0C push esi
    Push(c, c.ecx);  // 005E3A0D push ecx
    CallAt(c, R32(0x922B20u), 0x005E3A14);  // 005E3A0E call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 005E3A14 mov edx, [eax+0x08]
    c.edi = R32(c.eax);  // 005E3A17 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005E3A19 mov ebp, [eax+0x04]
    Push(c, c.esi);  // 005E3A1C push esi
    W32(c.esp + 0x80u, c.edx);  // 005E3A1D mov [esp+0x80], edx
    CallAt(c, 0x0011DB20, 0x005E3A29);  // 005E3A24 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 005E3A29 add esp, 0x0C
    if (c.eax == c.ebx) {  // 005E3A2E jnz 0x005E3A35
        c.eax = 0x922E94u;  // 005E3A30 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3A35 push 0x1CD93
    c.ecx = c.eax;  // 005E3A3A mov ecx, eax
    CallAt(c, 0x00602A40, 0x005E3A41);  // 005E3A3C call 0x00602A40
    c.esi = c.eax;  // 005E3A41 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005E3A46 jnbe 0x005E3A53
        Push(c, 0x4u);  // 005E3A48 push 0x04
        Push(c, 0x1u);  // 005E3A4A push 0x01
        c.ecx = c.esi;  // 005E3A4C mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x005E3A53);  // 005E3A4E call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 005E3A53 mov eax, [esi]
    c.ecx = R32(c.esp + 0x74u);  // 005E3A55 mov ecx, [esp+0x74]
    W32(c.eax, c.edi);  // 005E3A59 mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 005E3A5B mov [eax+0x04], ebp
    c.edx = c.esp + 0x1Cu;  // 005E3A5E lea edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 005E3A62 mov [eax+0x08], ecx
    Push(c, c.edx);  // 005E3A65 push edx
    c.ecx = c.esp + 0x15Cu;  // 005E3A66 lea ecx, [esp+0x15C]
    CallAt(c, 0x00119E50, 0x005E3A72);  // 005E3A6D call 0x00119E50
    Push(c, c.ebx);  // 005E3A72 push ebx
    Push(c, c.ebx);  // 005E3A73 push ebx
    Push(c, c.ebx);  // 005E3A74 push ebx
    Push(c, 0xD786B4Cu);  // 005E3A75 push 0xD786B4C
    Push(c, c.eax);  // 005E3A7A push eax
    W32(c.esp + 0x164u, c.ebx);  // 005E3A7B mov [esp+0x164], ebx
    CallAt(c, R32(0x9221C4u), 0x005E3A88);  // 005E3A82 call [0x009221C4]
    c.esi = c.eax;  // 005E3A88 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005E3A8A add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005E3A8D lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esi);  // 005E3A91 mov [esp+0x18], esi
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3A95 mov dword ptr [esp+0x150], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E3AA5);  // 005E3AA0 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3AA5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005E3AAD push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E3AAE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005E3AB4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005E3ABA movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922214u), 0x005E3AC6);  // 005E3AC0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005E3AC6 add esp, 0x04
    if (c.eax == 0) goto loc_005E4358;  // 005E3ACB jz 0x005E4358
loc_005E3AD1:
    c.edi = R32(c.esp + 0x158u);  // 005E3AD1 mov edi, [esp+0x158]
    Push(c, c.edi);  // 005E3AD8 push edi
    CallAt(c, 0x0011DB20, 0x005E3ADE);  // 005E3AD9 call 0x0011DB20
    c.esi = c.eax;  // 005E3ADE mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3AE0 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3AE5 jnz 0x005E3AEC
        c.esi = 0x922E94u;  // 005E3AE7 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3AEC push 0x1CD93
    c.ecx = c.esi;  // 005E3AF1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3AF8);  // 005E3AF3 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_005E3B40;  // 005E3AFA jnz 0x005E3B40
    W32(c.esp + 0xCCu, c.ebx);  // 005E3AFC mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 005E3B03 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 005E3B0A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 005E3B11 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 005E3B18 push eax
    Push(c, 0x1CD93u);  // 005E3B19 push 0x1CD93
    c.ecx = c.esi;  // 005E3B1E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 005E3B20 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x005E3B30);  // 005E3B2B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B30 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_005E3B40;  // 005E3B3B jmp 0x005E3B40
loc_005E3B40:
    c.eax = R32(c.eax);  // 005E3B40 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3B42 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 005E3B45 push edi
    CallAt(c, 0x0011DB20, 0x005E3B4B);  // 005E3B46 call 0x0011DB20
    c.esi = c.eax;  // 005E3B4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3B4D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3B52 jnz 0x005E3B59
        c.esi = 0x922E94u;  // 005E3B54 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3B59 push 0x1CD93
    c.ecx = c.esi;  // 005E3B5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3B65);  // 005E3B60 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3B67 jnz 0x005E3BA8
        W32(c.esp + 0xE4u, c.ebx);  // 005E3B69 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 005E3B70 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 005E3B77 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 005E3B7E lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 005E3B85 push ecx
        Push(c, 0x1CD93u);  // 005E3B86 push 0x1CD93
        c.ecx = c.esi;  // 005E3B8B mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 005E3B8D mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x005E3B9D);  // 005E3B98 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B9D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3BA8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3BAA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3BAD lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3BB2 jnb 0x005E3BBE
        c.eax = R32(c.edi);  // 005E3BB4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 005E3BB6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 005E3BB9 lea esi, [eax+edx*4]
        goto loc_005E3BD5;  // 005E3BBC jmp 0x005E3BD5
    }
    c.ecx = c.esi + 0x4u;  // 005E3BBE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 005E3BC1 push ecx
    c.edx = c.esi + 0x1u;  // 005E3BC2 lea edx, [esi+0x01]
    Push(c, c.edx);  // 005E3BC5 push edx
    c.ecx = c.edi;  // 005E3BC6 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3BCD);  // 005E3BC8 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 005E3BCD mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 005E3BCF lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 005E3BD2 lea esi, [ecx+eax*4]
loc_005E3BD5:
    c.edx = R32(c.esp + 0x18u);  // 005E3BD5 mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3BD9 push edx
    c.eax = c.esp + 0x11Cu;  // 005E3BDA lea eax, [esp+0x11C]
    Push(c, c.eax);  // 005E3BE1 push eax
    CallAt(c, R32(0x922B20u), 0x005E3BE8);  // 005E3BE2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3BE8 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 005E3BEA mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E3BF1 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 005E3BF4 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 005E3BFB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 005E3BFE lea ecx, [esp+0x110]
    Push(c, c.esi);  // 005E3C05 push esi
    Push(c, c.ecx);  // 005E3C06 push ecx
    W32(c.esp + 0x120u, c.eax);  // 005E3C07 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x005E3C14);  // 005E3C0E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 005E3C14 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 005E3C1B fstp [esp+0x48]
    Push(c, c.edx);  // 005E3C1F push edx
    CallAt(c, 0x0011DB20, 0x005E3C25);  // 005E3C20 call 0x0011DB20
    c.esi = c.eax;  // 005E3C25 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005E3C27 add esp, 0x14
    if (c.esi == c.ebx) {  // 005E3C2C jnz 0x005E3C33
        c.esi = 0x922E94u;  // 005E3C2E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3C33 push 0x1CD93
    c.ecx = c.esi;  // 005E3C38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3C3F);  // 005E3C3A call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3C41 jnz 0x005E3C82
        W32(c.esp + 0xC0u, c.ebx);  // 005E3C43 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 005E3C4A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 005E3C51 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 005E3C58 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 005E3C5F push eax
        Push(c, 0x1CD93u);  // 005E3C60 push 0x1CD93
        c.ecx = c.esi;  // 005E3C65 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 005E3C67 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x005E3C77);  // 005E3C72 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3C77 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 005E3C82 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3C89 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3C8B mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 005E3C8E push ecx
    CallAt(c, 0x0011DB20, 0x005E3C94);  // 005E3C8F call 0x0011DB20
    c.esi = c.eax;  // 005E3C94 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3C96 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3C9B jnz 0x005E3CA2
        c.esi = 0x922E94u;  // 005E3C9D mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3CA2 push 0x1CD93
    c.ecx = c.esi;  // 005E3CA7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3CAE);  // 005E3CA9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3CB0 jnz 0x005E3CF1
        W32(c.esp + 0x9Cu, c.ebx);  // 005E3CB2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 005E3CB9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 005E3CC0 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 005E3CC7 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 005E3CCE push edx
        Push(c, 0x1CD93u);  // 005E3CCF push 0x1CD93
        c.ecx = c.esi;  // 005E3CD4 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 005E3CD6 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x005E3CE6);  // 005E3CE1 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3CE6 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3CF1 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3CF3 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3CF6 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3CFB jnb 0x005E3D07
        c.ecx = R32(c.edi);  // 005E3CFD mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 005E3CFF lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E3D02 lea eax, [ecx+eax*4]
        goto loc_005E3D1E;  // 005E3D05 jmp 0x005E3D1E
    }
    c.edx = c.esi + 0x4u;  // 005E3D07 lea edx, [esi+0x04]
    Push(c, c.edx);  // 005E3D0A push edx
    c.eax = c.esi + 0x1u;  // 005E3D0B lea eax, [esi+0x01]
    Push(c, c.eax);  // 005E3D0E push eax
    c.ecx = c.edi;  // 005E3D0F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3D16);  // 005E3D11 call 0x0045CDE0
    c.edx = R32(c.edi);  // 005E3D16 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 005E3D18 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E3D1B lea eax, [edx+ecx*4]
loc_005E3D1E:
    c.ecx = R32(c.eax);  // 005E3D1E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3D20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3D23 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005E3D26 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005E3D2A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 005E3D2E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005E3D32 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 005E3D3F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 005E3D43 mov [esp+0x34], eax
    if (fa > fb) {  // 005E3D47 jbe 0x005E3D50
        c.eax = 0x1u;  // 005E3D49 mov eax, 0x01
        goto loc_005E3D52;  // 005E3D4E jmp 0x005E3D52
    }
    c.eax = 0u;  // 005E3D50 xor eax, eax
loc_005E3D52:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D52 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3D5D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3D61 jnp 0x005E418D
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005E3D67 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 005E3D6D mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 005E3D75 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E3D7B cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D81 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 005E3D85 jnz 0x005E3D8F
        LoadSS(c, 0, R32(0x922EACu));  // 005E3D87 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 005E3D8F mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3D93 push edx
    c.eax = c.esp + 0x134u;  // 005E3D94 lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E3D9B push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E3D9C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x005E3DA8);  // 005E3DA2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3DA8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3DAA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3DAD mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 005E3DB0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 005E3DB7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 005E3DC0 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 005E3DC6 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 005E3DCD movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 005E3DD6 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 005E3DDC mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 005E3DE3 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 005E3DEC subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 005E3DF2 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 005E3DF9 push ecx
    c.edx = c.esp + 0x48u;  // 005E3DFA lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 005E3DFE movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E07 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 005E3E0F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 005E3E10 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 005E3E19 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E3E22 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E3E28 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E3E2E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x005E3E3A);  // 005E3E34 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 005E3E3A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 005E3E3E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E42 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 005E3E4A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 005E3E4E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 005E3E52 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005E3E56 mov [esp+0x34], ecx
    Push(c, c.eax);  // 005E3E5A push eax
    c.ecx = c.esp + 0x5Cu;  // 005E3E5B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005E3E5F push ecx
    W32(c.esp + 0x40u, c.edx);  // 005E3E60 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E3E64 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E3E6A movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E3E70 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x005E3E7C);  // 005E3E76 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 005E3E7C mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005E3E80 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 005E3E84 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 005E3E88 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 005E3E8C mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005E3E90 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 005E3E93 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 005E3E97 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 005E3E9B mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 005E3E9F mov [esp+0x78], edx
    goto loc_005E3EB0;  // 005E3EA3 jmp 0x005E3EB0
loc_005E3EB0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 005E3EB0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 005E3EB6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 005E3EBF jbe 0x005E3EC8
        c.eax = 0x1u;  // 005E3EC1 mov eax, 0x01
        goto loc_005E3ECA;  // 005E3EC6 jmp 0x005E3ECA
    }
    c.eax = 0u;  // 005E3EC8 xor eax, eax
loc_005E3ECA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3ECA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3ED5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3ED9 jnp 0x005E418D
    c.eax = R32(c.esp + 0x158u);  // 005E3EDF mov eax, [esp+0x158]
    Push(c, c.eax);  // 005E3EE6 push eax
    CallAt(c, 0x0011DB20, 0x005E3EEC);  // 005E3EE7 call 0x0011DB20
    c.esi = c.eax;  // 005E3EEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3EEE add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3EF3 jnz 0x005E3EFA
        c.esi = 0x922E94u;  // 005E3EF5 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3EFA push 0x1CD93
    c.ecx = c.esi;  // 005E3EFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F06);  // 005E3F01 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F08 jnz 0x005E3F50
        W32(c.esp + 0xFCu, c.ebx);  // 005E3F0A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 005E3F11 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 005E3F18 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 005E3F1F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 005E3F26 push ecx
        Push(c, 0x1CD93u);  // 005E3F27 push 0x1CD93
        c.ecx = c.esi;  // 005E3F2C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 005E3F2E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x005E3F3E);  // 005E3F39 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3F3E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E3F49 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 005E3F50 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3F57 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3F59 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 005E3F5C push edx
    CallAt(c, 0x0011DB20, 0x005E3F62);  // 005E3F5D call 0x0011DB20
    c.esi = c.eax;  // 005E3F62 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3F64 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3F69 jnz 0x005E3F70
        c.esi = 0x922E94u;  // 005E3F6B mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3F70 push 0x1CD93
    c.ecx = c.esi;  // 005E3F75 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F7C);  // 005E3F77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F7E jnz 0x005E3FC0
        W32(c.esp + 0xF0u, c.ebx);  // 005E3F80 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 005E3F87 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 005E3F8E mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 005E3F95 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 005E3F9C push eax
        Push(c, 0x1CD93u);  // 005E3F9D push 0x1CD93
        c.ecx = c.esi;  // 005E3FA2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 005E3FA4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x005E3FB4);  // 005E3FAF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3FB4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3FC0 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3FC2 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3FC5 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3FCA jnb 0x005E3FD6
        c.edx = R32(c.edi);  // 005E3FCC mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 005E3FCE lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 005E3FD1 lea eax, [edx+ecx*4]
        goto loc_005E3FED;  // 005E3FD4 jmp 0x005E3FED
    }
    c.eax = c.esi + 0x4u;  // 005E3FD6 lea eax, [esi+0x04]
    Push(c, c.eax);  // 005E3FD9 push eax
    c.ecx = c.esi + 0x1u;  // 005E3FDA lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 005E3FDD push ecx
    c.ecx = c.edi;  // 005E3FDE mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3FE5);  // 005E3FE0 call 0x0045CDE0
    c.eax = R32(c.edi);  // 005E3FE5 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 005E3FE7 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 005E3FEA lea eax, [eax+edx*4]
loc_005E3FED:
    c.ecx = R32(c.eax);  // 005E3FED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3FEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3FF2 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 005E3FF5 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 005E3FFD push ecx
    W32(c.esp + 0x38u, c.eax);  // 005E3FFE mov [esp+0x38], eax
    c.eax = c.esp;  // 005E4002 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E4004 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005E4008 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 005E400C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 005E4010 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 005E4017 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 005E401B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 005E401F sub esp, 0x0C
    c.ecx = c.esp;  // 005E4022 mov ecx, esp
    W32(c.ecx, c.edx);  // 005E4024 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 005E4026 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 005E402A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 005E402D lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E4034 push eax
    W32(c.ecx + 0x8u, c.edx);  // 005E4035 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x005E403D);  // 005E4038 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 005E403D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 005E4042 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 005E4047 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 005E404B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 005E4052 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 005E4058 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 005E405E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 005E4064 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 005E4065 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 005E406B movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005E4071 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x005E407F);  // 005E407A call 0x0011DB20
    c.esi = c.eax;  // 005E407F mov esi, eax
    c.esp = c.esp + 0x18u;  // 005E4081 add esp, 0x18
    if (c.esi == c.ebx) {  // 005E4086 jnz 0x005E408D
        c.esi = 0x922E94u;  // 005E4088 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E408D push 0x1CD93
    c.ecx = c.esi;  // 005E4092 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4099);  // 005E4094 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E409B jnz 0x005E40E0
        W32(c.esp + 0xA8u, c.ebx);  // 005E409D mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 005E40A4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 005E40AB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 005E40B2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 005E40B9 push ecx
        Push(c, 0x1CD93u);  // 005E40BA push 0x1CD93
        c.ecx = c.esi;  // 005E40BF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 005E40C1 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x005E40D1);  // 005E40CC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E40D1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E40DC lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 005E40E0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E40E2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E40E5 push ebp
    CallAt(c, 0x0011DB20, 0x005E40EB);  // 005E40E6 call 0x0011DB20
    c.esi = c.eax;  // 005E40EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E40ED add esp, 0x04
    if (c.esi == c.ebx) {  // 005E40F2 jnz 0x005E40F9
        c.esi = 0x922E94u;  // 005E40F4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E40F9 push 0x1CD93
    c.ecx = c.esi;  // 005E40FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4105);  // 005E4100 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4107 jnz 0x005E4148
        W32(c.esp + 0xB4u, c.ebx);  // 005E4109 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 005E4110 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 005E4117 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 005E411E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 005E4125 push edx
        Push(c, 0x1CD93u);  // 005E4126 push 0x1CD93
        c.ecx = c.esi;  // 005E412B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 005E412D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x005E413D);  // 005E4138 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E413D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 005E4148 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E414D jnb 0x005E4159
        c.ecx = R32(c.esi);  // 005E414F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4151 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E4154 lea eax, [ecx+eax*4]
        goto loc_005E4170;  // 005E4157 jmp 0x005E4170
    }
    c.edx = c.edi + 0x4u;  // 005E4159 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E415C push edx
    c.eax = c.edi + 0x1u;  // 005E415D lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4160 push eax
    c.ecx = c.esi;  // 005E4161 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E4168);  // 005E4163 call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E4168 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E416A lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E416D lea eax, [edx+ecx*4]
loc_005E4170:
    c.ecx = R32(c.esp + 0x60u);  // 005E4170 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 005E4174 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 005E4178 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 005E417A mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 005E417E mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E4181 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 005E4184 inc [esp+0x14]
    goto loc_005E3EB0;  // 005E4188 jmp 0x005E3EB0
loc_005E418D:
    c.edx = R32(c.esp + 0x18u);  // 005E418D mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E4191 push edx
    c.eax = c.esp + 0x140u;  // 005E4192 lea eax, [esp+0x140]
    Push(c, c.eax);  // 005E4199 push eax
    CallAt(c, R32(0x922B20u), 0x005E41A0);  // 005E419A call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E41A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E41A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E41A5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 005E41A8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 005E41AF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 005E41B0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 005E41B4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 005E41B8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x005E41C1);  // 005E41BC call 0x0011DB20
    c.esi = c.eax;  // 005E41C1 mov esi, eax
    c.esp = c.esp + 0xCu;  // 005E41C3 add esp, 0x0C
    if (c.esi == c.ebx) {  // 005E41C8 jnz 0x005E41CF
        c.esi = 0x922E94u;  // 005E41CA mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E41CF push 0x1CD93
    c.ecx = c.esi;  // 005E41D4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E41DB);  // 005E41D6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E41DD jnz 0x005E4220
        W32(c.esp + 0x90u, c.ebx);  // 005E41DF mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 005E41E6 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 005E41ED mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 005E41F4 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 005E41FB push ecx
        Push(c, 0x1CD93u);  // 005E41FC push 0x1CD93
        c.ecx = c.esi;  // 005E4201 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 005E4203 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x005E4213);  // 005E420E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4213 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 005E421E mov edi, edi
    }
    c.eax = R32(c.eax);  // 005E4220 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E4222 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E4225 push ebp
    CallAt(c, 0x0011DB20, 0x005E422B);  // 005E4226 call 0x0011DB20
    c.esi = c.eax;  // 005E422B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E422D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E4232 jnz 0x005E4239
        c.esi = 0x922E94u;  // 005E4234 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E4239 push 0x1CD93
    c.ecx = c.esi;  // 005E423E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4245);  // 005E4240 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4247 jnz 0x005E4280
        W32(c.esp + 0x6Cu, c.ebx);  // 005E4249 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 005E424D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 005E4251 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 005E4255 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 005E4259 push edx
        Push(c, 0x1CD93u);  // 005E425A push 0x1CD93
        c.ecx = c.esi;  // 005E425F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 005E4261 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x005E4271);  // 005E426C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4271 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E427C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 005E4280 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E4285 jnb 0x005E4291
        c.ecx = R32(c.esi);  // 005E4287 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4289 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E428C lea eax, [ecx+eax*4]
        goto loc_005E42A8;  // 005E428F jmp 0x005E42A8
    }
    c.edx = c.edi + 0x4u;  // 005E4291 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E4294 push edx
    c.eax = c.edi + 0x1u;  // 005E4295 lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4298 push eax
    c.ecx = c.esi;  // 005E4299 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E42A0);  // 005E429B call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E42A0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E42A2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E42A5 lea eax, [edx+ecx*4]
loc_005E42A8:
    c.ecx = R32(c.esp + 0x54u);  // 005E42A8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 005E42AC mov edx, [esp+0x58]
    c.esi = R32(c.esp + 0x18u);  // 005E42B0 mov esi, [esp+0x18]
    W32(c.eax, c.ecx);  // 005E42B4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 005E42B6 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 005E42BA mov [eax+0x04], edx
    c.edx = c.esp + 0x88u;  // 005E42BD lea edx, [esp+0x88]
    W32(c.eax + 0x8u, c.ecx);  // 005E42C4 mov [eax+0x08], ecx
    Push(c, c.edx);  // 005E42C7 push edx
    c.ecx = c.esp + 0x18u;  // 005E42C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 005E42CC mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 005E42D0 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x005E42D9);  // 005E42D4 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 005E42DB lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 005E42E2 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005E42EC);  // 005E42E7 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 005E42F0 jz 0x005E433B
        c.eax = c.esp + 0x8Cu;  // 005E42F2 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 005E42F9 push eax
        c.ecx = c.esp + 0x18u;  // 005E42FA lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x005E4303);  // 005E42FE call 0x00119E50
        Push(c, c.ebx);  // 005E4303 push ebx
        Push(c, c.ebx);  // 005E4304 push ebx
        Push(c, c.ebx);  // 005E4305 push ebx
        Push(c, 0xD786B4Cu);  // 005E4306 push 0xD786B4C
        Push(c, c.eax);  // 005E430B push eax
        W32(c.esp + 0x164u, 0xBu);  // 005E430C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x005E431D);  // 005E4317 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 005E431D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 005E4320 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 005E4327 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E432B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005E433B);  // 005E4336 call 0x0011D640
    }
    Push(c, c.esi);  // 005E433B push esi
    CallAt(c, R32(0x922540u), 0x005E4342);  // 005E433C call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 005E4342 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005E4346 push ecx
    CallAt(c, R32(0x922214u), 0x005E434D);  // 005E4347 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 005E434D add esp, 0x08
    if (c.eax != 0) goto loc_005E3AD1;  // 005E4352 jnz 0x005E3AD1
loc_005E4358:
    Push(c, 0xCu);  // 005E4358 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E4360);  // 005E435A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4360 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E4365 jz 0x005E4380
        c.edx = R32(c.esp + 0x158u);  // 005E4367 mov edx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 005E436E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD6A0u);  // 005E4374 mov dword ptr [eax+0x04], 0x5DD6A0
        W32(c.eax + 0x8u, c.edx);  // 005E437B mov [eax+0x08], edx
        goto loc_005E4382;  // 005E437E jmp 0x005E4382
    }
    c.eax = 0u;  // 005E4380 xor eax, eax
loc_005E4382:
    Push(c, c.ebx);  // 005E4382 push ebx
    Push(c, c.eax);  // 005E4383 push eax
    c.eax = R32(c.esp + 0x160u);  // 005E4384 mov eax, [esp+0x160]
    Push(c, c.eax);  // 005E438B push eax
    Push(c, c.ebx);  // 005E438C push ebx
    Push(c, c.ebx);  // 005E438D push ebx
    Push(c, c.ebx);  // 005E438E push ebx
    CallAt(c, R32(0x92216Cu), 0x005E4395);  // 005E438F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E4395 add esp, 0x18
loc_005E4398:
    c.ecx = R32(c.esp + 0x148u);  // 005E4398 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 005E439F pop edi
    c.esi = Pop(c);  // 005E43A0 pop esi
    c.ebp = Pop(c);  // 005E43A1 pop ebp
    W32(c.fs_base, c.ecx);  // 005E43A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E43A9 pop ebx
    c.esp = c.esp + 0x144u;  // 005E43AA add esp, 0x144
    return Ret(c);  // 005E43B0 ret
}

// BroLvl_gela_ScrIface_Jump9E8_ScriptKeyTable_Find (005E3B3D): calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_gela_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_005E3B3D;
loc_005E3AD1:
    c.edi = R32(c.esp + 0x158u);  // 005E3AD1 mov edi, [esp+0x158]
    Push(c, c.edi);  // 005E3AD8 push edi
    CallAt(c, 0x0011DB20, 0x005E3ADE);  // 005E3AD9 call 0x0011DB20
    c.esi = c.eax;  // 005E3ADE mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3AE0 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3AE5 jnz 0x005E3AEC
        c.esi = 0x922E94u;  // 005E3AE7 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3AEC push 0x1CD93
    c.ecx = c.esi;  // 005E3AF1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3AF8);  // 005E3AF3 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_005E3B40;  // 005E3AFA jnz 0x005E3B40
    W32(c.esp + 0xCCu, c.ebx);  // 005E3AFC mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 005E3B03 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 005E3B0A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 005E3B11 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 005E3B18 push eax
    Push(c, 0x1CD93u);  // 005E3B19 push 0x1CD93
    c.ecx = c.esi;  // 005E3B1E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 005E3B20 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x005E3B30);  // 005E3B2B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B30 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_005E3B40;  // 005E3B3B jmp 0x005E3B40
loc_005E3B3D:
    c.ecx = c.ecx;  // 005E3B3D lea ecx, [ecx]
loc_005E3B40:
    c.eax = R32(c.eax);  // 005E3B40 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3B42 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 005E3B45 push edi
    CallAt(c, 0x0011DB20, 0x005E3B4B);  // 005E3B46 call 0x0011DB20
    c.esi = c.eax;  // 005E3B4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3B4D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3B52 jnz 0x005E3B59
        c.esi = 0x922E94u;  // 005E3B54 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3B59 push 0x1CD93
    c.ecx = c.esi;  // 005E3B5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3B65);  // 005E3B60 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3B67 jnz 0x005E3BA8
        W32(c.esp + 0xE4u, c.ebx);  // 005E3B69 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 005E3B70 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 005E3B77 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 005E3B7E lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 005E3B85 push ecx
        Push(c, 0x1CD93u);  // 005E3B86 push 0x1CD93
        c.ecx = c.esi;  // 005E3B8B mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 005E3B8D mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x005E3B9D);  // 005E3B98 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3B9D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3BA8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3BAA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3BAD lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3BB2 jnb 0x005E3BBE
        c.eax = R32(c.edi);  // 005E3BB4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 005E3BB6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 005E3BB9 lea esi, [eax+edx*4]
        goto loc_005E3BD5;  // 005E3BBC jmp 0x005E3BD5
    }
    c.ecx = c.esi + 0x4u;  // 005E3BBE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 005E3BC1 push ecx
    c.edx = c.esi + 0x1u;  // 005E3BC2 lea edx, [esi+0x01]
    Push(c, c.edx);  // 005E3BC5 push edx
    c.ecx = c.edi;  // 005E3BC6 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3BCD);  // 005E3BC8 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 005E3BCD mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 005E3BCF lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 005E3BD2 lea esi, [ecx+eax*4]
loc_005E3BD5:
    c.edx = R32(c.esp + 0x18u);  // 005E3BD5 mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3BD9 push edx
    c.eax = c.esp + 0x11Cu;  // 005E3BDA lea eax, [esp+0x11C]
    Push(c, c.eax);  // 005E3BE1 push eax
    CallAt(c, R32(0x922B20u), 0x005E3BE8);  // 005E3BE2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3BE8 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 005E3BEA mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E3BF1 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 005E3BF4 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 005E3BFB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 005E3BFE lea ecx, [esp+0x110]
    Push(c, c.esi);  // 005E3C05 push esi
    Push(c, c.ecx);  // 005E3C06 push ecx
    W32(c.esp + 0x120u, c.eax);  // 005E3C07 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x005E3C14);  // 005E3C0E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 005E3C14 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 005E3C1B fstp [esp+0x48]
    Push(c, c.edx);  // 005E3C1F push edx
    CallAt(c, 0x0011DB20, 0x005E3C25);  // 005E3C20 call 0x0011DB20
    c.esi = c.eax;  // 005E3C25 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005E3C27 add esp, 0x14
    if (c.esi == c.ebx) {  // 005E3C2C jnz 0x005E3C33
        c.esi = 0x922E94u;  // 005E3C2E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3C33 push 0x1CD93
    c.ecx = c.esi;  // 005E3C38 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3C3F);  // 005E3C3A call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3C41 jnz 0x005E3C82
        W32(c.esp + 0xC0u, c.ebx);  // 005E3C43 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 005E3C4A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 005E3C51 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 005E3C58 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 005E3C5F push eax
        Push(c, 0x1CD93u);  // 005E3C60 push 0x1CD93
        c.ecx = c.esi;  // 005E3C65 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 005E3C67 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x005E3C77);  // 005E3C72 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3C77 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 005E3C82 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3C89 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3C8B mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 005E3C8E push ecx
    CallAt(c, 0x0011DB20, 0x005E3C94);  // 005E3C8F call 0x0011DB20
    c.esi = c.eax;  // 005E3C94 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3C96 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3C9B jnz 0x005E3CA2
        c.esi = 0x922E94u;  // 005E3C9D mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3CA2 push 0x1CD93
    c.ecx = c.esi;  // 005E3CA7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3CAE);  // 005E3CA9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3CB0 jnz 0x005E3CF1
        W32(c.esp + 0x9Cu, c.ebx);  // 005E3CB2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 005E3CB9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 005E3CC0 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 005E3CC7 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 005E3CCE push edx
        Push(c, 0x1CD93u);  // 005E3CCF push 0x1CD93
        c.ecx = c.esi;  // 005E3CD4 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 005E3CD6 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x005E3CE6);  // 005E3CE1 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3CE6 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3CF1 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3CF3 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3CF6 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3CFB jnb 0x005E3D07
        c.ecx = R32(c.edi);  // 005E3CFD mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 005E3CFF lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E3D02 lea eax, [ecx+eax*4]
        goto loc_005E3D1E;  // 005E3D05 jmp 0x005E3D1E
    }
    c.edx = c.esi + 0x4u;  // 005E3D07 lea edx, [esi+0x04]
    Push(c, c.edx);  // 005E3D0A push edx
    c.eax = c.esi + 0x1u;  // 005E3D0B lea eax, [esi+0x01]
    Push(c, c.eax);  // 005E3D0E push eax
    c.ecx = c.edi;  // 005E3D0F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3D16);  // 005E3D11 call 0x0045CDE0
    c.edx = R32(c.edi);  // 005E3D16 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 005E3D18 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E3D1B lea eax, [edx+ecx*4]
loc_005E3D1E:
    c.ecx = R32(c.eax);  // 005E3D1E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3D20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3D23 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005E3D26 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005E3D2A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 005E3D2E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005E3D32 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 005E3D3F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 005E3D43 mov [esp+0x34], eax
    if (fa > fb) {  // 005E3D47 jbe 0x005E3D50
        c.eax = 0x1u;  // 005E3D49 mov eax, 0x01
        goto loc_005E3D52;  // 005E3D4E jmp 0x005E3D52
    }
    c.eax = 0u;  // 005E3D50 xor eax, eax
loc_005E3D52:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D52 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3D5D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3D61 jnp 0x005E418D
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005E3D67 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 005E3D6D mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 005E3D75 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E3D7B cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3D81 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 005E3D85 jnz 0x005E3D8F
        LoadSS(c, 0, R32(0x922EACu));  // 005E3D87 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 005E3D8F mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E3D93 push edx
    c.eax = c.esp + 0x134u;  // 005E3D94 lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E3D9B push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005E3D9C movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x005E3DA8);  // 005E3DA2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E3DA8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3DAA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3DAD mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 005E3DB0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 005E3DB7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 005E3DC0 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 005E3DC6 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 005E3DCD movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 005E3DD6 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 005E3DDC mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 005E3DE3 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 005E3DEC subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 005E3DF2 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 005E3DF9 push ecx
    c.edx = c.esp + 0x48u;  // 005E3DFA lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 005E3DFE movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E07 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 005E3E0F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 005E3E10 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 005E3E19 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E3E22 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005E3E28 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005E3E2E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x005E3E3A);  // 005E3E34 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 005E3E3A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 005E3E3E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 005E3E42 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 005E3E4A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 005E3E4E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 005E3E52 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005E3E56 mov [esp+0x34], ecx
    Push(c, c.eax);  // 005E3E5A push eax
    c.ecx = c.esp + 0x5Cu;  // 005E3E5B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 005E3E5F push ecx
    W32(c.esp + 0x40u, c.edx);  // 005E3E60 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005E3E64 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005E3E6A movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E3E70 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x005E3E7C);  // 005E3E76 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 005E3E7C mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 005E3E80 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 005E3E84 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 005E3E88 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 005E3E8C mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005E3E90 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 005E3E93 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 005E3E97 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 005E3E9B mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 005E3E9F mov [esp+0x78], edx
    goto loc_005E3EB0;  // 005E3EA3 jmp 0x005E3EB0
loc_005E3EB0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 005E3EB0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 005E3EB6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 005E3EBF jbe 0x005E3EC8
        c.eax = 0x1u;  // 005E3EC1 mov eax, 0x01
        goto loc_005E3ECA;  // 005E3EC6 jmp 0x005E3ECA
    }
    c.eax = 0u;  // 005E3EC8 xor eax, eax
loc_005E3ECA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E3ECA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005E3ED5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005E418D;  // 005E3ED9 jnp 0x005E418D
    c.eax = R32(c.esp + 0x158u);  // 005E3EDF mov eax, [esp+0x158]
    Push(c, c.eax);  // 005E3EE6 push eax
    CallAt(c, 0x0011DB20, 0x005E3EEC);  // 005E3EE7 call 0x0011DB20
    c.esi = c.eax;  // 005E3EEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3EEE add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3EF3 jnz 0x005E3EFA
        c.esi = 0x922E94u;  // 005E3EF5 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3EFA push 0x1CD93
    c.ecx = c.esi;  // 005E3EFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F06);  // 005E3F01 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F08 jnz 0x005E3F50
        W32(c.esp + 0xFCu, c.ebx);  // 005E3F0A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 005E3F11 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 005E3F18 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 005E3F1F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 005E3F26 push ecx
        Push(c, 0x1CD93u);  // 005E3F27 push 0x1CD93
        c.ecx = c.esi;  // 005E3F2C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 005E3F2E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x005E3F3E);  // 005E3F39 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3F3E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E3F49 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 005E3F50 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 005E3F57 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 005E3F59 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 005E3F5C push edx
    CallAt(c, 0x0011DB20, 0x005E3F62);  // 005E3F5D call 0x0011DB20
    c.esi = c.eax;  // 005E3F62 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E3F64 add esp, 0x04
    if (c.esi == c.ebx) {  // 005E3F69 jnz 0x005E3F70
        c.esi = 0x922E94u;  // 005E3F6B mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E3F70 push 0x1CD93
    c.ecx = c.esi;  // 005E3F75 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E3F7C);  // 005E3F77 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E3F7E jnz 0x005E3FC0
        W32(c.esp + 0xF0u, c.ebx);  // 005E3F80 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 005E3F87 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 005E3F8E mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 005E3F95 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 005E3F9C push eax
        Push(c, 0x1CD93u);  // 005E3F9D push 0x1CD93
        c.ecx = c.esi;  // 005E3FA2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 005E3FA4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x005E3FB4);  // 005E3FAF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E3FB4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 005E3FC0 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 005E3FC2 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 005E3FC5 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 005E3FCA jnb 0x005E3FD6
        c.edx = R32(c.edi);  // 005E3FCC mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 005E3FCE lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 005E3FD1 lea eax, [edx+ecx*4]
        goto loc_005E3FED;  // 005E3FD4 jmp 0x005E3FED
    }
    c.eax = c.esi + 0x4u;  // 005E3FD6 lea eax, [esi+0x04]
    Push(c, c.eax);  // 005E3FD9 push eax
    c.ecx = c.esi + 0x1u;  // 005E3FDA lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 005E3FDD push ecx
    c.ecx = c.edi;  // 005E3FDE mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x005E3FE5);  // 005E3FE0 call 0x0045CDE0
    c.eax = R32(c.edi);  // 005E3FE5 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 005E3FE7 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 005E3FEA lea eax, [eax+edx*4]
loc_005E3FED:
    c.ecx = R32(c.eax);  // 005E3FED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E3FEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E3FF2 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 005E3FF5 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 005E3FFD push ecx
    W32(c.esp + 0x38u, c.eax);  // 005E3FFE mov [esp+0x38], eax
    c.eax = c.esp;  // 005E4002 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005E4004 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 005E4008 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 005E400C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 005E4010 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 005E4017 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 005E401B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 005E401F sub esp, 0x0C
    c.ecx = c.esp;  // 005E4022 mov ecx, esp
    W32(c.ecx, c.edx);  // 005E4024 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 005E4026 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 005E402A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 005E402D lea eax, [esp+0x134]
    Push(c, c.eax);  // 005E4034 push eax
    W32(c.ecx + 0x8u, c.edx);  // 005E4035 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x005E403D);  // 005E4038 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 005E403D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 005E4042 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 005E4047 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 005E404B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 005E4052 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 005E4058 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 005E405E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 005E4064 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 005E4065 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 005E406B movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005E4071 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x005E407F);  // 005E407A call 0x0011DB20
    c.esi = c.eax;  // 005E407F mov esi, eax
    c.esp = c.esp + 0x18u;  // 005E4081 add esp, 0x18
    if (c.esi == c.ebx) {  // 005E4086 jnz 0x005E408D
        c.esi = 0x922E94u;  // 005E4088 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E408D push 0x1CD93
    c.ecx = c.esi;  // 005E4092 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4099);  // 005E4094 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E409B jnz 0x005E40E0
        W32(c.esp + 0xA8u, c.ebx);  // 005E409D mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 005E40A4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 005E40AB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 005E40B2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 005E40B9 push ecx
        Push(c, 0x1CD93u);  // 005E40BA push 0x1CD93
        c.ecx = c.esi;  // 005E40BF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 005E40C1 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x005E40D1);  // 005E40CC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E40D1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E40DC lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 005E40E0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E40E2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E40E5 push ebp
    CallAt(c, 0x0011DB20, 0x005E40EB);  // 005E40E6 call 0x0011DB20
    c.esi = c.eax;  // 005E40EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E40ED add esp, 0x04
    if (c.esi == c.ebx) {  // 005E40F2 jnz 0x005E40F9
        c.esi = 0x922E94u;  // 005E40F4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E40F9 push 0x1CD93
    c.ecx = c.esi;  // 005E40FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4105);  // 005E4100 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4107 jnz 0x005E4148
        W32(c.esp + 0xB4u, c.ebx);  // 005E4109 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 005E4110 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 005E4117 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 005E411E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 005E4125 push edx
        Push(c, 0x1CD93u);  // 005E4126 push 0x1CD93
        c.ecx = c.esi;  // 005E412B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 005E412D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x005E413D);  // 005E4138 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E413D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 005E4148 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E414D jnb 0x005E4159
        c.ecx = R32(c.esi);  // 005E414F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4151 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E4154 lea eax, [ecx+eax*4]
        goto loc_005E4170;  // 005E4157 jmp 0x005E4170
    }
    c.edx = c.edi + 0x4u;  // 005E4159 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E415C push edx
    c.eax = c.edi + 0x1u;  // 005E415D lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4160 push eax
    c.ecx = c.esi;  // 005E4161 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E4168);  // 005E4163 call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E4168 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E416A lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E416D lea eax, [edx+ecx*4]
loc_005E4170:
    c.ecx = R32(c.esp + 0x60u);  // 005E4170 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 005E4174 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 005E4178 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 005E417A mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 005E417E mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E4181 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 005E4184 inc [esp+0x14]
    goto loc_005E3EB0;  // 005E4188 jmp 0x005E3EB0
loc_005E418D:
    c.edx = R32(c.esp + 0x18u);  // 005E418D mov edx, [esp+0x18]
    Push(c, c.edx);  // 005E4191 push edx
    c.eax = c.esp + 0x140u;  // 005E4192 lea eax, [esp+0x140]
    Push(c, c.eax);  // 005E4199 push eax
    CallAt(c, R32(0x922B20u), 0x005E41A0);  // 005E419A call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E41A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005E41A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E41A5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 005E41A8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 005E41AF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 005E41B0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 005E41B4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 005E41B8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x005E41C1);  // 005E41BC call 0x0011DB20
    c.esi = c.eax;  // 005E41C1 mov esi, eax
    c.esp = c.esp + 0xCu;  // 005E41C3 add esp, 0x0C
    if (c.esi == c.ebx) {  // 005E41C8 jnz 0x005E41CF
        c.esi = 0x922E94u;  // 005E41CA mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E41CF push 0x1CD93
    c.ecx = c.esi;  // 005E41D4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E41DB);  // 005E41D6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E41DD jnz 0x005E4220
        W32(c.esp + 0x90u, c.ebx);  // 005E41DF mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 005E41E6 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 005E41ED mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 005E41F4 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 005E41FB push ecx
        Push(c, 0x1CD93u);  // 005E41FC push 0x1CD93
        c.ecx = c.esi;  // 005E4201 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 005E4203 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x005E4213);  // 005E420E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4213 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 005E421E mov edi, edi
    }
    c.eax = R32(c.eax);  // 005E4220 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 005E4222 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 005E4225 push ebp
    CallAt(c, 0x0011DB20, 0x005E422B);  // 005E4226 call 0x0011DB20
    c.esi = c.eax;  // 005E422B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005E422D add esp, 0x04
    if (c.esi == c.ebx) {  // 005E4232 jnz 0x005E4239
        c.esi = 0x922E94u;  // 005E4234 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 005E4239 push 0x1CD93
    c.ecx = c.esi;  // 005E423E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005E4245);  // 005E4240 call 0x0011DB70
    if (c.eax == c.ebx) {  // 005E4247 jnz 0x005E4280
        W32(c.esp + 0x6Cu, c.ebx);  // 005E4249 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 005E424D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 005E4251 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 005E4255 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 005E4259 push edx
        Push(c, 0x1CD93u);  // 005E425A push 0x1CD93
        c.ecx = c.esi;  // 005E425F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 005E4261 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x005E4271);  // 005E426C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E4271 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 005E427C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 005E4280 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 005E4285 jnb 0x005E4291
        c.ecx = R32(c.esi);  // 005E4287 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 005E4289 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 005E428C lea eax, [ecx+eax*4]
        goto loc_005E42A8;  // 005E428F jmp 0x005E42A8
    }
    c.edx = c.edi + 0x4u;  // 005E4291 lea edx, [edi+0x04]
    Push(c, c.edx);  // 005E4294 push edx
    c.eax = c.edi + 0x1u;  // 005E4295 lea eax, [edi+0x01]
    Push(c, c.eax);  // 005E4298 push eax
    c.ecx = c.esi;  // 005E4299 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x005E42A0);  // 005E429B call 0x0045CDE0
    c.edx = R32(c.esi);  // 005E42A0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 005E42A2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 005E42A5 lea eax, [edx+ecx*4]
loc_005E42A8:
    c.ecx = R32(c.esp + 0x54u);  // 005E42A8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 005E42AC mov edx, [esp+0x58]
    c.esi = R32(c.esp + 0x18u);  // 005E42B0 mov esi, [esp+0x18]
    W32(c.eax, c.ecx);  // 005E42B4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 005E42B6 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 005E42BA mov [eax+0x04], edx
    c.edx = c.esp + 0x88u;  // 005E42BD lea edx, [esp+0x88]
    W32(c.eax + 0x8u, c.ecx);  // 005E42C4 mov [eax+0x08], ecx
    Push(c, c.edx);  // 005E42C7 push edx
    c.ecx = c.esp + 0x18u;  // 005E42C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 005E42CC mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 005E42D0 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x005E42D9);  // 005E42D4 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 005E42DB lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 005E42E2 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005E42EC);  // 005E42E7 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 005E42F0 jz 0x005E433B
        c.eax = c.esp + 0x8Cu;  // 005E42F2 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 005E42F9 push eax
        c.ecx = c.esp + 0x18u;  // 005E42FA lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x005E4303);  // 005E42FE call 0x00119E50
        Push(c, c.ebx);  // 005E4303 push ebx
        Push(c, c.ebx);  // 005E4304 push ebx
        Push(c, c.ebx);  // 005E4305 push ebx
        Push(c, 0xD786B4Cu);  // 005E4306 push 0xD786B4C
        Push(c, c.eax);  // 005E430B push eax
        W32(c.esp + 0x164u, 0xBu);  // 005E430C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x005E431D);  // 005E4317 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 005E431D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 005E4320 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 005E4327 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 005E432B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005E433B);  // 005E4336 call 0x0011D640
    }
    Push(c, c.esi);  // 005E433B push esi
    CallAt(c, R32(0x922540u), 0x005E4342);  // 005E433C call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 005E4342 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005E4346 push ecx
    CallAt(c, R32(0x922214u), 0x005E434D);  // 005E4347 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 005E434D add esp, 0x08
    if (c.eax != 0) goto loc_005E3AD1;  // 005E4352 jnz 0x005E3AD1
    Push(c, 0xCu);  // 005E4358 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E4360);  // 005E435A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4360 add esp, 0x04
    if (c.eax != c.ebx) {  // 005E4365 jz 0x005E4380
        c.edx = R32(c.esp + 0x158u);  // 005E4367 mov edx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 005E436E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD6A0u);  // 005E4374 mov dword ptr [eax+0x04], 0x5DD6A0
        W32(c.eax + 0x8u, c.edx);  // 005E437B mov [eax+0x08], edx
        goto loc_005E4382;  // 005E437E jmp 0x005E4382
    }
    c.eax = 0u;  // 005E4380 xor eax, eax
loc_005E4382:
    Push(c, c.ebx);  // 005E4382 push ebx
    Push(c, c.eax);  // 005E4383 push eax
    c.eax = R32(c.esp + 0x160u);  // 005E4384 mov eax, [esp+0x160]
    Push(c, c.eax);  // 005E438B push eax
    Push(c, c.ebx);  // 005E438C push ebx
    Push(c, c.ebx);  // 005E438D push ebx
    Push(c, c.ebx);  // 005E438E push ebx
    CallAt(c, R32(0x92216Cu), 0x005E4395);  // 005E438F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E4395 add esp, 0x18
    c.ecx = R32(c.esp + 0x148u);  // 005E4398 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 005E439F pop edi
    c.esi = Pop(c);  // 005E43A0 pop esi
    c.ebp = Pop(c);  // 005E43A1 pop ebp
    W32(c.fs_base, c.ecx);  // 005E43A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E43A9 pop ebx
    c.esp = c.esp + 0x144u;  // 005E43AA add esp, 0x144
    return Ret(c);  // 005E43B0 ret
}

// BroLvl_gela_SetupDrones (005EEF70): calls StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("gela_drone"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_01"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfsic_02"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230
void BroLvl_gela_SetupDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EEF70 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EEF73 mov ecx, [0x00921EBC]
    Push(c, c.ebx);  // 005EEF79 push ebx
    Push(c, c.ebp);  // 005EEF7A push ebp
    Push(c, c.esi);  // 005EEF7B push esi
    Push(c, c.edi);  // 005EEF7C push edi
    Push(c, 0x808BA8u);  // 005EEF7D push 0x808BA8
    c.eax = c.esp + 0x14u;  // 005EEF82 lea eax, [esp+0x14]
    c.edi = 0x7AE2788Cu;  // 005EEF86 mov edi, 0x7AE2788C
    Push(c, c.eax);  // 005EEF8B push eax
    c.ecx = c.ecx + 0x238u;  // 005EEF8C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 005EEF92 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x005EEF9B);  // 005EEF96 call 0x00461120
    c.ecx = c.eax;  // 005EEF9B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EEFA2);  // 005EEF9D call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EEFA2 push 0x80CFF4
    c.ecx = c.esp + 0x14u;  // 005EEFA7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EEFAB push ecx
    c.ecx = R32(0x921EBCu);  // 005EEFAC mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x20u;  // 005EEFB2 lea edx, [esp+0x20]
    c.ebx = 0u;  // 005EEFB6 xor ebx, ebx
    Push(c, c.edx);  // 005EEFB8 push edx
    c.ecx = c.ecx + 0x814u;  // 005EEFB9 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.ebx);  // 005EEFBF mov [esp+0x1C], ebx
    W32(c.esp + 0x24u, c.edi);  // 005EEFC3 mov [esp+0x24], edi
    CallAt(c, 0x004642B0, 0x005EEFCC);  // 005EEFC7 call 0x004642B0
    c.ecx = c.eax;  // 005EEFCC mov ecx, eax
    CallAt(c, 0x00461230, 0x005EEFD3);  // 005EEFCE call 0x00461230
    c.ecx = c.eax;  // 005EEFD3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EEFDA);  // 005EEFD5 call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EEFDA push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EEFDF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EEFE3 push eax
    c.ecx = c.esp + 0x18u;  // 005EEFE4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EEFE8 push ecx
    c.ecx = R32(0x921EBCu);  // 005EEFE9 mov ecx, [0x00921EBC]
    c.ebp = 0x1u;  // 005EEFEF mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 005EEFF4 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EEFFA mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EEFFE mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF007);  // 005EF002 call 0x004642B0
    c.ecx = c.eax;  // 005EF007 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF00E);  // 005EF009 call 0x00461230
    c.ecx = c.eax;  // 005EF00E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF015);  // 005EF010 call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EF015 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF01B lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF01F push edx
    c.eax = c.esp + 0x14u;  // 005EF020 lea eax, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EF024 add esi, 0x7C8
    Push(c, c.eax);  // 005EF02A push eax
    c.ecx = c.esi;  // 005EF02B mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EF02D mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EF036);  // 005EF031 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EF036 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EF03D jnz 0x005EF060
        c.ecx = R32(0x922EC0u);  // 005EF03F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EF045 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EF049 push edx
        c.eax = c.esp + 0x14u;  // 005EF04A lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EF04E mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EF052 push eax
        c.ecx = c.esi;  // 005EF053 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EF055 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005EF05E);  // 005EF059 call 0x004608A0
        c.eax = R32(c.eax);  // 005EF05E mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EF060 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EF066 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EF069 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EF06F push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EF074 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EF078 push edx
    c.eax = c.esp + 0x18u;  // 005EF079 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF07D push eax
    c.ecx = c.ecx + 0x274u;  // 005EF07E add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EF084 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF088 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF091);  // 005EF08C call 0x004642B0
    c.ecx = c.eax;  // 005EF091 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF098);  // 005EF093 call 0x00461230
    c.ecx = c.eax;  // 005EF098 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF09F);  // 005EF09A call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EF09F push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EF0A4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EF0A8 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF0A9 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF0AF lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF0B3 push edx
    c.ecx = c.ecx + 0x274u;  // 005EF0B4 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EF0BA mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF0BE mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF0C7);  // 005EF0C2 call 0x004642B0
    c.ecx = c.eax;  // 005EF0C7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF0CE);  // 005EF0C9 call 0x00461230
    c.ecx = c.eax;  // 005EF0CE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF0D5);  // 005EF0D0 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005EF0D5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF0D9 push eax
    c.ecx = c.esp + 0x14u;  // 005EF0DA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF0DE push ecx
    c.ecx = R32(0x921EBCu);  // 005EF0DF mov ecx, [0x00921EBC]
    c.ebx = 0x6E28ADC5u;  // 005EF0E5 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 005EF0EA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF0F0 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF0F4 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF0FD);  // 005EF0F8 call 0x00464380
    c.ecx = c.eax;  // 005EF0FD mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF104);  // 005EF0FF call 0x004612F0
    c.esi = c.eax;  // 005EF104 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF106 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005EF10B jnbe 0x005EF117
        Push(c, 0x4u);  // 005EF10D push 0x04
        Push(c, c.ebp);  // 005EF10F push ebp
        c.ecx = c.esi;  // 005EF110 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF117);  // 005EF112 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF117 mov esi, [esi]
    c.edx = R32(0x8C9644u);  // 005EF119 mov edx, [0x008C9644]
    c.eax = c.esp + 0x18u;  // 005EF11F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF123 push eax
    c.ecx = c.esp + 0x14u;  // 005EF124 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF128 push ecx
    W32(c.esi, c.edx);  // 005EF129 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF12B mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EF131 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF137 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF13B mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF144);  // 005EF13F call 0x00464380
    c.ecx = c.eax;  // 005EF144 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF14B);  // 005EF146 call 0x004612F0
    c.esi = c.eax;  // 005EF14B mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005EF150 jnbe 0x005EF15D
        Push(c, 0x5u);  // 005EF152 push 0x05
        Push(c, 0x2u);  // 005EF154 push 0x02
        c.ecx = c.esi;  // 005EF156 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF15D);  // 005EF158 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF15D mov eax, [esi]
    c.edx = R32(0x8C9650u);  // 005EF15F mov edx, [0x008C9650]
    c.eax = c.eax + 0x4u;  // 005EF165 add eax, 0x04
    W32(c.eax, c.edx);  // 005EF168 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 005EF16A lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF16E push eax
    c.ecx = c.esp + 0x14u;  // 005EF16F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF173 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF174 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x2A8u;  // 005EF17A add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005EF180 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF184 mov [esp+0x18], edi
    CallAt(c, 0x00530090, 0x005EF18D);  // 005EF188 call 0x00530090
    c.ecx = c.eax;  // 005EF18D mov ecx, eax
    CallAt(c, 0x0052F830, 0x005EF194);  // 005EF18F call 0x0052F830
    c.esi = c.eax;  // 005EF194 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF196 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005EF19B jnbe 0x005EF1A7
        Push(c, 0x4u);  // 005EF19D push 0x04
        Push(c, c.ebp);  // 005EF19F push ebp
        c.ecx = c.esi;  // 005EF1A0 mov ecx, esi
        CallAt(c, 0x0052D530, 0x005EF1A7);  // 005EF1A2 call 0x0052D530
    }
    c.esi = R32(c.esi);  // 005EF1A7 mov esi, [esi]
    LoadSS(c, 0, R32(0x83EDCCu));  // 005EF1A9 movss xmm0, dword ptr [0x0083EDCC]
    c.edx = c.esp + 0x18u;  // 005EF1B1 lea edx, [esp+0x18]
    W32(c.esi, c.xmm[0].u[0]);  // 005EF1B5 movss [esi], xmm0
    c.ecx = R32(0x921EBCu);  // 005EF1B9 mov ecx, [0x00921EBC]
    Push(c, c.edx);  // 005EF1BF push edx
    c.eax = c.esp + 0x14u;  // 005EF1C0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF1C4 push eax
    c.ecx = c.ecx + 0x2A8u;  // 005EF1C5 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005EF1CB mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF1CF mov [esp+0x18], edi
    CallAt(c, 0x00530090, 0x005EF1D8);  // 005EF1D3 call 0x00530090
    c.ecx = c.eax;  // 005EF1D8 mov ecx, eax
    CallAt(c, 0x0052F830, 0x005EF1DF);  // 005EF1DA call 0x0052F830
    c.esi = c.eax;  // 005EF1DF mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005EF1E4 jnbe 0x005EF1F1
        Push(c, 0x5u);  // 005EF1E6 push 0x05
        Push(c, 0x2u);  // 005EF1E8 push 0x02
        c.ecx = c.esi;  // 005EF1EA mov ecx, esi
        CallAt(c, 0x0052D530, 0x005EF1F1);  // 005EF1EC call 0x0052D530
    }
    c.eax = R32(c.esi);  // 005EF1F1 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EDCCu));  // 005EF1F3 movss xmm0, dword ptr [0x0083EDCC]
    c.eax = c.eax + 0x4u;  // 005EF1FB add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 005EF1FE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF202 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005EF203 movss [eax], xmm0
    c.ecx = R32(0x921EBCu);  // 005EF207 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005EF20D lea edx, [esp+0x14]
    c.ebx = 0xD5CDD358u;  // 005EF211 mov ebx, 0xD5CDD358
    Push(c, c.edx);  // 005EF216 push edx
    c.ecx = c.ecx + 0x744u;  // 005EF217 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF21D mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF221 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF22A);  // 005EF225 call 0x00464380
    c.ecx = c.eax;  // 005EF22A mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF231);  // 005EF22C call 0x004612F0
    c.esi = c.eax;  // 005EF231 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF233 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005EF238 jnbe 0x005EF244
        Push(c, 0x4u);  // 005EF23A push 0x04
        Push(c, c.ebp);  // 005EF23C push ebp
        c.ecx = c.esi;  // 005EF23D mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF244);  // 005EF23F call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF244 mov esi, [esi]
    c.eax = R32(0x8C96A4u);  // 005EF246 mov eax, [0x008C96A4]
    c.ecx = c.esp + 0x18u;  // 005EF24B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF24F push ecx
    W32(c.esi, c.eax);  // 005EF250 mov [esi], eax
    c.ecx = R32(0x921EBCu);  // 005EF252 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005EF258 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EF25C push edx
    c.ecx = c.ecx + 0x744u;  // 005EF25D add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF263 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF267 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF270);  // 005EF26B call 0x00464380
    c.ecx = c.eax;  // 005EF270 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF277);  // 005EF272 call 0x004612F0
    c.esi = c.eax;  // 005EF277 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005EF27C jnbe 0x005EF289
        Push(c, 0x5u);  // 005EF27E push 0x05
        Push(c, 0x2u);  // 005EF280 push 0x02
        c.ecx = c.esi;  // 005EF282 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF289);  // 005EF284 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF289 mov eax, [esi]
    c.ecx = R32(0x8C96C8u);  // 005EF28B mov ecx, [0x008C96C8]
    c.eax = c.eax + 0x4u;  // 005EF291 add eax, 0x04
    W32(c.eax, c.ecx);  // 005EF294 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF296 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF29C lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF2A0 push edx
    c.eax = c.esp + 0x14u;  // 005EF2A1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF2A5 push eax
    c.ecx = c.ecx + 0x744u;  // 005EF2A6 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF2AC mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF2B0 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF2B9);  // 005EF2B4 call 0x00464380
    c.ecx = c.eax;  // 005EF2B9 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF2C0);  // 005EF2BB call 0x004612F0
    c.esi = c.eax;  // 005EF2C0 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005EF2C6 jnbe 0x005EF2D3
        Push(c, 0x6u);  // 005EF2C8 push 0x06
        Push(c, 0x3u);  // 005EF2CA push 0x03
        c.ecx = c.esi;  // 005EF2CC mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF2D3);  // 005EF2CE call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF2D3 mov eax, [esi]
    c.ecx = R32(0x8C9698u);  // 005EF2D5 mov ecx, [0x008C9698]
    c.eax = c.eax + 0x8u;  // 005EF2DB add eax, 0x08
    W32(c.eax, c.ecx);  // 005EF2DE mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF2E0 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF2E6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF2EA push edx
    c.eax = c.esp + 0x14u;  // 005EF2EB lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF2EF push eax
    c.ecx = c.ecx + 0x744u;  // 005EF2F0 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF2F6 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF2FA mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF303);  // 005EF2FE call 0x00464380
    c.ecx = c.eax;  // 005EF303 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF30A);  // 005EF305 call 0x004612F0
    c.esi = c.eax;  // 005EF30A mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 005EF310 jnbe 0x005EF31D
        Push(c, 0x7u);  // 005EF312 push 0x07
        Push(c, 0x4u);  // 005EF314 push 0x04
        c.ecx = c.esi;  // 005EF316 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF31D);  // 005EF318 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF31D mov eax, [esi]
    c.ecx = R32(0x8C96B0u);  // 005EF31F mov ecx, [0x008C96B0]
    c.eax = c.eax + 0xCu;  // 005EF325 add eax, 0x0C
    W32(c.eax, c.ecx);  // 005EF328 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF32A mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF330 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF334 push edx
    c.eax = c.esp + 0x14u;  // 005EF335 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF339 push eax
    c.ecx = c.ecx + 0x744u;  // 005EF33A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF340 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF344 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF34D);  // 005EF348 call 0x00464380
    c.ecx = c.eax;  // 005EF34D mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF354);  // 005EF34F call 0x004612F0
    c.esi = c.eax;  // 005EF354 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 005EF35A jnbe 0x005EF367
        Push(c, 0x8u);  // 005EF35C push 0x08
        Push(c, 0x5u);  // 005EF35E push 0x05
        c.ecx = c.esi;  // 005EF360 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF367);  // 005EF362 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF367 mov eax, [esi]
    c.ecx = R32(0x8C96BCu);  // 005EF369 mov ecx, [0x008C96BC]
    c.eax = c.eax + 0x10u;  // 005EF36F add eax, 0x10
    W32(c.eax, c.ecx);  // 005EF372 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF374 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF37A lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF37E push edx
    c.eax = c.esp + 0x14u;  // 005EF37F lea eax, [esp+0x14]
    c.ebx = 0xFC1193Cu;  // 005EF383 mov ebx, 0xFC1193C
    Push(c, c.eax);  // 005EF388 push eax
    c.ecx = c.ecx + 0x744u;  // 005EF389 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF38F mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF393 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF39C);  // 005EF397 call 0x00464380
    c.ecx = c.eax;  // 005EF39C mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF3A3);  // 005EF39E call 0x004612F0
    c.esi = c.eax;  // 005EF3A3 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF3A5 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005EF3AA jnbe 0x005EF3B6
        Push(c, 0x4u);  // 005EF3AC push 0x04
        Push(c, c.ebp);  // 005EF3AE push ebp
        c.ecx = c.esi;  // 005EF3AF mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF3B6);  // 005EF3B1 call 0x0045D480
    }
    c.ecx = R32(0x8C968Cu);  // 005EF3B6 mov ecx, [0x008C968C]
    c.esi = R32(c.esi);  // 005EF3BC mov esi, [esi]
    W32(c.esi, c.ecx);  // 005EF3BE mov [esi], ecx
    c.ecx = R32(0x921EBCu);  // 005EF3C0 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF3C6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF3CA push edx
    c.eax = c.esp + 0x14u;  // 005EF3CB lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF3CF push eax
    c.ecx = c.ecx + 0x744u;  // 005EF3D0 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF3D6 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF3DA mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF3E3);  // 005EF3DE call 0x00464380
    c.ecx = c.eax;  // 005EF3E3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF3EA);  // 005EF3E5 call 0x004612F0
    c.esi = c.eax;  // 005EF3EA mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005EF3EF jnbe 0x005EF3FC
        Push(c, 0x5u);  // 005EF3F1 push 0x05
        Push(c, 0x2u);  // 005EF3F3 push 0x02
        c.ecx = c.esi;  // 005EF3F5 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF3FC);  // 005EF3F7 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF3FC mov eax, [esi]
    c.ecx = R32(0x8C965Cu);  // 005EF3FE mov ecx, [0x008C965C]
    c.eax = c.eax + 0x4u;  // 005EF404 add eax, 0x04
    W32(c.eax, c.ecx);  // 005EF407 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF409 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF40F lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF413 push edx
    c.eax = c.esp + 0x14u;  // 005EF414 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF418 push eax
    c.ecx = c.ecx + 0x744u;  // 005EF419 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF41F mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF423 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF42C);  // 005EF427 call 0x00464380
    c.ecx = c.eax;  // 005EF42C mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF433);  // 005EF42E call 0x004612F0
    c.esi = c.eax;  // 005EF433 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005EF439 jnbe 0x005EF446
        Push(c, 0x6u);  // 005EF43B push 0x06
        Push(c, 0x3u);  // 005EF43D push 0x03
        c.ecx = c.esi;  // 005EF43F mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF446);  // 005EF441 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF446 mov eax, [esi]
    c.ecx = R32(0x8C9668u);  // 005EF448 mov ecx, [0x008C9668]
    c.eax = c.eax + 0x8u;  // 005EF44E add eax, 0x08
    W32(c.eax, c.ecx);  // 005EF451 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF453 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF459 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF45D push edx
    c.eax = c.esp + 0x14u;  // 005EF45E lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF462 push eax
    c.ecx = c.ecx + 0x744u;  // 005EF463 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF469 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF46D mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF476);  // 005EF471 call 0x00464380
    c.ecx = c.eax;  // 005EF476 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF47D);  // 005EF478 call 0x004612F0
    c.esi = c.eax;  // 005EF47D mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 005EF483 jnbe 0x005EF490
        Push(c, 0x7u);  // 005EF485 push 0x07
        Push(c, 0x4u);  // 005EF487 push 0x04
        c.ecx = c.esi;  // 005EF489 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF490);  // 005EF48B call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF490 mov eax, [esi]
    c.ecx = R32(0x8C9674u);  // 005EF492 mov ecx, [0x008C9674]
    c.eax = c.eax + 0xCu;  // 005EF498 add eax, 0x0C
    W32(c.eax, c.ecx);  // 005EF49B mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF49D mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF4A3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF4A7 push edx
    c.eax = c.esp + 0x14u;  // 005EF4A8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005EF4AC push eax
    c.ecx = c.ecx + 0x744u;  // 005EF4AD add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF4B3 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF4B7 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF4C0);  // 005EF4BB call 0x00464380
    c.ecx = c.eax;  // 005EF4C0 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF4C7);  // 005EF4C2 call 0x004612F0
    c.esi = c.eax;  // 005EF4C7 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 005EF4CD jnbe 0x005EF4DA
        Push(c, 0x8u);  // 005EF4CF push 0x08
        Push(c, 0x5u);  // 005EF4D1 push 0x05
        c.ecx = c.esi;  // 005EF4D3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF4DA);  // 005EF4D5 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005EF4DA mov eax, [esi]
    c.ecx = R32(0x8C9680u);  // 005EF4DC mov ecx, [0x008C9680]
    c.eax = c.eax + 0x10u;  // 005EF4E2 add eax, 0x10
    W32(c.eax, c.ecx);  // 005EF4E5 mov [eax], ecx
    c.ecx = R32(0x921EBCu);  // 005EF4E7 mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EF4ED push 0x808BA8
    c.edx = c.esp + 0x1Cu;  // 005EF4F2 lea edx, [esp+0x1C]
    c.edi = 0x4AFD3C91u;  // 005EF4F6 mov edi, 0x4AFD3C91
    Push(c, c.edx);  // 005EF4FB push edx
    c.ecx = c.ecx + 0x238u;  // 005EF4FC add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 005EF502 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x005EF50B);  // 005EF506 call 0x00461120
    c.ecx = c.eax;  // 005EF50B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF512);  // 005EF50D call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EF512 push 0x80CFF4
    c.eax = c.esp + 0x1Cu;  // 005EF517 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EF51B push eax
    c.ecx = c.esp + 0x18u;  // 005EF51C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF520 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF521 mov ecx, [0x00921EBC]
    c.ebx = 0u;  // 005EF527 xor ebx, ebx
    c.ecx = c.ecx + 0x814u;  // 005EF529 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EF52F mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF533 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF53C);  // 005EF537 call 0x004642B0
    c.ecx = c.eax;  // 005EF53C mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF543);  // 005EF53E call 0x00461230
    c.ecx = c.eax;  // 005EF543 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF54A);  // 005EF545 call 0x0011DD20
    c.ecx = R32(0x921EBCu);  // 005EF54A mov ecx, [0x00921EBC]
    Push(c, 0x80CFE4u);  // 005EF550 push 0x80CFE4
    c.edx = c.esp + 0x1Cu;  // 005EF555 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EF559 push edx
    c.eax = c.esp + 0x18u;  // 005EF55A lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF55E push eax
    c.ecx = c.ecx + 0x814u;  // 005EF55F add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EF565 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF569 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF572);  // 005EF56D call 0x004642B0
    c.ecx = c.eax;  // 005EF572 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF579);  // 005EF574 call 0x00461230
    c.ecx = c.eax;  // 005EF579 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF580);  // 005EF57B call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EF580 mov esi, [0x00921EBC]
    c.ecx = c.esp + 0x18u;  // 005EF586 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF58A push ecx
    c.edx = c.esp + 0x14u;  // 005EF58B lea edx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EF58F add esi, 0x7C8
    Push(c, c.edx);  // 005EF595 push edx
    c.ecx = c.esi;  // 005EF596 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EF598 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EF5A1);  // 005EF59C call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EF5A1 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EF5A8 jnz 0x005EF5CA
        c.eax = R32(0x922EC0u);  // 005EF5AA mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 005EF5AF lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005EF5B3 push ecx
        c.edx = c.esp + 0x14u;  // 005EF5B4 lea edx, [esp+0x14]
        Push(c, c.edx);  // 005EF5B8 push edx
        c.ecx = c.esi;  // 005EF5B9 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EF5BB mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 005EF5BF mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x005EF5C8);  // 005EF5C3 call 0x004608A0
        c.eax = R32(c.eax);  // 005EF5C8 mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EF5CA mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EF5D0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EF5D3 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EF5D9 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EF5DE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EF5E2 push edx
    c.eax = c.esp + 0x18u;  // 005EF5E3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF5E7 push eax
    c.ecx = c.ecx + 0x274u;  // 005EF5E8 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EF5EE mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF5F2 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF5FB);  // 005EF5F6 call 0x004642B0
    c.ecx = c.eax;  // 005EF5FB mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF602);  // 005EF5FD call 0x00461230
    c.ecx = c.eax;  // 005EF602 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF609);  // 005EF604 call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EF609 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EF60E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EF612 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF613 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF619 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF61D push edx
    c.ecx = c.ecx + 0x274u;  // 005EF61E add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EF624 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF628 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF631);  // 005EF62C call 0x004642B0
    c.ecx = c.eax;  // 005EF631 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF638);  // 005EF633 call 0x00461230
    c.ecx = c.eax;  // 005EF638 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF63F);  // 005EF63A call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005EF63F lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF643 push eax
    c.ecx = c.esp + 0x14u;  // 005EF644 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF648 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF649 mov ecx, [0x00921EBC]
    c.ebx = 0x89F1E110u;  // 005EF64F mov ebx, 0x89F1E110
    c.ecx = c.ecx + 0x744u;  // 005EF654 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF65A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF65E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF667);  // 005EF662 call 0x00464380
    c.ecx = c.eax;  // 005EF667 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF66E);  // 005EF669 call 0x004612F0
    c.esi = c.eax;  // 005EF66E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF670 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005EF675 jnbe 0x005EF681
        Push(c, 0x4u);  // 005EF677 push 0x04
        Push(c, c.ebp);  // 005EF679 push ebp
        c.ecx = c.esi;  // 005EF67A mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF681);  // 005EF67C call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF681 mov esi, [esi]
    c.edx = R32(0x8C96D4u);  // 005EF683 mov edx, [0x008C96D4]
    c.eax = c.esp + 0x18u;  // 005EF689 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF68D push eax
    c.ecx = c.esp + 0x14u;  // 005EF68E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF692 push ecx
    W32(c.esi, c.edx);  // 005EF693 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF695 mov ecx, [0x00921EBC]
    c.edi = 0x79A7FE81u;  // 005EF69B mov edi, 0x79A7FE81
    c.ecx = c.ecx + 0x744u;  // 005EF6A0 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005EF6A6 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 005EF6AA mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF6B3);  // 005EF6AE call 0x00464380
    c.ecx = c.eax;  // 005EF6B3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF6BA);  // 005EF6B5 call 0x004612F0
    c.esi = c.eax;  // 005EF6BA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005EF6BC mov eax, [esi+0x08]
    c.ebx = 0u;  // 005EF6BF xor ebx, ebx
    if (c.eax <= c.ebx) {  // 005EF6C3 jnbe 0x005EF6CF
        Push(c, 0x4u);  // 005EF6C5 push 0x04
        Push(c, c.ebp);  // 005EF6C7 push ebp
        c.ecx = c.esi;  // 005EF6C8 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF6CF);  // 005EF6CA call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF6CF mov esi, [esi]
    c.edx = R32(0x8C96D4u);  // 005EF6D1 mov edx, [0x008C96D4]
    c.eax = c.esp + 0x18u;  // 005EF6D7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF6DB push eax
    c.ecx = c.esp + 0x14u;  // 005EF6DC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF6E0 push ecx
    W32(c.esi, c.edx);  // 005EF6E1 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF6E3 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EF6E9 add ecx, 0x744
    W32(c.esp + 0x20u, 0x919AF2E8u);  // 005EF6EF mov dword ptr [esp+0x20], 0x919AF2E8
    W32(c.esp + 0x18u, c.edi);  // 005EF6F7 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF700);  // 005EF6FB call 0x00464380
    c.ecx = c.eax;  // 005EF700 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF707);  // 005EF702 call 0x004612F0
    c.esi = c.eax;  // 005EF707 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EF70C jnbe 0x005EF718
        Push(c, 0x4u);  // 005EF70E push 0x04
        Push(c, c.ebp);  // 005EF710 push ebp
        c.ecx = c.esi;  // 005EF711 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF718);  // 005EF713 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF718 mov esi, [esi]
    c.edx = R32(0x8C96ECu);  // 005EF71A mov edx, [0x008C96EC]
    c.eax = c.esp + 0x18u;  // 005EF720 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF724 push eax
    c.ecx = c.esp + 0x14u;  // 005EF725 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF729 push ecx
    W32(c.esi, c.edx);  // 005EF72A mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF72C mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EF732 add ecx, 0x744
    W32(c.esp + 0x20u, 0x997D4288u);  // 005EF738 mov dword ptr [esp+0x20], 0x997D4288
    W32(c.esp + 0x18u, c.edi);  // 005EF740 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF749);  // 005EF744 call 0x00464380
    c.ecx = c.eax;  // 005EF749 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF750);  // 005EF74B call 0x004612F0
    c.esi = c.eax;  // 005EF750 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EF755 jnbe 0x005EF761
        Push(c, 0x4u);  // 005EF757 push 0x04
        Push(c, c.ebp);  // 005EF759 push ebp
        c.ecx = c.esi;  // 005EF75A mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF761);  // 005EF75C call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF761 mov esi, [esi]
    c.edx = R32(0x8C96F8u);  // 005EF763 mov edx, [0x008C96F8]
    c.eax = c.esp + 0x18u;  // 005EF769 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF76D push eax
    c.ecx = c.esp + 0x14u;  // 005EF76E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF772 push ecx
    W32(c.esi, c.edx);  // 005EF773 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF775 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EF77B add ecx, 0x744
    W32(c.esp + 0x20u, 0xD0B88900u);  // 005EF781 mov dword ptr [esp+0x20], 0xD0B88900
    W32(c.esp + 0x18u, c.edi);  // 005EF789 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF792);  // 005EF78D call 0x00464380
    c.ecx = c.eax;  // 005EF792 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF799);  // 005EF794 call 0x004612F0
    c.esi = c.eax;  // 005EF799 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EF79E jnbe 0x005EF7AA
        Push(c, 0x4u);  // 005EF7A0 push 0x04
        Push(c, c.ebp);  // 005EF7A2 push ebp
        c.ecx = c.esi;  // 005EF7A3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF7AA);  // 005EF7A5 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF7AA mov esi, [esi]
    c.edx = R32(0x8C96E0u);  // 005EF7AC mov edx, [0x008C96E0]
    W32(c.esi, c.edx);  // 005EF7B2 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF7B4 mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EF7BA push 0x808BA8
    c.eax = c.esp + 0x1Cu;  // 005EF7BF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EF7C3 push eax
    c.ecx = c.ecx + 0x238u;  // 005EF7C4 add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 005EF7CA mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x005EF7D3);  // 005EF7CE call 0x00461120
    c.ecx = c.eax;  // 005EF7D3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF7DA);  // 005EF7D5 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EF7DA push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005EF7DF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EF7E3 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF7E4 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF7EA lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF7EE push edx
    c.ecx = c.ecx + 0x814u;  // 005EF7EF add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EF7F5 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF7F9 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF802);  // 005EF7FD call 0x004642B0
    c.ecx = c.eax;  // 005EF802 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF809);  // 005EF804 call 0x00461230
    c.ecx = c.eax;  // 005EF809 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF810);  // 005EF80B call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EF810 push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EF815 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EF819 push eax
    c.ecx = c.esp + 0x18u;  // 005EF81A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF81E push ecx
    c.ecx = R32(0x921EBCu);  // 005EF81F mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005EF825 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EF82B mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF82F mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF838);  // 005EF833 call 0x004642B0
    c.ecx = c.eax;  // 005EF838 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF83F);  // 005EF83A call 0x00461230
    c.ecx = c.eax;  // 005EF83F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF846);  // 005EF841 call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EF846 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF84C lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF850 push edx
    c.eax = c.esp + 0x14u;  // 005EF851 lea eax, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EF855 add esi, 0x7C8
    Push(c, c.eax);  // 005EF85B push eax
    c.ecx = c.esi;  // 005EF85C mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EF85E mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EF867);  // 005EF862 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EF867 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EF86E jnz 0x005EF891
        c.ecx = R32(0x922EC0u);  // 005EF870 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EF876 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EF87A push edx
        c.eax = c.esp + 0x14u;  // 005EF87B lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EF87F mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EF883 push eax
        c.ecx = c.esi;  // 005EF884 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EF886 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005EF88F);  // 005EF88A call 0x004608A0
        c.eax = R32(c.eax);  // 005EF88F mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EF891 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EF897 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EF89A mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EF8A0 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EF8A5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EF8A9 push edx
    c.eax = c.esp + 0x18u;  // 005EF8AA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF8AE push eax
    c.ecx = c.ecx + 0x274u;  // 005EF8AF add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EF8B5 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF8B9 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF8C2);  // 005EF8BD call 0x004642B0
    c.ecx = c.eax;  // 005EF8C2 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF8C9);  // 005EF8C4 call 0x00461230
    c.ecx = c.eax;  // 005EF8C9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF8D0);  // 005EF8CB call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EF8D0 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EF8D5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EF8D9 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF8DA mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF8E0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF8E4 push edx
    c.ecx = c.ecx + 0x274u;  // 005EF8E5 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EF8EB mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF8EF mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF8F8);  // 005EF8F3 call 0x004642B0
    c.ecx = c.eax;  // 005EF8F8 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF8FF);  // 005EF8FA call 0x00461230
    c.ecx = c.eax;  // 005EF8FF mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF906);  // 005EF901 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005EF906 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EF90A push eax
    c.ecx = c.esp + 0x14u;  // 005EF90B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EF90F push ecx
    c.ecx = R32(0x921EBCu);  // 005EF910 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EF916 add ecx, 0x744
    W32(c.esp + 0x20u, 0x18D8ADC8u);  // 005EF91C mov dword ptr [esp+0x20], 0x18D8ADC8
    W32(c.esp + 0x18u, c.edi);  // 005EF924 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EF92D);  // 005EF928 call 0x00464380
    c.ecx = c.eax;  // 005EF92D mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EF934);  // 005EF92F call 0x004612F0
    c.esi = c.eax;  // 005EF934 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EF939 jnbe 0x005EF945
        Push(c, 0x4u);  // 005EF93B push 0x04
        Push(c, c.ebp);  // 005EF93D push ebp
        c.ecx = c.esi;  // 005EF93E mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EF945);  // 005EF940 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EF945 mov esi, [esi]
    c.edx = R32(0x8C9620u);  // 005EF947 mov edx, [0x008C9620]
    W32(c.esi, c.edx);  // 005EF94D mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EF94F mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EF955 push 0x808BA8
    c.eax = c.esp + 0x1Cu;  // 005EF95A lea eax, [esp+0x1C]
    c.edi = 0x771FF767u;  // 005EF95E mov edi, 0x771FF767
    Push(c, c.eax);  // 005EF963 push eax
    c.ecx = c.ecx + 0x238u;  // 005EF964 add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 005EF96A mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x005EF973);  // 005EF96E call 0x00461120
    c.ecx = c.eax;  // 005EF973 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF97A);  // 005EF975 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EF97A push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005EF97F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EF983 push ecx
    c.ecx = R32(0x921EBCu);  // 005EF984 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF98A lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF98E push edx
    c.ecx = c.ecx + 0x814u;  // 005EF98F add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EF995 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EF999 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF9A2);  // 005EF99D call 0x004642B0
    c.ecx = c.eax;  // 005EF9A2 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF9A9);  // 005EF9A4 call 0x00461230
    c.ecx = c.eax;  // 005EF9A9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF9B0);  // 005EF9AB call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EF9B0 push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EF9B5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EF9B9 push eax
    c.ecx = c.esp + 0x18u;  // 005EF9BA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EF9BE push ecx
    c.ecx = R32(0x921EBCu);  // 005EF9BF mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005EF9C5 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EF9CB mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EF9CF mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EF9D8);  // 005EF9D3 call 0x004642B0
    c.ecx = c.eax;  // 005EF9D8 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EF9DF);  // 005EF9DA call 0x00461230
    c.ecx = c.eax;  // 005EF9DF mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EF9E6);  // 005EF9E1 call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EF9E6 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EF9EC lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EF9F0 push edx
    c.eax = c.esp + 0x14u;  // 005EF9F1 lea eax, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EF9F5 add esi, 0x7C8
    Push(c, c.eax);  // 005EF9FB push eax
    c.ecx = c.esi;  // 005EF9FC mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EF9FE mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EFA07);  // 005EFA02 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EFA07 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EFA0E jnz 0x005EFA31
        c.ecx = R32(0x922EC0u);  // 005EFA10 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EFA16 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EFA1A push edx
        c.eax = c.esp + 0x14u;  // 005EFA1B lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EFA1F mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EFA23 push eax
        c.ecx = c.esi;  // 005EFA24 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EFA26 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005EFA2F);  // 005EFA2A call 0x004608A0
        c.eax = R32(c.eax);  // 005EFA2F mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EFA31 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EFA37 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EFA3A mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EFA40 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EFA45 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EFA49 push edx
    c.eax = c.esp + 0x18u;  // 005EFA4A lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFA4E push eax
    c.ecx = c.ecx + 0x274u;  // 005EFA4F add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EFA55 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EFA59 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFA62);  // 005EFA5D call 0x004642B0
    c.ecx = c.eax;  // 005EFA62 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFA69);  // 005EFA64 call 0x00461230
    c.ecx = c.eax;  // 005EFA69 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFA70);  // 005EFA6B call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EFA70 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EFA75 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFA79 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFA7A mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFA80 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFA84 push edx
    c.ecx = c.ecx + 0x274u;  // 005EFA85 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EFA8B mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EFA8F mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFA98);  // 005EFA93 call 0x004642B0
    c.ecx = c.eax;  // 005EFA98 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFA9F);  // 005EFA9A call 0x00461230
    c.ecx = c.eax;  // 005EFA9F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFAA6);  // 005EFAA1 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005EFAA6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFAAA push eax
    c.ecx = c.esp + 0x14u;  // 005EFAAB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EFAAF push ecx
    c.ecx = R32(0x921EBCu);  // 005EFAB0 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EFAB6 add ecx, 0x744
    W32(c.esp + 0x20u, 0x7D7DA3DFu);  // 005EFABC mov dword ptr [esp+0x20], 0x7D7DA3DF
    W32(c.esp + 0x18u, c.edi);  // 005EFAC4 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EFACD);  // 005EFAC8 call 0x00464380
    c.ecx = c.eax;  // 005EFACD mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EFAD4);  // 005EFACF call 0x004612F0
    c.esi = c.eax;  // 005EFAD4 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EFAD9 jnbe 0x005EFAE5
        Push(c, 0x4u);  // 005EFADB push 0x04
        Push(c, c.ebp);  // 005EFADD push ebp
        c.ecx = c.esi;  // 005EFADE mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EFAE5);  // 005EFAE0 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EFAE5 mov esi, [esi]
    c.edx = R32(0x8C962Cu);  // 005EFAE7 mov edx, [0x008C962C]
    W32(c.esi, c.edx);  // 005EFAED mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EFAEF mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EFAF5 push 0x808BA8
    c.eax = c.esp + 0x1Cu;  // 005EFAFA lea eax, [esp+0x1C]
    c.esi = 0x716C1767u;  // 005EFAFE mov esi, 0x716C1767
    Push(c, c.eax);  // 005EFB03 push eax
    c.ecx = c.ecx + 0x238u;  // 005EFB04 add ecx, 0x238
    W32(c.esp + 0x20u, c.esi);  // 005EFB0A mov [esp+0x20], esi
    CallAt(c, 0x00461120, 0x005EFB13);  // 005EFB0E call 0x00461120
    c.ecx = c.eax;  // 005EFB13 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFB1A);  // 005EFB15 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EFB1A push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005EFB1F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFB23 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFB24 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFB2A lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFB2E push edx
    c.ecx = c.ecx + 0x814u;  // 005EFB2F add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EFB35 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 005EFB39 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005EFB42);  // 005EFB3D call 0x004642B0
    c.ecx = c.eax;  // 005EFB42 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFB49);  // 005EFB44 call 0x00461230
    c.ecx = c.eax;  // 005EFB49 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFB50);  // 005EFB4B call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EFB50 push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EFB55 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EFB59 push eax
    c.ecx = c.esp + 0x18u;  // 005EFB5A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EFB5E push ecx
    c.ecx = R32(0x921EBCu);  // 005EFB5F mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005EFB65 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EFB6B mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005EFB6F mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005EFB78);  // 005EFB73 call 0x004642B0
    c.ecx = c.eax;  // 005EFB78 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFB7F);  // 005EFB7A call 0x00461230
    c.ecx = c.eax;  // 005EFB7F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFB86);  // 005EFB81 call 0x0011DD20
    c.edi = R32(0x921EBCu);  // 005EFB86 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFB8C lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFB90 push edx
    c.eax = c.esp + 0x14u;  // 005EFB91 lea eax, [esp+0x14]
    c.edi = c.edi + 0x7C8u;  // 005EFB95 add edi, 0x7C8
    Push(c, c.eax);  // 005EFB9B push eax
    c.ecx = c.edi;  // 005EFB9C mov ecx, edi
    W32(c.esp + 0x20u, c.esi);  // 005EFB9E mov [esp+0x20], esi
    CallAt(c, 0x0045E6D0, 0x005EFBA7);  // 005EFBA2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EFBA7 mov eax, [esp+0x10]
    if (c.eax == R32(c.edi + 0x8u)) {  // 005EFBAE jnz 0x005EFBD1
        c.ecx = R32(0x922EC0u);  // 005EFBB0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EFBB6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EFBBA push edx
        c.eax = c.esp + 0x14u;  // 005EFBBB lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EFBBF mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EFBC3 push eax
        c.ecx = c.edi;  // 005EFBC4 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 005EFBC6 mov [esp+0x20], esi
        CallAt(c, 0x004608A0, 0x005EFBCF);  // 005EFBCA call 0x004608A0
        c.eax = R32(c.eax);  // 005EFBCF mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EFBD1 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EFBD7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EFBDA mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EFBE0 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EFBE5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EFBE9 push edx
    c.eax = c.esp + 0x18u;  // 005EFBEA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFBEE push eax
    c.ecx = c.ecx + 0x274u;  // 005EFBEF add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EFBF5 mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 005EFBF9 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005EFC02);  // 005EFBFD call 0x004642B0
    c.ecx = c.eax;  // 005EFC02 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFC09);  // 005EFC04 call 0x00461230
    c.ecx = c.eax;  // 005EFC09 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFC10);  // 005EFC0B call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EFC10 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EFC15 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFC19 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFC1A mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFC20 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFC24 push edx
    c.ecx = c.ecx + 0x274u;  // 005EFC25 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EFC2B mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005EFC2F mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005EFC38);  // 005EFC33 call 0x004642B0
    c.ecx = c.eax;  // 005EFC38 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFC3F);  // 005EFC3A call 0x00461230
    c.ecx = c.eax;  // 005EFC3F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFC46);  // 005EFC41 call 0x0011DD20
    c.ecx = R32(0x921EBCu);  // 005EFC46 mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EFC4C push 0x808BA8
    c.eax = c.esp + 0x1Cu;  // 005EFC51 lea eax, [esp+0x1C]
    c.edi = 0x6EFAC678u;  // 005EFC55 mov edi, 0x6EFAC678
    Push(c, c.eax);  // 005EFC5A push eax
    c.ecx = c.ecx + 0x238u;  // 005EFC5B add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 005EFC61 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x005EFC6A);  // 005EFC65 call 0x00461120
    c.ecx = c.eax;  // 005EFC6A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFC71);  // 005EFC6C call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EFC71 push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005EFC76 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFC7A push ecx
    c.ecx = R32(0x921EBCu);  // 005EFC7B mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFC81 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFC85 push edx
    c.ecx = c.ecx + 0x814u;  // 005EFC86 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EFC8C mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EFC90 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFC99);  // 005EFC94 call 0x004642B0
    c.ecx = c.eax;  // 005EFC99 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFCA0);  // 005EFC9B call 0x00461230
    c.ecx = c.eax;  // 005EFCA0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFCA7);  // 005EFCA2 call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EFCA7 push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EFCAC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EFCB0 push eax
    c.ecx = c.esp + 0x18u;  // 005EFCB1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EFCB5 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFCB6 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005EFCBC add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EFCC2 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EFCC6 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFCCF);  // 005EFCCA call 0x004642B0
    c.ecx = c.eax;  // 005EFCCF mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFCD6);  // 005EFCD1 call 0x00461230
    c.ecx = c.eax;  // 005EFCD6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFCDD);  // 005EFCD8 call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EFCDD mov esi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFCE3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFCE7 push edx
    c.eax = c.esp + 0x14u;  // 005EFCE8 lea eax, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EFCEC add esi, 0x7C8
    Push(c, c.eax);  // 005EFCF2 push eax
    c.ecx = c.esi;  // 005EFCF3 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EFCF5 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EFCFE);  // 005EFCF9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EFCFE mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EFD05 jnz 0x005EFD28
        c.ecx = R32(0x922EC0u);  // 005EFD07 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EFD0D lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EFD11 push edx
        c.eax = c.esp + 0x14u;  // 005EFD12 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EFD16 mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EFD1A push eax
        c.ecx = c.esi;  // 005EFD1B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EFD1D mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005EFD26);  // 005EFD21 call 0x004608A0
        c.eax = R32(c.eax);  // 005EFD26 mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EFD28 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EFD2E mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EFD31 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EFD37 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EFD3C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EFD40 push edx
    c.eax = c.esp + 0x18u;  // 005EFD41 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFD45 push eax
    c.ecx = c.ecx + 0x274u;  // 005EFD46 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EFD4C mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EFD50 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFD59);  // 005EFD54 call 0x004642B0
    c.ecx = c.eax;  // 005EFD59 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFD60);  // 005EFD5B call 0x00461230
    c.ecx = c.eax;  // 005EFD60 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFD67);  // 005EFD62 call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EFD67 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EFD6C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFD70 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFD71 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFD77 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFD7B push edx
    c.ecx = c.ecx + 0x274u;  // 005EFD7C add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EFD82 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EFD86 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFD8F);  // 005EFD8A call 0x004642B0
    c.ecx = c.eax;  // 005EFD8F mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFD96);  // 005EFD91 call 0x00461230
    c.ecx = c.eax;  // 005EFD96 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFD9D);  // 005EFD98 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005EFD9D lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFDA1 push eax
    c.ecx = c.esp + 0x14u;  // 005EFDA2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EFDA6 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFDA7 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x744u;  // 005EFDAD add ecx, 0x744
    W32(c.esp + 0x20u, 0x9293F409u);  // 005EFDB3 mov dword ptr [esp+0x20], 0x9293F409
    W32(c.esp + 0x18u, c.edi);  // 005EFDBB mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x005EFDC4);  // 005EFDBF call 0x00464380
    c.ecx = c.eax;  // 005EFDC4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005EFDCB);  // 005EFDC6 call 0x004612F0
    c.esi = c.eax;  // 005EFDCB mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 005EFDD0 jnbe 0x005EFDDC
        Push(c, 0x4u);  // 005EFDD2 push 0x04
        Push(c, c.ebp);  // 005EFDD4 push ebp
        c.ecx = c.esi;  // 005EFDD5 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005EFDDC);  // 005EFDD7 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005EFDDC mov esi, [esi]
    c.edx = R32(0x8C9638u);  // 005EFDDE mov edx, [0x008C9638]
    W32(c.esi, c.edx);  // 005EFDE4 mov [esi], edx
    c.ecx = R32(0x921EBCu);  // 005EFDE6 mov ecx, [0x00921EBC]
    Push(c, 0x808BA8u);  // 005EFDEC push 0x808BA8
    c.eax = c.esp + 0x1Cu;  // 005EFDF1 lea eax, [esp+0x1C]
    c.edi = 0x68892678u;  // 005EFDF5 mov edi, 0x68892678
    Push(c, c.eax);  // 005EFDFA push eax
    c.ecx = c.ecx + 0x238u;  // 005EFDFB add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 005EFE01 mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x005EFE0A);  // 005EFE05 call 0x00461120
    c.ecx = c.eax;  // 005EFE0A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFE11);  // 005EFE0C call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005EFE11 push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 005EFE16 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFE1A push ecx
    c.ecx = R32(0x921EBCu);  // 005EFE1B mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFE21 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFE25 push edx
    c.ecx = c.ecx + 0x814u;  // 005EFE26 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebx);  // 005EFE2C mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EFE30 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFE39);  // 005EFE34 call 0x004642B0
    c.ecx = c.eax;  // 005EFE39 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFE40);  // 005EFE3B call 0x00461230
    c.ecx = c.eax;  // 005EFE40 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFE47);  // 005EFE42 call 0x0011DD20
    Push(c, 0x80CFE4u);  // 005EFE47 push 0x80CFE4
    c.eax = c.esp + 0x1Cu;  // 005EFE4C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EFE50 push eax
    c.ecx = c.esp + 0x18u;  // 005EFE51 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EFE55 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFE56 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005EFE5C add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005EFE62 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EFE66 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFE6F);  // 005EFE6A call 0x004642B0
    c.ecx = c.eax;  // 005EFE6F mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFE76);  // 005EFE71 call 0x00461230
    c.ecx = c.eax;  // 005EFE76 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFE7D);  // 005EFE78 call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005EFE7D mov esi, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFE83 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFE87 push edx
    c.eax = c.esp + 0x14u;  // 005EFE88 lea eax, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 005EFE8C add esi, 0x7C8
    Push(c, c.eax);  // 005EFE92 push eax
    c.ecx = c.esi;  // 005EFE93 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 005EFE95 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x005EFE9E);  // 005EFE99 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 005EFE9E mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EFEA5 jnz 0x005EFEC8
        c.ecx = R32(0x922EC0u);  // 005EFEA7 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005EFEAD lea edx, [esp+0x18]
        Push(c, c.edx);  // 005EFEB1 push edx
        c.eax = c.esp + 0x14u;  // 005EFEB2 lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005EFEB6 mov [esp+0x20], ecx
        Push(c, c.eax);  // 005EFEBA push eax
        c.ecx = c.esi;  // 005EFEBB mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EFEBD mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005EFEC6);  // 005EFEC1 call 0x004608A0
        c.eax = R32(c.eax);  // 005EFEC6 mov eax, [eax]
    }
    c.ecx = R32(0x8C9704u);  // 005EFEC8 mov ecx, [0x008C9704]
    W32(c.eax + 0xCu, c.ecx);  // 005EFECE mov [eax+0x0C], ecx
    c.ecx = R32(0x921EBCu);  // 005EFED1 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005EFED7 push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 005EFEDC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005EFEE0 push edx
    c.eax = c.esp + 0x18u;  // 005EFEE1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005EFEE5 push eax
    c.ecx = c.ecx + 0x274u;  // 005EFEE6 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebx);  // 005EFEEC mov [esp+0x24], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 005EFEF0 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFEF9);  // 005EFEF4 call 0x004642B0
    c.ecx = c.eax;  // 005EFEF9 mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFF00);  // 005EFEFB call 0x00461230
    c.ecx = c.eax;  // 005EFF00 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFF07);  // 005EFF02 call 0x0011DD20
    Push(c, 0x7F8584u);  // 005EFF07 push 0x7F8584
    c.ecx = c.esp + 0x1Cu;  // 005EFF0C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005EFF10 push ecx
    c.ecx = R32(0x921EBCu);  // 005EFF11 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x18u;  // 005EFF17 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005EFF1B push edx
    c.ecx = c.ecx + 0x274u;  // 005EFF1C add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005EFF22 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 005EFF26 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x005EFF2F);  // 005EFF2A call 0x004642B0
    c.ecx = c.eax;  // 005EFF2F mov ecx, eax
    CallAt(c, 0x00461230, 0x005EFF36);  // 005EFF31 call 0x00461230
    c.ecx = c.eax;  // 005EFF36 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005EFF3D);  // 005EFF38 call 0x0011DD20
    c.edi = Pop(c);  // 005EFF3D pop edi
    c.esi = Pop(c);  // 005EFF3E pop esi
    c.ebp = Pop(c);  // 005EFF3F pop ebp
    c.ebx = Pop(c);  // 005EFF40 pop ebx
    c.esp = c.esp + 0x10u;  // 005EFF41 add esp, 0x10
    return Ret(c);  // 005EFF44 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005E1ED0) { decomp::BroLvl_gela_GetFunctionByHash(ctx); }
DECOMP_FUNC(005E39B0) { decomp::BroLvl_gela_ScrEnt_GetTarget_GetOrigin(ctx); }
DECOMP_FUNC(005E3B3D) { decomp::BroLvl_gela_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(005EEF70) { decomp::BroLvl_gela_SetupDrones(ctx); }
