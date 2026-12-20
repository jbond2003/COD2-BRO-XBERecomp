// script / TUNISIA mission section, agent 2 round 39: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_tunisia_WaitTill_Wait_TUN_E07L05_TA2_PanzersHer (004B6540): calls Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TUN_E07L05_TA2_PanzersHer"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("TUN_E08L02_TA2_WereClearN"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("TUN_E08L03_TA1_YouDontHav"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("TUN_E08L04_TA1_BlackSixTh"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("TUN_E08L05_CPR_BlueTwoThi"); in an SEH frame, its script strings released
void BroLvl_tunisia_WaitTill_Wait_TUN_E07L05_TA2_PanzersHer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004B6540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B6546 push 0xFFFFFFFF
    Push(c, 0x3437EAu);  // 004B6548 push 0x3437EA
    Push(c, c.eax);  // 004B654D push eax
    c.eax = R32(0x921D6Cu);  // 004B654E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004B6553 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B655A sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 004B655F push ebx
    Push(c, c.esi);  // 004B6560 push esi
    if (ua != 0) {  // 004B6561 jz 0x004B6568
        c.ecx = c.eax + 0x4u;  // 004B6563 lea ecx, [eax+0x04]
        goto loc_004B656A;  // 004B6566 jmp 0x004B656A
    }
    c.ecx = 0u;  // 004B6568 xor ecx, ecx
loc_004B656A:
    c.eax = 0x6964770u;  // 004B656A mov eax, 0x6964770
    Push(c, c.eax);  // 004B656F push eax
    Push(c, c.ecx);  // 004B6570 push ecx
    c.ecx = R32(c.ecx);  // 004B6571 mov ecx, [ecx]
    c.eax = c.esp;  // 004B6573 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B6575 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B6579 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6580);  // 004B657B call 0x0011E570
    c.edx = R32(0x921D6Cu);  // 004B6580 mov edx, [0x00921D6C]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x888u)));  // 004B6586 mov al, byte ptr [edx+0x888]
    c.ebx = 0x1u;  // 004B658C mov ebx, 0x01
    c.esp = c.esp + 0x8u;  // 004B6591 add esp, 0x08
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_004B65BC;  // 004B6596 jnz 0x004B65BC
    goto loc_004B65A0;  // 004B6598 jmp 0x004B65A0
loc_004B65A0:
    Push(c, 0x3E99999Au);  // 004B65A0 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004B65AA);  // 004B65A5 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004B65AA mov eax, [0x00921D6C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x888u)));  // 004B65AF mov cl, byte ptr [eax+0x888]
    c.esp = c.esp + 0x4u;  // 004B65B5 add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_004B65A0;  // 004B65BA jz 0x004B65A0
loc_004B65BC:
    Push(c, 0x7FD3ECu);  // 004B65BC push 0x7FD3EC
    c.ecx = c.esp + 0xCu;  // 004B65C1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B65CA);  // 004B65C5 call 0x0011EB50
    c.edx = R32(0x921D88u);  // 004B65CA mov edx, [0x00921D88]
    Push(c, 0x0u);  // 004B65D0 push 0x00
    Push(c, 0xE5CE9D2Bu);  // 004B65D2 push 0xE5CE9D2B
    c.ecx = c.esp + 0x10u;  // 004B65D7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B65DB push ecx
    Push(c, c.edx);  // 004B65DC push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B65DD mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x004B65EB);  // 004B65E5 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004B65EB or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004B65EE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B65F1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B65F5 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B65FE);  // 004B65F9 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004B65FE mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B6605 jz 0x004B660C
        c.ecx = c.eax + 0x4u;  // 004B6607 lea ecx, [eax+0x04]
        goto loc_004B660E;  // 004B660A jmp 0x004B660E
    }
    c.ecx = 0u;  // 004B660C xor ecx, ecx
loc_004B660E:
    c.eax = 0xD3923CC4u;  // 004B660E mov eax, 0xD3923CC4
    Push(c, c.eax);  // 004B6613 push eax
    Push(c, c.ecx);  // 004B6614 push ecx
    c.ecx = R32(c.ecx);  // 004B6615 mov ecx, [ecx]
    c.eax = c.esp;  // 004B6617 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B6619 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B661D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6624);  // 004B661F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B6624 add esp, 0x08
    Push(c, 0x7FD3D0u);  // 004B6627 push 0x7FD3D0
    c.ecx = c.esp + 0xCu;  // 004B662C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B6635);  // 004B6630 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B6635 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B663A push 0x00
    Push(c, 0x781B8187u);  // 004B663C push 0x781B8187
    c.edx = c.esp + 0x10u;  // 004B6641 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B6645 push edx
    Push(c, c.eax);  // 004B6646 push eax
    W32(c.esp + 0x28u, c.ebx);  // 004B6647 mov [esp+0x28], ebx
    CallAt(c, R32(0x92220Cu), 0x004B6651);  // 004B664B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6651 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B6654 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B6658 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6661);  // 004B665C call 0x0011D640
    c.eax = 0x781B8187u;  // 004B6661 mov eax, 0x781B8187
    Push(c, c.eax);  // 004B6666 push eax
    Push(c, c.ecx);  // 004B6667 push ecx
    c.ecx = R32(0x921D88u);  // 004B6668 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004B666E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B6670 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B6674 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B667B);  // 004B6676 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B667B add esp, 0x08
    Push(c, 0x7FD3B4u);  // 004B667E push 0x7FD3B4
    c.ecx = c.esp + 0xCu;  // 004B6683 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B668C);  // 004B6687 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B668C mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B6691 push 0x00
    Push(c, 0xF82516AEu);  // 004B6693 push 0xF82516AE
    c.edx = c.esp + 0x10u;  // 004B6698 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B669C push edx
    Push(c, c.eax);  // 004B669D push eax
    W32(c.esp + 0x28u, 0x2u);  // 004B669E mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x004B66AC);  // 004B66A6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B66AC add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B66AF lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B66B3 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B66BC);  // 004B66B7 call 0x0011D640
    c.eax = 0xF82516AEu;  // 004B66BC mov eax, 0xF82516AE
    Push(c, c.eax);  // 004B66C1 push eax
    Push(c, c.ecx);  // 004B66C2 push ecx
    c.ecx = R32(0x921D88u);  // 004B66C3 mov ecx, [0x00921D88]
    c.eax = c.esp;  // 004B66C9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B66CB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004B66CF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B66D6);  // 004B66D1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B66D6 add esp, 0x08
    Push(c, 0x7FD398u);  // 004B66D9 push 0x7FD398
    c.ecx = c.esp + 0xCu;  // 004B66DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B66E7);  // 004B66E2 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B66E7 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B66EC push 0x00
    Push(c, 0x77C1B8DEu);  // 004B66EE push 0x77C1B8DE
    c.edx = c.esp + 0x10u;  // 004B66F3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B66F7 push edx
    Push(c, c.eax);  // 004B66F8 push eax
    W32(c.esp + 0x28u, 0x3u);  // 004B66F9 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x004B6707);  // 004B6701 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6707 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B670A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004B670E mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6717);  // 004B6712 call 0x0011D640
    c.eax = 0x77C1B8DEu;  // 004B6717 mov eax, 0x77C1B8DE
    Push(c, c.eax);  // 004B671C push eax
    Push(c, c.ecx);  // 004B671D push ecx
    c.ecx = R32(0x921D88u);  // 004B671E mov ecx, [0x00921D88]
    W32(c.esp + 0x10u, c.esp);  // 004B6724 mov [esp+0x10], esp
    c.eax = c.esp;  // 004B6728 mov eax, esp
    W32(c.eax, c.ecx);  // 004B672A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004B6731);  // 004B672C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B6731 add esp, 0x08
    Push(c, 0x7FD37Cu);  // 004B6734 push 0x7FD37C
    c.ecx = c.esp + 0x10u;  // 004B6739 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B6742);  // 004B673D call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B6742 mov eax, [0x00921D88]
    Push(c, 0x0u);  // 004B6747 push 0x00
    Push(c, 0xD5D12717u);  // 004B6749 push 0xD5D12717
    c.edx = c.esp + 0x14u;  // 004B674E lea edx, [esp+0x14]
    Push(c, c.edx);  // 004B6752 push edx
    Push(c, c.eax);  // 004B6753 push eax
    W32(c.esp + 0x28u, 0x4u);  // 004B6754 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x004B6762);  // 004B675C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004B6762 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004B6765 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 004B6769 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004B6772);  // 004B676D call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004B6772 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 004B6776 pop esi
    W32(c.fs_base, c.ecx);  // 004B6777 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B677E pop ebx
    c.esp = c.esp + 0x14u;  // 004B677F add esp, 0x14
    return Ret(c);  // 004B6782 ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink (004BFC09): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's BroLvl_prologue_VarsD_Set (2 times), the script interface's Scr_QueueNotify, the script interface's GScr_IsAlive, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3F800000, 0x37FF641A, 0x4BEBE305, 0xAD36D16D); in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink(X86Context& c) {
    c.esp = c.esp;  // 004BFC09 lea esp, [esp]
loc_004BFC10:
    c.esi = R32(0x921D6Cu);  // 004BFC10 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFC16 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFC1C add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004BFC24 jnbe 0x004BFC31
        Push(c, 0x4u);  // 004BFC26 push 0x04
        Push(c, 0x1u);  // 004BFC28 push 0x01
        c.ecx = c.esi;  // 004BFC2A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFC31);  // 004BFC2C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BFC31 mov esi, [esi]
    c.eax = R32(c.esi);  // 004BFC33 mov eax, [esi]
    Push(c, c.eax);  // 004BFC35 push eax
    CallAt(c, R32(0x922214u), 0x004BFC3C);  // 004BFC36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFC3C add esp, 0x04
    if (c.eax == 0) goto loc_004BFC85;  // 004BFC41 jz 0x004BFC85
    c.esi = R32(0x921D6Cu);  // 004BFC43 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFC49 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFC4F add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004BFC57 jnbe 0x004BFC64
        Push(c, 0x4u);  // 004BFC59 push 0x04
        Push(c, 0x1u);  // 004BFC5B push 0x01
        c.ecx = c.esi;  // 004BFC5D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFC64);  // 004BFC5F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BFC64 mov esi, [esi]
    c.esi = R32(c.esi);  // 004BFC66 mov esi, [esi]
    Push(c, c.esi);  // 004BFC68 push esi
    CallAt(c, R32(0x922210u), 0x004BFC6F);  // 004BFC69 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFC6F add esp, 0x04
    if (c.eax == 0) goto loc_004BFC85;  // 004BFC74 jz 0x004BFC85
    Push(c, 0x3F800000u);  // 004BFC76 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004BFC80);  // 004BFC7B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BFC80 add esp, 0x04
    goto loc_004BFC10;  // 004BFC83 jmp 0x004BFC10
loc_004BFC85:
    Push(c, 0x2u);  // 004BFC85 push 0x02
    Push(c, 0x37FF641Au);  // 004BFC87 push 0x37FF641A
    Push(c, c.edi);  // 004BFC8C push edi
    CallAt(c, R32(0x92297Cu), 0x004BFC93);  // 004BFC8D call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 004BFC93 add esp, 0x0C
    goto loc_004BFCA0;  // 004BFC96 jmp 0x004BFCA0
loc_004BFCA0:
    c.esi = R32(0x921D6Cu);  // 004BFCA0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCA6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCAC add esi, 0x8C8
    c.edi = 0x1u;  // 004BFCB2 mov edi, 0x01
    if (c.eax <= c.edi) {  // 004BFCB9 jnbe 0x004BFCC6
        Push(c, 0x5u);  // 004BFCBB push 0x05
        Push(c, 0x2u);  // 004BFCBD push 0x02
        c.ecx = c.esi;  // 004BFCBF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCC6);  // 004BFCC1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCC6 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004BFCC8 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004BFCCB add eax, 0x04
    Push(c, c.ecx);  // 004BFCCE push ecx
    CallAt(c, R32(0x922214u), 0x004BFCD5);  // 004BFCCF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BFCD5 add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFCDA jz 0x004BFD24
    c.esi = R32(0x921D6Cu);  // 004BFCDC mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004BFCE2 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004BFCE8 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004BFCF0 jnbe 0x004BFCFD
        Push(c, 0x5u);  // 004BFCF2 push 0x05
        Push(c, 0x2u);  // 004BFCF4 push 0x02
        c.ecx = c.esi;  // 004BFCF6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BFCFD);  // 004BFCF8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BFCFD mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004BFCFF add eax, 0x04
    c.eax = R32(c.eax);  // 004BFD02 mov eax, [eax]
    Push(c, c.eax);  // 004BFD04 push eax
    CallAt(c, R32(0x922210u), 0x004BFD0B);  // 004BFD05 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFD0B add esp, 0x04
    if (c.eax == 0) goto loc_004BFD24;  // 004BFD10 jz 0x004BFD24
    Push(c, 0x3F800000u);  // 004BFD12 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004BFD1C);  // 004BFD17 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BFD1C add esp, 0x04
    goto loc_004BFCA0;  // 004BFD1F jmp 0x004BFCA0
loc_004BFD24:
    c.eax = R32(0x921D6Cu);  // 004BFD24 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BFD2B jz 0x004BFD32
        c.eax = c.eax + 0x4u;  // 004BFD2D add eax, 0x04
        goto loc_004BFD34;  // 004BFD30 jmp 0x004BFD34
    }
    c.eax = 0u;  // 004BFD32 xor eax, eax
loc_004BFD34:
    c.edx = R32(c.eax);  // 004BFD34 mov edx, [eax]
    Push(c, 0x4BEBE305u);  // 004BFD36 push 0x4BEBE305
    Push(c, c.edx);  // 004BFD3B push edx
    CallAt(c, R32(0x9221A4u), 0x004BFD42);  // 004BFD3C call [0x009221A4]
    Push(c, 0x2u);  // 004BFD42 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD44 push 0x37FF641A
    Push(c, c.ebp);  // 004BFD49 push ebp
    CallAt(c, R32(0x92297Cu), 0x004BFD50);  // 004BFD4A call [0x0092297C]
    c.eax = R32(c.esp + 0x28u);  // 004BFD50 mov eax, [esp+0x28]
    Push(c, 0x2u);  // 004BFD54 push 0x02
    Push(c, 0x37FF641Au);  // 004BFD56 push 0x37FF641A
    Push(c, c.eax);  // 004BFD5B push eax
    CallAt(c, R32(0x92297Cu), 0x004BFD62);  // 004BFD5C call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004BFD62 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x20u;  // 004BFD67 add esp, 0x20
    if (c.eax != 0) {  // 004BFD6C jz 0x004BFD73
        c.eax = c.eax + 0x4u;  // 004BFD6E add eax, 0x04
        goto loc_004BFD75;  // 004BFD71 jmp 0x004BFD75
    }
    c.eax = 0u;  // 004BFD73 xor eax, eax
loc_004BFD75:
    c.ecx = R32(c.eax);  // 004BFD75 mov ecx, [eax]
    Push(c, 0xAD36D16Du);  // 004BFD77 push 0xAD36D16D
    Push(c, c.ecx);  // 004BFD7C push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFD83);  // 004BFD7D call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFD83 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004BFD89 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004BFD8F push eax
    CallAt(c, R32(0x922214u), 0x004BFD96);  // 004BFD90 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BFD96 add esp, 0x0C
    if (c.eax == 0) goto loc_004BFE24;  // 004BFD9B jz 0x004BFE24
    c.ecx = R32(0x921D6Cu);  // 004BFDA1 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x858u);  // 004BFDA7 mov eax, [ecx+0x858]
    Push(c, c.eax);  // 004BFDAD push eax
    CallAt(c, R32(0x922210u), 0x004BFDB4);  // 004BFDAE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BFDB4 add esp, 0x04
    if (c.eax == 0) goto loc_004BFE24;  // 004BFDB9 jz 0x004BFE24
    c.esi = R32(0x921D6Cu);  // 004BFDBB mov esi, [0x00921D6C]
    c.edx = c.esp + 0x14u;  // 004BFDC1 lea edx, [esp+0x14]
    Push(c, 0x7FDFA0u);  // 004BFDC5 push 0x7FDFA0
    Push(c, c.edx);  // 004BFDCA push edx
    c.esi = c.esi + 0x858u;  // 004BFDCB add esi, 0x858
    CallAt(c, 0x0011D890, 0x004BFDD6);  // 004BFDD1 call 0x0011D890
    c.eax = R32(c.eax);  // 004BFDD6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004BFDD8 mov ecx, [esi]
    Push(c, c.eax);  // 004BFDDA push eax
    Push(c, c.ecx);  // 004BFDDB push ecx
    CallAt(c, R32(0x9221A4u), 0x004BFDE2);  // 004BFDDC call [0x009221A4]
    c.edx = R32(0x921D6Cu);  // 004BFDE2 mov edx, [0x00921D6C]
    c.esi = R32(c.edx + 0x858u);  // 004BFDE8 mov esi, [edx+0x858]
    Push(c, 0xCu);  // 004BFDEE push 0x0C
    CallAt(c, R32(0x922928u), 0x004BFDF6);  // 004BFDF0 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004BFDF6 add esp, 0x14
    if (c.eax != 0) {  // 004BFDFB jz 0x004BFE0F
        W32(c.eax, 0x7F5BA0u);  // 004BFDFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004BFE03 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004BFE0A mov [eax+0x08], esi
        goto loc_004BFE11;  // 004BFE0D jmp 0x004BFE11
    }
    c.eax = 0u;  // 004BFE0F xor eax, eax
loc_004BFE11:
    Push(c, 0x0u);  // 004BFE11 push 0x00
    Push(c, c.eax);  // 004BFE13 push eax
    Push(c, c.esi);  // 004BFE14 push esi
    Push(c, 0x0u);  // 004BFE15 push 0x00
    Push(c, 0x0u);  // 004BFE17 push 0x00
    Push(c, 0x0u);  // 004BFE19 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BFE21);  // 004BFE1B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004BFE21 add esp, 0x18
loc_004BFE24:
    c.ecx = R32(c.esp + 0x18u);  // 004BFE24 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BFE28 pop edi
    c.esi = Pop(c);  // 004BFE29 pop esi
    c.ebp = Pop(c);  // 004BFE2A pop ebp
    W32(c.fs_base, c.ecx);  // 004BFE2B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004BFE32 add esp, 0x18
    return Ret(c);  // 004BFE35 ret
}

// BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_DynArray_Resize (004C0DA0): calls BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C0DA0 push 0xFFFFFFFF
    Push(c, 0x34403Fu);  // 004C0DA2 push 0x34403F
    c.eax = R32(c.fs_base);  // 004C0DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C0DAD push eax
    W32(c.fs_base, c.esp);  // 004C0DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004C0DB5 sub esp, 0x24
    Push(c, c.ebx);  // 004C0DB8 push ebx
    Push(c, c.ebp);  // 004C0DB9 push ebp
    Push(c, c.esi);  // 004C0DBA push esi
    Push(c, c.edi);  // 004C0DBB push edi
    c.edi = R32(c.esp + 0x44u);  // 004C0DBC mov edi, [esp+0x44]
    c.ebx = 0u;  // 004C0DC0 xor ebx, ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 004C0DC2 mov [esp+0x3C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C0DC6 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C0DCA mov [esp+0x14], ebx
    c.esi = 0xCE270885u;  // 004C0DCE mov esi, 0xCE270885
loc_004C0DD3:
    c.eax = c.esp + 0x14u;  // 004C0DD3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C0DD7 push eax
    c.ecx = c.esp + 0x14u;  // 004C0DD8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C0DDC push ecx
    Push(c, c.esi);  // 004C0DDD push esi
    Push(c, c.ecx);  // 004C0DDE push ecx
    c.eax = c.esp;  // 004C0DDF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C0DE1 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004C0DE5 mov [eax], edi
    CallAt(c, 0x0045CF40, 0x004C0DEC);  // 004C0DE7 call 0x0045CF40
    c.ecx = R32(c.esp + 0x20u);  // 004C0DEC mov ecx, [esp+0x20]
    c.eax = 0u;  // 004C0DF0 xor eax, eax
    c.esp = c.esp + 0x10u;  // 004C0DF2 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x384u)) ? 1u : 0u);  // 004C0DFB setl al
    if (c.eax != c.ebx) {  // 004C0E00 jz 0x004C0E08
        c.ecx = 0u;  // 004C0E02 xor ecx, ecx
        W32(c.esp + 0x10u, c.ecx);  // 004C0E04 mov [esp+0x10], ecx
    }
    c.eax = 0u;  // 004C0E08 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x384u)) ? 1u : 0u);  // 004C0E10 setl al
    if (c.eax != c.ebx) goto loc_004C0DD3;  // 004C0E15 jnz 0x004C0DD3
    c.edx = R32(c.esp + 0x50u);  // 004C0E17 mov edx, [esp+0x50]
    c.ebp = R32(c.esp + 0x48u);  // 004C0E1B mov ebp, [esp+0x48]
    c.eax = 0u;  // 004C0E1F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C0E23 setnle al
    if (c.eax == c.ebx) goto loc_004C0F75;  // 004C0E28 jz 0x004C0F75
    c.esi = 0x1u;  // 004C0E2E mov esi, 0x01
loc_004C0E33:
    c.ecx = R32(c.esp + 0x50u);  // 004C0E33 mov ecx, [esp+0x50]
    c.eax = c.esi - 0x1u;  // 004C0E37 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C0E3C jb 0x004C0E50
        c.edx = c.esi + 0x3u;  // 004C0E3E lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C0E41 push edx
        Push(c, c.esi);  // 004C0E42 push esi
        c.ecx = c.esp + 0x50u;  // 004C0E43 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004C0E4C);  // 004C0E47 call 0x00015A90
        c.ebp = R32(c.esp + 0x48u);  // 004C0E4C mov ebp, [esp+0x48]
    }
    c.edi = c.ebx + c.ebp * 1;  // 004C0E50 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 004C0E53 mov eax, edi
    c.eax = R32(c.eax);  // 004C0E55 mov eax, [eax]
    Push(c, c.eax);  // 004C0E57 push eax
    CallAt(c, R32(0x922214u), 0x004C0E5E);  // 004C0E58 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0E5E add esp, 0x04
    if (c.eax == 0) goto loc_004C0F59;  // 004C0E63 jz 0x004C0F59
    c.ecx = R32(c.esp + 0x50u);  // 004C0E69 mov ecx, [esp+0x50]
    c.eax = c.esi - 0x1u;  // 004C0E6D lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C0E72 jb 0x004C0E89
        c.ecx = c.esi + 0x3u;  // 004C0E74 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004C0E77 push ecx
        Push(c, c.esi);  // 004C0E78 push esi
        c.ecx = c.esp + 0x50u;  // 004C0E79 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004C0E82);  // 004C0E7D call 0x00015A90
        c.ebp = R32(c.esp + 0x48u);  // 004C0E82 mov ebp, [esp+0x48]
        c.edi = c.ebx + c.ebp * 1;  // 004C0E86 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 004C0E89 mov eax, edi
    c.eax = R32(c.eax);  // 004C0E8B mov eax, [eax]
    Push(c, c.eax);  // 004C0E8D push eax
    CallAt(c, R32(0x922210u), 0x004C0E94);  // 004C0E8E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C0E94 add esp, 0x04
    if (c.eax == 0) goto loc_004C0F59;  // 004C0E99 jz 0x004C0F59
    c.ecx = R32(c.esp + 0x50u);  // 004C0E9F mov ecx, [esp+0x50]
    c.eax = c.esi - 0x1u;  // 004C0EA3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C0EA8 jb 0x004C0EBF
        c.edx = c.esi + 0x3u;  // 004C0EAA lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C0EAD push edx
        Push(c, c.esi);  // 004C0EAE push esi
        c.ecx = c.esp + 0x50u;  // 004C0EAF lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004C0EB8);  // 004C0EB3 call 0x00015A90
        c.ebp = R32(c.esp + 0x48u);  // 004C0EB8 mov ebp, [esp+0x48]
        c.edi = c.ebx + c.ebp * 1;  // 004C0EBC lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 004C0EBF mov eax, edi
    c.eax = R32(c.eax);  // 004C0EC1 mov eax, [eax]
    Push(c, c.eax);  // 004C0EC3 push eax
    c.ecx = c.esp + 0x2Cu;  // 004C0EC4 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C0EC8 push ecx
    CallAt(c, R32(0x922B20u), 0x004C0ECF);  // 004C0EC9 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C0ECF mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004C0ED1 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C0ED5 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004C0ED8 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C0EDC mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x58u);  // 004C0EDF mov ecx, [esp+0x58]
    c.eax = c.esi - 0x1u;  // 004C0EE3 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 004C0EE6 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x24u, c.edx);  // 004C0EEB mov [esp+0x24], edx
    if (ua >= ub) {  // 004C0EEF jb 0x004C0F06
        c.eax = c.esi + 0x3u;  // 004C0EF1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C0EF4 push eax
        Push(c, c.esi);  // 004C0EF5 push esi
        c.ecx = c.esp + 0x50u;  // 004C0EF6 lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004C0EFF);  // 004C0EFA call 0x00015A90
        c.ebp = R32(c.esp + 0x48u);  // 004C0EFF mov ebp, [esp+0x48]
        c.edi = c.ebx + c.ebp * 1;  // 004C0F03 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 004C0F06 mov eax, edi
    c.ecx = R32(c.eax);  // 004C0F08 mov ecx, [eax]
    Push(c, c.ecx);  // 004C0F0A push ecx
    CallAt(c, R32(0x922B90u), 0x004C0F11);  // 004C0F0B call [0x00922B90]
    c.ecx = R32(c.esp + 0x54u);  // 004C0F11 mov ecx, [esp+0x54]
    c.eax = c.eax + 0x32u;  // 004C0F15 add eax, 0x32
    W32(c.esp + 0x18u, c.eax);  // 004C0F18 mov [esp+0x18], eax
    c.eax = c.esi - 0x1u;  // 004C0F1C lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 004C0F1F add esp, 0x04
    if (c.eax >= c.ecx) {  // 004C0F24 jb 0x004C0F3B
        c.edx = c.esi + 0x3u;  // 004C0F26 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C0F29 push edx
        Push(c, c.esi);  // 004C0F2A push esi
        c.ecx = c.esp + 0x50u;  // 004C0F2B lea ecx, [esp+0x50]
        CallAt(c, 0x00015A90, 0x004C0F34);  // 004C0F2F call 0x00015A90
        c.ebp = R32(c.esp + 0x48u);  // 004C0F34 mov ebp, [esp+0x48]
        c.edi = c.ebx + c.ebp * 1;  // 004C0F38 lea edi, [ebx+ebp*1]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004C0F3B fild [esp+0x14]
    c.edi = R32(c.edi);  // 004C0F3F mov edi, [edi]
    c.eax = c.esp + 0x1Cu;  // 004C0F41 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C0F45 push eax
    FstpF(c, c.esp + 0x18u);  // 004C0F46 fstp [esp+0x18]
    c.ecx = R32(c.esp + 0x18u);  // 004C0F4A mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C0F4E push ecx
    Push(c, c.edi);  // 004C0F4F push edi
    CallAt(c, R32(0x922558u), 0x004C0F56);  // 004C0F50 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004C0F56 add esp, 0x0C
loc_004C0F59:
    c.edi = R32(c.esp + 0x50u);  // 004C0F59 mov edi, [esp+0x50]
    c.esi = c.esi + 1u;  // 004C0F5D inc esi
    c.eax = 0u;  // 004C0F5E xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 004C0F60 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 004C0F63 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 004C0F68 setl al
    if (c.eax != 0) goto loc_004C0E33;  // 004C0F6D jnz 0x004C0E33
    c.ebx = 0u;  // 004C0F73 xor ebx, ebx
loc_004C0F75:
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004C0F77 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 004C0F7F jz 0x004C0F8A
        Push(c, c.ebp);  // 004C0F81 push ebp
        CallAt(c, 0x002F5E10, 0x004C0F87);  // 004C0F82 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C0F87 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 004C0F8A mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004C0F8E pop edi
    c.esi = Pop(c);  // 004C0F8F pop esi
    c.ebp = Pop(c);  // 004C0F90 pop ebp
    W32(c.fs_base, c.ecx);  // 004C0F91 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C0F98 pop ebx
    c.esp = c.esp + 0x30u;  // 004C0F99 add esp, 0x30
    return Ret(c);  // 004C0F9C ret
}

// BroLvl_tunisia_EndOn_Objective_ToggleRing (004C0FA0): calls the script interface's Scr_EndOn, the script interface's Objective_ToggleRing, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, the script interface's Objective_ToggleRing, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait
void BroLvl_tunisia_EndOn_Objective_ToggleRing(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D6Cu);  // 004C0FA0 mov eax, [0x00921D6C]
    c.esp = c.esp - 0x18u;  // 004C0FA5 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 004C0FAA push esi
    Push(c, c.edi);  // 004C0FAB push edi
    if (ua != 0) {  // 004C0FAC jz 0x004C0FB3
        c.eax = c.eax + 0x4u;  // 004C0FAE add eax, 0x04
        goto loc_004C0FB5;  // 004C0FB1 jmp 0x004C0FB5
    }
    c.eax = 0u;  // 004C0FB3 xor eax, eax
loc_004C0FB5:
    c.eax = R32(c.eax);  // 004C0FB5 mov eax, [eax]
    Push(c, 0x4BEBE305u);  // 004C0FB7 push 0x4BEBE305
    Push(c, c.eax);  // 004C0FBC push eax
    CallAt(c, R32(0x922188u), 0x004C0FC3);  // 004C0FBD call [0x00922188]
    c.edi = 0x1u;  // 004C0FC3 mov edi, 0x01
    Push(c, c.edi);  // 004C0FC8 push edi
    CallAt(c, R32(0x9222D4u), 0x004C0FCF);  // 004C0FC9 call [0x009222D4]
    c.esp = c.esp + 0xCu;  // 004C0FCF add esp, 0x0C
loc_004C0FD2:
    c.esi = R32(0x921D6Cu);  // 004C0FD2 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C0FD8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C0FDE add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004C0FE6 jnbe 0x004C0FF2
        Push(c, 0x4u);  // 004C0FE8 push 0x04
        Push(c, c.edi);  // 004C0FEA push edi
        c.ecx = c.esi;  // 004C0FEB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C0FF2);  // 004C0FED call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C0FF2 mov esi, [esi]
    c.eax = R32(c.esi);  // 004C0FF4 mov eax, [esi]
    Push(c, c.eax);  // 004C0FF6 push eax
    CallAt(c, R32(0x922214u), 0x004C0FFD);  // 004C0FF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0FFD add esp, 0x04
    if (c.eax == 0) goto loc_004C109C;  // 004C1002 jz 0x004C109C
    c.esi = R32(0x921D6Cu);  // 004C1008 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C100E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C1014 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004C101C jnbe 0x004C1028
        Push(c, 0x4u);  // 004C101E push 0x04
        Push(c, c.edi);  // 004C1020 push edi
        c.ecx = c.esi;  // 004C1021 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C1028);  // 004C1023 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C1028 mov esi, [esi]
    c.esi = R32(c.esi);  // 004C102A mov esi, [esi]
    Push(c, c.esi);  // 004C102C push esi
    CallAt(c, R32(0x922210u), 0x004C1033);  // 004C102D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C1033 add esp, 0x04
    if (c.eax == 0) goto loc_004C109C;  // 004C1038 jz 0x004C109C
    c.esi = R32(0x921D6Cu);  // 004C103A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C1040 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C1046 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004C104E jnbe 0x004C105A
        Push(c, 0x4u);  // 004C1050 push 0x04
        Push(c, c.edi);  // 004C1052 push edi
        c.ecx = c.esi;  // 004C1053 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C105A);  // 004C1055 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C105A mov esi, [esi]
    c.ecx = R32(c.esi);  // 004C105C mov ecx, [esi]
    Push(c, c.ecx);  // 004C105E push ecx
    c.edx = c.esp + 0x18u;  // 004C105F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C1063 push edx
    CallAt(c, R32(0x922B20u), 0x004C106A);  // 004C1064 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C106A mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 004C106C mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C1070 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 004C1073 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 004C1077 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 004C107B mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C107E push ecx
    Push(c, c.edi);  // 004C107F push edi
    W32(c.esp + 0x20u, c.eax);  // 004C1080 mov [esp+0x20], eax
    CallAt(c, R32(0x9222CCu), 0x004C108A);  // 004C1084 call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C108A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C1094);  // 004C108F call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004C1094 add esp, 0x14
    goto loc_004C0FD2;  // 004C1097 jmp 0x004C0FD2
loc_004C109C:
    Push(c, c.edi);  // 004C109C push edi
    CallAt(c, R32(0x9222D4u), 0x004C10A3);  // 004C109D call [0x009222D4]
    c.esp = c.esp + 0x4u;  // 004C10A3 add esp, 0x04
    goto loc_004C10B0;  // 004C10A6 jmp 0x004C10B0
loc_004C10B0:
    c.esi = R32(0x921D6Cu);  // 004C10B0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C10B6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C10BC add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C10C4 jnbe 0x004C10D1
        Push(c, 0x5u);  // 004C10C6 push 0x05
        Push(c, 0x2u);  // 004C10C8 push 0x02
        c.ecx = c.esi;  // 004C10CA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C10D1);  // 004C10CC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C10D1 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C10D3 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C10D6 add eax, 0x04
    Push(c, c.edx);  // 004C10D9 push edx
    CallAt(c, R32(0x922214u), 0x004C10E0);  // 004C10DA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C10E0 add esp, 0x04
    if (c.eax == 0) goto loc_004C1187;  // 004C10E5 jz 0x004C1187
    c.esi = R32(0x921D6Cu);  // 004C10EB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C10F1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C10F7 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C10FF jnbe 0x004C110C
        Push(c, 0x5u);  // 004C1101 push 0x05
        Push(c, 0x2u);  // 004C1103 push 0x02
        c.ecx = c.esi;  // 004C1105 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C110C);  // 004C1107 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C110C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C110E add eax, 0x04
    c.eax = R32(c.eax);  // 004C1111 mov eax, [eax]
    Push(c, c.eax);  // 004C1113 push eax
    CallAt(c, R32(0x922210u), 0x004C111A);  // 004C1114 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C111A add esp, 0x04
    if (c.eax == 0) goto loc_004C1187;  // 004C111F jz 0x004C1187
    c.esi = R32(0x921D6Cu);  // 004C1121 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C1127 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C112D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004C1135 jnbe 0x004C1142
        Push(c, 0x5u);  // 004C1137 push 0x05
        Push(c, 0x2u);  // 004C1139 push 0x02
        c.ecx = c.esi;  // 004C113B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C1142);  // 004C113D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C1142 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C1144 add eax, 0x04
    c.eax = R32(c.eax);  // 004C1147 mov eax, [eax]
    Push(c, c.eax);  // 004C1149 push eax
    c.ecx = c.esp + 0x18u;  // 004C114A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C114E push ecx
    CallAt(c, R32(0x922B20u), 0x004C1155);  // 004C114F call [0x00922B20]
    c.edx = R32(c.eax);  // 004C1155 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004C1157 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C115B mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004C115E mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C1162 mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 004C1165 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C1169 push eax
    Push(c, c.edi);  // 004C116A push edi
    W32(c.esp + 0x20u, c.edx);  // 004C116B mov [esp+0x20], edx
    CallAt(c, R32(0x9222CCu), 0x004C1175);  // 004C116F call [0x009222CC]
    Push(c, 0x3F000000u);  // 004C1175 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C117F);  // 004C117A call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004C117F add esp, 0x14
    goto loc_004C10B0;  // 004C1182 jmp 0x004C10B0
loc_004C1187:
    c.edi = Pop(c);  // 004C1187 pop edi
    c.esi = Pop(c);  // 004C1188 pop esi
    c.esp = c.esp + 0x18u;  // 004C1189 add esp, 0x18
    return Ret(c);  // 004C118C ret
}

// BroLvl_tunisia_Event8CarDeath (004C4B50): calls the script interface's GScr_GetEntArray ("event8_car"), Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("vehicle_explode"), the script interface's GScr_PlaySound, the script interface's GScr_SetModel ("p_sta_v_desert_kubelwagen_d1"), Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_Event8CarDeath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C4B50 push 0xFFFFFFFF
    Push(c, 0x34457Du);  // 004C4B52 push 0x34457D
    c.eax = R32(c.fs_base);  // 004C4B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C4B5D push eax
    W32(c.fs_base, c.esp);  // 004C4B5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C4B65 push ecx
    Push(c, c.ebx);  // 004C4B66 push ebx
    Push(c, c.esi);  // 004C4B67 push esi
    Push(c, c.edi);  // 004C4B68 push edi
    c.ebx = 0u;  // 004C4B69 xor ebx, ebx
    Push(c, 0x7FD334u);  // 004C4B6B push 0x7FD334
    c.ecx = c.esp + 0x10u;  // 004C4B70 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004C4B74 mov [esp+0x1C], ebx
    CallAt(c, 0x0011EB50, 0x004C4B7D);  // 004C4B78 call 0x0011EB50
    Push(c, c.ebx);  // 004C4B7D push ebx
    Push(c, c.ebx);  // 004C4B7E push ebx
    Push(c, c.ebx);  // 004C4B7F push ebx
    c.eax = c.esp + 0x18u;  // 004C4B80 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004C4B84 push 0xD786B4C
    Push(c, c.eax);  // 004C4B89 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004C4B8A mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C4B95);  // 004C4B8F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C4B95 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4B98 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004C4B9C mov edi, eax
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4B9E mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4BA7);  // 004C4BA2 call 0x0011D640
    Push(c, 0x40A00000u);  // 004C4BA7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004C4BB1);  // 004C4BAC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4BB1 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4BB4 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4BB9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4BC2);  // 004C4BBD call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x8u;
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 004C4BC7 mov byte ptr [esp+0x18], 0x02
    if (ua <= ub) {  // 004C4BCC jnbe 0x004C4BDB
        Push(c, 0xCu);  // 004C4BCE push 0x0C
        Push(c, 0x9u);  // 004C4BD0 push 0x09
        c.ecx = c.esp + 0x2Cu;  // 004C4BD2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4BDB);  // 004C4BD6 call 0x00015A90
    }
    c.esi = R32(c.esp + 0x24u);  // 004C4BDB mov esi, [esp+0x24]
    c.eax = R32(c.esi + 0x20u);  // 004C4BDF mov eax, [esi+0x20]
    Push(c, c.ebx);  // 004C4BE2 push ebx
    Push(c, c.ebx);  // 004C4BE3 push ebx
    Push(c, c.ebx);  // 004C4BE4 push ebx
    c.ecx = c.esp + 0x18u;  // 004C4BE5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C4BE9 push ecx
    Push(c, c.eax);  // 004C4BEA push eax
    CallAt(c, R32(0x9221DCu), 0x004C4BF1);  // 004C4BEB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4BF1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4BF4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4BF8 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4C01);  // 004C4BFC call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4C01 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4C0B);  // 004C4C06 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4C0B add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4C0E push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4C13 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4C1C);  // 004C4C17 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x9u;
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 004C4C21 mov byte ptr [esp+0x18], 0x03
    if (ua <= ub) {  // 004C4C26 jnbe 0x004C4C39
        Push(c, 0xDu);  // 004C4C28 push 0x0D
        Push(c, 0xAu);  // 004C4C2A push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 004C4C2C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4C35);  // 004C4C30 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4C35 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x24u);  // 004C4C39 mov eax, [esi+0x24]
    Push(c, c.ebx);  // 004C4C3C push ebx
    Push(c, c.ebx);  // 004C4C3D push ebx
    Push(c, c.ebx);  // 004C4C3E push ebx
    c.edx = c.esp + 0x18u;  // 004C4C3F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C4C43 push edx
    Push(c, c.eax);  // 004C4C44 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4C4B);  // 004C4C45 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4C4B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4C4E lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4C52 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4C5B);  // 004C4C56 call 0x0011D640
    Push(c, 0x3E99999Au);  // 004C4C5B push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C4C65);  // 004C4C60 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4C65 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4C68 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C4C6D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4C76);  // 004C4C71 call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0xAu;
    W8(c.esp + 0x18u, uint8_t(0x4u));  // 004C4C7B mov byte ptr [esp+0x18], 0x04
    if (ua <= ub) {  // 004C4C80 jnbe 0x004C4C93
        Push(c, 0xEu);  // 004C4C82 push 0x0E
        Push(c, 0xBu);  // 004C4C84 push 0x0B
        c.ecx = c.esp + 0x2Cu;  // 004C4C86 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4C8F);  // 004C4C8A call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4C8F mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x28u);  // 004C4C93 mov eax, [esi+0x28]
    Push(c, c.ebx);  // 004C4C96 push ebx
    Push(c, c.ebx);  // 004C4C97 push ebx
    Push(c, c.ebx);  // 004C4C98 push ebx
    c.ecx = c.esp + 0x18u;  // 004C4C99 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C4C9D push ecx
    Push(c, c.eax);  // 004C4C9E push eax
    CallAt(c, R32(0x9221DCu), 0x004C4CA5);  // 004C4C9F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4CA5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4CA8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4CAC mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4CB5);  // 004C4CB0 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4CB5 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4CBF);  // 004C4CBA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4CBF add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C4CC2 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 004C4CC7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4CD0);  // 004C4CCB call 0x0011EB50
    ua = R32(c.esp + 0x2Cu); ub = 0x9u;
    W8(c.esp + 0x18u, uint8_t(0x5u));  // 004C4CD5 mov byte ptr [esp+0x18], 0x05
    if (ua <= ub) {  // 004C4CDA jnbe 0x004C4CED
        Push(c, 0xDu);  // 004C4CDC push 0x0D
        Push(c, 0xAu);  // 004C4CDE push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 004C4CE0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C4CE9);  // 004C4CE4 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 004C4CE9 mov esi, [esp+0x24]
    }
    c.eax = R32(c.esi + 0x24u);  // 004C4CED mov eax, [esi+0x24]
    Push(c, c.ebx);  // 004C4CF0 push ebx
    Push(c, c.ebx);  // 004C4CF1 push ebx
    Push(c, c.ebx);  // 004C4CF2 push ebx
    c.edx = c.esp + 0x18u;  // 004C4CF3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C4CF7 push edx
    Push(c, c.eax);  // 004C4CF8 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4CFF);  // 004C4CF9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4CFF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C4D02 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4D06 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4D0F);  // 004C4D0A call 0x0011D640
    Push(c, 0x7FD314u);  // 004C4D0F push 0x7FD314
    c.ecx = c.esp + 0x10u;  // 004C4D14 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C4D1D);  // 004C4D18 call 0x0011EB50
    Push(c, c.ebx);  // 004C4D1D push ebx
    c.eax = c.esp + 0x10u;  // 004C4D1E lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C4D22 push eax
    Push(c, c.edi);  // 004C4D23 push edi
    W8(c.esp + 0x24u, uint8_t(0x6u));  // 004C4D24 mov byte ptr [esp+0x24], 0x06
    CallAt(c, R32(0x922548u), 0x004C4D2F);  // 004C4D29 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004C4D2F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004C4D32 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 004C4D36 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x004C4D3F);  // 004C4D3A call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C4D41 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != ub) {  // 004C4D49 jz 0x004C4D54
        Push(c, c.esi);  // 004C4D4B push esi
        CallAt(c, 0x002F5E10, 0x004C4D51);  // 004C4D4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C4D51 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C4D54 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C4D58 pop edi
    c.esi = Pop(c);  // 004C4D59 pop esi
    c.ebx = Pop(c);  // 004C4D5A pop ebx
    W32(c.fs_base, c.ecx);  // 004C4D5B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004C4D62 add esp, 0x10
    return Ret(c);  // 004C4D65 ret
}

// BroLvl_tunisia_Event7Flak3 (004C9250): calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, Scr_Wait, the script interface's GScr_GetEntArray ("event7_flak3"), the script interface's GScr_IsAlive, Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_tunisia_Event7Flak3(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004C9250 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004C9256 push 0xFFFFFFFF
    Push(c, 0x3449B3u);  // 004C9258 push 0x3449B3
    Push(c, c.eax);  // 004C925D push eax
    W32(c.fs_base, c.esp);  // 004C925E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C9265 sub esp, 0x08
    Push(c, c.ebx);  // 004C9268 push ebx
    Push(c, c.ebp);  // 004C9269 push ebp
    Push(c, c.esi);  // 004C926A push esi
    Push(c, c.edi);  // 004C926B push edi
    c.esp = c.esp;  // 004C926C lea esp, [esp]
loc_004C9270:
    c.eax = R32(0x921D6Cu);  // 004C9270 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C9275 sub esp, 0x0C
    c.ecx = c.esp;  // 004C9278 mov ecx, esp
    c.eax = c.eax + 0x8DCu;  // 004C927A add eax, 0x8DC
    c.ebx = 0u;  // 004C927F xor ebx, ebx
    W32(c.esp + 0x1Cu, c.esp);  // 004C9281 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004C9285 push eax
    W32(c.ecx, c.ebx);  // 004C9286 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004C9288 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004C928B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C9293);  // 004C928E call 0x0045C270
    c.eax = c.esp + 0x20u;  // 004C9293 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C9297 push eax
    CallAt(c, 0x004C6750, 0x004C929D);  // 004C9298 call 0x004C6750
    c.eax = R32(c.eax);  // 004C929D mov eax, [eax]
    c.ecx = 0u;  // 004C929F xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004C92A1 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004C92A6 setnle cl
    c.eax = c.ecx;  // 004C92A9 mov eax, ecx
    if (c.eax != c.ebx) {  // 004C92AD jz 0x004C92BE
        Push(c, 0x3F800000u);  // 004C92AF push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004C92B9);  // 004C92B4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004C92B9 add esp, 0x04
        goto loc_004C9270;  // 004C92BC jmp 0x004C9270
    }
    c.edx = R32(0x921D6Cu);  // 004C92BE mov edx, [0x00921D6C]
    c.edi = 0x1u;  // 004C92C4 mov edi, 0x01
    Push(c, 0x7FE660u);  // 004C92C9 push 0x7FE660
    c.ecx = c.esp + 0x14u;  // 004C92CE lea ecx, [esp+0x14]
    W32(c.edx + 0x8F8u, c.edi);  // 004C92D2 mov [edx+0x8F8], edi
    CallAt(c, 0x0011EB50, 0x004C92DD);  // 004C92D8 call 0x0011EB50
    Push(c, c.ebx);  // 004C92DD push ebx
    Push(c, c.ebx);  // 004C92DE push ebx
    Push(c, c.ebx);  // 004C92DF push ebx
    c.eax = c.esp + 0x1Cu;  // 004C92E0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C92E4 push 0xD786B4C
    Push(c, c.eax);  // 004C92E9 push eax
    W32(c.esp + 0x34u, c.ebx);  // 004C92EA mov [esp+0x34], ebx
    CallAt(c, R32(0x9221C4u), 0x004C92F4);  // 004C92EE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C92F4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C92F7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C92FB mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C92FD mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C930A);  // 004C9305 call 0x0011D640
    Push(c, c.esi);  // 004C930A push esi
    CallAt(c, R32(0x922214u), 0x004C9311);  // 004C930B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C9311 add esp, 0x04
    if (c.eax == 0) goto loc_004C933E;  // 004C9316 jz 0x004C933E
loc_004C9318:
    Push(c, c.esi);  // 004C9318 push esi
    CallAt(c, R32(0x922210u), 0x004C931F);  // 004C9319 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C931F add esp, 0x04
    if (c.eax == 0) goto loc_004C933E;  // 004C9324 jz 0x004C933E
    Push(c, 0x3F800000u);  // 004C9326 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C9330);  // 004C932B call 0x0011E4F0
    Push(c, c.esi);  // 004C9330 push esi
    CallAt(c, R32(0x922214u), 0x004C9337);  // 004C9331 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004C9337 add esp, 0x08
    if (c.eax != 0) goto loc_004C9318;  // 004C933C jnz 0x004C9318
loc_004C933E:
    c.eax = R32(0x921D6Cu);  // 004C933E mov eax, [0x00921D6C]
    if (int32_t(R32(c.eax + 0x914u)) <= int32_t(c.ebx)) goto loc_004C947C;  // 004C9349 jle 0x004C947C
loc_004C9350:
    c.esi = c.eax + 0x90Cu;  // 004C9350 lea esi, [eax+0x90C]
    c.eax = R32(c.esi + 0x8u);  // 004C9356 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 004C9359 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 004C935E jb 0x004C936C
        c.ecx = c.edi + 0x3u;  // 004C9360 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004C9363 push ecx
        Push(c, c.edi);  // 004C9364 push edi
        c.ecx = c.esi;  // 004C9365 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C936C);  // 004C9367 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C936C mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004C936E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004C9371 add eax, ebx
    Push(c, c.edx);  // 004C9373 push edx
    CallAt(c, R32(0x922214u), 0x004C937A);  // 004C9374 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C937A add esp, 0x04
    if (c.eax == 0) goto loc_004C9462;  // 004C937F jz 0x004C9462
    c.esi = R32(0x921D6Cu);  // 004C9385 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C938B mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C9391 add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004C9399 jb 0x004C93A7
        c.eax = c.edi + 0x3u;  // 004C939B lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C939E push eax
        Push(c, c.edi);  // 004C939F push edi
        c.ecx = c.esi;  // 004C93A0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C93A7);  // 004C93A2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C93A7 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 004C93A9 add eax, ebx
    c.eax = R32(c.eax);  // 004C93AB mov eax, [eax]
    Push(c, c.eax);  // 004C93AD push eax
    CallAt(c, R32(0x922210u), 0x004C93B4);  // 004C93AE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C93B4 add esp, 0x04
    if (c.eax == 0) goto loc_004C9462;  // 004C93B9 jz 0x004C9462
    c.esi = R32(0x921D6Cu);  // 004C93BF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C93C5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C93CB add esi, 0x90C
    if (c.ebp >= c.eax) {  // 004C93D3 jb 0x004C93E1
        c.ecx = c.edi + 0x3u;  // 004C93D5 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004C93D8 push ecx
        Push(c, c.edi);  // 004C93D9 push edi
        c.ecx = c.esi;  // 004C93DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C93E1);  // 004C93DC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C93E1 mov esi, [esi]
    c.edx = c.esp + 0x14u;  // 004C93E3 lea edx, [esp+0x14]
    Push(c, 0x7FDFA0u);  // 004C93E7 push 0x7FDFA0
    Push(c, c.edx);  // 004C93EC push edx
    c.esi = c.esi + c.ebx;  // 004C93ED add esi, ebx
    CallAt(c, 0x0011D890, 0x004C93F4);  // 004C93EF call 0x0011D890
    c.eax = R32(c.eax);  // 004C93F4 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004C93F6 mov ecx, [esi]
    Push(c, c.eax);  // 004C93F8 push eax
    Push(c, c.ecx);  // 004C93F9 push ecx
    CallAt(c, R32(0x9221A4u), 0x004C9400);  // 004C93FA call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004C9400 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C9406 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C940C add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004C9412 add esp, 0x10
    if (c.ebp >= c.eax) {  // 004C9417 jb 0x004C9425
        c.edx = c.edi + 0x3u;  // 004C9419 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C941C push edx
        Push(c, c.edi);  // 004C941D push edi
        c.ecx = c.esi;  // 004C941E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9425);  // 004C9420 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C9425 mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 004C9427 mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004C942A add eax, ebx
    Push(c, 0xCu);  // 004C942C push 0x0C
    CallAt(c, R32(0x922928u), 0x004C9434);  // 004C942E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C9434 add esp, 0x04
    if (c.eax != 0) {  // 004C9439 jz 0x004C944D
        W32(c.eax, 0x7F5BA0u);  // 004C943B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004C9441 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004C9448 mov [eax+0x08], esi
        goto loc_004C944F;  // 004C944B jmp 0x004C944F
    }
    c.eax = 0u;  // 004C944D xor eax, eax
loc_004C944F:
    Push(c, 0x0u);  // 004C944F push 0x00
    Push(c, c.eax);  // 004C9451 push eax
    Push(c, c.esi);  // 004C9452 push esi
    Push(c, 0x0u);  // 004C9453 push 0x00
    Push(c, 0x0u);  // 004C9455 push 0x00
    Push(c, 0x0u);  // 004C9457 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C945F);  // 004C9459 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C945F add esp, 0x18
loc_004C9462:
    c.eax = R32(0x921D6Cu);  // 004C9462 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004C9467 mov edx, [eax+0x914]
    c.edi = c.edi + 1u;  // 004C946D inc edi
    c.ecx = c.edi - 0x1u;  // 004C946E lea ecx, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004C9471 add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004C9350;  // 004C9476 jl 0x004C9350
loc_004C947C:
    c.ecx = R32(c.esp + 0x18u);  // 004C947C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004C9480 pop edi
    c.esi = Pop(c);  // 004C9481 pop esi
    c.ebp = Pop(c);  // 004C9482 pop ebp
    W32(c.fs_base, c.ecx);  // 004C9483 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C948A pop ebx
    c.esp = c.esp + 0x14u;  // 004C948B add esp, 0x14
    return Ret(c);  // 004C948E ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive (004CC616): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait, a tail jump to 0x4CC5F0
void BroLvl_tunisia_DynArray_Resize_IsAlive(X86Context& c) {
    goto loc_004CC616;
loc_004CC5F0:
    c.edi = R32(0x921D6Cu);  // 004CC5F0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC5F6 mov eax, [edi+0x854]
    c.ecx = 0u;  // 004CC5FC xor ecx, ecx
    c.ebx = 0u;  // 004CC5FE xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CC602 setnle cl
    c.eax = c.ecx;  // 004CC605 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CC74E;  // 004CC609 jz 0x004CC74E
    c.esi = 0x1u;  // 004CC60F mov esi, 0x01
    goto loc_004CC620;  // 004CC614 jmp 0x004CC620
loc_004CC616:
    c.esp = c.esp;  // 004CC616 lea esp, [esp]
    c.ecx = c.ecx;  // 004CC61D lea ecx, [ecx]
loc_004CC620:
    c.eax = R32(c.edi + 0x854u);  // 004CC620 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC626 add edi, 0x84C
    c.ebp = c.esi - 0x1u;  // 004CC62C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CC631 jb 0x004CC63F
        c.edx = c.esi + 0x3u;  // 004CC633 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC636 push edx
        Push(c, c.esi);  // 004CC637 push esi
        c.ecx = c.edi;  // 004CC638 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC63F);  // 004CC63A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC63F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC641 add eax, ebx
    c.eax = R32(c.eax);  // 004CC643 mov eax, [eax]
    Push(c, c.eax);  // 004CC645 push eax
    CallAt(c, R32(0x922214u), 0x004CC64C);  // 004CC646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CC64C add esp, 0x04
    if (c.eax == 0) goto loc_004CC722;  // 004CC651 jz 0x004CC722
    c.edi = R32(0x921D6Cu);  // 004CC657 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC65D mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC663 add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004CC66B jb 0x004CC679
        c.ecx = c.esi + 0x3u;  // 004CC66D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CC670 push ecx
        Push(c, c.esi);  // 004CC671 push esi
        c.ecx = c.edi;  // 004CC672 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC679);  // 004CC674 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC679 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC67B add eax, ebx
    c.eax = R32(c.eax);  // 004CC67D mov eax, [eax]
    Push(c, c.eax);  // 004CC67F push eax
    CallAt(c, R32(0x922210u), 0x004CC686);  // 004CC680 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CC686 add esp, 0x04
    if (c.eax == 0) goto loc_004CC722;  // 004CC68B jz 0x004CC722
    c.edi = R32(0x921D6Cu);  // 004CC691 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC697 mov eax, [edi+0x854]
    c.edi = c.edi + 0x84Cu;  // 004CC69D add edi, 0x84C
    if (c.ebp >= c.eax) {  // 004CC6A5 jb 0x004CC6B3
        c.edx = c.esi + 0x3u;  // 004CC6A7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC6AA push edx
        Push(c, c.esi);  // 004CC6AB push esi
        c.ecx = c.edi;  // 004CC6AC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC6B3);  // 004CC6AE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC6B3 mov eax, [edi]
    Push(c, c.ecx);  // 004CC6B5 push ecx
    c.eax = c.eax + c.ebx;  // 004CC6B6 add eax, ebx
    c.eax = R32(c.eax);  // 004CC6B8 mov eax, [eax]
    c.ecx = c.esp;  // 004CC6BA mov ecx, esp
    W32(c.ecx, c.eax);  // 004CC6BC mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CC6BE mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CC6C2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CC6C6 push ecx
    CallAt(c, 0x0011DB20, 0x004CC6CC);  // 004CC6C7 call 0x0011DB20
    c.edi = c.eax;  // 004CC6CC mov edi, eax
    c.ebp = 0u;  // 004CC6CE xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CC6D0 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CC6D5 jnz 0x004CC6DC
        c.edi = 0x922E94u;  // 004CC6D7 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC6DC push 0xB527D7F6
    c.ecx = c.edi;  // 004CC6E1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CC6E8);  // 004CC6E3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CC6EA jnz 0x004CC715
        W32(c.esp + 0x1Cu, c.ebp);  // 004CC6EC mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CC6F0 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CC6F4 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CC6F8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CC6FC push edx
        Push(c, 0xB527D7F6u);  // 004CC6FD push 0xB527D7F6
        c.ecx = c.edi;  // 004CC702 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CC704 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CC70D);  // 004CC708 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CC70D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC715 mov eax, [eax]
    Push(c, c.eax);  // 004CC717 push eax
    CallAt(c, 0x001A8840, 0x004CC71D);  // 004CC718 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CC71D add esp, 0x08
    goto loc_004CC724;  // 004CC720 jmp 0x004CC724
loc_004CC722:
    c.ebp = 0u;  // 004CC722 xor ebp, ebp
loc_004CC724:
    c.edi = R32(0x921D6Cu);  // 004CC724 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x854u);  // 004CC72A mov eax, [edi+0x854]
    c.esi = c.esi + 1u;  // 004CC730 inc esi
    c.edx = 0u;  // 004CC731 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CC733 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CC736 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CC73B setl dl
    c.eax = c.edx;  // 004CC73E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CC620;  // 004CC742 jnz 0x004CC620
    c.ebp = R32(c.esp + 0x40u);  // 004CC748 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CC74C xor ebx, ebx
loc_004CC74E:
    Push(c, c.ebp);  // 004CC74E push ebp
    CallAt(c, 0x0011DB20, 0x004CC754);  // 004CC74F call 0x0011DB20
    c.esi = c.eax;  // 004CC754 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CC756 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CC75B jnz 0x004CC762
        c.esi = 0x922E94u;  // 004CC75D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC762 push 0xB527D7F6
    c.ecx = c.esi;  // 004CC767 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CC76E);  // 004CC769 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC770 jnz 0x004CC7A0
        W32(c.esp + 0x24u, c.ebx);  // 004CC772 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CC776 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CC77A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CC77E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CC782 push eax
        Push(c, 0xB527D7F6u);  // 004CC783 push 0xB527D7F6
        c.ecx = c.esi;  // 004CC788 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CC78A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CC797);  // 004CC792 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CC797 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC7A0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CC7A2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CC7A5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CC7A7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CC7AB push eax
    W32(c.ecx, c.ebx);  // 004CC7AC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CC7AE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CC7B1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CC7B9);  // 004CC7B4 call 0x0045C270
    Push(c, c.ecx);  // 004CC7B9 push ecx
    c.eax = c.esp;  // 004CC7BA mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CC7BC lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CC7C0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CC7C4 push ecx
    W32(c.eax, c.ebp);  // 004CC7C5 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CC7CC);  // 004CC7C7 call 0x004C6850
    c.esi = R32(c.eax);  // 004CC7CC mov esi, [eax]
    Push(c, c.esi);  // 004CC7CE push esi
    CallAt(c, R32(0x922214u), 0x004CC7D5);  // 004CC7CF call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CC7D5 add esp, 0x18
    if (c.eax != 0) {  // 004CC7DA jz 0x004CC7F6
        Push(c, c.ecx);  // 004CC7DC push ecx
        c.eax = c.esp;  // 004CC7DD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CC7DF mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CC7E3 push ecx
        W32(c.eax, c.esi);  // 004CC7E4 mov [eax], esi
        c.eax = c.esp;  // 004CC7E6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CC7E8 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CC7EC mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CC7F3);  // 004CC7EE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CC7F3 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CC7F6 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CC800);  // 004CC7FB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CC800 add esp, 0x04
    goto loc_004CC5F0;  // 004CC803 jmp 0x004CC5F0
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_4CE7D6 (004CE7D6): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait, a tail jump to 0x4CE7B0
void BroLvl_tunisia_DynArray_Resize_IsAlive_4CE7D6(X86Context& c) {
    goto loc_004CE7D6;
loc_004CE7B0:
    c.edi = R32(0x921D6Cu);  // 004CE7B0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE7B6 mov eax, [edi+0x880]
    c.ecx = 0u;  // 004CE7BC xor ecx, ecx
    c.ebx = 0u;  // 004CE7BE xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CE7C2 setnle cl
    c.eax = c.ecx;  // 004CE7C5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CE90E;  // 004CE7C9 jz 0x004CE90E
    c.esi = 0x1u;  // 004CE7CF mov esi, 0x01
    goto loc_004CE7E0;  // 004CE7D4 jmp 0x004CE7E0
loc_004CE7D6:
    c.esp = c.esp;  // 004CE7D6 lea esp, [esp]
    c.ecx = c.ecx;  // 004CE7DD lea ecx, [ecx]
loc_004CE7E0:
    c.eax = R32(c.edi + 0x880u);  // 004CE7E0 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE7E6 add edi, 0x878
    c.ebp = c.esi - 0x1u;  // 004CE7EC lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CE7F1 jb 0x004CE7FF
        c.edx = c.esi + 0x3u;  // 004CE7F3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE7F6 push edx
        Push(c, c.esi);  // 004CE7F7 push esi
        c.ecx = c.edi;  // 004CE7F8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE7FF);  // 004CE7FA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE7FF mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE801 add eax, ebx
    c.eax = R32(c.eax);  // 004CE803 mov eax, [eax]
    Push(c, c.eax);  // 004CE805 push eax
    CallAt(c, R32(0x922214u), 0x004CE80C);  // 004CE806 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE80C add esp, 0x04
    if (c.eax == 0) goto loc_004CE8E2;  // 004CE811 jz 0x004CE8E2
    c.edi = R32(0x921D6Cu);  // 004CE817 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE81D mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE823 add edi, 0x878
    if (c.ebp >= c.eax) {  // 004CE82B jb 0x004CE839
        c.ecx = c.esi + 0x3u;  // 004CE82D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CE830 push ecx
        Push(c, c.esi);  // 004CE831 push esi
        c.ecx = c.edi;  // 004CE832 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE839);  // 004CE834 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE839 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE83B add eax, ebx
    c.eax = R32(c.eax);  // 004CE83D mov eax, [eax]
    Push(c, c.eax);  // 004CE83F push eax
    CallAt(c, R32(0x922210u), 0x004CE846);  // 004CE840 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE846 add esp, 0x04
    if (c.eax == 0) goto loc_004CE8E2;  // 004CE84B jz 0x004CE8E2
    c.edi = R32(0x921D6Cu);  // 004CE851 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE857 mov eax, [edi+0x880]
    c.edi = c.edi + 0x878u;  // 004CE85D add edi, 0x878
    if (c.ebp >= c.eax) {  // 004CE865 jb 0x004CE873
        c.edx = c.esi + 0x3u;  // 004CE867 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE86A push edx
        Push(c, c.esi);  // 004CE86B push esi
        c.ecx = c.edi;  // 004CE86C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE873);  // 004CE86E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE873 mov eax, [edi]
    Push(c, c.ecx);  // 004CE875 push ecx
    c.eax = c.eax + c.ebx;  // 004CE876 add eax, ebx
    c.eax = R32(c.eax);  // 004CE878 mov eax, [eax]
    c.ecx = c.esp;  // 004CE87A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CE87C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CE87E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CE882 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CE886 push ecx
    CallAt(c, 0x0011DB20, 0x004CE88C);  // 004CE887 call 0x0011DB20
    c.edi = c.eax;  // 004CE88C mov edi, eax
    c.ebp = 0u;  // 004CE88E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CE890 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CE895 jnz 0x004CE89C
        c.edi = 0x922E94u;  // 004CE897 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE89C push 0xB527D7F6
    c.ecx = c.edi;  // 004CE8A1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CE8A8);  // 004CE8A3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CE8AA jnz 0x004CE8D5
        W32(c.esp + 0x1Cu, c.ebp);  // 004CE8AC mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CE8B0 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CE8B4 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CE8B8 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CE8BC push edx
        Push(c, 0xB527D7F6u);  // 004CE8BD push 0xB527D7F6
        c.ecx = c.edi;  // 004CE8C2 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CE8C4 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CE8CD);  // 004CE8C8 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CE8CD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE8D5 mov eax, [eax]
    Push(c, c.eax);  // 004CE8D7 push eax
    CallAt(c, 0x001A8840, 0x004CE8DD);  // 004CE8D8 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CE8DD add esp, 0x08
    goto loc_004CE8E4;  // 004CE8E0 jmp 0x004CE8E4
loc_004CE8E2:
    c.ebp = 0u;  // 004CE8E2 xor ebp, ebp
loc_004CE8E4:
    c.edi = R32(0x921D6Cu);  // 004CE8E4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x880u);  // 004CE8EA mov eax, [edi+0x880]
    c.esi = c.esi + 1u;  // 004CE8F0 inc esi
    c.edx = 0u;  // 004CE8F1 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CE8F3 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CE8F6 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CE8FB setl dl
    c.eax = c.edx;  // 004CE8FE mov eax, edx
    if (c.eax != c.ebp) goto loc_004CE7E0;  // 004CE902 jnz 0x004CE7E0
    c.ebp = R32(c.esp + 0x40u);  // 004CE908 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CE90C xor ebx, ebx
loc_004CE90E:
    Push(c, c.ebp);  // 004CE90E push ebp
    CallAt(c, 0x0011DB20, 0x004CE914);  // 004CE90F call 0x0011DB20
    c.esi = c.eax;  // 004CE914 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CE916 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CE91B jnz 0x004CE922
        c.esi = 0x922E94u;  // 004CE91D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE922 push 0xB527D7F6
    c.ecx = c.esi;  // 004CE927 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CE92E);  // 004CE929 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CE930 jnz 0x004CE960
        W32(c.esp + 0x24u, c.ebx);  // 004CE932 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CE936 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CE93A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CE93E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CE942 push eax
        Push(c, 0xB527D7F6u);  // 004CE943 push 0xB527D7F6
        c.ecx = c.esi;  // 004CE948 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CE94A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CE957);  // 004CE952 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CE957 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE960 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CE962 sub esp, 0x0C
    c.ecx = c.esp;  // 004CE965 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CE967 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CE96B push eax
    W32(c.ecx, c.ebx);  // 004CE96C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CE96E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CE971 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CE979);  // 004CE974 call 0x0045C270
    Push(c, c.ecx);  // 004CE979 push ecx
    c.eax = c.esp;  // 004CE97A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CE97C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CE980 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CE984 push ecx
    W32(c.eax, c.ebp);  // 004CE985 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CE98C);  // 004CE987 call 0x004C6850
    c.esi = R32(c.eax);  // 004CE98C mov esi, [eax]
    Push(c, c.esi);  // 004CE98E push esi
    CallAt(c, R32(0x922214u), 0x004CE995);  // 004CE98F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CE995 add esp, 0x18
    if (c.eax != 0) {  // 004CE99A jz 0x004CE9B6
        Push(c, c.ecx);  // 004CE99C push ecx
        c.eax = c.esp;  // 004CE99D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CE99F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CE9A3 push ecx
        W32(c.eax, c.esi);  // 004CE9A4 mov [eax], esi
        c.eax = c.esp;  // 004CE9A6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CE9A8 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CE9AC mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CE9B3);  // 004CE9AE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CE9B3 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CE9B6 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CE9C0);  // 004CE9BB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CE9C0 add esp, 0x04
    goto loc_004CE7B0;  // 004CE9C3 jmp 0x004CE7B0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B6540) { decomp::BroLvl_tunisia_WaitTill_Wait_TUN_E07L05_TA2_PanzersHer(ctx); }
DECOMP_FUNC(004BFC09) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_stopthink(ctx); }
DECOMP_FUNC(004C0DA0) { decomp::BroLvl_tunisia_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40_DynArray_Resize(ctx); }
DECOMP_FUNC(004C0FA0) { decomp::BroLvl_tunisia_EndOn_Objective_ToggleRing(ctx); }
DECOMP_FUNC(004C4B50) { decomp::BroLvl_tunisia_Event8CarDeath(ctx); }
DECOMP_FUNC(004C9250) { decomp::BroLvl_tunisia_Event7Flak3(ctx); }
DECOMP_FUNC(004CC616) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(004CE7D6) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_4CE7D6(ctx); }
