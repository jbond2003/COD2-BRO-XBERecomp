// Middle-sized game and front-end functions: weapons, dialogue, waits, spawns and orientation of entities, the
// entity method table, HUD layout and scaling, text lines and wrapping, pictures and panels.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Ent_GiveWeapon: a weapon given to an entity by name (0x292fe0, 0x2acb00): an error for an unknown name or a full inventory, the old one in its slot removed (0x2b5530) and the new one given (0x2b5690)
void Ent_GiveWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F76C0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 002F76C1 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 002F76C5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F76C7 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F7897;  // 002F76D1 jnl 0x002F7897
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F76D7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F76DE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7897;  // 002F76E3 jnz 0x002F7897
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F76E9 mov eax, [eax*8+0x97A968]
    Push(c, c.ebp);  // 002F76F0 push ebp
    c.ebp = 0u;  // 002F76F1 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xCu, c.eax);  // 002F76F5 mov [esp+0x0C], eax
    if (ua == ub) goto loc_002F7896;  // 002F76F9 jz 0x002F7896
    if (R32(c.eax + 0x23Cu) == c.ebp) goto loc_002F7896;  // 002F7705 jz 0x002F7896
    Push(c, c.ebx);  // 002F770B push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002F770C mov ebx, [esp+0x14]
    c.eax = R32(c.ebx);  // 002F7710 mov eax, [ebx]
    ua = c.eax; ub = c.ebp;
    Push(c, c.edi);  // 002F7714 push edi
    W32(c.esp + 0xCu, c.ebp);  // 002F7715 mov [esp+0x0C], ebp
    if (ua != ub) {  // 002F7719 jz 0x002F7720
        c.edi = c.eax + 0x6u;  // 002F771B lea edi, [eax+0x06]
        goto loc_002F7722;  // 002F771E jmp 0x002F7722
    }
    c.edi = 0u;  // 002F7720 xor edi, edi
loc_002F7722:
    Push(c, c.esi);  // 002F7722 push esi
    c.esi = 0u;  // 002F7723 xor esi, esi
loc_002F7725:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7725 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F772C push eax
    Push(c, c.edi);  // 002F772D push edi
    CallAt(c, 0x001F1443, 0x002F7733);  // 002F772E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7733 add esp, 0x08
    if (c.eax != 0) {  // 002F7738 jz 0x002F7742
        c.esi = c.esi + 1u;  // 002F773A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7725;  // 002F773E jl 0x002F7725
        goto loc_002F7748;  // 002F7740 jmp 0x002F7748
    }
    ua = c.esi;
    c.ebp = c.esi;  // 002F7744 mov ebp, esi
    if (ua != 0) goto loc_002F7763;  // 002F7746 jnz 0x002F7763
loc_002F7748:
    c.eax = R32(c.ebx);  // 002F7748 mov eax, [ebx]
    if (c.eax != 0) {  // 002F774C jz 0x002F7753
        c.eax = c.eax + 0x6u;  // 002F774E add eax, 0x06
        goto loc_002F7755;  // 002F7751 jmp 0x002F7755
    }
    c.eax = 0u;  // 002F7753 xor eax, eax
loc_002F7755:
    Push(c, c.eax);  // 002F7755 push eax
    Push(c, 0x831CB0u);  // 002F7756 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F7760);  // 002F775B call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F7760 add esp, 0x08
loc_002F7763:
    c.ebx = R32(c.esp + 0x20u);  // 002F7763 mov ebx, [esp+0x20]
    c.edi = R32(c.ebx);  // 002F7767 mov edi, [ebx]
    if (c.edi == 0) goto loc_002F77B2;  // 002F776B jz 0x002F77B2
    c.eax = c.edi + 0x6u;  // 002F776D lea eax, [edi+0x06]
    if (c.eax == 0) goto loc_002F7792;  // 002F7772 jz 0x002F7792
    Push(c, 0x1869Fu);  // 002F7774 push 0x1869F
    Push(c, 0x832430u);  // 002F7779 push 0x832430
    Push(c, c.eax);  // 002F777E push eax
    CallAt(c, 0x000441C0, 0x002F7784);  // 002F777F call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F7784 add esp, 0x0C
    if (c.eax != 0) goto loc_002F7792;  // 002F7789 jnz 0x002F7792
    c.esi = 0u;  // 002F778B xor esi, esi
    goto loc_002F7826;  // 002F778D jmp 0x002F7826
loc_002F7792:
    c.edi = R32(c.ebx);  // 002F7792 mov edi, [ebx]
    if (c.edi == 0) goto loc_002F77B2;  // 002F7796 jz 0x002F77B2
    c.edx = c.edi + 0x6u;  // 002F7798 lea edx, [edi+0x06]
    if (c.edx == 0) goto loc_002F77B2;  // 002F779D jz 0x002F77B2
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F77B2;  // 002F77A2 jz 0x002F77B2
    CallAt(c, 0x00292FE0, 0x002F77A9);  // 002F77A4 call 0x00292FE0
    c.esi = c.eax;  // 002F77A9 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F77B0);  // 002F77AB call 0x002ACB00
    goto loc_002F77B4;  // 002F77B0 jmp 0x002F77B4
loc_002F77B2:
    SetLow8(c.eax, 0u);  // 002F77B2 xor al, al
loc_002F77B4:
    c.esi = (c.eax & 0xFF);  // 002F77B4 movzx esi, al
    if (c.esi != 0) goto loc_002F77D4;  // 002F77B9 jnz 0x002F77D4
    if (c.edi != 0) {  // 002F77BD jz 0x002F77C4
        c.eax = c.edi + 0x6u;  // 002F77BF lea eax, [edi+0x06]
        goto loc_002F77C6;  // 002F77C2 jmp 0x002F77C6
    }
    c.eax = 0u;  // 002F77C4 xor eax, eax
loc_002F77C6:
    Push(c, c.eax);  // 002F77C6 push eax
    Push(c, 0x831C9Cu);  // 002F77C7 push 0x831C9C
    CallAt(c, 0x002A93D0, 0x002F77D1);  // 002F77CC call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F77D1 add esp, 0x08
loc_002F77D4:
    c.ecx = R32(0x95F4D8u);  // 002F77D4 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.esi * 4);  // 002F77DA mov eax, [ecx+esi*4]
    c.eax = R32(c.eax + 0x9Cu);  // 002F77DD mov eax, [eax+0x9C]
    if (c.eax == c.ebp) goto loc_002F7826;  // 002F77E5 jz 0x002F7826
    if (c.eax != 0x1u) {  // 002F77EA jz 0x002F77F1
        if (c.eax != 0x2u) goto loc_002F77FB;  // 002F77EF jnz 0x002F77FB
    }
    if (c.ebp == 0x1u) goto loc_002F7826;  // 002F77F4 jz 0x002F7826
    if (c.ebp == 0x2u) goto loc_002F7826;  // 002F77F9 jz 0x002F7826
loc_002F77FB:
    c.ecx = R32(c.ebx);  // 002F77FB mov ecx, [ebx]
    ua = c.ecx;
    c.edx = R32(c.ebp * 4 + 0x8D23A8u);  // 002F77FF mov edx, [ebp*4+0x8D23A8]
    c.eax = R32(c.eax * 4 + 0x8D23A8u);  // 002F7806 mov eax, [eax*4+0x8D23A8]
    if (ua != 0) {  // 002F780D jz 0x002F7814
        c.ecx = c.ecx + 0x6u;  // 002F780F add ecx, 0x06
        goto loc_002F7816;  // 002F7812 jmp 0x002F7816
    }
    c.ecx = 0u;  // 002F7814 xor ecx, ecx
loc_002F7816:
    Push(c, c.edx);  // 002F7816 push edx
    Push(c, c.eax);  // 002F7817 push eax
    Push(c, c.ecx);  // 002F7818 push ecx
    Push(c, 0x831C60u);  // 002F7819 push 0x831C60
    CallAt(c, 0x002A93D0, 0x002F7823);  // 002F781E call 0x002A93D0
    c.esp = c.esp + 0x10u;  // 002F7823 add esp, 0x10
loc_002F7826:
    c.edi = R32(c.esp + 0x18u);  // 002F7826 mov edi, [esp+0x18]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F782A mov ecx, [edi+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.ebp * 1 + 0x3F8u)))));  // 002F7830 movsx eax, byte ptr [ecx+ebp*1+0x3F8]
    if (c.eax != 0) {  // 002F783A jz 0x002F7841
        CallAt(c, 0x002B5530, 0x002F7841);  // 002F783C call 0x002B5530
    }
    if (c.esi == 0) goto loc_002F7893;  // 002F7843 jz 0x002F7893
    if (c.ebp == 0x2u) {  // 002F7848 jnz 0x002F785F
        c.edx = R32(c.edi + 0x23Cu);  // 002F784A mov edx, [edi+0x23C]
        SetLow8(c.eax, uint32_t(R8(c.edx + 0x3F9u)));  // 002F7850 mov al, byte ptr [edx+0x3F9]
        ua = (c.eax & 0xFF);
        c.ebx = 0x1u;  // 002F7858 mov ebx, 0x01
        if (ua == 0) goto loc_002F7863;  // 002F785D jz 0x002F7863
    }
    c.ebx = R32(c.esp + 0x10u);  // 002F785F mov ebx, [esp+0x10]
loc_002F7863:
    c.eax = c.esi;  // 002F7863 mov eax, esi
    c.esi = R32(c.edi + 0x23Cu);  // 002F7865 mov esi, [edi+0x23C]
    CallAt(c, 0x002B5690, 0x002F7870);  // 002F786B call 0x002B5690
    if (c.ebx == 0) goto loc_002F7893;  // 002F7872 jz 0x002F7893
    c.eax = R32(c.edi + 0x23Cu);  // 002F7874 mov eax, [edi+0x23C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3F9u)));  // 002F787A mov cl, byte ptr [eax+0x3F9]
    W8(c.eax + 0x3FAu, uint8_t((c.ecx & 0xFF)));  // 002F7880 mov byte ptr [eax+0x3FA], cl
    c.edx = R32(c.edi + 0x23Cu);  // 002F7886 mov edx, [edi+0x23C]
    W8(c.edx + 0x3F9u, uint8_t(0x0u));  // 002F788C mov byte ptr [edx+0x3F9], 0x00
loc_002F7893:
    c.esi = Pop(c);  // 002F7893 pop esi
    c.edi = Pop(c);  // 002F7894 pop edi
    c.ebx = Pop(c);  // 002F7895 pop ebx
loc_002F7896:
    c.ebp = Pop(c);  // 002F7896 pop ebp
loc_002F7897:
    c.ecx = Pop(c);  // 002F7897 pop ecx
    return Ret(c);  // 002F7898 ret
}

// Ent_PlayDialogue: an entity's dialogue line started (0x32f650 for its subtitle) with its sound (0x2c30a0, 0x13890) and its notifies sent (0x2b75c0)
void Ent_PlayDialogue(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00300390 push ebp
    c.ebp = c.esp;  // 00300391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00300393 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00300396 sub esp, 0x24
    Push(c, c.ebx);  // 00300399 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 0030039A mov ebx, [ebp+0x0C]
    c.eax = R32(c.ebx);  // 0030039D mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 003003A1 push esi
    Push(c, c.edi);  // 003003A2 push edi
    if (ua != 0) {  // 003003A3 jz 0x003003AA
        c.eax = c.eax + 0x6u;  // 003003A5 add eax, 0x06
        goto loc_003003AC;  // 003003A8 jmp 0x003003AC
    }
    c.eax = 0u;  // 003003AA xor eax, eax
loc_003003AC:
    Push(c, 0x0u);  // 003003AC push 0x00
    CallAt(c, 0x0032F650, 0x003003B3);  // 003003AE call 0x0032F650
    c.edi = R32(c.ebp + 0x8u);  // 003003B3 mov edi, [ebp+0x08]
    c.eax = c.edi;  // 003003B6 mov eax, edi
    c.eax = c.eax & 0xFFFu;  // 003003B8 and eax, 0xFFF
    c.esp = c.esp + 0x4u;  // 003003BD add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003003E2;  // 003003C5 jnl 0x003003E2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003003C7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.edi;  // 003003CE mov ecx, edi
    c.ecx = c.ecx >> 12u;  // 003003D0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003003E2;  // 003003D5 jnz 0x003003E2
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 003003D7 mov esi, [eax*8+0x97A968]
    if (c.esi != 0) goto loc_00300401;  // 003003E0 jnz 0x00300401
loc_003003E2:
    c.edx = R32(c.ebp + 0x10u);  // 003003E2 mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 003003E5 push ecx
    c.eax = c.esp;  // 003003E6 mov eax, esp
    W32(c.eax, c.edx);  // 003003E8 mov [eax], edx
    c.eax = R32(0x95F534u);  // 003003EA mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x8u);  // 003003EF mov esi, [eax+0x08]
    CallAt(c, 0x002B75C0, 0x003003F7);  // 003003F2 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 003003F7 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 003003FA pop edi
    c.esi = Pop(c);  // 003003FB pop esi
    c.ebx = Pop(c);  // 003003FC pop ebx
    c.esp = c.ebp;  // 003003FD mov esp, ebp
    c.ebp = Pop(c);  // 003003FF pop ebp
    return Ret(c);  // 00300400 ret
loc_00300401:
    c.eax = R32(c.ebx);  // 00300401 mov eax, [ebx]
    if (c.eax == 0) goto loc_0030043E;  // 00300405 jz 0x0030043E
    c.eax = c.eax + 0x6u;  // 00300407 add eax, 0x06
    if (c.eax == 0) goto loc_0030043E;  // 0030040A jz 0x0030043E
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0030043E;  // 0030040F jz 0x0030043E
    c.ecx = R32(c.esi + 0x3C4u);  // 00300411 mov ecx, [esi+0x3C4]
    if (c.ecx == 0) goto loc_00300430;  // 00300419 jz 0x00300430
    SetLow8(c.ecx, uint32_t(R8(0x95F4B4u)));  // 0030041B mov cl, byte ptr [0x0095F4B4]
    if ((c.ecx & 0xFF) != 0) goto loc_00300430;  // 00300423 jnz 0x00300430
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x14u)));  // 00300425 mov cl, byte ptr [ebp+0x14]
    if ((c.ecx & 0xFF) == 0) goto loc_003004DE;  // 0030042A jz 0x003004DE
loc_00300430:
    Push(c, c.eax);  // 00300430 push eax
    CallAt(c, 0x000C5810, 0x00300436);  // 00300431 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 00300436 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_00300455;  // 0030043C jnz 0x00300455
loc_0030043E:
    Push(c, c.ecx);  // 0030043E push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 0030043F mov ecx, [ebp+0x10]
    c.eax = c.esp;  // 00300442 mov eax, esp
    W32(c.eax, c.ecx);  // 00300444 mov [eax], ecx
    CallAt(c, 0x002B75C0, 0x0030044B);  // 00300446 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 0030044B or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 0030044E pop edi
    c.esi = Pop(c);  // 0030044F pop esi
    c.ebx = Pop(c);  // 00300450 pop ebx
    c.esp = c.ebp;  // 00300451 mov esp, ebp
    c.ebp = Pop(c);  // 00300453 pop ebp
    return Ret(c);  // 00300454 ret
loc_00300455:
    c.edx = c.esi + 0x140u;  // 00300455 lea edx, [esi+0x140]
    c.ecx = R32(c.edx);  // 0030045B mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 0030045D mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00300461 mov ecx, [edx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00300464 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00300468 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0030046B mov edx, [edx+0x0C]
    Push(c, 0xBF800000u);  // 0030046E push 0xBF800000
    W32(c.esp + 0x2Cu, c.ecx);  // 00300473 mov [esp+0x2C], ecx
    c.ecx = R32(0x82E110u);  // 00300477 mov ecx, [0x0082E110]
    Push(c, 0xBF800000u);  // 0030047D push 0xBF800000
    Push(c, 0xBF800000u);  // 00300482 push 0xBF800000
    W32(c.esp + 0x38u, c.edx);  // 00300487 mov [esp+0x38], edx
    c.edx = R32(0x82E114u);  // 0030048B mov edx, [0x0082E114]
    W32(c.esp + 0x1Cu, c.ecx);  // 00300491 mov [esp+0x1C], ecx
    c.ecx = R32(0x82E118u);  // 00300495 mov ecx, [0x0082E118]
    Push(c, 0xBF800000u);  // 0030049B push 0xBF800000
    W32(c.esp + 0x24u, c.edx);  // 003004A0 mov [esp+0x24], edx
    c.edx = R32(0x82E11Cu);  // 003004A4 mov edx, [0x0082E11C]
    W32(c.esp + 0x28u, c.ecx);  // 003004AA mov [esp+0x28], ecx
    c.ecx = c.esp + 0x20u;  // 003004AE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003004B2 push ecx
    W32(c.esp + 0x30u, c.edx);  // 003004B3 mov [esp+0x30], edx
    c.edx = c.esp + 0x34u;  // 003004B7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 003004BB push edx
    Push(c, 0x0u);  // 003004BC push 0x00
    Push(c, 0x1u);  // 003004BE push 0x01
    Push(c, c.edi);  // 003004C0 push edi
    c.ecx = c.esp + 0x30u;  // 003004C1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 003004C5 push ecx
    c.ecx = R32(0x95F4C4u);  // 003004C6 mov ecx, [0x0095F4C4]
    CallAt(c, 0x002C30A0, 0x003004D1);  // 003004CC call 0x002C30A0
    c.eax = c.esp + 0xCu;  // 003004D1 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x003004DA);  // 003004D5 call 0x00013890
    if (c.eax != 0) goto loc_003004F5;  // 003004DC jnz 0x003004F5
loc_003004DE:
    c.edx = R32(c.ebp + 0x10u);  // 003004DE mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 003004E1 push ecx
    c.eax = c.esp;  // 003004E2 mov eax, esp
    W32(c.eax, c.edx);  // 003004E4 mov [eax], edx
    CallAt(c, 0x002B75C0, 0x003004EB);  // 003004E6 call 0x002B75C0
    c.eax = c.eax | 0xFFFFFFFFu;  // 003004EB or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 003004EE pop edi
    c.esi = Pop(c);  // 003004EF pop esi
    c.ebx = Pop(c);  // 003004F0 pop ebx
    c.esp = c.ebp;  // 003004F1 mov esp, ebp
    c.ebp = Pop(c);  // 003004F3 pop ebp
    return Ret(c);  // 003004F4 ret
loc_003004F5:
    c.eax = c.esp + 0xCu;  // 003004F5 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x003004FE);  // 003004F9 call 0x00013890
    if (c.eax == 0) goto loc_00300515;  // 00300500 jz 0x00300515
    c.esi = R32(c.ebp + 0x10u);  // 00300502 mov esi, [ebp+0x10]
    if (c.esi == 0) goto loc_00300515;  // 00300507 jz 0x00300515
    c.eax = c.esp + 0xCu;  // 00300509 lea eax, [esp+0x0C]
    CallAt(c, 0x00013890, 0x00300512);  // 0030050D call 0x00013890
    W32(c.eax + 0x2Cu, c.esi);  // 00300512 mov [eax+0x2C], esi
loc_00300515:
    c.edi = Pop(c);  // 00300515 pop edi
    c.esi = Pop(c);  // 00300516 pop esi
    c.eax = 0x1u;  // 00300517 mov eax, 0x01
    c.ebx = Pop(c);  // 0030051C pop ebx
    c.esp = c.ebp;  // 0030051D mov esp, ebp
    c.ebp = Pop(c);  // 0030051F pop ebp
    return Ret(c);  // 00300520 ret
}

// Ent_SetActorOrientation: an actor's orientation set from a named mode (0x292fe0) and the vectors given (0x204850) clamped by 0x83ebd8 and 0x83ebd4
void Ent_SetActorOrientation(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00300BF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300BF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300BF6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 00300BFB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300E15;  // 00300C03 jnl 0x00300E15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300C09 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300C10 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300E15;  // 00300C15 jnz 0x00300E15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300C1B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300E15;  // 00300C24 jz 0x00300E15
    Push(c, c.esi);  // 00300C2A push esi
    c.esi = R32(c.eax + 0x240u);  // 00300C2B mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00300E14;  // 00300C33 jz 0x00300E14
    c.eax = R32(c.esp + 0x18u);  // 00300C39 mov eax, [esp+0x18]
    c.eax = R32(c.eax);  // 00300C3D mov eax, [eax]
    if (c.eax != 0) {  // 00300C41 jz 0x00300C48
        c.edx = c.eax + 0x6u;  // 00300C43 lea edx, [eax+0x06]
        goto loc_00300C4A;  // 00300C46 jmp 0x00300C4A
    }
    c.edx = 0u;  // 00300C48 xor edx, edx
loc_00300C4A:
    CallAt(c, 0x00292FE0, 0x00300C4F);  // 00300C4A call 0x00292FE0
    c.xmm[0] = X86Xmm{};  // 00300C4F xorps xmm0, xmm0
    W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 00300C52 movss [esi+0x150], xmm0
    if (c.eax == R32(0x97A6ACu)) {  // 00300C60 jnz 0x00300CCB
        LoadSS(c, 1, R32(0x83EBD8u));  // 00300C62 movss xmm1, dword ptr [0x0083EBD8]
        LoadSS(c, 2, R32(0x83EBD4u));  // 00300C6A movss xmm2, dword ptr [0x0083EBD4]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00300C72 mulss xmm0, xmm1
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300C76 cvttss2si ecx, xmm0
        c.ecx = c.ecx & 0xFFFFu;  // 00300C7A and ecx, 0xFFFF
        W32(c.esi + 0x140u, 0x1u);  // 00300C80 mov dword ptr [esi+0x140], 0x01
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00300C8A cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00300C8E mulss xmm0, xmm2
        W32(c.esi + 0x144u, c.xmm[0].u[0]);  // 00300C92 movss [esi+0x144], xmm0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00300C9A movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00300CA0 mulss xmm0, xmm1
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300CA4 cvttss2si edx, xmm0
        c.edx = c.edx & 0xFFFFu;  // 00300CA8 and edx, 0xFFFF
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 00300CAE cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 00300CB2 mulss xmm0, xmm2
        W32(c.esi + 0x148u, c.xmm[0].u[0]);  // 00300CB6 movss [esi+0x148], xmm0
        W32(c.esi + 0x14Cu, c.xmm[0].u[0]);  // 00300CBE movss [esi+0x14C], xmm0
        c.esi = Pop(c);  // 00300CC6 pop esi
        c.esp = c.esp + 0xCu;  // 00300CC7 add esp, 0x0C
        return Ret(c);  // 00300CCA ret
    }
    if (c.eax == R32(0x97A6B0u)) {  // 00300CD1 jnz 0x00300CEE
        c.eax = R32(c.esi + 0x154u);  // 00300CD3 mov eax, [esi+0x154]
        W32(c.esi + 0x140u, 0x1u);  // 00300CD9 mov dword ptr [esi+0x140], 0x01
        W32(c.esi + 0x14Cu, c.eax);  // 00300CE3 mov [esi+0x14C], eax
        c.esi = Pop(c);  // 00300CE9 pop esi
        c.esp = c.esp + 0xCu;  // 00300CEA add esp, 0x0C
        return Ret(c);  // 00300CED ret
    }
    ua = c.eax; ub = R32(0x97A6B8u);
    Push(c, c.ebx);  // 00300CF4 push ebx
    if (ua == ub) {  // 00300CF5 jnz 0x00300D14
        c.ebx = c.esi + 0x140u;  // 00300CF7 lea ebx, [esi+0x140]
        c.esi = R32(c.esp + 0x24u);  // 00300CFD mov esi, [esp+0x24]
        Push(c, 0x0u);  // 00300D01 push 0x00
        W32(c.ebx, 0x1u);  // 00300D03 mov dword ptr [ebx], 0x01
        CallAt(c, 0x00204850, 0x00300D0E);  // 00300D09 call 0x00204850
        c.ebx = Pop(c);  // 00300D0E pop ebx
        c.esi = Pop(c);  // 00300D0F pop esi
        c.esp = c.esp + 0xCu;  // 00300D10 add esp, 0x0C
        return Ret(c);  // 00300D13 ret
    }
    if (c.eax == R32(0x97A6BCu)) {  // 00300D1A jnz 0x00300D2C
        c.ebx = Pop(c);  // 00300D1C pop ebx
        W32(c.esi + 0x140u, 0x3u);  // 00300D1D mov dword ptr [esi+0x140], 0x03
        c.esi = Pop(c);  // 00300D27 pop esi
        c.esp = c.esp + 0xCu;  // 00300D28 add esp, 0x0C
        return Ret(c);  // 00300D2B ret
    }
    if (c.eax == R32(0x97A6C0u)) {  // 00300D32 jnz 0x00300D44
        c.ebx = Pop(c);  // 00300D34 pop ebx
        W32(c.esi + 0x140u, 0x4u);  // 00300D35 mov dword ptr [esi+0x140], 0x04
        c.esi = Pop(c);  // 00300D3F pop esi
        c.esp = c.esp + 0xCu;  // 00300D40 add esp, 0x0C
        return Ret(c);  // 00300D43 ret
    }
    if (c.eax == R32(0x97A6C4u)) {  // 00300D4A jnz 0x00300D6A
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00300D4C movss xmm0, dword ptr [esp+0x20]
        c.ebx = Pop(c);  // 00300D52 pop ebx
        W32(c.esi + 0x140u, 0x3u);  // 00300D53 mov dword ptr [esi+0x140], 0x03
        W32(c.esi + 0x150u, c.xmm[0].u[0]);  // 00300D5D movss [esi+0x150], xmm0
        c.esi = Pop(c);  // 00300D65 pop esi
        c.esp = c.esp + 0xCu;  // 00300D66 add esp, 0x0C
        return Ret(c);  // 00300D69 ret
    }
    if (c.eax == R32(0x97A6C8u)) {  // 00300D70 jnz 0x00300D82
        c.ebx = Pop(c);  // 00300D72 pop ebx
        W32(c.esi + 0x140u, 0x5u);  // 00300D73 mov dword ptr [esi+0x140], 0x05
        c.esi = Pop(c);  // 00300D7D pop esi
        c.esp = c.esp + 0xCu;  // 00300D7E add esp, 0x0C
        return Ret(c);  // 00300D81 ret
    }
    if (c.eax == R32(0x97A6CCu)) {  // 00300D88 jnz 0x00300D9A
        c.ebx = Pop(c);  // 00300D8A pop ebx
        W32(c.esi + 0x140u, 0x2u);  // 00300D8B mov dword ptr [esi+0x140], 0x02
        c.esi = Pop(c);  // 00300D95 pop esi
        c.esp = c.esp + 0xCu;  // 00300D96 add esp, 0x0C
        return Ret(c);  // 00300D99 ret
    }
    if (c.eax == R32(0x97A6D0u)) {  // 00300DA0 jnz 0x00300E01
        c.eax = R32(c.esp + 0x24u);  // 00300DA2 mov eax, [esp+0x24]
        W32(c.esi + 0x140u, 0x1u);  // 00300DA6 mov dword ptr [esi+0x140], 0x01
        LoadSS(c, 0, R32(c.eax));  // 00300DB0 movss xmm0, dword ptr [eax]
        c.ebx = c.esi + 0x140u;  // 00300DB4 lea ebx, [esi+0x140]
        c.esi = R32(c.esi);  // 00300DBA mov esi, [esi]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);  // 00300DBC subss xmm0, [esi+0x140]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00300DC4 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.eax + 0x4u));  // 00300DCA movss xmm0, dword ptr [eax+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x144u);  // 00300DCF subss xmm0, [esi+0x144]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00300DD7 movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 00300DDD movss xmm0, dword ptr [eax+0x08]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x148u);  // 00300DE2 subss xmm0, [esi+0x148]
        Push(c, 0x0u);  // 00300DEA push 0x00
        c.esi = c.esp + 0xCu;  // 00300DEC lea esi, [esp+0x0C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00300DF0 movss [esp+0x14], xmm0
        CallAt(c, 0x00204850, 0x00300DFB);  // 00300DF6 call 0x00204850
        c.ebx = Pop(c);  // 00300DFB pop ebx
        c.esi = Pop(c);  // 00300DFC pop esi
        c.esp = c.esp + 0xCu;  // 00300DFD add esp, 0x0C
        return Ret(c);  // 00300E00 ret
    }
    if (c.eax == R32(0x97A6B4u)) {  // 00300E07 jnz 0x00300E13
        W32(c.esi + 0x140u, 0x0u);  // 00300E09 mov dword ptr [esi+0x140], 0x00
    }
    c.ebx = Pop(c);  // 00300E13 pop ebx
loc_00300E14:
    c.esi = Pop(c);  // 00300E14 pop esi
loc_00300E15:
    c.esp = c.esp + 0xCu;  // 00300E15 add esp, 0x0C
    return Ret(c);  // 00300E18 ret
}

// Ent_SpawnAtTag: an entity spawned at a tag of another (0x23aea0, 0x2e3780) with its model and links set (0x249160, 0x255220, 0x26a3c0)
void Ent_SpawnAtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00307090 push ebp
    c.ebp = c.esp;  // 00307091 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307093 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00307096 sub esp, 0x54
    c.ecx = R32(c.ebp + 0x8u);  // 00307099 mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 0030709C push ebx
    c.eax = c.ecx;  // 0030709D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0030709F and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003070A9 push esi
    Push(c, c.edi);  // 003070AA push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0030723D;  // 003070AB jnl 0x0030723D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003070B1 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003070B8 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030723D;  // 003070BD jnz 0x0030723D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003070C3 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 003070CC mov [esp+0x14], eax
    if (ua == 0) goto loc_0030723D;  // 003070D0 jz 0x0030723D
    c.ecx = R32(c.ebp + 0xCu);  // 003070D6 mov ecx, [ebp+0x0C]
    c.edi = R32(c.ecx);  // 003070D9 mov edi, [ecx]
    if (c.edi == 0xFFFFFFFFu) goto loc_0030723D;  // 003070DE jz 0x0030723D
    c.esi = R32(c.eax + 0x248u);  // 003070E4 mov esi, [eax+0x248]
    if (c.esi == 0) goto loc_0030723D;  // 003070EC jz 0x0030723D
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x178u)))));  // 003070F2 movsx edx, word ptr [esi+0x178]
    c.ecx = R32(c.edx * 4 + 0x950A28u);  // 003070F9 mov ecx, [edx*4+0x950A28]
    W32(c.esp + 0x1Cu, c.ecx);  // 00307100 mov [esp+0x1C], ecx
    ua = uint32_t(R8(c.eax + 0x297u)); ub = 0x2u;
    c.ebx = c.esi + 0xC0u;  // 0030710B lea ebx, [esi+0xC0]
    if (ua == ub) {  // 00307111 jnz 0x00307120
        Push(c, 0x8319F4u);  // 00307113 push 0x8319F4
        CallAt(c, 0x002A93D0, 0x0030711D);  // 00307118 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 0030711D add esp, 0x04
    }
    c.ecx = c.edi;  // 00307120 mov ecx, edi
    c.edi = c.esi;  // 00307122 mov edi, esi
    CallAt(c, 0x00249160, 0x00307129);  // 00307124 call 0x00249160
    c.edx = R32(c.esi + 0x14u);  // 00307129 mov edx, [esi+0x14]
    W32(c.ebx, c.edx);  // 0030712C mov [ebx], edx
    c.eax = R32(c.esi + 0x18u);  // 0030712E mov eax, [esi+0x18]
    W32(c.ebx + 0x4u, c.eax);  // 00307131 mov [ebx+0x04], eax
    c.ecx = R32(c.esi + 0x1Cu);  // 00307134 mov ecx, [esi+0x1C]
    W32(c.ebx + 0x8u, c.ecx);  // 00307137 mov [ebx+0x08], ecx
    c.edx = R32(c.esi + 0x20u);  // 0030713A mov edx, [esi+0x20]
    W32(c.ebx + 0x20u, c.edx);  // 0030713D mov [ebx+0x20], edx
    c.eax = R32(c.esi + 0x24u);  // 00307140 mov eax, [esi+0x24]
    c.edi = c.ebx + 0x20u;  // 00307143 lea edi, [ebx+0x20]
    W32(c.ebx + 0x24u, c.eax);  // 00307146 mov [ebx+0x24], eax
    c.ecx = R32(c.esi + 0x28u);  // 00307149 mov ecx, [esi+0x28]
    c.eax = R32(c.esp + 0x14u);  // 0030714C mov eax, [esp+0x14]
    Push(c, c.edi);  // 00307150 push edi
    Push(c, c.ebx);  // 00307151 push ebx
    W32(c.ebx + 0x28u, c.ecx);  // 00307152 mov [ebx+0x28], ecx
    CallAt(c, 0x00255220, 0x0030715A);  // 00307155 call 0x00255220
    c.edx = R32(c.ebx);  // 0030715A mov edx, [ebx]
    W32(c.ebx + 0x10u, c.edx);  // 0030715C mov [ebx+0x10], edx
    c.eax = R32(c.ebx + 0x4u);  // 0030715F mov eax, [ebx+0x04]
    W32(c.ebx + 0x14u, c.eax);  // 00307162 mov [ebx+0x14], eax
    c.ecx = R32(c.ebx + 0x8u);  // 00307165 mov ecx, [ebx+0x08]
    W32(c.ebx + 0x18u, c.ecx);  // 00307168 mov [ebx+0x18], ecx
    c.edx = R32(c.edi);  // 0030716B mov edx, [edi]
    W32(c.ebx + 0x30u, c.edx);  // 0030716D mov [ebx+0x30], edx
    c.eax = R32(c.ebx + 0x24u);  // 00307170 mov eax, [ebx+0x24]
    W32(c.ebx + 0x34u, c.eax);  // 00307173 mov [ebx+0x34], eax
    c.ecx = R32(c.ebx + 0x28u);  // 00307176 mov ecx, [ebx+0x28]
    c.edx = c.ebx + 0x78u;  // 00307179 lea edx, [ebx+0x78]
    c.esp = c.esp + 0x8u;  // 0030717C add esp, 0x08
    W32(c.ebx + 0x38u, c.ecx);  // 0030717F mov [ebx+0x38], ecx
    c.edi = 0x9886F8u;  // 00307182 mov edi, 0x9886F8
    W32(c.esp + 0x18u, c.edx);  // 00307187 mov [esp+0x18], edx
    goto loc_00307190;  // 0030718B jmp 0x00307190
loc_00307190:
    c.eax = R32(c.esp + 0x14u);  // 00307190 mov eax, [esp+0x14]
    c.eax = R32(c.eax + 0x22Cu);  // 00307194 mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_003071CA;  // 0030719C jz 0x003071CA
    c.esi = R32(c.edi);  // 0030719E mov esi, [edi]
    CallAt(c, 0x0023AEA0, 0x003071A5);  // 003071A0 call 0x0023AEA0
    if (int32_t(c.eax) < 0) goto loc_003071CA;  // 003071A7 jl 0x003071CA
    c.edx = R32(c.esp + 0x14u);  // 003071A9 mov edx, [esp+0x14]
    c.ecx = c.esp + 0x20u;  // 003071AD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003071B1 push ecx
    Push(c, c.eax);  // 003071B2 push eax
    Push(c, c.edx);  // 003071B3 push edx
    CallAt(c, 0x002E3780, 0x003071B9);  // 003071B4 call 0x002E3780
    c.eax = R32(c.esp + 0x24u);  // 003071B9 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 003071BD movss xmm0, dword ptr [esp+0x64]
    c.esp = c.esp + 0xCu;  // 003071C3 add esp, 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 003071C6 movss [eax], xmm0
loc_003071CA:
    c.ecx = R32(c.esp + 0x18u);  // 003071CA mov ecx, [esp+0x18]
    c.edi = c.edi + 0x4u;  // 003071CE add edi, 0x04
    c.ecx = c.ecx + 0x4u;  // 003071D1 add ecx, 0x04
    ua = c.edi; ub = 0x988710u;
    W32(c.esp + 0x18u, c.ecx);  // 003071DA mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00307190;  // 003071DE jl 0x00307190
    c.ecx = R32(c.esp + 0x1Cu);  // 003071E0 mov ecx, [esp+0x1C]
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x20u)));  // 003071E4 mov ax, word ptr [ecx+0x20]
    if ((c.eax & 0xFFFF) != 0x1u) {  // 003071EC jz 0x003071F4
        if ((c.eax & 0xFFFF) != 0x2u) goto loc_0030720A;  // 003071F2 jnz 0x0030720A
    }
    c.edx = R32(0x8DDA9Cu);  // 003071F4 mov edx, [0x008DDA9C]
    c.eax = R32(c.esp + 0x14u);  // 003071FA mov eax, [esp+0x14]
    Push(c, c.edx);  // 003071FE push edx
    Push(c, 0x0u);  // 003071FF push 0x00
    Push(c, c.eax);  // 00307201 push eax
    CallAt(c, 0x0026A3C0, 0x00307207);  // 00307202 call 0x0026A3C0
    c.esp = c.esp + 0xCu;  // 00307207 add esp, 0x0C
loc_0030720A:
    c.eax = R32(c.esp + 0x14u);  // 0030720A mov eax, [esp+0x14]
    c.esi = c.ebx + 0x20u;  // 0030720E lea esi, [ebx+0x20]
    Push(c, c.esi);  // 00307211 push esi
    Push(c, c.ebx);  // 00307212 push ebx
    CallAt(c, 0x00255220, 0x00307218);  // 00307213 call 0x00255220
    c.ecx = R32(c.ebx);  // 00307218 mov ecx, [ebx]
    W32(c.ebx + 0x10u, c.ecx);  // 0030721A mov [ebx+0x10], ecx
    c.edx = R32(c.ebx + 0x4u);  // 0030721D mov edx, [ebx+0x04]
    W32(c.ebx + 0x14u, c.edx);  // 00307220 mov [ebx+0x14], edx
    c.eax = R32(c.ebx + 0x8u);  // 00307223 mov eax, [ebx+0x08]
    W32(c.ebx + 0x18u, c.eax);  // 00307226 mov [ebx+0x18], eax
    c.ecx = R32(c.esi);  // 00307229 mov ecx, [esi]
    W32(c.ebx + 0x30u, c.ecx);  // 0030722B mov [ebx+0x30], ecx
    c.edx = R32(c.ebx + 0x24u);  // 0030722E mov edx, [ebx+0x24]
    W32(c.ebx + 0x34u, c.edx);  // 00307231 mov [ebx+0x34], edx
    c.eax = R32(c.ebx + 0x28u);  // 00307234 mov eax, [ebx+0x28]
    c.esp = c.esp + 0x8u;  // 00307237 add esp, 0x08
    W32(c.ebx + 0x38u, c.eax);  // 0030723A mov [ebx+0x38], eax
loc_0030723D:
    c.edi = Pop(c);  // 0030723D pop edi
    c.esi = Pop(c);  // 0030723E pop esi
    c.ebx = Pop(c);  // 0030723F pop ebx
    c.esp = c.ebp;  // 00307240 mov esp, ebp
    c.ebp = Pop(c);  // 00307242 pop ebp
    return Ret(c);  // 00307243 ret
}

// G_SpawnFromList: entities spawned from the level's spawn list: each one made (0x2d6ba0), matched by field (0x2f5cb0, 0x3075d0, 0x307550), and the rest freed through the entity bit set (0x14ca0, 0x14730, 0x14bd0, 0x95f49c+0x80c)
void G_SpawnFromList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00307D40 push ebp
    c.ebp = c.esp;  // 00307D41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00307D43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x524u;  // 00307D46 sub esp, 0x524
    c.eax = R32(c.ebp + 0x8u);  // 00307D4C mov eax, [ebp+0x08]
    c.eax = R32(c.eax);  // 00307D4F mov eax, [eax]
    ua = c.eax;
    Push(c, c.ebx);  // 00307D53 push ebx
    Push(c, c.esi);  // 00307D54 push esi
    Push(c, c.edi);  // 00307D55 push edi
    if (ua != 0) {  // 00307D56 jz 0x00307D5D
        c.edx = c.eax + 0x6u;  // 00307D58 lea edx, [eax+0x06]
        goto loc_00307D5F;  // 00307D5B jmp 0x00307D5F
    }
    c.edx = 0u;  // 00307D5D xor edx, edx
loc_00307D5F:
    CallAt(c, 0x00292FE0, 0x00307D64);  // 00307D5F call 0x00292FE0
    c.esi = c.eax;  // 00307D64 mov esi, eax
    c.eax = R32(c.ebp + 0xCu);  // 00307D66 mov eax, [ebp+0x0C]
    if (c.eax == 0xD786B4Cu) {  // 00307D6E jnz 0x00307DA6
        Push(c, 0xFFFFFFFFu);  // 00307D70 push 0xFFFFFFFF
        c.eax = c.esp + 0xD4u;  // 00307D72 lea eax, [esp+0xD4]
        CallAt(c, 0x002D6BA0, 0x00307D7E);  // 00307D79 call 0x002D6BA0
        c.edi = R32(c.ebp + 0x10u);  // 00307D7E mov edi, [ebp+0x10]
        Push(c, c.esi);  // 00307D81 push esi
        Push(c, 0x268u);  // 00307D82 push 0x268
        CallAt(c, 0x002F5CB0, 0x00307D8C);  // 00307D87 call 0x002F5CB0
        c.esp = c.esp + 0x8u;  // 00307D8C add esp, 0x08
        c.ecx = c.esp + 0xD0u;  // 00307D8F lea ecx, [esp+0xD0]
        c.esi = c.eax;  // 00307D96 mov esi, eax
        CallAt(c, 0x002EDA30, 0x00307D9D);  // 00307D98 call 0x002EDA30
        c.eax = c.esi;  // 00307D9D mov eax, esi
        c.edi = Pop(c);  // 00307D9F pop edi
        c.esi = Pop(c);  // 00307DA0 pop esi
        c.ebx = Pop(c);  // 00307DA1 pop ebx
        c.esp = c.ebp;  // 00307DA2 mov esp, ebp
        c.ebp = Pop(c);  // 00307DA4 pop ebp
        return Ret(c);  // 00307DA5 ret
    }
    if (c.eax == 0xEE2890D4u) {  // 00307DAB jnz 0x00307DC4
        c.ecx = R32(c.ebp + 0x14u);  // 00307DAD mov ecx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DB0 mov edi, [ebp+0x10]
        Push(c, c.ecx);  // 00307DB3 push ecx
        Push(c, c.esi);  // 00307DB4 push esi
        CallAt(c, 0x00307650, 0x00307DBA);  // 00307DB5 call 0x00307650
        c.esp = c.esp + 0x8u;  // 00307DBA add esp, 0x08
        c.edi = Pop(c);  // 00307DBD pop edi
        c.esi = Pop(c);  // 00307DBE pop esi
        c.ebx = Pop(c);  // 00307DBF pop ebx
        c.esp = c.ebp;  // 00307DC0 mov esp, ebp
        c.ebp = Pop(c);  // 00307DC2 pop ebp
        return Ret(c);  // 00307DC3 ret
    }
    if (c.eax == 0xA106E9BDu) {  // 00307DC9 jnz 0x00307DE2
        c.edx = R32(c.ebp + 0x14u);  // 00307DCB mov edx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DCE mov edi, [ebp+0x10]
        Push(c, c.edx);  // 00307DD1 push edx
        Push(c, c.esi);  // 00307DD2 push esi
        CallAt(c, 0x003075D0, 0x00307DD8);  // 00307DD3 call 0x003075D0
        c.esp = c.esp + 0x8u;  // 00307DD8 add esp, 0x08
        c.edi = Pop(c);  // 00307DDB pop edi
        c.esi = Pop(c);  // 00307DDC pop esi
        c.ebx = Pop(c);  // 00307DDD pop ebx
        c.esp = c.ebp;  // 00307DDE mov esp, ebp
        c.ebp = Pop(c);  // 00307DE0 pop ebp
        return Ret(c);  // 00307DE1 ret
    }
    if (c.eax == 0x2D36ED4Eu) {  // 00307DE7 jnz 0x00307E00
        c.eax = R32(c.ebp + 0x14u);  // 00307DE9 mov eax, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307DEC mov edi, [ebp+0x10]
        Push(c, c.eax);  // 00307DEF push eax
        Push(c, c.esi);  // 00307DF0 push esi
        CallAt(c, 0x00307550, 0x00307DF6);  // 00307DF1 call 0x00307550
        c.esp = c.esp + 0x8u;  // 00307DF6 add esp, 0x08
        c.edi = Pop(c);  // 00307DF9 pop edi
        c.esi = Pop(c);  // 00307DFA pop esi
        c.ebx = Pop(c);  // 00307DFB pop ebx
        c.esp = c.ebp;  // 00307DFC mov esp, ebp
        c.ebp = Pop(c);  // 00307DFE pop ebp
        return Ret(c);  // 00307DFF ret
    }
    if (c.eax == 0x93C97595u) {  // 00307E05 jnz 0x00307E1E
        c.ecx = R32(c.ebp + 0x14u);  // 00307E07 mov ecx, [ebp+0x14]
        c.edi = R32(c.ebp + 0x10u);  // 00307E0A mov edi, [ebp+0x10]
        Push(c, c.ecx);  // 00307E0D push ecx
        Push(c, c.esi);  // 00307E0E push esi
        CallAt(c, 0x00307590, 0x00307E14);  // 00307E0F call 0x00307590
        c.esp = c.esp + 0x8u;  // 00307E14 add esp, 0x08
        c.edi = Pop(c);  // 00307E17 pop edi
        c.esi = Pop(c);  // 00307E18 pop esi
        c.ebx = Pop(c);  // 00307E19 pop ebx
        c.esp = c.ebp;  // 00307E1A mov esp, ebp
        c.ebp = Pop(c);  // 00307E1C pop ebp
        return Ret(c);  // 00307E1D ret
    }
    c.eax = c.esp + 0x28u;  // 00307E1E lea eax, [esp+0x28]
    c.edx = 0x97A8C0u;  // 00307E22 mov edx, 0x97A8C0
    c.edi = 0u;  // 00307E27 xor edi, edi
    CallAt(c, 0x00014CA0, 0x00307E2E);  // 00307E29 call 0x00014CA0
    c.esi = c.esp + 0x18u;  // 00307E2E lea esi, [esp+0x18]
    c.eax = c.esp + 0x28u;  // 00307E32 lea eax, [esp+0x28]
    CallAt(c, 0x00014730, 0x00307E3B);  // 00307E36 call 0x00014730
    c.ebx = R32(c.ebp + 0x10u);  // 00307E3B mov ebx, [ebp+0x10]
    c.edi = c.edi;  // 00307E3E mov edi, edi
loc_00307E40:
    c.eax = R32(c.esp + 0x24u);  // 00307E40 mov eax, [esp+0x24]
    if (c.eax == 0xFFFFFFFFu) {  // 00307E47 jnz 0x00307E4F
        if (R32(c.esp + 0x20u) == c.eax) goto loc_00307EC3;  // 00307E4D jz 0x00307EC3
    }
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00307E4F mov esi, [eax*8+0x97A968]
    c.ecx = R32(c.esi + 0x428u);  // 00307E56 mov ecx, [esi+0x428]
    if (c.ecx == 0) goto loc_00307E97;  // 00307E5E jz 0x00307E97
    c.edx = R32(c.ebp + 0x8u);  // 00307E60 mov edx, [ebp+0x08]
    c.eax = R32(c.edx);  // 00307E63 mov eax, [edx]
    if (c.eax != 0) {  // 00307E67 jz 0x00307E6E
        c.eax = c.eax + 0x6u;  // 00307E69 add eax, 0x06
        goto loc_00307E70;  // 00307E6C jmp 0x00307E70
    }
    c.eax = 0u;  // 00307E6E xor eax, eax
loc_00307E70:
    Push(c, c.eax);  // 00307E70 push eax
    c.eax = R32(c.ebp + 0xCu);  // 00307E71 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 00307E74 push eax
    Push(c, c.ecx);  // 00307E75 push ecx
    c.ecx = R32(0x95F49Cu);  // 00307E76 mov ecx, [0x0095F49C]
    CallAt(c, R32(c.ecx + 0x80Cu), 0x00307E82);  // 00307E7C call [ecx+0x80C]
    c.esp = c.esp + 0xCu;  // 00307E82 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00307E97;  // 00307E87 jz 0x00307E97
    if (c.ebx == 0) goto loc_00307EA2;  // 00307E8B jz 0x00307EA2
    c.edx = R32(c.esi + 0x224u);  // 00307E8D mov edx, [esi+0x224]
    W32(c.ebx + c.edi * 4, c.edx);  // 00307E93 mov [ebx+edi*4], edx
    c.edi = c.edi + 1u;  // 00307E96 inc edi
loc_00307E97:
    c.edx = c.esp + 0x18u;  // 00307E97 lea edx, [esp+0x18]
    CallAt(c, 0x00014BD0, 0x00307EA0);  // 00307E9B call 0x00014BD0
    goto loc_00307E40;  // 00307EA0 jmp 0x00307E40
loc_00307EA2:
    c.eax = R32(c.esi + 0x248u);  // 00307EA2 mov eax, [esi+0x248]
    if (c.eax != 0) {  // 00307EAA jz 0x00307EB6
        W32(c.eax + 0x200u, 0x1u);  // 00307EAC mov dword ptr [eax+0x200], 0x01
    }
    c.eax = R32(c.esi + 0x224u);  // 00307EB6 mov eax, [esi+0x224]
    c.edi = Pop(c);  // 00307EBC pop edi
    c.esi = Pop(c);  // 00307EBD pop esi
    c.ebx = Pop(c);  // 00307EBE pop ebx
    c.esp = c.ebp;  // 00307EBF mov esp, ebp
    c.ebp = Pop(c);  // 00307EC1 pop ebp
    return Ret(c);  // 00307EC2 ret
loc_00307EC3:
    c.eax = c.edi;  // 00307EC3 mov eax, edi
    c.edi = Pop(c);  // 00307EC5 pop edi
    c.esi = Pop(c);  // 00307EC6 pop esi
    c.ebx = Pop(c);  // 00307EC7 pop ebx
    c.esp = c.ebp;  // 00307EC8 mov esp, ebp
    c.ebp = Pop(c);  // 00307ECA pop ebp
    return Ret(c);  // 00307ECB ret
}

// Scr_RegisterEntityMethods2: the entity method table at 0x95f49c (+0x540..+0x684) filled with the method functions
void Scr_RegisterEntityMethods2(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 00309030 mov eax, [0x0095F49C]
    W32(c.eax + 0x540u, 0x2FFFA0u);  // 00309035 mov dword ptr [eax+0x540], 0x2FFFA0
    c.ecx = R32(0x95F49Cu);  // 0030903F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x544u, 0x2FFF10u);  // 00309045 mov dword ptr [ecx+0x544], 0x2FFF10
    c.edx = R32(0x95F49Cu);  // 0030904F mov edx, [0x0095F49C]
    W32(c.edx + 0x548u, 0x2FFE40u);  // 00309055 mov dword ptr [edx+0x548], 0x2FFE40
    c.eax = R32(0x95F49Cu);  // 0030905F mov eax, [0x0095F49C]
    W32(c.eax + 0x54Cu, 0x307C10u);  // 00309064 mov dword ptr [eax+0x54C], 0x307C10
    c.ecx = R32(0x95F49Cu);  // 0030906E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x550u, 0x2F9080u);  // 00309074 mov dword ptr [ecx+0x550], 0x2F9080
    c.edx = R32(0x95F49Cu);  // 0030907E mov edx, [0x0095F49C]
    W32(c.edx + 0x554u, 0x307CC0u);  // 00309084 mov dword ptr [edx+0x554], 0x307CC0
    c.eax = R32(0x95F49Cu);  // 0030908E mov eax, [0x0095F49C]
    W32(c.eax + 0x558u, 0x308A90u);  // 00309093 mov dword ptr [eax+0x558], 0x308A90
    c.ecx = R32(0x95F49Cu);  // 0030909D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x55Cu, 0x308A30u);  // 003090A3 mov dword ptr [ecx+0x55C], 0x308A30
    c.edx = R32(0x95F49Cu);  // 003090AD mov edx, [0x0095F49C]
    W32(c.edx + 0x560u, 0x307300u);  // 003090B3 mov dword ptr [edx+0x560], 0x307300
    c.eax = R32(0x95F49Cu);  // 003090BD mov eax, [0x0095F49C]
    W32(c.eax + 0x564u, 0x2F9020u);  // 003090C2 mov dword ptr [eax+0x564], 0x2F9020
    c.ecx = R32(0x95F49Cu);  // 003090CC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x568u, 0x2F8FA0u);  // 003090D2 mov dword ptr [ecx+0x568], 0x2F8FA0
    c.edx = R32(0x95F49Cu);  // 003090DC mov edx, [0x0095F49C]
    W32(c.edx + 0x56Cu, 0x304880u);  // 003090E2 mov dword ptr [edx+0x56C], 0x304880
    c.eax = R32(0x95F49Cu);  // 003090EC mov eax, [0x0095F49C]
    W32(c.eax + 0x570u, 0x3055B0u);  // 003090F1 mov dword ptr [eax+0x570], 0x3055B0
    c.ecx = R32(0x95F49Cu);  // 003090FB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x574u, 0x2F8F50u);  // 00309101 mov dword ptr [ecx+0x574], 0x2F8F50
    c.edx = R32(0x95F49Cu);  // 0030910B mov edx, [0x0095F49C]
    W32(c.edx + 0x578u, 0x2F8ED0u);  // 00309111 mov dword ptr [edx+0x578], 0x2F8ED0
    c.eax = R32(0x95F49Cu);  // 0030911B mov eax, [0x0095F49C]
    W32(c.eax + 0x57Cu, 0x306E90u);  // 00309120 mov dword ptr [eax+0x57C], 0x306E90
    c.ecx = R32(0x95F49Cu);  // 0030912A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x580u, 0x300E20u);  // 00309130 mov dword ptr [ecx+0x580], 0x300E20
    c.edx = R32(0x95F49Cu);  // 0030913A mov edx, [0x0095F49C]
    W32(c.edx + 0x590u, 0x306DB0u);  // 00309140 mov dword ptr [edx+0x590], 0x306DB0
    c.eax = R32(0x95F49Cu);  // 0030914A mov eax, [0x0095F49C]
    W32(c.eax + 0x594u, 0x3072D0u);  // 0030914F mov dword ptr [eax+0x594], 0x3072D0
    c.ecx = R32(0x95F49Cu);  // 00309159 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x598u, 0x307ED0u);  // 0030915F mov dword ptr [ecx+0x598], 0x307ED0
    c.edx = R32(0x95F49Cu);  // 00309169 mov edx, [0x0095F49C]
    W32(c.edx + 0x59Cu, 0x3080E0u);  // 0030916F mov dword ptr [edx+0x59C], 0x3080E0
    c.eax = R32(0x95F49Cu);  // 00309179 mov eax, [0x0095F49C]
    W32(c.eax + 0x5A0u, 0x308070u);  // 0030917E mov dword ptr [eax+0x5A0], 0x308070
    c.ecx = R32(0x95F49Cu);  // 00309188 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5A4u, 0x308010u);  // 0030918E mov dword ptr [ecx+0x5A4], 0x308010
    c.edx = R32(0x95F49Cu);  // 00309198 mov edx, [0x0095F49C]
    W32(c.edx + 0x5A8u, 0x308C50u);  // 0030919E mov dword ptr [edx+0x5A8], 0x308C50
    c.eax = R32(0x95F49Cu);  // 003091A8 mov eax, [0x0095F49C]
    W32(c.eax + 0x5ACu, 0x306D50u);  // 003091AD mov dword ptr [eax+0x5AC], 0x306D50
    c.ecx = R32(0x95F49Cu);  // 003091B7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5B0u, 0x306B60u);  // 003091BD mov dword ptr [ecx+0x5B0], 0x306B60
    c.edx = R32(0x95F49Cu);  // 003091C7 mov edx, [0x0095F49C]
    W32(c.edx + 0x5B4u, 0x306740u);  // 003091CD mov dword ptr [edx+0x5B4], 0x306740
    c.eax = R32(0x95F49Cu);  // 003091D7 mov eax, [0x0095F49C]
    W32(c.eax + 0x5B8u, 0x3063C0u);  // 003091DC mov dword ptr [eax+0x5B8], 0x3063C0
    c.ecx = R32(0x95F49Cu);  // 003091E6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5BCu, 0x2FD100u);  // 003091EC mov dword ptr [ecx+0x5BC], 0x2FD100
    c.edx = R32(0x95F49Cu);  // 003091F6 mov edx, [0x0095F49C]
    W32(c.edx + 0x5C0u, 0x2F8E70u);  // 003091FC mov dword ptr [edx+0x5C0], 0x2F8E70
    c.eax = R32(0x95F49Cu);  // 00309206 mov eax, [0x0095F49C]
    W32(c.eax + 0x5C4u, 0x2F8E00u);  // 0030920B mov dword ptr [eax+0x5C4], 0x2F8E00
    c.ecx = R32(0x95F49Cu);  // 00309215 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5C8u, 0x2F8DA0u);  // 0030921B mov dword ptr [ecx+0x5C8], 0x2F8DA0
    c.edx = R32(0x95F49Cu);  // 00309225 mov edx, [0x0095F49C]
    W32(c.edx + 0x5CCu, 0x2F8D50u);  // 0030922B mov dword ptr [edx+0x5CC], 0x2F8D50
    c.eax = R32(0x95F49Cu);  // 00309235 mov eax, [0x0095F49C]
    W32(c.eax + 0x5D0u, 0x2F8C20u);  // 0030923A mov dword ptr [eax+0x5D0], 0x2F8C20
    c.ecx = R32(0x95F49Cu);  // 00309244 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5D4u, 0x2FCF80u);  // 0030924A mov dword ptr [ecx+0x5D4], 0x2FCF80
    c.edx = R32(0x95F49Cu);  // 00309254 mov edx, [0x0095F49C]
    W32(c.edx + 0x5D8u, 0x2FCF20u);  // 0030925A mov dword ptr [edx+0x5D8], 0x2FCF20
    c.eax = R32(0x95F49Cu);  // 00309264 mov eax, [0x0095F49C]
    W32(c.eax + 0x5DCu, 0x2F8BC0u);  // 00309269 mov dword ptr [eax+0x5DC], 0x2F8BC0
    c.ecx = R32(0x95F49Cu);  // 00309273 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5E0u, 0x307950u);  // 00309279 mov dword ptr [ecx+0x5E0], 0x307950
    c.edx = R32(0x95F49Cu);  // 00309283 mov edx, [0x0095F49C]
    W32(c.edx + 0x5E4u, 0x307720u);  // 00309289 mov dword ptr [edx+0x5E4], 0x307720
    c.eax = R32(0x95F49Cu);  // 00309293 mov eax, [0x0095F49C]
    W32(c.eax + 0x5E8u, 0x305560u);  // 00309298 mov dword ptr [eax+0x5E8], 0x305560
    c.ecx = R32(0x95F49Cu);  // 003092A2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5ECu, 0x307690u);  // 003092A8 mov dword ptr [ecx+0x5EC], 0x307690
    c.edx = R32(0x95F49Cu);  // 003092B2 mov edx, [0x0095F49C]
    W32(c.edx + 0x5F0u, 0x303B70u);  // 003092B8 mov dword ptr [edx+0x5F0], 0x303B70
    c.eax = R32(0x95F49Cu);  // 003092C2 mov eax, [0x0095F49C]
    W32(c.eax + 0x5F4u, 0x307250u);  // 003092C7 mov dword ptr [eax+0x5F4], 0x307250
    c.ecx = R32(0x95F49Cu);  // 003092D1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x5F8u, 0x2F8B20u);  // 003092D7 mov dword ptr [ecx+0x5F8], 0x2F8B20
    c.edx = R32(0x95F49Cu);  // 003092E1 mov edx, [0x0095F49C]
    W32(c.edx + 0x5FCu, 0x2F8A40u);  // 003092E7 mov dword ptr [edx+0x5FC], 0x2F8A40
    c.eax = R32(0x95F49Cu);  // 003092F1 mov eax, [0x0095F49C]
    W32(c.eax + 0x600u, 0x300BF0u);  // 003092F6 mov dword ptr [eax+0x600], 0x300BF0
    c.ecx = R32(0x95F49Cu);  // 00309300 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x604u, 0x2FFD40u);  // 00309306 mov dword ptr [ecx+0x604], 0x2FFD40
    c.edx = R32(0x95F49Cu);  // 00309310 mov edx, [0x0095F49C]
    W32(c.edx + 0x608u, 0x2F8A00u);  // 00309316 mov dword ptr [edx+0x608], 0x2F8A00
    c.eax = R32(0x95F49Cu);  // 00309320 mov eax, [0x0095F49C]
    W32(c.eax + 0x60Cu, 0x2F89A0u);  // 00309325 mov dword ptr [eax+0x60C], 0x2F89A0
    c.ecx = R32(0x95F49Cu);  // 0030932F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x610u, 0x2F4BC0u);  // 00309335 mov dword ptr [ecx+0x610], 0x2F4BC0
    c.edx = R32(0x95F49Cu);  // 0030933F mov edx, [0x0095F49C]
    W32(c.edx + 0x614u, 0x2F4BB0u);  // 00309345 mov dword ptr [edx+0x614], 0x2F4BB0
    c.eax = R32(0x95F49Cu);  // 0030934F mov eax, [0x0095F49C]
    W32(c.eax + 0x618u, 0x2F87F0u);  // 00309354 mov dword ptr [eax+0x618], 0x2F87F0
    c.ecx = R32(0x95F49Cu);  // 0030935E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x61Cu, 0x308F20u);  // 00309364 mov dword ptr [ecx+0x61C], 0x308F20
    c.edx = R32(0x95F49Cu);  // 0030936E mov edx, [0x0095F49C]
    W32(c.edx + 0x620u, 0x302BE0u);  // 00309374 mov dword ptr [edx+0x620], 0x302BE0
    c.eax = R32(0x95F49Cu);  // 0030937E mov eax, [0x0095F49C]
    W32(c.eax + 0x624u, 0x2FCED0u);  // 00309383 mov dword ptr [eax+0x624], 0x2FCED0
    c.ecx = R32(0x95F49Cu);  // 0030938D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x628u, 0x2FFCB0u);  // 00309393 mov dword ptr [ecx+0x628], 0x2FFCB0
    c.edx = R32(0x95F49Cu);  // 0030939D mov edx, [0x0095F49C]
    W32(c.edx + 0x62Cu, 0x2FCE80u);  // 003093A3 mov dword ptr [edx+0x62C], 0x2FCE80
    c.eax = R32(0x95F49Cu);  // 003093AD mov eax, [0x0095F49C]
    W32(c.eax + 0x630u, 0x2F87B0u);  // 003093B2 mov dword ptr [eax+0x630], 0x2F87B0
    c.ecx = R32(0x95F49Cu);  // 003093BC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x634u, 0x2F4BA0u);  // 003093C2 mov dword ptr [ecx+0x634], 0x2F4BA0
    c.edx = R32(0x95F49Cu);  // 003093CC mov edx, [0x0095F49C]
    W32(c.edx + 0x638u, 0x2F87A0u);  // 003093D2 mov dword ptr [edx+0x638], 0x2F87A0
    c.eax = R32(0x95F49Cu);  // 003093DC mov eax, [0x0095F49C]
    W32(c.eax + 0x63Cu, 0x2F4B90u);  // 003093E1 mov dword ptr [eax+0x63C], 0x2F4B90
    c.ecx = R32(0x95F49Cu);  // 003093EB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x640u, 0x306310u);  // 003093F1 mov dword ptr [ecx+0x640], 0x306310
    c.edx = R32(0x95F49Cu);  // 003093FB mov edx, [0x0095F49C]
    W32(c.edx + 0x644u, 0x3062A0u);  // 00309401 mov dword ptr [edx+0x644], 0x3062A0
    c.eax = R32(0x95F49Cu);  // 0030940B mov eax, [0x0095F49C]
    W32(c.eax + 0x648u, 0x2F8480u);  // 00309410 mov dword ptr [eax+0x648], 0x2F8480
    c.ecx = R32(0x95F49Cu);  // 0030941A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x64Cu, 0x305470u);  // 00309420 mov dword ptr [ecx+0x64C], 0x305470
    c.edx = R32(0x95F49Cu);  // 0030942A mov edx, [0x0095F49C]
    W32(c.edx + 0x650u, 0x2F8420u);  // 00309430 mov dword ptr [edx+0x650], 0x2F8420
    c.eax = R32(0x95F49Cu);  // 0030943A mov eax, [0x0095F49C]
    W32(c.eax + 0x584u, 0x2F8710u);  // 0030943F mov dword ptr [eax+0x584], 0x2F8710
    c.ecx = R32(0x95F49Cu);  // 00309449 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x588u, 0x2F8540u);  // 0030944F mov dword ptr [ecx+0x588], 0x2F8540
    c.edx = R32(0x95F49Cu);  // 00309459 mov edx, [0x0095F49C]
    W32(c.edx + 0x58Cu, 0x2F86B0u);  // 0030945F mov dword ptr [edx+0x58C], 0x2F86B0
    c.eax = R32(0x95F49Cu);  // 00309469 mov eax, [0x0095F49C]
    W32(c.eax + 0x8BCu, 0x2F4B80u);  // 0030946E mov dword ptr [eax+0x8BC], 0x2F4B80
    c.ecx = R32(0x95F49Cu);  // 00309478 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8C0u, 0x2F4B70u);  // 0030947E mov dword ptr [ecx+0x8C0], 0x2F4B70
    c.edx = R32(0x95F49Cu);  // 00309488 mov edx, [0x0095F49C]
    W32(c.edx + 0x8C4u, 0x2F4B60u);  // 0030948E mov dword ptr [edx+0x8C4], 0x2F4B60
    return Ret(c);  // 00309498 ret
}

// HudManager_SetWidescreen: the HUD's elements laid out again for the screen width: each element's hide and show methods (+0x10, +0xc) called in turn
void HudManager_SetWidescreen(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8D9D48u);  // 00311940 mov eax, [0x008D9D48]
    ua = c.eax;
    Push(c, c.esi);  // 00311947 push esi
    c.esi = c.ecx;  // 00311948 mov esi, ecx
    if (ua == 0) goto loc_00311AA5;  // 0031194A jz 0x00311AA5
    Push(c, 0x0u);  // 00311950 push 0x00
    CallAt(c, 0x00062FC0, 0x00311957);  // 00311952 call 0x00062FC0
    Push(c, 0x3u);  // 00311957 push 0x03
    CallAt(c, 0x0005E430, 0x0031195E);  // 00311959 call 0x0005E430
    c.eax = R32(c.esi + 0x4u);  // 0031195E mov eax, [esi+0x04]
    c.esp = c.esp + 0x8u;  // 00311961 add esp, 0x08
    if (c.eax == 0) goto loc_0031197B;  // 00311966 jz 0x0031197B
    c.ecx = c.eax;  // 00311968 mov ecx, eax
    c.eax = R32(c.ecx);  // 0031196A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x0031196F);  // 0031196C call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_0031197B;  // 00311971 jz 0x0031197B
    c.ecx = R32(c.esi + 0x4u);  // 00311973 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00311976 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x0031197B);  // 00311978 call [edx+0x0C]
loc_0031197B:
    c.eax = R32(c.esi + 0x8u);  // 0031197B mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00311995;  // 00311980 jz 0x00311995
    c.ecx = c.eax;  // 00311982 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311984 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311989);  // 00311986 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311995;  // 0031198B jz 0x00311995
    c.ecx = R32(c.esi + 0x8u);  // 0031198D mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00311990 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311995);  // 00311992 call [edx+0x0C]
loc_00311995:
    c.eax = R32(c.esi + 0xCu);  // 00311995 mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_003119AF;  // 0031199A jz 0x003119AF
    c.ecx = c.eax;  // 0031199C mov ecx, eax
    c.eax = R32(c.ecx);  // 0031199E mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119A3);  // 003119A0 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119AF;  // 003119A5 jz 0x003119AF
    c.ecx = R32(c.esi + 0xCu);  // 003119A7 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003119AA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119AF);  // 003119AC call [edx+0x0C]
loc_003119AF:
    c.eax = R32(c.esi + 0x10u);  // 003119AF mov eax, [esi+0x10]
    if (c.eax == 0) goto loc_003119C9;  // 003119B4 jz 0x003119C9
    c.ecx = c.eax;  // 003119B6 mov ecx, eax
    c.eax = R32(c.ecx);  // 003119B8 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119BD);  // 003119BA call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119C9;  // 003119BF jz 0x003119C9
    c.ecx = R32(c.esi + 0x10u);  // 003119C1 mov ecx, [esi+0x10]
    c.edx = R32(c.ecx);  // 003119C4 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119C9);  // 003119C6 call [edx+0x0C]
loc_003119C9:
    c.eax = R32(c.esi + 0x14u);  // 003119C9 mov eax, [esi+0x14]
    if (c.eax == 0) goto loc_003119E3;  // 003119CE jz 0x003119E3
    c.ecx = c.eax;  // 003119D0 mov ecx, eax
    c.eax = R32(c.ecx);  // 003119D2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119D7);  // 003119D4 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119E3;  // 003119D9 jz 0x003119E3
    c.ecx = R32(c.esi + 0x14u);  // 003119DB mov ecx, [esi+0x14]
    c.edx = R32(c.ecx);  // 003119DE mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119E3);  // 003119E0 call [edx+0x0C]
loc_003119E3:
    c.eax = R32(c.esi + 0x18u);  // 003119E3 mov eax, [esi+0x18]
    if (c.eax == 0) goto loc_003119FD;  // 003119E8 jz 0x003119FD
    c.ecx = c.eax;  // 003119EA mov ecx, eax
    c.eax = R32(c.ecx);  // 003119EC mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x003119F1);  // 003119EE call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_003119FD;  // 003119F3 jz 0x003119FD
    c.ecx = R32(c.esi + 0x18u);  // 003119F5 mov ecx, [esi+0x18]
    c.edx = R32(c.ecx);  // 003119F8 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x003119FD);  // 003119FA call [edx+0x0C]
loc_003119FD:
    c.eax = R32(c.esi + 0x30u);  // 003119FD mov eax, [esi+0x30]
    if (c.eax == 0) goto loc_00311A17;  // 00311A02 jz 0x00311A17
    c.ecx = c.eax;  // 00311A04 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A06 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A0B);  // 00311A08 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A17;  // 00311A0D jz 0x00311A17
    c.ecx = R32(c.esi + 0x30u);  // 00311A0F mov ecx, [esi+0x30]
    c.edx = R32(c.ecx);  // 00311A12 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A17);  // 00311A14 call [edx+0x0C]
loc_00311A17:
    c.eax = R32(c.esi + 0x38u);  // 00311A17 mov eax, [esi+0x38]
    if (c.eax == 0) goto loc_00311A31;  // 00311A1C jz 0x00311A31
    c.ecx = c.eax;  // 00311A1E mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A20 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A25);  // 00311A22 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A31;  // 00311A27 jz 0x00311A31
    c.ecx = R32(c.esi + 0x38u);  // 00311A29 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00311A2C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A31);  // 00311A2E call [edx+0x0C]
loc_00311A31:
    c.eax = R32(c.esi + 0x34u);  // 00311A31 mov eax, [esi+0x34]
    if (c.eax == 0) goto loc_00311A4B;  // 00311A36 jz 0x00311A4B
    c.ecx = c.eax;  // 00311A38 mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A3A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x10u), 0x00311A3F);  // 00311A3C call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311A4B;  // 00311A41 jz 0x00311A4B
    c.ecx = R32(c.esi + 0x34u);  // 00311A43 mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 00311A46 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xCu), 0x00311A4B);  // 00311A48 call [edx+0x0C]
loc_00311A4B:
    if (R32(c.esi + 0x5Cu) == 0x1u) {  // 00311A4F jnz 0x00311A59
        c.ecx = R32(c.esi + 0x24u);  // 00311A51 mov ecx, [esi+0x24]
        c.eax = R32(c.ecx);  // 00311A54 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xCu), 0x00311A59);  // 00311A56 call [eax+0x0C]
    }
    if (R32(c.esi + 0x5Cu) == 0x2u) {  // 00311A5D jnz 0x00311A6F
        c.ecx = R32(c.esi + 0x1Cu);  // 00311A5F mov ecx, [esi+0x1C]
        c.edx = R32(c.ecx);  // 00311A62 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A67);  // 00311A64 call [edx+0x0C]
        c.ecx = R32(c.esi + 0x20u);  // 00311A67 mov ecx, [esi+0x20]
        c.eax = R32(c.ecx);  // 00311A6A mov eax, [ecx]
        CallAt(c, R32(c.eax + 0xCu), 0x00311A6F);  // 00311A6C call [eax+0x0C]
    }
    if (R32(c.esi + 0x5Cu) != 0x3u) goto loc_00311A91;  // 00311A73 jnz 0x00311A91
    c.eax = R32(c.esi + 0x28u);  // 00311A75 mov eax, [esi+0x28]
    if (c.eax != 0) {  // 00311A7A jz 0x00311A83
        c.ecx = c.eax;  // 00311A7C mov ecx, eax
        c.edx = R32(c.ecx);  // 00311A7E mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A83);  // 00311A80 call [edx+0x0C]
    }
    c.eax = R32(c.esi + 0x2Cu);  // 00311A83 mov eax, [esi+0x2C]
    if (c.eax == 0) goto loc_00311A91;  // 00311A88 jz 0x00311A91
    c.ecx = c.eax;  // 00311A8A mov ecx, eax
    c.eax = R32(c.ecx);  // 00311A8C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xCu), 0x00311A91);  // 00311A8E call [eax+0x0C]
loc_00311A91:
    c.eax = R32(c.esi + 0x40u);  // 00311A91 mov eax, [esi+0x40]
    if (c.eax != 0) {  // 00311A96 jz 0x00311A9F
        c.ecx = c.eax;  // 00311A98 mov ecx, eax
        c.edx = R32(c.ecx);  // 00311A9A mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xCu), 0x00311A9F);  // 00311A9C call [edx+0x0C]
    }
    c.esi = Pop(c);  // 00311A9F pop esi
    return Jump(c, 0x0005E730);  // 00311AA0 jmp 0x0005E730
loc_00311AA5:
    c.esi = Pop(c);  // 00311AA5 pop esi
    return Ret(c);  // 00311AA6 ret
}

// Profile_Copy: a profile copied word for word from one block to another
void Profile_Copy(X86Context& c) {
    Push(c, c.ebx);  // 00312130 push ebx
    Push(c, c.ebp);  // 00312131 push ebp
    Push(c, c.esi);  // 00312132 push esi
    Push(c, c.edi);  // 00312133 push edi
    c.edi = c.ecx;  // 00312134 mov edi, ecx
    c.esi = c.eax;  // 00312136 mov esi, eax
    c.edi = c.edi - c.eax;  // 00312138 sub edi, eax
    c.ebp = 0x10u;  // 0031213A mov ebp, 0x10
loc_00312140:
    SetLow8(c.edx, uint32_t(R8(c.edi + c.esi * 1)));  // 00312140 mov dl, byte ptr [edi+esi*1]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00312143 mov byte ptr [esi], dl
    c.esi = c.esi + 1u;  // 00312145 inc esi
    c.ebp = c.ebp - 1u;  // 00312146 dec ebp
    if (c.ebp != 0) goto loc_00312140;  // 00312147 jnz 0x00312140
    c.edx = R32(c.ecx + 0x10u);  // 00312149 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0031214C mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 0031214F mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00312152 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 00312155 mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 00312158 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0031215B mov edx, [ecx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 0031215E mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x20u);  // 00312161 mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 00312164 mov [eax+0x20], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x24u)));  // 00312167 mov dl, byte ptr [ecx+0x24]
    W8(c.eax + 0x24u, uint8_t((c.edx & 0xFF)));  // 0031216A mov byte ptr [eax+0x24], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x25u)));  // 0031216D mov dl, byte ptr [ecx+0x25]
    W8(c.eax + 0x25u, uint8_t((c.edx & 0xFF)));  // 00312170 mov byte ptr [eax+0x25], dl
    c.edx = R32(c.ecx + 0x28u);  // 00312173 mov edx, [ecx+0x28]
    W32(c.eax + 0x28u, c.edx);  // 00312176 mov [eax+0x28], edx
    c.edx = R32(c.ecx + 0x2Cu);  // 00312179 mov edx, [ecx+0x2C]
    W32(c.eax + 0x2Cu, c.edx);  // 0031217C mov [eax+0x2C], edx
    c.edx = R32(c.ecx + 0x30u);  // 0031217F mov edx, [ecx+0x30]
    W32(c.eax + 0x30u, c.edx);  // 00312182 mov [eax+0x30], edx
    c.edx = R32(c.ecx + 0x34u);  // 00312185 mov edx, [ecx+0x34]
    W32(c.eax + 0x34u, c.edx);  // 00312188 mov [eax+0x34], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x38u)));  // 0031218B mov dl, byte ptr [ecx+0x38]
    W8(c.eax + 0x38u, uint8_t((c.edx & 0xFF)));  // 0031218E mov byte ptr [eax+0x38], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39u)));  // 00312191 mov dl, byte ptr [ecx+0x39]
    W8(c.eax + 0x39u, uint8_t((c.edx & 0xFF)));  // 00312194 mov byte ptr [eax+0x39], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3Au)));  // 00312197 mov dl, byte ptr [ecx+0x3A]
    W8(c.eax + 0x3Au, uint8_t((c.edx & 0xFF)));  // 0031219A mov byte ptr [eax+0x3A], dl
    c.edx = R32(c.ecx + 0x3Cu);  // 0031219D mov edx, [ecx+0x3C]
    W32(c.eax + 0x3Cu, c.edx);  // 003121A0 mov [eax+0x3C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x40u)));  // 003121A3 mov dl, byte ptr [ecx+0x40]
    W8(c.eax + 0x40u, uint8_t((c.edx & 0xFF)));  // 003121A6 mov byte ptr [eax+0x40], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x41u)));  // 003121A9 mov dl, byte ptr [ecx+0x41]
    W8(c.eax + 0x41u, uint8_t((c.edx & 0xFF)));  // 003121AC mov byte ptr [eax+0x41], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x42u)));  // 003121AF mov dl, byte ptr [ecx+0x42]
    W8(c.eax + 0x42u, uint8_t((c.edx & 0xFF)));  // 003121B2 mov byte ptr [eax+0x42], dl
    c.edx = R32(c.ecx + 0x44u);  // 003121B5 mov edx, [ecx+0x44]
    W32(c.eax + 0x44u, c.edx);  // 003121B8 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x48u);  // 003121BB mov edx, [ecx+0x48]
    W32(c.eax + 0x48u, c.edx);  // 003121BE mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x4Cu);  // 003121C1 mov edx, [ecx+0x4C]
    W32(c.eax + 0x4Cu, c.edx);  // 003121C4 mov [eax+0x4C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x50u)));  // 003121C7 mov dl, byte ptr [ecx+0x50]
    W8(c.eax + 0x50u, uint8_t((c.edx & 0xFF)));  // 003121CA mov byte ptr [eax+0x50], dl
    c.edx = R32(c.ecx + 0x54u);  // 003121CD mov edx, [ecx+0x54]
    W32(c.eax + 0x54u, c.edx);  // 003121D0 mov [eax+0x54], edx
    c.edx = R32(c.ecx + 0x58u);  // 003121D3 mov edx, [ecx+0x58]
    W32(c.eax + 0x58u, c.edx);  // 003121D6 mov [eax+0x58], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 003121D9 mov dl, byte ptr [ecx+0x5C]
    W8(c.eax + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 003121DC mov byte ptr [eax+0x5C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Du)));  // 003121DF mov dl, byte ptr [ecx+0x5D]
    W8(c.eax + 0x5Du, uint8_t((c.edx & 0xFF)));  // 003121E2 mov byte ptr [eax+0x5D], dl
    c.edx = R32(c.ecx + 0x60u);  // 003121E5 mov edx, [ecx+0x60]
    W32(c.eax + 0x60u, c.edx);  // 003121E8 mov [eax+0x60], edx
    c.edx = R32(c.ecx + 0x64u);  // 003121EB mov edx, [ecx+0x64]
    W32(c.eax + 0x64u, c.edx);  // 003121EE mov [eax+0x64], edx
    c.edx = R32(c.ecx + 0x68u);  // 003121F1 mov edx, [ecx+0x68]
    W32(c.eax + 0x68u, c.edx);  // 003121F4 mov [eax+0x68], edx
    c.edx = R32(c.ecx + 0x6Cu);  // 003121F7 mov edx, [ecx+0x6C]
    W32(c.eax + 0x6Cu, c.edx);  // 003121FA mov [eax+0x6C], edx
    c.edx = R32(c.ecx + 0x70u);  // 003121FD mov edx, [ecx+0x70]
    W32(c.eax + 0x70u, c.edx);  // 00312200 mov [eax+0x70], edx
    c.edx = R32(c.ecx + 0x74u);  // 00312203 mov edx, [ecx+0x74]
    W32(c.eax + 0x74u, c.edx);  // 00312206 mov [eax+0x74], edx
    c.edx = R32(c.ecx + 0x78u);  // 00312209 mov edx, [ecx+0x78]
    W32(c.eax + 0x78u, c.edx);  // 0031220C mov [eax+0x78], edx
    c.edx = R32(c.ecx + 0x7Cu);  // 0031220F mov edx, [ecx+0x7C]
    W32(c.eax + 0x7Cu, c.edx);  // 00312212 mov [eax+0x7C], edx
    c.edx = R32(c.ecx + 0x80u);  // 00312215 mov edx, [ecx+0x80]
    W32(c.eax + 0x80u, c.edx);  // 0031221B mov [eax+0x80], edx
    c.edx = R32(c.ecx + 0x84u);  // 00312221 mov edx, [ecx+0x84]
    W32(c.eax + 0x84u, c.edx);  // 00312227 mov [eax+0x84], edx
    c.edx = R32(c.ecx + 0x88u);  // 0031222D mov edx, [ecx+0x88]
    W32(c.eax + 0x88u, c.edx);  // 00312233 mov [eax+0x88], edx
    c.edx = R32(c.ecx + 0x8Cu);  // 00312239 mov edx, [ecx+0x8C]
    W32(c.eax + 0x8Cu, c.edx);  // 0031223F mov [eax+0x8C], edx
    c.edx = R32(c.ecx + 0x90u);  // 00312245 mov edx, [ecx+0x90]
    W32(c.eax + 0x90u, c.edx);  // 0031224B mov [eax+0x90], edx
    c.edx = R32(c.ecx + 0x94u);  // 00312251 mov edx, [ecx+0x94]
    W32(c.eax + 0x94u, c.edx);  // 00312257 mov [eax+0x94], edx
    c.edx = R32(c.ecx + 0x98u);  // 0031225D mov edx, [ecx+0x98]
    W32(c.eax + 0x98u, c.edx);  // 00312263 mov [eax+0x98], edx
    c.edx = R32(c.ecx + 0x9Cu);  // 00312269 mov edx, [ecx+0x9C]
    W32(c.eax + 0x9Cu, c.edx);  // 0031226F mov [eax+0x9C], edx
    c.edx = R32(c.ecx + 0xA0u);  // 00312275 mov edx, [ecx+0xA0]
    W32(c.eax + 0xA0u, c.edx);  // 0031227B mov [eax+0xA0], edx
    c.edx = R32(c.ecx + 0xDCu);  // 00312281 mov edx, [ecx+0xDC]
    W32(c.eax + 0xDCu, c.edx);  // 00312287 mov [eax+0xDC], edx
    c.edx = c.eax + 0xA4u;  // 0031228D lea edx, [eax+0xA4]
    c.esi = 0xEu;  // 00312293 mov esi, 0x0E
loc_00312298:
    c.ebx = R32(c.edx + c.edi * 1);  // 00312298 mov ebx, [edx+edi*1]
    W32(c.edx, c.ebx);  // 0031229B mov [edx], ebx
    c.edx = c.edx + 0x4u;  // 0031229D add edx, 0x04
    c.esi = c.esi - 1u;  // 003122A0 dec esi
    if (c.esi != 0) goto loc_00312298;  // 003122A1 jnz 0x00312298
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xE0u)));  // 003122A3 mov dl, byte ptr [ecx+0xE0]
    W8(c.eax + 0xE0u, uint8_t((c.edx & 0xFF)));  // 003122A9 mov byte ptr [eax+0xE0], dl
    c.edx = R32(c.ecx + 0xE4u);  // 003122AF mov edx, [ecx+0xE4]
    c.edi = Pop(c);  // 003122B5 pop edi
    W32(c.eax + 0xE4u, c.edx);  // 003122B6 mov [eax+0xE4], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39Cu)));  // 003122BC mov dl, byte ptr [ecx+0x39C]
    c.esi = Pop(c);  // 003122C2 pop esi
    W8(c.eax + 0x39Cu, uint8_t((c.edx & 0xFF)));  // 003122C3 mov byte ptr [eax+0x39C], dl
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x39Fu)));  // 003122C9 mov cl, byte ptr [ecx+0x39F]
    c.ebp = Pop(c);  // 003122CF pop ebp
    W8(c.eax + 0x39Fu, uint8_t((c.ecx & 0xFF)));  // 003122D0 mov byte ptr [eax+0x39F], cl
    c.ebx = Pop(c);  // 003122D6 pop ebx
    return Ret(c);  // 003122D7 ret
}

// UITextLine_Draw: a text line drawn: each character's glyph (by its font in 0x95f8d4, 0x95f8dc) drawn (0x661c0) from the line's substrings (0x11e290)
void UITextLine_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00320CE0 push ecx
    c.eax = R32(c.esi + 0x1Cu);  // 00320CE1 mov eax, [esi+0x1C]
    if (int32_t(c.eax) <= 0) goto loc_00320EC5;  // 00320CE6 jle 0x00320EC5
    c.eax = R32(c.esi + 0x18u);  // 00320CEC mov eax, [esi+0x18]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 00320CEF movsx eax, word ptr [eax]
    Push(c, c.eax);  // 00320CF2 push eax
    Push(c, 0x0u);  // 00320CF3 push 0x00
    c.edx = c.esp + 0x8u;  // 00320CF5 lea edx, [esp+0x08]
    c.ecx = c.esi + 0x14u;  // 00320CF9 lea ecx, [esi+0x14]
    Push(c, c.edx);  // 00320CFC push edx
    CallAt(c, 0x0011E290, 0x00320D02);  // 00320CFD call 0x0011E290
    c.eax = R32(c.eax);  // 00320D02 mov eax, [eax]
    if (c.eax != 0) {  // 00320D06 jz 0x00320D0D
        c.ecx = c.eax + 0x6u;  // 00320D08 lea ecx, [eax+0x06]
        goto loc_00320D0F;  // 00320D0B jmp 0x00320D0F
    }
    c.ecx = 0u;  // 00320D0D xor ecx, ecx
loc_00320D0F:
    c.eax = R32(c.esi);  // 00320D0F mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320D24;  // 00320D14 jz 0x00320D24
    if (c.eax == 0x8u) goto loc_00320D24;  // 00320D19 jz 0x00320D24
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320D1B mov eax, [eax*4+0x95F8D4]
    goto loc_00320D26;  // 00320D22 jmp 0x00320D26
loc_00320D24:
    c.eax = 0u;  // 00320D24 xor eax, eax
loc_00320D26:
    c.edx = R32(c.esp + 0x18u);  // 00320D26 mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00320D2A push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00320D2B mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 00320D2F push edi
    Push(c, c.edx);  // 00320D30 push edx
    c.edx = R32(c.esp + 0x20u);  // 00320D31 mov edx, [esp+0x20]
    Push(c, c.edx);  // 00320D35 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00320D36 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00320D3A push edx
    c.edx = R32(c.esi + 0x8u);  // 00320D3B mov edx, [esi+0x08]
    Push(c, c.ebp);  // 00320D3E push ebp
    Push(c, c.edx);  // 00320D3F push edx
    c.edx = R32(c.esi + 0x4u);  // 00320D40 mov edx, [esi+0x04]
    Push(c, c.edx);  // 00320D43 push edx
    Push(c, c.ecx);  // 00320D44 push ecx
    Push(c, c.eax);  // 00320D45 push eax
    CallAt(c, 0x000661C0, 0x00320D4B);  // 00320D46 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320D4B add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 00320D4E lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00320D57);  // 00320D52 call 0x0011D640
    c.ecx = R32(c.esi + 0x1Cu);  // 00320D57 mov ecx, [esi+0x1C]
    c.eax = c.ecx + 0x1u;  // 00320D5A lea eax, [ecx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320D5D cdq
    c.eax = c.eax - c.edx;  // 00320D5E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320D60 sar eax, 0x01
    c.edi = 0u;  // 00320D62 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00320EBF;  // 00320D66 jle 0x00320EBF
    Push(c, c.ebx);  // 00320D6C push ebx
    c.ebx = 0u;  // 00320D6D xor ebx, ebx
loc_00320D70:
    c.eax = R32(c.esi + 0x18u);  // 00320D70 mov eax, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.edi * 8)))));  // 00320D73 movsx edx, word ptr [eax+edi*8]
    c.ecx = c.ecx - 1u;  // 00320D77 dec ecx
    ua = c.ebx; ub = c.ecx;
    c.eax = c.eax + c.edi * 8;  // 00320D7A lea eax, [eax+edi*8]
    if (ua == ub) {  // 00320D7D jnz 0x00320D90
        c.eax = R32(c.esi + 0x14u);  // 00320D7F mov eax, [esi+0x14]
        if (c.eax != 0) {  // 00320D84 jz 0x00320D8C
            c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320D86 movzx eax, word ptr [eax+0x02]
            goto loc_00320D94;  // 00320D8A jmp 0x00320D94
        }
        c.eax = 0u;  // 00320D8C xor eax, eax
        goto loc_00320D94;  // 00320D8E jmp 0x00320D94
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));  // 00320D90 movsx eax, word ptr [eax+0x04]
loc_00320D94:
    c.eax = c.eax - c.edx;  // 00320D94 sub eax, edx
    Push(c, c.eax);  // 00320D96 push eax
    Push(c, c.edx);  // 00320D97 push edx
    c.ecx = c.esp + 0x1Cu;  // 00320D98 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00320D9C push ecx
    c.ecx = c.esi + 0x14u;  // 00320D9D lea ecx, [esi+0x14]
    CallAt(c, 0x0011E290, 0x00320DA5);  // 00320DA0 call 0x0011E290
    c.eax = R32(c.eax);  // 00320DA5 mov eax, [eax]
    if (c.eax != 0) {  // 00320DA9 jz 0x00320DB0
        c.ecx = c.eax + 0x6u;  // 00320DAB lea ecx, [eax+0x06]
        goto loc_00320DB2;  // 00320DAE jmp 0x00320DB2
    }
    c.ecx = 0u;  // 00320DB0 xor ecx, ecx
loc_00320DB2:
    c.edx = R32(c.esp + 0x28u);  // 00320DB2 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00320DB6 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 00320DBB subss xmm0, [esp+0x2C]
    c.eax = R32(0x95F8DCu);  // 00320DC1 mov eax, [0x0095F8DC]
    Push(c, c.edx);  // 00320DC6 push edx
    Push(c, c.edx);  // 00320DC7 push edx
    c.edx = R32(c.esp + 0x24u);  // 00320DC8 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320DCC push edx
    c.edx = R32(c.esi + 0x18u);  // 00320DCD mov edx, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.edi * 8 + 0x2u)))));  // 00320DD0 movsx edx, word ptr [edx+edi*8+0x02]
    Push(c, c.ebp);  // 00320DD5 push ebp
    c.esp = c.esp - 0x8u;  // 00320DD6 sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00320DD9 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00320DDF cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 00320DE3 addss xmm0, [esi+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 00320DE8 movss [esp], xmm0
    Push(c, c.ecx);  // 00320DED push ecx
    Push(c, c.eax);  // 00320DEE push eax
    CallAt(c, 0x000661C0, 0x00320DF4);  // 00320DEF call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320DF4 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00320DF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00320E00);  // 00320DFB call 0x0011D640
    c.eax = R32(c.esi + 0x1Cu);  // 00320E00 mov eax, [esi+0x1C]
    c.ecx = c.eax - 0x1u;  // 00320E03 lea ecx, [eax-0x01]
    if (int32_t(c.ebx) >= int32_t(c.ecx)) goto loc_00320EA7;  // 00320E08 jnl 0x00320EA7
    c.edx = R32(c.esi + 0x18u);  // 00320E0E mov edx, [esi+0x18]
    c.ecx = c.edx + c.edi * 8;  // 00320E11 lea ecx, [edx+edi*8]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4u)))));  // 00320E14 movsx edx, word ptr [ecx+0x04]
    c.eax = c.eax + 0xFFFFFFFEu;  // 00320E18 add eax, 0xFFFFFFFE
    if (c.ebx == c.eax) {  // 00320E1D jnz 0x00320E30
        c.eax = R32(c.esi + 0x14u);  // 00320E1F mov eax, [esi+0x14]
        if (c.eax != 0) {  // 00320E24 jz 0x00320E2C
            c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320E26 movzx eax, word ptr [eax+0x02]
            goto loc_00320E34;  // 00320E2A jmp 0x00320E34
        }
        c.eax = 0u;  // 00320E2C xor eax, eax
        goto loc_00320E34;  // 00320E2E jmp 0x00320E34
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x8u)))));  // 00320E30 movsx eax, word ptr [ecx+0x08]
loc_00320E34:
    c.eax = c.eax - c.edx;  // 00320E34 sub eax, edx
    Push(c, c.eax);  // 00320E36 push eax
    Push(c, c.edx);  // 00320E37 push edx
    c.eax = c.esp + 0x14u;  // 00320E38 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00320E3C push eax
    c.ecx = c.esi + 0x14u;  // 00320E3D lea ecx, [esi+0x14]
    CallAt(c, 0x0011E290, 0x00320E45);  // 00320E40 call 0x0011E290
    c.eax = R32(c.eax);  // 00320E45 mov eax, [eax]
    if (c.eax != 0) {  // 00320E49 jz 0x00320E50
        c.ecx = c.eax + 0x6u;  // 00320E4B lea ecx, [eax+0x06]
        goto loc_00320E52;  // 00320E4E jmp 0x00320E52
    }
    c.ecx = 0u;  // 00320E50 xor ecx, ecx
loc_00320E52:
    c.eax = R32(c.esi);  // 00320E52 mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320E67;  // 00320E57 jz 0x00320E67
    if (c.eax == 0x8u) goto loc_00320E67;  // 00320E5C jz 0x00320E67
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320E5E mov eax, [eax*4+0x95F8D4]
    goto loc_00320E69;  // 00320E65 jmp 0x00320E69
loc_00320E67:
    c.eax = 0u;  // 00320E67 xor eax, eax
loc_00320E69:
    c.edx = R32(c.esp + 0x24u);  // 00320E69 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320E6D push edx
    c.edx = R32(c.esp + 0x24u);  // 00320E6E mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320E72 push edx
    c.edx = R32(c.esp + 0x20u);  // 00320E73 mov edx, [esp+0x20]
    Push(c, c.edx);  // 00320E77 push edx
    c.edx = R32(c.esi + 0x8u);  // 00320E78 mov edx, [esi+0x08]
    Push(c, c.ebp);  // 00320E7B push ebp
    Push(c, c.edx);  // 00320E7C push edx
    c.edx = R32(c.esi + 0x18u);  // 00320E7D mov edx, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.edi * 8 + 0x6u)))));  // 00320E80 movsx edx, word ptr [edx+edi*8+0x06]
    Push(c, c.ecx);  // 00320E85 push ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00320E86 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 00320E8A addss xmm0, [esi+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 00320E8F movss [esp], xmm0
    Push(c, c.ecx);  // 00320E94 push ecx
    Push(c, c.eax);  // 00320E95 push eax
    CallAt(c, 0x000661C0, 0x00320E9B);  // 00320E96 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320E9B add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00320E9E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00320EA7);  // 00320EA2 call 0x0011D640
loc_00320EA7:
    c.ecx = R32(c.esi + 0x1Cu);  // 00320EA7 mov ecx, [esi+0x1C]
    c.eax = c.ecx + 0x1u;  // 00320EAA lea eax, [ecx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320EAD cdq
    c.eax = c.eax - c.edx;  // 00320EAE sub eax, edx
    c.edi = c.edi + 1u;  // 00320EB0 inc edi
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320EB1 sar eax, 0x01
    c.ebx = c.ebx + 0x2u;  // 00320EB3 add ebx, 0x02
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00320D70;  // 00320EB8 jl 0x00320D70
    c.ebx = Pop(c);  // 00320EBE pop ebx
loc_00320EBF:
    c.edi = Pop(c);  // 00320EBF pop edi
    c.ebp = Pop(c);  // 00320EC0 pop ebp
    c.ecx = Pop(c);  // 00320EC1 pop ecx
    return Ret(c, 0x1C);  // 00320EC2 ret 0x1C
loc_00320EC5:
    c.eax = R32(c.esi + 0x14u);  // 00320EC5 mov eax, [esi+0x14]
    if (c.eax != 0) {  // 00320ECA jz 0x00320ED1
        c.ecx = c.eax + 0x6u;  // 00320ECC lea ecx, [eax+0x06]
        goto loc_00320ED3;  // 00320ECF jmp 0x00320ED3
    }
    c.ecx = 0u;  // 00320ED1 xor ecx, ecx
loc_00320ED3:
    c.eax = R32(c.esi);  // 00320ED3 mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320EE8;  // 00320ED8 jz 0x00320EE8
    if (c.eax == 0x8u) goto loc_00320EE8;  // 00320EDD jz 0x00320EE8
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320EDF mov eax, [eax*4+0x95F8D4]
    goto loc_00320EEA;  // 00320EE6 jmp 0x00320EEA
loc_00320EE8:
    c.eax = 0u;  // 00320EE8 xor eax, eax
loc_00320EEA:
    c.edx = R32(c.esp + 0x18u);  // 00320EEA mov edx, [esp+0x18]
    Push(c, c.edx);  // 00320EEE push edx
    c.edx = R32(c.esp + 0x18u);  // 00320EEF mov edx, [esp+0x18]
    Push(c, c.edx);  // 00320EF3 push edx
    c.edx = R32(c.esp + 0x14u);  // 00320EF4 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00320EF8 push edx
    c.edx = R32(c.esp + 0x14u);  // 00320EF9 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00320EFD push edx
    c.edx = R32(c.esi + 0x8u);  // 00320EFE mov edx, [esi+0x08]
    Push(c, c.edx);  // 00320F01 push edx
    c.edx = R32(c.esi + 0x4u);  // 00320F02 mov edx, [esi+0x04]
    Push(c, c.edx);  // 00320F05 push edx
    Push(c, c.ecx);  // 00320F06 push ecx
    Push(c, c.eax);  // 00320F07 push eax
    CallAt(c, 0x000661C0, 0x00320F0D);  // 00320F08 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320F0D add esp, 0x20
    c.ecx = Pop(c);  // 00320F10 pop ecx
    return Ret(c, 0x1C);  // 00320F11 ret 0x1C
}

// UIText_WrapLines: a text split into lines that fit the width: words measured (0x320b00), each line trimmed (0x11ed20, 0x11edf0) and laid out (0x320f20)
void UIText_WrapLines(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032B0D0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 0032B0D4 mov ecx, [eax+0x18]
    c.esp = c.esp - 0x118u;  // 0032B0D7 sub esp, 0x118
    if (c.ecx == 0x8u) {  // 0032B0E0 jnz 0x0032B0ED
        c.eax = 0u;  // 0032B0E2 xor eax, eax
        c.esp = c.esp + 0x118u;  // 0032B0E4 add esp, 0x118
        return Ret(c, 0x10);  // 0032B0EA ret 0x10
    }
    c.xmm[0] = X86Xmm{};  // 0032B0ED xorps xmm0, xmm0
    Push(c, c.ebx);  // 0032B0F0 push ebx
    Push(c, c.ebp);  // 0032B0F1 push ebp
    c.ebp = 0u;  // 0032B0F2 xor ebp, ebp
    Push(c, 0x82DFEBu);  // 0032B0F4 push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 0032B0F9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.ebp);  // 0032B0FD mov [esp+0x10], ebp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B101 movss [esp+0x18], xmm0
    CallAt(c, 0x0011EB50, 0x0032B10C);  // 0032B107 call 0x0011EB50
    c.ebx = R32(c.esp + 0x128u);  // 0032B10C mov ebx, [esp+0x128]
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_0032B3FA;  // 0032B116 jz 0x0032B3FA
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x12Cu)));  // 0032B11C cvtsi2ss xmm0, [esp+0x12C]
    Push(c, c.esi);  // 0032B125 push esi
    Push(c, c.edi);  // 0032B126 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0032B127 movss [esp+0x24], xmm0
    W32(c.esp + 0x18u, c.ebp);  // 0032B12D mov [esp+0x18], ebp
    goto loc_0032B140;  // 0032B131 jmp 0x0032B140
loc_0032B133:
    c.ebx = R32(c.esp + 0x130u);  // 0032B133 mov ebx, [esp+0x130]
    c.ebx = c.ebx;  // 0032B13A lea ebx, [ebx]
loc_0032B140:
    c.edi = c.ebx + c.ebp * 1;  // 0032B140 lea edi, [ebx+ebp*1]
    Push(c, 0x82D280u);  // 0032B143 push 0x82D280
    Push(c, c.edi);  // 0032B148 push edi
    CallAt(c, 0x001EF010, 0x0032B14E);  // 0032B149 call 0x001EF010
    c.esi = c.eax;  // 0032B14E mov esi, eax
    Push(c, c.esi);  // 0032B150 push esi
    c.ecx = c.esp + 0x34u;  // 0032B151 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0032B155 push edi
    c.ebp = c.ebp + c.esi;  // 0032B156 add ebp, esi
    SetLow8(c.ebx, uint32_t(R8(c.ebx + c.ebp * 1)));  // 0032B158 mov bl, byte ptr [ebx+ebp*1]
    Push(c, c.ecx);  // 0032B15B push ecx
    CallAt(c, 0x001EED80, 0x0032B161);  // 0032B15C call 0x001EED80
    c.esp = c.esp + 0x14u;  // 0032B161 add esp, 0x14
    ua = (c.ebx & 0xFF);
    W8(c.esp + c.esi * 1 + 0x28u, uint8_t(0x0u));  // 0032B166 mov byte ptr [esp+esi*1+0x28], 0x00
    if (ua == 0) goto loc_0032B192;  // 0032B16B jz 0x0032B192
    c.ebp = c.ebp + 1u;  // 0032B16D inc ebp
    if ((c.ebx & 0xFF) != 0x2Du) goto loc_0032B253;  // 0032B171 jnz 0x0032B253
    c.edi = c.esp + 0x28u;  // 0032B177 lea edi, [esp+0x28]
    c.edi = c.edi - 1u;  // 0032B17B dec edi
    c.esp = c.esp;  // 0032B17C lea esp, [esp]
loc_0032B180:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0032B180 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0032B183 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0032B180;  // 0032B186 jnz 0x0032B180
    SetLow16(c.edx, uint32_t(R16(0x82D720u)));  // 0032B188 mov dx, word ptr [0x0082D720]
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 0032B18F mov word ptr [edi], dx
loc_0032B192:
    c.edi = R32(c.esp + 0x12Cu);  // 0032B192 mov edi, [esp+0x12C]
loc_0032B199:
    Push(c, 0x2u);  // 0032B199 push 0x02
    c.eax = c.esp + 0x2Cu;  // 0032B19B lea eax, [esp+0x2C]
    Push(c, 0x82D27Cu);  // 0032B19F push 0x82D27C
    Push(c, c.eax);  // 0032B1A4 push eax
    CallAt(c, 0x001EEAF0, 0x0032B1AA);  // 0032B1A5 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0032B1AA add esp, 0x0C
    if (c.eax != 0) goto loc_0032B1CF;  // 0032B1AF jnz 0x0032B1CF
    c.ecx = c.esp + 0x2Au;  // 0032B1B1 lea ecx, [esp+0x2A]
    Push(c, c.ecx);  // 0032B1B5 push ecx
    CallAt(c, 0x001EEB81, 0x0032B1BB);  // 0032B1B6 call 0x001EEB81
    W32(c.edi + 0x18u, c.eax);  // 0032B1BB mov [edi+0x18], eax
    c.esp = c.esp + 0x4u;  // 0032B1BE add esp, 0x04
    c.eax = c.esp + 0x2Cu;  // 0032B1C1 lea eax, [esp+0x2C]
loc_0032B1C5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0032B1C5 mov cl, byte ptr [eax]
    W8(c.eax - 0x4u, uint8_t((c.ecx & 0xFF)));  // 0032B1C7 mov byte ptr [eax-0x04], cl
    c.eax = c.eax + 1u;  // 0032B1CA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0032B1C5;  // 0032B1CD jnz 0x0032B1C5
loc_0032B1CF:
    c.edx = R32(c.edi + 0x64u);  // 0032B1CF mov edx, [edi+0x64]
    c.eax = R32(c.edi + 0x38u);  // 0032B1D2 mov eax, [edi+0x38]
    c.ecx = R32(c.edi + 0x18u);  // 0032B1D5 mov ecx, [edi+0x18]
    Push(c, c.edx);  // 0032B1D8 push edx
    Push(c, c.eax);  // 0032B1D9 push eax
    Push(c, c.ecx);  // 0032B1DA push ecx
    c.eax = c.esp + 0x34u;  // 0032B1DB lea eax, [esp+0x34]
    CallAt(c, 0x00320B00, 0x0032B1E4);  // 0032B1DF call 0x00320B00
    c.xmm[1] = c.xmm[0];  // 0032B1E4 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x28u);  // 0032B1E7 addss xmm1, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0032B1ED add esp, 0x0C
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0032B1F5 movss [esp+0x20], xmm1
    c.ecx = c.esp + 0x10u;  // 0032B1FB lea ecx, [esp+0x10]
    if (!(fa > fb)) goto loc_0032B353;  // 0032B1FF jbe 0x0032B353
    Push(c, 0x82E09Cu);  // 0032B205 push 0x82E09C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032B20A movss [esp+0x20], xmm0
    CallAt(c, 0x0011ED20, 0x0032B215);  // 0032B210 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B215 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B21A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B223);  // 0032B21E call 0x0011EDF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x138u)));  // 0032B223 mov al, byte ptr [esp+0x138]
    if ((c.eax & 0xFF) == 0) goto loc_0032B32F;  // 0032B22C jz 0x0032B32F
    c.edx = R32(c.esp + 0x14u);  // 0032B232 mov edx, [esp+0x14]
    if (int32_t(c.edx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B32F;  // 0032B239 jnl 0x0032B32F
    c.eax = R32(c.esp + 0x10u);  // 0032B23F mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0032B312;  // 0032B245 jz 0x0032B312
    c.eax = c.eax + 0x6u;  // 0032B24B add eax, 0x06
    goto loc_0032B314;  // 0032B24E jmp 0x0032B314
loc_0032B253:
    if ((c.ebx & 0xFF) != 0x20u) goto loc_0032B276;  // 0032B256 jnz 0x0032B276
    c.edi = c.esp + 0x28u;  // 0032B258 lea edi, [esp+0x28]
    c.edi = c.edi - 1u;  // 0032B25C dec edi
    c.ecx = c.ecx;  // 0032B25D lea ecx, [ecx]
loc_0032B260:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0032B260 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0032B263 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0032B260;  // 0032B266 jnz 0x0032B260
    SetLow16(c.eax, uint32_t(R16(0x82D6E4u)));  // 0032B268 mov ax, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 0032B26E mov word ptr [edi], ax
    goto loc_0032B192;  // 0032B271 jmp 0x0032B192
loc_0032B276:
    if ((c.ebx & 0xFF) != 0xAu) goto loc_0032B192;  // 0032B279 jnz 0x0032B192
    c.xmm[0] = X86Xmm{};  // 0032B27F xorps xmm0, xmm0
    Push(c, 0x82E09Cu);  // 0032B282 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B287 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032B28B movss [esp+0x20], xmm0
    CallAt(c, 0x0011ED20, 0x0032B296);  // 0032B291 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B296 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B29B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B2A4);  // 0032B29F call 0x0011EDF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x138u)));  // 0032B2A4 mov al, byte ptr [esp+0x138]
    ua = (c.eax & 0xFF);
    c.edi = R32(c.esp + 0x12Cu);  // 0032B2AD mov edi, [esp+0x12C]
    if (ua == 0) goto loc_0032B2EB;  // 0032B2B4 jz 0x0032B2EB
    c.ecx = R32(c.esp + 0x14u);  // 0032B2B6 mov ecx, [esp+0x14]
    if (int32_t(c.ecx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B2EB;  // 0032B2BD jnl 0x0032B2EB
    c.eax = R32(c.esp + 0x10u);  // 0032B2BF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0032B2C5 jz 0x0032B2CC
        c.eax = c.eax + 0x6u;  // 0032B2C7 add eax, 0x06
        goto loc_0032B2CE;  // 0032B2CA jmp 0x0032B2CE
    }
    c.eax = 0u;  // 0032B2CC xor eax, eax
loc_0032B2CE:
    c.edx = R32(c.edi + 0x64u);  // 0032B2CE mov edx, [edi+0x64]
    c.ecx = R32(c.edi + 0x38u);  // 0032B2D1 mov ecx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B2D4 mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B2DA push edx
    c.edx = R32(c.edi + 0x18u);  // 0032B2DB mov edx, [edi+0x18]
    Push(c, c.ecx);  // 0032B2DE push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0032B2DF mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0032B2E3 push edx
    c.esi = c.esi + c.ecx;  // 0032B2E4 add esi, ecx
    CallAt(c, 0x00320F20, 0x0032B2EB);  // 0032B2E6 call 0x00320F20
loc_0032B2EB:
    Push(c, 0x82DFEBu);  // 0032B2EB push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 0032B2F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0032B2F9);  // 0032B2F4 call 0x0011DD20
    c.ecx = R32(c.esp + 0x14u);  // 0032B2F9 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B2FD mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B301 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B302 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B305 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B309 mov [esp+0x18], eax
    goto loc_0032B199;  // 0032B30D jmp 0x0032B199
loc_0032B312:
    c.eax = 0u;  // 0032B312 xor eax, eax
loc_0032B314:
    c.ecx = R32(c.edi + 0x64u);  // 0032B314 mov ecx, [edi+0x64]
    c.edx = R32(c.edi + 0x38u);  // 0032B317 mov edx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B31A mov esi, [edi+0x80]
    Push(c, c.ecx);  // 0032B320 push ecx
    c.ecx = R32(c.edi + 0x18u);  // 0032B321 mov ecx, [edi+0x18]
    Push(c, c.edx);  // 0032B324 push edx
    Push(c, c.ecx);  // 0032B325 push ecx
    c.esi = c.esi + R32(c.esp + 0x24u);  // 0032B326 add esi, [esp+0x24]
    CallAt(c, 0x00320F20, 0x0032B32F);  // 0032B32A call 0x00320F20
loc_0032B32F:
    c.edx = c.esp + 0x28u;  // 0032B32F lea edx, [esp+0x28]
    Push(c, c.edx);  // 0032B333 push edx
    c.ecx = c.esp + 0x14u;  // 0032B334 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0032B33D);  // 0032B338 call 0x0011DD20
    c.ecx = R32(c.esp + 0x14u);  // 0032B33D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B341 mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B345 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B346 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B349 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B34D mov [esp+0x18], eax
    goto loc_0032B369;  // 0032B351 jmp 0x0032B369
loc_0032B353:
    c.eax = c.esp + 0x28u;  // 0032B353 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0032B357 push eax
    CallAt(c, 0x0011EBC0, 0x0032B35D);  // 0032B358 call 0x0011EBC0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0032B35D movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032B363 movss [esp+0x1C], xmm0
loc_0032B369:
    c.ebx = R32(c.esp + 0x130u);  // 0032B369 mov ebx, [esp+0x130]
    if (uint32_t(R8(c.ebx + c.ebp * 1)) != 0x0u) goto loc_0032B133;  // 0032B374 jnz 0x0032B133
    Push(c, 0x82E09Cu);  // 0032B37A push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B37F lea ecx, [esp+0x14]
    CallAt(c, 0x0011ED20, 0x0032B388);  // 0032B383 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B388 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B38D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B396);  // 0032B391 call 0x0011EDF0
    c.eax = R32(c.esp + 0x10u);  // 0032B396 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0032B3EE;  // 0032B39C jz 0x0032B3EE
    c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0032B39E movzx ecx, word ptr [eax+0x02]
    if (int32_t(c.ecx) == 0) goto loc_0032B3EE;  // 0032B3A4 jbe 0x0032B3EE
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x138u)));  // 0032B3A6 mov cl, byte ptr [esp+0x138]
    if ((c.ecx & 0xFF) == 0) goto loc_0032B3DA;  // 0032B3AF jz 0x0032B3DA
    c.ecx = R32(c.esp + 0x14u);  // 0032B3B1 mov ecx, [esp+0x14]
    if (int32_t(c.ecx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B3DA;  // 0032B3B8 jnl 0x0032B3DA
    c.edx = R32(c.edi + 0x64u);  // 0032B3BA mov edx, [edi+0x64]
    c.ecx = R32(c.edi + 0x38u);  // 0032B3BD mov ecx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B3C0 mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B3C6 push edx
    c.edx = R32(c.edi + 0x18u);  // 0032B3C7 mov edx, [edi+0x18]
    Push(c, c.ecx);  // 0032B3CA push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0032B3CB mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0032B3CF push edx
    c.eax = c.eax + 0x6u;  // 0032B3D0 add eax, 0x06
    c.esi = c.esi + c.ecx;  // 0032B3D3 add esi, ecx
    CallAt(c, 0x00320F20, 0x0032B3DA);  // 0032B3D5 call 0x00320F20
loc_0032B3DA:
    c.ecx = R32(c.esp + 0x14u);  // 0032B3DA mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B3DE mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B3E2 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B3E3 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B3E6 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B3EA mov [esp+0x18], eax
loc_0032B3EE:
    if (uint32_t(R8(c.ebx + c.ebp * 1)) != 0x0u) goto loc_0032B133;  // 0032B3F2 jnz 0x0032B133
    c.edi = Pop(c);  // 0032B3F8 pop edi
    c.esi = Pop(c);  // 0032B3F9 pop esi
loc_0032B3FA:
    c.ecx = c.esp + 0x8u;  // 0032B3FA lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0032B403);  // 0032B3FE call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 0032B403 mov eax, [esp+0x0C]
    c.ebp = Pop(c);  // 0032B407 pop ebp
    c.ebx = Pop(c);  // 0032B408 pop ebx
    c.esp = c.esp + 0x118u;  // 0032B409 add esp, 0x118
    return Ret(c, 0x10);  // 0032B40F ret 0x10
}

// UIPicture_SetQuadCorners: a picture's quad corners set from its bounds (0x3104b0, 0x32c430, 0x32c200), each vertex placed (0x5df30)
void UIPicture_SetQuadCorners(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x44u;  // 0032C770 sub esp, 0x44
    Push(c, c.ebx);  // 0032C773 push ebx
    c.ebx = c.ecx;  // 0032C774 mov ebx, ecx
    c.ecx = R32(c.esp + 0x50u);  // 0032C776 mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0032C77A movss xmm0, dword ptr [ecx+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0032C77F movss xmm1, dword ptr [ecx+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0032C787 movss xmm2, dword ptr [ecx+0x04]
    LoadSS(c, 3, R32(c.ecx));  // 0032C78C movss xmm3, dword ptr [ecx]
    Push(c, c.esi);  // 0032C790 push esi
    if (fa > fb) {  // 0032C791 jbe 0x0032C796
        c.xmm[0] = c.xmm[1];  // 0032C793 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C799 jbe 0x0032C79E
        c.xmm[2] = c.xmm[3];  // 0032C79B movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0032C7A1 movss [esp+0x08], xmm2
    if (fa <= fb) {  // 0032C7A7 jnbe 0x0032C7AF
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032C7A9 movss [esp+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x50u);  // 0032C7AF mov eax, [esp+0x50]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0032C7B3 movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0032C7B8 movss xmm1, dword ptr [eax+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032C7C0 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax));  // 0032C7C5 movss xmm3, dword ptr [eax]
    if (fa > fb) {  // 0032C7C9 jbe 0x0032C7CE
        c.xmm[0] = c.xmm[1];  // 0032C7CB movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C7D1 jbe 0x0032C7D6
        c.xmm[2] = c.xmm[3];  // 0032C7D3 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0032C7D9 movss [esp+0x0C], xmm2
    if (fa <= fb) {  // 0032C7DF jnbe 0x0032C7E7
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032C7E1 movss [esp+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0032C7E7 movss xmm0, dword ptr [ecx+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0032C7EC movss xmm1, dword ptr [ecx+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0032C7F4 movss xmm2, dword ptr [ecx+0x04]
    LoadSS(c, 7, R32(c.ecx));  // 0032C7F9 movss xmm7, dword ptr [ecx]
    if (fa > fb) {  // 0032C7FD jbe 0x0032C802
        c.xmm[0] = c.xmm[1];  // 0032C7FF movaps xmm0, xmm1
    }
    if (!(c.xmm[2].f[0] > c.xmm[7].f[0])) {  // 0032C805 jnbe 0x0032C80A
        c.xmm[7] = c.xmm[2];  // 0032C807 movaps xmm7, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[7].f[0]) {  // 0032C80D jbe 0x0032C817
        W32(c.esp + 0x50u, c.xmm[7].u[0]);  // 0032C80F movss [esp+0x50], xmm7
        goto loc_0032C820;  // 0032C815 jmp 0x0032C820
    }
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0032C817 movss [esp+0x50], xmm0
    c.xmm[7] = c.xmm[0];  // 0032C81D movaps xmm7, xmm0
loc_0032C820:
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0032C820 movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0032C825 movss xmm1, dword ptr [eax+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032C82D movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 6, R32(c.eax));  // 0032C832 movss xmm6, dword ptr [eax]
    if (fa > fb) {  // 0032C836 jbe 0x0032C83B
        c.xmm[0] = c.xmm[1];  // 0032C838 movaps xmm0, xmm1
    }
    if (!(c.xmm[2].f[0] > c.xmm[6].f[0])) {  // 0032C83E jnbe 0x0032C843
        c.xmm[6] = c.xmm[2];  // 0032C840 movaps xmm6, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) {  // 0032C846 jbe 0x0032C850
        W32(c.esp + 0x54u, c.xmm[6].u[0]);  // 0032C848 movss [esp+0x54], xmm6
        goto loc_0032C859;  // 0032C84E jmp 0x0032C859
    }
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0032C850 movss [esp+0x54], xmm0
    c.xmm[6] = c.xmm[0];  // 0032C856 movaps xmm6, xmm0
loc_0032C859:
    c.esi = R32(c.ebx + 0x28u);  // 0032C859 mov esi, [ebx+0x28]
    if (c.esi == 0x1u) {  // 0032C85F jnz 0x0032C88A
        Push(c, c.ecx);  // 0032C861 push ecx
        c.ecx = R32(c.ebx + 0x20u);  // 0032C862 mov ecx, [ebx+0x20]
        c.edx = R32(c.ecx);  // 0032C865 mov edx, [ecx]
        Push(c, c.edx);  // 0032C867 push edx
        CallAt(c, 0x003104B0, 0x0032C86D);  // 0032C868 call 0x003104B0
        LoadSS(c, 6, R32(c.esp + 0x54u));  // 0032C86D movss xmm6, dword ptr [esp+0x54]
        LoadSS(c, 7, R32(c.esp + 0x50u));  // 0032C873 movss xmm7, dword ptr [esp+0x50]
        LoadSS(c, 4, R32(c.esp + 0x8u));  // 0032C879 movss xmm4, dword ptr [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0xCu));  // 0032C87F movss xmm2, dword ptr [esp+0x0C]
        goto loc_0032CA70;  // 0032C885 jmp 0x0032CA70
    }
    Push(c, c.ebp);  // 0032C88A push ebp
    c.eax = c.esp + 0x30u;  // 0032C88B lea eax, [esp+0x30]
    Push(c, c.eax);  // 0032C88F push eax
    c.eax = c.ebx;  // 0032C890 mov eax, ebx
    CallAt(c, 0x0032C430, 0x0032C897);  // 0032C892 call 0x0032C430
    c.ecx = c.esp + 0x24u;  // 0032C897 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0032C89B push ecx
    c.eax = c.ebx;  // 0032C89C mov eax, ebx
    CallAt(c, 0x0032C200, 0x0032C8A3);  // 0032C89E call 0x0032C200
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0032C8A3 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 0032C8A9 subss xmm1, [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0032C8AF movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 0032C8B5 movss xmm4, dword ptr [esp+0x0C]
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 0032C8BB movss xmm5, dword ptr [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 0032C8C1 movss xmm3, dword ptr [esp+0x24]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0032C8C7 movss [esp+0x14], xmm1
    c.xmm[0] = c.xmm[2];  // 0032C8CD movaps xmm0, xmm2
    c.xmm[1] = c.xmm[4];  // 0032C8D0 movaps xmm1, xmm4
    c.ebp = 0u;  // 0032C8D3 xor ebp, ebp
    ua = c.esi;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0032C8D7 subss xmm0, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0032C8DB subss xmm1, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0032C8DF subss xmm5, xmm3
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032C8E3 movss [esp+0x18], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0032C8E9 movss [esp+0x20], xmm1
    if (int32_t(ua) == 0) goto loc_0032CA6F;  // 0032C8EF jbe 0x0032CA6F
    LoadSS(c, 4, R32(0x83EB20u));  // 0032C8F5 movss xmm4, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[4];  // 0032C8FD movaps xmm2, xmm4
    c.xmm[4].f[0] = c.xmm[4].f[0] / F(c.esp + 0x14u);  // 0032C900 divss xmm4, [esp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[5].f[0];  // 0032C906 divss xmm2, xmm5
    Push(c, c.edi);  // 0032C90A push edi
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032C90B movss [esp+0x20], xmm2
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0032C911 movss [esp+0x18], xmm4
    goto loc_0032C931;  // 0032C917 jmp 0x0032C931
loc_0032C919:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0032C919 movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0032C91F movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 0032C925 movss xmm3, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0032C92B movss xmm1, dword ptr [esp+0x24]
loc_0032C931:
    c.edx = R32(c.ebx + 0x20u);  // 0032C931 mov edx, [ebx+0x20]
    c.eax = R32(c.edx + c.ebp * 4);  // 0032C934 mov eax, [edx+ebp*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 0032C937 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C93C subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C940 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C944 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C948 addss xmm4, xmm6
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0032C94C movss [esp+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x44u));  // 0032C952 movss xmm4, dword ptr [eax+0x44]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x2Cu);  // 0032C957 subss xmm4, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0032C95D mulss xmm4, [esp+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032C963 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032C967 addss xmm4, xmm7
    c.ecx = c.edx + c.ebp * 4;  // 0032C96B lea ecx, [edx+ebp*4]
    W32(c.esp + 0x34u, c.xmm[4].u[0]);  // 0032C96E movss [esp+0x34], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0032C974 movss xmm4, dword ptr [eax+0x54]
    LoadSS(c, 5, R32(c.eax + 0x6Cu));  // 0032C979 movss xmm5, dword ptr [eax+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x2Cu);  // 0032C97E subss xmm5, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C984 subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C988 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C98C mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C990 addss xmm4, xmm6
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 0032C994 movss [esp+0x48], xmm4
    LoadSS(c, 4, R32(c.eax + 0x58u));  // 0032C99A movss xmm4, dword ptr [eax+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x2Cu);  // 0032C99F subss xmm4, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0032C9A5 mulss xmm4, [esp+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032C9AB mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032C9AF addss xmm4, xmm7
    W32(c.esp + 0x38u, c.xmm[4].u[0]);  // 0032C9B3 movss [esp+0x38], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 0032C9B9 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C9BE subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C9C2 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C9C6 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C9CA addss xmm4, xmm6
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 0032C9CE movss [esp+0x4C], xmm4
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 0032C9D4 movss xmm4, dword ptr [esp+0x18]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0032C9DA mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0032C9DE mulss xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0032C9E2 addss xmm5, xmm7
    W32(c.esp + 0x3Cu, c.xmm[5].u[0]);  // 0032C9E6 movss [esp+0x3C], xmm5
    LoadSS(c, 5, R32(c.eax + 0x7Cu));  // 0032C9EC movss xmm5, dword ptr [eax+0x7C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0032C9F1 subss xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 0032C9F5 mulss xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 0032C9F9 mulss xmm5, xmm0
    LoadSS(c, 0, R32(c.eax + 0x80u));  // 0032C9FD movss xmm0, dword ptr [eax+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0032CA05 subss xmm0, [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0032CA0B mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0032CA0F mulss xmm0, xmm1
    c.ecx = c.eax;  // 0032CA13 mov ecx, eax
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0032CA15 addss xmm5, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0032CA19 addss xmm0, xmm7
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 0032CA1D movss [esp+0x50], xmm5
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0032CA23 movss [esp+0x40], xmm0
    c.esi = 0u;  // 0032CA29 xor esi, esi
    c.edi = c.ecx + 0x40u;  // 0032CA2B lea edi, [ecx+0x40]
    c.edi = c.edi;  // 0032CA2E mov edi, edi
loc_0032CA30:
    c.eax = R32(c.esp + c.esi * 4 + 0x34u);  // 0032CA30 mov eax, [esp+esi*4+0x34]
    c.ecx = R32(c.esp + c.esi * 4 + 0x44u);  // 0032CA34 mov ecx, [esp+esi*4+0x44]
    Push(c, c.eax);  // 0032CA38 push eax
    Push(c, c.ecx);  // 0032CA39 push ecx
    Push(c, c.esi);  // 0032CA3A push esi
    Push(c, c.edi);  // 0032CA3B push edi
    CallAt(c, 0x0005DF30, 0x0032CA41);  // 0032CA3C call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0032CA41 add esp, 0x10
    c.esi = c.esi + 1u;  // 0032CA44 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0032CA30;  // 0032CA48 jl 0x0032CA30
    c.eax = R32(c.ebx + 0x28u);  // 0032CA4A mov eax, [ebx+0x28]
    LoadSS(c, 7, R32(c.esp + 0x58u));  // 0032CA4D movss xmm7, dword ptr [esp+0x58]
    LoadSS(c, 6, R32(c.esp + 0x5Cu));  // 0032CA53 movss xmm6, dword ptr [esp+0x5C]
    c.ebp = c.ebp + 1u;  // 0032CA59 inc ebp
    if (c.ebp < c.eax) goto loc_0032C919;  // 0032CA5C jb 0x0032C919
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 0032CA62 movss xmm4, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0032CA68 movss xmm2, dword ptr [esp+0x14]
    c.edi = Pop(c);  // 0032CA6E pop edi
loc_0032CA6F:
    c.ebp = Pop(c);  // 0032CA6F pop ebp
loc_0032CA70:
    LoadSS(c, 0, R32(0x83EB24u));  // 0032CA70 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032CA78 subss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0032CA7C mulss xmm2, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0032CA80 subss xmm4, xmm7
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032CA84 mulss xmm4, xmm0
    c.xmm[0] = X86Xmm{};  // 0032CA88 xorps xmm0, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0032CA8B addss xmm2, xmm6
    c.ebx = c.ebx + 0x14u;  // 0032CA8F add ebx, 0x14
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032CA92 movss [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0032CA98 mov edx, [esp+0x20]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032CA9C addss xmm4, xmm7
    W32(c.ebx, c.edx);  // 0032CAA0 mov [ebx], edx
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0032CAA2 movss [esp+0x24], xmm4
    c.eax = R32(c.esp + 0x24u);  // 0032CAA8 mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0032CAAC movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0032CAB2 mov ecx, [esp+0x28]
    W32(c.ebx + 0x4u, c.eax);  // 0032CAB6 mov [ebx+0x04], eax
    c.esi = Pop(c);  // 0032CAB9 pop esi
    W32(c.ebx + 0x8u, c.ecx);  // 0032CABA mov [ebx+0x08], ecx
    c.ebx = Pop(c);  // 0032CABD pop ebx
    c.esp = c.esp + 0x44u;  // 0032CABE add esp, 0x44
    return Ret(c, 0x8);  // 0032CAC1 ret 0x08
}

// Panel_CreatePicture: a panel picture made from its text description (0x32c0b0): the object (vtable 0x82a2c0) set up, its text and methods run and pushed on the panel's list (0x138c0)
void Panel_CreatePicture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0032FBD0 sub esp, 0x08
    Push(c, c.ebx);  // 0032FBD3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0032FBD4 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0032FBD8 push ebp
    Push(c, c.esi);  // 0032FBD9 push esi
    Push(c, c.edi);  // 0032FBDA push edi
    c.edi = c.eax;  // 0032FBDB mov edi, eax
    c.eax = R32(c.edi);  // 0032FBDD mov eax, [edi]
    c.ecx = 0u;  // 0032FBDF xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032FBE1 mov ch, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x2u;  // 0032FBE5 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032FBE8 mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.edi, c.eax);  // 0032FBEC mov [edi], eax
    c.esi = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0032FBEE movsx esi, cx
    c.eax = c.esi;  // 0032FBF1 mov eax, esi
    c.eax = c.eax << 4u;  // 0032FBF3 shl eax, 0x04
    c.eax = c.eax + 0x4u;  // 0032FBF6 add eax, 0x04
    Push(c, c.eax);  // 0032FBF9 push eax
    CallAt(c, 0x00042C30, 0x0032FBFF);  // 0032FBFA call 0x00042C30
    c.ebp = 0u;  // 0032FBFF xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0032FC01 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0032FC2A;  // 0032FC06 jz 0x0032FC2A
    W32(c.eax, c.esi);  // 0032FC08 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 0032FC0A add eax, 0x04
    c.edx = c.esi - 0x1u;  // 0032FC0D lea edx, [esi-0x01]
    ua = c.edx; ub = c.ebp;
    c.ecx = c.eax;  // 0032FC12 mov ecx, eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0032FC22;  // 0032FC14 jl 0x0032FC22
    c.edx = c.edx + 1u;  // 0032FC16 inc edx
loc_0032FC17:
    W32(c.ecx + 0x8u, c.ebp);  // 0032FC17 mov [ecx+0x08], ebp
    W32(c.ecx, c.ebp);  // 0032FC1A mov [ecx], ebp
    c.ecx = c.ecx + 0x10u;  // 0032FC1C add ecx, 0x10
    c.edx = c.edx - 1u;  // 0032FC1F dec edx
    if (c.edx != 0) goto loc_0032FC17;  // 0032FC20 jnz 0x0032FC17
loc_0032FC22:
    c.ebp = c.eax;  // 0032FC22 mov ebp, eax
    W32(c.esp + 0x20u, c.ebp);  // 0032FC24 mov [esp+0x20], ebp
    goto loc_0032FC2E;  // 0032FC28 jmp 0x0032FC2E
loc_0032FC2A:
    W32(c.esp + 0x20u, c.ebp);  // 0032FC2A mov [esp+0x20], ebp
loc_0032FC2E:
    if (int32_t(c.esi) <= 0) goto loc_0032FC4B;  // 0032FC30 jle 0x0032FC4B
loc_0032FC32:
    Push(c, c.ebp);  // 0032FC32 push ebp
    c.eax = c.ebx;  // 0032FC33 mov eax, ebx
    W32(c.ebp, 0x0u);  // 0032FC35 mov dword ptr [ebp], 0x00
    CallAt(c, 0x0032C0B0, 0x0032FC41);  // 0032FC3C call 0x0032C0B0
    c.ebp = c.ebp + 0x10u;  // 0032FC41 add ebp, 0x10
    c.esi = c.esi - 1u;  // 0032FC44 dec esi
    if (c.esi != 0) goto loc_0032FC32;  // 0032FC45 jnz 0x0032FC32
    c.ebp = R32(c.esp + 0x20u);  // 0032FC47 mov ebp, [esp+0x20]
loc_0032FC4B:
    c.eax = R32(c.edi);  // 0032FC4B mov eax, [edi]
    c.ecx = 0u;  // 0032FC4D xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032FC4F mov ch, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x2u;  // 0032FC53 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032FC56 mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.edi, c.eax);  // 0032FC5A mov [edi], eax
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0032FC5C movsx eax, cx
    if (int32_t(c.eax) <= 0) goto loc_0032FD32;  // 0032FC61 jle 0x0032FD32
    W32(c.esp + 0x14u, c.eax);  // 0032FC67 mov [esp+0x14], eax
    goto loc_0032FC70;  // 0032FC6B jmp 0x0032FC70
loc_0032FC70:
    Push(c, 0x40u);  // 0032FC70 push 0x40
    CallAt(c, 0x00042C10, 0x0032FC77);  // 0032FC72 call 0x00042C10
    c.ebp = c.eax;  // 0032FC77 mov ebp, eax
    c.esi = 0u;  // 0032FC79 xor esi, esi
    c.esp = c.esp + 0x4u;  // 0032FC7B add esp, 0x04
    if (c.ebp != c.esi) {  // 0032FC80 jz 0x0032FCE2
        LoadSS(c, 0, R32(0x83EB20u));  // 0032FC82 movss xmm0, dword ptr [0x0083EB20]
        W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 0032FC8A movss [ebp+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0032FC8F movss xmm0, dword ptr [0x00922EB8]
        W8(c.ebp + 0x10u, uint8_t(0x4u));  // 0032FC97 mov byte ptr [ebp+0x10], 0x04
        W32(c.ebp, 0x82A2C0u);  // 0032FC9B mov dword ptr [ebp], 0x82A2C0
        W32(c.ebp + 0x14u, c.xmm[0].u[0]);  // 0032FCA2 movss [ebp+0x14], xmm0
        W32(c.ebp + 0x18u, c.xmm[0].u[0]);  // 0032FCA7 movss [ebp+0x18], xmm0
        W32(c.ebp + 0x1Cu, c.xmm[0].u[0]);  // 0032FCAC movss [ebp+0x1C], xmm0
        Push(c, c.esi);  // 0032FCB1 push esi
        c.ecx = c.ebp + 0x3Cu;  // 0032FCB2 lea ecx, [ebp+0x3C]
        W32(c.ebp + 0x20u, c.esi);  // 0032FCB5 mov [ebp+0x20], esi
        W32(c.ebp + 0x24u, c.esi);  // 0032FCB8 mov [ebp+0x24], esi
        W32(c.ebp + 0x28u, c.esi);  // 0032FCBB mov [ebp+0x28], esi
        CallAt(c, 0x0011D5D0, 0x0032FCC3);  // 0032FCBE call 0x0011D5D0
        c.xmm[0] = X86Xmm{};  // 0032FCC3 xorps xmm0, xmm0
        W32(c.ebp + 0x30u, c.xmm[0].u[0]);  // 0032FCC6 movss [ebp+0x30], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0032FCCB movss xmm0, dword ptr [0x0083EB20]
        W32(c.ebp + 0x34u, c.xmm[0].u[0]);  // 0032FCD3 movss [ebp+0x34], xmm0
        W32(c.ebp + 0x38u, c.xmm[0].u[0]);  // 0032FCD8 movss [ebp+0x38], xmm0
        W32(c.ebp + 0x2Cu, c.esi);  // 0032FCDD mov [ebp+0x2C], esi
        goto loc_0032FCE4;  // 0032FCE0 jmp 0x0032FCE4
    }
    c.ebp = 0u;  // 0032FCE2 xor ebp, ebp
loc_0032FCE4:
    c.ecx = R32(c.esp + 0x28u);  // 0032FCE4 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0032FCE8 push ecx
    c.ecx = c.ebp + 0x3Cu;  // 0032FCE9 lea ecx, [ebp+0x3C]
    W32(c.esp + 0x14u, c.ebp);  // 0032FCEC mov [esp+0x14], ebp
    CallAt(c, 0x0011DD20, 0x0032FCF5);  // 0032FCF0 call 0x0011DD20
    c.eax = R32(c.esp + 0x2Cu);  // 0032FCF5 mov eax, [esp+0x2C]
    c.edx = R32(c.ebp);  // 0032FCF9 mov edx, [ebp]
    Push(c, c.eax);  // 0032FCFC push eax
    c.ecx = c.ebp;  // 0032FCFD mov ecx, ebp
    CallAt(c, R32(c.edx + 0x18u), 0x0032FD02);  // 0032FCFF call [edx+0x18]
    c.eax = R32(c.esp + 0x24u);  // 0032FD02 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0032FD06 mov ecx, [esp+0x20]
    c.edx = R32(c.ebp);  // 0032FD0A mov edx, [ebp]
    Push(c, c.eax);  // 0032FD0D push eax
    Push(c, c.edi);  // 0032FD0E push edi
    Push(c, c.ebx);  // 0032FD0F push ebx
    Push(c, c.ecx);  // 0032FD10 push ecx
    c.ecx = c.ebp;  // 0032FD11 mov ecx, ebp
    CallAt(c, R32(c.edx + 0x40u), 0x0032FD16);  // 0032FD13 call [edx+0x40]
    c.esi = R32(c.esp + 0x1Cu);  // 0032FD16 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x10u;  // 0032FD1A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0032FD1E push edx
    CallAt(c, 0x000138C0, 0x0032FD24);  // 0032FD1F call 0x000138C0
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0032FD24 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0032FC70;  // 0032FD28 jnz 0x0032FC70
    c.ebp = R32(c.esp + 0x20u);  // 0032FD2E mov ebp, [esp+0x20]
loc_0032FD32:
    if (c.ebp == 0) goto loc_0032FD6F;  // 0032FD34 jz 0x0032FD6F
    c.eax = R32(c.ebp - 0x4u);  // 0032FD36 mov eax, [ebp-0x04]
    c.edi = c.ebp - 0x4u;  // 0032FD39 lea edi, [ebp-0x04]
    c.esi = c.eax;  // 0032FD3C mov esi, eax
    c.esi = c.esi << 4u;  // 0032FD3E shl esi, 0x04
    c.esi = c.esi + c.ebp;  // 0032FD41 add esi, ebp
    c.eax = c.eax - 1u;  // 0032FD43 dec eax
    if (int32_t(c.eax) < 0) goto loc_0032FD66;  // 0032FD44 js 0x0032FD66
    c.ebx = c.eax + 0x1u;  // 0032FD46 lea ebx, [eax+0x01]
    c.esp = c.esp;  // 0032FD49 lea esp, [esp]
loc_0032FD50:
    c.eax = R32(c.esi - 0x10u);  // 0032FD50 mov eax, [esi-0x10]
    c.esi = c.esi - 0x10u;  // 0032FD53 sub esi, 0x10
    if (c.eax != 0) {  // 0032FD58 jz 0x0032FD63
        Push(c, c.eax);  // 0032FD5A push eax
        CallAt(c, 0x00063630, 0x0032FD60);  // 0032FD5B call 0x00063630
        c.esp = c.esp + 0x4u;  // 0032FD60 add esp, 0x04
    }
    c.ebx = c.ebx - 1u;  // 0032FD63 dec ebx
    if (c.ebx != 0) goto loc_0032FD50;  // 0032FD64 jnz 0x0032FD50
loc_0032FD66:
    Push(c, c.edi);  // 0032FD66 push edi
    CallAt(c, 0x000428D0, 0x0032FD6C);  // 0032FD67 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0032FD6C add esp, 0x04
loc_0032FD6F:
    c.edi = Pop(c);  // 0032FD6F pop edi
    c.esi = Pop(c);  // 0032FD70 pop esi
    c.ebp = Pop(c);  // 0032FD71 pop ebp
    c.ebx = Pop(c);  // 0032FD72 pop ebx
    c.esp = c.esp + 0x8u;  // 0032FD73 add esp, 0x08
    return Ret(c, 0x14);  // 0032FD76 ret 0x14
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(002F76C0) { Ent_GiveWeapon(ctx); }
DECOMP_FUNC(00300390) { Ent_PlayDialogue(ctx); }
DECOMP_FUNC(00300BF0) { Ent_SetActorOrientation(ctx); }
DECOMP_FUNC(00307090) { Ent_SpawnAtTag(ctx); }
DECOMP_FUNC(00307D40) { G_SpawnFromList(ctx); }
DECOMP_FUNC(00309030) { Scr_RegisterEntityMethods2(ctx); }
DECOMP_FUNC(00311940) { HudManager_SetWidescreen(ctx); }
DECOMP_FUNC(00312130) { Profile_Copy(ctx); }
DECOMP_FUNC(00320CE0) { UITextLine_Draw(ctx); }
DECOMP_FUNC(0032B0D0) { UIText_WrapLines(ctx); }
DECOMP_FUNC(0032C770) { UIPicture_SetQuadCorners(ctx); }
DECOMP_FUNC(0032FBD0) { Panel_CreatePicture(ctx); }
