// script / OMAHEACH mission section, agent 1 round 71: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaha_beach_LookupThreadInfoByHash (006BE6E0): a piece of BroLvl_omaha_beach_DebugMortars (+0x730); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_omaha_beach_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 006BE6E0 mov eax, [esp+0x04]
    if (c.eax > 0x81047339u) goto loc_006BF634;  // 006BE6E9 jnbe 0x006BF634
    if (c.eax == 0x81047339u) goto loc_006BEA57;  // 006BE6EF jz 0x006BEA57
    if (c.eax > 0x32222D6Eu) goto loc_006BF03F;  // 006BE6FA jnbe 0x006BF03F
    if (c.eax == 0x32222D6Eu) goto loc_006BE807;  // 006BE700 jz 0x006BE807
    if (c.eax > 0x185CAC5Bu) goto loc_006BECFA;  // 006BE70B jnbe 0x006BECFA
    if (c.eax == 0x185CAC5Bu) goto loc_006BE807;  // 006BE711 jz 0x006BE807
    if (c.eax > 0x881AAD6u) goto loc_006BEA07;  // 006BE71C jnbe 0x006BEA07
    if (c.eax == 0x881AAD6u) goto loc_006BE807;  // 006BE722 jz 0x006BE807
    if (c.eax > 0x3375C37u) goto loc_006BE8F1;  // 006BE72D jnbe 0x006BE8F1
    if (c.eax == 0x3375C37u) goto loc_006BE807;  // 006BE733 jz 0x006BE807
    if (c.eax > 0x38B194u) goto loc_006BE840;  // 006BE73E jnbe 0x006BE840
    if (c.eax == 0x38B194u) goto loc_006BEF72;  // 006BE744 jz 0x006BEF72
    if (c.eax > 0x325B53u) goto loc_006BE7EA;  // 006BE74F jnbe 0x006BE7EA
    if (c.eax == 0x325B53u) goto loc_006BE774;  // 006BE755 jz 0x006BE774
    if (c.eax == 0x1B227u) goto loc_006BF471;  // 006BE75C jz 0x006BF471
    if (c.eax == 0x1CD93u) goto loc_006BE7B1;  // 006BE767 jz 0x006BE7B1
    ua = c.eax; ub = 0x30B1C2u;  // 006BE769 cmp eax, 0x30B1C2
loc_006BE76E:
    if (ua != ub) goto loc_006BE83F;  // 006BE76E jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BE774:
    c.eax = R32(c.esp + 0x8u);  // 006BE774 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE77A jz 0x006BE782
        W32(c.eax, 0x0u);  // 006BE77C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE782 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE788 jz 0x006BE790
        W32(c.eax, 0x45CFD0u);  // 006BE78A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE790 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE796 jz 0x006BE79E
        W32(c.eax, 0x0u);  // 006BE798 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE79E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE7A4 jz 0x006BE83F
    W32(c.eax, 0x45E330u);  // 006BE7AA mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006BE7B0 ret
loc_006BE7B1:
    c.eax = R32(c.esp + 0x8u);  // 006BE7B1 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE7B7 jz 0x006BE7BF
        W32(c.eax, 0x0u);  // 006BE7B9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE7BF mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE7C5 jz 0x006BE7CD
        W32(c.eax, 0x45D030u);  // 006BE7C7 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE7CD mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE7D3 jz 0x006BE7DB
        W32(c.eax, 0x0u);  // 006BE7D5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE7DB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE7E1 jz 0x006BE83F
    W32(c.eax, 0x45E330u);  // 006BE7E3 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006BE7E9 ret
loc_006BE7EA:
    if (c.eax == 0x32BC4Bu) goto loc_006BEB5E;  // 006BE7EF jz 0x006BEB5E
    if (c.eax == 0x339844u) goto loc_006BEBB1;  // 006BE7FA jz 0x006BEBB1
    ua = c.eax; ub = 0x382B25u;  // 006BE800 cmp eax, 0x382B25
loc_006BE805:
    if (ua != ub) goto loc_006BE83F;  // 006BE805 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BE807:
    c.eax = R32(c.esp + 0x8u);  // 006BE807 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE80D jz 0x006BE815
        W32(c.eax, 0x11DA60u);  // 006BE80F mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE815 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE81B jz 0x006BE823
        W32(c.eax, 0x458F30u);  // 006BE81D mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE823 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE829 jz 0x006BE831
        W32(c.eax, 0x11DA70u);  // 006BE82B mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE831 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE837 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BE839 mov dword ptr [eax], 0x458EC0
loc_006BE83F:
    return Ret(c);  // 006BE83F ret
loc_006BE840:
    if (c.eax > 0x26E8E55u) goto loc_006BE8DC;  // 006BE845 jnbe 0x006BE8DC
    if (c.eax == 0x26E8E55u) goto loc_006BE807;  // 006BE84B jz 0x006BE807
    if (c.eax == 0x398AE8u) goto loc_006BE89F;  // 006BE852 jz 0x006BE89F
    if (c.eax == 0x11452C7u) goto loc_006BEBB1;  // 006BE859 jz 0x006BEBB1
    ua = c.eax; ub = 0x1757A0Eu;  // 006BE85F cmp eax, 0x1757A0E
loc_006BE864:
    if (ua != ub) goto loc_006BE83F;  // 006BE864 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BE866:
    c.eax = R32(c.esp + 0x8u);  // 006BE866 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE86C jz 0x006BE874
        W32(c.eax, 0x11DA40u);  // 006BE86E mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE874 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE87A jz 0x006BE882
        W32(c.eax, 0x458ED0u);  // 006BE87C mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE882 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE888 jz 0x006BE890
        W32(c.eax, 0x11DA90u);  // 006BE88A mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE890 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE896 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BE898 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BE89E ret
loc_006BE89F:
    c.eax = R32(c.esp + 0x8u);  // 006BE89F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE8A5 jz 0x006BE8AD
        W32(c.eax, 0x0u);  // 006BE8A7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE8AD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE8B3 jz 0x006BE8BB
        W32(c.eax, 0x458F30u);  // 006BE8B5 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE8BB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE8C1 jz 0x006BE8C9
        W32(c.eax, 0x0u);  // 006BE8C3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE8C9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE8CF jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BE8D5 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BE8DB ret
loc_006BE8DC:
    if (c.eax == 0x2D62A20u) goto loc_006BE807;  // 006BE8E1 jz 0x006BE807
    ua = c.eax; ub = 0x2F1DFC6u;  // 006BE8E7 cmp eax, 0x2F1DFC6
    goto loc_006BE805;  // 006BE8EC jmp 0x006BE805
loc_006BE8F1:
    if (c.eax > 0x62BEA65u) goto loc_006BE9C5;  // 006BE8F6 jnbe 0x006BE9C5
    if (c.eax == 0x62BEA65u) goto loc_006BEA57;  // 006BE8FC jz 0x006BEA57
    if (c.eax > 0x5A82FEDu) goto loc_006BE9A5;  // 006BE907 jnbe 0x006BE9A5
    if (c.eax == 0x5A82FEDu) goto loc_006BE807;  // 006BE90D jz 0x006BE807
    if (c.eax == 0x5374CC6u) goto loc_006BE968;  // 006BE918 jz 0x006BE968
    if (c.eax != 0x53FE992u) {  // 006BE91F jz 0x006BE92B
    ua = c.eax; ub = 0x5903940u;  // 006BE921 cmp eax, 0x5903940
        goto loc_006BE805;  // 006BE926 jmp 0x006BE805
    }
    c.eax = R32(c.esp + 0x8u);  // 006BE92B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE931 jz 0x006BE939
        W32(c.eax, 0x0u);  // 006BE933 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE939 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE93F jz 0x006BE947
        W32(c.eax, 0x45E600u);  // 006BE941 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE947 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE94D jz 0x006BE955
        W32(c.eax, 0x0u);  // 006BE94F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE955 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE95B jz 0x006BE83F
    W32(c.eax, 0x45E660u);  // 006BE961 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 006BE967 ret
loc_006BE968:
    c.eax = R32(c.esp + 0x8u);  // 006BE968 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BE96E jz 0x006BE976
        W32(c.eax, 0x0u);  // 006BE970 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BE976 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BE97C jz 0x006BE984
        W32(c.eax, 0x458F30u);  // 006BE97E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BE984 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BE98A jz 0x006BE992
        W32(c.eax, 0x0u);  // 006BE98C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BE992 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BE998 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BE99E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BE9A4 ret
loc_006BE9A5:
    if (c.eax == 0x5C4CEB7u) goto loc_006BE774;  // 006BE9AA jz 0x006BE774
    if (c.eax == 0x5D2529Au) goto loc_006BEA57;  // 006BE9B5 jz 0x006BEA57
    ua = c.eax; ub = 0x605894Eu;  // 006BE9BB cmp eax, 0x605894E
    goto loc_006BE76E;  // 006BE9C0 jmp 0x006BE76E
loc_006BE9C5:
    if (c.eax <= 0x718B2C3u) {  // 006BE9CA jnbe 0x006BE9F2
        if (c.eax == 0x718B2C3u) goto loc_006BEBB1;  // 006BE9CC jz 0x006BEBB1
        if (c.eax == 0x6F63273u) goto loc_006BE807;  // 006BE9D7 jz 0x006BE807
        if (c.eax == 0x70009E5u) goto loc_006BE866;  // 006BE9E2 jz 0x006BE866
    ua = c.eax; ub = 0x70B8A34u;  // 006BE9E8 cmp eax, 0x70B8A34
        goto loc_006BE805;  // 006BE9ED jmp 0x006BE805
    }
    if (c.eax == 0x7355C08u) goto loc_006BE866;  // 006BE9F7 jz 0x006BE866
    ua = c.eax; ub = 0x86550BEu;  // 006BE9FD cmp eax, 0x86550BE
    goto loc_006BE805;  // 006BEA02 jmp 0x006BE805
loc_006BEA07:
    if (c.eax > 0xFEDDBEAu) goto loc_006BEBEE;  // 006BEA0C jnbe 0x006BEBEE
    if (c.eax == 0xFEDDBEAu) goto loc_006BE807;  // 006BEA12 jz 0x006BE807
    if (c.eax > 0xCCEE5C1u) goto loc_006BEB2F;  // 006BEA1D jnbe 0x006BEB2F
    if (c.eax == 0xCCEE5C1u) goto loc_006BEAF2;  // 006BEA23 jz 0x006BEAF2
    if (c.eax > 0xBC3EFC4u) goto loc_006BEAD1;  // 006BEA2E jnbe 0x006BEAD1
    if (c.eax == 0xBC3EFC4u) goto loc_006BE807;  // 006BEA34 jz 0x006BE807
    if (c.eax == 0x95A5675u) goto loc_006BEA94;  // 006BEA3F jz 0x006BEA94
    if (c.eax == 0xAA8C328u) goto loc_006BEBB1;  // 006BEA46 jz 0x006BEBB1
    ua = c.eax; ub = 0xAEDCB08u;  // 006BEA4C cmp eax, 0xAEDCB08
loc_006BEA51:
    if (ua != ub) goto loc_006BE83F;  // 006BEA51 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BEA57:
    c.eax = R32(c.esp + 0x8u);  // 006BEA57 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEA5D jz 0x006BEA65
        W32(c.eax, 0x11EFC0u);  // 006BEA5F mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEA65 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEA6B jz 0x006BEA73
        W32(c.eax, 0x458E70u);  // 006BEA6D mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEA73 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEA79 jz 0x006BEA81
        W32(c.eax, 0x11DAC0u);  // 006BEA7B mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEA81 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEA87 jz 0x006BE83F
    W32(c.eax, 0x45BC10u);  // 006BEA8D mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 006BEA93 ret
loc_006BEA94:
    c.eax = R32(c.esp + 0x8u);  // 006BEA94 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEA9A jz 0x006BEAA2
        W32(c.eax, 0x0u);  // 006BEA9C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEAA2 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEAA8 jz 0x006BEAB0
        W32(c.eax, 0x458F30u);  // 006BEAAA mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEAB0 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEAB6 jz 0x006BEABE
        W32(c.eax, 0x0u);  // 006BEAB8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEABE mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEAC4 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BEACA mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BEAD0 ret
loc_006BEAD1:
    if (c.eax == 0xBFD0E20u) goto loc_006BE807;  // 006BEAD6 jz 0x006BE807
    if (c.eax == 0xC4D3FA0u) goto loc_006BEA57;  // 006BEAE1 jz 0x006BEA57
    ua = c.eax; ub = 0xCA29C7Fu;  // 006BEAE7 cmp eax, 0xCA29C7F
loc_006BEAEC:
    if (ua != ub) goto loc_006BE83F;  // 006BEAEC jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BEAF2:
    c.eax = R32(c.esp + 0x8u);  // 006BEAF2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEAF8 jz 0x006BEB00
        W32(c.eax, 0x0u);  // 006BEAFA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEB00 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEB06 jz 0x006BEB0E
        W32(c.eax, 0x458F30u);  // 006BEB08 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEB0E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEB14 jz 0x006BEB1C
        W32(c.eax, 0x0u);  // 006BEB16 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEB1C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEB22 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BEB28 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BEB2E ret
loc_006BEB2F:
    if (c.eax > 0xE625B35u) goto loc_006BEB9B;  // 006BEB34 jnbe 0x006BEB9B
    if (c.eax == 0xE625B35u) goto loc_006BE807;  // 006BEB36 jz 0x006BE807
    if (c.eax == 0xD60FB3Du) goto loc_006BEB5E;  // 006BEB41 jz 0x006BEB5E
    if (c.eax == 0xE22C955u) goto loc_006BE807;  // 006BEB48 jz 0x006BE807
    ua = c.eax; ub = 0xE297820u;  // 006BEB4E cmp eax, 0xE297820
    goto loc_006BE805;  // 006BEB53 jmp 0x006BE805
loc_006BEB58:
    if (ua != ub) goto loc_006BE83F;  // 006BEB58 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BEB5E:
    c.eax = R32(c.esp + 0x8u);  // 006BEB5E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEB64 jz 0x006BEB6C
        W32(c.eax, 0x0u);  // 006BEB66 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEB6C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEB72 jz 0x006BEB7A
        W32(c.eax, 0x458F30u);  // 006BEB74 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEB7A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEB80 jz 0x006BEB88
        W32(c.eax, 0x0u);  // 006BEB82 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEB88 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEB8E jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BEB94 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BEB9A ret
loc_006BEB9B:
    if (c.eax == 0xF865995u) goto loc_006BE807;  // 006BEBA0 jz 0x006BE807
    ua = c.eax; ub = 0xFC14A52u;  // 006BEBA6 cmp eax, 0xFC14A52
loc_006BEBAB:
    if (ua != ub) goto loc_006BE83F;  // 006BEBAB jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BEBB1:
    c.eax = R32(c.esp + 0x8u);  // 006BEBB1 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEBB7 jz 0x006BEBBF
        W32(c.eax, 0x0u);  // 006BEBB9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEBBF mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEBC5 jz 0x006BEBCD
        W32(c.eax, 0x458E20u);  // 006BEBC7 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEBCD mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEBD3 jz 0x006BEBDB
        W32(c.eax, 0x0u);  // 006BEBD5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEBDB mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEBE1 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BEBE7 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BEBED ret
loc_006BEBEE:
    if (c.eax <= 0x1666E7CFu) {  // 006BEBF3 jnbe 0x006BEC7A
        if (c.eax == 0x1666E7CFu) goto loc_006BE866;  // 006BEBF9 jz 0x006BE866
        if (c.eax <= 0x147BEB00u) {  // 006BEC04 jnbe 0x006BEC65
            if (c.eax == 0x147BEB00u) goto loc_006BE807;  // 006BEC06 jz 0x006BE807
            if (c.eax != 0x12993A44u) {  // 006BEC11 jz 0x006BEC28
                if (c.eax == 0x14264808u) goto loc_006BE866;  // 006BEC18 jz 0x006BE866
    ua = c.eax; ub = 0x142A3D9Eu;  // 006BEC1E cmp eax, 0x142A3D9E
                goto loc_006BEA51;  // 006BEC23 jmp 0x006BEA51
            }
            c.eax = R32(c.esp + 0x8u);  // 006BEC28 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 006BEC2E jz 0x006BEC36
                W32(c.eax, 0x0u);  // 006BEC30 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 006BEC36 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 006BEC3C jz 0x006BEC44
                W32(c.eax, 0x45BC20u);  // 006BEC3E mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 006BEC44 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 006BEC4A jz 0x006BEC52
                W32(c.eax, 0x0u);  // 006BEC4C mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 006BEC52 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006BE83F;  // 006BEC58 jz 0x006BE83F
            W32(c.eax, 0x45BC80u);  // 006BEC5E mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 006BEC64 ret
        }
        if (c.eax == 0x14B95ADAu) goto loc_006BEBB1;  // 006BEC6A jz 0x006BEBB1
    ua = c.eax; ub = 0x16246D58u;  // 006BEC70 cmp eax, 0x16246D58
        goto loc_006BE805;  // 006BEC75 jmp 0x006BE805
    }
    if (c.eax <= 0x1751689Cu) {  // 006BEC7F jnbe 0x006BECA7
        if (c.eax == 0x1751689Cu) goto loc_006BE807;  // 006BEC81 jz 0x006BE807
        if (c.eax == 0x166FE566u) goto loc_006BE866;  // 006BEC8C jz 0x006BE866
        if (c.eax == 0x16E6CF7Eu) goto loc_006BEA57;  // 006BEC97 jz 0x006BEA57
    ua = c.eax; ub = 0x17138232u;  // 006BEC9D cmp eax, 0x17138232
        goto loc_006BEA51;  // 006BECA2 jmp 0x006BEA51
    }
    if (c.eax == 0x175567A8u) goto loc_006BEAF2;  // 006BECAC jz 0x006BEAF2
    if (c.eax != 0x1791F035u) goto loc_006BE83F;  // 006BECB7 jnz 0x006BE83F
    c.eax = R32(c.esp + 0x8u);  // 006BECBD mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BECC3 jz 0x006BECCB
        W32(c.eax, 0x0u);  // 006BECC5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BECCB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BECD1 jz 0x006BECD9
        W32(c.eax, 0x45E150u);  // 006BECD3 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 006BECD9 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BECDF jz 0x006BECE7
        W32(c.eax, 0x0u);  // 006BECE1 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BECE7 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BECED jz 0x006BE83F
    W32(c.eax, 0x45E330u);  // 006BECF3 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006BECF9 ret
loc_006BECFA:
    if (c.eax <= 0x230139DEu) {  // 006BECFF jnbe 0x006BEE49
        if (c.eax == 0x230139DEu) goto loc_006BEF72;  // 006BED05 jz 0x006BEF72
        if (c.eax <= 0x1EA97196u) {  // 006BED10 jnbe 0x006BEDB8
            if (c.eax == 0x1EA97196u) goto loc_006BEBB1;  // 006BED16 jz 0x006BEBB1
            if (c.eax <= 0x1B231515u) {  // 006BED21 jnbe 0x006BED76
                if (c.eax == 0x1B231515u) goto loc_006BEA57;  // 006BED23 jz 0x006BEA57
                if (c.eax <= 0x19738AF8u) {  // 006BED2E jnbe 0x006BED56
                    if (c.eax == 0x19738AF8u) goto loc_006BEBB1;  // 006BED30 jz 0x006BEBB1
                    if (c.eax == 0x185DADCAu) goto loc_006BEBB1;  // 006BED3B jz 0x006BEBB1
                    if (c.eax == 0x18B0887Bu) goto loc_006BEBB1;  // 006BED46 jz 0x006BEBB1
    ua = c.eax; ub = 0x18CD6AF8u;  // 006BED4C cmp eax, 0x18CD6AF8
                    goto loc_006BE805;  // 006BED51 jmp 0x006BE805
                }
                if (c.eax == 0x19A3D654u) goto loc_006BEBB1;  // 006BED5B jz 0x006BEBB1
                if (c.eax == 0x1A7E7545u) goto loc_006BEA57;  // 006BED66 jz 0x006BEA57
    ua = c.eax; ub = 0x1AA720D8u;  // 006BED6C cmp eax, 0x1AA720D8
                goto loc_006BE805;  // 006BED71 jmp 0x006BE805
            }
            if (c.eax <= 0x1DE0C645u) {  // 006BED7B jnbe 0x006BEDA3
                if (c.eax == 0x1DE0C645u) goto loc_006BEAF2;  // 006BED7D jz 0x006BEAF2
                if (c.eax == 0x1CC418A4u) goto loc_006BEA57;  // 006BED88 jz 0x006BEA57
                if (c.eax == 0x1CC76848u) goto loc_006BEA57;  // 006BED93 jz 0x006BEA57
    ua = c.eax; ub = 0x1CCAAAF3u;  // 006BED99 cmp eax, 0x1CCAAAF3
                goto loc_006BE805;  // 006BED9E jmp 0x006BE805
            }
            if (c.eax == 0x1E0D2E88u) goto loc_006BEA57;  // 006BEDA8 jz 0x006BEA57
    ua = c.eax; ub = 0x1E46F957u;  // 006BEDAE cmp eax, 0x1E46F957
            goto loc_006BEBAB;  // 006BEDB3 jmp 0x006BEBAB
        }
        if (c.eax <= 0x22282CA0u) {  // 006BEDBD jnbe 0x006BEE07
            if (c.eax == 0x22282CA0u) goto loc_006BEA57;  // 006BEDBF jz 0x006BEA57
            if (c.eax <= 0x210B183Cu) {  // 006BEDCA jnbe 0x006BEDF2
                if (c.eax == 0x210B183Cu) goto loc_006BEA57;  // 006BEDCC jz 0x006BEA57
                if (c.eax == 0x1EE3F374u) goto loc_006BE807;  // 006BEDD7 jz 0x006BE807
                if (c.eax == 0x1FBF2135u) goto loc_006BEA57;  // 006BEDE2 jz 0x006BEA57
    ua = c.eax; ub = 0x20B11EFCu;  // 006BEDE8 cmp eax, 0x20B11EFC
                goto loc_006BE805;  // 006BEDED jmp 0x006BE805
            }
            if (c.eax == 0x217D7784u) goto loc_006BEBB1;  // 006BEDF7 jz 0x006BEBB1
    ua = c.eax; ub = 0x2181000Bu;  // 006BEDFD cmp eax, 0x2181000B
            goto loc_006BEAEC;  // 006BEE02 jmp 0x006BEAEC
        }
        if (c.eax <= 0x22950D34u) {  // 006BEE0C jnbe 0x006BEE34
            if (c.eax == 0x22950D34u) goto loc_006BEA57;  // 006BEE0E jz 0x006BEA57
            if (c.eax == 0x2263CE3Du) goto loc_006BE807;  // 006BEE19 jz 0x006BE807
            if (c.eax == 0x2266F963u) goto loc_006BE807;  // 006BEE24 jz 0x006BE807
    ua = c.eax; ub = 0x227464A0u;  // 006BEE2A cmp eax, 0x227464A0
            goto loc_006BE805;  // 006BEE2F jmp 0x006BE805
        }
        if (c.eax == 0x2297B461u) goto loc_006BE866;  // 006BEE39 jz 0x006BE866
    ua = c.eax; ub = 0x22CB4CDDu;  // 006BEE3F cmp eax, 0x22CB4CDD
        goto loc_006BEA51;  // 006BEE44 jmp 0x006BEA51
    }
    if (c.eax <= 0x2CD69A2Au) {  // 006BEE4E jnbe 0x006BEF33
        if (c.eax != 0x2CD69A2Au) {  // 006BEE54 jz 0x006BEEF6
            if (c.eax <= 0x27ED5A85u) {  // 006BEE5F jnbe 0x006BEEB4
                if (c.eax == 0x27ED5A85u) goto loc_006BE807;  // 006BEE61 jz 0x006BE807
                if (c.eax <= 0x25BF26C6u) {  // 006BEE6C jnbe 0x006BEE94
                    if (c.eax == 0x25BF26C6u) goto loc_006BE866;  // 006BEE6E jz 0x006BE866
                    if (c.eax == 0x236FC839u) goto loc_006BEB5E;  // 006BEE79 jz 0x006BEB5E
                    if (c.eax == 0x23FC6ED4u) goto loc_006BEB5E;  // 006BEE84 jz 0x006BEB5E
    ua = c.eax; ub = 0x257ACBA4u;  // 006BEE8A cmp eax, 0x257ACBA4
                    goto loc_006BE805;  // 006BEE8F jmp 0x006BE805
                }
                if (c.eax == 0x262B2A4Bu) goto loc_006BEBB1;  // 006BEE99 jz 0x006BEBB1
                if (c.eax == 0x2663B762u) goto loc_006BE807;  // 006BEEA4 jz 0x006BE807
    ua = c.eax; ub = 0x27CC2178u;  // 006BEEAA cmp eax, 0x27CC2178
                goto loc_006BEB58;  // 006BEEAF jmp 0x006BEB58
            }
            if (c.eax <= 0x28CE30A6u) {  // 006BEEB9 jnbe 0x006BEEE1
                if (c.eax == 0x28CE30A6u) goto loc_006BEA57;  // 006BEEBB jz 0x006BEA57
                if (c.eax == 0x27F6BBD8u) goto loc_006BE807;  // 006BEEC6 jz 0x006BE807
                if (c.eax == 0x2861269Au) goto loc_006BE807;  // 006BEED1 jz 0x006BE807
    ua = c.eax; ub = 0x28667A5Bu;  // 006BEED7 cmp eax, 0x28667A5B
                goto loc_006BEB58;  // 006BEEDC jmp 0x006BEB58
            }
            if (c.eax == 0x2A11980Eu) goto loc_006BEA57;  // 006BEEE6 jz 0x006BEA57
    ua = c.eax; ub = 0x2AFA5406u;  // 006BEEEC cmp eax, 0x2AFA5406
            goto loc_006BEAEC;  // 006BEEF1 jmp 0x006BEAEC
        }
        c.eax = R32(c.esp + 0x8u);  // 006BEEF6 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 006BEEFC jz 0x006BEF04
            W32(c.eax, 0x0u);  // 006BEEFE mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 006BEF04 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 006BEF0A jz 0x006BEF12
            W32(c.eax, 0x45E270u);  // 006BEF0C mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 006BEF12 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 006BEF18 jz 0x006BEF20
            W32(c.eax, 0x0u);  // 006BEF1A mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 006BEF20 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006BE83F;  // 006BEF26 jz 0x006BE83F
        W32(c.eax, 0x45E330u);  // 006BEF2C mov dword ptr [eax], 0x45E330
        return Ret(c);  // 006BEF32 ret
    }
    if (c.eax > 0x2EECEFB8u) goto loc_006BEFC4;  // 006BEF38 jnbe 0x006BEFC4
    if (c.eax == 0x2EECEFB8u) goto loc_006BEBB1;  // 006BEF3E jz 0x006BEBB1
    if (c.eax > 0x2DAE9972u) goto loc_006BEFAF;  // 006BEF49 jnbe 0x006BEFAF
    if (c.eax == 0x2DAE9972u) goto loc_006BEA57;  // 006BEF4B jz 0x006BEA57
    if (c.eax == 0x2CDBAAD4u) goto loc_006BEBB1;  // 006BEF56 jz 0x006BEBB1
    if (c.eax == 0x2D4A70B5u) goto loc_006BE866;  // 006BEF61 jz 0x006BE866
    ua = c.eax; ub = 0x2D7DB3F6u;  // 006BEF67 cmp eax, 0x2D7DB3F6
loc_006BEF6C:
    if (ua != ub) goto loc_006BE83F;  // 006BEF6C jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006BEF72:
    c.eax = R32(c.esp + 0x8u);  // 006BEF72 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BEF78 jz 0x006BEF80
        W32(c.eax, 0x0u);  // 006BEF7A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BEF80 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BEF86 jz 0x006BEF8E
        W32(c.eax, 0x458F30u);  // 006BEF88 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006BEF8E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BEF94 jz 0x006BEF9C
        W32(c.eax, 0x0u);  // 006BEF96 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BEF9C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BEFA2 jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006BEFA8 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006BEFAE ret
loc_006BEFAF:
    if (c.eax == 0x2DF5BA35u) goto loc_006BE807;  // 006BEFB4 jz 0x006BE807
    ua = c.eax; ub = 0x2EBDBC24u;  // 006BEFBA cmp eax, 0x2EBDBC24
    goto loc_006BE805;  // 006BEFBF jmp 0x006BE805
loc_006BEFC4:
    if (c.eax <= 0x2F68C7A5u) {  // 006BEFC9 jnbe 0x006BF02A
        if (c.eax == 0x2F68C7A5u) goto loc_006BEB5E;  // 006BEFCB jz 0x006BEB5E
        if (c.eax == 0x2F2D9764u) goto loc_006BE807;  // 006BEFD6 jz 0x006BE807
        if (c.eax != 0x2F31323Bu) {  // 006BEFE1 jz 0x006BEFED
    ua = c.eax; ub = 0x2F66B4D8u;  // 006BEFE3 cmp eax, 0x2F66B4D8
            goto loc_006BE805;  // 006BEFE8 jmp 0x006BE805
        }
        c.eax = R32(c.esp + 0x8u);  // 006BEFED mov eax, [esp+0x08]
        if (c.eax != 0) {  // 006BEFF3 jz 0x006BEFFB
            W32(c.eax, 0x0u);  // 006BEFF5 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 006BEFFB mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 006BF001 jz 0x006BF009
            W32(c.eax, 0x458F30u);  // 006BF003 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 006BF009 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 006BF00F jz 0x006BF017
            W32(c.eax, 0x0u);  // 006BF011 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 006BF017 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006BE83F;  // 006BF01D jz 0x006BE83F
        W32(c.eax, 0x458EC0u);  // 006BF023 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 006BF029 ret
    }
    if (c.eax == 0x30248704u) goto loc_006BEF72;  // 006BF02F jz 0x006BEF72
    ua = c.eax; ub = 0x31AAF853u;  // 006BF035 cmp eax, 0x31AAF853
    goto loc_006BEB58;  // 006BF03A jmp 0x006BEB58
loc_006BF03F:
    if (c.eax > 0x662486E7u) goto loc_006BF32B;  // 006BF044 jnbe 0x006BF32B
    if (c.eax == 0x662486E7u) goto loc_006BE807;  // 006BF04A jz 0x006BE807
    if (c.eax <= 0x4CED49F6u) {  // 006BF055 jnbe 0x006BF1B0
        if (c.eax == 0x4CED49F6u) goto loc_006BE774;  // 006BF05B jz 0x006BE774
        if (c.eax <= 0x41A569D7u) {  // 006BF066 jnbe 0x006BF10E
            if (c.eax == 0x41A569D7u) goto loc_006BE866;  // 006BF06C jz 0x006BE866
            if (c.eax <= 0x380A75C4u) {  // 006BF077 jnbe 0x006BF0CC
                if (c.eax == 0x380A75C4u) goto loc_006BE807;  // 006BF079 jz 0x006BE807
                if (c.eax <= 0x34314719u) {  // 006BF084 jnbe 0x006BF0AC
                    if (c.eax == 0x34314719u) goto loc_006BEBB1;  // 006BF086 jz 0x006BEBB1
                    if (c.eax == 0x32292CF8u) goto loc_006BE807;  // 006BF091 jz 0x006BE807
                    if (c.eax == 0x33197128u) goto loc_006BEA57;  // 006BF09C jz 0x006BEA57
    ua = c.eax; ub = 0x33A4EA6Cu;  // 006BF0A2 cmp eax, 0x33A4EA6C
                    goto loc_006BE805;  // 006BF0A7 jmp 0x006BE805
                }
                if (c.eax == 0x358AD77Bu) goto loc_006BEAF2;  // 006BF0B1 jz 0x006BEAF2
                if (c.eax == 0x35EE66AFu) goto loc_006BE866;  // 006BF0BC jz 0x006BE866
    ua = c.eax; ub = 0x35F3ABC6u;  // 006BF0C2 cmp eax, 0x35F3ABC6
                goto loc_006BEA51;  // 006BF0C7 jmp 0x006BEA51
            }
            if (c.eax <= 0x3D130364u) {  // 006BF0D1 jnbe 0x006BF0F9
                if (c.eax == 0x3D130364u) goto loc_006BEF72;  // 006BF0D3 jz 0x006BEF72
                if (c.eax == 0x384AD510u) goto loc_006BEA94;  // 006BF0DE jz 0x006BEA94
                if (c.eax == 0x3873520Au) goto loc_006BE866;  // 006BF0E9 jz 0x006BE866
    ua = c.eax; ub = 0x3BFCF651u;  // 006BF0EF cmp eax, 0x3BFCF651
                goto loc_006BEA51;  // 006BF0F4 jmp 0x006BEA51
            }
            if (c.eax == 0x3DBA7DEAu) goto loc_006BE866;  // 006BF0FE jz 0x006BE866
    ua = c.eax; ub = 0x3FD9BE84u;  // 006BF104 cmp eax, 0x3FD9BE84
            goto loc_006BEAEC;  // 006BF109 jmp 0x006BEAEC
        }
        if (c.eax <= 0x484FD687u) {  // 006BF113 jnbe 0x006BF16E
            if (c.eax == 0x484FD687u) goto loc_006BE807;  // 006BF115 jz 0x006BE807
            if (c.eax <= 0x434381BDu) {  // 006BF120 jnbe 0x006BF148
                if (c.eax == 0x434381BDu) goto loc_006BE89F;  // 006BF122 jz 0x006BE89F
                if (c.eax == 0x41A849D7u) goto loc_006BEA57;  // 006BF12D jz 0x006BEA57
                if (c.eax == 0x4225D5C5u) goto loc_006BEB5E;  // 006BF138 jz 0x006BEB5E
    ua = c.eax; ub = 0x42F377F3u;  // 006BF13E cmp eax, 0x42F377F3
                goto loc_006BEAEC;  // 006BF143 jmp 0x006BEAEC
            }
            if (c.eax == 0x460BF109u) goto loc_006BE807;  // 006BF14D jz 0x006BE807
            if (c.eax == 0x46861906u) goto loc_006BEA57;  // 006BF158 jz 0x006BEA57
            if (c.eax != 0x474F5086u) goto loc_006BE83F;  // 006BF163 jnz 0x006BE83F
            goto loc_006BE968;  // 006BF169 jmp 0x006BE968
        }
        if (c.eax <= 0x4C5A47B9u) {  // 006BF173 jnbe 0x006BF19B
            if (c.eax == 0x4C5A47B9u) goto loc_006BE807;  // 006BF175 jz 0x006BE807
            if (c.eax == 0x4A3B5A6Cu) goto loc_006BE807;  // 006BF180 jz 0x006BE807
            if (c.eax == 0x4AF51227u) goto loc_006BE807;  // 006BF18B jz 0x006BE807
    ua = c.eax; ub = 0x4B1FAFE5u;  // 006BF191 cmp eax, 0x4B1FAFE5
            goto loc_006BE805;  // 006BF196 jmp 0x006BE805
        }
        if (c.eax == 0x4C7E3571u) goto loc_006BE807;  // 006BF1A0 jz 0x006BE807
    ua = c.eax; ub = 0x4C9E9556u;  // 006BF1A6 cmp eax, 0x4C9E9556
        goto loc_006BEB58;  // 006BF1AB jmp 0x006BEB58
    }
    if (c.eax > 0x5CD3D8B8u) goto loc_006BF29A;  // 006BF1B5 jnbe 0x006BF29A
    if (c.eax == 0x5CD3D8B8u) goto loc_006BE807;  // 006BF1BB jz 0x006BE807
    if (c.eax > 0x552CFCABu) goto loc_006BF258;  // 006BF1C6 jnbe 0x006BF258
    if (c.eax == 0x552CFCABu) goto loc_006BEBB1;  // 006BF1CC jz 0x006BEBB1
    if (c.eax > 0x512D9463u) goto loc_006BF238;  // 006BF1D7 jnbe 0x006BF238
    if (c.eax == 0x512D9463u) goto loc_006BF1FB;  // 006BF1D9 jz 0x006BF1FB
    if (c.eax == 0x4D917BA7u) goto loc_006BE807;  // 006BF1E0 jz 0x006BE807
    if (c.eax == 0x4DE32B74u) goto loc_006BEAF2;  // 006BF1EB jz 0x006BEAF2
    ua = c.eax; ub = 0x4F7C0A56u;  // 006BF1F1 cmp eax, 0x4F7C0A56
    goto loc_006BFBDC;  // 006BF1F6 jmp 0x006BFBDC
loc_006BF1FB:
    c.eax = R32(c.esp + 0x8u);  // 006BF1FB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BF201 jz 0x006BF209
        W32(c.eax, 0x0u);  // 006BF203 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BF209 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BF20F jz 0x006BF217
        W32(c.eax, 0x45E1B0u);  // 006BF211 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 006BF217 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BF21D jz 0x006BF225
        W32(c.eax, 0x0u);  // 006BF21F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BF225 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BF22B jz 0x006BE83F
    W32(c.eax, 0x45E330u);  // 006BF231 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006BF237 ret
loc_006BF238:
    if (c.eax == 0x515816FAu) goto loc_006BE866;  // 006BF23D jz 0x006BE866
    if (c.eax == 0x521B4BF0u) goto loc_006BE807;  // 006BF248 jz 0x006BE807
    ua = c.eax; ub = 0x54E90118u;  // 006BF24E cmp eax, 0x54E90118
    goto loc_006BE805;  // 006BF253 jmp 0x006BE805
loc_006BF258:
    if (c.eax <= 0x58489939u) {  // 006BF25D jnbe 0x006BF285
        if (c.eax == 0x58489939u) goto loc_006BEA57;  // 006BF25F jz 0x006BEA57
        if (c.eax == 0x5553515Du) goto loc_006BEB5E;  // 006BF26A jz 0x006BEB5E
        if (c.eax == 0x55576ED6u) goto loc_006BEA57;  // 006BF275 jz 0x006BEA57
    ua = c.eax; ub = 0x56AED3DAu;  // 006BF27B cmp eax, 0x56AED3DA
        goto loc_006BE805;  // 006BF280 jmp 0x006BE805
    }
    if (c.eax == 0x599FDCF6u) goto loc_006BE807;  // 006BF28A jz 0x006BE807
    ua = c.eax; ub = 0x59CB9DD1u;  // 006BF290 cmp eax, 0x59CB9DD1
    goto loc_006BEAEC;  // 006BF295 jmp 0x006BEAEC
loc_006BF29A:
    if (c.eax <= 0x60A41C54u) {  // 006BF29F jnbe 0x006BF2E9
        if (c.eax == 0x60A41C54u) goto loc_006BE807;  // 006BF2A1 jz 0x006BE807
        if (c.eax <= 0x60046515u) {  // 006BF2AC jnbe 0x006BF2D4
            if (c.eax == 0x60046515u) goto loc_006BE807;  // 006BF2AE jz 0x006BE807
            if (c.eax == 0x5E1A2A0Cu) goto loc_006BE807;  // 006BF2B9 jz 0x006BE807
            if (c.eax == 0x5E241A2Au) goto loc_006BE774;  // 006BF2C4 jz 0x006BE774
    ua = c.eax; ub = 0x5F01D656u;  // 006BF2CA cmp eax, 0x5F01D656
            goto loc_006BE805;  // 006BF2CF jmp 0x006BE805
        }
        if (c.eax == 0x602384D4u) goto loc_006BEBB1;  // 006BF2D9 jz 0x006BEBB1
    ua = c.eax; ub = 0x6067ECE3u;  // 006BF2DF cmp eax, 0x6067ECE3
        goto loc_006BE805;  // 006BF2E4 jmp 0x006BE805
    }
    if (c.eax <= 0x644536D0u) {  // 006BF2EE jnbe 0x006BF316
        if (c.eax == 0x644536D0u) goto loc_006BE807;  // 006BF2F0 jz 0x006BE807
        if (c.eax == 0x60D7DF22u) goto loc_006BE807;  // 006BF2FB jz 0x006BE807
        if (c.eax == 0x62271501u) goto loc_006BE807;  // 006BF306 jz 0x006BE807
    ua = c.eax; ub = 0x629AFC27u;  // 006BF30C cmp eax, 0x629AFC27
        goto loc_006BE805;  // 006BF311 jmp 0x006BE805
    }
    if (c.eax == 0x64D387A6u) goto loc_006BEA57;  // 006BF31B jz 0x006BEA57
    ua = c.eax; ub = 0x65637EE2u;  // 006BF321 cmp eax, 0x65637EE2
    goto loc_006C0218;  // 006BF326 jmp 0x006C0218
loc_006BF32B:
    if (c.eax > 0x75C85F71u) goto loc_006BF4F0;  // 006BF330 jnbe 0x006BF4F0
    if (c.eax == 0x75C85F71u) goto loc_006BEBB1;  // 006BF336 jz 0x006BEBB1
    if (c.eax <= 0x6DCB7C56u) {  // 006BF341 jnbe 0x006BF422
        if (c.eax == 0x6DCB7C56u) goto loc_006BE968;  // 006BF347 jz 0x006BE968
        if (c.eax <= 0x6A80EC39u) {  // 006BF352 jnbe 0x006BF3A7
            if (c.eax == 0x6A80EC39u) goto loc_006BE866;  // 006BF354 jz 0x006BE866
            if (c.eax <= 0x66DB43F0u) {  // 006BF35F jnbe 0x006BF387
                if (c.eax == 0x66DB43F0u) goto loc_006BE866;  // 006BF361 jz 0x006BE866
                if (c.eax == 0x6671D055u) goto loc_006BEB5E;  // 006BF36C jz 0x006BEB5E
                if (c.eax == 0x66973BEEu) goto loc_006BEF72;  // 006BF377 jz 0x006BEF72
    ua = c.eax; ub = 0x66A44409u;  // 006BF37D cmp eax, 0x66A44409
                goto loc_006BEF6C;  // 006BF382 jmp 0x006BEF6C
            }
            if (c.eax == 0x677E856Bu) goto loc_006BF1FB;  // 006BF38C jz 0x006BF1FB
            if (c.eax == 0x682EA6E9u) goto loc_006BEF72;  // 006BF397 jz 0x006BEF72
    ua = c.eax; ub = 0x6937C3B9u;  // 006BF39D cmp eax, 0x6937C3B9
            goto loc_006BE864;  // 006BF3A2 jmp 0x006BE864
        }
        if (c.eax <= 0x6C6AD902u) {  // 006BF3AC jnbe 0x006BF40D
            if (c.eax == 0x6C6AD902u) goto loc_006BE774;  // 006BF3AE jz 0x006BE774
            if (c.eax != 0x6BD99ABBu) {  // 006BF3B9 jz 0x006BF3D0
                if (c.eax == 0x6C663E5Fu) goto loc_006BE866;  // 006BF3C0 jz 0x006BE866
    ua = c.eax; ub = 0x6C663F49u;  // 006BF3C6 cmp eax, 0x6C663F49
                goto loc_006BE864;  // 006BF3CB jmp 0x006BE864
            }
            c.eax = R32(c.esp + 0x8u);  // 006BF3D0 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 006BF3D6 jz 0x006BF3DE
                W32(c.eax, 0x0u);  // 006BF3D8 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 006BF3DE mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 006BF3E4 jz 0x006BF3EC
                W32(c.eax, 0x458F30u);  // 006BF3E6 mov dword ptr [eax], 0x458F30
            }
            c.eax = R32(c.esp + 0x10u);  // 006BF3EC mov eax, [esp+0x10]
            if (c.eax != 0) {  // 006BF3F2 jz 0x006BF3FA
                W32(c.eax, 0x0u);  // 006BF3F4 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 006BF3FA mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006BE83F;  // 006BF400 jz 0x006BE83F
            W32(c.eax, 0x458EC0u);  // 006BF406 mov dword ptr [eax], 0x458EC0
            return Ret(c);  // 006BF40C ret
        }
        if (c.eax == 0x6CFAD87Au) goto loc_006BEA57;  // 006BF412 jz 0x006BEA57
    ua = c.eax; ub = 0x6D482943u;  // 006BF418 cmp eax, 0x6D482943
        goto loc_006BEA51;  // 006BF41D jmp 0x006BEA51
    }
    if (c.eax > 0x7212D405u) goto loc_006BF4AE;  // 006BF427 jnbe 0x006BF4AE
    if (c.eax == 0x7212D405u) goto loc_006BE807;  // 006BF42D jz 0x006BE807
    if (c.eax <= 0x6F631B0Eu) {  // 006BF438 jnbe 0x006BF460
        if (c.eax == 0x6F631B0Eu) goto loc_006BEAF2;  // 006BF43A jz 0x006BEAF2
        if (c.eax == 0x6E62EEDDu) goto loc_006BE866;  // 006BF445 jz 0x006BE866
        if (c.eax == 0x6E688ECDu) goto loc_006BEB5E;  // 006BF450 jz 0x006BEB5E
    ua = c.eax; ub = 0x6E84457Du;  // 006BF456 cmp eax, 0x6E84457D
        goto loc_006BEB58;  // 006BF45B jmp 0x006BEB58
    }
    if (c.eax == 0x6FF72745u) goto loc_006BF471;  // 006BF465 jz 0x006BF471
    ua = c.eax; ub = 0x70C2E5BBu;  // 006BF467 cmp eax, 0x70C2E5BB
    goto loc_006BE805;  // 006BF46C jmp 0x006BE805
loc_006BF471:
    c.eax = R32(c.esp + 0x8u);  // 006BF471 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006BF477 jz 0x006BF47F
        W32(c.eax, 0x0u);  // 006BF479 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006BF47F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006BF485 jz 0x006BF48D
        W32(c.eax, 0x458E40u);  // 006BF487 mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 006BF48D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006BF493 jz 0x006BF49B
        W32(c.eax, 0x0u);  // 006BF495 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006BF49B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006BF4A1 jz 0x006BE83F
    W32(c.eax, 0x458F20u);  // 006BF4A7 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 006BF4AD ret
loc_006BF4AE:
    if (c.eax <= 0x747CDE6Cu) {  // 006BF4B3 jnbe 0x006BF4DB
        if (c.eax == 0x747CDE6Cu) goto loc_006BE807;  // 006BF4B5 jz 0x006BE807
        if (c.eax == 0x7212D513u) goto loc_006BE807;  // 006BF4C0 jz 0x006BE807
        if (c.eax == 0x72E59FFDu) goto loc_006BEAF2;  // 006BF4CB jz 0x006BEAF2
    ua = c.eax; ub = 0x73623F0Du;  // 006BF4D1 cmp eax, 0x73623F0D
        goto loc_006BE805;  // 006BF4D6 jmp 0x006BE805
    }
    if (c.eax == 0x75545F54u) goto loc_006BEA57;  // 006BF4E0 jz 0x006BEA57
    ua = c.eax; ub = 0x7599373Du;  // 006BF4E6 cmp eax, 0x7599373D
    goto loc_006BE805;  // 006BF4EB jmp 0x006BE805
loc_006BF4F0:
    if (c.eax > 0x7B1E85BAu) goto loc_006BF5A3;  // 006BF4F5 jnbe 0x006BF5A3
    if (c.eax == 0x7B1E85BAu) goto loc_006BE807;  // 006BF4FB jz 0x006BE807
    if (c.eax <= 0x77F1E6FAu) {  // 006BF506 jnbe 0x006BF55B
        if (c.eax == 0x77F1E6FAu) goto loc_006BE807;  // 006BF508 jz 0x006BE807
        if (c.eax <= 0x77123C0Fu) {  // 006BF513 jnbe 0x006BF53B
            if (c.eax == 0x77123C0Fu) goto loc_006BE807;  // 006BF515 jz 0x006BE807
            if (c.eax == 0x75F8CAEAu) goto loc_006BEA57;  // 006BF520 jz 0x006BEA57
            if (c.eax == 0x764918AEu) goto loc_006BEAF2;  // 006BF52B jz 0x006BEAF2
    ua = c.eax; ub = 0x766FE577u;  // 006BF531 cmp eax, 0x766FE577
            goto loc_006BE864;  // 006BF536 jmp 0x006BE864
        }
        if (c.eax == 0x77123D19u) goto loc_006BE807;  // 006BF540 jz 0x006BE807
        if (c.eax == 0x77749BE9u) goto loc_006BE807;  // 006BF54B jz 0x006BE807
    ua = c.eax; ub = 0x7790B9A1u;  // 006BF551 cmp eax, 0x7790B9A1
        goto loc_006BE805;  // 006BF556 jmp 0x006BE805
    }
    if (c.eax <= 0x7A6BF1DDu) {  // 006BF560 jnbe 0x006BF588
        if (c.eax == 0x7A6BF1DDu) goto loc_006BEA57;  // 006BF562 jz 0x006BEA57
        if (c.eax == 0x78063481u) goto loc_006BE807;  // 006BF56D jz 0x006BE807
        if (c.eax == 0x788065EBu) goto loc_006BEBB1;  // 006BF578 jz 0x006BEBB1
    ua = c.eax; ub = 0x7954A99Eu;  // 006BF57E cmp eax, 0x7954A99E
        goto loc_006BE805;  // 006BF583 jmp 0x006BE805
    }
    if (c.eax == 0x7AB1FDF4u) goto loc_006BE807;  // 006BF58D jz 0x006BE807
    ua = c.eax; ub = 0x7AEB941Au;  // 006BF593 cmp eax, 0x7AEB941A
loc_006BF598:
    if (ua != ub) goto loc_006BE83F;  // 006BF598 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
    goto loc_006BF471;  // 006BF59E jmp 0x006BF471
loc_006BF5A3:
    if (c.eax <= 0x8007A3D3u) {  // 006BF5A8 jnbe 0x006BF5F2
        if (c.eax == 0x8007A3D3u) goto loc_006BEA57;  // 006BF5AA jz 0x006BEA57
        if (c.eax <= 0x7D9F2C49u) {  // 006BF5B5 jnbe 0x006BF5DD
            if (c.eax == 0x7D9F2C49u) goto loc_006BEB5E;  // 006BF5B7 jz 0x006BEB5E
            if (c.eax == 0x7B74EA2Fu) goto loc_006BE807;  // 006BF5C2 jz 0x006BE807
            if (c.eax == 0x7BC62F6Eu) goto loc_006BEAF2;  // 006BF5CD jz 0x006BEAF2
    ua = c.eax; ub = 0x7C52AC8Eu;  // 006BF5D3 cmp eax, 0x7C52AC8E
            goto loc_006BEA51;  // 006BF5D8 jmp 0x006BEA51
        }
        if (c.eax == 0x7F3C9F90u) goto loc_006BE807;  // 006BF5E2 jz 0x006BE807
    ua = c.eax; ub = 0x7FA1FC35u;  // 006BF5E8 cmp eax, 0x7FA1FC35
        goto loc_006BE805;  // 006BF5ED jmp 0x006BE805
    }
    if (c.eax <= 0x807116C4u) {  // 006BF5F7 jnbe 0x006BF61F
        if (c.eax == 0x807116C4u) goto loc_006BE866;  // 006BF5F9 jz 0x006BE866
        if (c.eax == 0x8035694Du) goto loc_006BEA57;  // 006BF604 jz 0x006BEA57
        if (c.eax == 0x8064B64Fu) goto loc_006BEA57;  // 006BF60F jz 0x006BEA57
    ua = c.eax; ub = 0x80658B23u;  // 006BF615 cmp eax, 0x80658B23
        goto loc_006BE805;  // 006BF61A jmp 0x006BE805
    }
    if (c.eax == 0x80BDB846u) goto loc_006BEBB1;  // 006BF624 jz 0x006BEBB1
    ua = c.eax; ub = 0x80CAB64Fu;  // 006BF62A cmp eax, 0x80CAB64F
    goto loc_006BE805;  // 006BF62F jmp 0x006BE805
loc_006BF634:
    if (c.eax > 0xBAD1EF6Du) goto loc_006BFBFC;  // 006BF639 jnbe 0x006BFBFC
    if (c.eax == 0xBAD1EF6Du) goto loc_006BEAF2;  // 006BF63F jz 0x006BEAF2
    if (c.eax <= 0x9EF08B23u) {  // 006BF64A jnbe 0x006BF92B
        if (c.eax != 0x9EF08B23u) {  // 006BF650 jz 0x006BF8EE
            if (c.eax <= 0x90E6CDC7u) {  // 006BF65B jnbe 0x006BF7B0
                if (c.eax == 0x90E6CDC7u) goto loc_006BEB5E;  // 006BF661 jz 0x006BEB5E
                if (c.eax <= 0x85644AAAu) {  // 006BF66C jnbe 0x006BF714
                    if (c.eax == 0x85644AAAu) goto loc_006BE7B1;  // 006BF672 jz 0x006BE7B1
                    if (c.eax <= 0x828396C6u) {  // 006BF67D jnbe 0x006BF6D2
                        if (c.eax == 0x828396C6u) goto loc_006BE774;  // 006BF67F jz 0x006BE774
                        if (c.eax <= 0x8166D37Cu) {  // 006BF68A jnbe 0x006BF6B2
                            if (c.eax == 0x8166D37Cu) goto loc_006BE866;  // 006BF68C jz 0x006BE866
                            if (c.eax == 0x8109A0A9u) goto loc_006BE807;  // 006BF697 jz 0x006BE807
                            if (c.eax == 0x810BB259u) goto loc_006BE807;  // 006BF6A2 jz 0x006BE807
    ua = c.eax; ub = 0x8135A338u;  // 006BF6A8 cmp eax, 0x8135A338
                            goto loc_006BE805;  // 006BF6AD jmp 0x006BE805
                        }
                        if (c.eax == 0x8177124Fu) goto loc_006BE807;  // 006BF6B7 jz 0x006BE807
                        if (c.eax == 0x81EA0DD3u) goto loc_006BEA57;  // 006BF6C2 jz 0x006BEA57
    ua = c.eax; ub = 0x81F1FDCBu;  // 006BF6C8 cmp eax, 0x81F1FDCB
                        goto loc_006BEAEC;  // 006BF6CD jmp 0x006BEAEC
                    }
                    if (c.eax <= 0x846E35F4u) {  // 006BF6D7 jnbe 0x006BF6FF
                        if (c.eax == 0x846E35F4u) goto loc_006BE807;  // 006BF6D9 jz 0x006BE807
                        if (c.eax == 0x83048760u) goto loc_006BEA57;  // 006BF6E4 jz 0x006BEA57
                        if (c.eax == 0x838D6A89u) goto loc_006BE866;  // 006BF6EF jz 0x006BE866
    ua = c.eax; ub = 0x83CCAF2Au;  // 006BF6F5 cmp eax, 0x83CCAF2A
                        goto loc_006BEBAB;  // 006BF6FA jmp 0x006BEBAB
                    }
                    if (c.eax == 0x846E4EEAu) goto loc_006BF471;  // 006BF704 jz 0x006BF471
    ua = c.eax; ub = 0x8473DD9Du;  // 006BF70A cmp eax, 0x8473DD9D
                    goto loc_006BE805;  // 006BF70F jmp 0x006BE805
                }
                if (c.eax <= 0x8BBF13FEu) {  // 006BF719 jnbe 0x006BF76E
                    if (c.eax == 0x8BBF13FEu) goto loc_006BE807;  // 006BF71B jz 0x006BE807
                    if (c.eax <= 0x8903EF3Cu) {  // 006BF726 jnbe 0x006BF74E
                        if (c.eax == 0x8903EF3Cu) goto loc_006BEBB1;  // 006BF728 jz 0x006BEBB1
                        if (c.eax == 0x872C50BFu) goto loc_006BE807;  // 006BF733 jz 0x006BE807
                        if (c.eax == 0x88260B0Du) goto loc_006BEBB1;  // 006BF73E jz 0x006BEBB1
    ua = c.eax; ub = 0x88C31FB5u;  // 006BF744 cmp eax, 0x88C31FB5
                        goto loc_006BE805;  // 006BF749 jmp 0x006BE805
                    }
                    if (c.eax == 0x8969D6D6u) goto loc_006BE774;  // 006BF753 jz 0x006BE774
                    if (c.eax == 0x8B05303Fu) goto loc_006BF471;  // 006BF75E jz 0x006BF471
    ua = c.eax; ub = 0x8BBE4822u;  // 006BF764 cmp eax, 0x8BBE4822
                    goto loc_006BE805;  // 006BF769 jmp 0x006BE805
                }
                if (c.eax <= 0x8D68BAE9u) {  // 006BF773 jnbe 0x006BF79B
                    if (c.eax == 0x8D68BAE9u) goto loc_006BEBB1;  // 006BF775 jz 0x006BEBB1
                    if (c.eax == 0x8C05EF86u) goto loc_006BE807;  // 006BF780 jz 0x006BE807
                    if (c.eax == 0x8CB5047Au) goto loc_006BEAF2;  // 006BF78B jz 0x006BEAF2
    ua = c.eax; ub = 0x8D3BA799u;  // 006BF791 cmp eax, 0x8D3BA799
                    goto loc_006BE805;  // 006BF796 jmp 0x006BE805
                }
                if (c.eax == 0x8EF2AD7Cu) goto loc_006BE807;  // 006BF7A0 jz 0x006BE807
    ua = c.eax; ub = 0x900ED884u;  // 006BF7A6 cmp eax, 0x900ED884
                goto loc_006BE805;  // 006BF7AB jmp 0x006BE805
            }
            if (c.eax <= 0x99CA82D7u) {  // 006BF7B5 jnbe 0x006BF85D
                if (c.eax == 0x99CA82D7u) goto loc_006BEA57;  // 006BF7BB jz 0x006BEA57
                if (c.eax <= 0x95EC6A8Du) {  // 006BF7C6 jnbe 0x006BF81B
                    if (c.eax == 0x95EC6A8Du) goto loc_006BE807;  // 006BF7C8 jz 0x006BE807
                    if (c.eax <= 0x93655872u) {  // 006BF7D3 jnbe 0x006BF7FB
                        if (c.eax == 0x93655872u) goto loc_006BE866;  // 006BF7D5 jz 0x006BE866
                        if (c.eax == 0x916AA46Cu) goto loc_006BE807;  // 006BF7E0 jz 0x006BE807
                        if (c.eax == 0x93348A05u) goto loc_006BEF72;  // 006BF7EB jz 0x006BEF72
    ua = c.eax; ub = 0x93572AC3u;  // 006BF7F1 cmp eax, 0x93572AC3
                        goto loc_006BEA51;  // 006BF7F6 jmp 0x006BEA51
                    }
                    if (c.eax == 0x93C3CF6Cu) goto loc_006BE807;  // 006BF800 jz 0x006BE807
                    if (c.eax == 0x94CE2DCBu) goto loc_006BE807;  // 006BF80B jz 0x006BE807
    ua = c.eax; ub = 0x95B9EDC3u;  // 006BF811 cmp eax, 0x95B9EDC3
                    goto loc_006BE805;  // 006BF816 jmp 0x006BE805
                }
                if (c.eax <= 0x97C82B3Du) {  // 006BF820 jnbe 0x006BF848
                    if (c.eax == 0x97C82B3Du) goto loc_006BE807;  // 006BF822 jz 0x006BE807
                    if (c.eax == 0x96F9883Fu) goto loc_006BE807;  // 006BF82D jz 0x006BE807
                    if (c.eax == 0x976440C4u) goto loc_006BEA57;  // 006BF838 jz 0x006BEA57
    ua = c.eax; ub = 0x97C730FDu;  // 006BF83E cmp eax, 0x97C730FD
                    goto loc_006BEAEC;  // 006BF843 jmp 0x006BEAEC
                }
                if (c.eax == 0x98B54D9Fu) goto loc_006BE866;  // 006BF84D jz 0x006BE866
    ua = c.eax; ub = 0x98D8D171u;  // 006BF853 cmp eax, 0x98D8D171
                goto loc_006BEBAB;  // 006BF858 jmp 0x006BEBAB
            }
            if (c.eax <= 0x9AF3E4C4u) {  // 006BF862 jnbe 0x006BF8AC
                if (c.eax == 0x9AF3E4C4u) goto loc_006BEF72;  // 006BF864 jz 0x006BEF72
                if (c.eax <= 0x9A652FCDu) {  // 006BF86F jnbe 0x006BF897
                    if (c.eax == 0x9A652FCDu) goto loc_006BE807;  // 006BF871 jz 0x006BE807
                    if (c.eax == 0x99CB8902u) goto loc_006BE807;  // 006BF87C jz 0x006BE807
                    if (c.eax == 0x99CCF0CCu) goto loc_006BE807;  // 006BF887 jz 0x006BE807
    ua = c.eax; ub = 0x9A44DF1Eu;  // 006BF88D cmp eax, 0x9A44DF1E
                    goto loc_006BE864;  // 006BF892 jmp 0x006BE864
                }
                if (c.eax == 0x9A7145F5u) goto loc_006BEF72;  // 006BF89C jz 0x006BEF72
    ua = c.eax; ub = 0x9AEC9C1Au;  // 006BF8A2 cmp eax, 0x9AEC9C1A
                goto loc_006BE805;  // 006BF8A7 jmp 0x006BE805
            }
            if (c.eax <= 0x9DC74345u) {  // 006BF8B1 jnbe 0x006BF8D9
                if (c.eax == 0x9DC74345u) goto loc_006BEF72;  // 006BF8B3 jz 0x006BEF72
                if (c.eax == 0x9C0E3C3Du) goto loc_006BE807;  // 006BF8BE jz 0x006BE807
                if (c.eax == 0x9C1519ACu) goto loc_006BEA57;  // 006BF8C9 jz 0x006BEA57
    ua = c.eax; ub = 0x9CAD0B77u;  // 006BF8CF cmp eax, 0x9CAD0B77
                goto loc_006BE805;  // 006BF8D4 jmp 0x006BE805
            }
            if (c.eax == 0x9E8B61C4u) goto loc_006BEA57;  // 006BF8DE jz 0x006BEA57
    ua = c.eax; ub = 0x9ECCE58Au;  // 006BF8E4 cmp eax, 0x9ECCE58A
            goto loc_006BE76E;  // 006BF8E9 jmp 0x006BE76E
        }
        c.eax = R32(c.esp + 0x8u);  // 006BF8EE mov eax, [esp+0x08]
        if (c.eax != 0) {  // 006BF8F4 jz 0x006BF8FC
            W32(c.eax, 0x0u);  // 006BF8F6 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 006BF8FC mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 006BF902 jz 0x006BF90A
            W32(c.eax, 0x45E1B0u);  // 006BF904 mov dword ptr [eax], 0x45E1B0
        }
        c.eax = R32(c.esp + 0x10u);  // 006BF90A mov eax, [esp+0x10]
        if (c.eax != 0) {  // 006BF910 jz 0x006BF918
            W32(c.eax, 0x0u);  // 006BF912 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 006BF918 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006BE83F;  // 006BF91E jz 0x006BE83F
        W32(c.eax, 0x45E330u);  // 006BF924 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 006BF92A ret
    }
    if (c.eax <= 0xAEB1527Du) {  // 006BF930 jnbe 0x006BFAB8
        if (c.eax == 0xAEB1527Du) goto loc_006BEF72;  // 006BF936 jz 0x006BEF72
        if (c.eax <= 0xA78B2C24u) {  // 006BF941 jnbe 0x006BF9E9
            if (c.eax == 0xA78B2C24u) goto loc_006C021E;  // 006BF947 jz 0x006C021E
            if (c.eax <= 0xA22FA6BAu) {  // 006BF952 jnbe 0x006BF9A7
                if (c.eax == 0xA22FA6BAu) goto loc_006BE866;  // 006BF954 jz 0x006BE866
                if (c.eax <= 0xA0A79061u) {  // 006BF95F jnbe 0x006BF987
                    if (c.eax == 0xA0A79061u) goto loc_006BE807;  // 006BF961 jz 0x006BE807
                    if (c.eax == 0x9F19950Cu) goto loc_006BEA57;  // 006BF96C jz 0x006BEA57
                    if (c.eax == 0xA027AABFu) goto loc_006BE807;  // 006BF977 jz 0x006BE807
    ua = c.eax; ub = 0xA066A2F6u;  // 006BF97D cmp eax, 0xA066A2F6
                    goto loc_006BEA51;  // 006BF982 jmp 0x006BEA51
                }
                if (c.eax == 0xA171373Fu) goto loc_006BE866;  // 006BF98C jz 0x006BE866
                if (c.eax == 0xA1763CC1u) goto loc_006BEA57;  // 006BF997 jz 0x006BEA57
    ua = c.eax; ub = 0xA1930943u;  // 006BF99D cmp eax, 0xA1930943
                goto loc_006BE805;  // 006BF9A2 jmp 0x006BE805
            }
            if (c.eax <= 0xA33A251Du) {  // 006BF9AC jnbe 0x006BF9D4
                if (c.eax == 0xA33A251Du) goto loc_006BE968;  // 006BF9AE jz 0x006BE968
                if (c.eax == 0xA264FBF5u) goto loc_006BEA57;  // 006BF9B9 jz 0x006BEA57
                if (c.eax == 0xA287DC52u) goto loc_006BEBB1;  // 006BF9C4 jz 0x006BEBB1
    ua = c.eax; ub = 0xA31C116Eu;  // 006BF9CA cmp eax, 0xA31C116E
                goto loc_006BE805;  // 006BF9CF jmp 0x006BE805
            }
            if (c.eax == 0xA3B8E90Eu) goto loc_006BE866;  // 006BF9D9 jz 0x006BE866
    ua = c.eax; ub = 0xA3D681E3u;  // 006BF9DF cmp eax, 0xA3D681E3
            goto loc_006BEA51;  // 006BF9E4 jmp 0x006BEA51
        }
        if (c.eax <= 0xABC1DF0Au) {  // 006BF9EE jnbe 0x006BFA38
            if (c.eax == 0xABC1DF0Au) goto loc_006BE807;  // 006BF9F0 jz 0x006BE807
            if (c.eax <= 0xAA35A0B5u) {  // 006BF9FB jnbe 0x006BFA23
                if (c.eax == 0xAA35A0B5u) goto loc_006BE807;  // 006BF9FD jz 0x006BE807
                if (c.eax == 0xA7AD4A18u) goto loc_006BE807;  // 006BFA08 jz 0x006BE807
                if (c.eax == 0xA8CD6CB7u) goto loc_006BE807;  // 006BFA13 jz 0x006BE807
    ua = c.eax; ub = 0xA8CE4655u;  // 006BFA19 cmp eax, 0xA8CE4655
                goto loc_006BE805;  // 006BFA1E jmp 0x006BE805
            }
            if (c.eax == 0xAA3CDDDEu) goto loc_006BEBB1;  // 006BFA28 jz 0x006BEBB1
    ua = c.eax; ub = 0xAA7E54B7u;  // 006BFA2E cmp eax, 0xAA7E54B7
            goto loc_006BE805;  // 006BFA33 jmp 0x006BE805
        }
        if (c.eax <= 0xAD8F34A0u) {  // 006BFA3D jnbe 0x006BFA65
            if (c.eax == 0xAD8F34A0u) goto loc_006BE807;  // 006BFA3F jz 0x006BE807
            if (c.eax == 0xAC835695u) goto loc_006BEBB1;  // 006BFA4A jz 0x006BEBB1
            if (c.eax == 0xAC91E5FBu) goto loc_006BE807;  // 006BFA55 jz 0x006BE807
    ua = c.eax; ub = 0xAD6D6FD5u;  // 006BFA5B cmp eax, 0xAD6D6FD5
            goto loc_006BE805;  // 006BFA60 jmp 0x006BE805
        }
        if (c.eax == 0xADC025B7u) goto loc_006BE774;  // 006BFA6A jz 0x006BE774
        if (c.eax != 0xAEAE4E0Bu) goto loc_006BE83F;  // 006BFA75 jnz 0x006BE83F
        c.eax = R32(c.esp + 0x8u);  // 006BFA7B mov eax, [esp+0x08]
        if (c.eax != 0) {  // 006BFA81 jz 0x006BFA89
            W32(c.eax, 0x0u);  // 006BFA83 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 006BFA89 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 006BFA8F jz 0x006BFA97
            W32(c.eax, 0x45E2D0u);  // 006BFA91 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 006BFA97 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 006BFA9D jz 0x006BFAA5
            W32(c.eax, 0x0u);  // 006BFA9F mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 006BFAA5 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006BE83F;  // 006BFAAB jz 0x006BE83F
        W32(c.eax, 0x45E330u);  // 006BFAB1 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 006BFAB7 ret
    }
    if (c.eax <= 0xB5B3A1F8u) {  // 006BFABD jnbe 0x006BFB65
        if (c.eax == 0xB5B3A1F8u) goto loc_006BE807;  // 006BFAC3 jz 0x006BE807
        if (c.eax <= 0xB1812439u) {  // 006BFACE jnbe 0x006BFB23
            if (c.eax == 0xB1812439u) goto loc_006BEF72;  // 006BFAD0 jz 0x006BEF72
            if (c.eax <= 0xAFF32D79u) {  // 006BFADB jnbe 0x006BFB03
                if (c.eax == 0xAFF32D79u) goto loc_006BEA57;  // 006BFADD jz 0x006BEA57
                if (c.eax == 0xAEE44119u) goto loc_006C021E;  // 006BFAE8 jz 0x006C021E
                if (c.eax == 0xAEE61F94u) goto loc_006BEA57;  // 006BFAF3 jz 0x006BEA57
    ua = c.eax; ub = 0xAF6FD78Fu;  // 006BFAF9 cmp eax, 0xAF6FD78F
                goto loc_006BEB58;  // 006BFAFE jmp 0x006BEB58
            }
            if (c.eax == 0xAFF9C3B8u) goto loc_006BE866;  // 006BFB08 jz 0x006BE866
            if (c.eax == 0xB0996BDCu) goto loc_006BE774;  // 006BFB13 jz 0x006BE774
    ua = c.eax; ub = 0xB13F0C5Eu;  // 006BFB19 cmp eax, 0xB13F0C5E
            goto loc_006BEA51;  // 006BFB1E jmp 0x006BEA51
        }
        if (c.eax <= 0xB330B301u) {  // 006BFB28 jnbe 0x006BFB50
            if (c.eax == 0xB330B301u) goto loc_006BE807;  // 006BFB2A jz 0x006BE807
            if (c.eax == 0xB217897Fu) goto loc_006BF471;  // 006BFB35 jz 0x006BF471
            if (c.eax == 0xB2F8556Fu) goto loc_006BEBB1;  // 006BFB40 jz 0x006BEBB1
    ua = c.eax; ub = 0xB31E91B0u;  // 006BFB46 cmp eax, 0xB31E91B0
            goto loc_006BE805;  // 006BFB4B jmp 0x006BE805
        }
        if (c.eax == 0xB3845CC4u) goto loc_006BE866;  // 006BFB55 jz 0x006BE866
    ua = c.eax; ub = 0xB42C3B83u;  // 006BFB5B cmp eax, 0xB42C3B83
        goto loc_006BE805;  // 006BFB60 jmp 0x006BE805
    }
    if (c.eax <= 0xB873524Fu) {  // 006BFB6A jnbe 0x006BFBB4
        if (c.eax == 0xB873524Fu) goto loc_006BE866;  // 006BFB6C jz 0x006BE866
        if (c.eax <= 0xB66101F1u) {  // 006BFB77 jnbe 0x006BFB9F
            if (c.eax == 0xB66101F1u) goto loc_006BE807;  // 006BFB79 jz 0x006BE807
            if (c.eax == 0xB5EA7CDFu) goto loc_006BE807;  // 006BFB84 jz 0x006BE807
            if (c.eax == 0xB5EF42C3u) goto loc_006BE807;  // 006BFB8F jz 0x006BE807
    ua = c.eax; ub = 0xB61A7388u;  // 006BFB95 cmp eax, 0xB61A7388
            goto loc_006BE805;  // 006BFB9A jmp 0x006BE805
        }
        if (c.eax == 0xB6ABDC5Eu) goto loc_006BEA57;  // 006BFBA4 jz 0x006BEA57
    ua = c.eax; ub = 0xB7F3F874u;  // 006BFBAA cmp eax, 0xB7F3F874
        goto loc_006BEAEC;  // 006BFBAF jmp 0x006BEAEC
    }
    if (c.eax > 0xB8E86881u) goto loc_006BFBE7;  // 006BFBB9 jnbe 0x006BFBE7
    if (c.eax == 0xB8E86881u) goto loc_006BEF72;  // 006BFBBB jz 0x006BEF72
    if (c.eax == 0xB8826C68u) goto loc_006BE807;  // 006BFBC6 jz 0x006BE807
    if (c.eax == 0xB8847B26u) goto loc_006BEA57;  // 006BFBD1 jz 0x006BEA57
    ua = c.eax; ub = 0xB89AEC99u;  // 006BFBD7 cmp eax, 0xB89AEC99
loc_006BFBDC:
    if (ua != ub) goto loc_006BE83F;  // 006BFBDC jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
    goto loc_006BE7B1;  // 006BFBE2 jmp 0x006BE7B1
loc_006BFBE7:
    if (c.eax == 0xB8EAFADDu) goto loc_006BEA57;  // 006BFBEC jz 0x006BEA57
    ua = c.eax; ub = 0xB9766E80u;  // 006BFBF2 cmp eax, 0xB9766E80
    goto loc_006BF598;  // 006BFBF7 jmp 0x006BF598
loc_006BFBFC:
    if (c.eax <= 0xDBCF23C0u) {  // 006BFC01 jnbe 0x006BFF52
        if (c.eax == 0xDBCF23C0u) goto loc_006BEBB1;  // 006BFC07 jz 0x006BEBB1
        if (c.eax <= 0xCAEBA6A6u) {  // 006BFC12 jnbe 0x006BFDD7
            if (c.eax == 0xCAEBA6A6u) goto loc_006BEAF2;  // 006BFC18 jz 0x006BEAF2
            if (c.eax <= 0xC25F482Cu) {  // 006BFC23 jnbe 0x006BFCCB
                if (c.eax == 0xC25F482Cu) goto loc_006BEA57;  // 006BFC29 jz 0x006BEA57
                if (c.eax <= 0xBFC60F36u) {  // 006BFC34 jnbe 0x006BFC89
                    if (c.eax == 0xBFC60F36u) goto loc_006BEAF2;  // 006BFC36 jz 0x006BEAF2
                    if (c.eax <= 0xBE5F9A9Fu) {  // 006BFC41 jnbe 0x006BFC69
                        if (c.eax == 0xBE5F9A9Fu) goto loc_006BE807;  // 006BFC43 jz 0x006BE807
                        if (c.eax == 0xBB50E708u) goto loc_006BEAF2;  // 006BFC4E jz 0x006BEAF2
                        if (c.eax == 0xBB86CAB1u) goto loc_006BE807;  // 006BFC59 jz 0x006BE807
    ua = c.eax; ub = 0xBE149B8Cu;  // 006BFC5F cmp eax, 0xBE149B8C
                        goto loc_006BE864;  // 006BFC64 jmp 0x006BE864
                    }
                    if (c.eax == 0xBE944753u) goto loc_006BEBB1;  // 006BFC6E jz 0x006BEBB1
                    if (c.eax == 0xBF1ECAAAu) goto loc_006BEA57;  // 006BFC79 jz 0x006BEA57
    ua = c.eax; ub = 0xBF9DC6E4u;  // 006BFC7F cmp eax, 0xBF9DC6E4
                    goto loc_006BE805;  // 006BFC84 jmp 0x006BE805
                }
                if (c.eax <= 0xC0F54BD2u) {  // 006BFC8E jnbe 0x006BFCB6
                    if (c.eax == 0xC0F54BD2u) goto loc_006BEBB1;  // 006BFC90 jz 0x006BEBB1
                    if (c.eax == 0xC07C63AAu) goto loc_006BE807;  // 006BFC9B jz 0x006BE807
                    if (c.eax == 0xC0BB2676u) goto loc_006BEBB1;  // 006BFCA6 jz 0x006BEBB1
    ua = c.eax; ub = 0xC0F54BD1u;  // 006BFCAC cmp eax, 0xC0F54BD1
                    goto loc_006BEBAB;  // 006BFCB1 jmp 0x006BEBAB
                }
                if (c.eax == 0xC0F54BD3u) goto loc_006BEBB1;  // 006BFCBB jz 0x006BEBB1
    ua = c.eax; ub = 0xC0F54BD4u;  // 006BFCC1 cmp eax, 0xC0F54BD4
                goto loc_006BEBAB;  // 006BFCC6 jmp 0x006BEBAB
            }
            if (c.eax <= 0xC548BCB7u) {  // 006BFCD0 jnbe 0x006BFD95
                if (c.eax == 0xC548BCB7u) goto loc_006BE774;  // 006BFCD6 jz 0x006BE774
                if (c.eax <= 0xC4EE6EA9u) {  // 006BFCE1 jnbe 0x006BFD47
                    if (c.eax == 0xC4EE6EA9u) goto loc_006BE807;  // 006BFCE3 jz 0x006BE807
                    if (c.eax == 0xC271A9CFu) goto loc_006BEA57;  // 006BFCEE jz 0x006BEA57
                    if (c.eax == 0xC3F4BDFCu) goto loc_006C021E;  // 006BFCF9 jz 0x006C021E
                    if (c.eax != 0xC4813666u) goto loc_006BE83F;  // 006BFD04 jnz 0x006BE83F
                    c.eax = R32(c.esp + 0x8u);  // 006BFD0A mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 006BFD10 jz 0x006BFD18
                        W32(c.eax, 0x0u);  // 006BFD12 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 006BFD18 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 006BFD1E jz 0x006BFD26
                        W32(c.eax, 0x458EF0u);  // 006BFD20 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 006BFD26 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 006BFD2C jz 0x006BFD34
                        W32(c.eax, 0x0u);  // 006BFD2E mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 006BFD34 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_006BE83F;  // 006BFD3A jz 0x006BE83F
                    W32(c.eax, 0x458F20u);  // 006BFD40 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 006BFD46 ret
                }
                if (c.eax != 0xC511E266u) {  // 006BFD4C jz 0x006BFD58
    ua = c.eax; ub = 0xC51219A9u;  // 006BFD4E cmp eax, 0xC51219A9
                    goto loc_006BEB58;  // 006BFD53 jmp 0x006BEB58
                }
                c.eax = R32(c.esp + 0x8u);  // 006BFD58 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 006BFD5E jz 0x006BFD66
                    W32(c.eax, 0x0u);  // 006BFD60 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 006BFD66 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 006BFD6C jz 0x006BFD74
                    W32(c.eax, 0x458F30u);  // 006BFD6E mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 006BFD74 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 006BFD7A jz 0x006BFD82
                    W32(c.eax, 0x0u);  // 006BFD7C mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 006BFD82 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006BE83F;  // 006BFD88 jz 0x006BE83F
                W32(c.eax, 0x458EC0u);  // 006BFD8E mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 006BFD94 ret
            }
            if (c.eax <= 0xC8B638D8u) {  // 006BFD9A jnbe 0x006BFDC2
                if (c.eax == 0xC8B638D8u) goto loc_006BE866;  // 006BFD9C jz 0x006BE866
                if (c.eax == 0xC54B0523u) goto loc_006BEBB1;  // 006BFDA7 jz 0x006BEBB1
                if (c.eax == 0xC6C08C3Fu) goto loc_006BE807;  // 006BFDB2 jz 0x006BE807
    ua = c.eax; ub = 0xC786FA48u;  // 006BFDB8 cmp eax, 0xC786FA48
                goto loc_006BE805;  // 006BFDBD jmp 0x006BE805
            }
            if (c.eax == 0xC8B639CEu) goto loc_006BE866;  // 006BFDC7 jz 0x006BE866
    ua = c.eax; ub = 0xC904BB71u;  // 006BFDCD cmp eax, 0xC904BB71
            goto loc_006BE805;  // 006BFDD2 jmp 0x006BE805
        }
        if (c.eax <= 0xD4133AF2u) {  // 006BFDDC jnbe 0x006BFEC1
            if (c.eax == 0xD4133AF2u) goto loc_006BE807;  // 006BFDE2 jz 0x006BE807
            if (c.eax <= 0xCCB4D8ABu) {  // 006BFDED jnbe 0x006BFE7F
                if (c.eax == 0xCCB4D8ABu) goto loc_006BEBB1;  // 006BFDF3 jz 0x006BEBB1
                if (c.eax <= 0xCC043125u) {  // 006BFDFE jnbe 0x006BFE5F
                    if (c.eax == 0xCC043125u) goto loc_006BEB5E;  // 006BFE00 jz 0x006BEB5E
                    if (c.eax != 0xCBA2ABE2u) {  // 006BFE0B jz 0x006BFE22
                        if (c.eax == 0xCBFBA6D8u) goto loc_006BE807;  // 006BFE12 jz 0x006BE807
    ua = c.eax; ub = 0xCBFFAC0Du;  // 006BFE18 cmp eax, 0xCBFFAC0D
                        goto loc_006BEAEC;  // 006BFE1D jmp 0x006BEAEC
                    }
                    c.eax = R32(c.esp + 0x8u);  // 006BFE22 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 006BFE28 jz 0x006BFE30
                        W32(c.eax, 0x0u);  // 006BFE2A mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 006BFE30 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 006BFE36 jz 0x006BFE3E
                        W32(c.eax, 0x4E9BC0u);  // 006BFE38 mov dword ptr [eax], 0x4E9BC0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 006BFE3E mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 006BFE44 jz 0x006BFE4C
                        W32(c.eax, 0x0u);  // 006BFE46 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 006BFE4C mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_006BE83F;  // 006BFE52 jz 0x006BE83F
                    W32(c.eax, 0x4E9AA0u);  // 006BFE58 mov dword ptr [eax], 0x4E9AA0
                    return Ret(c);  // 006BFE5E ret
                }
                if (c.eax == 0xCC045C84u) goto loc_006BF471;  // 006BFE64 jz 0x006BF471
                if (c.eax == 0xCC2BACA1u) goto loc_006BEA57;  // 006BFE6F jz 0x006BEA57
    ua = c.eax; ub = 0xCC9734DCu;  // 006BFE75 cmp eax, 0xCC9734DC
                goto loc_006BEB58;  // 006BFE7A jmp 0x006BEB58
            }
            if (c.eax <= 0xCE8A66F4u) {  // 006BFE84 jnbe 0x006BFEAC
                if (c.eax == 0xCE8A66F4u) goto loc_006BE866;  // 006BFE86 jz 0x006BE866
                if (c.eax == 0xCD188953u) goto loc_006BE774;  // 006BFE91 jz 0x006BE774
                if (c.eax == 0xCD84C908u) goto loc_006BE807;  // 006BFE9C jz 0x006BE807
    ua = c.eax; ub = 0xCE29C482u;  // 006BFEA2 cmp eax, 0xCE29C482
                goto loc_006BE805;  // 006BFEA7 jmp 0x006BE805
            }
            if (c.eax == 0xCF1E52A5u) goto loc_006BEB5E;  // 006BFEB1 jz 0x006BEB5E
    ua = c.eax; ub = 0xD1C52A4Fu;  // 006BFEB7 cmp eax, 0xD1C52A4F
            goto loc_006BEA51;  // 006BFEBC jmp 0x006BEA51
        }
        if (c.eax <= 0xD850F89Eu) {  // 006BFEC6 jnbe 0x006BFF10
            if (c.eax == 0xD850F89Eu) goto loc_006C021E;  // 006BFEC8 jz 0x006C021E
            if (c.eax <= 0xD6EAFAD9u) {  // 006BFED3 jnbe 0x006BFEFB
                if (c.eax == 0xD6EAFAD9u) goto loc_006BEA57;  // 006BFED5 jz 0x006BEA57
                if (c.eax == 0xD553F35Au) goto loc_006BE807;  // 006BFEE0 jz 0x006BE807
                if (c.eax == 0xD57E151Du) goto loc_006BEBB1;  // 006BFEEB jz 0x006BEBB1
    ua = c.eax; ub = 0xD66DCF8Cu;  // 006BFEF1 cmp eax, 0xD66DCF8C
                goto loc_006BE805;  // 006BFEF6 jmp 0x006BE805
            }
            if (c.eax == 0xD70ABFB1u) goto loc_006BEA57;  // 006BFF00 jz 0x006BEA57
    ua = c.eax; ub = 0xD82F7174u;  // 006BFF06 cmp eax, 0xD82F7174
            goto loc_006BEAEC;  // 006BFF0B jmp 0x006BEAEC
        }
        if (c.eax <= 0xD91E5C5Bu) {  // 006BFF15 jnbe 0x006BFF3D
            if (c.eax == 0xD91E5C5Bu) goto loc_006BEA57;  // 006BFF17 jz 0x006BEA57
            if (c.eax == 0xD8DBB2BBu) goto loc_006BEA57;  // 006BFF22 jz 0x006BEA57
            if (c.eax == 0xD8E13E71u) goto loc_006BEBB1;  // 006BFF2D jz 0x006BEBB1
    ua = c.eax; ub = 0xD91B375Du;  // 006BFF33 cmp eax, 0xD91B375D
            goto loc_006BF598;  // 006BFF38 jmp 0x006BF598
        }
        if (c.eax == 0xD952B5CFu) goto loc_006BEB5E;  // 006BFF42 jz 0x006BEB5E
    ua = c.eax; ub = 0xDA24DBE7u;  // 006BFF48 cmp eax, 0xDA24DBE7
        goto loc_006BEB58;  // 006BFF4D jmp 0x006BEB58
    }
    if (c.eax <= 0xEC02FC10u) {  // 006BFF57 jnbe 0x006C0117
        if (c.eax == 0xEC02FC10u) goto loc_006BEA57;  // 006BFF5D jz 0x006BEA57
        if (c.eax <= 0xE223C6AAu) {  // 006BFF68 jnbe 0x006C0049
            if (c.eax == 0xE223C6AAu) goto loc_006BE866;  // 006BFF6E jz 0x006BE866
            if (c.eax <= 0xDFE2186Cu) {  // 006BFF79 jnbe 0x006BFFCE
                if (c.eax == 0xDFE2186Cu) goto loc_006BEA57;  // 006BFF7B jz 0x006BEA57
                if (c.eax <= 0xDE065107u) {  // 006BFF86 jnbe 0x006BFFAE
                    if (c.eax == 0xDE065107u) goto loc_006BE807;  // 006BFF88 jz 0x006BE807
                    if (c.eax == 0xDCE273FBu) goto loc_006BEAF2;  // 006BFF93 jz 0x006BEAF2
                    if (c.eax == 0xDD7E1820u) goto loc_006BE807;  // 006BFF9E jz 0x006BE807
    ua = c.eax; ub = 0xDDFA2C42u;  // 006BFFA4 cmp eax, 0xDDFA2C42
                    goto loc_006BEBAB;  // 006BFFA9 jmp 0x006BEBAB
                }
                if (c.eax == 0xDECA7F50u) goto loc_006BE774;  // 006BFFB3 jz 0x006BE774
                if (c.eax == 0xDEDBF624u) goto loc_006BEBB1;  // 006BFFBE jz 0x006BEBB1
    ua = c.eax; ub = 0xDF09FD77u;  // 006BFFC4 cmp eax, 0xDF09FD77
                goto loc_006BE864;  // 006BFFC9 jmp 0x006BE864
            }
            if (c.eax <= 0xE0E46B1Du) {  // 006BFFD3 jnbe 0x006C0034
                if (c.eax == 0xE0E46B1Du) goto loc_006BEA57;  // 006BFFD5 jz 0x006BEA57
                if (c.eax != 0xE057503Bu) {  // 006BFFE0 jz 0x006BFFF7
                    if (c.eax == 0xE0B632E1u) goto loc_006BEF72;  // 006BFFE7 jz 0x006BEF72
    ua = c.eax; ub = 0xE0B632E2u;  // 006BFFED cmp eax, 0xE0B632E2
                    goto loc_006BEF6C;  // 006BFFF2 jmp 0x006BEF6C
                }
                c.eax = R32(c.esp + 0x8u);  // 006BFFF7 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 006BFFFD jz 0x006C0005
                    W32(c.eax, 0x0u);  // 006BFFFF mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 006C0005 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 006C000B jz 0x006C0013
                    W32(c.eax, 0x458F30u);  // 006C000D mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 006C0013 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 006C0019 jz 0x006C0021
                    W32(c.eax, 0x0u);  // 006C001B mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 006C0021 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006BE83F;  // 006C0027 jz 0x006BE83F
                W32(c.eax, 0x458EC0u);  // 006C002D mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 006C0033 ret
            }
            if (c.eax == 0xE104FD5Cu) goto loc_006BE774;  // 006C0039 jz 0x006BE774
    ua = c.eax; ub = 0xE223AAD3u;  // 006C003F cmp eax, 0xE223AAD3
            goto loc_006BE805;  // 006C0044 jmp 0x006BE805
        }
        if (c.eax <= 0xE5D3774Fu) {  // 006C004E jnbe 0x006C00D5
            if (c.eax == 0xE5D3774Fu) goto loc_006BEA57;  // 006C0054 jz 0x006BEA57
            if (c.eax <= 0xE2E8D8A5u) {  // 006C005F jnbe 0x006C0087
                if (c.eax == 0xE2E8D8A5u) goto loc_006BF471;  // 006C0061 jz 0x006BF471
                if (c.eax == 0xE29137E5u) goto loc_006BEBB1;  // 006C006C jz 0x006BEBB1
                if (c.eax == 0xE2A39A33u) goto loc_006BE774;  // 006C0077 jz 0x006BE774
    ua = c.eax; ub = 0xE2C9CCDDu;  // 006C007D cmp eax, 0xE2C9CCDD
                goto loc_006BE805;  // 006C0082 jmp 0x006BE805
            }
            if (c.eax != 0xE337F297u) {  // 006C008C jz 0x006C0098
    ua = c.eax; ub = 0xE33CB884u;  // 006C008E cmp eax, 0xE33CB884
                goto loc_006BEA51;  // 006C0093 jmp 0x006BEA51
            }
            c.eax = R32(c.esp + 0x8u);  // 006C0098 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 006C009E jz 0x006C00A6
                W32(c.eax, 0x0u);  // 006C00A0 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 006C00A6 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 006C00AC jz 0x006C00B4
                W32(c.eax, 0x45E210u);  // 006C00AE mov dword ptr [eax], 0x45E210
            }
            c.eax = R32(c.esp + 0x10u);  // 006C00B4 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 006C00BA jz 0x006C00C2
                W32(c.eax, 0x0u);  // 006C00BC mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 006C00C2 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_006BE83F;  // 006C00C8 jz 0x006BE83F
            W32(c.eax, 0x45E330u);  // 006C00CE mov dword ptr [eax], 0x45E330
            return Ret(c);  // 006C00D4 ret
        }
        if (c.eax <= 0xE6F61FA7u) {  // 006C00DA jnbe 0x006C0102
            if (c.eax == 0xE6F61FA7u) goto loc_006BEA57;  // 006C00DC jz 0x006BEA57
            if (c.eax == 0xE5D3A68Du) goto loc_006BEA57;  // 006C00E7 jz 0x006BEA57
            if (c.eax == 0xE5F891D2u) goto loc_006BE807;  // 006C00F2 jz 0x006BE807
    ua = c.eax; ub = 0xE6F61FA4u;  // 006C00F8 cmp eax, 0xE6F61FA4
            goto loc_006BEA51;  // 006C00FD jmp 0x006BEA51
        }
        if (c.eax == 0xE86F599Au) goto loc_006BEA57;  // 006C0107 jz 0x006BEA57
    ua = c.eax; ub = 0xEA4A313Au;  // 006C010D cmp eax, 0xEA4A313A
        goto loc_006BE805;  // 006C0112 jmp 0x006BE805
    }
    if (c.eax <= 0xEEADF3F2u) {  // 006C011C jnbe 0x006C01CA
        if (c.eax == 0xEEADF3F2u) goto loc_006BEB5E;  // 006C0122 jz 0x006BEB5E
        if (c.eax <= 0xEC2BCFDDu) {  // 006C012D jnbe 0x006C0182
            if (c.eax == 0xEC2BCFDDu) goto loc_006BEA57;  // 006C012F jz 0x006BEA57
            if (c.eax <= 0xEC0A1800u) {  // 006C013A jnbe 0x006C0162
                if (c.eax == 0xEC0A1800u) goto loc_006BE866;  // 006C013C jz 0x006BE866
                if (c.eax == 0xEC05B8E0u) goto loc_006BEA57;  // 006C0147 jz 0x006BEA57
                if (c.eax == 0xEC070BE6u) goto loc_006BE807;  // 006C0152 jz 0x006BE807
    ua = c.eax; ub = 0xEC099BBCu;  // 006C0158 cmp eax, 0xEC099BBC
                goto loc_006BEA51;  // 006C015D jmp 0x006BEA51
            }
            if (c.eax == 0xEC0B8919u) goto loc_006BEA57;  // 006C0167 jz 0x006BEA57
            if (c.eax == 0xEC0BD591u) goto loc_006BEA57;  // 006C0172 jz 0x006BEA57
    ua = c.eax; ub = 0xEC299128u;  // 006C0178 cmp eax, 0xEC299128
            goto loc_006BEBAB;  // 006C017D jmp 0x006BEBAB
        }
        if (c.eax <= 0xEE367AFAu) {  // 006C0187 jnbe 0x006C01B5
            if (c.eax == 0xEE367AFAu) goto loc_006BE807;  // 006C0189 jz 0x006BE807
            if (c.eax == 0xEC5D0F65u) goto loc_006BE807;  // 006C0194 jz 0x006BE807
            if (c.eax == 0xED6F4CCCu) goto loc_006BEBB1;  // 006C019F jz 0x006BEBB1
            if (c.eax != 0xEDC6DDD3u) goto loc_006BE83F;  // 006C01AA jnz 0x006BE83F
            goto loc_006BE89F;  // 006C01B0 jmp 0x006BE89F
        }
        if (c.eax == 0xEE885A52u) goto loc_006BE807;  // 006C01BA jz 0x006BE807
    ua = c.eax; ub = 0xEEAD8089u;  // 006C01C0 cmp eax, 0xEEAD8089
        goto loc_006BEB58;  // 006C01C5 jmp 0x006BEB58
    }
    if (c.eax > 0xF8CB7452u) goto loc_006C025B;  // 006C01CF jnbe 0x006C025B
    if (c.eax == 0xF8CB7452u) goto loc_006BEA57;  // 006C01D5 jz 0x006BEA57
    if (c.eax <= 0xF3B8DCE5u) {  // 006C01E0 jnbe 0x006C0208
        if (c.eax == 0xF3B8DCE5u) goto loc_006BE807;  // 006C01E2 jz 0x006BE807
        if (c.eax == 0xEF260D98u) goto loc_006BE774;  // 006C01ED jz 0x006BE774
        if (c.eax == 0xEF6522F9u) goto loc_006BEB5E;  // 006C01F8 jz 0x006BEB5E
    ua = c.eax; ub = 0xF203DF5Eu;  // 006C01FE cmp eax, 0xF203DF5E
        goto loc_006BEA51;  // 006C0203 jmp 0x006BEA51
    }
    if (c.eax == 0xF56955A1u) goto loc_006BE807;  // 006C020D jz 0x006BE807
    ua = c.eax; ub = 0xF8B8E073u;  // 006C0213 cmp eax, 0xF8B8E073
loc_006C0218:
    if (ua != ub) goto loc_006BE83F;  // 006C0218 jnz 0x006BE83F (the zero flag of the cmp or test before each way in)
loc_006C021E:
    c.eax = R32(c.esp + 0x8u);  // 006C021E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006C0224 jz 0x006C022C
        W32(c.eax, 0x0u);  // 006C0226 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006C022C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006C0232 jz 0x006C023A
        W32(c.eax, 0x458F30u);  // 006C0234 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006C023A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006C0240 jz 0x006C0248
        W32(c.eax, 0x0u);  // 006C0242 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006C0248 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006BE83F;  // 006C024E jz 0x006BE83F
    W32(c.eax, 0x458EC0u);  // 006C0254 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006C025A ret
loc_006C025B:
    if (c.eax <= 0xFD2768EAu) {  // 006C0260 jnbe 0x006C0288
        if (c.eax == 0xFD2768EAu) goto loc_006BE89F;  // 006C0262 jz 0x006BE89F
        if (c.eax == 0xFA79D674u) goto loc_006BEAF2;  // 006C026D jz 0x006BEAF2
        if (c.eax == 0xFA9A8384u) goto loc_006BE807;  // 006C0278 jz 0x006BE807
    ua = c.eax; ub = 0xFBAC8485u;  // 006C027E cmp eax, 0xFBAC8485
        goto loc_006BE805;  // 006C0283 jmp 0x006BE805
    }
    if (c.eax == 0xFD6181BDu) goto loc_006BE807;  // 006C028D jz 0x006BE807
    ua = c.eax; ub = 0xFF7C2A57u;  // 006C0293 cmp eax, 0xFF7C2A57
    goto loc_006BEA51;  // 006C0298 jmp 0x006BEA51
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006BE6E0) { decomp::BroLvl_omaha_beach_LookupThreadInfoByHash(ctx); }
