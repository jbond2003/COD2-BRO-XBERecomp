// script / EILEDORF mission section, agent 1 round 71: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_LookupThreadInfoByHash (00750480): a piece of FUN_0074f270 (+0x1210); the level's script thread for a name hash: its function and arguments written through the out pointers (a search tree of compares); a loop
void BroLvl_eiledorf_LookupThreadInfoByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00750480 mov eax, [esp+0x04]
    if (c.eax > 0x80CAB64Fu) goto loc_007512BB;  // 00750489 jnbe 0x007512BB
    if (c.eax == 0x80CAB64Fu) goto loc_007505C5;  // 0075048F jz 0x007505C5
    if (c.eax > 0x32222D6Eu) goto loc_00750CDA;  // 0075049A jnbe 0x00750CDA
    if (c.eax == 0x32222D6Eu) goto loc_007505C5;  // 007504A0 jz 0x007505C5
    if (c.eax > 0x185CAC5Bu) goto loc_007509ED;  // 007504AB jnbe 0x007509ED
    if (c.eax == 0x185CAC5Bu) goto loc_007505C5;  // 007504B1 jz 0x007505C5
    if (c.eax > 0x95A5675u) goto loc_007507CA;  // 007504BC jnbe 0x007507CA
    if (c.eax == 0x95A5675u) goto loc_00750D85;  // 007504C2 jz 0x00750D85
    if (c.eax > 0x53FE992u) goto loc_007506BD;  // 007504CD jnbe 0x007506BD
    if (c.eax == 0x53FE992u) goto loc_00750680;  // 007504D3 jz 0x00750680
    if (c.eax > 0x398AE8u) goto loc_007505A3;  // 007504DE jnbe 0x007505A3
    if (c.eax == 0x398AE8u) goto loc_0075056A;  // 007504E4 jz 0x0075056A
    if (c.eax <= 0x339844u) {  // 007504EF jnbe 0x00750517
        if (c.eax == 0x339844u) goto loc_00750778;  // 007504F1 jz 0x00750778
        if (c.eax == 0x1B227u) goto loc_007511F8;  // 007504FC jz 0x007511F8
        if (c.eax == 0x30B1C2u) goto loc_007506FC;  // 00750507 jz 0x007506FC
    ua = c.eax; ub = 0x325B53u;  // 0075050D cmp eax, 0x325B53
        goto loc_007506F6;  // 00750512 jmp 0x007506F6
    }
    if (c.eax == 0x382B25u) goto loc_007505C5;  // 0075051C jz 0x007505C5
    ua = c.eax; ub = 0x38B194u;  // 00750522 cmp eax, 0x38B194
loc_00750527:
    if (ua != ub) goto loc_007505FD;  // 00750527 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_0075052D:
    c.eax = R32(c.esp + 0x8u);  // 0075052D mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750533 jz 0x0075053B
        W32(c.eax, 0x0u);  // 00750535 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0075053B mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750541 jz 0x00750549
        W32(c.eax, 0x458F30u);  // 00750543 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00750549 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0075054F jz 0x00750557
        W32(c.eax, 0x0u);  // 00750551 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750557 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 0075055D jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00750563 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00750569 ret
loc_0075056A:
    c.eax = R32(c.esp + 0x8u);  // 0075056A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750570 jz 0x00750578
        W32(c.eax, 0x0u);  // 00750572 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750578 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0075057E jz 0x00750586
        W32(c.eax, 0x458F30u);  // 00750580 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00750586 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0075058C jz 0x00750594
        W32(c.eax, 0x0u);  // 0075058E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750594 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 0075059A jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 0075059C mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007505A2 ret
loc_007505A3:
    if (c.eax > 0x2F1DFC6u) goto loc_00750639;  // 007505A8 jnbe 0x00750639
    if (c.eax == 0x2F1DFC6u) goto loc_007505C5;  // 007505AE jz 0x007505C5
    if (c.eax == 0x1757A0Eu) goto loc_00750600;  // 007505B5 jz 0x00750600
    if (c.eax == 0x26E8E55u) goto loc_007505C5;  // 007505BC jz 0x007505C5
    ua = c.eax; ub = 0x2D62A20u;  // 007505BE cmp eax, 0x2D62A20
loc_007505C3:
    if (ua != ub) goto loc_007505FD;  // 007505C3 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_007505C5:
    c.eax = R32(c.esp + 0x8u);  // 007505C5 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007505CB jz 0x007505D3
        W32(c.eax, 0x11DA60u);  // 007505CD mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 007505D3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007505D9 jz 0x007505E1
        W32(c.eax, 0x458F30u);  // 007505DB mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007505E1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007505E7 jz 0x007505EF
        W32(c.eax, 0x11DA70u);  // 007505E9 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 007505EF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007505F5 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 007505F7 mov dword ptr [eax], 0x458EC0
loc_007505FD:
    return Ret(c);  // 007505FD ret
loc_007505FE:
    if (ua != ub) goto loc_007505FD;  // 007505FE jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_00750600:
    c.eax = R32(c.esp + 0x8u);  // 00750600 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750606 jz 0x0075060E
        W32(c.eax, 0x11DA40u);  // 00750608 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 0075060E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750614 jz 0x0075061C
        W32(c.eax, 0x458ED0u);  // 00750616 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 0075061C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00750622 jz 0x0075062A
        W32(c.eax, 0x11DA90u);  // 00750624 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 0075062A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00750630 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00750632 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00750638 ret
loc_00750639:
    if (c.eax == 0x3375C37u) goto loc_007505C5;  // 0075063E jz 0x007505C5
    ua = c.eax; ub = 0x5374CC6u;  // 00750640 cmp eax, 0x5374CC6
loc_00750645:
    if (ua != ub) goto loc_007505FD;  // 00750645 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_00750647:
    c.eax = R32(c.esp + 0x8u);  // 00750647 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0075064D jz 0x00750655
        W32(c.eax, 0x0u);  // 0075064F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750655 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0075065B jz 0x00750663
        W32(c.eax, 0x458F30u);  // 0075065D mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00750663 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00750669 jz 0x00750671
        W32(c.eax, 0x0u);  // 0075066B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750671 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00750677 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00750679 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0075067F ret
loc_00750680:
    c.eax = R32(c.esp + 0x8u);  // 00750680 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750686 jz 0x0075068E
        W32(c.eax, 0x0u);  // 00750688 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0075068E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750694 jz 0x0075069C
        W32(c.eax, 0x45E600u);  // 00750696 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 0075069C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007506A2 jz 0x007506AA
        W32(c.eax, 0x0u);  // 007506A4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007506AA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007506B0 jz 0x007505FD
    W32(c.eax, 0x45E660u);  // 007506B6 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 007506BC ret
loc_007506BD:
    if (c.eax > 0x6F63273u) goto loc_0075074A;  // 007506C2 jnbe 0x0075074A
    if (c.eax == 0x6F63273u) goto loc_007505C5;  // 007506C8 jz 0x007505C5
    if (c.eax > 0x5D2529Au) goto loc_00750739;  // 007506D3 jnbe 0x00750739
    if (c.eax == 0x5D2529Au) goto loc_00751B39;  // 007506D5 jz 0x00751B39
    if (c.eax == 0x5903940u) goto loc_007505C5;  // 007506E0 jz 0x007505C5
    if (c.eax == 0x5A82FEDu) goto loc_007505C5;  // 007506EB jz 0x007505C5
    ua = c.eax; ub = 0x5C4CEB7u;  // 007506F1 cmp eax, 0x5C4CEB7
loc_007506F6:
    if (ua != ub) goto loc_007505FD;  // 007506F6 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_007506FC:
    c.eax = R32(c.esp + 0x8u);  // 007506FC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750702 jz 0x0075070A
        W32(c.eax, 0x0u);  // 00750704 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0075070A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750710 jz 0x00750718
        W32(c.eax, 0x45CFD0u);  // 00750712 mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 00750718 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0075071E jz 0x00750726
        W32(c.eax, 0x0u);  // 00750720 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750726 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 0075072C jz 0x007505FD
    W32(c.eax, 0x45E330u);  // 00750732 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00750738 ret
loc_00750739:
    if (c.eax == 0x605894Eu) goto loc_007506FC;  // 0075073E jz 0x007506FC
    ua = c.eax; ub = 0x62BEA65u;  // 00750740 cmp eax, 0x62BEA65
    goto loc_00751B33;  // 00750745 jmp 0x00751B33
loc_0075074A:
    if (c.eax > 0x7355C08u) goto loc_007507B5;  // 0075074F jnbe 0x007507B5
    if (c.eax == 0x7355C08u) goto loc_00750600;  // 00750751 jz 0x00750600
    if (c.eax == 0x70009E5u) goto loc_00750600;  // 0075075C jz 0x00750600
    if (c.eax == 0x70B8A34u) goto loc_007505C5;  // 00750767 jz 0x007505C5
    ua = c.eax; ub = 0x718B2C3u;  // 0075076D cmp eax, 0x718B2C3
loc_00750772:
    if (ua != ub) goto loc_007505FD;  // 00750772 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_00750778:
    c.eax = R32(c.esp + 0x8u);  // 00750778 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0075077E jz 0x00750786
        W32(c.eax, 0x0u);  // 00750780 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750786 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0075078C jz 0x00750794
        W32(c.eax, 0x458E20u);  // 0075078E mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 00750794 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0075079A jz 0x007507A2
        W32(c.eax, 0x0u);  // 0075079C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007507A2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007507A8 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 007507AE mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007507B4 ret
loc_007507B5:
    if (c.eax == 0x86550BEu) goto loc_007505C5;  // 007507BA jz 0x007505C5
    ua = c.eax; ub = 0x881AAD6u;  // 007507C0 cmp eax, 0x881AAD6
    goto loc_007505C3;  // 007507C5 jmp 0x007505C3
loc_007507CA:
    if (c.eax > 0xFEDDBEAu) goto loc_007508E1;  // 007507CF jnbe 0x007508E1
    if (c.eax == 0xFEDDBEAu) goto loc_007505C5;  // 007507D5 jz 0x007505C5
    if (c.eax > 0xCCEE5C1u) goto loc_00750860;  // 007507E0 jnbe 0x00750860
    if (c.eax == 0xCCEE5C1u) goto loc_00750823;  // 007507E2 jz 0x00750823
    if (c.eax <= 0xBFD0E20u) {  // 007507E9 jnbe 0x0075080D
        if (c.eax == 0xBFD0E20u) goto loc_007505C5;  // 007507EB jz 0x007505C5
        if (c.eax == 0xAA8C328u) goto loc_00750778;  // 007507F6 jz 0x00750778
        if (c.eax == 0xAEDCB08u) goto loc_00751B39;  // 007507FD jz 0x00751B39
    ua = c.eax; ub = 0xBC3EFC4u;  // 00750803 cmp eax, 0xBC3EFC4
        goto loc_007505C3;  // 00750808 jmp 0x007505C3
    }
    if (c.eax == 0xC4D3FA0u) goto loc_00751B39;  // 00750812 jz 0x00751B39
    ua = c.eax; ub = 0xCA29C7Fu;  // 00750818 cmp eax, 0xCA29C7F
loc_0075081D:
    if (ua != ub) goto loc_007505FD;  // 0075081D jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_00750823:
    c.eax = R32(c.esp + 0x8u);  // 00750823 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750829 jz 0x00750831
        W32(c.eax, 0x0u);  // 0075082B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750831 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750837 jz 0x0075083F
        W32(c.eax, 0x458F30u);  // 00750839 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0075083F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00750845 jz 0x0075084D
        W32(c.eax, 0x0u);  // 00750847 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0075084D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00750853 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00750859 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0075085F ret
loc_00750860:
    if (c.eax > 0xE625B35u) goto loc_007508CC;  // 00750865 jnbe 0x007508CC
    if (c.eax == 0xE625B35u) goto loc_007505C5;  // 00750867 jz 0x007505C5
    if (c.eax == 0xD60FB3Du) goto loc_0075088F;  // 00750872 jz 0x0075088F
    if (c.eax == 0xE22C955u) goto loc_007505C5;  // 00750879 jz 0x007505C5
    ua = c.eax; ub = 0xE297820u;  // 0075087F cmp eax, 0xE297820
    goto loc_007505C3;  // 00750884 jmp 0x007505C3
loc_00750889:
    if (ua != ub) goto loc_007505FD;  // 00750889 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_0075088F:
    c.eax = R32(c.esp + 0x8u);  // 0075088F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750895 jz 0x0075089D
        W32(c.eax, 0x0u);  // 00750897 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0075089D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007508A3 jz 0x007508AB
        W32(c.eax, 0x458F30u);  // 007508A5 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007508AB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007508B1 jz 0x007508B9
        W32(c.eax, 0x0u);  // 007508B3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007508B9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007508BF jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 007508C5 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007508CB ret
loc_007508CC:
    if (c.eax == 0xF865995u) goto loc_007505C5;  // 007508D1 jz 0x007505C5
    ua = c.eax; ub = 0xFC14A52u;  // 007508D7 cmp eax, 0xFC14A52
    goto loc_00750772;  // 007508DC jmp 0x00750772
loc_007508E1:
    if (c.eax <= 0x1666E7CFu) {  // 007508E6 jnbe 0x0075096D
        if (c.eax == 0x1666E7CFu) goto loc_00750600;  // 007508EC jz 0x00750600
        if (c.eax <= 0x147BEB00u) {  // 007508F7 jnbe 0x00750958
            if (c.eax == 0x147BEB00u) goto loc_007505C5;  // 007508F9 jz 0x007505C5
            if (c.eax != 0x12993A44u) {  // 00750904 jz 0x0075091B
                if (c.eax == 0x14264808u) goto loc_00750600;  // 0075090B jz 0x00750600
    ua = c.eax; ub = 0x142A3D9Eu;  // 00750911 cmp eax, 0x142A3D9E
                goto loc_00751B33;  // 00750916 jmp 0x00751B33
            }
            c.eax = R32(c.esp + 0x8u);  // 0075091B mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00750921 jz 0x00750929
                W32(c.eax, 0x0u);  // 00750923 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00750929 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 0075092F jz 0x00750937
                W32(c.eax, 0x45BC20u);  // 00750931 mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 00750937 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 0075093D jz 0x00750945
                W32(c.eax, 0x0u);  // 0075093F mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00750945 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_007505FD;  // 0075094B jz 0x007505FD
            W32(c.eax, 0x45BC80u);  // 00750951 mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 00750957 ret
        }
        if (c.eax == 0x14B95ADAu) goto loc_00750778;  // 0075095D jz 0x00750778
    ua = c.eax; ub = 0x16246D58u;  // 00750963 cmp eax, 0x16246D58
        goto loc_007505C3;  // 00750968 jmp 0x007505C3
    }
    if (c.eax <= 0x1751689Cu) {  // 00750972 jnbe 0x0075099A
        if (c.eax == 0x1751689Cu) goto loc_007505C5;  // 00750974 jz 0x007505C5
        if (c.eax == 0x166FE566u) goto loc_00750600;  // 0075097F jz 0x00750600
        if (c.eax == 0x16E6CF7Eu) goto loc_00751B39;  // 0075098A jz 0x00751B39
    ua = c.eax; ub = 0x17138232u;  // 00750990 cmp eax, 0x17138232
        goto loc_00751B33;  // 00750995 jmp 0x00751B33
    }
    if (c.eax == 0x175567A8u) goto loc_00750823;  // 0075099F jz 0x00750823
    if (c.eax != 0x1791F035u) goto loc_007505FD;  // 007509AA jnz 0x007505FD
    c.eax = R32(c.esp + 0x8u);  // 007509B0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007509B6 jz 0x007509BE
        W32(c.eax, 0x0u);  // 007509B8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007509BE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007509C4 jz 0x007509CC
        W32(c.eax, 0x45E150u);  // 007509C6 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 007509CC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007509D2 jz 0x007509DA
        W32(c.eax, 0x0u);  // 007509D4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007509DA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007509E0 jz 0x007505FD
    W32(c.eax, 0x45E330u);  // 007509E6 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007509EC ret
loc_007509ED:
    if (c.eax <= 0x230139DEu) {  // 007509F2 jnbe 0x00750B31
        if (c.eax == 0x230139DEu) goto loc_0075052D;  // 007509F8 jz 0x0075052D
        if (c.eax <= 0x1EA97196u) {  // 00750A03 jnbe 0x00750AA0
            if (c.eax == 0x1EA97196u) goto loc_00750778;  // 00750A09 jz 0x00750778
            if (c.eax <= 0x1AA720D8u) {  // 00750A14 jnbe 0x00750A5E
                if (c.eax == 0x1AA720D8u) goto loc_007505C5;  // 00750A16 jz 0x007505C5
                if (c.eax <= 0x19738AF8u) {  // 00750A21 jnbe 0x00750A49
                    if (c.eax == 0x19738AF8u) goto loc_00750778;  // 00750A23 jz 0x00750778
                    if (c.eax == 0x185DADCAu) goto loc_00750778;  // 00750A2E jz 0x00750778
                    if (c.eax == 0x18B0887Bu) goto loc_00750778;  // 00750A39 jz 0x00750778
    ua = c.eax; ub = 0x18CD6AF8u;  // 00750A3F cmp eax, 0x18CD6AF8
                    goto loc_007505C3;  // 00750A44 jmp 0x007505C3
                }
                if (c.eax == 0x19A3D654u) goto loc_00750778;  // 00750A4E jz 0x00750778
    ua = c.eax; ub = 0x1A7E7545u;  // 00750A54 cmp eax, 0x1A7E7545
                goto loc_00751B33;  // 00750A59 jmp 0x00751B33
            }
            if (c.eax <= 0x1DE0C645u) {  // 00750A63 jnbe 0x00750A8B
                if (c.eax == 0x1DE0C645u) goto loc_00750823;  // 00750A65 jz 0x00750823
                if (c.eax == 0x1CC418A4u) goto loc_00751B39;  // 00750A70 jz 0x00751B39
                if (c.eax == 0x1CC76848u) goto loc_00751B39;  // 00750A7B jz 0x00751B39
    ua = c.eax; ub = 0x1CCAAAF3u;  // 00750A81 cmp eax, 0x1CCAAAF3
                goto loc_007505C3;  // 00750A86 jmp 0x007505C3
            }
            if (c.eax == 0x1E0D2E88u) goto loc_00751B39;  // 00750A90 jz 0x00751B39
    ua = c.eax; ub = 0x1E46F957u;  // 00750A96 cmp eax, 0x1E46F957
            goto loc_00750772;  // 00750A9B jmp 0x00750772
        }
        if (c.eax <= 0x22282CA0u) {  // 00750AA5 jnbe 0x00750AEF
            if (c.eax == 0x22282CA0u) goto loc_00751B39;  // 00750AA7 jz 0x00751B39
            if (c.eax <= 0x210B183Cu) {  // 00750AB2 jnbe 0x00750ADA
                if (c.eax == 0x210B183Cu) goto loc_00751B39;  // 00750AB4 jz 0x00751B39
                if (c.eax == 0x1EE3F374u) goto loc_007505C5;  // 00750ABF jz 0x007505C5
                if (c.eax == 0x1FBF2135u) goto loc_00751B39;  // 00750ACA jz 0x00751B39
    ua = c.eax; ub = 0x20B11EFCu;  // 00750AD0 cmp eax, 0x20B11EFC
                goto loc_007505C3;  // 00750AD5 jmp 0x007505C3
            }
            if (c.eax == 0x217D7784u) goto loc_00750778;  // 00750ADF jz 0x00750778
    ua = c.eax; ub = 0x2181000Bu;  // 00750AE5 cmp eax, 0x2181000B
            goto loc_0075081D;  // 00750AEA jmp 0x0075081D
        }
        if (c.eax <= 0x22950D34u) {  // 00750AF4 jnbe 0x00750B1C
            if (c.eax == 0x22950D34u) goto loc_00751B39;  // 00750AF6 jz 0x00751B39
            if (c.eax == 0x2263CE3Du) goto loc_007505C5;  // 00750B01 jz 0x007505C5
            if (c.eax == 0x2266F963u) goto loc_007505C5;  // 00750B0C jz 0x007505C5
    ua = c.eax; ub = 0x227464A0u;  // 00750B12 cmp eax, 0x227464A0
            goto loc_007505C3;  // 00750B17 jmp 0x007505C3
        }
        if (c.eax == 0x2297B461u) goto loc_00750600;  // 00750B21 jz 0x00750600
    ua = c.eax; ub = 0x22CB4CDDu;  // 00750B27 cmp eax, 0x22CB4CDD
        goto loc_00751B33;  // 00750B2C jmp 0x00751B33
    }
    if (c.eax <= 0x2CD69A2Au) {  // 00750B36 jnbe 0x00750C10
        if (c.eax != 0x2CD69A2Au) {  // 00750B3C jz 0x00750BD3
            if (c.eax <= 0x27ED5A85u) {  // 00750B47 jnbe 0x00750B91
                if (c.eax == 0x27ED5A85u) goto loc_007505C5;  // 00750B49 jz 0x007505C5
                if (c.eax <= 0x262B2A4Bu) {  // 00750B54 jnbe 0x00750B7C
                    if (c.eax == 0x262B2A4Bu) goto loc_00750778;  // 00750B56 jz 0x00750778
                    if (c.eax == 0x236FC839u) goto loc_0075088F;  // 00750B61 jz 0x0075088F
                    if (c.eax == 0x257ACBA4u) goto loc_007505C5;  // 00750B6C jz 0x007505C5
    ua = c.eax; ub = 0x25BF26C6u;  // 00750B72 cmp eax, 0x25BF26C6
                    goto loc_007505FE;  // 00750B77 jmp 0x007505FE
                }
                if (c.eax == 0x2663B762u) goto loc_007505C5;  // 00750B81 jz 0x007505C5
    ua = c.eax; ub = 0x27CC2178u;  // 00750B87 cmp eax, 0x27CC2178
                goto loc_00750889;  // 00750B8C jmp 0x00750889
            }
            if (c.eax <= 0x28CE30A6u) {  // 00750B96 jnbe 0x00750BBE
                if (c.eax == 0x28CE30A6u) goto loc_00751B39;  // 00750B98 jz 0x00751B39
                if (c.eax == 0x27F6BBD8u) goto loc_007505C5;  // 00750BA3 jz 0x007505C5
                if (c.eax == 0x2861269Au) goto loc_007505C5;  // 00750BAE jz 0x007505C5
    ua = c.eax; ub = 0x28667A5Bu;  // 00750BB4 cmp eax, 0x28667A5B
                goto loc_00750889;  // 00750BB9 jmp 0x00750889
            }
            if (c.eax == 0x2A11980Eu) goto loc_00751B39;  // 00750BC3 jz 0x00751B39
    ua = c.eax; ub = 0x2AFA5406u;  // 00750BC9 cmp eax, 0x2AFA5406
            goto loc_0075081D;  // 00750BCE jmp 0x0075081D
        }
        c.eax = R32(c.esp + 0x8u);  // 00750BD3 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00750BD9 jz 0x00750BE1
            W32(c.eax, 0x0u);  // 00750BDB mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00750BE1 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00750BE7 jz 0x00750BEF
            W32(c.eax, 0x45E270u);  // 00750BE9 mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 00750BEF mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00750BF5 jz 0x00750BFD
            W32(c.eax, 0x0u);  // 00750BF7 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00750BFD mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007505FD;  // 00750C03 jz 0x007505FD
        W32(c.eax, 0x45E330u);  // 00750C09 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 00750C0F ret
    }
    if (c.eax <= 0x2EECEFB8u) {  // 00750C15 jnbe 0x00750C5F
        if (c.eax == 0x2EECEFB8u) goto loc_00750778;  // 00750C17 jz 0x00750778
        if (c.eax <= 0x2DAE9972u) {  // 00750C22 jnbe 0x00750C4A
            if (c.eax == 0x2DAE9972u) goto loc_00751B39;  // 00750C24 jz 0x00751B39
            if (c.eax == 0x2CDBAAD4u) goto loc_00750778;  // 00750C2F jz 0x00750778
            if (c.eax == 0x2D4A70B5u) goto loc_00750600;  // 00750C3A jz 0x00750600
    ua = c.eax; ub = 0x2D7DB3F6u;  // 00750C40 cmp eax, 0x2D7DB3F6
            goto loc_00750527;  // 00750C45 jmp 0x00750527
        }
        if (c.eax == 0x2DF5BA35u) goto loc_007505C5;  // 00750C4F jz 0x007505C5
    ua = c.eax; ub = 0x2EBDBC24u;  // 00750C55 cmp eax, 0x2EBDBC24
        goto loc_007505C3;  // 00750C5A jmp 0x007505C3
    }
    if (c.eax <= 0x2F68C7A5u) {  // 00750C64 jnbe 0x00750CC5
        if (c.eax == 0x2F68C7A5u) goto loc_0075088F;  // 00750C66 jz 0x0075088F
        if (c.eax == 0x2F2D9764u) goto loc_007505C5;  // 00750C71 jz 0x007505C5
        if (c.eax != 0x2F31323Bu) {  // 00750C7C jz 0x00750C88
    ua = c.eax; ub = 0x2F66B4D8u;  // 00750C7E cmp eax, 0x2F66B4D8
            goto loc_007505C3;  // 00750C83 jmp 0x007505C3
        }
        c.eax = R32(c.esp + 0x8u);  // 00750C88 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00750C8E jz 0x00750C96
            W32(c.eax, 0x0u);  // 00750C90 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00750C96 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00750C9C jz 0x00750CA4
            W32(c.eax, 0x458F30u);  // 00750C9E mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 00750CA4 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00750CAA jz 0x00750CB2
            W32(c.eax, 0x0u);  // 00750CAC mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00750CB2 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007505FD;  // 00750CB8 jz 0x007505FD
        W32(c.eax, 0x458EC0u);  // 00750CBE mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 00750CC4 ret
    }
    if (c.eax == 0x30248704u) goto loc_0075052D;  // 00750CCA jz 0x0075052D
    ua = c.eax; ub = 0x31AAF853u;  // 00750CD0 cmp eax, 0x31AAF853
    goto loc_00750889;  // 00750CD5 jmp 0x00750889
loc_00750CDA:
    if (c.eax > 0x65637EE2u) goto loc_00750FD8;  // 00750CDF jnbe 0x00750FD8
    if (c.eax == 0x65637EE2u) goto loc_00751E6E;  // 00750CE5 jz 0x00751E6E
    if (c.eax > 0x4C9E9556u) goto loc_00750E68;  // 00750CF0 jnbe 0x00750E68
    if (c.eax == 0x4C9E9556u) goto loc_0075088F;  // 00750CF6 jz 0x0075088F
    if (c.eax > 0x3FD9BE84u) goto loc_00750DD7;  // 00750D01 jnbe 0x00750DD7
    if (c.eax == 0x3FD9BE84u) goto loc_00750823;  // 00750D07 jz 0x00750823
    if (c.eax <= 0x35F3ABC6u) {  // 00750D12 jnbe 0x00750D5C
        if (c.eax == 0x35F3ABC6u) goto loc_00751B39;  // 00750D14 jz 0x00751B39
        if (c.eax <= 0x34314719u) {  // 00750D1F jnbe 0x00750D47
            if (c.eax == 0x34314719u) goto loc_00750778;  // 00750D21 jz 0x00750778
            if (c.eax == 0x32292CF8u) goto loc_007505C5;  // 00750D2C jz 0x007505C5
            if (c.eax == 0x33197128u) goto loc_00751B39;  // 00750D37 jz 0x00751B39
    ua = c.eax; ub = 0x33A4EA6Cu;  // 00750D3D cmp eax, 0x33A4EA6C
            goto loc_007505C3;  // 00750D42 jmp 0x007505C3
        }
        if (c.eax == 0x358AD77Bu) goto loc_00750823;  // 00750D4C jz 0x00750823
    ua = c.eax; ub = 0x35EE66AFu;  // 00750D52 cmp eax, 0x35EE66AF
        goto loc_007505FE;  // 00750D57 jmp 0x007505FE
    }
    if (c.eax > 0x3BFCF651u) goto loc_00750DC2;  // 00750D61 jnbe 0x00750DC2
    if (c.eax == 0x3BFCF651u) goto loc_00751B39;  // 00750D63 jz 0x00751B39
    if (c.eax == 0x380A75C4u) goto loc_007505C5;  // 00750D6E jz 0x007505C5
    if (c.eax == 0x384AD510u) goto loc_00750D85;  // 00750D79 jz 0x00750D85
    ua = c.eax; ub = 0x3873520Au;  // 00750D7B cmp eax, 0x3873520A
    goto loc_007505FE;  // 00750D80 jmp 0x007505FE
loc_00750D85:
    c.eax = R32(c.esp + 0x8u);  // 00750D85 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750D8B jz 0x00750D93
        W32(c.eax, 0x0u);  // 00750D8D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750D93 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750D99 jz 0x00750DA1
        W32(c.eax, 0x458F30u);  // 00750D9B mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00750DA1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00750DA7 jz 0x00750DAF
        W32(c.eax, 0x0u);  // 00750DA9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750DAF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00750DB5 jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00750DBB mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00750DC1 ret
loc_00750DC2:
    if (c.eax == 0x3D130364u) goto loc_0075052D;  // 00750DC7 jz 0x0075052D
    ua = c.eax; ub = 0x3DBA7DEAu;  // 00750DCD cmp eax, 0x3DBA7DEA
    goto loc_007505FE;  // 00750DD2 jmp 0x007505FE
loc_00750DD7:
    if (c.eax <= 0x474F5086u) {  // 00750DDC jnbe 0x00750E26
        if (c.eax == 0x474F5086u) goto loc_00750647;  // 00750DDE jz 0x00750647
        if (c.eax <= 0x42F377F3u) {  // 00750DE9 jnbe 0x00750E11
            if (c.eax == 0x42F377F3u) goto loc_00750823;  // 00750DEB jz 0x00750823
            if (c.eax == 0x41A569D7u) goto loc_00750600;  // 00750DF6 jz 0x00750600
            if (c.eax == 0x41A849D7u) goto loc_00751B39;  // 00750E01 jz 0x00751B39
    ua = c.eax; ub = 0x4225D5C5u;  // 00750E07 cmp eax, 0x4225D5C5
            goto loc_00750889;  // 00750E0C jmp 0x00750889
        }
        if (c.eax == 0x460BF109u) goto loc_007505C5;  // 00750E16 jz 0x007505C5
    ua = c.eax; ub = 0x46861906u;  // 00750E1C cmp eax, 0x46861906
        goto loc_00751B33;  // 00750E21 jmp 0x00751B33
    }
    if (c.eax <= 0x4B1FAFE5u) {  // 00750E2B jnbe 0x00750E53
        if (c.eax == 0x4B1FAFE5u) goto loc_007505C5;  // 00750E2D jz 0x007505C5
        if (c.eax == 0x484FD687u) goto loc_007505C5;  // 00750E38 jz 0x007505C5
        if (c.eax == 0x4A3B5A6Cu) goto loc_007505C5;  // 00750E43 jz 0x007505C5
    ua = c.eax; ub = 0x4AF51227u;  // 00750E49 cmp eax, 0x4AF51227
        goto loc_007505C3;  // 00750E4E jmp 0x007505C3
    }
    if (c.eax == 0x4C5A47B9u) goto loc_007505C5;  // 00750E58 jz 0x007505C5
    ua = c.eax; ub = 0x4C7E3571u;  // 00750E5E cmp eax, 0x4C7E3571
    goto loc_007505C3;  // 00750E63 jmp 0x007505C3
loc_00750E68:
    if (c.eax > 0x599FDCF6u) goto loc_00750F47;  // 00750E6D jnbe 0x00750F47
    if (c.eax == 0x599FDCF6u) goto loc_007505C5;  // 00750E73 jz 0x007505C5
    if (c.eax > 0x521B4BF0u) goto loc_00750F05;  // 00750E7E jnbe 0x00750F05
    if (c.eax == 0x521B4BF0u) goto loc_007505C5;  // 00750E84 jz 0x007505C5
    if (c.eax <= 0x4F7C0A56u) {  // 00750E8F jnbe 0x00750EB7
        if (c.eax == 0x4F7C0A56u) goto loc_007513CA;  // 00750E91 jz 0x007513CA
        if (c.eax == 0x4CED49F6u) goto loc_007506FC;  // 00750E9C jz 0x007506FC
        if (c.eax == 0x4D917BA7u) goto loc_007505C5;  // 00750EA7 jz 0x007505C5
    ua = c.eax; ub = 0x4DE32B74u;  // 00750EAD cmp eax, 0x4DE32B74
        goto loc_0075081D;  // 00750EB2 jmp 0x0075081D
    }
    if (c.eax == 0x512D9463u) goto loc_00750EC8;  // 00750EBC jz 0x00750EC8
    ua = c.eax; ub = 0x515816FAu;  // 00750EBE cmp eax, 0x515816FA
    goto loc_007505FE;  // 00750EC3 jmp 0x007505FE
loc_00750EC8:
    c.eax = R32(c.esp + 0x8u);  // 00750EC8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00750ECE jz 0x00750ED6
        W32(c.eax, 0x0u);  // 00750ED0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00750ED6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00750EDC jz 0x00750EE4
        W32(c.eax, 0x45E1B0u);  // 00750EDE mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00750EE4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00750EEA jz 0x00750EF2
        W32(c.eax, 0x0u);  // 00750EEC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00750EF2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00750EF8 jz 0x007505FD
    W32(c.eax, 0x45E330u);  // 00750EFE mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00750F04 ret
loc_00750F05:
    if (c.eax <= 0x55576ED6u) {  // 00750F0A jnbe 0x00750F32
        if (c.eax == 0x55576ED6u) goto loc_00751B39;  // 00750F0C jz 0x00751B39
        if (c.eax == 0x54E90118u) goto loc_007505C5;  // 00750F17 jz 0x007505C5
        if (c.eax == 0x552CFCABu) goto loc_00750778;  // 00750F22 jz 0x00750778
    ua = c.eax; ub = 0x5553515Du;  // 00750F28 cmp eax, 0x5553515D
        goto loc_00750889;  // 00750F2D jmp 0x00750889
    }
    if (c.eax == 0x56AED3DAu) goto loc_007505C5;  // 00750F37 jz 0x007505C5
    ua = c.eax; ub = 0x58489939u;  // 00750F3D cmp eax, 0x58489939
    goto loc_00751B33;  // 00750F42 jmp 0x00751B33
loc_00750F47:
    if (c.eax <= 0x6067ECE3u) {  // 00750F4C jnbe 0x00750F96
        if (c.eax == 0x6067ECE3u) goto loc_007505C5;  // 00750F4E jz 0x007505C5
        if (c.eax <= 0x5F01D656u) {  // 00750F59 jnbe 0x00750F81
            if (c.eax == 0x5F01D656u) goto loc_007505C5;  // 00750F5B jz 0x007505C5
            if (c.eax == 0x59CB9DD1u) goto loc_00750823;  // 00750F66 jz 0x00750823
            if (c.eax == 0x5CD3D8B8u) goto loc_007505C5;  // 00750F71 jz 0x007505C5
    ua = c.eax; ub = 0x5E1A2A0Cu;  // 00750F77 cmp eax, 0x5E1A2A0C
            goto loc_007505C3;  // 00750F7C jmp 0x007505C3
        }
        if (c.eax == 0x60046515u) goto loc_007505C5;  // 00750F86 jz 0x007505C5
    ua = c.eax; ub = 0x602384D4u;  // 00750F8C cmp eax, 0x602384D4
        goto loc_00750772;  // 00750F91 jmp 0x00750772
    }
    if (c.eax <= 0x629AFC27u) {  // 00750F9B jnbe 0x00750FC3
        if (c.eax == 0x629AFC27u) goto loc_007505C5;  // 00750F9D jz 0x007505C5
        if (c.eax == 0x60A41C54u) goto loc_007505C5;  // 00750FA8 jz 0x007505C5
        if (c.eax == 0x60D7DF22u) goto loc_007505C5;  // 00750FB3 jz 0x007505C5
    ua = c.eax; ub = 0x62271501u;  // 00750FB9 cmp eax, 0x62271501
        goto loc_007505C3;  // 00750FBE jmp 0x007505C3
    }
    if (c.eax == 0x644536D0u) goto loc_007505C5;  // 00750FC8 jz 0x007505C5
    ua = c.eax; ub = 0x64D387A6u;  // 00750FCE cmp eax, 0x64D387A6
    goto loc_00751B33;  // 00750FD3 jmp 0x00751B33
loc_00750FD8:
    if (c.eax <= 0x75F8CAEAu) {  // 00750FDD jnbe 0x00751155
        if (c.eax == 0x75F8CAEAu) goto loc_00751B39;  // 00750FE3 jz 0x00751B39
        if (c.eax <= 0x6DCB7C56u) {  // 00750FEE jnbe 0x007510C4
            if (c.eax == 0x6DCB7C56u) goto loc_00750647;  // 00750FF4 jz 0x00750647
            if (c.eax <= 0x6937C3B9u) {  // 00750FFF jnbe 0x00751049
                if (c.eax == 0x6937C3B9u) goto loc_00750600;  // 00751001 jz 0x00750600
                if (c.eax <= 0x66DB43F0u) {  // 0075100C jnbe 0x00751034
                    if (c.eax == 0x66DB43F0u) goto loc_00750600;  // 0075100E jz 0x00750600
                    if (c.eax == 0x6671D055u) goto loc_0075088F;  // 00751019 jz 0x0075088F
                    if (c.eax == 0x66973BEEu) goto loc_0075052D;  // 00751024 jz 0x0075052D
    ua = c.eax; ub = 0x66A44409u;  // 0075102A cmp eax, 0x66A44409
                    goto loc_00750527;  // 0075102F jmp 0x00750527
                }
                if (c.eax == 0x677E856Bu) goto loc_00750EC8;  // 00751039 jz 0x00750EC8
    ua = c.eax; ub = 0x682EA6E9u;  // 0075103F cmp eax, 0x682EA6E9
                goto loc_00750527;  // 00751044 jmp 0x00750527
            }
            if (c.eax <= 0x6C663F49u) {  // 0075104E jnbe 0x007510AF
                if (c.eax == 0x6C663F49u) goto loc_00750600;  // 00751050 jz 0x00750600
                if (c.eax == 0x6A80EC39u) goto loc_00750600;  // 0075105B jz 0x00750600
                if (c.eax != 0x6BD99ABBu) {  // 00751066 jz 0x00751072
    ua = c.eax; ub = 0x6C663E5Fu;  // 00751068 cmp eax, 0x6C663E5F
                    goto loc_007505FE;  // 0075106D jmp 0x007505FE
                }
                c.eax = R32(c.esp + 0x8u);  // 00751072 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00751078 jz 0x00751080
                    W32(c.eax, 0x0u);  // 0075107A mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00751080 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00751086 jz 0x0075108E
                    W32(c.eax, 0x458F30u);  // 00751088 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0075108E mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00751094 jz 0x0075109C
                    W32(c.eax, 0x0u);  // 00751096 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 0075109C mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007505FD;  // 007510A2 jz 0x007505FD
                W32(c.eax, 0x458EC0u);  // 007510A8 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 007510AE ret
            }
            if (c.eax == 0x6CFAD87Au) goto loc_00751B39;  // 007510B4 jz 0x00751B39
    ua = c.eax; ub = 0x6D482943u;  // 007510BA cmp eax, 0x6D482943
            goto loc_00751B33;  // 007510BF jmp 0x00751B33
        }
        if (c.eax <= 0x7212D513u) {  // 007510C9 jnbe 0x00751113
            if (c.eax == 0x7212D513u) goto loc_007505C5;  // 007510CB jz 0x007505C5
            if (c.eax <= 0x6FF72745u) {  // 007510D6 jnbe 0x007510FE
                if (c.eax == 0x6FF72745u) goto loc_007511F8;  // 007510D8 jz 0x007511F8
                if (c.eax == 0x6E62EEDDu) goto loc_00750600;  // 007510E3 jz 0x00750600
                if (c.eax == 0x6E688ECDu) goto loc_0075088F;  // 007510EE jz 0x0075088F
    ua = c.eax; ub = 0x6F631B0Eu;  // 007510F4 cmp eax, 0x6F631B0E
                goto loc_0075081D;  // 007510F9 jmp 0x0075081D
            }
            if (c.eax == 0x70C2E5BBu) goto loc_007505C5;  // 00751103 jz 0x007505C5
    ua = c.eax; ub = 0x7212D405u;  // 00751109 cmp eax, 0x7212D405
            goto loc_007505C3;  // 0075110E jmp 0x007505C3
        }
        if (c.eax <= 0x75545F54u) {  // 00751118 jnbe 0x00751140
            if (c.eax == 0x75545F54u) goto loc_00751B39;  // 0075111A jz 0x00751B39
            if (c.eax == 0x72E59FFDu) goto loc_00750823;  // 00751125 jz 0x00750823
            if (c.eax == 0x73623F0Du) goto loc_007505C5;  // 00751130 jz 0x007505C5
    ua = c.eax; ub = 0x747CDE6Cu;  // 00751136 cmp eax, 0x747CDE6C
            goto loc_007505C3;  // 0075113B jmp 0x007505C3
        }
        if (c.eax == 0x7599373Du) goto loc_007505C5;  // 00751145 jz 0x007505C5
    ua = c.eax; ub = 0x75C85F71u;  // 0075114B cmp eax, 0x75C85F71
        goto loc_00750772;  // 00751150 jmp 0x00750772
    }
    if (c.eax > 0x7B1E85BAu) goto loc_00751235;  // 0075115A jnbe 0x00751235
    if (c.eax == 0x7B1E85BAu) goto loc_007505C5;  // 00751160 jz 0x007505C5
    if (c.eax <= 0x77F1E6FAu) {  // 0075116B jnbe 0x007511B5
        if (c.eax == 0x77F1E6FAu) goto loc_007505C5;  // 0075116D jz 0x007505C5
        if (c.eax <= 0x77123D19u) {  // 00751178 jnbe 0x007511A0
            if (c.eax == 0x77123D19u) goto loc_007505C5;  // 0075117A jz 0x007505C5
            if (c.eax == 0x764918AEu) goto loc_00750823;  // 00751185 jz 0x00750823
            if (c.eax == 0x766FE577u) goto loc_00750600;  // 00751190 jz 0x00750600
    ua = c.eax; ub = 0x77123C0Fu;  // 00751196 cmp eax, 0x77123C0F
            goto loc_007505C3;  // 0075119B jmp 0x007505C3
        }
        if (c.eax == 0x77749BE9u) goto loc_007505C5;  // 007511A5 jz 0x007505C5
    ua = c.eax; ub = 0x7790B9A1u;  // 007511AB cmp eax, 0x7790B9A1
        goto loc_007505C3;  // 007511B0 jmp 0x007505C3
    }
    if (c.eax <= 0x7A6BF1DDu) {  // 007511BA jnbe 0x007511E2
        if (c.eax == 0x7A6BF1DDu) goto loc_00751B39;  // 007511BC jz 0x00751B39
        if (c.eax == 0x78063481u) goto loc_007505C5;  // 007511C7 jz 0x007505C5
        if (c.eax == 0x788065EBu) goto loc_00750778;  // 007511D2 jz 0x00750778
    ua = c.eax; ub = 0x7954A99Eu;  // 007511D8 cmp eax, 0x7954A99E
        goto loc_007505C3;  // 007511DD jmp 0x007505C3
    }
    if (c.eax == 0x7AB1FDF4u) goto loc_007505C5;  // 007511E7 jz 0x007505C5
    ua = c.eax; ub = 0x7AEB941Au;  // 007511ED cmp eax, 0x7AEB941A
loc_007511F2:
    if (ua != ub) goto loc_007505FD;  // 007511F2 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_007511F8:
    c.eax = R32(c.esp + 0x8u);  // 007511F8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007511FE jz 0x00751206
        W32(c.eax, 0x0u);  // 00751200 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00751206 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0075120C jz 0x00751214
        W32(c.eax, 0x458E40u);  // 0075120E mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00751214 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0075121A jz 0x00751222
        W32(c.eax, 0x0u);  // 0075121C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00751222 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00751228 jz 0x007505FD
    W32(c.eax, 0x458F20u);  // 0075122E mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00751234 ret
loc_00751235:
    if (c.eax <= 0x8007A3D3u) {  // 0075123A jnbe 0x00751284
        if (c.eax == 0x8007A3D3u) goto loc_00751B39;  // 0075123C jz 0x00751B39
        if (c.eax <= 0x7D9F2C49u) {  // 00751247 jnbe 0x0075126F
            if (c.eax == 0x7D9F2C49u) goto loc_0075088F;  // 00751249 jz 0x0075088F
            if (c.eax == 0x7B74EA2Fu) goto loc_007505C5;  // 00751254 jz 0x007505C5
            if (c.eax == 0x7BC62F6Eu) goto loc_00750823;  // 0075125F jz 0x00750823
    ua = c.eax; ub = 0x7C52AC8Eu;  // 00751265 cmp eax, 0x7C52AC8E
            goto loc_00751B33;  // 0075126A jmp 0x00751B33
        }
        if (c.eax == 0x7F3C9F90u) goto loc_007505C5;  // 00751274 jz 0x007505C5
    ua = c.eax; ub = 0x7FA1FC35u;  // 0075127A cmp eax, 0x7FA1FC35
        goto loc_007505C3;  // 0075127F jmp 0x007505C3
    }
    if (c.eax <= 0x80658B23u) {  // 00751289 jnbe 0x007512A6
        if (c.eax == 0x80658B23u) goto loc_007505C5;  // 0075128B jz 0x007505C5
        if (c.eax == 0x8035694Du) goto loc_00751B39;  // 00751296 jz 0x00751B39
    ua = c.eax; ub = 0x8064B64Fu;  // 0075129C cmp eax, 0x8064B64F
        goto loc_00751B33;  // 007512A1 jmp 0x00751B33
    }
    if (c.eax == 0x807116C4u) goto loc_00750600;  // 007512AB jz 0x00750600
    ua = c.eax; ub = 0x80BDB846u;  // 007512B1 cmp eax, 0x80BDB846
    goto loc_00750772;  // 007512B6 jmp 0x00750772
loc_007512BB:
    if (c.eax > 0xB9766E80u) goto loc_00751882;  // 007512C0 jnbe 0x00751882
    if (c.eax == 0xB9766E80u) goto loc_007511F8;  // 007512C6 jz 0x007511F8
    if (c.eax > 0x9ECCE58Au) goto loc_00751591;  // 007512D1 jnbe 0x00751591
    if (c.eax == 0x9ECCE58Au) goto loc_007506FC;  // 007512D7 jz 0x007506FC
    if (c.eax > 0x90E6CDC7u) goto loc_0075145E;  // 007512E2 jnbe 0x0075145E
    if (c.eax == 0x90E6CDC7u) goto loc_0075088F;  // 007512E8 jz 0x0075088F
    if (c.eax <= 0x8473DD9Du) {  // 007512F3 jnbe 0x00751390
        if (c.eax == 0x8473DD9Du) goto loc_007505C5;  // 007512F9 jz 0x007505C5
        if (c.eax <= 0x81EA0DD3u) {  // 00751304 jnbe 0x0075134E
            if (c.eax == 0x81EA0DD3u) goto loc_00751B39;  // 00751306 jz 0x00751B39
            if (c.eax <= 0x8135A338u) {  // 00751311 jnbe 0x00751339
                if (c.eax == 0x8135A338u) goto loc_007505C5;  // 00751313 jz 0x007505C5
                if (c.eax == 0x81047339u) goto loc_00751B39;  // 0075131E jz 0x00751B39
                if (c.eax == 0x8109A0A9u) goto loc_007505C5;  // 00751329 jz 0x007505C5
    ua = c.eax; ub = 0x810BB259u;  // 0075132F cmp eax, 0x810BB259
                goto loc_007505C3;  // 00751334 jmp 0x007505C3
            }
            if (c.eax == 0x8166D37Cu) goto loc_00750600;  // 0075133E jz 0x00750600
    ua = c.eax; ub = 0x8177124Fu;  // 00751344 cmp eax, 0x8177124F
            goto loc_007505C3;  // 00751349 jmp 0x007505C3
        }
        if (c.eax <= 0x83CCAF2Au) {  // 00751353 jnbe 0x0075137B
            if (c.eax == 0x83CCAF2Au) goto loc_00750778;  // 00751355 jz 0x00750778
            if (c.eax == 0x81F1FDCBu) goto loc_00750823;  // 00751360 jz 0x00750823
            if (c.eax == 0x83048760u) goto loc_00751B39;  // 0075136B jz 0x00751B39
    ua = c.eax; ub = 0x838D6A89u;  // 00751371 cmp eax, 0x838D6A89
            goto loc_007505FE;  // 00751376 jmp 0x007505FE
        }
        if (c.eax == 0x846E35F4u) goto loc_007505C5;  // 00751380 jz 0x007505C5
    ua = c.eax; ub = 0x846E4EEAu;  // 00751386 cmp eax, 0x846E4EEA
        goto loc_007511F2;  // 0075138B jmp 0x007511F2
    }
    if (c.eax > 0x8B05303Fu) goto loc_0075141C;  // 00751395 jnbe 0x0075141C
    if (c.eax == 0x8B05303Fu) goto loc_007511F8;  // 0075139B jz 0x007511F8
    if (c.eax > 0x88C31FB5u) goto loc_00751407;  // 007513A6 jnbe 0x00751407
    if (c.eax == 0x88C31FB5u) goto loc_007505C5;  // 007513A8 jz 0x007505C5
    if (c.eax == 0x85644AAAu) goto loc_007513CA;  // 007513B3 jz 0x007513CA
    if (c.eax == 0x872C50BFu) goto loc_007505C5;  // 007513BA jz 0x007505C5
    ua = c.eax; ub = 0x88260B0Du;  // 007513C0 cmp eax, 0x88260B0D
    goto loc_00750772;  // 007513C5 jmp 0x00750772
loc_007513CA:
    c.eax = R32(c.esp + 0x8u);  // 007513CA mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007513D0 jz 0x007513D8
        W32(c.eax, 0x0u);  // 007513D2 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007513D8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007513DE jz 0x007513E6
        W32(c.eax, 0x45D030u);  // 007513E0 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 007513E6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007513EC jz 0x007513F4
        W32(c.eax, 0x0u);  // 007513EE mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007513F4 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 007513FA jz 0x007505FD
    W32(c.eax, 0x45E330u);  // 00751400 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00751406 ret
loc_00751407:
    if (c.eax == 0x8903EF3Cu) goto loc_00750778;  // 0075140C jz 0x00750778
    ua = c.eax; ub = 0x8969D6D6u;  // 00751412 cmp eax, 0x8969D6D6
    goto loc_007506F6;  // 00751417 jmp 0x007506F6
loc_0075141C:
    if (c.eax <= 0x8CB5047Au) {  // 00751421 jnbe 0x00751449
        if (c.eax == 0x8CB5047Au) goto loc_00750823;  // 00751423 jz 0x00750823
        if (c.eax == 0x8BBE4822u) goto loc_007505C5;  // 0075142E jz 0x007505C5
        if (c.eax == 0x8BBF13FEu) goto loc_007505C5;  // 00751439 jz 0x007505C5
    ua = c.eax; ub = 0x8C05EF86u;  // 0075143F cmp eax, 0x8C05EF86
        goto loc_007505C3;  // 00751444 jmp 0x007505C3
    }
    if (c.eax == 0x8EF2AD7Cu) goto loc_007505C5;  // 0075144E jz 0x007505C5
    ua = c.eax; ub = 0x900ED884u;  // 00751454 cmp eax, 0x900ED884
    goto loc_007505C3;  // 00751459 jmp 0x007505C3
loc_0075145E:
    if (c.eax <= 0x98D8D171u) {  // 00751463 jnbe 0x00751500
        if (c.eax == 0x98D8D171u) goto loc_00750778;  // 00751469 jz 0x00750778
        if (c.eax <= 0x95B9EDC3u) {  // 00751474 jnbe 0x007514BE
            if (c.eax == 0x95B9EDC3u) goto loc_007505C5;  // 00751476 jz 0x007505C5
            if (c.eax <= 0x93655872u) {  // 00751481 jnbe 0x007514A9
                if (c.eax == 0x93655872u) goto loc_00750600;  // 00751483 jz 0x00750600
                if (c.eax == 0x916AA46Cu) goto loc_007505C5;  // 0075148E jz 0x007505C5
                if (c.eax == 0x93348A05u) goto loc_0075052D;  // 00751499 jz 0x0075052D
    ua = c.eax; ub = 0x93572AC3u;  // 0075149F cmp eax, 0x93572AC3
                goto loc_00751B33;  // 007514A4 jmp 0x00751B33
            }
            if (c.eax == 0x93C3CF6Cu) goto loc_007505C5;  // 007514AE jz 0x007505C5
    ua = c.eax; ub = 0x94CE2DCBu;  // 007514B4 cmp eax, 0x94CE2DCB
            goto loc_007505C3;  // 007514B9 jmp 0x007505C3
        }
        if (c.eax <= 0x97C730FDu) {  // 007514C3 jnbe 0x007514EB
            if (c.eax == 0x97C730FDu) goto loc_00750823;  // 007514C5 jz 0x00750823
            if (c.eax == 0x95EC6A8Du) goto loc_007505C5;  // 007514D0 jz 0x007505C5
            if (c.eax == 0x96F9883Fu) goto loc_007505C5;  // 007514DB jz 0x007505C5
    ua = c.eax; ub = 0x976440C4u;  // 007514E1 cmp eax, 0x976440C4
            goto loc_00751B33;  // 007514E6 jmp 0x00751B33
        }
        if (c.eax == 0x97C82B3Du) goto loc_007505C5;  // 007514F0 jz 0x007505C5
    ua = c.eax; ub = 0x98B54D9Fu;  // 007514F6 cmp eax, 0x98B54D9F
        goto loc_007505FE;  // 007514FB jmp 0x007505FE
    }
    if (c.eax <= 0x9AEC9C1Au) {  // 00751505 jnbe 0x0075154F
        if (c.eax == 0x9AEC9C1Au) goto loc_007505C5;  // 00751507 jz 0x007505C5
        if (c.eax <= 0x9A44DF1Eu) {  // 00751512 jnbe 0x0075153A
            if (c.eax == 0x9A44DF1Eu) goto loc_00750600;  // 00751514 jz 0x00750600
            if (c.eax == 0x99CA82D7u) goto loc_00751B39;  // 0075151F jz 0x00751B39
            if (c.eax == 0x99CB8902u) goto loc_007505C5;  // 0075152A jz 0x007505C5
    ua = c.eax; ub = 0x99CCF0CCu;  // 00751530 cmp eax, 0x99CCF0CC
            goto loc_007505C3;  // 00751535 jmp 0x007505C3
        }
        if (c.eax == 0x9A652FCDu) goto loc_007505C5;  // 0075153F jz 0x007505C5
    ua = c.eax; ub = 0x9A7145F5u;  // 00751545 cmp eax, 0x9A7145F5
        goto loc_00750527;  // 0075154A jmp 0x00750527
    }
    if (c.eax <= 0x9CAD0B77u) {  // 00751554 jnbe 0x0075157C
        if (c.eax == 0x9CAD0B77u) goto loc_007505C5;  // 00751556 jz 0x007505C5
        if (c.eax == 0x9AF3E4C4u) goto loc_0075052D;  // 00751561 jz 0x0075052D
        if (c.eax == 0x9C0E3C3Du) goto loc_007505C5;  // 0075156C jz 0x007505C5
    ua = c.eax; ub = 0x9C1519ACu;  // 00751572 cmp eax, 0x9C1519AC
        goto loc_00751B33;  // 00751577 jmp 0x00751B33
    }
    if (c.eax == 0x9DC74345u) goto loc_0075052D;  // 00751581 jz 0x0075052D
    ua = c.eax; ub = 0x9E8B61C4u;  // 00751587 cmp eax, 0x9E8B61C4
    goto loc_00751B33;  // 0075158C jmp 0x00751B33
loc_00751591:
    if (c.eax <= 0xAEAE4E0Bu) {  // 00751596 jnbe 0x0075174F
        if (c.eax != 0xAEAE4E0Bu) {  // 0075159C jz 0x00751712
            if (c.eax <= 0xA3B8E90Eu) {  // 007515A7 jnbe 0x00751681
                if (c.eax == 0xA3B8E90Eu) goto loc_00750600;  // 007515AD jz 0x00750600
                if (c.eax <= 0xA1763CC1u) {  // 007515B8 jnbe 0x0075163F
                    if (c.eax == 0xA1763CC1u) goto loc_00751B39;  // 007515BE jz 0x00751B39
                    if (c.eax <= 0xA066A2F6u) {  // 007515C9 jnbe 0x0075162A
                        if (c.eax == 0xA066A2F6u) goto loc_00751B39;  // 007515CB jz 0x00751B39
                        if (c.eax != 0x9EF08B23u) {  // 007515D6 jz 0x007515ED
                            if (c.eax == 0x9F19950Cu) goto loc_00751B39;  // 007515DD jz 0x00751B39
    ua = c.eax; ub = 0xA027AABFu;  // 007515E3 cmp eax, 0xA027AABF
                            goto loc_007505C3;  // 007515E8 jmp 0x007505C3
                        }
                        c.eax = R32(c.esp + 0x8u);  // 007515ED mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 007515F3 jz 0x007515FB
                            W32(c.eax, 0x0u);  // 007515F5 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 007515FB mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 00751601 jz 0x00751609
                            W32(c.eax, 0x45E1B0u);  // 00751603 mov dword ptr [eax], 0x45E1B0
                        }
                        c.eax = R32(c.esp + 0x10u);  // 00751609 mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 0075160F jz 0x00751617
                            W32(c.eax, 0x0u);  // 00751611 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 00751617 mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_007505FD;  // 0075161D jz 0x007505FD
                        W32(c.eax, 0x45E330u);  // 00751623 mov dword ptr [eax], 0x45E330
                        return Ret(c);  // 00751629 ret
                    }
                    if (c.eax == 0xA0A79061u) goto loc_007505C5;  // 0075162F jz 0x007505C5
    ua = c.eax; ub = 0xA171373Fu;  // 00751635 cmp eax, 0xA171373F
                    goto loc_007505FE;  // 0075163A jmp 0x007505FE
                }
                if (c.eax <= 0xA287DC52u) {  // 00751644 jnbe 0x0075166C
                    if (c.eax == 0xA287DC52u) goto loc_00750778;  // 00751646 jz 0x00750778
                    if (c.eax == 0xA1930943u) goto loc_007505C5;  // 00751651 jz 0x007505C5
                    if (c.eax == 0xA22FA6BAu) goto loc_00750600;  // 0075165C jz 0x00750600
    ua = c.eax; ub = 0xA264FBF5u;  // 00751662 cmp eax, 0xA264FBF5
                    goto loc_00751B33;  // 00751667 jmp 0x00751B33
                }
                if (c.eax == 0xA31C116Eu) goto loc_007505C5;  // 00751671 jz 0x007505C5
    ua = c.eax; ub = 0xA33A251Du;  // 00751677 cmp eax, 0xA33A251D
                goto loc_00750645;  // 0075167C jmp 0x00750645
            }
            if (c.eax <= 0xAA3CDDDEu) {  // 00751686 jnbe 0x007516D0
                if (c.eax == 0xAA3CDDDEu) goto loc_00750778;  // 00751688 jz 0x00750778
                if (c.eax <= 0xA8CD6CB7u) {  // 00751693 jnbe 0x007516BB
                    if (c.eax == 0xA8CD6CB7u) goto loc_007505C5;  // 00751695 jz 0x007505C5
                    if (c.eax == 0xA3D681E3u) goto loc_00751B39;  // 007516A0 jz 0x00751B39
                    if (c.eax == 0xA78B2C24u) goto loc_00751E6E;  // 007516AB jz 0x00751E6E
    ua = c.eax; ub = 0xA7AD4A18u;  // 007516B1 cmp eax, 0xA7AD4A18
                    goto loc_007505C3;  // 007516B6 jmp 0x007505C3
                }
                if (c.eax == 0xA8CE4655u) goto loc_007505C5;  // 007516C0 jz 0x007505C5
    ua = c.eax; ub = 0xAA35A0B5u;  // 007516C6 cmp eax, 0xAA35A0B5
                goto loc_007505C3;  // 007516CB jmp 0x007505C3
            }
            if (c.eax <= 0xAC91E5FBu) {  // 007516D5 jnbe 0x007516FD
                if (c.eax == 0xAC91E5FBu) goto loc_007505C5;  // 007516D7 jz 0x007505C5
                if (c.eax == 0xAA7E54B7u) goto loc_007505C5;  // 007516E2 jz 0x007505C5
                if (c.eax == 0xABC1DF0Au) goto loc_007505C5;  // 007516ED jz 0x007505C5
    ua = c.eax; ub = 0xAC835695u;  // 007516F3 cmp eax, 0xAC835695
                goto loc_00750772;  // 007516F8 jmp 0x00750772
            }
            if (c.eax == 0xAD6D6FD5u) goto loc_007505C5;  // 00751702 jz 0x007505C5
    ua = c.eax; ub = 0xAD8F34A0u;  // 00751708 cmp eax, 0xAD8F34A0
            goto loc_007505C3;  // 0075170D jmp 0x007505C3
        }
        c.eax = R32(c.esp + 0x8u);  // 00751712 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00751718 jz 0x00751720
            W32(c.eax, 0x0u);  // 0075171A mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00751720 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00751726 jz 0x0075172E
            W32(c.eax, 0x45E2D0u);  // 00751728 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 0075172E mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00751734 jz 0x0075173C
            W32(c.eax, 0x0u);  // 00751736 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0075173C mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007505FD;  // 00751742 jz 0x007505FD
        W32(c.eax, 0x45E330u);  // 00751748 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0075174E ret
    }
    if (c.eax <= 0xB3845CC4u) {  // 00751754 jnbe 0x007517F1
        if (c.eax == 0xB3845CC4u) goto loc_00750600;  // 0075175A jz 0x00750600
        if (c.eax <= 0xB0996BDCu) {  // 00751765 jnbe 0x007517AF
            if (c.eax == 0xB0996BDCu) goto loc_007506FC;  // 00751767 jz 0x007506FC
            if (c.eax <= 0xAF6FD78Fu) {  // 00751772 jnbe 0x0075179A
                if (c.eax == 0xAF6FD78Fu) goto loc_0075088F;  // 00751774 jz 0x0075088F
                if (c.eax == 0xAEB1527Du) goto loc_0075052D;  // 0075177F jz 0x0075052D
                if (c.eax == 0xAEE44119u) goto loc_00751E6E;  // 0075178A jz 0x00751E6E
    ua = c.eax; ub = 0xAEE61F94u;  // 00751790 cmp eax, 0xAEE61F94
                goto loc_00751B33;  // 00751795 jmp 0x00751B33
            }
            if (c.eax == 0xAFF32D79u) goto loc_00751B39;  // 0075179F jz 0x00751B39
    ua = c.eax; ub = 0xAFF9C3B8u;  // 007517A5 cmp eax, 0xAFF9C3B8
            goto loc_007505FE;  // 007517AA jmp 0x007505FE
        }
        if (c.eax <= 0xB2F8556Fu) {  // 007517B4 jnbe 0x007517DC
            if (c.eax == 0xB2F8556Fu) goto loc_00750778;  // 007517B6 jz 0x00750778
            if (c.eax == 0xB13F0C5Eu) goto loc_00751B39;  // 007517C1 jz 0x00751B39
            if (c.eax == 0xB1812439u) goto loc_0075052D;  // 007517CC jz 0x0075052D
    ua = c.eax; ub = 0xB217897Fu;  // 007517D2 cmp eax, 0xB217897F
            goto loc_007511F2;  // 007517D7 jmp 0x007511F2
        }
        if (c.eax == 0xB31E91B0u) goto loc_007505C5;  // 007517E1 jz 0x007505C5
    ua = c.eax; ub = 0xB330B301u;  // 007517E7 cmp eax, 0xB330B301
        goto loc_007505C3;  // 007517EC jmp 0x007505C3
    }
    if (c.eax <= 0xB6ABDC5Eu) {  // 007517F6 jnbe 0x00751840
        if (c.eax == 0xB6ABDC5Eu) goto loc_00751B39;  // 007517F8 jz 0x00751B39
        if (c.eax <= 0xB5EF42C3u) {  // 00751803 jnbe 0x0075182B
            if (c.eax == 0xB5EF42C3u) goto loc_007505C5;  // 00751805 jz 0x007505C5
            if (c.eax == 0xB42C3B83u) goto loc_007505C5;  // 00751810 jz 0x007505C5
            if (c.eax == 0xB5B3A1F8u) goto loc_007505C5;  // 0075181B jz 0x007505C5
    ua = c.eax; ub = 0xB5EA7CDFu;  // 00751821 cmp eax, 0xB5EA7CDF
            goto loc_007505C3;  // 00751826 jmp 0x007505C3
        }
        if (c.eax == 0xB61A7388u) goto loc_007505C5;  // 00751830 jz 0x007505C5
    ua = c.eax; ub = 0xB66101F1u;  // 00751836 cmp eax, 0xB66101F1
        goto loc_007505C3;  // 0075183B jmp 0x007505C3
    }
    if (c.eax <= 0xB89AEC99u) {  // 00751845 jnbe 0x0075186D
        if (c.eax == 0xB89AEC99u) goto loc_007513CA;  // 00751847 jz 0x007513CA
        if (c.eax == 0xB7F3F874u) goto loc_00750823;  // 00751852 jz 0x00750823
        if (c.eax == 0xB873524Fu) goto loc_00750600;  // 0075185D jz 0x00750600
    ua = c.eax; ub = 0xB8826C68u;  // 00751863 cmp eax, 0xB8826C68
        goto loc_007505C3;  // 00751868 jmp 0x007505C3
    }
    if (c.eax == 0xB8E86881u) goto loc_0075052D;  // 00751872 jz 0x0075052D
    ua = c.eax; ub = 0xB8EAFADDu;  // 00751878 cmp eax, 0xB8EAFADD
    goto loc_00751B33;  // 0075187D jmp 0x00751B33
loc_00751882:
    if (c.eax > 0xDD7E1820u) goto loc_00751BB4;  // 00751887 jnbe 0x00751BB4
    if (c.eax == 0xDD7E1820u) goto loc_007505C5;  // 0075188D jz 0x007505C5
    if (c.eax <= 0xC904BB71u) {  // 00751898 jnbe 0x00751A52
        if (c.eax == 0xC904BB71u) goto loc_007505C5;  // 0075189E jz 0x007505C5
        if (c.eax <= 0xC0F54BD3u) {  // 007518A9 jnbe 0x00751946
            if (c.eax == 0xC0F54BD3u) goto loc_00750778;  // 007518AF jz 0x00750778
            if (c.eax <= 0xBF1ECAAAu) {  // 007518BA jnbe 0x00751904
                if (c.eax == 0xBF1ECAAAu) goto loc_00751B39;  // 007518BC jz 0x00751B39
                if (c.eax <= 0xBE149B8Cu) {  // 007518C7 jnbe 0x007518EF
                    if (c.eax == 0xBE149B8Cu) goto loc_00750600;  // 007518C9 jz 0x00750600
                    if (c.eax == 0xBAD1EF6Du) goto loc_00750823;  // 007518D4 jz 0x00750823
                    if (c.eax == 0xBB50E708u) goto loc_00750823;  // 007518DF jz 0x00750823
    ua = c.eax; ub = 0xBB86CAB1u;  // 007518E5 cmp eax, 0xBB86CAB1
                    goto loc_007505C3;  // 007518EA jmp 0x007505C3
                }
                if (c.eax == 0xBE5F9A9Fu) goto loc_007505C5;  // 007518F4 jz 0x007505C5
    ua = c.eax; ub = 0xBE944753u;  // 007518FA cmp eax, 0xBE944753
                goto loc_00750772;  // 007518FF jmp 0x00750772
            }
            if (c.eax <= 0xC0BB2676u) {  // 00751909 jnbe 0x00751931
                if (c.eax == 0xC0BB2676u) goto loc_00750778;  // 0075190B jz 0x00750778
                if (c.eax == 0xBF9DC6E4u) goto loc_007505C5;  // 00751916 jz 0x007505C5
                if (c.eax == 0xBFC60F36u) goto loc_00750823;  // 00751921 jz 0x00750823
    ua = c.eax; ub = 0xC07C63AAu;  // 00751927 cmp eax, 0xC07C63AA
                goto loc_007505C3;  // 0075192C jmp 0x007505C3
            }
            if (c.eax == 0xC0F54BD1u) goto loc_00750778;  // 00751936 jz 0x00750778
    ua = c.eax; ub = 0xC0F54BD2u;  // 0075193C cmp eax, 0xC0F54BD2
            goto loc_00750772;  // 00751941 jmp 0x00750772
        }
        if (c.eax <= 0xC51219A9u) {  // 0075194B jnbe 0x00751A10
            if (c.eax == 0xC51219A9u) goto loc_0075088F;  // 00751951 jz 0x0075088F
            if (c.eax <= 0xC3F4BDFCu) {  // 0075195C jnbe 0x00751984
                if (c.eax == 0xC3F4BDFCu) goto loc_00751E6E;  // 0075195E jz 0x00751E6E
                if (c.eax == 0xC0F54BD4u) goto loc_00750778;  // 00751969 jz 0x00750778
                if (c.eax == 0xC25F482Cu) goto loc_00751B39;  // 00751974 jz 0x00751B39
    ua = c.eax; ub = 0xC271A9CFu;  // 0075197A cmp eax, 0xC271A9CF
                goto loc_00751B33;  // 0075197F jmp 0x00751B33
            }
            if (c.eax != 0xC4813666u) {  // 00751989 jz 0x007519D3
                if (c.eax != 0xC511E266u) goto loc_007505FD;  // 00751990 jnz 0x007505FD
                c.eax = R32(c.esp + 0x8u);  // 00751996 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 0075199C jz 0x007519A4
                    W32(c.eax, 0x0u);  // 0075199E mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 007519A4 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 007519AA jz 0x007519B2
                    W32(c.eax, 0x458F30u);  // 007519AC mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 007519B2 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007519B8 jz 0x007519C0
                    W32(c.eax, 0x0u);  // 007519BA mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007519C0 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007505FD;  // 007519C6 jz 0x007505FD
                W32(c.eax, 0x458EC0u);  // 007519CC mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 007519D2 ret
            }
            c.eax = R32(c.esp + 0x8u);  // 007519D3 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 007519D9 jz 0x007519E1
                W32(c.eax, 0x0u);  // 007519DB mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 007519E1 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 007519E7 jz 0x007519EF
                W32(c.eax, 0x458EF0u);  // 007519E9 mov dword ptr [eax], 0x458EF0
            }
            c.eax = R32(c.esp + 0x10u);  // 007519EF mov eax, [esp+0x10]
            if (c.eax != 0) {  // 007519F5 jz 0x007519FD
                W32(c.eax, 0x0u);  // 007519F7 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 007519FD mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_007505FD;  // 00751A03 jz 0x007505FD
            W32(c.eax, 0x458F20u);  // 00751A09 mov dword ptr [eax], 0x458F20
            return Ret(c);  // 00751A0F ret
        }
        if (c.eax <= 0xC786FA48u) {  // 00751A15 jnbe 0x00751A3D
            if (c.eax == 0xC786FA48u) goto loc_007505C5;  // 00751A17 jz 0x007505C5
            if (c.eax == 0xC548BCB7u) goto loc_007506FC;  // 00751A22 jz 0x007506FC
            if (c.eax == 0xC54B0523u) goto loc_00750778;  // 00751A2D jz 0x00750778
    ua = c.eax; ub = 0xC6C08C3Fu;  // 00751A33 cmp eax, 0xC6C08C3F
            goto loc_007505C3;  // 00751A38 jmp 0x007505C3
        }
        if (c.eax == 0xC8B638D8u) goto loc_00750600;  // 00751A42 jz 0x00750600
    ua = c.eax; ub = 0xC8B639CEu;  // 00751A48 cmp eax, 0xC8B639CE
        goto loc_007505FE;  // 00751A4D jmp 0x007505FE
    }
    if (c.eax <= 0xD57E151Du) {  // 00751A57 jnbe 0x00751AF0
        if (c.eax == 0xD57E151Du) goto loc_00750778;  // 00751A5D jz 0x00750778
        if (c.eax <= 0xCD84C908u) {  // 00751A68 jnbe 0x00751AB2
            if (c.eax == 0xCD84C908u) goto loc_007505C5;  // 00751A6A jz 0x007505C5
            if (c.eax <= 0xCC043125u) {  // 00751A75 jnbe 0x00751A9D
                if (c.eax == 0xCC043125u) goto loc_0075088F;  // 00751A77 jz 0x0075088F
                if (c.eax == 0xCAEBA6A6u) goto loc_00750823;  // 00751A82 jz 0x00750823
                if (c.eax == 0xCBFBA6D8u) goto loc_007505C5;  // 00751A8D jz 0x007505C5
    ua = c.eax; ub = 0xCBFFAC0Du;  // 00751A93 cmp eax, 0xCBFFAC0D
                goto loc_0075081D;  // 00751A98 jmp 0x0075081D
            }
            if (c.eax == 0xCC045C84u) goto loc_007511F8;  // 00751AA2 jz 0x007511F8
    ua = c.eax; ub = 0xCC2BACA1u;  // 00751AA8 cmp eax, 0xCC2BACA1
            goto loc_00751B33;  // 00751AAD jmp 0x00751B33
        }
        if (c.eax <= 0xD1C52A4Fu) {  // 00751AB7 jnbe 0x00751ADB
            if (c.eax == 0xD1C52A4Fu) goto loc_00751B39;  // 00751AB9 jz 0x00751B39
            if (c.eax == 0xCE29C482u) goto loc_007505C5;  // 00751AC0 jz 0x007505C5
            if (c.eax == 0xCE8A66F4u) goto loc_00750600;  // 00751ACB jz 0x00750600
    ua = c.eax; ub = 0xCF1E52A5u;  // 00751AD1 cmp eax, 0xCF1E52A5
            goto loc_00750889;  // 00751AD6 jmp 0x00750889
        }
        if (c.eax == 0xD4133AF2u) goto loc_007505C5;  // 00751AE0 jz 0x007505C5
    ua = c.eax; ub = 0xD553F35Au;  // 00751AE6 cmp eax, 0xD553F35A
        goto loc_007505C3;  // 00751AEB jmp 0x007505C3
    }
    if (c.eax > 0xD8E13E71u) goto loc_00751B76;  // 00751AF5 jnbe 0x00751B76
    if (c.eax == 0xD8E13E71u) goto loc_00750778;  // 00751AF7 jz 0x00750778
    if (c.eax <= 0xD82F7174u) {  // 00751B02 jnbe 0x00751B23
        if (c.eax == 0xD82F7174u) goto loc_00750823;  // 00751B04 jz 0x00750823
        if (c.eax == 0xD66DCF8Cu) goto loc_007505C5;  // 00751B0F jz 0x007505C5
        if (c.eax == 0xD6EAFAD9u) goto loc_00751B39;  // 00751B1A jz 0x00751B39
    ua = c.eax; ub = 0xD70ABFB1u;  // 00751B1C cmp eax, 0xD70ABFB1
        goto loc_00751B33;  // 00751B21 jmp 0x00751B33
    }
    if (c.eax == 0xD850F89Eu) goto loc_00751E6E;  // 00751B28 jz 0x00751E6E
    ua = c.eax; ub = 0xD8DBB2BBu;  // 00751B2E cmp eax, 0xD8DBB2BB
loc_00751B33:
    if (ua != ub) goto loc_007505FD;  // 00751B33 jnz 0x007505FD (the zero flag of the cmp or test before each way in)
loc_00751B39:
    c.eax = R32(c.esp + 0x8u);  // 00751B39 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00751B3F jz 0x00751B47
        W32(c.eax, 0x11EFC0u);  // 00751B41 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00751B47 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00751B4D jz 0x00751B55
        W32(c.eax, 0x458E70u);  // 00751B4F mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00751B55 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00751B5B jz 0x00751B63
        W32(c.eax, 0x11DAC0u);  // 00751B5D mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 00751B63 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00751B69 jz 0x007505FD
    W32(c.eax, 0x45BC10u);  // 00751B6F mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 00751B75 ret
loc_00751B76:
    if (c.eax <= 0xDA24DBE7u) {  // 00751B7B jnbe 0x00751B9F
        if (c.eax == 0xDA24DBE7u) goto loc_0075088F;  // 00751B7D jz 0x0075088F
        if (c.eax == 0xD91B375Du) goto loc_007511F8;  // 00751B88 jz 0x007511F8
        if (c.eax == 0xD91E5C5Bu) goto loc_00751B39;  // 00751B93 jz 0x00751B39
    ua = c.eax; ub = 0xD952B5CFu;  // 00751B95 cmp eax, 0xD952B5CF
        goto loc_00750889;  // 00751B9A jmp 0x00750889
    }
    if (c.eax == 0xDBCF23C0u) goto loc_00750778;  // 00751BA4 jz 0x00750778
    ua = c.eax; ub = 0xDCE273FBu;  // 00751BAA cmp eax, 0xDCE273FB
    goto loc_0075081D;  // 00751BAF jmp 0x0075081D
loc_00751BB4:
    if (c.eax <= 0xEC05B8E0u) {  // 00751BB9 jnbe 0x00751D72
        if (c.eax == 0xEC05B8E0u) goto loc_00751B39;  // 00751BBF jz 0x00751B39
        if (c.eax <= 0xE29137E5u) {  // 00751BCA jnbe 0x00751CA4
            if (c.eax == 0xE29137E5u) goto loc_00750778;  // 00751BD0 jz 0x00750778
            if (c.eax <= 0xE057503Bu) {  // 00751BDB jnbe 0x00751C62
                if (c.eax != 0xE057503Bu) {  // 00751BE1 jz 0x00751C25
                    if (c.eax <= 0xDEDBF624u) {  // 00751BE8 jnbe 0x00751C10
                        if (c.eax == 0xDEDBF624u) goto loc_00750778;  // 00751BEA jz 0x00750778
                        if (c.eax == 0xDDFA2C42u) goto loc_00750778;  // 00751BF5 jz 0x00750778
                        if (c.eax == 0xDE065107u) goto loc_007505C5;  // 00751C00 jz 0x007505C5
    ua = c.eax; ub = 0xDECA7F50u;  // 00751C06 cmp eax, 0xDECA7F50
                        goto loc_007506F6;  // 00751C0B jmp 0x007506F6
                    }
                    if (c.eax == 0xDF09FD77u) goto loc_00750600;  // 00751C15 jz 0x00750600
    ua = c.eax; ub = 0xDFE2186Cu;  // 00751C1B cmp eax, 0xDFE2186C
                    goto loc_00751B33;  // 00751C20 jmp 0x00751B33
                }
                c.eax = R32(c.esp + 0x8u);  // 00751C25 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00751C2B jz 0x00751C33
                    W32(c.eax, 0x0u);  // 00751C2D mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00751C33 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00751C39 jz 0x00751C41
                    W32(c.eax, 0x458F30u);  // 00751C3B mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00751C41 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00751C47 jz 0x00751C4F
                    W32(c.eax, 0x0u);  // 00751C49 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00751C4F mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007505FD;  // 00751C55 jz 0x007505FD
                W32(c.eax, 0x458EC0u);  // 00751C5B mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00751C61 ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 00751C67 jnbe 0x00751C8F
                if (c.eax == 0xE104FD5Cu) goto loc_007506FC;  // 00751C69 jz 0x007506FC
                if (c.eax == 0xE0B632E1u) goto loc_0075052D;  // 00751C74 jz 0x0075052D
                if (c.eax == 0xE0B632E2u) goto loc_0075052D;  // 00751C7F jz 0x0075052D
    ua = c.eax; ub = 0xE0E46B1Du;  // 00751C85 cmp eax, 0xE0E46B1D
                goto loc_00751B33;  // 00751C8A jmp 0x00751B33
            }
            if (c.eax == 0xE223AAD3u) goto loc_007505C5;  // 00751C94 jz 0x007505C5
    ua = c.eax; ub = 0xE223C6AAu;  // 00751C9A cmp eax, 0xE223C6AA
            goto loc_007505FE;  // 00751C9F jmp 0x007505FE
        }
        if (c.eax <= 0xE5D3A68Du) {  // 00751CA9 jnbe 0x00751D30
            if (c.eax == 0xE5D3A68Du) goto loc_00751B39;  // 00751CAF jz 0x00751B39
            if (c.eax <= 0xE337F297u) {  // 00751CBA jnbe 0x00751D1B
                if (c.eax != 0xE337F297u) {  // 00751CBC jz 0x00751CDE
                    if (c.eax == 0xE2A39A33u) goto loc_007506FC;  // 00751CC3 jz 0x007506FC
                    if (c.eax == 0xE2C9CCDDu) goto loc_007505C5;  // 00751CCE jz 0x007505C5
    ua = c.eax; ub = 0xE2E8D8A5u;  // 00751CD4 cmp eax, 0xE2E8D8A5
                    goto loc_007511F2;  // 00751CD9 jmp 0x007511F2
                }
                c.eax = R32(c.esp + 0x8u);  // 00751CDE mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00751CE4 jz 0x00751CEC
                    W32(c.eax, 0x0u);  // 00751CE6 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00751CEC mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00751CF2 jz 0x00751CFA
                    W32(c.eax, 0x45E210u);  // 00751CF4 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 00751CFA mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00751D00 jz 0x00751D08
                    W32(c.eax, 0x0u);  // 00751D02 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00751D08 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007505FD;  // 00751D0E jz 0x007505FD
                W32(c.eax, 0x45E330u);  // 00751D14 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00751D1A ret
            }
            if (c.eax == 0xE33CB884u) goto loc_00751B39;  // 00751D20 jz 0x00751B39
    ua = c.eax; ub = 0xE5D3774Fu;  // 00751D26 cmp eax, 0xE5D3774F
            goto loc_00751B33;  // 00751D2B jmp 0x00751B33
        }
        if (c.eax <= 0xE86F599Au) {  // 00751D35 jnbe 0x00751D5D
            if (c.eax == 0xE86F599Au) goto loc_00751B39;  // 00751D37 jz 0x00751B39
            if (c.eax == 0xE5F891D2u) goto loc_007505C5;  // 00751D42 jz 0x007505C5
            if (c.eax == 0xE6F61FA4u) goto loc_00751B39;  // 00751D4D jz 0x00751B39
    ua = c.eax; ub = 0xE6F61FA7u;  // 00751D53 cmp eax, 0xE6F61FA7
            goto loc_00751B33;  // 00751D58 jmp 0x00751B33
        }
        if (c.eax == 0xEA4A313Au) goto loc_007505C5;  // 00751D62 jz 0x007505C5
    ua = c.eax; ub = 0xEC02FC10u;  // 00751D68 cmp eax, 0xEC02FC10
        goto loc_00751B33;  // 00751D6D jmp 0x00751B33
    }
    if (c.eax <= 0xEEADF3F2u) {  // 00751D77 jnbe 0x00751E1A
        if (c.eax == 0xEEADF3F2u) goto loc_0075088F;  // 00751D7D jz 0x0075088F
        if (c.eax <= 0xEC2BCFDDu) {  // 00751D88 jnbe 0x00751DD2
            if (c.eax == 0xEC2BCFDDu) goto loc_00751B39;  // 00751D8A jz 0x00751B39
            if (c.eax <= 0xEC0B8919u) {  // 00751D95 jnbe 0x00751DBD
                if (c.eax == 0xEC0B8919u) goto loc_00751B39;  // 00751D97 jz 0x00751B39
                if (c.eax == 0xEC070BE6u) goto loc_007505C5;  // 00751DA2 jz 0x007505C5
                if (c.eax == 0xEC099BBCu) goto loc_00751B39;  // 00751DAD jz 0x00751B39
    ua = c.eax; ub = 0xEC0A1800u;  // 00751DB3 cmp eax, 0xEC0A1800
                goto loc_007505FE;  // 00751DB8 jmp 0x007505FE
            }
            if (c.eax == 0xEC0BD591u) goto loc_00751B39;  // 00751DC2 jz 0x00751B39
    ua = c.eax; ub = 0xEC299128u;  // 00751DC8 cmp eax, 0xEC299128
            goto loc_00750772;  // 00751DCD jmp 0x00750772
        }
        if (c.eax <= 0xEE367AFAu) {  // 00751DD7 jnbe 0x00751E05
            if (c.eax == 0xEE367AFAu) goto loc_007505C5;  // 00751DD9 jz 0x007505C5
            if (c.eax == 0xEC5D0F65u) goto loc_007505C5;  // 00751DE4 jz 0x007505C5
            if (c.eax == 0xED6F4CCCu) goto loc_00750778;  // 00751DEF jz 0x00750778
            if (c.eax != 0xEDC6DDD3u) goto loc_007505FD;  // 00751DFA jnz 0x007505FD
            goto loc_0075056A;  // 00751E00 jmp 0x0075056A
        }
        if (c.eax == 0xEE885A52u) goto loc_007505C5;  // 00751E0A jz 0x007505C5
    ua = c.eax; ub = 0xEEAD8089u;  // 00751E10 cmp eax, 0xEEAD8089
        goto loc_00750889;  // 00751E15 jmp 0x00750889
    }
    if (c.eax > 0xF8CB7452u) goto loc_00751EAB;  // 00751E1F jnbe 0x00751EAB
    if (c.eax == 0xF8CB7452u) goto loc_00751B39;  // 00751E25 jz 0x00751B39
    if (c.eax <= 0xF3B8DCE5u) {  // 00751E30 jnbe 0x00751E58
        if (c.eax == 0xF3B8DCE5u) goto loc_007505C5;  // 00751E32 jz 0x007505C5
        if (c.eax == 0xEF260D98u) goto loc_007506FC;  // 00751E3D jz 0x007506FC
        if (c.eax == 0xEF6522F9u) goto loc_0075088F;  // 00751E48 jz 0x0075088F
    ua = c.eax; ub = 0xF203DF5Eu;  // 00751E4E cmp eax, 0xF203DF5E
        goto loc_00751B33;  // 00751E53 jmp 0x00751B33
    }
    if (c.eax == 0xF56955A1u) goto loc_007505C5;  // 00751E5D jz 0x007505C5
    if (c.eax != 0xF8B8E073u) goto loc_007505FD;  // 00751E68 jnz 0x007505FD
loc_00751E6E:
    c.eax = R32(c.esp + 0x8u);  // 00751E6E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00751E74 jz 0x00751E7C
        W32(c.eax, 0x0u);  // 00751E76 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00751E7C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00751E82 jz 0x00751E8A
        W32(c.eax, 0x458F30u);  // 00751E84 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00751E8A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00751E90 jz 0x00751E98
        W32(c.eax, 0x0u);  // 00751E92 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00751E98 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007505FD;  // 00751E9E jz 0x007505FD
    W32(c.eax, 0x458EC0u);  // 00751EA4 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00751EAA ret
loc_00751EAB:
    if (c.eax <= 0xFBAC8485u) {  // 00751EB0 jnbe 0x00751ECD
        if (c.eax == 0xFBAC8485u) goto loc_007505C5;  // 00751EB2 jz 0x007505C5
        if (c.eax == 0xFA79D674u) goto loc_00750823;  // 00751EBD jz 0x00750823
    ua = c.eax; ub = 0xFA9A8384u;  // 00751EC3 cmp eax, 0xFA9A8384
        goto loc_007505C3;  // 00751EC8 jmp 0x007505C3
    }
    if (c.eax == 0xFD6181BDu) goto loc_007505C5;  // 00751ED2 jz 0x007505C5
    ua = c.eax; ub = 0xFF7C2A57u;  // 00751ED8 cmp eax, 0xFF7C2A57
    goto loc_00751B33;  // 00751EDD jmp 0x00751B33
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00750480) { decomp::BroLvl_eiledorf_LookupThreadInfoByHash(ctx); }
