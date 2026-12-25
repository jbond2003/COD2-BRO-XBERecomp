// qcommon / common, agent 1 round 94: the engine's start
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Com_Init (002A7490): (the command line) the engine's start: the small heap, the cvars and commands, the file system, the pad, the resource managers one after the other, the global zone loaded, the configs run, the main cvars registered, then the server, the client and the start commands
void Com_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 002A7490 sub esp, 0x14
    Push(c, c.ebx);  // 002A7493 push ebx
    Push(c, c.esi);  // 002A7494 push esi
    Push(c, c.edi);  // 002A7495 push edi
    W8(0x93FCD0u, uint8_t(0x0u));  // 002A7496 mov byte ptr [0x0093FCD0], 0x00
    CallAt(c, 0x00299AF0, 0x002A74A2);  // 002A749D call 0x00299AF0
    c.ebx = 0x40u;  // 002A74A2 mov ebx, 0x40
    c.esi = 0x984CECu;  // 002A74A7 mov esi, 0x984CEC
    CallAt(c, 0x000280A0, 0x002A74B1);  // 002A74AC call 0x000280A0
    c.ebx = 0x20u;  // 002A74B1 mov ebx, 0x20
    c.esi = 0x987A78u;  // 002A74B6 mov esi, 0x987A78
    CallAt(c, 0x000280A0, 0x002A74C0);  // 002A74BB call 0x000280A0
    c.esi = 0x97A640u;  // 002A74C0 mov esi, 0x97A640
    CallAt(c, 0x000280A0, 0x002A74CA);  // 002A74C5 call 0x000280A0
    Push(c, 0x48u);  // 002A74CA push 0x48
    c.eax = 0u;  // 002A74CC xor eax, eax
    c.esi = 0u;  // 002A74CE xor esi, esi
    Push(c, 0x82E098u);  // 002A74D0 push 0x82E098
    c.ecx = 0x180u;  // 002A74D5 mov ecx, 0x180
    c.edi = 0x940400u;  // 002A74DA mov edi, 0x940400
    Push(c, 0x8340D0u);  // 002A74DF push 0x8340D0
    x86_rep_stos(c, kernel::g_base, 4);  // 002A74E4 rep stosd
    W32(0x95F588u, c.esi);  // 002A74E6 mov [0x0095F588], esi
    W32(0x95F58Cu, c.esi);  // 002A74EC mov [0x0095F58C], esi
    CallAt(c, 0x0029C2D0, 0x002A74F7);  // 002A74F2 call 0x0029C2D0
    W32(0x940358u, c.eax);  // 002A74F7 mov [0x00940358], eax
    CallAt(c, 0x002A23B0, 0x002A7501);  // 002A74FC call 0x002A23B0
    c.eax = R32(c.esp + 0x30u);  // 002A7501 mov eax, [esp+0x30]
    CallAt(c, 0x002938A0, 0x002A750A);  // 002A7505 call 0x002938A0
    CallAt(c, 0x002B0140, 0x002A750F);  // 002A750A call 0x002B0140
    c.eax = 0x2000u;  // 002A750F mov eax, 0x2000
    W32(0x935328u, 0x92BF90u);  // 002A7514 mov dword ptr [0x00935328], 0x92BF90
    W32(0x93532Cu, c.eax);  // 002A751E mov [0x0093532C], eax
    W32(0x935330u, c.esi);  // 002A7523 mov [0x00935330], esi
    W32(0x929C10u, 0x929CE0u);  // 002A7529 mov dword ptr [0x00929C10], 0x929CE0
    W32(0x929C14u, c.eax);  // 002A7533 mov [0x00929C14], eax
    W32(0x929C18u, c.esi);  // 002A7538 mov [0x00929C18], esi
    CallAt(c, 0x002D1460, 0x002A7543);  // 002A753E call 0x002D1460
    Push(c, c.esi);  // 002A7543 push esi
    CallAt(c, 0x0029E930, 0x002A7549);  // 002A7544 call 0x0029E930
    Push(c, 0x837CE4u);  // 002A7549 push 0x837CE4
    CallAt(c, 0x0029E930, 0x002A7553);  // 002A754E call 0x0029E930
    Push(c, 0x2C1C20u);  // 002A7553 push 0x2C1C20
    Push(c, 0x83453Cu);  // 002A7558 push 0x83453C
    CallAt(c, 0x002BA5C0, 0x002A7562);  // 002A755D call 0x002BA5C0
    Push(c, 0x2C1DB0u);  // 002A7562 push 0x2C1DB0
    Push(c, 0x834534u);  // 002A7567 push 0x834534
    CallAt(c, 0x002BA5C0, 0x002A7571);  // 002A756C call 0x002BA5C0
    Push(c, 0x2C1D60u);  // 002A7571 push 0x2C1D60
    Push(c, 0x834528u);  // 002A7576 push 0x834528
    CallAt(c, 0x002BA5C0, 0x002A7580);  // 002A757B call 0x002BA5C0
    Push(c, 0x2B3370u);  // 002A7580 push 0x2B3370
    Push(c, 0x83451Cu);  // 002A7585 push 0x83451C
    CallAt(c, 0x002BA5C0, 0x002A758F);  // 002A758A call 0x002BA5C0
    c.esp = c.esp + 0x34u;  // 002A758F add esp, 0x34
    CallAt(c, 0x002A3490, 0x002A7597);  // 002A7592 call 0x002A3490
    Push(c, c.esi);  // 002A7597 push esi
    c.ebx = 0x95FE70u;  // 002A7598 mov ebx, 0x95FE70
    CallAt(c, 0x002C5AC0, 0x002A75A2);  // 002A759D call 0x002C5AC0
    CallAt(c, 0x002CA9E0, 0x002A75A7);  // 002A75A2 call 0x002CA9E0
    CallAt(c, 0x00055E40, 0x002A75AC);  // 002A75A7 call 0x00055E40
    Push(c, 0x11F0u);  // 002A75AC push 0x11F0
    Push(c, 0x4u);  // 002A75B1 push 0x04
    CallAt(c, 0x00042C60, 0x002A75B8);  // 002A75B3 call 0x00042C60
    c.ebx = 0u;  // 002A75B8 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 002A75BA add esp, 0x08
    if (c.eax != c.ebx) {  // 002A75BF jz 0x002A75CF
        c.edi = c.eax;  // 002A75C1 mov edi, eax
        CallAt(c, 0x00330640, 0x002A75C8);  // 002A75C3 call 0x00330640
        W32(0x95F480u, c.eax);  // 002A75C8 mov [0x0095F480], eax
        goto loc_002A75D5;  // 002A75CD jmp 0x002A75D5
    }
    W32(0x95F480u, c.ebx);  // 002A75CF mov [0x0095F480], ebx
loc_002A75D5:
    Push(c, 0x57Cu);  // 002A75D5 push 0x57C
    Push(c, 0x4u);  // 002A75DA push 0x04
    CallAt(c, 0x00042C60, 0x002A75E1);  // 002A75DC call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A75E1 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A75E6 jz 0x002A75F6
        c.esi = c.eax;  // 002A75E8 mov esi, eax
        CallAt(c, 0x00290020, 0x002A75EF);  // 002A75EA call 0x00290020
        W32(0x95F638u, c.eax);  // 002A75EF mov [0x0095F638], eax
        goto loc_002A75FC;  // 002A75F4 jmp 0x002A75FC
    }
    W32(0x95F638u, c.ebx);  // 002A75F6 mov [0x0095F638], ebx
loc_002A75FC:
    Push(c, 0x2Cu);  // 002A75FC push 0x2C
    Push(c, 0x4u);  // 002A75FE push 0x04
    CallAt(c, 0x00042C60, 0x002A7605);  // 002A7600 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7605 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A760A jz 0x002A761A
        c.esi = c.eax;  // 002A760C mov esi, eax
        CallAt(c, 0x002909D0, 0x002A7613);  // 002A760E call 0x002909D0
        W32(0x95F62Cu, c.eax);  // 002A7613 mov [0x0095F62C], eax
        goto loc_002A7620;  // 002A7618 jmp 0x002A7620
    }
    W32(0x95F62Cu, c.ebx);  // 002A761A mov [0x0095F62C], ebx
loc_002A7620:
    Push(c, 0x1E8u);  // 002A7620 push 0x1E8
    Push(c, 0x4u);  // 002A7625 push 0x04
    CallAt(c, 0x00042C60, 0x002A762C);  // 002A7627 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A762C add esp, 0x08
    if (c.eax != c.ebx) {  // 002A7631 jz 0x002A7641
        c.esi = c.eax;  // 002A7633 mov esi, eax
        CallAt(c, 0x0028EC30, 0x002A763A);  // 002A7635 call 0x0028EC30
        W32(0x95F630u, c.eax);  // 002A763A mov [0x0095F630], eax
        goto loc_002A7647;  // 002A763F jmp 0x002A7647
    }
    W32(0x95F630u, c.ebx);  // 002A7641 mov [0x0095F630], ebx
loc_002A7647:
    CallAt(c, 0x000239C0, 0x002A764C);  // 002A7647 call 0x000239C0
    CallAt(c, 0x00023900, 0x002A7651);  // 002A764C call 0x00023900
    CallAt(c, 0x00023960, 0x002A7656);  // 002A7651 call 0x00023960
    CallAt(c, 0x00023F90, 0x002A765B);  // 002A7656 call 0x00023F90
    Push(c, 0x601Cu);  // 002A765B push 0x601C
    Push(c, 0x4u);  // 002A7660 push 0x04
    CallAt(c, 0x00042C60, 0x002A7667);  // 002A7662 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7667 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A766C jz 0x002A767C
        c.esi = c.eax;  // 002A766E mov esi, eax
        CallAt(c, 0x002BDA60, 0x002A7675);  // 002A7670 call 0x002BDA60
        W32(0x95F4C4u, c.eax);  // 002A7675 mov [0x0095F4C4], eax
        goto loc_002A7682;  // 002A767A jmp 0x002A7682
    }
    W32(0x95F4C4u, c.ebx);  // 002A767C mov [0x0095F4C4], ebx
loc_002A7682:
    CallAt(c, 0x00023ED0, 0x002A7687);  // 002A7682 call 0x00023ED0
    Push(c, 0x4u);  // 002A7687 push 0x04
    Push(c, 0x4u);  // 002A7689 push 0x04
    CallAt(c, 0x00042C60, 0x002A7690);  // 002A768B call 0x00042C60
    Push(c, 0x20u);  // 002A7690 push 0x20
    Push(c, 0x4u);  // 002A7692 push 0x04
    W32(0x95F4C8u, c.eax);  // 002A7694 mov [0x0095F4C8], eax
    CallAt(c, 0x00042C60, 0x002A769E);  // 002A7699 call 0x00042C60
    c.esp = c.esp + 0x10u;  // 002A769E add esp, 0x10
    if (c.eax != c.ebx) {  // 002A76A3 jz 0x002A76D8
        LoadSS(c, 0, R32(0x83EB20u));  // 002A76A5 movss xmm0, dword ptr [0x0083EB20]
        W32(c.eax, c.ebx);  // 002A76AD mov [eax], ebx
        W32(c.eax + 0x4u, c.ebx);  // 002A76AF mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002A76B2 movss [eax+0x08], xmm0
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002A76B7 movss [eax+0x10], xmm0
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002A76BC movss [eax+0x0C], xmm0
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002A76C1 movss [eax+0x14], xmm0
        c.xmm[0] = X86Xmm{};  // 002A76C6 xorps xmm0, xmm0
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002A76C9 movss [eax+0x18], xmm0
        W32(c.eax + 0x1Cu, c.ebx);  // 002A76CE mov [eax+0x1C], ebx
        W32(0x95F4CCu, c.eax);  // 002A76D1 mov [0x0095F4CC], eax
        goto loc_002A76DE;  // 002A76D6 jmp 0x002A76DE
    }
    W32(0x95F4CCu, c.ebx);  // 002A76D8 mov [0x0095F4CC], ebx
loc_002A76DE:
    Push(c, 0x1E0u);  // 002A76DE push 0x1E0
    Push(c, 0x10u);  // 002A76E3 push 0x10
    CallAt(c, 0x00042C60, 0x002A76EA);  // 002A76E5 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A76EA add esp, 0x08
    if (c.eax != c.ebx) {  // 002A76EF jz 0x002A76FF
        c.esi = c.eax;  // 002A76F1 mov esi, eax
        CallAt(c, 0x0028F620, 0x002A76F8);  // 002A76F3 call 0x0028F620
        W32(0x95F640u, c.eax);  // 002A76F8 mov [0x0095F640], eax
        goto loc_002A7705;  // 002A76FD jmp 0x002A7705
    }
    W32(0x95F640u, c.ebx);  // 002A76FF mov [0x0095F640], ebx
loc_002A7705:
    CallAt(c, 0x00023FF0, 0x002A770A);  // 002A7705 call 0x00023FF0
    Push(c, 0x8E30u);  // 002A770A push 0x8E30
    Push(c, 0x10u);  // 002A770F push 0x10
    CallAt(c, 0x00042C60, 0x002A7716);  // 002A7711 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7716 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A771B jz 0x002A772B
        c.esi = c.eax;  // 002A771D mov esi, eax
        CallAt(c, 0x0029FBD0, 0x002A7724);  // 002A771F call 0x0029FBD0
        W32(0x95F5B4u, c.eax);  // 002A7724 mov [0x0095F5B4], eax
        goto loc_002A7731;  // 002A7729 jmp 0x002A7731
    }
    W32(0x95F5B4u, c.ebx);  // 002A772B mov [0x0095F5B4], ebx
loc_002A7731:
    CallAt(c, 0x00023F30, 0x002A7736);  // 002A7731 call 0x00023F30
    CallAt(c, 0x00023A20, 0x002A773B);  // 002A7736 call 0x00023A20
    Push(c, 0x1A8u);  // 002A773B push 0x1A8
    Push(c, 0x4u);  // 002A7740 push 0x04
    CallAt(c, 0x00042C60, 0x002A7747);  // 002A7742 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7747 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A774C jz 0x002A775C
        c.esi = c.eax;  // 002A774E mov esi, eax
        CallAt(c, 0x002C03E0, 0x002A7755);  // 002A7750 call 0x002C03E0
        W32(0x95F4F8u, c.eax);  // 002A7755 mov [0x0095F4F8], eax
        goto loc_002A7762;  // 002A775A jmp 0x002A7762
    }
    W32(0x95F4F8u, c.ebx);  // 002A775C mov [0x0095F4F8], ebx
loc_002A7762:
    CallAt(c, 0x00024050, 0x002A7767);  // 002A7762 call 0x00024050
    Push(c, 0x198u);  // 002A7767 push 0x198
    Push(c, 0x4u);  // 002A776C push 0x04
    CallAt(c, 0x00042C60, 0x002A7773);  // 002A776E call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7773 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A7778 jz 0x002A7788
        c.edx = c.eax;  // 002A777A mov edx, eax
        CallAt(c, 0x002B1190, 0x002A7781);  // 002A777C call 0x002B1190
        W32(0x95F4F4u, c.eax);  // 002A7781 mov [0x0095F4F4], eax
        goto loc_002A778E;  // 002A7786 jmp 0x002A778E
    }
    W32(0x95F4F4u, c.ebx);  // 002A7788 mov [0x0095F4F4], ebx
loc_002A778E:
    CallAt(c, 0x00023E70, 0x002A7793);  // 002A778E call 0x00023E70
    Push(c, 0x800u);  // 002A7793 push 0x800
    Push(c, 0x1u);  // 002A7798 push 0x01
    CallAt(c, 0x00042C60, 0x002A779F);  // 002A779A call 0x00042C60
    Push(c, 0x598u);  // 002A779F push 0x598
    Push(c, 0x4u);  // 002A77A4 push 0x04
    W32(0x95F5E0u, c.eax);  // 002A77A6 mov [0x0095F5E0], eax
    CallAt(c, 0x00042C60, 0x002A77B0);  // 002A77AB call 0x00042C60
    c.esp = c.esp + 0x10u;  // 002A77B0 add esp, 0x10
    if (c.eax != c.ebx) {  // 002A77B5 jz 0x002A77C5
        c.esi = c.eax;  // 002A77B7 mov esi, eax
        CallAt(c, 0x002CDCA0, 0x002A77BE);  // 002A77B9 call 0x002CDCA0
        W32(0x95F4E0u, c.eax);  // 002A77BE mov [0x0095F4E0], eax
        goto loc_002A77CB;  // 002A77C3 jmp 0x002A77CB
    }
    W32(0x95F4E0u, c.ebx);  // 002A77C5 mov [0x0095F4E0], ebx
loc_002A77CB:
    Push(c, 0x184u);  // 002A77CB push 0x184
    Push(c, 0x4u);  // 002A77D0 push 0x04
    CallAt(c, 0x00042C60, 0x002A77D7);  // 002A77D2 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A77D7 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A77DC jz 0x002A77EA
        CallAt(c, 0x002B6FC0, 0x002A77E3);  // 002A77DE call 0x002B6FC0
        W32(0x95F564u, c.eax);  // 002A77E3 mov [0x0095F564], eax
        goto loc_002A77F0;  // 002A77E8 jmp 0x002A77F0
    }
    W32(0x95F564u, c.ebx);  // 002A77EA mov [0x0095F564], ebx
loc_002A77F0:
    CallAt(c, 0x00234450, 0x002A77F5);  // 002A77F0 call 0x00234450
    Push(c, 0x328u);  // 002A77F5 push 0x328
    Push(c, 0x4u);  // 002A77FA push 0x04
    CallAt(c, 0x00042C60, 0x002A7801);  // 002A77FC call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7801 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A7806 jz 0x002A7816
        c.esi = c.eax;  // 002A7808 mov esi, eax
        CallAt(c, 0x002D8A10, 0x002A780F);  // 002A780A call 0x002D8A10
        W32(0x95F4FCu, c.eax);  // 002A780F mov [0x0095F4FC], eax
        goto loc_002A781C;  // 002A7814 jmp 0x002A781C
    }
    W32(0x95F4FCu, c.ebx);  // 002A7816 mov [0x0095F4FC], ebx
loc_002A781C:
    Push(c, 0x1E0u);  // 002A781C push 0x1E0
    Push(c, 0x10u);  // 002A7821 push 0x10
    CallAt(c, 0x00042C60, 0x002A7828);  // 002A7823 call 0x00042C60
    c.esp = c.esp + 0x8u;  // 002A7828 add esp, 0x08
    if (c.eax != c.ebx) {  // 002A782D jz 0x002A783F
        c.ebx = c.eax;  // 002A782F mov ebx, eax
        CallAt(c, 0x002D0D60, 0x002A7836);  // 002A7831 call 0x002D0D60
        W32(0x95F500u, c.eax);  // 002A7836 mov [0x0095F500], eax
        c.ebx = 0u;  // 002A783B xor ebx, ebx
        goto loc_002A7845;  // 002A783D jmp 0x002A7845
    }
    W32(0x95F500u, c.ebx);  // 002A783F mov [0x0095F500], ebx
loc_002A7845:
    CallAt(c, 0x00023D80, 0x002A784A);  // 002A7845 call 0x00023D80
    CallAt(c, 0x00024260, 0x002A784F);  // 002A784A call 0x00024260
    Push(c, 0x100u);  // 002A784F push 0x100
    Push(c, 0x82E098u);  // 002A7854 push 0x82E098
    Push(c, 0x83BE30u);  // 002A7859 push 0x83BE30
    W8(0x940178u, uint8_t((c.ebx & 0xFF)));  // 002A785E mov byte ptr [0x00940178], bl
    CallAt(c, 0x0029C2D0, 0x002A7869);  // 002A7864 call 0x0029C2D0
    c.esp = c.esp + 0xCu;  // 002A7869 add esp, 0x0C
    c.esi = 0x95F8D0u;  // 002A786C mov esi, 0x95F8D0
    W32(0x95F674u, c.eax);  // 002A7871 mov [0x0095F674], eax
    CallAt(c, 0x00337050, 0x002A787B);  // 002A7876 call 0x00337050
    Push(c, 0x1Cu);  // 002A787B push 0x1C
    CallAt(c, 0x00042C10, 0x002A7882);  // 002A787D call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002A7882 add esp, 0x04
    if (c.eax != c.ebx) {  // 002A7887 jz 0x002A7896
        Push(c, c.eax);  // 002A7889 push eax
        CallAt(c, 0x00331680, 0x002A788F);  // 002A788A call 0x00331680
        W32(0x95F8FCu, c.eax);  // 002A788F mov [0x0095F8FC], eax
        goto loc_002A789C;  // 002A7894 jmp 0x002A789C
    }
    W32(0x95F8FCu, c.ebx);  // 002A7896 mov [0x0095F8FC], ebx
loc_002A789C:
    Push(c, 0x64u);  // 002A789C push 0x64
    CallAt(c, 0x00042C10, 0x002A78A3);  // 002A789E call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002A78A3 add esp, 0x04
    if (c.eax != c.ebx) {  // 002A78A8 jz 0x002A78B8
        c.esi = c.eax;  // 002A78AA mov esi, eax
        CallAt(c, 0x0031A020, 0x002A78B1);  // 002A78AC call 0x0031A020
        W32(0x95F8F0u, c.eax);  // 002A78B1 mov [0x0095F8F0], eax
        goto loc_002A78BE;  // 002A78B6 jmp 0x002A78BE
    }
    W32(0x95F8F0u, c.ebx);  // 002A78B8 mov [0x0095F8F0], ebx
loc_002A78BE:
    c.edi = R32(0x95F534u);  // 002A78BE mov edi, [0x0095F534]
    CallAt(c, 0x002DDEA0, 0x002A78C9);  // 002A78C4 call 0x002DDEA0
    c.xmm[0] = X86Xmm{};  // 002A78C9 xorps xmm0, xmm0
    c.eax = R32(0x95F638u);  // 002A78CC mov eax, [0x0095F638]
    c.esp = c.esp - 0x10u;  // 002A78D1 sub esp, 0x10
    c.ecx = c.esp;  // 002A78D4 mov ecx, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A78D6 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 002A78DC mov edx, [esp+0x20]
    W32(c.ecx, c.edx);  // 002A78E0 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002A78E2 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 002A78E8 mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 002A78EC mov [ecx+0x04], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002A78EF movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 002A78F5 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 002A78F9 mov [ecx+0x08], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002A78FC movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 002A7902 mov edx, [esp+0x2C]
    Push(c, 0x837CD4u);  // 002A7906 push 0x837CD4
    Push(c, c.ebx);  // 002A790B push ebx
    W32(c.eax + 0x35Cu, 0x299780u);  // 002A790C mov dword ptr [eax+0x35C], 0x299780
    W32(c.ecx + 0xCu, c.edx);  // 002A7916 mov [ecx+0x0C], edx
    CallAt(c, 0x00292D10, 0x002A791E);  // 002A7919 call 0x00292D10
    CallAt(c, 0x00055E40, 0x002A7923);  // 002A791E call 0x00055E40
    c.ecx = c.eax;  // 002A7923 mov ecx, eax
    CallAt(c, 0x00055E70, 0x002A792A);  // 002A7925 call 0x00055E70
    c.eax = R32(0x95F638u);  // 002A792A mov eax, [0x0095F638]
    c.esi = R32(c.eax + 0x18u);  // 002A792F mov esi, [eax+0x18]
    if (c.esi == c.ebx) {  // 002A7934 jnz 0x002A793A
        c.esi = 0u;  // 002A7936 xor esi, esi
        goto loc_002A796C;  // 002A7938 jmp 0x002A796C
    }
    c.ecx = c.esp + 0xCu;  // 002A793A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002A793E push ecx
    c.ebx = c.esi + 0x8u;  // 002A793F lea ebx, [esi+0x08]
    W32(c.esp + 0x10u, 0x837CC8u);  // 002A7942 mov dword ptr [esp+0x10], 0x837CC8
    CallAt(c, 0x000249A0, 0x002A794F);  // 002A794A call 0x000249A0
    if (c.eax == 0) {  // 002A7951 jnz 0x002A7957
        c.esi = 0u;  // 002A7953 xor esi, esi
        goto loc_002A7966;  // 002A7955 jmp 0x002A7966
    }
    c.eax = R32(c.eax);  // 002A7957 mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 002A795C jb 0x002A7960
        c.eax = 0u;  // 002A795E xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 002A7960 mov edx, [esi+0x14]
    c.esi = R32(c.edx + c.eax * 4);  // 002A7963 mov esi, [edx+eax*4]
loc_002A7966:
    c.ebx = 0u;  // 002A7966 xor ebx, ebx
    if (c.esi != 0) goto loc_002A7975;  // 002A796A jnz 0x002A7975
loc_002A796C:
    CallAt(c, 0x00042460, 0x002A7971);  // 002A796C call 0x00042460
    if (c.esi == c.ebx) goto loc_002A7988;  // 002A7973 jz 0x002A7988
loc_002A7975:
    c.eax = R32(0x8D9D38u);  // 002A7975 mov eax, [0x008D9D38]
    c.xmm[0] = X86Xmm{};  // 002A797A xorps xmm0, xmm0
    c.eax = c.eax + 1u;  // 002A797D inc eax
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002A797E movss [esi+0x34], xmm0
    W32(0x8D9D38u, c.eax);  // 002A7983 mov [0x008D9D38], eax
loc_002A7988:
    c.ecx = R32(0x95F638u);  // 002A7988 mov ecx, [0x0095F638]
    Push(c, c.esi);  // 002A798E push esi
    CallAt(c, 0x00292D70, 0x002A7994);  // 002A798F call 0x00292D70
    c.esi = 0x988770u;  // 002A7994 mov esi, 0x988770
    CallAt(c, 0x0023B360, 0x002A799E);  // 002A7999 call 0x0023B360
    c.eax = R32(0x95F638u);  // 002A799E mov eax, [0x0095F638]
    c.edi = R32(0x95F4C0u);  // 002A79A3 mov edi, [0x0095F4C0]
    W32(c.eax + 0x35Cu, c.ebx);  // 002A79A9 mov [eax+0x35C], ebx
    CallAt(c, 0x002CE9C0, 0x002A79B4);  // 002A79AF call 0x002CE9C0
    CallAt(c, 0x0029FE70, 0x002A79B9);  // 002A79B4 call 0x0029FE70
    c.eax = R32(0x935330u);  // 002A79B9 mov eax, [0x00935330]
    c.edx = R32(0x93532Cu);  // 002A79BE mov edx, [0x0093532C]
    c.esi = R32(0x935328u);  // 002A79C4 mov esi, [0x00935328]
    c.ecx = c.eax + 0x12u;  // 002A79CA lea ecx, [eax+0x12]
    if (int32_t(c.ecx) < int32_t(c.edx)) {  // 002A79CF jnl 0x002A7A08
        c.edi = R32(0x837CB4u);  // 002A79D1 mov edi, [0x00837CB4]
        c.eax = c.eax + c.esi;  // 002A79D7 add eax, esi
        W32(c.eax, c.edi);  // 002A79D9 mov [eax], edi
        c.edi = R32(0x837CB8u);  // 002A79DB mov edi, [0x00837CB8]
        W32(c.eax + 0x4u, c.edi);  // 002A79E1 mov [eax+0x04], edi
        c.edi = R32(0x837CBCu);  // 002A79E4 mov edi, [0x00837CBC]
        W32(c.eax + 0x8u, c.edi);  // 002A79EA mov [eax+0x08], edi
        c.edi = R32(0x837CC0u);  // 002A79ED mov edi, [0x00837CC0]
        W32(c.eax + 0xCu, c.edi);  // 002A79F3 mov [eax+0x0C], edi
        SetLow16(c.edi, uint32_t(R16(0x837CC4u)));  // 002A79F6 mov di, word ptr [0x00837CC4]
        W16(c.eax + 0x10u, uint16_t((c.edi & 0xFFFF)));  // 002A79FD mov word ptr [eax+0x10], di
        c.eax = c.ecx;  // 002A7A01 mov eax, ecx
        W32(0x935330u, c.eax);  // 002A7A03 mov [0x00935330], eax
    }
    c.ecx = c.eax + 0xDu;  // 002A7A08 lea ecx, [eax+0x0D]
    if (int32_t(c.ecx) < int32_t(c.edx)) {  // 002A7A0D jnl 0x002A7A43
        c.edi = R32(0x837CA4u);  // 002A7A0F mov edi, [0x00837CA4]
        c.eax = c.eax + c.esi;  // 002A7A15 add eax, esi
        W32(c.eax, c.edi);  // 002A7A17 mov [eax], edi
        c.edi = R32(0x837CA8u);  // 002A7A19 mov edi, [0x00837CA8]
        W32(c.eax + 0x4u, c.edi);  // 002A7A1F mov [eax+0x04], edi
        c.edi = R32(0x837CACu);  // 002A7A22 mov edi, [0x00837CAC]
        W32(c.eax + 0x8u, c.edi);  // 002A7A28 mov [eax+0x08], edi
        W32(c.esp + 0xCu, c.edx);  // 002A7A2B mov [esp+0x0C], edx
        SetLow8(c.edx, uint32_t(R8(0x837CB0u)));  // 002A7A2F mov dl, byte ptr [0x00837CB0]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 002A7A35 mov byte ptr [eax+0x0C], dl
        c.edx = R32(c.esp + 0xCu);  // 002A7A38 mov edx, [esp+0x0C]
        c.eax = c.ecx;  // 002A7A3C mov eax, ecx
        W32(0x935330u, c.eax);  // 002A7A3E mov [0x00935330], eax
    }
    c.ecx = c.eax + 0x12u;  // 002A7A43 lea ecx, [eax+0x12]
    if (int32_t(c.ecx) < int32_t(c.edx)) {  // 002A7A48 jnl 0x002A7A80
        c.edx = R32(0x837C90u);  // 002A7A4A mov edx, [0x00837C90]
        c.eax = c.eax + c.esi;  // 002A7A50 add eax, esi
        W32(c.eax, c.edx);  // 002A7A52 mov [eax], edx
        c.edx = R32(0x837C94u);  // 002A7A54 mov edx, [0x00837C94]
        W32(c.eax + 0x4u, c.edx);  // 002A7A5A mov [eax+0x04], edx
        c.edx = R32(0x837C98u);  // 002A7A5D mov edx, [0x00837C98]
        W32(c.eax + 0x8u, c.edx);  // 002A7A63 mov [eax+0x08], edx
        c.edx = R32(0x837C9Cu);  // 002A7A66 mov edx, [0x00837C9C]
        W32(c.eax + 0xCu, c.edx);  // 002A7A6C mov [eax+0x0C], edx
        SetLow16(c.edx, uint32_t(R16(0x837CA0u)));  // 002A7A6F mov dx, word ptr [0x00837CA0]
        W16(c.eax + 0x10u, uint16_t((c.edx & 0xFFFF)));  // 002A7A76 mov word ptr [eax+0x10], dx
        W32(0x935330u, c.ecx);  // 002A7A7A mov [0x00935330], ecx
    }
    CallAt(c, 0x002999E0, 0x002A7A85);  // 002A7A80 call 0x002999E0
    if (c.eax != 0) {  // 002A7A87 jz 0x002A7A93
        c.eax = 0x837C7Cu;  // 002A7A89 mov eax, 0x837C7C
        CallAt(c, 0x002AABB0, 0x002A7A93);  // 002A7A8E call 0x002AABB0
    }
    CallAt(c, 0x002C62B0, 0x002A7A98);  // 002A7A93 call 0x002C62B0
    c.edi = 0x8DCE30u;  // 002A7A98 mov edi, 0x8DCE30
    CallAt(c, 0x00332E20, 0x002A7AA2);  // 002A7A9D call 0x00332E20
    Push(c, c.ebx);  // 002A7AA2 push ebx
    CallAt(c, 0x0029E930, 0x002A7AA8);  // 002A7AA3 call 0x0029E930
    c.eax = R32(0x95F580u);  // 002A7AA8 mov eax, [0x0095F580]
    c.ecx = R32(0x95F578u);  // 002A7AAD mov ecx, [0x0095F578]
    c.esp = c.esp + 0x4u;  // 002A7AB3 add esp, 0x04
    if (c.eax != c.ecx) {  // 002A7AB8 jz 0x002A7AC9
        CallAt(c, 0x00297990, 0x002A7ABF);  // 002A7ABA call 0x00297990
        c.eax = R32(0x95F578u);  // 002A7ABF mov eax, [0x0095F578]
        W32(0x95F580u, c.eax);  // 002A7AC4 mov [0x0095F580], eax
    }
    c.eax = R32(0x95F584u);  // 002A7AC9 mov eax, [0x0095F584]
    if (c.eax != R32(0x95F57Cu)) {  // 002A7AD4 jz 0x002A7AE7
        CallAt(c, 0x00297950, 0x002A7ADB);  // 002A7AD6 call 0x00297950
        c.ecx = R32(0x95F57Cu);  // 002A7ADB mov ecx, [0x0095F57C]
        W32(0x95F584u, c.ecx);  // 002A7AE1 mov [0x0095F584], ecx
    }
    SetLow8(c.ecx, uint32_t(R8(0x95EE01u)));  // 002A7AE7 mov cl, byte ptr [0x0095EE01]
    c.eax = R32(0x9403ECu);  // 002A7AED mov eax, [0x009403EC]
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, 0x1u);  // 002A7AF4 push 0x01
    SetLow8(c.edx, (ua == ub) ? 1u : 0u);  // 002A7AF6 setz dl
    c.eax = c.eax & 0xFFFFFFFEu;  // 002A7AF9 and eax, 0xFFFFFFFE
    Push(c, 0x82E098u);  // 002A7AFC push 0x82E098
    Push(c, 0x837C70u);  // 002A7B01 push 0x837C70
    W8(0x95F918u, uint8_t((c.edx & 0xFF)));  // 002A7B06 mov byte ptr [0x0095F918], dl
    W32(0x9403ECu, c.eax);  // 002A7B0C mov [0x009403EC], eax
    CallAt(c, 0x0029C2D0, 0x002A7B16);  // 002A7B11 call 0x0029C2D0
    Push(c, 0x100u);  // 002A7B16 push 0x100
    Push(c, 0x82E098u);  // 002A7B1B push 0x82E098
    Push(c, 0x837CE4u);  // 002A7B20 push 0x837CE4
    W32(0x94770Cu, c.eax);  // 002A7B25 mov [0x0094770C], eax
    CallAt(c, 0x0029C2D0, 0x002A7B2F);  // 002A7B2A call 0x0029C2D0
    Push(c, 0x100u);  // 002A7B2F push 0x100
    Push(c, 0x82E098u);  // 002A7B34 push 0x82E098
    Push(c, 0x837C5Cu);  // 002A7B39 push 0x837C5C
    W32(0x93FC18u, c.eax);  // 002A7B3E mov [0x0093FC18], eax
    CallAt(c, 0x0029C2D0, 0x002A7B48);  // 002A7B43 call 0x0029C2D0
    Push(c, c.ebx);  // 002A7B48 push ebx
    Push(c, 0x82E098u);  // 002A7B49 push 0x82E098
    Push(c, 0x837C54u);  // 002A7B4E push 0x837C54
    W32(0x9472F0u, c.eax);  // 002A7B53 mov [0x009472F0], eax
    CallAt(c, 0x0029C2D0, 0x002A7B5D);  // 002A7B58 call 0x0029C2D0
    Push(c, c.ebx);  // 002A7B5D push ebx
    Push(c, 0x82E098u);  // 002A7B5E push 0x82E098
    Push(c, 0x837C48u);  // 002A7B63 push 0x837C48
    W32(0x93FCCCu, c.eax);  // 002A7B68 mov [0x0093FCCC], eax
    CallAt(c, 0x0029C2D0, 0x002A7B72);  // 002A7B6D call 0x0029C2D0
    Push(c, 0x208u);  // 002A7B72 push 0x208
    Push(c, 0x82E058u);  // 002A7B77 push 0x82E058
    Push(c, 0x837C3Cu);  // 002A7B7C push 0x837C3C
    W32(0x93FC20u, c.eax);  // 002A7B81 mov [0x0093FC20], eax
    CallAt(c, 0x0029C2D0, 0x002A7B8B);  // 002A7B86 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002A7B8B add esp, 0x48
    Push(c, 0x200u);  // 002A7B8E push 0x200
    Push(c, 0x82E098u);  // 002A7B93 push 0x82E098
    Push(c, 0x837C30u);  // 002A7B98 push 0x837C30
    W32(0x93FCE4u, c.eax);  // 002A7B9D mov [0x0093FCE4], eax
    CallAt(c, 0x0029C2D0, 0x002A7BA7);  // 002A7BA2 call 0x0029C2D0
    Push(c, 0x200u);  // 002A7BA7 push 0x200
    Push(c, 0x82E098u);  // 002A7BAC push 0x82E098
    Push(c, 0x837C28u);  // 002A7BB1 push 0x837C28
    W32(0x93FCC0u, c.eax);  // 002A7BB6 mov [0x0093FCC0], eax
    CallAt(c, 0x0029C2D0, 0x002A7BC0);  // 002A7BBB call 0x0029C2D0
    Push(c, c.ebx);  // 002A7BC0 push ebx
    Push(c, 0x82E098u);  // 002A7BC1 push 0x82E098
    Push(c, 0x837C1Cu);  // 002A7BC6 push 0x837C1C
    W32(0x93FCB4u, c.eax);  // 002A7BCB mov [0x0093FCB4], eax
    CallAt(c, 0x0029C2D0, 0x002A7BD5);  // 002A7BD0 call 0x0029C2D0
    Push(c, c.ebx);  // 002A7BD5 push ebx
    Push(c, 0x82E098u);  // 002A7BD6 push 0x82E098
    Push(c, 0x82CA00u);  // 002A7BDB push 0x82CA00
    W32(0x9403E8u, c.eax);  // 002A7BE0 mov [0x009403E8], eax
    CallAt(c, 0x0029C2D0, 0x002A7BEA);  // 002A7BE5 call 0x0029C2D0
    Push(c, c.ebx);  // 002A7BEA push ebx
    Push(c, 0x82E098u);  // 002A7BEB push 0x82E098
    Push(c, 0x837C0Cu);  // 002A7BF0 push 0x837C0C
    W32(0x93FCD8u, c.eax);  // 002A7BF5 mov [0x0093FCD8], eax
    CallAt(c, 0x0029C2D0, 0x002A7BFF);  // 002A7BFA call 0x0029C2D0
    Push(c, 0x40u);  // 002A7BFF push 0x40
    Push(c, 0x82E098u);  // 002A7C01 push 0x82E098
    Push(c, 0x832CB8u);  // 002A7C06 push 0x832CB8
    W32(0x93FCBCu, c.eax);  // 002A7C0B mov [0x0093FCBC], eax
    CallAt(c, 0x0029C2D0, 0x002A7C15);  // 002A7C10 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002A7C15 add esp, 0x48
    Push(c, 0x40u);  // 002A7C18 push 0x40
    Push(c, 0x82E098u);  // 002A7C1A push 0x82E098
    Push(c, 0x834184u);  // 002A7C1F push 0x834184
    W32(0x93FCF0u, c.eax);  // 002A7C24 mov [0x0093FCF0], eax
    CallAt(c, 0x0029C2D0, 0x002A7C2E);  // 002A7C29 call 0x0029C2D0
    Push(c, c.ebx);  // 002A7C2E push ebx
    Push(c, 0x82E098u);  // 002A7C2F push 0x82E098
    Push(c, 0x837BFCu);  // 002A7C34 push 0x837BFC
    W32(0x947704u, c.eax);  // 002A7C39 mov [0x00947704], eax
    CallAt(c, 0x0029C2D0, 0x002A7C43);  // 002A7C3E call 0x0029C2D0
    W32(0x9472E8u, c.eax);  // 002A7C43 mov [0x009472E8], eax
    c.eax = R32(0x93FC18u);  // 002A7C48 mov eax, [0x0093FC18]
    c.esp = c.esp + 0x18u;  // 002A7C4D add esp, 0x18
    if (c.eax == c.ebx) goto loc_002A7C89;  // 002A7C52 jz 0x002A7C89
    if (R32(c.eax + 0x20u) == c.ebx) goto loc_002A7C89;  // 002A7C57 jz 0x002A7C89
    Push(c, 0x297090u);  // 002A7C59 push 0x297090
    Push(c, 0x837BF4u);  // 002A7C5E push 0x837BF4
    CallAt(c, 0x002BA5C0, 0x002A7C68);  // 002A7C63 call 0x002BA5C0
    Push(c, 0x293850u);  // 002A7C68 push 0x293850
    Push(c, 0x837BECu);  // 002A7C6D push 0x837BEC
    CallAt(c, 0x002BA5C0, 0x002A7C77);  // 002A7C72 call 0x002BA5C0
    Push(c, 0x29E8D0u);  // 002A7C77 push 0x29E8D0
    Push(c, 0x837BE4u);  // 002A7C7C push 0x837BE4
    CallAt(c, 0x002BA5C0, 0x002A7C86);  // 002A7C81 call 0x002BA5C0
    c.esp = c.esp + 0x18u;  // 002A7C86 add esp, 0x18
loc_002A7C89:
    Push(c, 0x2A6DC0u);  // 002A7C89 push 0x2A6DC0
    Push(c, 0x82AC38u);  // 002A7C8E push 0x82AC38
    CallAt(c, 0x002BA5C0, 0x002A7C98);  // 002A7C93 call 0x002BA5C0
    Push(c, 0x293820u);  // 002A7C98 push 0x293820
    Push(c, 0x837BD8u);  // 002A7C9D push 0x837BD8
    CallAt(c, 0x002BA5C0, 0x002A7CA7);  // 002A7CA2 call 0x002BA5C0
    Push(c, 0x293810u);  // 002A7CA7 push 0x293810
    Push(c, 0x837BC8u);  // 002A7CAC push 0x837BC8
    CallAt(c, 0x002BA5C0, 0x002A7CB6);  // 002A7CB1 call 0x002BA5C0
    Push(c, 0x1u);  // 002A7CB6 push 0x01
    Push(c, 0x83CAB0u);  // 002A7CB8 push 0x83CAB0
    Push(c, 0x83CAA8u);  // 002A7CBD push 0x83CAA8
    CallAt(c, 0x0029C030, 0x002A7CC7);  // 002A7CC2 call 0x0029C030
    Push(c, 0x3F800000u);  // 002A7CC7 push 0x3F800000
    Push(c, 0x83CA9Cu);  // 002A7CCC push 0x83CA9C
    CallAt(c, 0x0029FDD0, 0x002A7CD6);  // 002A7CD1 call 0x0029FDD0
    CallAt(c, 0x002BE180, 0x002A7CDB);  // 002A7CD6 call 0x002BE180
    CallAt(c, 0x002C0CE0, 0x002A7CE0);  // 002A7CDB call 0x002C0CE0
    CallAt(c, 0x002A8410, 0x002A7CE5);  // 002A7CE0 call 0x002A8410
    Push(c, 0x1A4u);  // 002A7CE5 push 0x1A4
    Push(c, c.ebx);  // 002A7CEA push ebx
    Push(c, 0x927C38u);  // 002A7CEB push 0x927C38
    CallAt(c, 0x002971A0, 0x002A7CF5);  // 002A7CF0 call 0x002971A0
    c.esp = c.esp + 0x38u;  // 002A7CF5 add esp, 0x38
    CallAt(c, 0x002F48E0, 0x002A7CFD);  // 002A7CF8 call 0x002F48E0
    CallAt(c, 0x002F20A0, 0x002A7D02);  // 002A7CFD call 0x002F20A0
    c.esi = 0x8DCE30u;  // 002A7D02 mov esi, 0x8DCE30
    CallAt(c, 0x0032CF50, 0x002A7D0C);  // 002A7D07 call 0x0032CF50
    c.edi = c.esi;  // 002A7D0C mov edi, esi
    CallAt(c, 0x00332E20, 0x002A7D13);  // 002A7D0E call 0x00332E20
    CallAt(c, 0x0029C6B0, 0x002A7D18);  // 002A7D13 call 0x0029C6B0
    W32(0x947710u, c.eax);  // 002A7D18 mov [0x00947710], eax
    CallAt(c, 0x002970C0, 0x002A7D22);  // 002A7D1D call 0x002970C0
    Push(c, 0x1u);  // 002A7D22 push 0x01
    Push(c, 0x82E058u);  // 002A7D24 push 0x82E058
    Push(c, 0x835238u);  // 002A7D29 push 0x835238
    CallAt(c, 0x0029C030, 0x002A7D33);  // 002A7D2E call 0x0029C030
    CallAt(c, 0x002F0A50, 0x002A7D38);  // 002A7D33 call 0x002F0A50
    Push(c, 0x1u);  // 002A7D38 push 0x01
    Push(c, 0x82E098u);  // 002A7D3A push 0x82E098
    Push(c, 0x837C48u);  // 002A7D3F push 0x837C48
    CallAt(c, 0x0029C030, 0x002A7D49);  // 002A7D44 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002A7D49 add esp, 0x18
    c.edi = Pop(c);  // 002A7D4C pop edi
    c.esi = Pop(c);  // 002A7D4D pop esi
    W32(0x947B04u, 0x1u);  // 002A7D4E mov dword ptr [0x00947B04], 0x01
    c.ebx = Pop(c);  // 002A7D58 pop ebx
    c.esp = c.esp + 0x14u;  // 002A7D59 add esp, 0x14
    return Ret(c);  // 002A7D5C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002A7490) { decomp::Com_Init(ctx); }
