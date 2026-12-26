// script / KASSRINE mission section, agent 1 round 64: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_kasserine_AnimSetNames (00531590): a piece of FUN_00531400 (+0x190); the names of the kasserine anim sets; the texts flak88, flakvierling, flakvierling_base, generic_human, kass_gmctruck_driver, kass_m3a1_driver, kasserine_drones, mg42, panzerIV, stuka, tankdeadguys, treeburst, willyjeep; the script interface's 0x922160
void BroLvl_kasserine_AnimSetNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x34u;  // 00531590 sub esp, 0x34
    c.eax = R32(c.esp + 0x38u);  // 00531593 mov eax, [esp+0x38]
    ua = c.eax; ub = 0xDu;
    W32(c.esp, 0x7F49D4u);  // 0053159A mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 005315A1 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 005315A9 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 005315B1 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x802394u);  // 005315B9 mov dword ptr [esp+0x10], 0x802394
    W32(c.esp + 0x14u, 0x802380u);  // 005315C1 mov dword ptr [esp+0x14], 0x802380
    W32(c.esp + 0x18u, 0x80236Cu);  // 005315C9 mov dword ptr [esp+0x18], 0x80236C
    W32(c.esp + 0x1Cu, 0x7F49A8u);  // 005315D1 mov dword ptr [esp+0x1C], 0x7F49A8
    W32(c.esp + 0x20u, 0x7F499Cu);  // 005315D9 mov dword ptr [esp+0x20], 0x7F499C
    W32(c.esp + 0x24u, 0x7F4970u);  // 005315E1 mov dword ptr [esp+0x24], 0x7F4970
    W32(c.esp + 0x28u, 0x7F4960u);  // 005315E9 mov dword ptr [esp+0x28], 0x7F4960
    W32(c.esp + 0x2Cu, 0x7F4954u);  // 005315F1 mov dword ptr [esp+0x2C], 0x7F4954
    W32(c.esp + 0x30u, 0x7F4948u);  // 005315F9 mov dword ptr [esp+0x30], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 00531601 jnl 0x00531623
        c.ecx = R32(c.esp + 0x40u);  // 00531603 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + c.eax * 4);  // 00531607 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x3Cu);  // 0053160A mov eax, [esp+0x3C]
        Push(c, c.ecx);  // 0053160E push ecx
        Push(c, c.edx);  // 0053160F push edx
        Push(c, c.eax);  // 00531610 push eax
        CallAt(c, R32(0x922160u), 0x00531617);  // 00531611 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 00531617 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0053161C setnz al
        c.esp = c.esp + 0x34u;  // 0053161F add esp, 0x34
        return Ret(c);  // 00531622 ret
    }
    SetLow8(c.eax, 0u);  // 00531623 xor al, al
    c.esp = c.esp + 0x34u;  // 00531625 add esp, 0x34
    return Ret(c);  // 00531628 ret
}

// BroLvl_kasserine_CheckpointHash (00531690): the checkpoint value read and hashed; the texts checkpoint; calls ScrValue_GetString22D8, ScriptString_Equals, Scr_HashScriptString, ScriptString_Release; an SEH frame
void BroLvl_kasserine_CheckpointHash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00531690 push 0xFFFFFFFF
    Push(c, 0x34970Au);  // 00531692 push 0x34970A
    c.eax = R32(c.fs_base);  // 00531697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053169D push eax
    W32(c.fs_base, c.esp);  // 0053169E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005316A5 sub esp, 0x08
    c.eax = c.esp;  // 005316A8 lea eax, [esp]
    Push(c, 0x8353B8u);  // 005316AB push 0x8353B8
    Push(c, c.eax);  // 005316B0 push eax
    CallAt(c, 0x0011A6B0, 0x005316B6);  // 005316B1 call 0x0011A6B0
    c.ecx = c.esp + 0x8u;  // 005316B6 lea ecx, [esp+0x08]
    Push(c, 0x82DFEBu);  // 005316BA push 0x82DFEB
    Push(c, c.ecx);  // 005316BF push ecx
    W32(c.esp + 0x20u, 0x0u);  // 005316C0 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x005316CD);  // 005316C8 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005316CD add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_005317A1;  // 005316D2 jnz 0x005317A1
    c.edx = c.esp;  // 005316D8 lea edx, [esp]
    Push(c, 0x82E098u);  // 005316DB push 0x82E098
    Push(c, c.edx);  // 005316E0 push edx
    CallAt(c, 0x0011D7C0, 0x005316E6);  // 005316E1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005316E6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005317A1;  // 005316EB jnz 0x005317A1
    c.eax = c.esp;  // 005316F1 lea eax, [esp]
    Push(c, c.eax);  // 005316F4 push eax
    c.ecx = c.esp + 0x8u;  // 005316F5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005316F9 push ecx
    CallAt(c, 0x0011D8B0, 0x005316FF);  // 005316FA call 0x0011D8B0
    c.edx = R32(c.eax);  // 005316FF mov edx, [eax]
    c.eax = R32(0x921E04u);  // 00531701 mov eax, [0x00921E04]
    W32(c.eax + 0x8E4u, c.edx);  // 00531706 mov [eax+0x8E4], edx
    c.ecx = R32(0x921E04u);  // 0053170C mov ecx, [0x00921E04]
    c.edx = 0x1u;  // 00531712 mov edx, 0x01
    W8(c.ecx + 0x84Du, uint8_t((c.edx & 0xFF)));  // 00531717 mov byte ptr [ecx+0x84D], dl
    c.ecx = R32(0x921E04u);  // 0053171D mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8E4u);  // 00531723 mov eax, [ecx+0x8E4]
    c.esp = c.esp + 0x8u;  // 00531729 add esp, 0x08
    if (c.eax == 0x302D51u) {  // 00531731 jnz 0x0053173B
        W32(c.ecx + 0x87Cu, c.edx);  // 00531733 mov [ecx+0x87C], edx
        goto loc_005317A1;  // 00531739 jmp 0x005317A1
    }
    if (c.eax == 0x302D52u) {  // 00531740 jnz 0x0053174E
        W32(c.ecx + 0x87Cu, 0x2u);  // 00531742 mov dword ptr [ecx+0x87C], 0x02
        goto loc_005317A1;  // 0053174C jmp 0x005317A1
    }
    if (c.eax == 0x302D53u) {  // 00531753 jnz 0x00531761
        W32(c.ecx + 0x87Cu, 0x3u);  // 00531755 mov dword ptr [ecx+0x87C], 0x03
        goto loc_005317A1;  // 0053175F jmp 0x005317A1
    }
    if (c.eax == 0x302D54u) {  // 00531766 jnz 0x00531774
        W32(c.ecx + 0x87Cu, 0x4u);  // 00531768 mov dword ptr [ecx+0x87C], 0x04
        goto loc_005317A1;  // 00531772 jmp 0x005317A1
    }
    if (c.eax == 0x302D55u) {  // 00531779 jnz 0x00531787
        W32(c.ecx + 0x87Cu, 0x5u);  // 0053177B mov dword ptr [ecx+0x87C], 0x05
        goto loc_005317A1;  // 00531785 jmp 0x005317A1
    }
    if (c.eax == 0x302D56u) {  // 0053178C jnz 0x0053179A
        W32(c.ecx + 0x87Cu, 0x6u);  // 0053178E mov dword ptr [ecx+0x87C], 0x06
        goto loc_005317A1;  // 00531798 jmp 0x005317A1
    }
    W8(c.ecx + 0x84Du, uint8_t(0x0u));  // 0053179A mov byte ptr [ecx+0x84D], 0x00
loc_005317A1:
    c.ecx = c.esp;  // 005317A1 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005317A4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005317B1);  // 005317AC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005317B1 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005317B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005317BC add esp, 0x14
    return Ret(c);  // 005317BF ret
}

// BroLvl_kasserine_SkiptoNumber (005317C0): the skipto value compared with numbers (ScrString_EqualsInt); the texts skipto; calls ScrValue_GetString22D8, ScrString_EqualsInt, ScriptString_Release; a loop; an SEH frame
void BroLvl_kasserine_SkiptoNumber(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005317C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005317C6 push 0xFFFFFFFF
    Push(c, 0x349754u);  // 005317C8 push 0x349754
    Push(c, c.eax);  // 005317CD push eax
    c.eax = R32(0x921E04u);  // 005317CE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 005317D3 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x84Du)));  // 005317DA mov al, byte ptr [eax+0x84D]
    c.esp = c.esp - 0x8u;  // 005317E0 sub esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00531A18;  // 005317E5 jnz 0x00531A18
    Push(c, c.ebx);  // 005317EB push ebx
    Push(c, c.esi);  // 005317EC push esi
    Push(c, c.edi);  // 005317ED push edi
    c.ecx = c.esp + 0xCu;  // 005317EE lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 005317F2 push 0x7F4CCC
    Push(c, c.ecx);  // 005317F7 push ecx
    CallAt(c, 0x0011A6B0, 0x005317FD);  // 005317F8 call 0x0011A6B0
    c.edi = 0x1u;  // 005317FD mov edi, 0x01
    Push(c, c.edi);  // 00531802 push edi
    Push(c, c.eax);  // 00531803 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00531804 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x00119A20, 0x00531811);  // 0053180C call 0x00119A20
    c.esi = c.esi | 0xFFFFFFFFu;  // 00531811 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00531814 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00531817 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0053181B mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0053181D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00531826);  // 00531821 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00531848;  // 00531828 jz 0x00531848
loc_0053182A:
    c.edx = R32(0x921E04u);  // 0053182A mov edx, [0x00921E04]
    W32(c.edx + 0x89Cu, c.edi);  // 00531830 mov [edx+0x89C], edi
    c.edi = Pop(c);  // 00531836 pop edi
    c.esi = Pop(c);  // 00531837 pop esi
    c.ebx = Pop(c);  // 00531838 pop ebx
    c.ecx = R32(c.esp + 0x8u);  // 00531839 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0053183D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00531844 add esp, 0x14
    return Ret(c);  // 00531847 ret
loc_00531848:
    c.eax = c.esp + 0xCu;  // 00531848 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0053184C push 0x7F4CCC
    Push(c, c.eax);  // 00531851 push eax
    CallAt(c, 0x0011A6B0, 0x00531857);  // 00531852 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 00531857 mov [esp+0x24], edi
    c.edi = 0x2u;  // 0053185B mov edi, 0x02
    Push(c, c.edi);  // 00531860 push edi
    Push(c, c.eax);  // 00531861 push eax
    CallAt(c, 0x00119A20, 0x00531867);  // 00531862 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 00531867 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0053186A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0053186E mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 00531870 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00531879);  // 00531874 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0053189B;  // 0053187B jz 0x0053189B
loc_0053187D:
    c.ecx = R32(0x921E04u);  // 0053187D mov ecx, [0x00921E04]
    W32(c.ecx + 0x89Cu, c.edi);  // 00531883 mov [ecx+0x89C], edi
    c.edi = Pop(c);  // 00531889 pop edi
    c.esi = Pop(c);  // 0053188A pop esi
    c.ebx = Pop(c);  // 0053188B pop ebx
    c.ecx = R32(c.esp + 0x8u);  // 0053188C mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00531890 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00531897 add esp, 0x14
    return Ret(c);  // 0053189A ret
loc_0053189B:
    c.edx = c.esp + 0xCu;  // 0053189B lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0053189F push 0x7F4CCC
    Push(c, c.edx);  // 005318A4 push edx
    CallAt(c, 0x0011A6B0, 0x005318AA);  // 005318A5 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 005318AA mov [esp+0x24], edi
    c.edi = 0x3u;  // 005318AE mov edi, 0x03
    Push(c, c.edi);  // 005318B3 push edi
    Push(c, c.eax);  // 005318B4 push eax
    CallAt(c, 0x00119A20, 0x005318BA);  // 005318B5 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 005318BA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005318BD lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005318C1 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 005318C3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005318CC);  // 005318C7 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005318ED;  // 005318CE jz 0x005318ED
loc_005318D0:
    c.eax = R32(0x921E04u);  // 005318D0 mov eax, [0x00921E04]
    W32(c.eax + 0x89Cu, c.edi);  // 005318D5 mov [eax+0x89C], edi
    c.edi = Pop(c);  // 005318DB pop edi
    c.esi = Pop(c);  // 005318DC pop esi
    c.ebx = Pop(c);  // 005318DD pop ebx
    c.ecx = R32(c.esp + 0x8u);  // 005318DE mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005318E2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005318E9 add esp, 0x14
    return Ret(c);  // 005318EC ret
loc_005318ED:
    c.ecx = c.esp + 0xCu;  // 005318ED lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 005318F1 push 0x7F4CCC
    Push(c, c.ecx);  // 005318F6 push ecx
    CallAt(c, 0x0011A6B0, 0x005318FC);  // 005318F7 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 005318FC mov [esp+0x24], edi
    c.edi = 0x4u;  // 00531900 mov edi, 0x04
    Push(c, c.edi);  // 00531905 push edi
    Push(c, c.eax);  // 00531906 push eax
    CallAt(c, 0x00119A20, 0x0053190C);  // 00531907 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 0053190C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0053190F lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00531913 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 00531915 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053191E);  // 00531919 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0053182A;  // 00531920 jnz 0x0053182A
    c.eax = c.esp + 0xCu;  // 00531926 lea eax, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0053192A push 0x7F4CCC
    Push(c, c.eax);  // 0053192F push eax
    CallAt(c, 0x0011A6B0, 0x00531935);  // 00531930 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 00531935 mov [esp+0x24], edi
    c.edi = 0x5u;  // 00531939 mov edi, 0x05
    Push(c, c.edi);  // 0053193E push edi
    Push(c, c.eax);  // 0053193F push eax
    CallAt(c, 0x00119A20, 0x00531945);  // 00531940 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 00531945 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00531948 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0053194C mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 0053194E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00531957);  // 00531952 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0053187D;  // 00531959 jnz 0x0053187D
    c.edx = c.esp + 0xCu;  // 0053195F lea edx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 00531963 push 0x7F4CCC
    Push(c, c.edx);  // 00531968 push edx
    CallAt(c, 0x0011A6B0, 0x0053196E);  // 00531969 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 0053196E mov [esp+0x24], edi
    c.edi = 0x6u;  // 00531972 mov edi, 0x06
    Push(c, c.edi);  // 00531977 push edi
    Push(c, c.eax);  // 00531978 push eax
    CallAt(c, 0x00119A20, 0x0053197E);  // 00531979 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 0053197E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00531981 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00531985 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 00531987 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00531990);  // 0053198B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_005318D0;  // 00531992 jnz 0x005318D0
    c.ecx = c.esp + 0xCu;  // 00531998 lea ecx, [esp+0x0C]
    Push(c, 0x7F4CCCu);  // 0053199C push 0x7F4CCC
    Push(c, c.ecx);  // 005319A1 push ecx
    CallAt(c, 0x0011A6B0, 0x005319A7);  // 005319A2 call 0x0011A6B0
    W32(c.esp + 0x24u, c.edi);  // 005319A7 mov [esp+0x24], edi
    c.edi = 0x7u;  // 005319AB mov edi, 0x07
    Push(c, c.edi);  // 005319B0 push edi
    Push(c, c.eax);  // 005319B1 push eax
    CallAt(c, 0x00119A20, 0x005319B7);  // 005319B2 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 005319B7 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005319BA lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005319BE mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 005319C0 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005319C9);  // 005319C4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0053182A;  // 005319CB jnz 0x0053182A
    c.eax = c.esp + 0x10u;  // 005319D1 lea eax, [esp+0x10]
    Push(c, 0x7F4CCCu);  // 005319D5 push 0x7F4CCC
    Push(c, c.eax);  // 005319DA push eax
    CallAt(c, 0x0011A6B0, 0x005319E0);  // 005319DB call 0x0011A6B0
    Push(c, 0x29Au);  // 005319E0 push 0x29A
    Push(c, c.eax);  // 005319E5 push eax
    W32(c.esp + 0x2Cu, c.edi);  // 005319E6 mov [esp+0x2C], edi
    CallAt(c, 0x00119A20, 0x005319EF);  // 005319EA call 0x00119A20
    c.esp = c.esp + 0x10u;  // 005319EF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005319F2 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005319F6 mov bl, al
    W32(c.esp + 0x1Cu, c.esi);  // 005319F8 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00531A01);  // 005319FC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00531A03 jz 0x00531A15
        c.ecx = R32(0x921E04u);  // 00531A05 mov ecx, [0x00921E04]
        W32(c.ecx + 0x89Cu, 0x29Au);  // 00531A0B mov dword ptr [ecx+0x89C], 0x29A
    }
    c.edi = Pop(c);  // 00531A15 pop edi
    c.esi = Pop(c);  // 00531A16 pop esi
    c.ebx = Pop(c);  // 00531A17 pop ebx
loc_00531A18:
    c.ecx = R32(c.esp + 0x8u);  // 00531A18 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00531A1C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00531A23 add esp, 0x14
    return Ret(c);  // 00531A26 ret
}

// BroLvl_kasserine_SkiptoNumber_PartA (00531A30): a piece of FUN_005317c0 (+0x270)
void BroLvl_kasserine_SkiptoNumber_PartA(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00531A30 mov ecx, [esp+0x08]
    ua = c.ecx;
    c.eax = R32(c.esp + 0x4u);  // 00531A36 mov eax, [esp+0x04]
    if (int32_t(ua) < 0) {  // 00531A3A jnl 0x00531A3E
        c.ecx = 0u - c.ecx;  // 00531A3C neg ecx
    }
    W32(c.eax, c.ecx);  // 00531A3E mov [eax], ecx
    return Ret(c);  // 00531A40 ret
}

// BroLvl_kasserine_SkiptoNumber_PartB (00531A50): a piece of FUN_005317c0 (+0x290)
void BroLvl_kasserine_SkiptoNumber_PartB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00531A50 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00531A51 mov ecx, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00531A55 xorps xmm0, xmm0
    W32(c.esp, c.ecx);  // 00531A58 mov [esp], ecx
    if (c.xmm[0].f[0] > F(c.esp)) {  // 00531A5F jbe 0x00531A68
        c.eax = 0x1u;  // 00531A61 mov eax, 0x01
        goto loc_00531A6A;  // 00531A66 jmp 0x00531A6A
    }
    c.eax = 0u;  // 00531A68 xor eax, eax
loc_00531A6A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00531A6A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00531A71 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0x8u);  // 00531A75 mov eax, [esp+0x08]
    if (EvenParity(ua & ub)) {  // 00531A79 jnp 0x00531A95
        W32(c.esp, c.ecx);  // 00531A7B mov [esp], ecx
        LoadSS(c, 0, R32(c.esp));  // 00531A7E movss xmm0, dword ptr [esp]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 00531A83 mulss xmm0, [0x0083EB34]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00531A8B movss [esp+0x0C], xmm0
        c.ecx = R32(c.esp + 0xCu);  // 00531A91 mov ecx, [esp+0x0C]
    }
    W32(c.eax, c.ecx);  // 00531A95 mov [eax], ecx
    c.ecx = Pop(c);  // 00531A97 pop ecx
    return Ret(c);  // 00531A98 ret
}

// BroLvl_kasserine_DustFogOrigin (00532010): a script_origin spawned with the fx fog_lxn_15c15c5c_g_dust; the texts script_origin, fog_lxn_15c15c5c_g_dust; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_kasserine_DustFogOrigin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00532010 push 0xFFFFFFFF
    Push(c, 0x349792u);  // 00532012 push 0x349792
    c.eax = R32(c.fs_base);  // 00532017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053201D push eax
    W32(c.fs_base, c.esp);  // 0053201E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00532025 sub esp, 0x20
    Push(c, c.esi);  // 00532028 push esi
    Push(c, 0x83AB88u);  // 00532029 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0053202E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00532037);  // 00532032 call 0x0011EB50
    c.eax = R32(0x921E18u);  // 00532037 mov eax, [0x00921E18]
    Push(c, c.eax);  // 0053203C push eax
    c.ecx = c.esp + 0x1Cu;  // 0053203D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00532041 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00532042 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00532050);  // 0053204A call [0x00922B20]
    c.edx = R32(c.eax);  // 00532050 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00532052 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00532056 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00532059 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0053205D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00532060 push 0x00
    c.eax = c.esp + 0x18u;  // 00532062 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00532066 push eax
    c.ecx = c.esp + 0x14u;  // 00532067 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0053206B push ecx
    W32(c.esp + 0x28u, c.edx);  // 0053206C mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x00532076);  // 00532070 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00532076 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00532079 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0053207D mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053207F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053208C);  // 00532087 call 0x0011D640
    c.edx = R32(0x921E18u);  // 0053208C mov edx, [0x00921E18]
    Push(c, c.edx);  // 00532092 push edx
    Push(c, c.esi);  // 00532093 push esi
    CallAt(c, R32(0x9224FCu), 0x0053209A);  // 00532094 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0053209A add esp, 0x08
    Push(c, 0x80244Cu);  // 0053209D push 0x80244C
    c.ecx = c.esp + 0xCu;  // 005320A2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005320AB);  // 005320A6 call 0x0011EB50
    Push(c, 0x0u);  // 005320AB push 0x00
    Push(c, 0x0u);  // 005320AD push 0x00
    Push(c, 0x0u);  // 005320AF push 0x00
    c.eax = c.esp + 0x14u;  // 005320B1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005320B5 push eax
    Push(c, c.esi);  // 005320B6 push esi
    W32(c.esp + 0x40u, 0x1u);  // 005320B7 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221DCu), 0x005320C5);  // 005320BF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005320C5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005320C8 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005320CC mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005320D9);  // 005320D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005320D9 mov ecx, [esp+0x24]
    c.esi = Pop(c);  // 005320DD pop esi
    W32(c.fs_base, c.ecx);  // 005320DE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 005320E5 add esp, 0x2C
    return Ret(c);  // 005320E8 ret
}

// BroLvl_kasserine_NameNull (00532440): a name "null <n>" made and given to the entity (0x922B54); the texts null ; calls ScrString_AppendInt, ScriptString_Copy, ScriptString_Release; the script interface's 0x922B20, 0x922B54; an SEH frame
void BroLvl_kasserine_NameNull(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00532440 push 0xFFFFFFFF
    Push(c, 0x3497A4u);  // 00532442 push 0x3497A4
    c.eax = R32(c.fs_base);  // 00532447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053244D push eax
    W32(c.fs_base, c.esp);  // 0053244E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00532455 sub esp, 0x20
    Push(c, c.esi);  // 00532458 push esi
    c.esi = R32(c.esp + 0x34u);  // 00532459 mov esi, [esp+0x34]
    c.eax = c.esp + 0x18u;  // 0053245D lea eax, [esp+0x18]
    Push(c, c.esi);  // 00532461 push esi
    Push(c, c.eax);  // 00532462 push eax
    CallAt(c, R32(0x922B20u), 0x00532469);  // 00532463 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00532469 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053246B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053246E mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00532471 mov [esp+0x14], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 00532475 mov [esp+0x1C], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00532479 cvttss2si eax, [esp+0x14]
    Push(c, c.eax);  // 0053247F push eax
    c.ecx = c.esp + 0x10u;  // 00532480 lea ecx, [esp+0x10]
    Push(c, 0x802464u);  // 00532484 push 0x802464
    Push(c, c.ecx);  // 00532489 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0053248A mov [esp+0x24], edx
    CallAt(c, 0x0011A7D0, 0x00532493);  // 0053248E call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 00532493 add esp, 0x10
    c.ecx = c.esp;  // 00532496 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00532498 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0053249C push eax
    W32(c.esp + 0x34u, 0x0u);  // 0053249D mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D5E0, 0x005324AA);  // 005324A5 call 0x0011D5E0
    Push(c, c.esi);  // 005324AA push esi
    CallAt(c, R32(0x922B54u), 0x005324B1);  // 005324AB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005324B1 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005324B4 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005324B8 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005324C5);  // 005324C0 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005324C5 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 005324C9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005324D0 pop esi
    c.esp = c.esp + 0x2Cu;  // 005324D1 add esp, 0x2C
    return Ret(c);  // 005324D4 ret
}

// BroLvl_kasserine_SpawnDroneModel (00532520): the texts script_model, c_1stInfafr_Multi_2M, kasserine_drones; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548, 0x92254C, 0x9225F0; an SEH frame
void BroLvl_kasserine_SpawnDroneModel(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00532520 push 0xFFFFFFFF
    Push(c, 0x3497C6u);  // 00532522 push 0x3497C6
    c.eax = R32(c.fs_base);  // 00532527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053252D push eax
    W32(c.fs_base, c.esp);  // 0053252E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00532535 sub esp, 0x1C
    Push(c, c.esi);  // 00532538 push esi
    Push(c, c.edi);  // 00532539 push edi
    Push(c, 0x83AB98u);  // 0053253A push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 0053253F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00532548);  // 00532543 call 0x0011EB50
    c.edi = R32(c.esp + 0x38u);  // 00532548 mov edi, [esp+0x38]
    c.eax = c.esp + 0x18u;  // 0053254C lea eax, [esp+0x18]
    Push(c, c.edi);  // 00532550 push edi
    Push(c, c.eax);  // 00532551 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00532552 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00532560);  // 0053255A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00532560 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00532562 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00532566 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00532569 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0053256D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00532570 push 0x00
    c.ecx = c.esp + 0x18u;  // 00532572 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00532576 push ecx
    c.edx = c.esp + 0x18u;  // 00532577 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0053257B push edx
    W32(c.esp + 0x28u, c.eax);  // 0053257C mov [esp+0x28], eax
    CallAt(c, R32(0x9222F0u), 0x00532586);  // 00532580 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00532586 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00532589 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0053258D mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053258F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053259C);  // 00532597 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0053259C lea eax, [esp+0x18]
    Push(c, c.edi);  // 005325A0 push edi
    Push(c, c.eax);  // 005325A1 push eax
    CallAt(c, R32(0x922BA0u), 0x005325A8);  // 005325A2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005325A8 mov edx, [eax]
    Push(c, c.ecx);  // 005325AA push ecx
    c.ecx = c.esp;  // 005325AB mov ecx, esp
    W32(c.ecx, c.edx);  // 005325AD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005325AF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005325B2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005325B5 mov [ecx+0x04], edx
    Push(c, c.esi);  // 005325B8 push esi
    W32(c.ecx + 0x8u, c.eax);  // 005325B9 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005325C2);  // 005325BC call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005325C2 add esp, 0x10
    Push(c, 0x80246Cu);  // 005325C5 push 0x80246C
    c.ecx = c.esp + 0xCu;  // 005325CA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005325D3);  // 005325CE call 0x0011EB50
    Push(c, 0x0u);  // 005325D3 push 0x00
    c.ecx = c.esp + 0xCu;  // 005325D5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005325D9 push ecx
    Push(c, c.esi);  // 005325DA push esi
    W32(c.esp + 0x38u, 0x1u);  // 005325DB mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922548u), 0x005325E9);  // 005325E3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005325E9 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005325EC lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005325F0 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005325FD);  // 005325F8 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 005325FD mov al, byte ptr [esp+0x3C]
    if ((c.eax & 0xFF) != 0) {  // 00532603 jz 0x00532611
        Push(c, 0x0u);  // 00532605 push 0x00
        Push(c, c.esi);  // 00532607 push esi
        CallAt(c, R32(0x92254Cu), 0x0053260E);  // 00532608 call [0x0092254C]
        c.esp = c.esp + 0x8u;  // 0053260E add esp, 0x08
    }
    Push(c, 0x80236Cu);  // 00532611 push 0x80236C
    c.ecx = c.esp + 0x40u;  // 00532616 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0053261F);  // 0053261A call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 0053261F lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00532623 push edx
    Push(c, c.esi);  // 00532624 push esi
    W32(c.esp + 0x34u, 0x2u);  // 00532625 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9225F0u), 0x00532633);  // 0053262D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00532633 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 00532636 lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0053263A mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00532647);  // 00532642 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 00532647 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x24u);  // 0053264B mov ecx, [esp+0x24]
    W32(c.eax, c.esi);  // 0053264F mov [eax], esi
    c.edi = Pop(c);  // 00532651 pop edi
    W32(c.fs_base, c.ecx);  // 00532652 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00532659 pop esi
    c.esp = c.esp + 0x28u;  // 0053265A add esp, 0x28
    return Ret(c);  // 0053265D ret
}

// Bro_kasserine__switch_bg_track (00533740): the texts kasserine::switch_bg_track, real_music, BG_Kasserine_Int; calls Scr_HashName, ScrHandle_GetString2C28, ScriptString_Release, Scr_HashScriptString, ScriptString_FromText, ScrIface_Call310One; the script interface's 0x9221C0, 0x922314, 0x9221BC; an SEH frame
void Bro_kasserine__switch_bg_track(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00533740 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00533746 push 0xFFFFFFFF
    Push(c, 0x349900u);  // 00533748 push 0x349900
    Push(c, c.eax);  // 0053374D push eax
    SetLow8(c.eax, uint32_t(R8(0x921E20u)));  // 0053374E mov al, byte ptr [0x00921E20]
    W32(c.fs_base, c.esp);  // 00533753 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0053375A sub esp, 0x0C
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 0053375F jnz 0x0053376A
        W32(0x921E20u, R32(0x921E20u) | 0x1u);  // 00533761 or dword ptr [0x00921E20], 0x01
        goto loc_00533777;  // 00533768 jmp 0x00533777
    }
    SetLow8(c.eax, uint32_t(R8(0x921E1Cu)));  // 0053376A mov al, byte ptr [0x00921E1C]
    if ((c.eax & 0xFF) != 0) goto loc_005338D9;  // 00533771 jnz 0x005338D9
loc_00533777:
    Push(c, c.ebx);  // 00533777 push ebx
    Push(c, c.esi);  // 00533778 push esi
    c.eax = c.esp + 0xCu;  // 00533779 lea eax, [esp+0x0C]
    Push(c, 0x8025ACu);  // 0053377D push 0x8025AC
    Push(c, c.eax);  // 00533782 push eax
    W8(0x921E1Cu, uint8_t(0x1u));  // 00533783 mov byte ptr [0x00921E1C], 0x01
    CallAt(c, 0x0011D890, 0x0053378F);  // 0053378A call 0x0011D890
    c.eax = R32(c.eax);  // 0053378F mov eax, [eax]
    c.esi = R32(c.esp + 0x2Cu);  // 00533791 mov esi, [esp+0x2C]
    Push(c, c.eax);  // 00533795 push eax
    Push(c, 0xE2A210CFu);  // 00533796 push 0xE2A210CF
    Push(c, c.esi);  // 0053379B push esi
    CallAt(c, R32(0x9221C0u), 0x005337A2);  // 0053379C call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 005337A2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005337A5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005337A9 push ecx
    c.ecx = c.esp + 0x28u;  // 005337AA lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x005337B3);  // 005337AE call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 005337B6 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 005337BA setz bl
    CallAt(c, 0x0011D640, 0x005337C2);  // 005337BD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_005338D0;  // 005337C4 jnz 0x005338D0
    c.edx = c.esp + 0xCu;  // 005337CA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005337CE push edx
    c.ecx = c.esp + 0x28u;  // 005337CF lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x005337D8);  // 005337D3 call 0x0011A0D0
    Push(c, c.eax);  // 005337D8 push eax
    c.eax = c.esp + 0xCu;  // 005337D9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005337DD push eax
    W32(c.esp + 0x24u, 0x0u);  // 005337DE mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x005337EB);  // 005337E6 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 005337EB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005337EE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005337F2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005337FF);  // 005337FA call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005337FF lea ecx, [esp+0x0C]
    Push(c, 0x8025A0u);  // 00533803 push 0x8025A0
    Push(c, c.ecx);  // 00533808 push ecx
    CallAt(c, 0x0011D890, 0x0053380E);  // 00533809 call 0x0011D890
    c.ecx = R32(0x921E04u);  // 0053380E mov ecx, [0x00921E04]
    c.eax = R32(c.eax);  // 00533814 mov eax, [eax]
    c.edx = R32(c.ecx + 0x868u);  // 00533816 mov edx, [ecx+0x868]
    c.esp = c.esp + 0x8u;  // 0053381C add esp, 0x08
    ua = c.edx; ub = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 00533821 mov eax, [esp+0x08]
    if (ua != ub) {  // 00533825 jz 0x005338A1
        if (c.edx == c.eax) goto loc_005338AF;  // 00533829 jz 0x005338AF
        if (c.eax == 0x2D7828FEu) {  // 00533834 jnz 0x00533855
            Push(c, 0x3F800000u);  // 00533836 push 0x3F800000
            CallAt(c, R32(0x922314u), 0x00533841);  // 0053383B call [0x00922314]
            c.edx = R32(c.esp + 0xCu);  // 00533841 mov edx, [esp+0x0C]
            c.eax = R32(0x921E04u);  // 00533845 mov eax, [0x00921E04]
            c.esp = c.esp + 0x4u;  // 0053384A add esp, 0x04
            W32(c.eax + 0x868u, c.edx);  // 0053384D mov [eax+0x868], edx
            goto loc_005338AF;  // 00533853 jmp 0x005338AF
        }
        if (c.eax != 0xD4D828E5u) goto loc_005338D0;  // 0053385A jnz 0x005338D0
        Push(c, 0x80258Cu);  // 0053385C push 0x80258C
        c.ecx = c.esp + 0x10u;  // 00533861 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0053386A);  // 00533865 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0053386A lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0053386E push ecx
        W32(c.esp + 0x20u, 0x1u);  // 0053386F mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0011BFF0, 0x0053387C);  // 00533877 call 0x0011BFF0
        c.esp = c.esp + 0x4u;  // 0053387C add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 0053387F lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00533883 mov dword ptr [esp+0x1C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00533890);  // 0053388B call 0x0011D640
        c.edx = R32(c.esp + 0x8u);  // 00533890 mov edx, [esp+0x08]
        c.eax = R32(0x921E04u);  // 00533894 mov eax, [0x00921E04]
        W32(c.eax + 0x868u, c.edx);  // 00533899 mov [eax+0x868], edx
        goto loc_005338AF;  // 0053389F jmp 0x005338AF
    }
    if (R32(c.ecx + 0x914u) == c.eax) goto loc_005338AF;  // 005338A7 jz 0x005338AF
    W32(c.ecx + 0x914u, c.eax);  // 005338A9 mov [ecx+0x914], eax
loc_005338AF:
    c.ecx = c.esp + 0x10u;  // 005338AF lea ecx, [esp+0x10]
    Push(c, 0x8025ACu);  // 005338B3 push 0x8025AC
    Push(c, c.ecx);  // 005338B8 push ecx
    CallAt(c, 0x0011D890, 0x005338BE);  // 005338B9 call 0x0011D890
    c.eax = R32(c.eax);  // 005338BE mov eax, [eax]
    Push(c, c.eax);  // 005338C0 push eax
    Push(c, 0xE2A210CFu);  // 005338C1 push 0xE2A210CF
    Push(c, c.esi);  // 005338C6 push esi
    CallAt(c, R32(0x9221BCu), 0x005338CD);  // 005338C7 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 005338CD add esp, 0x14
loc_005338D0:
    c.esi = Pop(c);  // 005338D0 pop esi
    W8(0x921E1Cu, uint8_t(0x0u));  // 005338D1 mov byte ptr [0x00921E1C], 0x00
    c.ebx = Pop(c);  // 005338D8 pop ebx
loc_005338D9:
    c.ecx = R32(c.esp + 0xCu);  // 005338D9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005338DD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005338E4 add esp, 0x18
    return Ret(c);  // 005338E7 ret
}

// BroLvl_kasserine_FriendlyChainNode (00535C50): the friendly chain node found (BroScr_GetFriendlyChainNode) and 0x922618 called; calls ScriptString_Copy, BroScr_GetFriendlyChainNode, ScriptString_Release; the script interface's 0x922618; an SEH frame
void BroLvl_kasserine_FriendlyChainNode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00535C50 push 0xFFFFFFFF
    Push(c, 0x349B40u);  // 00535C52 push 0x349B40
    c.eax = R32(c.fs_base);  // 00535C57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00535C5D push eax
    W32(c.fs_base, c.esp);  // 00535C5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00535C65 push ecx
    Push(c, c.esi);  // 00535C66 push esi
    c.ecx = R32(0x921E04u);  // 00535C67 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x998u);  // 00535C6D mov eax, [ecx+0x998]
    c.esi = R32(c.esp + 0x18u);  // 00535C73 mov esi, [esp+0x18]
    c.edx = 0u;  // 00535C77 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00535C7B setnle dl
    W32(c.esp + 0x10u, 0x0u);  // 00535C7E mov dword ptr [esp+0x10], 0x00
    c.eax = c.edx;  // 00535C86 mov eax, edx
    if (c.eax == 0) {  // 00535C8A jnz 0x00535CC8
        Push(c, c.ecx);  // 00535C8C push ecx
        W32(c.ecx + 0x998u, c.esi);  // 00535C8D mov [ecx+0x998], esi
        c.eax = c.esp + 0x20u;  // 00535C93 lea eax, [esp+0x20]
        c.ecx = c.esp;  // 00535C97 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 00535C99 mov [esp+0x08], esp
        Push(c, c.eax);  // 00535C9D push eax
        CallAt(c, 0x0011D5E0, 0x00535CA3);  // 00535C9E call 0x0011D5E0
        c.ecx = c.esp + 0x1Cu;  // 00535CA3 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00535CA7 push ecx
        CallAt(c, 0x001AA3B0, 0x00535CAD);  // 00535CA8 call 0x001AA3B0
        c.edx = R32(0x921E04u);  // 00535CAD mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x7F8u);  // 00535CB3 mov eax, [edx+0x7F8]
        c.ecx = c.esp + 0x20u;  // 00535CB9 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00535CBD push ecx
        Push(c, c.eax);  // 00535CBE push eax
        CallAt(c, R32(0x922618u), 0x00535CC5);  // 00535CBF call [0x00922618]
        c.esp = c.esp + 0x10u;  // 00535CC5 add esp, 0x10
    }
    c.ecx = c.esp + 0x1Cu;  // 00535CC8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00535CCC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535CD9);  // 00535CD4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00535CD9 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00535CDD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00535CE4 pop esi
    c.esp = c.esp + 0x10u;  // 00535CE5 add esp, 0x10
    return Ret(c);  // 00535CE8 ret
}

// BroLvl_kasserine_Call9228C8AtPos (00536C30): 0x9228C8 at the entity's position (0x922B20); the script interface's 0x922B20, 0x9228C8
void BroLvl_kasserine_Call9228C8AtPos(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00536C30 sub esp, 0x18
    c.eax = R32(c.esp + 0x20u);  // 00536C33 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00536C37 push eax
    c.ecx = c.esp + 0x10u;  // 00536C38 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00536C3C push ecx
    CallAt(c, R32(0x922B20u), 0x00536C43);  // 00536C3D call [0x00922B20]
    c.edx = R32(c.eax);  // 00536C43 mov edx, [eax]
    W32(c.esp + 0x8u, c.edx);  // 00536C45 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 00536C49 mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00536C4C mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00536C50 mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 00536C53 mov ecx, [esp+0x24]
    c.eax = c.esp + 0x8u;  // 00536C57 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00536C5B push eax
    Push(c, c.ecx);  // 00536C5C push ecx
    W32(c.esp + 0x18u, c.edx);  // 00536C5D mov [esp+0x18], edx
    CallAt(c, R32(0x9228C8u), 0x00536C67);  // 00536C61 call [0x009228C8]
    c.esp = c.esp + 0x28u;  // 00536C67 add esp, 0x28
    return Ret(c);  // 00536C6A ret
}

// LevelScript_kasserine_AnimHandle_GetSet (00537450): (key, name, ...) the kasserine anim handle lookup: the dispatcher first, then the anim table picked by key; calls Scr_Dispatch18B090, LevelScript_kasserine_AnimHandles_kass_gmctruck_driver, LevelScript_kasserine_AnimHandles_kasserine_drones, LevelScript_kasserine_AnimHandles_kass_m3a1_driver, LevelScript_kasserine_AnimHandles_generic_human
void LevelScript_kasserine_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00537450 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00537451 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00537455 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00537456 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0053745A push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0053745B mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0053745F push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00537460 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 00537464 push esi
    Push(c, c.edi);  // 00537465 push edi
    Push(c, c.ebx);  // 00537466 push ebx
    Push(c, c.ebp);  // 00537467 push ebp
    CallAt(c, 0x00124AB0, 0x0053746D);  // 00537468 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 0053746D add esp, 0x10
    if (c.eax != 0) {  // 00537472 jz 0x0053747E
        c.edi = Pop(c);  // 00537474 pop edi
        c.esi = Pop(c);  // 00537475 pop esi
        c.ebp = Pop(c);  // 00537476 pop ebp
        c.eax = 0x1u;  // 00537477 mov eax, 0x01
        c.ebx = Pop(c);  // 0053747C pop ebx
        return Ret(c);  // 0053747D ret
    }
    if (c.ebp <= 0x112414ECu) {  // 00537484 jnbe 0x005374C5
        if (c.ebp != 0x112414ECu) {  // 00537486 jz 0x005374B6
            if (c.ebp != 0xC50394Du) {  // 0053748E jz 0x005374A7
                if (c.ebp != 0xEC275B5u) goto loc_005374CD;  // 00537496 jnz 0x005374CD
                c.eax = c.edi;  // 00537498 mov eax, edi
                c.edi = Pop(c);  // 0053749A pop edi
                c.edx = c.esi;  // 0053749B mov edx, esi
                c.esi = Pop(c);  // 0053749D pop esi
                c.ebp = Pop(c);  // 0053749E pop ebp
                c.ecx = c.ebx;  // 0053749F mov ecx, ebx
                c.ebx = Pop(c);  // 005374A1 pop ebx
                return Jump(c, 0x00536C70);  // 005374A2 jmp 0x00536C70
            }
            c.ecx = c.edi;  // 005374A7 mov ecx, edi
            c.edi = Pop(c);  // 005374A9 pop edi
            c.edx = c.esi;  // 005374AA mov edx, esi
            c.esi = Pop(c);  // 005374AC pop esi
            c.ebp = Pop(c);  // 005374AD pop ebp
            c.eax = c.ebx;  // 005374AE mov eax, ebx
            c.ebx = Pop(c);  // 005374B0 pop ebx
            return Jump(c, 0x00536CA0);  // 005374B1 jmp 0x00536CA0
        }
        c.eax = c.edi;  // 005374B6 mov eax, edi
        c.edi = Pop(c);  // 005374B8 pop edi
        c.edx = c.esi;  // 005374B9 mov edx, esi
        c.esi = Pop(c);  // 005374BB pop esi
        c.ebp = Pop(c);  // 005374BC pop ebp
        c.ecx = c.ebx;  // 005374BD mov ecx, ebx
        c.ebx = Pop(c);  // 005374BF pop ebx
        return Jump(c, 0x00536F40);  // 005374C0 jmp 0x00536F40
    }
    if (c.ebp == 0x3B8FE918u) goto loc_005374D4;  // 005374CB jz 0x005374D4
loc_005374CD:
    c.edi = Pop(c);  // 005374CD pop edi
    c.esi = Pop(c);  // 005374CE pop esi
    c.ebp = Pop(c);  // 005374CF pop ebp
    c.eax = 0u;  // 005374D0 xor eax, eax
    c.ebx = Pop(c);  // 005374D2 pop ebx
    return Ret(c);  // 005374D3 ret
loc_005374D4:
    c.eax = c.edi;  // 005374D4 mov eax, edi
    c.edi = Pop(c);  // 005374D6 pop edi
    c.edx = c.esi;  // 005374D7 mov edx, esi
    c.esi = Pop(c);  // 005374D9 pop esi
    c.ebp = Pop(c);  // 005374DA pop ebp
    c.ecx = c.ebx;  // 005374DB mov ecx, ebx
    c.ebx = Pop(c);  // 005374DD pop ebx
    return Jump(c, 0x00537020);  // 005374DE jmp 0x00537020
}

// LevelScript_kasserine_AnimHandle_GetSet_Lookup (005374F0): a piece of LevelScript_kasserine_AnimHandle_GetSet (+0xA0); unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key asked for the name; calls BroScr_AnimHandle_Lookup, LevelScript_kasserine_AnimHandles_kass_gmctruck_driver, LevelScript_kasserine_AnimHandles_kasserine_drones, LevelScript_kasserine_AnimHandles_kass_m3a1_driver, LevelScript_kasserine_AnimHandles_generic_human
void LevelScript_kasserine_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 005374F0 push ecx
    Push(c, c.esi);  // 005374F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 005374F2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 005374F6 push edi
    c.edi = R32(c.esp + 0x14u);  // 005374F7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 005374FB push edi
    Push(c, c.esi);  // 005374FC push esi
    CallAt(c, 0x00124BE0, 0x00537502);  // 005374FD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00537502 add esp, 0x08
    if (c.eax != 0) goto loc_00537571;  // 00537507 jnz 0x00537571
    if (c.esi <= 0x112414ECu) {  // 0053750F jnbe 0x00537556
        if (c.esi != 0x112414ECu) {  // 00537511 jz 0x00537545
            if (c.esi != 0xC50394Du) {  // 00537519 jz 0x00537534
                if (c.esi != 0xEC275B5u) goto loc_0053755E;  // 00537521 jnz 0x0053755E
                c.edx = 0u;  // 00537523 xor edx, edx
                c.eax = c.esp + 0x8u;  // 00537525 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 00537529 mov ecx, edi
                CallAt(c, 0x00536C70, 0x00537530);  // 0053752B call 0x00536C70
                c.edi = Pop(c);  // 00537530 pop edi
                c.esi = Pop(c);  // 00537531 pop esi
                c.ecx = Pop(c);  // 00537532 pop ecx
                return Ret(c);  // 00537533 ret
            }
            c.edx = 0u;  // 00537534 xor edx, edx
            c.ecx = c.esp + 0x8u;  // 00537536 lea ecx, [esp+0x08]
            c.eax = c.edi;  // 0053753A mov eax, edi
            CallAt(c, 0x00536CA0, 0x00537541);  // 0053753C call 0x00536CA0
            c.edi = Pop(c);  // 00537541 pop edi
            c.esi = Pop(c);  // 00537542 pop esi
            c.ecx = Pop(c);  // 00537543 pop ecx
            return Ret(c);  // 00537544 ret
        }
        c.edx = 0u;  // 00537545 xor edx, edx
        c.eax = c.esp + 0x8u;  // 00537547 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 0053754B mov ecx, edi
        CallAt(c, 0x00536F40, 0x00537552);  // 0053754D call 0x00536F40
        c.edi = Pop(c);  // 00537552 pop edi
        c.esi = Pop(c);  // 00537553 pop esi
        c.ecx = Pop(c);  // 00537554 pop ecx
        return Ret(c);  // 00537555 ret
    }
    if (c.esi == 0x3B8FE918u) goto loc_00537564;  // 0053755C jz 0x00537564
loc_0053755E:
    c.edi = Pop(c);  // 0053755E pop edi
    c.eax = 0u;  // 0053755F xor eax, eax
    c.esi = Pop(c);  // 00537561 pop esi
    c.ecx = Pop(c);  // 00537562 pop ecx
    return Ret(c);  // 00537563 ret
loc_00537564:
    c.edx = 0u;  // 00537564 xor edx, edx
    c.eax = c.esp + 0x8u;  // 00537566 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 0053756A mov ecx, edi
    CallAt(c, 0x00537020, 0x00537571);  // 0053756C call 0x00537020
loc_00537571:
    c.edi = Pop(c);  // 00537571 pop edi
    c.esi = Pop(c);  // 00537572 pop esi
    c.ecx = Pop(c);  // 00537573 pop ecx
    return Ret(c);  // 00537574 ret
}

// BroLvl_kasserine_ObjectivesDone (00537940): objectives marked "done" (FUN_00532f00, 0x9222BC); the texts done; calls FUN_00532f00, ScriptString_FromText, ScriptString_Release; the script interface's 0x9222BC; a loop; an SEH frame
void BroLvl_kasserine_ObjectivesDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00537940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00537946 push 0xFFFFFFFF
    Push(c, 0x349C38u);  // 00537948 push 0x349C38
    Push(c, c.eax);  // 0053794D push eax
    c.eax = R32(0x921E04u);  // 0053794E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00537953 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0053795A mov cl, byte ptr [eax+0x84D]
    c.esp = c.esp - 0x8u;  // 00537960 sub esp, 0x08
    Push(c, c.ebx);  // 00537963 push ebx
    c.ebx = 0u;  // 00537964 xor ebx, ebx
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.esi);  // 00537968 push esi
    if (ua == ub) goto loc_00537A01;  // 00537969 jz 0x00537A01
    c.ecx = R32(c.eax + 0x87Cu);  // 0053796F mov ecx, [eax+0x87C]
    c.edx = 0x2u;  // 00537975 mov edx, 0x02
    if (c.ecx == c.edx) {  // 0053797C jnz 0x00537998
        W32(c.eax + 0x948u, c.edx);  // 0053797E mov [eax+0x948], edx
        c.eax = R32(0x921E04u);  // 00537984 mov eax, [0x00921E04]
        W32(c.eax + 0x91Cu, 0x1u);  // 00537989 mov dword ptr [eax+0x91C], 0x01
        goto loc_00537A6F;  // 00537993 jmp 0x00537A6F
    }
    if (c.ecx == 0x3u) {  // 0053799B jnz 0x005379AC
        W32(c.eax + 0x948u, 0x4u);  // 0053799D mov dword ptr [eax+0x948], 0x04
        goto loc_00537A6F;  // 005379A7 jmp 0x00537A6F
    }
    if (c.ecx != 0x4u) goto loc_005379C0;  // 005379AF jnz 0x005379C0
loc_005379B1:
    W32(c.eax + 0x948u, 0x6u);  // 005379B1 mov dword ptr [eax+0x948], 0x06
    goto loc_00537A6F;  // 005379BB jmp 0x00537A6F
loc_005379C0:
    if (c.ecx == 0x5u) {  // 005379C3 jnz 0x005379E0
        W32(c.eax + 0x948u, 0x7u);  // 005379C5 mov dword ptr [eax+0x948], 0x07
        c.ecx = R32(0x921E04u);  // 005379CF mov ecx, [0x00921E04]
        W32(c.ecx + 0x91Cu, c.edx);  // 005379D5 mov [ecx+0x91C], edx
        goto loc_00537A6F;  // 005379DB jmp 0x00537A6F
    }
    if (c.ecx != 0x6u) goto loc_00537A74;  // 005379E3 jnz 0x00537A74
    W32(c.eax + 0x948u, 0x9u);  // 005379E9 mov dword ptr [eax+0x948], 0x09
    c.edx = R32(0x921E04u);  // 005379F3 mov edx, [0x00921E04]
    W32(c.edx + 0x91Cu, c.ebx);  // 005379F9 mov [edx+0x91C], ebx
    goto loc_00537A6F;  // 005379FF jmp 0x00537A6F
loc_00537A01:
    c.ecx = R32(c.eax + 0x89Cu);  // 00537A01 mov ecx, [eax+0x89C]
    if (c.ecx == c.ebx) goto loc_00537A74;  // 00537A09 jz 0x00537A74
    c.ecx = c.ecx + 0xFFFFFFFEu;  // 00537A0B add ecx, 0xFFFFFFFE
    if (c.ecx > 0x5u) goto loc_00537A74;  // 00537A11 jnbe 0x00537A74
    switch (R32(c.ecx * 4 + 0x537AFCu)) {  // 00537A13 jmp [ecx*4+0x537AFC]
    case 0x537A1Au: goto loc_00537A1A;
    case 0x537A22u: goto loc_00537A22;
    case 0x5379B1u: goto loc_005379B1;
    case 0x537A2Eu: goto loc_00537A2E;
    case 0x537A3Au: goto loc_00537A3A;
    case 0x537A55u: goto loc_00537A55;
    default: return Jump(c, R32(c.ecx * 4 + 0x537AFCu));
    }
loc_00537A1A:
    W32(c.eax + 0x948u, c.ebx);  // 00537A1A mov [eax+0x948], ebx
    goto loc_00537A6F;  // 00537A20 jmp 0x00537A6F
loc_00537A22:
    W32(c.eax + 0x948u, 0x2u);  // 00537A22 mov dword ptr [eax+0x948], 0x02
    goto loc_00537A6F;  // 00537A2C jmp 0x00537A6F
loc_00537A2E:
    W32(c.eax + 0x948u, 0x7u);  // 00537A2E mov dword ptr [eax+0x948], 0x07
    goto loc_00537A6F;  // 00537A38 jmp 0x00537A6F
loc_00537A3A:
    W32(c.eax + 0x948u, 0x7u);  // 00537A3A mov dword ptr [eax+0x948], 0x07
    c.eax = R32(0x921E04u);  // 00537A44 mov eax, [0x00921E04]
    W32(c.eax + 0x91Cu, 0x2u);  // 00537A49 mov dword ptr [eax+0x91C], 0x02
    goto loc_00537A6F;  // 00537A53 jmp 0x00537A6F
loc_00537A55:
    W32(c.eax + 0x948u, 0x9u);  // 00537A55 mov dword ptr [eax+0x948], 0x09
    c.ecx = R32(0x921E04u);  // 00537A5F mov ecx, [0x00921E04]
    W32(c.ecx + 0x91Cu, 0x1u);  // 00537A65 mov dword ptr [ecx+0x91C], 0x01
loc_00537A6F:
    c.eax = R32(0x921E04u);  // 00537A6F mov eax, [0x00921E04]
loc_00537A74:
    c.eax = R32(c.eax + 0x948u);  // 00537A74 mov eax, [eax+0x948]
    c.edx = 0u;  // 00537A7A xor edx, edx
    c.esi = 0u;  // 00537A7C xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00537A80 setnle dl
    c.eax = c.edx;  // 00537A83 mov eax, edx
    if (c.eax == c.ebx) goto loc_00537AE9;  // 00537A87 jz 0x00537AE9
    c.esp = c.esp;  // 00537A89 lea esp, [esp]
loc_00537A90:
    Push(c, c.ecx);  // 00537A90 push ecx
    c.eax = c.esp;  // 00537A91 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00537A93 mov [esp+0x10], esp
    Push(c, c.esi);  // 00537A97 push esi
    W32(c.eax, 0xFFFFFFFFu);  // 00537A98 mov dword ptr [eax], 0xFFFFFFFF
    CallAt(c, 0x00532F00, 0x00537AA3);  // 00537A9E call 0x00532F00
    c.esp = c.esp + 0x8u;  // 00537AA3 add esp, 0x08
    Push(c, 0x83AE34u);  // 00537AA6 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00537AAB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00537AB4);  // 00537AAF call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00537AB4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00537AB8 push eax
    Push(c, c.esi);  // 00537AB9 push esi
    W32(c.esp + 0x20u, c.ebx);  // 00537ABA mov [esp+0x20], ebx
    CallAt(c, R32(0x9222BCu), 0x00537AC4);  // 00537ABE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00537AC4 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00537AC7 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00537ACB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00537AD8);  // 00537AD3 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00537AD8 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x948u);  // 00537ADE mov eax, [ecx+0x948]
    c.esi = c.esi + 1u;  // 00537AE4 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00537A90;  // 00537AE7 jl 0x00537A90
loc_00537AE9:
    c.ecx = R32(c.esp + 0x10u);  // 00537AE9 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00537AED pop esi
    W32(c.fs_base, c.ecx);  // 00537AEE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00537AF5 pop ebx
    c.esp = c.esp + 0x14u;  // 00537AF6 add esp, 0x14
    return Ret(c);  // 00537AF9 ret
}

// BroLvl_kasserine_ObjectiveActive (00537BF0): objective <n> made "active" at an entity's position (0x9221C4, 0x922B20, 0x9222AC); the texts objective, active; calls ScrString_AppendInt, ScriptString_Release, ScriptString_FromText, FUN_00532f00; the script interface's 0x9221C4, 0x922B20, 0x9222AC, 0x9222D0; an SEH frame
void BroLvl_kasserine_ObjectiveActive(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00537BF0 push 0xFFFFFFFF
    Push(c, 0x349C6Cu);  // 00537BF2 push 0x349C6C
    c.eax = R32(c.fs_base);  // 00537BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00537BFD push eax
    W32(c.fs_base, c.esp);  // 00537BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00537C05 sub esp, 0x24
    c.eax = R32(0x921E04u);  // 00537C08 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x948u);  // 00537C0D mov ecx, [eax+0x948]
    Push(c, c.esi);  // 00537C13 push esi
    Push(c, c.ecx);  // 00537C14 push ecx
    c.edx = c.esp + 0x10u;  // 00537C15 lea edx, [esp+0x10]
    Push(c, 0x82DC78u);  // 00537C19 push 0x82DC78
    Push(c, c.edx);  // 00537C1E push edx
    CallAt(c, 0x0011A7D0, 0x00537C24);  // 00537C1F call 0x0011A7D0
    Push(c, 0x0u);  // 00537C24 push 0x00
    Push(c, 0x0u);  // 00537C26 push 0x00
    Push(c, 0x0u);  // 00537C28 push 0x00
    Push(c, 0xD786B4Cu);  // 00537C2A push 0xD786B4C
    Push(c, c.eax);  // 00537C2F push eax
    W32(c.esp + 0x50u, 0x0u);  // 00537C30 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x00537C3E);  // 00537C38 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00537C3E add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00537C41 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00537C45 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00537C47 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00537C54);  // 00537C4F call 0x0011D640
    Push(c, 0x82DFEBu);  // 00537C54 push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 00537C59 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00537C62);  // 00537C5D call 0x0011EB50
    Push(c, 0x83AECCu);  // 00537C62 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00537C67 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0x1u);  // 00537C6B mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x00537C78);  // 00537C73 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00537C78 lea eax, [esp+0x1C]
    Push(c, c.esi);  // 00537C7C push esi
    Push(c, c.eax);  // 00537C7D push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00537C7E mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x922B20u), 0x00537C89);  // 00537C83 call [0x00922B20]
    c.edx = R32(c.eax);  // 00537C89 mov edx, [eax]
    c.ecx = R32(0x921E04u);  // 00537C8B mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x948u);  // 00537C91 mov ecx, [ecx+0x948]
    W32(c.esp + 0x18u, c.edx);  // 00537C97 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x4u);  // 00537C9B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00537C9E mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 00537CA1 mov [esp+0x1C], edx
    c.edx = c.esp + 0x18u;  // 00537CA5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00537CA9 push edx
    W32(c.esp + 0x24u, c.eax);  // 00537CAA mov [esp+0x24], eax
    c.eax = c.esp + 0x14u;  // 00537CAE lea eax, [esp+0x14]
    Push(c, c.eax);  // 00537CB2 push eax
    c.edx = c.esp + 0x14u;  // 00537CB3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00537CB7 push edx
    Push(c, c.ecx);  // 00537CB8 push ecx
    CallAt(c, R32(0x9222ACu), 0x00537CBF);  // 00537CB9 call [0x009222AC]
    c.esp = c.esp + 0x18u;  // 00537CBF add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00537CC2 lea ecx, [esp+0x04]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00537CC6 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00537CD0);  // 00537CCB call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00537CD0 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00537CD4 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00537CE1);  // 00537CDC call 0x0011D640
    c.eax = R32(0x921E04u);  // 00537CE1 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x91Cu);  // 00537CE6 mov ecx, [eax+0x91C]
    c.edx = R32(c.eax + 0x948u);  // 00537CEC mov edx, [eax+0x948]
    Push(c, c.ecx);  // 00537CF2 push ecx
    Push(c, c.edx);  // 00537CF3 push edx
    CallAt(c, 0x00532F00, 0x00537CF9);  // 00537CF4 call 0x00532F00
    c.eax = R32(0x921E04u);  // 00537CF9 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x948u);  // 00537CFE mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 00537D04 push ecx
    CallAt(c, R32(0x9222D0u), 0x00537D0B);  // 00537D05 call [0x009222D0]
    c.edx = R32(c.esp + 0x44u);  // 00537D0B mov edx, [esp+0x44]
    c.eax = R32(0x921E04u);  // 00537D0F mov eax, [0x00921E04]
    c.ecx = R32(c.esp + 0x34u);  // 00537D14 mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 00537D18 add esp, 0x0C
    W32(c.eax + 0x8A4u, c.edx);  // 00537D1B mov [eax+0x8A4], edx
    c.esi = Pop(c);  // 00537D21 pop esi
    W32(c.fs_base, c.ecx);  // 00537D22 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 00537D29 add esp, 0x30
    return Ret(c);  // 00537D2C ret
}

// BroLvl_kasserine_SubObjective (00537D30): a subobjective name built and set (FUN_00532f00); the texts subobjective; calls ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Assign, ScriptString_Release, ScriptString_Concat, FUN_00532f00; the script interface's 0x9221C4, 0x922B20, 0x9222CC, 0x9222D4, 0x9222D0; an SEH frame
void BroLvl_kasserine_SubObjective(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00537D30 push 0xFFFFFFFF
    Push(c, 0x349C96u);  // 00537D32 push 0x349C96
    c.eax = R32(c.fs_base);  // 00537D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00537D3D push eax
    W32(c.fs_base, c.esp);  // 00537D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00537D45 sub esp, 0x24
    c.eax = R32(0x921E04u);  // 00537D48 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x948u);  // 00537D4D mov ecx, [eax+0x948]
    Push(c, c.esi);  // 00537D53 push esi
    Push(c, c.ecx);  // 00537D54 push ecx
    c.edx = c.esp + 0x8u;  // 00537D55 lea edx, [esp+0x08]
    Push(c, 0x802A80u);  // 00537D59 push 0x802A80
    Push(c, c.edx);  // 00537D5E push edx
    CallAt(c, 0x0011A7D0, 0x00537D64);  // 00537D5F call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 00537D64 push 0x82B1B8
    c.eax = c.esp + 0x14u;  // 00537D69 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00537D6D push eax
    c.ecx = c.esp + 0x20u;  // 00537D6E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00537D72 push ecx
    W32(c.esp + 0x48u, 0x0u);  // 00537D73 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EEC0, 0x00537D80);  // 00537D7B call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 00537D80 add esp, 0x18
    Push(c, c.eax);  // 00537D83 push eax
    c.ecx = c.esp + 0x8u;  // 00537D84 lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00537D88 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D600, 0x00537D92);  // 00537D8D call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00537D92 lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00537D96 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00537DA0);  // 00537D9B call 0x0011D640
    c.edx = R32(0x921E04u);  // 00537DA0 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x91Cu);  // 00537DA6 mov eax, [edx+0x91C]
    Push(c, c.eax);  // 00537DAC push eax
    c.ecx = c.esp + 0xCu;  // 00537DAD lea ecx, [esp+0x0C]
    Push(c, 0x82DFEBu);  // 00537DB1 push 0x82DFEB
    Push(c, c.ecx);  // 00537DB6 push ecx
    CallAt(c, 0x0011A7D0, 0x00537DBC);  // 00537DB7 call 0x0011A7D0
    c.edx = c.esp + 0x14u;  // 00537DBC lea edx, [esp+0x14]
    Push(c, c.edx);  // 00537DC0 push edx
    c.eax = c.esp + 0x14u;  // 00537DC1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00537DC5 push eax
    c.ecx = c.esp + 0x20u;  // 00537DC6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00537DCA push ecx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00537DCB mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011E340, 0x00537DD5);  // 00537DD0 call 0x0011E340
    Push(c, 0x0u);  // 00537DD5 push 0x00
    Push(c, 0x0u);  // 00537DD7 push 0x00
    Push(c, 0x0u);  // 00537DD9 push 0x00
    Push(c, 0xD786B4Cu);  // 00537DDB push 0xD786B4C
    Push(c, c.eax);  // 00537DE0 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00537DE1 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00537DEC);  // 00537DE6 call [0x009221C4]
    c.esp = c.esp + 0x2Cu;  // 00537DEC add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 00537DEF lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00537DF3 mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00537DF5 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00537DFF);  // 00537DFA call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 00537DFF lea edx, [esp+0x1C]
    Push(c, c.esi);  // 00537E03 push esi
    Push(c, c.edx);  // 00537E04 push edx
    CallAt(c, R32(0x922B20u), 0x00537E0B);  // 00537E05 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00537E0B mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00537E0D mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00537E11 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 00537E14 mov ecx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.edx);  // 00537E1A mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00537E1E mov eax, [eax+0x08]
    c.edx = c.esp + 0x18u;  // 00537E21 lea edx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 00537E25 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x948u);  // 00537E29 mov eax, [ecx+0x948]
    Push(c, c.edx);  // 00537E2F push edx
    Push(c, c.eax);  // 00537E30 push eax
    CallAt(c, R32(0x9222CCu), 0x00537E37);  // 00537E31 call [0x009222CC]
    c.eax = R32(0x921E04u);  // 00537E37 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x948u);  // 00537E3C mov eax, [eax+0x948]
    Push(c, c.eax);  // 00537E42 push eax
    CallAt(c, R32(0x9222D4u), 0x00537E49);  // 00537E43 call [0x009222D4]
    c.eax = R32(0x921E04u);  // 00537E49 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x91Cu);  // 00537E4E mov ecx, [eax+0x91C]
    c.edx = R32(c.eax + 0x948u);  // 00537E54 mov edx, [eax+0x948]
    Push(c, c.ecx);  // 00537E5A push ecx
    Push(c, c.edx);  // 00537E5B push edx
    CallAt(c, 0x00532F00, 0x00537E61);  // 00537E5C call 0x00532F00
    c.eax = R32(0x921E04u);  // 00537E61 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x948u);  // 00537E66 mov eax, [eax+0x948]
    Push(c, c.eax);  // 00537E6C push eax
    CallAt(c, R32(0x9222D0u), 0x00537E73);  // 00537E6D call [0x009222D0]
    c.ecx = R32(c.esp + 0x58u);  // 00537E73 mov ecx, [esp+0x58]
    c.edx = R32(0x921E04u);  // 00537E77 mov edx, [0x00921E04]
    W32(c.edx + 0x8A4u, c.ecx);  // 00537E7D mov [edx+0x8A4], ecx
    c.esp = c.esp + 0x20u;  // 00537E83 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 00537E86 lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00537E8A mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00537E94);  // 00537E8F call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 00537E94 lea ecx, [esp+0x04]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00537E98 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00537EA5);  // 00537EA0 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00537EA5 mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 00537EA9 pop esi
    W32(c.fs_base, c.ecx);  // 00537EAA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 00537EB1 add esp, 0x30
    return Ret(c);  // 00537EB4 ret
}

// BroLvl_kasserine_KeyStringCall9224F4 (0053AF90): a key table string read and passed to 0x9224F4; calls ScrIface_Jump9E8, ScriptKeyTable_GetString; the script interface's 0x9224F4
void BroLvl_kasserine_KeyStringCall9224F4(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0053AF90 sub esp, 0x18
    c.xmm[0] = X86Xmm{};  // 0053AF93 xorps xmm0, xmm0
    Push(c, c.esi);  // 0053AF96 push esi
    c.esi = R32(c.esp + 0x20u);  // 0053AF97 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0053AF9B push esi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0053AF9C movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0053AFA2 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0053AFA8 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0053AFAE movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0053AFB4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0053AFBA movss [esp+0x1C], xmm0
    CallAt(c, 0x0011DB20, 0x0053AFC5);  // 0053AFC0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0053AFC5 add esp, 0x04
    if (c.eax == 0) {  // 0053AFCA jnz 0x0053AFD1
        c.eax = 0x922E94u;  // 0053AFCC mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 0053AFD1 push 0x31A2EBC9
    c.ecx = c.eax;  // 0053AFD6 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0053AFDD);  // 0053AFD8 call 0x00458DA0
    Push(c, 0x0u);  // 0053AFDD push 0x00
    c.ecx = c.esp + 0x8u;  // 0053AFDF lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0053AFE3 push ecx
    c.edx = c.esp + 0x18u;  // 0053AFE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0053AFE8 push edx
    Push(c, c.eax);  // 0053AFE9 push eax
    c.eax = R32(0x921E04u);  // 0053AFEA mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x898u);  // 0053AFEF mov ecx, [eax+0x898]
    Push(c, c.ecx);  // 0053AFF5 push ecx
    Push(c, c.esi);  // 0053AFF6 push esi
    CallAt(c, R32(0x9224F4u), 0x0053AFFD);  // 0053AFF7 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0053AFFD add esp, 0x18
    c.esi = Pop(c);  // 0053B000 pop esi
    c.esp = c.esp + 0x18u;  // 0053B001 add esp, 0x18
    return Ret(c);  // 0053B004 ret
}

// BroLvl_kasserine_FriendlyChainTriggers (0053B080): the texts trigger_friendlychain, kass_friendly_chain_triggers; calls ScriptString_FromRep, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_script_chain, ScriptString_Assign, ScriptString_Copy, BroScr_GetFriendlyChainTriggers, Scr_Free; a loop; an SEH frame
void BroLvl_kasserine_FriendlyChainTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B080 push 0xFFFFFFFF
    Push(c, 0x349F26u);  // 0053B082 push 0x349F26
    c.eax = R32(c.fs_base);  // 0053B087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B08D push eax
    W32(c.fs_base, c.esp);  // 0053B08E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0053B095 sub esp, 0x18
    Push(c, c.ebx);  // 0053B098 push ebx
    c.ebx = 0u;  // 0053B099 xor ebx, ebx
    Push(c, c.esi);  // 0053B09B push esi
    W32(c.esp + 0x14u, c.ebx);  // 0053B09C mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0053B0A0 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0053B0A4 mov [esp+0x1C], ebx
    Push(c, c.ebx);  // 0053B0A8 push ebx
    c.ecx = c.esp + 0xCu;  // 0053B0A9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053B0AD mov [esp+0x2C], ebx
    CallAt(c, 0x0011D5D0, 0x0053B0B6);  // 0053B0B1 call 0x0011D5D0
    Push(c, 0x839E3Cu);  // 0053B0B6 push 0x839E3C
    c.ecx = c.esp + 0x10u;  // 0053B0BB lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0053B0BF mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x0053B0C9);  // 0053B0C4 call 0x0011EB50
    Push(c, c.ebx);  // 0053B0C9 push ebx
    c.ecx = c.esp + 0x18u;  // 0053B0CA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0053B0CE push ecx
    c.eax = 0xA106E9BDu;  // 0053B0CF mov eax, 0xA106E9BD
    Push(c, c.eax);  // 0053B0D4 push eax
    c.edx = c.esp + 0x18u;  // 0053B0D5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0053B0D9 push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0053B0DA mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F5D0, 0x0053B0E4);  // 0053B0DF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0053B0E4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0053B0E7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0053B0EB mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0053B0F5);  // 0053B0F0 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0053B0F5 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0053B0F9 xor eax, eax
    c.esi = 0u;  // 0053B0FB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053B0FF setnle al
    if (c.eax == c.ebx) goto loc_0053B171;  // 0053B104 jz 0x0053B171
loc_0053B106:
    if (c.esi < c.ecx) {  // 0053B108 jnb 0x0053B113
        c.eax = R32(c.esp + 0x14u);  // 0053B10A mov eax, [esp+0x14]
        c.ecx = c.eax + c.esi * 4;  // 0053B10E lea ecx, [eax+esi*4]
        goto loc_0053B12B;  // 0053B111 jmp 0x0053B12B
    }
    c.eax = c.esi + 0x1u;  // 0053B113 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0053B116 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0053B119 push ecx
    Push(c, c.eax);  // 0053B11A push eax
    c.ecx = c.esp + 0x1Cu;  // 0053B11B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0053B124);  // 0053B11F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0053B124 mov edx, [esp+0x14]
    c.ecx = c.edx + c.esi * 4;  // 0053B128 lea ecx, [edx+esi*4]
loc_0053B12B:
    Push(c, c.ecx);  // 0053B12B push ecx
    c.ecx = R32(c.ecx);  // 0053B12C mov ecx, [ecx]
    c.eax = c.esp;  // 0053B12E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0053B130 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0053B134 mov [eax], ecx
    CallAt(c, 0x001901E0, 0x0053B13B);  // 0053B136 call 0x001901E0
    c.esp = c.esp + 0x4u;  // 0053B13B add esp, 0x04
    Push(c, c.eax);  // 0053B13E push eax
    c.ecx = c.esp + 0xCu;  // 0053B13F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D600, 0x0053B148);  // 0053B143 call 0x0011D600
    Push(c, c.ecx);  // 0053B148 push ecx
    c.edx = c.esp + 0xCu;  // 0053B149 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0053B14D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0053B14F mov [esp+0x10], esp
    Push(c, c.edx);  // 0053B153 push edx
    CallAt(c, 0x0011D5E0, 0x0053B159);  // 0053B154 call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x0053B15E);  // 0053B159 call 0x001A7A00
    c.ecx = R32(c.esp + 0x20u);  // 0053B15E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0053B162 add esp, 0x04
    c.esi = c.esi + 1u;  // 0053B165 inc esi
    c.eax = 0u;  // 0053B166 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0053B16A setl al
    if (c.eax != c.ebx) goto loc_0053B106;  // 0053B16F jnz 0x0053B106
loc_0053B171:
    Push(c, 0x802D80u);  // 0053B171 push 0x802D80
    c.ecx = c.esp + 0x10u;  // 0053B176 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053B17F);  // 0053B17A call 0x0011EB50
    Push(c, c.ebx);  // 0053B17F push ebx
    c.ecx = c.esp + 0x18u;  // 0053B180 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0053B184 push ecx
    c.eax = 0x2D36ED4Eu;  // 0053B185 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0053B18A push eax
    c.edx = c.esp + 0x18u;  // 0053B18B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0053B18F push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0053B190 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F5D0, 0x0053B19A);  // 0053B195 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0053B19A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0053B19D lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0053B1A1 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0053B1AB);  // 0053B1A6 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0053B1AB mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0053B1AF xor eax, eax
    c.esi = 0u;  // 0053B1B1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053B1B5 setnle al
    if (c.eax == c.ebx) goto loc_0053B22B;  // 0053B1BA jz 0x0053B22B
    c.esp = c.esp;  // 0053B1BC lea esp, [esp]
loc_0053B1C0:
    if (c.esi < c.ecx) {  // 0053B1C2 jnb 0x0053B1CD
        c.eax = R32(c.esp + 0x14u);  // 0053B1C4 mov eax, [esp+0x14]
        c.ecx = c.eax + c.esi * 4;  // 0053B1C8 lea ecx, [eax+esi*4]
        goto loc_0053B1E5;  // 0053B1CB jmp 0x0053B1E5
    }
    c.eax = c.esi + 0x1u;  // 0053B1CD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0053B1D0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0053B1D3 push ecx
    Push(c, c.eax);  // 0053B1D4 push eax
    c.ecx = c.esp + 0x1Cu;  // 0053B1D5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0053B1DE);  // 0053B1D9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0053B1DE mov edx, [esp+0x14]
    c.ecx = c.edx + c.esi * 4;  // 0053B1E2 lea ecx, [edx+esi*4]
loc_0053B1E5:
    Push(c, c.ecx);  // 0053B1E5 push ecx
    c.ecx = R32(c.ecx);  // 0053B1E6 mov ecx, [ecx]
    c.eax = c.esp;  // 0053B1E8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053B1EA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053B1EE mov [eax], ecx
    CallAt(c, 0x001901E0, 0x0053B1F5);  // 0053B1F0 call 0x001901E0
    c.esp = c.esp + 0x4u;  // 0053B1F5 add esp, 0x04
    Push(c, c.eax);  // 0053B1F8 push eax
    c.ecx = c.esp + 0xCu;  // 0053B1F9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D600, 0x0053B202);  // 0053B1FD call 0x0011D600
    Push(c, c.ecx);  // 0053B202 push ecx
    c.edx = c.esp + 0xCu;  // 0053B203 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0053B207 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053B209 mov [esp+0x14], esp
    Push(c, c.edx);  // 0053B20D push edx
    CallAt(c, 0x0011D5E0, 0x0053B213);  // 0053B20E call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x0053B218);  // 0053B213 call 0x001A7A00
    c.ecx = R32(c.esp + 0x20u);  // 0053B218 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0053B21C add esp, 0x04
    c.esi = c.esi + 1u;  // 0053B21F inc esi
    c.eax = 0u;  // 0053B220 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0053B224 setl al
    if (c.eax != c.ebx) goto loc_0053B1C0;  // 0053B229 jnz 0x0053B1C0
loc_0053B22B:
    c.ecx = c.esp + 0x8u;  // 0053B22B lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053B22F mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0053B238);  // 0053B233 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0053B238 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053B23E mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 0053B246 jz 0x0053B251
        Push(c, c.eax);  // 0053B248 push eax
        CallAt(c, 0x002F5E10, 0x0053B24E);  // 0053B249 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053B24E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0053B251 mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 0053B255 pop esi
    W32(c.fs_base, c.ecx);  // 0053B256 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053B25D pop ebx
    c.esp = c.esp + 0x24u;  // 0053B25E add esp, 0x24
    return Ret(c);  // 0053B261 ret
}

// BroLvl_kasserine_Loop53B360 (0053B360): a piece of FUN_0053b270 (+0xF0); a loop of FUN_0053b270; a loop
void BroLvl_kasserine_Loop53B360(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0053B360 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 0053B364 mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_0053B382;  // 0053B369 jz 0x0053B382
    goto loc_0053B370;  // 0053B36B jmp 0x0053B370
loc_0053B370:
    c.eax = R32(c.ecx + 0x8u);  // 0053B370 mov eax, [ecx+0x08]
    if (c.eax != 0) {  // 0053B375 jz 0x0053B37B
        c.eax = c.eax - 1u;  // 0053B377 dec eax
        W32(c.ecx + 0x8u, c.eax);  // 0053B378 mov [ecx+0x08], eax
    }
    c.eax = R32(c.ecx + 0x8u);  // 0053B37B mov eax, [ecx+0x08]
    if (c.eax != 0) goto loc_0053B370;  // 0053B380 jnz 0x0053B370
loc_0053B382:
    return Ret(c);  // 0053B382 ret
}

// BroLvl_kasserine_Loop53B36D (0053B36D): a piece of FUN_0053b270 (+0xFD); a loop of FUN_0053b270; a loop
void BroLvl_kasserine_Loop53B36D(X86Context& c) {
    c.ecx = c.ecx;  // 0053B36D lea ecx, [ecx]
loc_0053B370:
    c.eax = R32(c.ecx + 0x8u);  // 0053B370 mov eax, [ecx+0x08]
    if (c.eax != 0) {  // 0053B375 jz 0x0053B37B
        c.eax = c.eax - 1u;  // 0053B377 dec eax
        W32(c.ecx + 0x8u, c.eax);  // 0053B378 mov [ecx+0x08], eax
    }
    c.eax = R32(c.ecx + 0x8u);  // 0053B37B mov eax, [ecx+0x08]
    if (c.eax != 0) goto loc_0053B370;  // 0053B380 jnz 0x0053B370
    return Ret(c);  // 0053B382 ret
}

// BroLvl_kasserine_PutGunsInHand (0053B390): each entity of an array with hasweapon given its gun (BroScr_PutGunInHand); calls DynArray_Resize, ScrField_hasweapon, BroScr_PutGunInHand, Scr_Free; a loop; an SEH frame
void BroLvl_kasserine_PutGunsInHand(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B390 push 0xFFFFFFFF
    Push(c, 0x349F52u);  // 0053B392 push 0x349F52
    c.eax = R32(c.fs_base);  // 0053B397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B39D push eax
    W32(c.fs_base, c.esp);  // 0053B39E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0053B3A5 push ecx
    Push(c, c.ebx);  // 0053B3A6 push ebx
    Push(c, c.ebp);  // 0053B3A7 push ebp
    Push(c, c.esi);  // 0053B3A8 push esi
    Push(c, c.edi);  // 0053B3A9 push edi
    c.ebp = R32(c.esp + 0x30u);  // 0053B3AA mov ebp, [esp+0x30]
    c.edi = 0u;  // 0053B3AE xor edi, edi
    c.eax = 0u;  // 0053B3B0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edi)) ? 1u : 0u);  // 0053B3B4 setnle al
    W32(c.esp + 0x1Cu, c.edi);  // 0053B3B7 mov [esp+0x1C], edi
    if (c.eax == c.edi) goto loc_0053B45B;  // 0053B3BD jz 0x0053B45B
    c.esi = 0x1u;  // 0053B3C3 mov esi, 0x01
loc_0053B3C8:
    c.eax = c.esi - 0x1u;  // 0053B3C8 lea eax, [esi-0x01]
    if (c.eax < c.ebp) {  // 0053B3CD jnb 0x0053B3D8
        c.eax = R32(c.esp + 0x28u);  // 0053B3CF mov eax, [esp+0x28]
        c.ebx = c.edi + c.eax * 1;  // 0053B3D3 lea ebx, [edi+eax*1]
        goto loc_0053B3F1;  // 0053B3D6 jmp 0x0053B3F1
    }
    c.ecx = c.esi + 0x3u;  // 0053B3D8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0053B3DB push ecx
    Push(c, c.esi);  // 0053B3DC push esi
    c.ecx = c.esp + 0x30u;  // 0053B3DD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0053B3E6);  // 0053B3E1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0053B3E6 mov edx, [esp+0x28]
    c.ebp = R32(c.esp + 0x30u);  // 0053B3EA mov ebp, [esp+0x30]
    c.ebx = c.edi + c.edx * 1;  // 0053B3EE lea ebx, [edi+edx*1]
loc_0053B3F1:
    Push(c, c.ecx);  // 0053B3F1 push ecx
    c.eax = c.ebx;  // 0053B3F2 mov eax, ebx
    c.eax = R32(c.eax);  // 0053B3F4 mov eax, [eax]
    c.ecx = c.esp;  // 0053B3F6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053B3F8 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0053B3FC mov [ecx], eax
    CallAt(c, 0x001951F0, 0x0053B403);  // 0053B3FE call 0x001951F0
    W32(c.eax, 0x0u);  // 0053B403 mov dword ptr [eax], 0x00
    c.eax = c.esi - 0x1u;  // 0053B409 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 0053B40C add esp, 0x04
    if (c.eax >= c.ebp) {  // 0053B411 jb 0x0053B42C
        c.ecx = c.esi + 0x3u;  // 0053B413 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0053B416 push ecx
        Push(c, c.esi);  // 0053B417 push esi
        c.ecx = c.esp + 0x30u;  // 0053B418 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0053B421);  // 0053B41C call 0x00015A90
        c.edx = R32(c.esp + 0x28u);  // 0053B421 mov edx, [esp+0x28]
        c.ebp = R32(c.esp + 0x30u);  // 0053B425 mov ebp, [esp+0x30]
        c.ebx = c.edi + c.edx * 1;  // 0053B429 lea ebx, [edi+edx*1]
    }
    c.eax = 0x36B1A5u;  // 0053B42C mov eax, 0x36B1A5
    Push(c, c.eax);  // 0053B431 push eax
    Push(c, c.ecx);  // 0053B432 push ecx
    c.ecx = R32(c.ebx);  // 0053B433 mov ecx, [ebx]
    c.eax = c.esp;  // 0053B435 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0053B437 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0053B43B mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x0053B442);  // 0053B43D call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0053B442 add esp, 0x08
    c.esi = c.esi + 1u;  // 0053B445 inc esi
    c.eax = 0u;  // 0053B446 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0053B448 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0053B44B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 0053B450 setl al
    if (c.eax != 0) goto loc_0053B3C8;  // 0053B455 jnz 0x0053B3C8
loc_0053B45B:
    c.eax = R32(c.esp + 0x28u);  // 0053B45B mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0053B461 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 0053B469 jz 0x0053B474
        Push(c, c.eax);  // 0053B46B push eax
        CallAt(c, 0x002F5E10, 0x0053B471);  // 0053B46C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053B471 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0053B474 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0053B478 pop edi
    c.esi = Pop(c);  // 0053B479 pop esi
    c.ebp = Pop(c);  // 0053B47A pop ebp
    W32(c.fs_base, c.ecx);  // 0053B47B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053B482 pop ebx
    c.esp = c.esp + 0x10u;  // 0053B483 add esp, 0x10
    return Ret(c);  // 0053B486 ret
}

// BroLvl_kasserine_StartThreadsLoop (0053B860): a piece of FUN_0053b780 (+0xE0); a thread for each entity of an array; calls DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_StartThreadsLoop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0053B860 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0053B866 push 0xFFFFFFFF
    Push(c, 0x349F90u);  // 0053B868 push 0x349F90
    Push(c, c.eax);  // 0053B86D push eax
    W32(c.fs_base, c.esp);  // 0053B86E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0053B875 push ebx
    Push(c, c.ebp);  // 0053B876 push ebp
    Push(c, c.esi);  // 0053B877 push esi
    Push(c, c.edi);  // 0053B878 push edi
    c.ebx = R32(c.esp + 0x2Cu);  // 0053B879 mov ebx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 0053B87D mov ebp, [esp+0x24]
    c.esi = 0u;  // 0053B881 xor esi, esi
    c.eax = 0u;  // 0053B883 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 0053B887 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0053B88A mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0053B8F5;  // 0053B890 jz 0x0053B8F5
loc_0053B892:
    if (c.esi >= c.ebx) {  // 0053B894 jb 0x0053B8AF
        c.eax = c.esi + 0x1u;  // 0053B896 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0053B899 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0053B89C push ecx
        Push(c, c.eax);  // 0053B89D push eax
        c.ecx = c.esp + 0x2Cu;  // 0053B89E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0053B8A7);  // 0053B8A2 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 0053B8A7 mov ebp, [esp+0x24]
        c.ebx = R32(c.esp + 0x2Cu);  // 0053B8AB mov ebx, [esp+0x2C]
    }
    c.edi = R32(c.ebp + c.esi * 4);  // 0053B8AF mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 0053B8B3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053B8BB);  // 0053B8B5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053B8BB add esp, 0x04
    if (c.eax != 0) {  // 0053B8C0 jz 0x0053B8D4
        W32(c.eax, 0x7F5BA0u);  // 0053B8C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532660u);  // 0053B8C8 mov dword ptr [eax+0x04], 0x532660
        W32(c.eax + 0x8u, c.edi);  // 0053B8CF mov [eax+0x08], edi
        goto loc_0053B8D6;  // 0053B8D2 jmp 0x0053B8D6
    }
    c.eax = 0u;  // 0053B8D4 xor eax, eax
loc_0053B8D6:
    Push(c, 0x0u);  // 0053B8D6 push 0x00
    Push(c, c.eax);  // 0053B8D8 push eax
    Push(c, c.edi);  // 0053B8D9 push edi
    Push(c, 0x0u);  // 0053B8DA push 0x00
    Push(c, 0x0u);  // 0053B8DC push 0x00
    Push(c, 0x0u);  // 0053B8DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053B8E6);  // 0053B8E0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053B8E6 add esp, 0x18
    c.esi = c.esi + 1u;  // 0053B8E9 inc esi
    c.eax = 0u;  // 0053B8EA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0053B8EE setl al
    if (c.eax != 0) goto loc_0053B892;  // 0053B8F3 jnz 0x0053B892
loc_0053B8F5:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0053B8F7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0053B8FF jz 0x0053B90A
        Push(c, c.ebp);  // 0053B901 push ebp
        CallAt(c, 0x002F5E10, 0x0053B907);  // 0053B902 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053B907 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0053B90A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0053B90E pop edi
    c.esi = Pop(c);  // 0053B90F pop esi
    c.ebp = Pop(c);  // 0053B910 pop ebp
    W32(c.fs_base, c.ecx);  // 0053B911 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053B918 pop ebx
    c.esp = c.esp + 0xCu;  // 0053B919 add esp, 0x0C
    return Ret(c);  // 0053B91C ret
}

// BroLvl_kasserine_DeleteAxis (005419D0): the axis team's valid entities deleted; the texts axis; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9223D0, 0x922214, 0x922540; a loop; an SEH frame
void BroLvl_kasserine_DeleteAxis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005419D0 push 0xFFFFFFFF
    Push(c, 0x34A68Au);  // 005419D2 push 0x34A68A
    c.eax = R32(c.fs_base);  // 005419D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005419DD push eax
    W32(c.fs_base, c.esp);  // 005419DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005419E5 sub esp, 0x10
    Push(c, c.ebx);  // 005419E8 push ebx
    c.ebx = 0u;  // 005419E9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 005419EB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 005419EF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005419F3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 005419F7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 005419FC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 00541A00 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00541A09);  // 00541A04 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00541A09 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00541A0D push eax
    c.ecx = c.esp + 0xCu;  // 00541A0E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00541A12 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00541A13 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9223D0u), 0x00541A1E);  // 00541A18 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00541A1E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00541A21 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00541A25 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00541A2E);  // 00541A29 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00541A2E mov ecx, [esp+0x10]
    c.eax = 0u;  // 00541A32 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00541A36 setnle al
    if (c.eax == c.ebx) goto loc_00541ACF;  // 00541A3B jz 0x00541ACF
    Push(c, c.ebp);  // 00541A41 push ebp
    Push(c, c.esi);  // 00541A42 push esi
    Push(c, c.edi);  // 00541A43 push edi
    c.edi = 0u;  // 00541A44 xor edi, edi
    c.esi = 0x1u;  // 00541A46 mov esi, 0x01
    goto loc_00541A50;  // 00541A4B jmp 0x00541A50
loc_00541A50:
    c.ebp = c.esi - 0x1u;  // 00541A50 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00541A55 jnb 0x00541A60
        c.edx = R32(c.esp + 0x14u);  // 00541A57 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00541A5B lea eax, [edi+edx*1]
        goto loc_00541A75;  // 00541A5E jmp 0x00541A75
    }
    c.eax = c.esi + 0x3u;  // 00541A60 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00541A63 push eax
    Push(c, c.esi);  // 00541A64 push esi
    c.ecx = c.esp + 0x1Cu;  // 00541A65 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00541A6E);  // 00541A69 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00541A6E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00541A72 lea eax, [edi+ecx*1]
loc_00541A75:
    c.edx = R32(c.eax);  // 00541A75 mov edx, [eax]
    Push(c, c.edx);  // 00541A77 push edx
    CallAt(c, R32(0x922214u), 0x00541A7E);  // 00541A78 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00541A7E add esp, 0x04
    if (c.eax == 0) goto loc_00541AB4;  // 00541A83 jz 0x00541AB4
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00541A89 jnb 0x00541A93
        c.eax = R32(c.esp + 0x14u);  // 00541A8B mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00541A8F add eax, edi
        goto loc_00541AA8;  // 00541A91 jmp 0x00541AA8
    }
    c.ecx = c.esi + 0x3u;  // 00541A93 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00541A96 push ecx
    Push(c, c.esi);  // 00541A97 push esi
    c.ecx = c.esp + 0x1Cu;  // 00541A98 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00541AA1);  // 00541A9C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00541AA1 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00541AA5 lea eax, [edi+edx*1]
loc_00541AA8:
    c.eax = R32(c.eax);  // 00541AA8 mov eax, [eax]
    Push(c, c.eax);  // 00541AAA push eax
    CallAt(c, R32(0x922540u), 0x00541AB1);  // 00541AAB call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00541AB1 add esp, 0x04
loc_00541AB4:
    c.ecx = R32(c.esp + 0x1Cu);  // 00541AB4 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00541AB8 inc esi
    c.edx = 0u;  // 00541AB9 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00541ABB lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00541ABE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00541AC3 setl dl
    c.eax = c.edx;  // 00541AC6 mov eax, edx
    if (c.eax != c.ebx) goto loc_00541A50;  // 00541ACA jnz 0x00541A50
    c.edi = Pop(c);  // 00541ACC pop edi
    c.esi = Pop(c);  // 00541ACD pop esi
    c.ebp = Pop(c);  // 00541ACE pop ebp
loc_00541ACF:
    c.eax = R32(c.esp + 0x8u);  // 00541ACF mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00541AD5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00541ADD pop ebx
    if (ua != ub) {  // 00541ADE jz 0x00541AE9
        Push(c, c.eax);  // 00541AE0 push eax
        CallAt(c, 0x002F5E10, 0x00541AE6);  // 00541AE1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00541AE6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00541AE9 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00541AED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00541AF4 add esp, 0x1C
    return Ret(c);  // 00541AF7 ret
}

// BroLvl_kasserine_DeleteAxis_Loop (00541A4D): a piece of FUN_005419d0 (+0x7D); the loop of BroLvl_kasserine_DeleteAxis; calls DynArray_Resize, Scr_Free; the script interface's 0x922214, 0x922540; a loop
void BroLvl_kasserine_DeleteAxis_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00541A4D lea ecx, [ecx]
loc_00541A50:
    c.ebp = c.esi - 0x1u;  // 00541A50 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00541A55 jnb 0x00541A60
        c.edx = R32(c.esp + 0x14u);  // 00541A57 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00541A5B lea eax, [edi+edx*1]
        goto loc_00541A75;  // 00541A5E jmp 0x00541A75
    }
    c.eax = c.esi + 0x3u;  // 00541A60 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00541A63 push eax
    Push(c, c.esi);  // 00541A64 push esi
    c.ecx = c.esp + 0x1Cu;  // 00541A65 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00541A6E);  // 00541A69 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00541A6E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00541A72 lea eax, [edi+ecx*1]
loc_00541A75:
    c.edx = R32(c.eax);  // 00541A75 mov edx, [eax]
    Push(c, c.edx);  // 00541A77 push edx
    CallAt(c, R32(0x922214u), 0x00541A7E);  // 00541A78 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00541A7E add esp, 0x04
    if (c.eax == 0) goto loc_00541AB4;  // 00541A83 jz 0x00541AB4
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00541A89 jnb 0x00541A93
        c.eax = R32(c.esp + 0x14u);  // 00541A8B mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00541A8F add eax, edi
        goto loc_00541AA8;  // 00541A91 jmp 0x00541AA8
    }
    c.ecx = c.esi + 0x3u;  // 00541A93 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00541A96 push ecx
    Push(c, c.esi);  // 00541A97 push esi
    c.ecx = c.esp + 0x1Cu;  // 00541A98 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00541AA1);  // 00541A9C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00541AA1 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00541AA5 lea eax, [edi+edx*1]
loc_00541AA8:
    c.eax = R32(c.eax);  // 00541AA8 mov eax, [eax]
    Push(c, c.eax);  // 00541AAA push eax
    CallAt(c, R32(0x922540u), 0x00541AB1);  // 00541AAB call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00541AB1 add esp, 0x04
loc_00541AB4:
    c.ecx = R32(c.esp + 0x1Cu);  // 00541AB4 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00541AB8 inc esi
    c.edx = 0u;  // 00541AB9 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00541ABB lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00541ABE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00541AC3 setl dl
    c.eax = c.edx;  // 00541AC6 mov eax, edx
    if (c.eax != c.ebx) goto loc_00541A50;  // 00541ACA jnz 0x00541A50
    c.edi = Pop(c);  // 00541ACC pop edi
    c.esi = Pop(c);  // 00541ACD pop esi
    c.ebp = Pop(c);  // 00541ACE pop ebp
    c.eax = R32(c.esp + 0x8u);  // 00541ACF mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00541AD5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00541ADD pop ebx
    if (ua != ub) {  // 00541ADE jz 0x00541AE9
        Push(c, c.eax);  // 00541AE0 push eax
        CallAt(c, 0x002F5E10, 0x00541AE6);  // 00541AE1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00541AE6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00541AE9 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00541AED mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00541AF4 add esp, 0x1C
    return Ret(c);  // 00541AF7 ret
}

// BroLvl_kasserine_ThreadImportInt (005433E0): a thread import and a thread with an int (Scr_StartThread_ent_i_PROLOGUE); calls Scr_AddThreadImport, Scr_StartThread_ent_i_PROLOGUE
void BroLvl_kasserine_ThreadImportInt(X86Context& c) {
    Push(c, c.ecx);  // 005433E0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 005433E1 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 005433E5 mov eax, esp
    Push(c, 0x535CF0u);  // 005433E7 push 0x535CF0
    Push(c, 0x0u);  // 005433EC push 0x00
    Push(c, 0x0u);  // 005433EE push 0x00
    Push(c, 0x0u);  // 005433F0 push 0x00
    Push(c, 0x0u);  // 005433F2 push 0x00
    W32(c.eax, c.ecx);  // 005433F4 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005433FB);  // 005433F6 call 0x0011A910
    c.eax = R32(0x921E04u);  // 005433FB mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00543400 add esp, 0x18
    if (c.eax != 0) {  // 00543405 jz 0x0054340C
        c.eax = c.eax + 0x4u;  // 00543407 add eax, 0x04
        goto loc_0054340E;  // 0054340A jmp 0x0054340E
    }
    c.eax = 0u;  // 0054340C xor eax, eax
loc_0054340E:
    c.eax = R32(c.eax);  // 0054340E mov eax, [eax]
    c.edx = c.esp + 0x8u;  // 00543410 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00543414 push edx
    Push(c, c.ecx);  // 00543415 push ecx
    c.ecx = c.esp;  // 00543416 mov ecx, esp
    Push(c, 0x535D60u);  // 00543418 push 0x535D60
    Push(c, 0x0u);  // 0054341D push 0x00
    Push(c, 0x0u);  // 0054341F push 0x00
    Push(c, 0x0u);  // 00543421 push 0x00
    Push(c, 0x0u);  // 00543423 push 0x00
    W32(c.ecx, c.eax);  // 00543425 mov [ecx], eax
    CallAt(c, 0x0045A680, 0x0054342C);  // 00543427 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0054342C add esp, 0x1C
    return Ret(c);  // 0054342F ret
}

// BroLvl_kasserine_ArgEntitiesCall922520 (00545550): the argument entities read and 0x922520 called on each; calls ScrHandle_GetString2B48, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922520; a loop; an SEH frame
void BroLvl_kasserine_ArgEntitiesCall922520(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00545550 push 0xFFFFFFFF
    Push(c, 0x34A9EAu);  // 00545552 push 0x34A9EA
    c.eax = R32(c.fs_base);  // 00545557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054555D push eax
    W32(c.fs_base, c.esp);  // 0054555E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00545565 sub esp, 0x10
    Push(c, c.ebx);  // 00545568 push ebx
    c.ebx = 0u;  // 00545569 xor ebx, ebx
    Push(c, c.esi);  // 0054556B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0054556C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00545570 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00545574 mov [esp+0x14], ebx
    c.eax = c.esp + 0x8u;  // 00545578 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0054557C push eax
    c.ecx = c.esp + 0x2Cu;  // 0054557D lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.ebx);  // 00545581 mov [esp+0x24], ebx
    CallAt(c, 0x00119E50, 0x0054558A);  // 00545585 call 0x00119E50
    Push(c, c.ebx);  // 0054558A push ebx
    c.edx = c.esp + 0x10u;  // 0054558B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0054558F push edx
    c.ecx = 0xD786B4Cu;  // 00545590 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00545595 push ecx
    Push(c, c.eax);  // 00545596 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00545597 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005455A1);  // 0054559C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005455A1 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005455A4 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005455A8 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005455B1);  // 005455AC call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005455B1 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005455B5 xor eax, eax
    c.esi = 0u;  // 005455B7 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005455BB setnle al
    if (c.eax == c.ebx) goto loc_00545604;  // 005455C0 jz 0x00545604
loc_005455C2:
    if (c.esi < c.ecx) {  // 005455C4 jnb 0x005455CF
        c.eax = R32(c.esp + 0xCu);  // 005455C6 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005455CA lea eax, [eax+esi*4]
        goto loc_005455E7;  // 005455CD jmp 0x005455E7
    }
    c.eax = c.esi + 0x1u;  // 005455CF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005455D2 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005455D5 push ecx
    Push(c, c.eax);  // 005455D6 push eax
    c.ecx = c.esp + 0x14u;  // 005455D7 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005455E0);  // 005455DB call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005455E0 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005455E4 lea eax, [edx+esi*4]
loc_005455E7:
    c.eax = R32(c.eax);  // 005455E7 mov eax, [eax]
    Push(c, c.ebx);  // 005455E9 push ebx
    Push(c, c.eax);  // 005455EA push eax
    CallAt(c, R32(0x922520u), 0x005455F1);  // 005455EB call [0x00922520]
    c.ecx = R32(c.esp + 0x1Cu);  // 005455F1 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005455F5 add esp, 0x08
    c.esi = c.esi + 1u;  // 005455F8 inc esi
    c.eax = 0u;  // 005455F9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005455FD setl al
    if (c.eax != c.ebx) goto loc_005455C2;  // 00545602 jnz 0x005455C2
loc_00545604:
    c.eax = R32(c.esp + 0xCu);  // 00545604 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00545608 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0054560B mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00545613 pop ebx
    if (ua != ub) {  // 00545614 jz 0x0054561F
        Push(c, c.eax);  // 00545616 push eax
        CallAt(c, 0x002F5E10, 0x0054561C);  // 00545617 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054561C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0054561F mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00545623 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0054562A add esp, 0x1C
    return Ret(c);  // 0054562D ret
}

// BroLvl_kasserine_CallFunctionByHash_Loop (005469D0): a piece of LevelScript_kasserine_CallFunctionByHash (+0x670); a loop of LevelScript_kasserine_CallFunctionByHash; a loop
void BroLvl_kasserine_CallFunctionByHash_Loop(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005469D0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 005469D5 mov ecx, [eax+0x88C]
    c.eax = c.eax + 0x88Cu;  // 005469DB add eax, 0x88C
    if (c.ecx == 0) goto loc_005469F2;  // 005469E2 jz 0x005469F2
loc_005469E4:
    c.ecx = R32(c.eax);  // 005469E4 mov ecx, [eax]
    if (c.ecx != 0) {  // 005469E8 jz 0x005469ED
        c.ecx = c.ecx - 1u;  // 005469EA dec ecx
        W32(c.eax, c.ecx);  // 005469EB mov [eax], ecx
    }
    if (R32(c.eax) != 0x0u) goto loc_005469E4;  // 005469F0 jnz 0x005469E4
loc_005469F2:
    return Ret(c);  // 005469F2 ret
}

// BroLvl_kasserine_StartEntThreads (00549740): threads started (Scr_StartThread_ent_ent_ent_KASSPASS, Scr_StartThread_ent_i_PROLOGUE) and a key table field set; calls Scr_StartThread_ent_ent_ent_KASSPASS, Scr_StartThread_ent_i_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B20, 0x9228C8
void BroLvl_kasserine_StartEntThreads(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00549740 sub esp, 0x20
    c.edx = R32(0x921E04u);  // 00549743 mov edx, [0x00921E04]
    Push(c, c.esi);  // 00549749 push esi
    c.eax = c.esp + 0x4u;  // 0054974A lea eax, [esp+0x04]
    Push(c, c.eax);  // 0054974E push eax
    c.ecx = c.esp + 0xCu;  // 0054974F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00549753 push ecx
    Push(c, c.ecx);  // 00549754 push ecx
    c.ecx = R32(c.edx + 0x924u);  // 00549755 mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0054975B mov eax, esp
    Push(c, 0x5446E0u);  // 0054975D push 0x5446E0
    Push(c, 0x0u);  // 00549762 push 0x00
    Push(c, 0x0u);  // 00549764 push 0x00
    Push(c, 0x0u);  // 00549766 push 0x00
    Push(c, 0x0u);  // 00549768 push 0x00
    W32(c.esp + 0x24u, 0x0u);  // 0054976A mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x28u, 0x0u);  // 00549772 mov dword ptr [esp+0x28], 0x00
    W32(c.eax, c.ecx);  // 0054977A mov [eax], ecx
    CallAt(c, 0x0052CBD0, 0x00549781);  // 0054977C call 0x0052CBD0
    c.eax = R32(0x921E04u);  // 00549781 mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 00549786 add esp, 0x20
    if (c.eax != 0) {  // 0054978B jz 0x00549792
        c.ecx = c.eax + 0x4u;  // 0054978D lea ecx, [eax+0x04]
        goto loc_00549794;  // 00549790 jmp 0x00549794
    }
    c.ecx = 0u;  // 00549792 xor ecx, ecx
loc_00549794:
    c.edx = c.esp + 0x8u;  // 00549794 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00549798 push edx
    Push(c, c.ecx);  // 00549799 push ecx
    c.ecx = R32(c.ecx);  // 0054979A mov ecx, [ecx]
    c.eax = c.esp;  // 0054979C mov eax, esp
    Push(c, 0x5449D0u);  // 0054979E push 0x5449D0
    Push(c, 0x0u);  // 005497A3 push 0x00
    Push(c, 0x0u);  // 005497A5 push 0x00
    Push(c, 0x0u);  // 005497A7 push 0x00
    Push(c, 0x0u);  // 005497A9 push 0x00
    W32(c.esp + 0x24u, 0x0u);  // 005497AB mov dword ptr [esp+0x24], 0x00
    W32(c.eax, c.ecx);  // 005497B3 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x005497BA);  // 005497B5 call 0x0045A680
    c.edx = R32(c.esp + 0x44u);  // 005497BA mov edx, [esp+0x44]
    Push(c, c.edx);  // 005497BE push edx
    c.eax = c.esp + 0x38u;  // 005497BF lea eax, [esp+0x38]
    Push(c, c.eax);  // 005497C3 push eax
    CallAt(c, R32(0x922B20u), 0x005497CA);  // 005497C4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005497CA mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 005497CC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 005497D0 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 005497D3 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 005497D7 mov eax, [eax+0x08]
    c.edx = R32(0x921E04u);  // 005497DA mov edx, [0x00921E04]
    c.ecx = c.esp + 0x30u;  // 005497E0 lea ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.eax);  // 005497E4 mov [esp+0x38], eax
    c.eax = R32(c.edx + 0x924u);  // 005497E8 mov eax, [edx+0x924]
    Push(c, c.ecx);  // 005497EE push ecx
    Push(c, c.eax);  // 005497EF push eax
    CallAt(c, R32(0x9228C8u), 0x005497F6);  // 005497F0 call [0x009228C8]
    c.ecx = R32(0x921E04u);  // 005497F6 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x924u);  // 005497FC mov eax, [ecx+0x924]
    Push(c, c.eax);  // 00549802 push eax
    CallAt(c, 0x0011DB20, 0x00549808);  // 00549803 call 0x0011DB20
    c.esi = c.eax;  // 00549808 mov esi, eax
    c.esp = c.esp + 0x30u;  // 0054980A add esp, 0x30
    if (c.esi == 0) {  // 0054980F jnz 0x00549816
        c.esi = 0x922E94u;  // 00549811 mov esi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 00549816 push 0x4A61E3FB
    c.ecx = c.esi;  // 0054981B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00549822);  // 0054981D call 0x0011DB70
    if (c.eax == 0) {  // 00549824 jnz 0x00549841
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00549826 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.edx & 0xFF)));  // 0054982C mov byte ptr [esp+0x08], dl
        c.eax = R32(c.esp + 0x8u);  // 00549830 mov eax, [esp+0x08]
        Push(c, c.eax);  // 00549834 push eax
        Push(c, 0x4A61E3FBu);  // 00549835 push 0x4A61E3FB
        c.ecx = c.esi;  // 0054983A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00549841);  // 0054983C call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00549841 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00549844 pop esi
    c.esp = c.esp + 0x20u;  // 00549845 add esp, 0x20
    return Ret(c);  // 00549848 ret
}

// BroLvl_kasserine_Ev07StopSitLoop (00549A60): the sit anims started until ev07_stop_sit_loop; the texts ev07_stop_sit_loop, sit; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_FromText, Scr_HashName, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, ScriptString_Release, Scr_Free; the script interface's 0x92261C, 0x922620, 0x9224F4; an SEH frame
void BroLvl_kasserine_Ev07StopSitLoop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00549A60 push 0xFFFFFFFF
    Push(c, 0x34AC6Du);  // 00549A62 push 0x34AC6D
    c.eax = R32(c.fs_base);  // 00549A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00549A6D push eax
    W32(c.fs_base, c.esp);  // 00549A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00549A75 sub esp, 0x48
    Push(c, c.ebx);  // 00549A78 push ebx
    c.ebx = 0u;  // 00549A79 xor ebx, ebx
    Push(c, c.esi);  // 00549A7B push esi
    Push(c, c.edi);  // 00549A7C push edi
    W32(c.esp + 0x24u, c.ebx);  // 00549A7D mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00549A81 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00549A85 mov [esp+0x2C], ebx
    Push(c, 0x4u);  // 00549A89 push 0x04
    Push(c, 0x1u);  // 00549A8B push 0x01
    c.ecx = c.esp + 0x2Cu;  // 00549A8D lea ecx, [esp+0x2C]
    W32(c.esp + 0x64u, c.ebx);  // 00549A91 mov [esp+0x64], ebx
    CallAt(c, 0x00015A90, 0x00549A9A);  // 00549A95 call 0x00015A90
    c.esi = R32(c.esp + 0x64u);  // 00549A9A mov esi, [esp+0x64]
    c.edi = R32(c.esp + 0x24u);  // 00549A9E mov edi, [esp+0x24]
    Push(c, c.esi);  // 00549AA2 push esi
    W32(c.edi, c.esi);  // 00549AA3 mov [edi], esi
    CallAt(c, 0x0011DB20, 0x00549AAA);  // 00549AA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00549AAA add esp, 0x04
    if (c.eax == c.ebx) {  // 00549AAF jnz 0x00549AB6
        c.eax = 0x922E94u;  // 00549AB1 mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 00549AB6 push 0x31A2EBC9
    c.ecx = c.eax;  // 00549ABB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00549AC2);  // 00549ABD call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 00549AC2 mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00549AC8 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 00549AD0 mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 00549AD6 push eax
    c.edx = c.esp + 0x1Cu;  // 00549AD7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00549ADB push edx
    Push(c, c.ecx);  // 00549ADC push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00549ADD movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00549AE3 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00549AE9 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00549AF5);  // 00549AEF call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 00549AF5 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00549AF9 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00549AFD mov edx, [esp+0x2C]
    Push(c, c.esi);  // 00549B01 push esi
    W32(c.esp + 0x58u, c.eax);  // 00549B02 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 00549B06 mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 00549B0A mov [esp+0x60], edx
    CallAt(c, 0x0011DB20, 0x00549B13);  // 00549B0E call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00549B13 add esp, 0x10
    if (c.eax == c.ebx) {  // 00549B18 jnz 0x00549B1F
        c.eax = 0x922E94u;  // 00549B1A mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 00549B1F push 0x31A2EBC9
    c.ecx = c.eax;  // 00549B24 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00549B2B);  // 00549B26 call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 00549B2B mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 00549B31 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 00549B39 mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 00549B3F push eax
    c.edx = c.esp + 0x1Cu;  // 00549B40 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00549B44 push edx
    Push(c, c.ecx);  // 00549B45 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00549B46 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00549B4C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00549B52 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00549B5E);  // 00549B58 call [0x00922620]
    c.xmm[0] = X86Xmm{};  // 00549B5E xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x24u);  // 00549B61 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00549B65 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 00549B69 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 00549B6D push esi
    W32(c.esp + 0x4Cu, c.eax);  // 00549B6E mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 00549B72 mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 00549B76 mov [esp+0x54], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00549B7A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00549B80 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00549B86 movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00549B8C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00549B92 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00549B98 movss [esp+0x48], xmm0
    CallAt(c, 0x0011DB20, 0x00549BA3);  // 00549B9E call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00549BA3 add esp, 0x10
    if (c.eax == c.ebx) {  // 00549BA8 jnz 0x00549BAF
        c.eax = 0x922E94u;  // 00549BAA mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 00549BAF push 0x31A2EBC9
    c.ecx = c.eax;  // 00549BB4 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00549BBB);  // 00549BB6 call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 00549BBB mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x898u);  // 00549BC1 mov ecx, [ecx+0x898]
    Push(c, c.ebx);  // 00549BC7 push ebx
    c.edx = c.esp + 0x1Cu;  // 00549BC8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00549BCC push edx
    c.edx = c.esp + 0x38u;  // 00549BCD lea edx, [esp+0x38]
    Push(c, c.edx);  // 00549BD1 push edx
    Push(c, c.eax);  // 00549BD2 push eax
    Push(c, c.ecx);  // 00549BD3 push ecx
    Push(c, c.esi);  // 00549BD4 push esi
    CallAt(c, R32(0x9224F4u), 0x00549BDB);  // 00549BD5 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00549BDB add esp, 0x18
    Push(c, 0x803E88u);  // 00549BDE push 0x803E88
    c.ecx = c.esp + 0x10u;  // 00549BE3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00549BEC);  // 00549BE7 call 0x0011EB50
    Push(c, c.eax);  // 00549BEC push eax
    c.eax = c.esp + 0x68u;  // 00549BED lea eax, [esp+0x68]
    Push(c, c.eax);  // 00549BF1 push eax
    c.ecx = c.esp + 0x44u;  // 00549BF2 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00549BF6 push ecx
    c.edx = c.esp + 0x54u;  // 00549BF7 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00549BFB push edx
    c.eax = c.esp + 0x20u;  // 00549BFC lea eax, [esp+0x20]
    Push(c, 0x803E84u);  // 00549C00 push 0x803E84
    Push(c, c.eax);  // 00549C05 push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 00549C06 mov byte ptr [esp+0x74], 0x01
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00549C0B mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011D890, 0x00549C14);  // 00549C0F call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00549C14 add esp, 0x08
    Push(c, c.eax);  // 00549C17 push eax
    c.ecx = c.esp + 0x38u;  // 00549C18 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00549C1C push ecx
    Push(c, c.ecx);  // 00549C1D push ecx
    c.eax = c.esp;  // 00549C1E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00549C20 mov [esp+0x30], esp
    Push(c, 0x53B920u);  // 00549C24 push 0x53B920
    Push(c, c.ebx);  // 00549C29 push ebx
    Push(c, c.ebx);  // 00549C2A push ebx
    Push(c, c.ebx);  // 00549C2B push ebx
    Push(c, c.ebx);  // 00549C2C push ebx
    W32(c.eax, c.esi);  // 00549C2D mov [eax], esi
    CallAt(c, 0x00565D30, 0x00549C34);  // 00549C2F call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00549C34 add esp, 0x30
    c.ecx = c.esp + 0xCu;  // 00549C37 lea ecx, [esp+0x0C]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00549C3B mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00549C44);  // 00549C3F call 0x0011D640
    Push(c, c.edi);  // 00549C44 push edi
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 00549C45 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00549C52);  // 00549C4D call 0x002F5E10
    c.ecx = R32(c.esp + 0x58u);  // 00549C52 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 00549C56 add esp, 0x04
    c.edi = Pop(c);  // 00549C59 pop edi
    c.esi = Pop(c);  // 00549C5A pop esi
    W32(c.fs_base, c.ecx);  // 00549C5B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549C62 pop ebx
    c.esp = c.esp + 0x54u;  // 00549C63 add esp, 0x54
    return Ret(c);  // 00549C66 ret
}

// BroLvl_kasserine_WoundedProne (00549C70): the texts kass_wounded_proneC, kass_wounded_proneB, kass_wounded_proneA; calls DynArray_Resize, Scr_HashName, Scr_StartThread_ent_vec_str_KASSRINE, Scr_Free; the script interface's 0x922234; a loop; an SEH frame
void BroLvl_kasserine_WoundedProne(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00549C70 push 0xFFFFFFFF
    Push(c, 0x34AC87u);  // 00549C72 push 0x34AC87
    c.eax = R32(c.fs_base);  // 00549C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00549C7D push eax
    W32(c.fs_base, c.esp);  // 00549C7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00549C85 sub esp, 0x1C
    Push(c, c.ebx);  // 00549C88 push ebx
    Push(c, c.ebp);  // 00549C89 push ebp
    Push(c, c.esi);  // 00549C8A push esi
    Push(c, c.edi);  // 00549C8B push edi
    c.ebx = 0u;  // 00549C8C xor ebx, ebx
    W32(c.esp + 0x34u, c.ebx);  // 00549C8E mov [esp+0x34], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00549C92 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00549C96 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00549C9A mov [esp+0x28], ebx
    c.ebp = R32(c.esp + 0x48u);  // 00549C9E mov ebp, [esp+0x48]
    c.eax = 0u;  // 00549CA2 xor eax, eax
    c.edi = 0u;  // 00549CA4 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 00549CA8 setnle al
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00549CAB mov byte ptr [esp+0x34], 0x01
    if (c.eax == c.ebx) goto loc_00549DB2;  // 00549CB2 jz 0x00549DB2
loc_00549CB8:
    if (c.edi < c.ebp) {  // 00549CBA jnb 0x00549CC5
        c.eax = R32(c.esp + 0x40u);  // 00549CBC mov eax, [esp+0x40]
        c.esi = c.eax + c.edi * 4;  // 00549CC0 lea esi, [eax+edi*4]
        goto loc_00549CE1;  // 00549CC3 jmp 0x00549CE1
    }
    c.eax = c.edi + 0x1u;  // 00549CC5 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00549CC8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00549CCB push ecx
    Push(c, c.eax);  // 00549CCC push eax
    c.ecx = c.esp + 0x48u;  // 00549CCD lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x00549CD6);  // 00549CD1 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 00549CD6 mov edx, [esp+0x40]
    c.ebp = R32(c.esp + 0x48u);  // 00549CDA mov ebp, [esp+0x48]
    c.esi = c.edx + c.edi * 4;  // 00549CDE lea esi, [edx+edi*4]
loc_00549CE1:
    if (R32(c.esp + 0x28u) <= c.ebx) {  // 00549CE5 jnbe 0x00549CF4
        Push(c, 0x4u);  // 00549CE7 push 0x04
        Push(c, 0x1u);  // 00549CE9 push 0x01
        c.ecx = c.esp + 0x28u;  // 00549CEB lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00549CF4);  // 00549CEF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00549CF4 mov eax, [esi]
    c.ecx = R32(c.esp + 0x20u);  // 00549CF6 mov ecx, [esp+0x20]
    Push(c, 0x2u);  // 00549CFA push 0x02
    Push(c, c.ebx);  // 00549CFC push ebx
    W32(c.ecx, c.eax);  // 00549CFD mov [ecx], eax
    CallAt(c, R32(0x922234u), 0x00549D05);  // 00549CFF call [0x00922234]
    c.esp = c.esp + 0x8u;  // 00549D05 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;  // 00549D08 sub eax, ebx
    if (ua != ub) {  // 00549D0A jz 0x00549D5E
        c.eax = c.eax - 1u;  // 00549D0C dec eax
        if (c.eax != 0) {  // 00549D0D jz 0x00549D3A
            c.eax = c.eax - 1u;  // 00549D0F dec eax
            if (c.eax != 0) goto loc_00549DA2;  // 00549D10 jnz 0x00549DA2
            c.eax = R32(0x921E04u);  // 00549D16 mov eax, [0x00921E04]
            if (c.eax != c.ebx) {  // 00549D1D jz 0x00549D2D
                c.esi = c.eax + 0x4u;  // 00549D1F lea esi, [eax+0x04]
                Push(c, 0x803EC4u);  // 00549D22 push 0x803EC4
                c.edx = c.esp + 0x14u;  // 00549D27 lea edx, [esp+0x14]
                goto loc_00549D77;  // 00549D2B jmp 0x00549D77
            }
            c.esi = 0u;  // 00549D2D xor esi, esi
            Push(c, 0x803EC4u);  // 00549D2F push 0x803EC4
            c.edx = c.esp + 0x14u;  // 00549D34 lea edx, [esp+0x14]
            goto loc_00549D77;  // 00549D38 jmp 0x00549D77
        }
        c.eax = R32(0x921E04u);  // 00549D3A mov eax, [0x00921E04]
        if (c.eax != c.ebx) {  // 00549D41 jz 0x00549D51
            c.esi = c.eax + 0x4u;  // 00549D43 lea esi, [eax+0x04]
            Push(c, 0x803EB0u);  // 00549D46 push 0x803EB0
            c.edx = c.esp + 0x1Cu;  // 00549D4B lea edx, [esp+0x1C]
            goto loc_00549D77;  // 00549D4F jmp 0x00549D77
        }
        c.esi = 0u;  // 00549D51 xor esi, esi
        Push(c, 0x803EB0u);  // 00549D53 push 0x803EB0
        c.edx = c.esp + 0x1Cu;  // 00549D58 lea edx, [esp+0x1C]
        goto loc_00549D77;  // 00549D5C jmp 0x00549D77
    }
    c.eax = R32(0x921E04u);  // 00549D5E mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00549D65 jz 0x00549D6C
        c.esi = c.eax + 0x4u;  // 00549D67 lea esi, [eax+0x04]
        goto loc_00549D6E;  // 00549D6A jmp 0x00549D6E
    }
    c.esi = 0u;  // 00549D6C xor esi, esi
loc_00549D6E:
    Push(c, 0x803E9Cu);  // 00549D6E push 0x803E9C
    c.edx = c.esp + 0x20u;  // 00549D73 lea edx, [esp+0x20]
loc_00549D77:
    Push(c, c.edx);  // 00549D77 push edx
    CallAt(c, 0x0011D890, 0x00549D7D);  // 00549D78 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00549D7D add esp, 0x08
    Push(c, c.eax);  // 00549D80 push eax
    c.eax = c.esp + 0x24u;  // 00549D81 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00549D85 push eax
    Push(c, c.ecx);  // 00549D86 push ecx
    c.ecx = R32(c.esi);  // 00549D87 mov ecx, [esi]
    c.eax = c.esp;  // 00549D89 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00549D8B mov [esp+0x20], esp
    Push(c, 0x546E40u);  // 00549D8F push 0x546E40
    Push(c, c.ebx);  // 00549D94 push ebx
    Push(c, c.ebx);  // 00549D95 push ebx
    Push(c, c.ebx);  // 00549D96 push ebx
    Push(c, c.ebx);  // 00549D97 push ebx
    W32(c.eax, c.ecx);  // 00549D98 mov [eax], ecx
    CallAt(c, 0x00565CA0, 0x00549D9F);  // 00549D9A call 0x00565CA0
    c.esp = c.esp + 0x20u;  // 00549D9F add esp, 0x20
loc_00549DA2:
    c.edi = c.edi + 1u;  // 00549DA2 inc edi
    c.eax = 0u;  // 00549DA3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebp)) ? 1u : 0u);  // 00549DA7 setl al
    if (c.eax != c.ebx) goto loc_00549CB8;  // 00549DAC jnz 0x00549CB8
loc_00549DB2:
    c.eax = R32(c.esp + 0x20u);  // 00549DB2 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00549DB8 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 00549DBC jz 0x00549DC7
        Push(c, c.eax);  // 00549DBE push eax
        CallAt(c, 0x002F5E10, 0x00549DC4);  // 00549DBF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00549DC4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 00549DC7 mov eax, [esp+0x40]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00549DCD mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00549DD5 jz 0x00549DE0
        Push(c, c.eax);  // 00549DD7 push eax
        CallAt(c, 0x002F5E10, 0x00549DDD);  // 00549DD8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00549DDD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00549DE0 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00549DE4 pop edi
    c.esi = Pop(c);  // 00549DE5 pop esi
    c.ebp = Pop(c);  // 00549DE6 pop ebp
    W32(c.fs_base, c.ecx);  // 00549DE7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549DEE pop ebx
    c.esp = c.esp + 0x28u;  // 00549DEF add esp, 0x28
    return Ret(c);  // 00549DF2 ret
}

// BroLvl_kasserine_TankInitField629AFC27 (00549E00): a tank set up (BroScr_TankInit) by its field 0x629AFC27 and a key table field set; calls ScrField_h629afc27, ScriptString_FromRep, BroScr_TankInit, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B94, 0x922E0C, 0x922928, 0x92216C
void BroLvl_kasserine_TankInitField629AFC27(X86Context& c) {
    Push(c, c.esi);  // 00549E00 push esi
    c.esi = R32(c.esp + 0x8u);  // 00549E01 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00549E05 push edi
    Push(c, 0x3E8u);  // 00549E06 push 0x3E8
    Push(c, c.esi);  // 00549E0B push esi
    CallAt(c, R32(0x922B94u), 0x00549E12);  // 00549E0C call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00549E12 add esp, 0x04
    c.eax = c.esp;  // 00549E15 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00549E17 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00549E1B mov [eax], esi
    CallAt(c, 0x001944F0, 0x00549E22);  // 00549E1D call 0x001944F0
    c.ecx = c.esp;  // 00549E22 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00549E24 mov [esp+0x10], esp
    Push(c, 0x0u);  // 00549E28 push 0x00
    W32(c.eax, 0x0u);  // 00549E2A mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5D0, 0x00549E35);  // 00549E30 call 0x0011D5D0
    Push(c, c.ecx);  // 00549E35 push ecx
    c.eax = c.esp;  // 00549E36 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00549E38 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00549E3C mov [eax], esi
    CallAt(c, 0x00166FF0, 0x00549E43);  // 00549E3E call 0x00166FF0
    Push(c, 0x1u);  // 00549E43 push 0x01
    Push(c, c.esi);  // 00549E45 push esi
    CallAt(c, R32(0x922E0Cu), 0x00549E4C);  // 00549E46 call [0x00922E0C]
    Push(c, c.esi);  // 00549E4C push esi
    CallAt(c, 0x0011DB20, 0x00549E52);  // 00549E4D call 0x0011DB20
    c.edi = c.eax;  // 00549E52 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00549E54 add esp, 0x14
    if (c.edi == 0) {  // 00549E59 jnz 0x00549E60
        c.edi = 0x922E94u;  // 00549E5B mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 00549E60 push 0x3A6C2307
    c.ecx = c.edi;  // 00549E65 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00549E6C);  // 00549E67 call 0x0011DB70
    if (c.eax == 0) {  // 00549E6E jnz 0x00549E8A
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00549E70 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00549E75 mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 00549E79 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00549E7D push ecx
        Push(c, 0x3A6C2307u);  // 00549E7E push 0x3A6C2307
        c.ecx = c.edi;  // 00549E83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00549E8A);  // 00549E85 call 0x0011EA10
    }
    Push(c, c.esi);  // 00549E8A push esi
    W8(c.eax, uint8_t(0x0u));  // 00549E8B mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00549E93);  // 00549E8E call 0x0011DB20
    c.edi = c.eax;  // 00549E93 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00549E95 add esp, 0x04
    if (c.edi == 0) {  // 00549E9A jnz 0x00549EA1
        c.edi = 0x922E94u;  // 00549E9C mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 00549EA1 push 0x4A61E3FB
    c.ecx = c.edi;  // 00549EA6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00549EAD);  // 00549EA8 call 0x0011DB70
    if (c.eax == 0) {  // 00549EAF jnz 0x00549ECC
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00549EB1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 00549EB7 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 00549EBB mov eax, [esp+0x0C]
        Push(c, c.eax);  // 00549EBF push eax
        Push(c, 0x4A61E3FBu);  // 00549EC0 push 0x4A61E3FB
        c.ecx = c.edi;  // 00549EC5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00549ECC);  // 00549EC7 call 0x0011EA10
    }
    Push(c, c.esi);  // 00549ECC push esi
    W8(c.eax, uint8_t(0x1u));  // 00549ECD mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00549ED5);  // 00549ED0 call 0x0011DB20
    c.edi = c.eax;  // 00549ED5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00549ED7 add esp, 0x04
    if (c.edi == 0) {  // 00549EDC jnz 0x00549EE3
        c.edi = 0x922E94u;  // 00549EDE mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 00549EE3 push 0x5597AE36
    c.ecx = c.edi;  // 00549EE8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00549EEF);  // 00549EEA call 0x0011DB70
    if (c.eax == 0) {  // 00549EF1 jnz 0x00549F0E
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00549EF3 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00549EF9 mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 00549EFD mov edx, [esp+0x0C]
        Push(c, c.edx);  // 00549F01 push edx
        Push(c, 0x5597AE36u);  // 00549F02 push 0x5597AE36
        c.ecx = c.edi;  // 00549F07 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00549F0E);  // 00549F09 call 0x0011EA10
    }
    Push(c, c.esi);  // 00549F0E push esi
    W8(c.eax, uint8_t(0x0u));  // 00549F0F mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00549F17);  // 00549F12 call 0x0011DB20
    c.edi = c.eax;  // 00549F17 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00549F19 add esp, 0x04
    if (c.edi == 0) {  // 00549F1E jnz 0x00549F25
        c.edi = 0x922E94u;  // 00549F20 mov edi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00549F25 push 0x62B73B4D
    c.ecx = c.edi;  // 00549F2A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00549F31);  // 00549F2C call 0x0011DB70
    if (c.eax == 0) {  // 00549F33 jnz 0x00549F4F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00549F35 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00549F3A mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 00549F3E mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00549F42 push ecx
        Push(c, 0x62B73B4Du);  // 00549F43 push 0x62B73B4D
        c.ecx = c.edi;  // 00549F48 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00549F4F);  // 00549F4A call 0x0011EA10
    }
    Push(c, 0xCu);  // 00549F4F push 0x0C
    W8(c.eax, uint8_t(0x0u));  // 00549F51 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x00549F5A);  // 00549F54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00549F5A add esp, 0x04
    if (c.eax != 0) {  // 00549F5F jz 0x00549F73
        W32(c.eax, 0x7F5BA0u);  // 00549F61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x532CA0u);  // 00549F67 mov dword ptr [eax+0x04], 0x532CA0
        W32(c.eax + 0x8u, c.esi);  // 00549F6E mov [eax+0x08], esi
        goto loc_00549F75;  // 00549F71 jmp 0x00549F75
    }
    c.eax = 0u;  // 00549F73 xor eax, eax
loc_00549F75:
    Push(c, 0x0u);  // 00549F75 push 0x00
    Push(c, c.eax);  // 00549F77 push eax
    Push(c, c.esi);  // 00549F78 push esi
    Push(c, 0x0u);  // 00549F79 push 0x00
    Push(c, 0x0u);  // 00549F7B push 0x00
    Push(c, 0x0u);  // 00549F7D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00549F85);  // 00549F7F call [0x0092216C]
    Push(c, 0x14u);  // 00549F85 push 0x14
    CallAt(c, R32(0x922928u), 0x00549F8D);  // 00549F87 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00549F8D add esp, 0x1C
    if (c.eax != 0) {  // 00549F92 jz 0x00549FB4
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 00549F94 mov dl, byte ptr [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 00549F98 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FA0u);  // 00549F9C mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x547EF0u);  // 00549FA2 mov dword ptr [eax+0x04], 0x547EF0
        W32(c.eax + 0x8u, c.esi);  // 00549FA9 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 00549FAC mov byte ptr [eax+0x0C], dl
        W32(c.eax + 0x10u, c.ecx);  // 00549FAF mov [eax+0x10], ecx
        goto loc_00549FB6;  // 00549FB2 jmp 0x00549FB6
    }
    c.eax = 0u;  // 00549FB4 xor eax, eax
loc_00549FB6:
    Push(c, 0x0u);  // 00549FB6 push 0x00
    Push(c, c.eax);  // 00549FB8 push eax
    Push(c, c.esi);  // 00549FB9 push esi
    Push(c, 0x0u);  // 00549FBA push 0x00
    Push(c, 0x0u);  // 00549FBC push 0x00
    Push(c, 0x0u);  // 00549FBE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00549FC6);  // 00549FC0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00549FC6 add esp, 0x18
    c.edi = Pop(c);  // 00549FC9 pop edi
    c.esi = Pop(c);  // 00549FCA pop esi
    return Ret(c);  // 00549FCB ret
}

// BroLvl_kasserine_ThreadsKeyFieldLoop (0054F67A): a piece of FUN_0054f3b0 (+0x2CA); for each entity a thread started and a key table field set; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Free; the script interface's 0x922928, 0x92216C; a loop
void BroLvl_kasserine_ThreadsKeyFieldLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0054F67A lea ebx, [ebx]
loc_0054F680:
    c.ecx = R32(c.esp + 0x2Cu);  // 0054F680 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0054F684 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0054F689 jnb 0x0054F694
        c.edx = R32(c.esp + 0x24u);  // 0054F68B mov edx, [esp+0x24]
        c.ebx = c.edx + c.ebp * 1;  // 0054F68F lea ebx, [edx+ebp*1]
        goto loc_0054F6A9;  // 0054F692 jmp 0x0054F6A9
    }
    c.eax = c.esi + 0x3u;  // 0054F694 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0054F697 push eax
    Push(c, c.esi);  // 0054F698 push esi
    c.ecx = c.esp + 0x2Cu;  // 0054F699 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054F6A2);  // 0054F69D call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0054F6A2 mov ecx, [esp+0x24]
    c.ebx = c.ecx + c.ebp * 1;  // 0054F6A6 lea ebx, [ecx+ebp*1]
loc_0054F6A9:
    c.eax = c.ebx;  // 0054F6A9 mov eax, ebx
    c.eax = R32(c.eax);  // 0054F6AB mov eax, [eax]
    Push(c, c.eax);  // 0054F6AD push eax
    CallAt(c, 0x0011DB20, 0x0054F6B3);  // 0054F6AE call 0x0011DB20
    c.edi = c.eax;  // 0054F6B3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054F6B5 add esp, 0x04
    if (c.edi == 0) {  // 0054F6BA jnz 0x0054F6C1
        c.edi = 0x922E94u;  // 0054F6BC mov edi, 0x922E94
    }
    Push(c, 0xF928FA88u);  // 0054F6C1 push 0xF928FA88
    c.ecx = c.edi;  // 0054F6C6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054F6CD);  // 0054F6C8 call 0x0011DB70
    if (c.eax == 0) {  // 0054F6CF jnz 0x0054F6EC
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054F6D1 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x54u, uint8_t((c.edx & 0xFF)));  // 0054F6D7 mov byte ptr [esp+0x54], dl
        c.eax = R32(c.esp + 0x54u);  // 0054F6DB mov eax, [esp+0x54]
        Push(c, c.eax);  // 0054F6DF push eax
        Push(c, 0xF928FA88u);  // 0054F6E0 push 0xF928FA88
        c.ecx = c.edi;  // 0054F6E5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054F6EC);  // 0054F6E7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0054F6EC mov ecx, [esp+0x2C]
    W8(c.eax, uint8_t(0x0u));  // 0054F6F0 mov byte ptr [eax], 0x00
    c.eax = c.esi - 0x1u;  // 0054F6F3 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0054F6F8 jb 0x0054F70F
        c.ecx = c.esi + 0x3u;  // 0054F6FA lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0054F6FD push ecx
        Push(c, c.esi);  // 0054F6FE push esi
        c.ecx = c.esp + 0x2Cu;  // 0054F6FF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0054F708);  // 0054F703 call 0x00015A90
        c.edx = R32(c.esp + 0x24u);  // 0054F708 mov edx, [esp+0x24]
        c.ebx = c.edx + c.ebp * 1;  // 0054F70C lea ebx, [edx+ebp*1]
    }
    c.edi = R32(c.ebx);  // 0054F70F mov edi, [ebx]
    Push(c, 0x10u);  // 0054F711 push 0x10
    CallAt(c, R32(0x922928u), 0x0054F719);  // 0054F713 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054F719 add esp, 0x04
    if (c.eax != 0) {  // 0054F71E jz 0x0054F739
        c.ecx = R32(c.esp + 0x50u);  // 0054F720 mov ecx, [esp+0x50]
        W32(c.eax, 0x7F4A1Cu);  // 0054F724 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x54DAC0u);  // 0054F72A mov dword ptr [eax+0x04], 0x54DAC0
        W32(c.eax + 0x8u, c.edi);  // 0054F731 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0054F734 mov [eax+0x0C], ecx
        goto loc_0054F73B;  // 0054F737 jmp 0x0054F73B
    }
    c.eax = 0u;  // 0054F739 xor eax, eax
loc_0054F73B:
    Push(c, 0x0u);  // 0054F73B push 0x00
    Push(c, c.eax);  // 0054F73D push eax
    Push(c, c.edi);  // 0054F73E push edi
    Push(c, 0x0u);  // 0054F73F push 0x00
    Push(c, 0x0u);  // 0054F741 push 0x00
    Push(c, 0x0u);  // 0054F743 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054F74B);  // 0054F745 call [0x0092216C]
    c.edi = R32(c.esp + 0x44u);  // 0054F74B mov edi, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0054F74F add esp, 0x18
    c.esi = c.esi + 1u;  // 0054F752 inc esi
    c.eax = 0u;  // 0054F753 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0054F755 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0054F758 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0054F75D setl al
    if (c.eax != 0) goto loc_0054F680;  // 0054F762 jnz 0x0054F680
    c.ebp = 0u;  // 0054F768 xor ebp, ebp
    c.eax = R32(c.esp + 0x24u);  // 0054F76A mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0054F770 mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 0054F775 jz 0x0054F780
        Push(c, c.eax);  // 0054F777 push eax
        CallAt(c, 0x002F5E10, 0x0054F77D);  // 0054F778 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F77D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0054F780 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0054F786 mov byte ptr [esp+0x44], 0x00
    if (ua != ub) {  // 0054F78B jz 0x0054F796
        Push(c, c.eax);  // 0054F78D push eax
        CallAt(c, 0x002F5E10, 0x0054F793);  // 0054F78E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F793 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 0054F796 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0054F79C mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 0054F7A4 jz 0x0054F7AF
        Push(c, c.eax);  // 0054F7A6 push eax
        CallAt(c, 0x002F5E10, 0x0054F7AC);  // 0054F7A7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054F7AC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0054F7AF mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0054F7B3 pop edi
    c.esi = Pop(c);  // 0054F7B4 pop esi
    c.ebp = Pop(c);  // 0054F7B5 pop ebp
    W32(c.fs_base, c.ecx);  // 0054F7B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054F7BD pop ebx
    c.esp = c.esp + 0x38u;  // 0054F7BE add esp, 0x38
    return Ret(c);  // 0054F7C1 ret
}

// BroLvl_kasserine_RegisterKey550910 (00550910): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasserine_RegisterKey550910(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00550910 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00550913 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00550919 push ebx
    Push(c, c.esi);  // 0055091A push esi
    Push(c, c.edi);  // 0055091B push edi
    c.eax = c.esp + 0xCu;  // 0055091C lea eax, [esp+0x0C]
    c.esi = 0x9D2E33EBu;  // 00550920 mov esi, 0x9D2E33EB
    Push(c, c.eax);  // 00550925 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550926 add ecx, 0x19C
    W32(c.esp + 0x18u, c.esi);  // 0055092C mov [esp+0x18], esi
    W32(c.esp + 0x10u, 0xCDC78F5u);  // 00550930 mov dword ptr [esp+0x10], 0xCDC78F5
    CallAt(c, 0x004641E0, 0x0055093D);  // 00550938 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0055093D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550941 push ecx
    c.edi = c.eax;  // 00550942 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00550944 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00550948 push edx
    c.ecx = c.edi;  // 00550949 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00550950);  // 0055094B call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00550950 mov eax, [esp+0x0C]
    c.ecx = R32(c.edi + 0x8u);  // 00550954 mov ecx, [edi+0x08]
    c.ebx = 0u;  // 00550957 xor ebx, ebx
    if (c.eax == c.ecx) {  // 0055095B jnz 0x00550978
        c.eax = c.esp + 0x14u;  // 0055095D lea eax, [esp+0x14]
        Push(c, c.eax);  // 00550961 push eax
        c.ecx = c.esp + 0x10u;  // 00550962 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00550966 push ecx
        c.ecx = c.edi;  // 00550967 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 00550969 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 0055096D mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00550976);  // 00550971 call 0x004608A0
        c.eax = R32(c.eax);  // 00550976 mov eax, [eax]
    }
    c.edx = R32(0x8C8E68u);  // 00550978 mov edx, [0x008C8E68]
    W32(c.eax + 0xCu, c.edx);  // 0055097E mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550981 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00550987 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0055098B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055098C add ecx, 0x19C
    W32(c.esp + 0x10u, c.esi);  // 00550992 mov [esp+0x10], esi
    W32(c.esp + 0x18u, 0xCDC78F6u);  // 00550996 mov dword ptr [esp+0x18], 0xCDC78F6
    CallAt(c, 0x004641E0, 0x005509A3);  // 0055099E call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005509A3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005509A7 push ecx
    c.edi = c.eax;  // 005509A8 mov edi, eax
    c.edx = c.esp + 0x18u;  // 005509AA lea edx, [esp+0x18]
    Push(c, c.edx);  // 005509AE push edx
    c.ecx = c.edi;  // 005509AF mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x005509B6);  // 005509B1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 005509B6 mov eax, [esp+0x14]
    if (c.eax == R32(c.edi + 0x8u)) {  // 005509BD jnz 0x005509DA
        c.eax = c.esp + 0x14u;  // 005509BF lea eax, [esp+0x14]
        Push(c, c.eax);  // 005509C3 push eax
        c.ecx = c.esp + 0x10u;  // 005509C4 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005509C8 push ecx
        c.ecx = c.edi;  // 005509C9 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005509CB mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 005509CF mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x005509D8);  // 005509D3 call 0x004608A0
        c.eax = R32(c.eax);  // 005509D8 mov eax, [eax]
    }
    c.edx = R32(0x8C8E74u);  // 005509DA mov edx, [0x008C8E74]
    W32(c.eax + 0xCu, c.edx);  // 005509E0 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 005509E3 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 005509E9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005509ED push eax
    c.ecx = c.ecx + 0x19Cu;  // 005509EE add ecx, 0x19C
    W32(c.esp + 0x10u, c.esi);  // 005509F4 mov [esp+0x10], esi
    W32(c.esp + 0x18u, 0xCDC78F7u);  // 005509F8 mov dword ptr [esp+0x18], 0xCDC78F7
    CallAt(c, 0x004641E0, 0x00550A05);  // 00550A00 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00550A05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00550A09 push ecx
    c.edi = c.eax;  // 00550A0A mov edi, eax
    c.edx = c.esp + 0x18u;  // 00550A0C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00550A10 push edx
    c.ecx = c.edi;  // 00550A11 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00550A18);  // 00550A13 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00550A18 mov eax, [esp+0x14]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00550A1F jnz 0x00550A3C
        c.eax = c.esp + 0x14u;  // 00550A21 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00550A25 push eax
        c.ecx = c.esp + 0x10u;  // 00550A26 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00550A2A push ecx
        c.ecx = c.edi;  // 00550A2B mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 00550A2D mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 00550A31 mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00550A3A);  // 00550A35 call 0x004608A0
        c.eax = R32(c.eax);  // 00550A3A mov eax, [eax]
    }
    c.edx = R32(0x8C8E80u);  // 00550A3C mov edx, [0x008C8E80]
    W32(c.eax + 0xCu, c.edx);  // 00550A42 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550A45 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00550A4B lea eax, [esp+0x14]
    Push(c, c.eax);  // 00550A4F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550A50 add ecx, 0x19C
    W32(c.esp + 0x10u, c.esi);  // 00550A56 mov [esp+0x10], esi
    W32(c.esp + 0x18u, 0xCDC78F0u);  // 00550A5A mov dword ptr [esp+0x18], 0xCDC78F0
    CallAt(c, 0x004641E0, 0x00550A67);  // 00550A62 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00550A67 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00550A6B push ecx
    c.edi = c.eax;  // 00550A6C mov edi, eax
    c.edx = c.esp + 0x18u;  // 00550A6E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00550A72 push edx
    c.ecx = c.edi;  // 00550A73 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00550A7A);  // 00550A75 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00550A7A mov eax, [esp+0x14]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00550A81 jnz 0x00550A9E
        c.eax = c.esp + 0x14u;  // 00550A83 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00550A87 push eax
        c.ecx = c.esp + 0x10u;  // 00550A88 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00550A8C push ecx
        c.ecx = c.edi;  // 00550A8D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 00550A8F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 00550A93 mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00550A9C);  // 00550A97 call 0x004608A0
        c.eax = R32(c.eax);  // 00550A9C mov eax, [eax]
    }
    c.edx = R32(0x8C8E8Cu);  // 00550A9E mov edx, [0x008C8E8C]
    W32(c.eax + 0xCu, c.edx);  // 00550AA4 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550AA7 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00550AAD lea eax, [esp+0x14]
    Push(c, c.eax);  // 00550AB1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550AB2 add ecx, 0x19C
    W32(c.esp + 0x10u, c.esi);  // 00550AB8 mov [esp+0x10], esi
    W32(c.esp + 0x18u, 0xCDC78F1u);  // 00550ABC mov dword ptr [esp+0x18], 0xCDC78F1
    CallAt(c, 0x004641E0, 0x00550AC9);  // 00550AC4 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00550AC9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00550ACD push ecx
    c.edi = c.eax;  // 00550ACE mov edi, eax
    c.edx = c.esp + 0x18u;  // 00550AD0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00550AD4 push edx
    c.ecx = c.edi;  // 00550AD5 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00550ADC);  // 00550AD7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00550ADC mov eax, [esp+0x14]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00550AE3 jnz 0x00550B00
        c.eax = c.esp + 0x14u;  // 00550AE5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00550AE9 push eax
        c.ecx = c.esp + 0x10u;  // 00550AEA lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00550AEE push ecx
        c.ecx = c.edi;  // 00550AEF mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 00550AF1 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 00550AF5 mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00550AFE);  // 00550AF9 call 0x004608A0
        c.eax = R32(c.eax);  // 00550AFE mov eax, [eax]
    }
    c.edx = R32(0x8C8E98u);  // 00550B00 mov edx, [0x008C8E98]
    W32(c.eax + 0xCu, c.edx);  // 00550B06 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550B09 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00550B0F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00550B13 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550B14 add ecx, 0x19C
    W32(c.esp + 0x10u, c.esi);  // 00550B1A mov [esp+0x10], esi
    W32(c.esp + 0x18u, 0xCDC78F2u);  // 00550B1E mov dword ptr [esp+0x18], 0xCDC78F2
    CallAt(c, 0x004641E0, 0x00550B2B);  // 00550B26 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00550B2B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00550B2F push ecx
    c.edi = c.eax;  // 00550B30 mov edi, eax
    c.edx = c.esp + 0x18u;  // 00550B32 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00550B36 push edx
    c.ecx = c.edi;  // 00550B37 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00550B3E);  // 00550B39 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00550B3E mov eax, [esp+0x14]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00550B45 jnz 0x00550B72
        c.eax = c.esp + 0x14u;  // 00550B47 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00550B4B push eax
        c.ecx = c.esp + 0x10u;  // 00550B4C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00550B50 push ecx
        c.ecx = c.edi;  // 00550B51 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 00550B53 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.ebx);  // 00550B57 mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00550B60);  // 00550B5B call 0x004608A0
        c.eax = R32(c.eax);  // 00550B60 mov eax, [eax]
        c.edx = R32(0x8C8EA4u);  // 00550B62 mov edx, [0x008C8EA4]
        c.edi = Pop(c);  // 00550B68 pop edi
        c.esi = Pop(c);  // 00550B69 pop esi
        W32(c.eax + 0xCu, c.edx);  // 00550B6A mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 00550B6D pop ebx
        c.esp = c.esp + 0x10u;  // 00550B6E add esp, 0x10
        return Ret(c);  // 00550B71 ret
    }
    c.ecx = R32(0x8C8EA4u);  // 00550B72 mov ecx, [0x008C8EA4]
    c.edi = Pop(c);  // 00550B78 pop edi
    c.esi = Pop(c);  // 00550B79 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 00550B7A mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 00550B7D pop ebx
    c.esp = c.esp + 0x10u;  // 00550B7E add esp, 0x10
    return Ret(c);  // 00550B81 ret
}

// BroLvl_kasserine_RegisterKeysAndArrays (00550FD0): keys found or inserted and entity arrays reserved; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_RegisterKeysAndArrays(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00550FD0 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00550FD3 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00550FD9 push ebx
    Push(c, c.esi);  // 00550FDA push esi
    Push(c, c.edi);  // 00550FDB push edi
    c.eax = c.esp + 0xCu;  // 00550FDC lea eax, [esp+0x0C]
    c.edi = 0x382D94u;  // 00550FE0 mov edi, 0x382D94
    c.ebx = 0x5D4F37E4u;  // 00550FE5 mov ebx, 0x5D4F37E4
    Push(c, c.eax);  // 00550FEA push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550FEB add ecx, 0x19C
    W32(c.esp + 0x18u, c.edi);  // 00550FF1 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.ebx);  // 00550FF5 mov [esp+0x10], ebx
    CallAt(c, 0x004641E0, 0x00550FFE);  // 00550FF9 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 00550FFE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00551002 push ecx
    c.esi = c.eax;  // 00551003 mov esi, eax
    c.edx = c.esp + 0x10u;  // 00551005 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551009 push edx
    c.ecx = c.esi;  // 0055100A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551011);  // 0055100C call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00551011 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551018 jnz 0x00551039
        c.eax = c.esp + 0x14u;  // 0055101A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0055101E push eax
        c.ecx = c.esp + 0x10u;  // 0055101F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00551023 push ecx
        c.ecx = c.esi;  // 00551024 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 00551026 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 0055102A mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00551037);  // 00551032 call 0x004608A0
        c.eax = R32(c.eax);  // 00551037 mov eax, [eax]
    }
    c.edx = R32(0x8C8EB0u);  // 00551039 mov edx, [0x008C8EB0]
    W32(c.eax + 0xCu, c.edx);  // 0055103F mov [eax+0x0C], edx
    c.eax = c.esp + 0x14u;  // 00551042 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551046 push eax
    c.ecx = c.esp + 0x10u;  // 00551047 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0055104B push ecx
    c.ecx = R32(0x921E04u);  // 0055104C mov ecx, [0x00921E04]
    c.edi = 0x351DE5u;  // 00551052 mov edi, 0x351DE5
    c.ecx = c.ecx + 0x744u;  // 00551057 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.edi);  // 0055105D mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00551061 mov [esp+0x14], ebx
    CallAt(c, 0x00464380, 0x0055106A);  // 00551065 call 0x00464380
    c.ecx = c.eax;  // 0055106A mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551071);  // 0055106C call 0x004612F0
    c.esi = c.eax;  // 00551071 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551073 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551078 jnbe 0x00551085
        Push(c, 0x4u);  // 0055107A push 0x04
        Push(c, 0x1u);  // 0055107C push 0x01
        c.ecx = c.esi;  // 0055107E mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551085);  // 00551080 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551085 mov esi, [esi]
    c.edx = R32(0x8C8ED4u);  // 00551087 mov edx, [0x008C8ED4]
    c.eax = c.esp + 0x14u;  // 0055108D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551091 push eax
    c.ecx = c.esp + 0x10u;  // 00551092 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00551096 push ecx
    W32(c.esi, c.edx);  // 00551097 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00551099 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 0055109F add ecx, 0x744
    W32(c.esp + 0x1Cu, c.edi);  // 005510A5 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 005510A9 mov [esp+0x14], ebx
    CallAt(c, 0x00464380, 0x005510B2);  // 005510AD call 0x00464380
    c.ecx = c.eax;  // 005510B2 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005510B9);  // 005510B4 call 0x004612F0
    c.esi = c.eax;  // 005510B9 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 005510BF jnbe 0x005510CC
        Push(c, 0x5u);  // 005510C1 push 0x05
        Push(c, 0x2u);  // 005510C3 push 0x02
        c.ecx = c.esi;  // 005510C5 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005510CC);  // 005510C7 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005510CC mov eax, [esi]
    c.edx = R32(0x8C8EC8u);  // 005510CE mov edx, [0x008C8EC8]
    c.eax = c.eax + 0x4u;  // 005510D4 add eax, 0x04
    W32(c.eax, c.edx);  // 005510D7 mov [eax], edx
    c.ecx = R32(0x921E04u);  // 005510D9 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 005510DF lea eax, [esp+0x14]
    c.edi = 0x35984Cu;  // 005510E3 mov edi, 0x35984C
    Push(c, c.eax);  // 005510E8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 005510E9 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 005510EF mov [esp+0x10], edi
    W32(c.esp + 0x18u, c.ebx);  // 005510F3 mov [esp+0x18], ebx
    CallAt(c, 0x004641E0, 0x005510FC);  // 005510F7 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005510FC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551100 push ecx
    c.esi = c.eax;  // 00551101 mov esi, eax
    c.edx = c.esp + 0x18u;  // 00551103 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00551107 push edx
    c.ecx = c.esi;  // 00551108 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055110F);  // 0055110A call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0055110F mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551116 jnz 0x00551137
        c.eax = c.esp + 0x14u;  // 00551118 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0055111C push eax
        c.ecx = c.esp + 0x10u;  // 0055111D lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00551121 push ecx
        c.ecx = c.esi;  // 00551122 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 00551124 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 00551128 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00551135);  // 00551130 call 0x004608A0
        c.eax = R32(c.eax);  // 00551135 mov eax, [eax]
    }
    c.edx = R32(0x8C8EBCu);  // 00551137 mov edx, [0x008C8EBC]
    W32(c.eax + 0xCu, c.edx);  // 0055113D mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00551140 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00551146 lea eax, [esp+0x14]
    c.edi = 0x602DCFB1u;  // 0055114A mov edi, 0x602DCFB1
    Push(c, c.eax);  // 0055114F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00551150 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 00551156 mov [esp+0x10], edi
    W32(c.esp + 0x18u, c.ebx);  // 0055115A mov [esp+0x18], ebx
    CallAt(c, 0x004641E0, 0x00551163);  // 0055115E call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00551163 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551167 push ecx
    c.esi = c.eax;  // 00551168 mov esi, eax
    c.edx = c.esp + 0x18u;  // 0055116A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0055116E push edx
    c.ecx = c.esi;  // 0055116F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551176);  // 00551171 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00551176 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0055117D jnz 0x0055119E
        c.eax = c.esp + 0x14u;  // 0055117F lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551183 push eax
        c.ecx = c.esp + 0x10u;  // 00551184 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00551188 push ecx
        c.ecx = c.esi;  // 00551189 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0055118B mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 0055118F mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0055119C);  // 00551197 call 0x004608A0
        c.eax = R32(c.eax);  // 0055119C mov eax, [eax]
    }
    c.edx = R32(0x8CE904u);  // 0055119E mov edx, [0x008CE904]
    W32(c.eax + 0xCu, c.edx);  // 005511A4 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 005511A7 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 005511AD lea eax, [esp+0x14]
    c.edi = 0xCD9DA2C1u;  // 005511B1 mov edi, 0xCD9DA2C1
    c.ebx = 0x5334A21Du;  // 005511B6 mov ebx, 0x5334A21D
    Push(c, c.eax);  // 005511BB push eax
    c.ecx = c.ecx + 0x19Cu;  // 005511BC add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 005511C2 mov [esp+0x10], edi
    W32(c.esp + 0x18u, c.ebx);  // 005511C6 mov [esp+0x18], ebx
    CallAt(c, 0x004641E0, 0x005511CF);  // 005511CA call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005511CF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005511D3 push ecx
    c.esi = c.eax;  // 005511D4 mov esi, eax
    c.edx = c.esp + 0x18u;  // 005511D6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005511DA push edx
    c.ecx = c.esi;  // 005511DB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005511E2);  // 005511DD call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 005511E2 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005511E9 jnz 0x0055120A
        c.eax = c.esp + 0x14u;  // 005511EB lea eax, [esp+0x14]
        Push(c, c.eax);  // 005511EF push eax
        c.ecx = c.esp + 0x10u;  // 005511F0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005511F4 push ecx
        c.ecx = c.esi;  // 005511F5 mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 005511F7 mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 005511FB mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00551208);  // 00551203 call 0x004608A0
        c.eax = R32(c.eax);  // 00551208 mov eax, [eax]
    }
    c.edx = R32(0x8CE508u);  // 0055120A mov edx, [0x008CE508]
    W32(c.eax + 0xCu, c.edx);  // 00551210 mov [eax+0x0C], edx
    c.eax = c.esp + 0x14u;  // 00551213 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551217 push eax
    c.ecx = c.esp + 0x10u;  // 00551218 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0055121C push ecx
    c.ecx = R32(0x921E04u);  // 0055121D mov ecx, [0x00921E04]
    c.edi = 0xCFC576B4u;  // 00551223 mov edi, 0xCFC576B4
    c.ecx = c.ecx + 0x744u;  // 00551228 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.edi);  // 0055122E mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00551232 mov [esp+0x14], ebx
    CallAt(c, 0x00464380, 0x0055123B);  // 00551236 call 0x00464380
    c.ecx = c.eax;  // 0055123B mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551242);  // 0055123D call 0x004612F0
    c.esi = c.eax;  // 00551242 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551244 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551249 jnbe 0x00551256
        Push(c, 0x4u);  // 0055124B push 0x04
        Push(c, 0x1u);  // 0055124D push 0x01
        c.ecx = c.esi;  // 0055124F mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551256);  // 00551251 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551256 mov esi, [esi]
    c.edx = R32(0x8CE910u);  // 00551258 mov edx, [0x008CE910]
    c.eax = c.esp + 0x14u;  // 0055125E lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551262 push eax
    c.ecx = c.esp + 0x10u;  // 00551263 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00551267 push ecx
    W32(c.esi, c.edx);  // 00551268 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 0055126A mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551270 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.edi);  // 00551276 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 0055127A mov [esp+0x14], ebx
    CallAt(c, 0x00464380, 0x00551283);  // 0055127E call 0x00464380
    c.ecx = c.eax;  // 00551283 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0055128A);  // 00551285 call 0x004612F0
    c.esi = c.eax;  // 0055128A mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00551290 jnbe 0x0055129D
        Push(c, 0x5u);  // 00551292 push 0x05
        Push(c, 0x2u);  // 00551294 push 0x02
        c.ecx = c.esi;  // 00551296 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0055129D);  // 00551298 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0055129D mov eax, [esi]
    c.edx = R32(0x8CE91Cu);  // 0055129F mov edx, [0x008CE91C]
    c.eax = c.eax + 0x4u;  // 005512A5 add eax, 0x04
    W32(c.eax, c.edx);  // 005512A8 mov [eax], edx
    c.eax = c.esp + 0x14u;  // 005512AA lea eax, [esp+0x14]
    Push(c, c.eax);  // 005512AE push eax
    c.ecx = c.esp + 0x10u;  // 005512AF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005512B3 push ecx
    c.ecx = R32(0x921E04u);  // 005512B4 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005512BA add ecx, 0x744
    W32(c.esp + 0x1Cu, c.edi);  // 005512C0 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 005512C4 mov [esp+0x14], ebx
    CallAt(c, 0x00464380, 0x005512CD);  // 005512C8 call 0x00464380
    c.ecx = c.eax;  // 005512CD mov ecx, eax
    CallAt(c, 0x004612F0, 0x005512D4);  // 005512CF call 0x004612F0
    c.esi = c.eax;  // 005512D4 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 005512DA jnbe 0x005512E7
        Push(c, 0x6u);  // 005512DC push 0x06
        Push(c, 0x3u);  // 005512DE push 0x03
        c.ecx = c.esi;  // 005512E0 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005512E7);  // 005512E2 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 005512E7 mov eax, [esi]
    c.edx = R32(0x8CE928u);  // 005512E9 mov edx, [0x008CE928]
    c.eax = c.eax + 0x8u;  // 005512EF add eax, 0x08
    W32(c.eax, c.edx);  // 005512F2 mov [eax], edx
    c.ecx = R32(0x921E04u);  // 005512F4 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 005512FA lea eax, [esp+0x14]
    c.edi = 0xA289CFB1u;  // 005512FE mov edi, 0xA289CFB1
    Push(c, c.eax);  // 00551303 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00551304 add ecx, 0x19C
    W32(c.esp + 0x10u, c.edi);  // 0055130A mov [esp+0x10], edi
    W32(c.esp + 0x18u, c.ebx);  // 0055130E mov [esp+0x18], ebx
    CallAt(c, 0x004641E0, 0x00551317);  // 00551312 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00551317 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0055131B push ecx
    c.esi = c.eax;  // 0055131C mov esi, eax
    c.edx = c.esp + 0x18u;  // 0055131E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00551322 push edx
    c.ecx = c.esi;  // 00551323 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055132A);  // 00551325 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0055132A mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551331 jnz 0x00551362
        c.eax = c.esp + 0x14u;  // 00551333 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551337 push eax
        c.ecx = c.esp + 0x10u;  // 00551338 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0055133C push ecx
        c.ecx = c.esi;  // 0055133D mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0055133F mov [esp+0x1C], edi
        W32(c.esp + 0x20u, 0x0u);  // 00551343 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00551350);  // 0055134B call 0x004608A0
        c.eax = R32(c.eax);  // 00551350 mov eax, [eax]
        c.edx = R32(0x8CE904u);  // 00551352 mov edx, [0x008CE904]
        c.edi = Pop(c);  // 00551358 pop edi
        c.esi = Pop(c);  // 00551359 pop esi
        W32(c.eax + 0xCu, c.edx);  // 0055135A mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 0055135D pop ebx
        c.esp = c.esp + 0x10u;  // 0055135E add esp, 0x10
        return Ret(c);  // 00551361 ret
    }
    c.ecx = R32(0x8CE904u);  // 00551362 mov ecx, [0x008CE904]
    c.edi = Pop(c);  // 00551368 pop edi
    c.esi = Pop(c);  // 00551369 pop esi
    W32(c.eax + 0xCu, c.ecx);  // 0055136A mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 0055136D pop ebx
    c.esp = c.esp + 0x10u;  // 0055136E add esp, 0x10
    return Ret(c);  // 00551371 ret
}

// BroLvl_kasserine_RegisterKey551380 (00551380): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasserine_RegisterKey551380(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00551380 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00551383 mov ecx, [0x00921E04]
    Push(c, c.esi);  // 00551389 push esi
    Push(c, c.edi);  // 0055138A push edi
    c.eax = c.esp + 0x8u;  // 0055138B lea eax, [esp+0x08]
    c.edi = 0x26CA7476u;  // 0055138F mov edi, 0x26CA7476
    Push(c, c.eax);  // 00551394 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00551395 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0055139B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0xC54429A9u);  // 0055139F mov dword ptr [esp+0x0C], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005513AC);  // 005513A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005513AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005513B0 push ecx
    c.esi = c.eax;  // 005513B1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005513B3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005513B7 push edx
    c.ecx = c.esi;  // 005513B8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005513BF);  // 005513BA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005513BF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005513C6 jnz 0x005513E7
        c.eax = c.esp + 0x10u;  // 005513C8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005513CC push eax
        c.ecx = c.esp + 0xCu;  // 005513CD lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005513D1 push ecx
        c.ecx = c.esi;  // 005513D2 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005513D4 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005513D8 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005513E5);  // 005513E0 call 0x004608A0
        c.eax = R32(c.eax);  // 005513E5 mov eax, [eax]
    }
    c.edx = R32(0x8C8E5Cu);  // 005513E7 mov edx, [0x008C8E5C]
    W32(c.eax + 0xCu, c.edx);  // 005513ED mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 005513F0 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x10u;  // 005513F6 lea eax, [esp+0x10]
    c.edi = 0x26CA7475u;  // 005513FA mov edi, 0x26CA7475
    Push(c, c.eax);  // 005513FF push eax
    c.ecx = c.ecx + 0x19Cu;  // 00551400 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00551406 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0xC54429A9u);  // 0055140A mov dword ptr [esp+0x14], 0xC54429A9
    CallAt(c, 0x004641E0, 0x00551417);  // 00551412 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00551417 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0055141B push ecx
    c.esi = c.eax;  // 0055141C mov esi, eax
    c.edx = c.esp + 0x14u;  // 0055141E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00551422 push edx
    c.ecx = c.esi;  // 00551423 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055142A);  // 00551425 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0055142A mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551431 jnz 0x00551452
        c.eax = c.esp + 0x10u;  // 00551433 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00551437 push eax
        c.ecx = c.esp + 0xCu;  // 00551438 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0055143C push ecx
        c.ecx = c.esi;  // 0055143D mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 0055143F mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00551443 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00551450);  // 0055144B call 0x004608A0
        c.eax = R32(c.eax);  // 00551450 mov eax, [eax]
    }
    c.edx = R32(0x8C8E50u);  // 00551452 mov edx, [0x008C8E50]
    W32(c.eax + 0xCu, c.edx);  // 00551458 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 0055145B mov ecx, [0x00921E04]
    c.eax = c.esp + 0x10u;  // 00551461 lea eax, [esp+0x10]
    c.edi = 0xA5CB8A3Bu;  // 00551465 mov edi, 0xA5CB8A3B
    Push(c, c.eax);  // 0055146A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055146B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00551471 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0xC54429A9u);  // 00551475 mov dword ptr [esp+0x14], 0xC54429A9
    CallAt(c, 0x004641E0, 0x00551482);  // 0055147D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00551482 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00551486 push ecx
    c.esi = c.eax;  // 00551487 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00551489 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0055148D push edx
    c.ecx = c.esi;  // 0055148E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551495);  // 00551490 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00551495 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0055149C jnz 0x005514CC
        c.eax = c.esp + 0x10u;  // 0055149E lea eax, [esp+0x10]
        Push(c, c.eax);  // 005514A2 push eax
        c.ecx = c.esp + 0xCu;  // 005514A3 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005514A7 push ecx
        c.ecx = c.esi;  // 005514A8 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005514AA mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005514AE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005514BB);  // 005514B6 call 0x004608A0
        c.eax = R32(c.eax);  // 005514BB mov eax, [eax]
        c.edx = R32(0x8C8F7Cu);  // 005514BD mov edx, [0x008C8F7C]
        c.edi = Pop(c);  // 005514C3 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005514C4 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005514C7 pop esi
        c.esp = c.esp + 0x10u;  // 005514C8 add esp, 0x10
        return Ret(c);  // 005514CB ret
    }
    c.ecx = R32(0x8C8F7Cu);  // 005514CC mov ecx, [0x008C8F7C]
    c.edi = Pop(c);  // 005514D2 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005514D3 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005514D6 pop esi
    c.esp = c.esp + 0x10u;  // 005514D7 add esp, 0x10
    return Ret(c);  // 005514DA ret
}

// BroLvl_kasserine_ReserveArray5514E0 (005514E0): an entity array reserved (EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE); calls HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_ReserveArray5514E0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 005514E0 sub esp, 0x08
    Push(c, c.esi);  // 005514E3 push esi
    c.eax = c.esp + 0x4u;  // 005514E4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005514E8 push eax
    c.ecx = c.esp + 0xCu;  // 005514E9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005514ED push ecx
    c.ecx = R32(0x921E04u);  // 005514EE mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005514F4 add ecx, 0x744
    W32(c.esp + 0xCu, 0xB975341Au);  // 005514FA mov dword ptr [esp+0x0C], 0xB975341A
    W32(c.esp + 0x10u, 0xC2EB20F8u);  // 00551502 mov dword ptr [esp+0x10], 0xC2EB20F8
    CallAt(c, 0x00464380, 0x0055150F);  // 0055150A call 0x00464380
    c.ecx = c.eax;  // 0055150F mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551516);  // 00551511 call 0x004612F0
    c.esi = c.eax;  // 00551516 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551518 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 0055151D jbe 0x0055152E
        c.esi = R32(c.esi);  // 0055151F mov esi, [esi]
        c.edx = R32(0x8C8F70u);  // 00551521 mov edx, [0x008C8F70]
        W32(c.esi, c.edx);  // 00551527 mov [esi], edx
        c.esi = Pop(c);  // 00551529 pop esi
        c.esp = c.esp + 0x8u;  // 0055152A add esp, 0x08
        return Ret(c);  // 0055152D ret
    }
    Push(c, 0x4u);  // 0055152E push 0x04
    Push(c, 0x1u);  // 00551530 push 0x01
    c.ecx = c.esi;  // 00551532 mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551539);  // 00551534 call 0x0045D480
    c.esi = R32(c.esi);  // 00551539 mov esi, [esi]
    c.eax = R32(0x8C8F70u);  // 0055153B mov eax, [0x008C8F70]
    W32(c.esi, c.eax);  // 00551540 mov [esi], eax
    c.esi = Pop(c);  // 00551542 pop esi
    c.esp = c.esp + 0x8u;  // 00551543 add esp, 0x08
    return Ret(c);  // 00551546 ret
}

// BroLvl_kasserine_ReserveArrayAndKey (00551550): an entity array reserved and a key found or inserted; calls HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasserine_ReserveArrayAndKey(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00551550 sub esp, 0x10
    Push(c, c.esi);  // 00551553 push esi
    c.eax = c.esp + 0x4u;  // 00551554 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00551558 push eax
    c.ecx = c.esp + 0x10u;  // 00551559 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0055155D push ecx
    c.ecx = R32(0x921E04u);  // 0055155E mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551564 add ecx, 0x744
    W32(c.esp + 0xCu, 0x9261DB25u);  // 0055156A mov dword ptr [esp+0x0C], 0x9261DB25
    W32(c.esp + 0x14u, 0x78EFCACFu);  // 00551572 mov dword ptr [esp+0x14], 0x78EFCACF
    CallAt(c, 0x00464380, 0x0055157F);  // 0055157A call 0x00464380
    c.ecx = c.eax;  // 0055157F mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551586);  // 00551581 call 0x004612F0
    c.esi = c.eax;  // 00551586 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551588 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0055158D jnbe 0x0055159A
        Push(c, 0x4u);  // 0055158F push 0x04
        Push(c, 0x1u);  // 00551591 push 0x01
        c.ecx = c.esi;  // 00551593 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0055159A);  // 00551595 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0055159A mov esi, [esi]
    c.edx = R32(0x8C8F88u);  // 0055159C mov edx, [0x008C8F88]
    W32(c.esi, c.edx);  // 005515A2 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005515A4 mov ecx, [0x00921E04]
    c.eax = c.esp + 0xCu;  // 005515AA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005515AE push eax
    c.ecx = c.ecx + 0x19Cu;  // 005515AF add ecx, 0x19C
    W32(c.esp + 0x8u, 0x1DEA54B0u);  // 005515B5 mov dword ptr [esp+0x08], 0x1DEA54B0
    W32(c.esp + 0x10u, 0x78EFCACFu);  // 005515BD mov dword ptr [esp+0x10], 0x78EFCACF
    CallAt(c, 0x004641E0, 0x005515CA);  // 005515C5 call 0x004641E0
    c.ecx = c.esp + 0x4u;  // 005515CA lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005515CE push ecx
    c.esi = c.eax;  // 005515CF mov esi, eax
    c.edx = c.esp + 0x10u;  // 005515D1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005515D5 push edx
    c.ecx = c.esi;  // 005515D6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005515DD);  // 005515D8 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 005515DD mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005515E4 jnz 0x00551617
        c.eax = c.esp + 0xCu;  // 005515E6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005515EA push eax
        c.ecx = c.esp + 0x8u;  // 005515EB lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005515EF push ecx
        c.ecx = c.esi;  // 005515F0 mov ecx, esi
        W32(c.esp + 0x14u, 0x1DEA54B0u);  // 005515F2 mov dword ptr [esp+0x14], 0x1DEA54B0
        W32(c.esp + 0x18u, 0x0u);  // 005515FA mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00551607);  // 00551602 call 0x004608A0
        c.eax = R32(c.eax);  // 00551607 mov eax, [eax]
        c.edx = R32(0x8C8F94u);  // 00551609 mov edx, [0x008C8F94]
        W32(c.eax + 0xCu, c.edx);  // 0055160F mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00551612 pop esi
        c.esp = c.esp + 0x10u;  // 00551613 add esp, 0x10
        return Ret(c);  // 00551616 ret
    }
    c.ecx = R32(0x8C8F94u);  // 00551617 mov ecx, [0x008C8F94]
    W32(c.eax + 0xCu, c.ecx);  // 0055161D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00551620 pop esi
    c.esp = c.esp + 0x10u;  // 00551621 add esp, 0x10
    return Ret(c);  // 00551624 ret
}

// BroLvl_kasserine_ReserveArray551630 (00551630): entity arrays reserved; calls HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_ReserveArray551630(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00551630 sub esp, 0x08
    Push(c, c.esi);  // 00551633 push esi
    c.eax = c.esp + 0x4u;  // 00551634 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00551638 push eax
    c.ecx = c.esp + 0xCu;  // 00551639 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0055163D push ecx
    c.ecx = R32(0x921E04u);  // 0055163E mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551644 add ecx, 0x744
    W32(c.esp + 0xCu, 0xAD91A444u);  // 0055164A mov dword ptr [esp+0x0C], 0xAD91A444
    W32(c.esp + 0x10u, 0x6E31D43u);  // 00551652 mov dword ptr [esp+0x10], 0x6E31D43
    CallAt(c, 0x00464380, 0x0055165F);  // 0055165A call 0x00464380
    c.ecx = c.eax;  // 0055165F mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551666);  // 00551661 call 0x004612F0
    c.esi = c.eax;  // 00551666 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551668 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0055166D jnbe 0x0055167A
        Push(c, 0x4u);  // 0055166F push 0x04
        Push(c, 0x1u);  // 00551671 push 0x01
        c.ecx = c.esi;  // 00551673 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0055167A);  // 00551675 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0055167A mov esi, [esi]
    c.edx = R32(0x8C8D54u);  // 0055167C mov edx, [0x008C8D54]
    c.eax = c.esp + 0x8u;  // 00551682 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00551686 push eax
    c.ecx = c.esp + 0x8u;  // 00551687 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0055168B push ecx
    W32(c.esi, c.edx);  // 0055168C mov [esi], edx
    c.ecx = R32(0x921E04u);  // 0055168E mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551694 add ecx, 0x744
    W32(c.esp + 0x10u, 0xAD91A446u);  // 0055169A mov dword ptr [esp+0x10], 0xAD91A446
    W32(c.esp + 0xCu, 0x6E31D43u);  // 005516A2 mov dword ptr [esp+0x0C], 0x6E31D43
    CallAt(c, 0x00464380, 0x005516AF);  // 005516AA call 0x00464380
    c.ecx = c.eax;  // 005516AF mov ecx, eax
    CallAt(c, 0x004612F0, 0x005516B6);  // 005516B1 call 0x004612F0
    c.esi = c.eax;  // 005516B6 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005516B8 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005516BD jnbe 0x005516CA
        Push(c, 0x4u);  // 005516BF push 0x04
        Push(c, 0x1u);  // 005516C1 push 0x01
        c.ecx = c.esi;  // 005516C3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005516CA);  // 005516C5 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005516CA mov esi, [esi]
    c.edx = R32(0x8C8D78u);  // 005516CC mov edx, [0x008C8D78]
    c.eax = c.esp + 0x8u;  // 005516D2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005516D6 push eax
    c.ecx = c.esp + 0x8u;  // 005516D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005516DB push ecx
    W32(c.esi, c.edx);  // 005516DC mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005516DE mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005516E4 add ecx, 0x744
    W32(c.esp + 0x10u, 0xAD91A441u);  // 005516EA mov dword ptr [esp+0x10], 0xAD91A441
    W32(c.esp + 0xCu, 0x6E31D43u);  // 005516F2 mov dword ptr [esp+0x0C], 0x6E31D43
    CallAt(c, 0x00464380, 0x005516FF);  // 005516FA call 0x00464380
    c.ecx = c.eax;  // 005516FF mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551706);  // 00551701 call 0x004612F0
    c.esi = c.eax;  // 00551706 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551708 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 0055170D jbe 0x0055171E
        c.esi = R32(c.esi);  // 0055170F mov esi, [esi]
        c.edx = R32(0x8C8D90u);  // 00551711 mov edx, [0x008C8D90]
        W32(c.esi, c.edx);  // 00551717 mov [esi], edx
        c.esi = Pop(c);  // 00551719 pop esi
        c.esp = c.esp + 0x8u;  // 0055171A add esp, 0x08
        return Ret(c);  // 0055171D ret
    }
    Push(c, 0x4u);  // 0055171E push 0x04
    Push(c, 0x1u);  // 00551720 push 0x01
    c.ecx = c.esi;  // 00551722 mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551729);  // 00551724 call 0x0045D480
    c.esi = R32(c.esi);  // 00551729 mov esi, [esi]
    c.eax = R32(0x8C8D90u);  // 0055172B mov eax, [0x008C8D90]
    W32(c.esi, c.eax);  // 00551730 mov [esi], eax
    c.esi = Pop(c);  // 00551732 pop esi
    c.esp = c.esp + 0x8u;  // 00551733 add esp, 0x08
    return Ret(c);  // 00551736 ret
}

// BroLvl_kasserine_ReserveArray551740 (00551740): entity arrays reserved; calls HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_ReserveArray551740(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00551740 sub esp, 0x08
    Push(c, c.esi);  // 00551743 push esi
    Push(c, c.edi);  // 00551744 push edi
    c.eax = c.esp + 0x8u;  // 00551745 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00551749 push eax
    c.ecx = c.esp + 0x10u;  // 0055174A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0055174E push ecx
    c.ecx = R32(0x921E04u);  // 0055174F mov ecx, [0x00921E04]
    c.edi = 0x7E6F732Fu;  // 00551755 mov edi, 0x7E6F732F
    c.ecx = c.ecx + 0x744u;  // 0055175A add ecx, 0x744
    W32(c.esp + 0x10u, 0x9261DB25u);  // 00551760 mov dword ptr [esp+0x10], 0x9261DB25
    W32(c.esp + 0x14u, c.edi);  // 00551768 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x00551771);  // 0055176C call 0x00464380
    c.ecx = c.eax;  // 00551771 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551778);  // 00551773 call 0x004612F0
    c.esi = c.eax;  // 00551778 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0055177A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0055177F jnbe 0x0055178C
        Push(c, 0x4u);  // 00551781 push 0x04
        Push(c, 0x1u);  // 00551783 push 0x01
        c.ecx = c.esi;  // 00551785 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0055178C);  // 00551787 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0055178C mov esi, [esi]
    c.edx = R32(0x8C8D6Cu);  // 0055178E mov edx, [0x008C8D6C]
    c.eax = c.esp + 0xCu;  // 00551794 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551798 push eax
    c.ecx = c.esp + 0xCu;  // 00551799 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0055179D push ecx
    W32(c.esi, c.edx);  // 0055179E mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005517A0 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005517A6 add ecx, 0x744
    W32(c.esp + 0x14u, 0xAD91A444u);  // 005517AC mov dword ptr [esp+0x14], 0xAD91A444
    W32(c.esp + 0x10u, c.edi);  // 005517B4 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x005517BD);  // 005517B8 call 0x00464380
    c.ecx = c.eax;  // 005517BD mov ecx, eax
    CallAt(c, 0x004612F0, 0x005517C4);  // 005517BF call 0x004612F0
    c.esi = c.eax;  // 005517C4 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005517C6 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005517CB jnbe 0x005517D8
        Push(c, 0x4u);  // 005517CD push 0x04
        Push(c, 0x1u);  // 005517CF push 0x01
        c.ecx = c.esi;  // 005517D1 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005517D8);  // 005517D3 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005517D8 mov esi, [esi]
    c.edx = R32(0x8C8D60u);  // 005517DA mov edx, [0x008C8D60]
    c.eax = c.esp + 0xCu;  // 005517E0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005517E4 push eax
    c.ecx = c.esp + 0xCu;  // 005517E5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005517E9 push ecx
    W32(c.esi, c.edx);  // 005517EA mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005517EC mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005517F2 add ecx, 0x744
    W32(c.esp + 0x14u, 0xAD91A446u);  // 005517F8 mov dword ptr [esp+0x14], 0xAD91A446
    W32(c.esp + 0x10u, c.edi);  // 00551800 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551809);  // 00551804 call 0x00464380
    c.ecx = c.eax;  // 00551809 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551810);  // 0055180B call 0x004612F0
    c.esi = c.eax;  // 00551810 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551812 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551817 jnbe 0x00551824
        Push(c, 0x4u);  // 00551819 push 0x04
        Push(c, 0x1u);  // 0055181B push 0x01
        c.ecx = c.esi;  // 0055181D mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551824);  // 0055181F call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551824 mov esi, [esi]
    c.edx = R32(0x8C8D84u);  // 00551826 mov edx, [0x008C8D84]
    c.eax = c.esp + 0xCu;  // 0055182C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551830 push eax
    c.ecx = c.esp + 0xCu;  // 00551831 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551835 push ecx
    W32(c.esi, c.edx);  // 00551836 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00551838 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 0055183E add ecx, 0x744
    W32(c.esp + 0x14u, 0xAD91A441u);  // 00551844 mov dword ptr [esp+0x14], 0xAD91A441
    W32(c.esp + 0x10u, c.edi);  // 0055184C mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551855);  // 00551850 call 0x00464380
    c.ecx = c.eax;  // 00551855 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0055185C);  // 00551857 call 0x004612F0
    c.esi = c.eax;  // 0055185C mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0055185E mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551863 jnbe 0x00551870
        Push(c, 0x4u);  // 00551865 push 0x04
        Push(c, 0x1u);  // 00551867 push 0x01
        c.ecx = c.esi;  // 00551869 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551870);  // 0055186B call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551870 mov esi, [esi]
    c.edx = R32(0x8C8D9Cu);  // 00551872 mov edx, [0x008C8D9C]
    c.eax = c.esp + 0xCu;  // 00551878 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0055187C push eax
    c.ecx = c.esp + 0xCu;  // 0055187D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551881 push ecx
    W32(c.esi, c.edx);  // 00551882 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00551884 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 0055188A add ecx, 0x744
    W32(c.esp + 0x14u, 0x4C725DDFu);  // 00551890 mov dword ptr [esp+0x14], 0x4C725DDF
    W32(c.esp + 0x10u, c.edi);  // 00551898 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x005518A1);  // 0055189C call 0x00464380
    c.ecx = c.eax;  // 005518A1 mov ecx, eax
    CallAt(c, 0x004612F0, 0x005518A8);  // 005518A3 call 0x004612F0
    c.esi = c.eax;  // 005518A8 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005518AA mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005518AF jnbe 0x005518BC
        Push(c, 0x4u);  // 005518B1 push 0x04
        Push(c, 0x1u);  // 005518B3 push 0x01
        c.ecx = c.esi;  // 005518B5 mov ecx, esi
        CallAt(c, 0x0045D480, 0x005518BC);  // 005518B7 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005518BC mov esi, [esi]
    c.edx = R32(0x8C8DA8u);  // 005518BE mov edx, [0x008C8DA8]
    c.eax = c.esp + 0xCu;  // 005518C4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005518C8 push eax
    c.ecx = c.esp + 0xCu;  // 005518C9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005518CD push ecx
    W32(c.esi, c.edx);  // 005518CE mov [esi], edx
    c.ecx = R32(0x921E04u);  // 005518D0 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 005518D6 add ecx, 0x744
    W32(c.esp + 0x14u, 0x4C725DDCu);  // 005518DC mov dword ptr [esp+0x14], 0x4C725DDC
    W32(c.esp + 0x10u, c.edi);  // 005518E4 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x005518ED);  // 005518E8 call 0x00464380
    c.ecx = c.eax;  // 005518ED mov ecx, eax
    CallAt(c, 0x004612F0, 0x005518F4);  // 005518EF call 0x004612F0
    c.esi = c.eax;  // 005518F4 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 005518F6 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005518FB jnbe 0x00551908
        Push(c, 0x4u);  // 005518FD push 0x04
        Push(c, 0x1u);  // 005518FF push 0x01
        c.ecx = c.esi;  // 00551901 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551908);  // 00551903 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551908 mov esi, [esi]
    c.edx = R32(0x8C8DB4u);  // 0055190A mov edx, [0x008C8DB4]
    c.eax = c.esp + 0xCu;  // 00551910 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551914 push eax
    c.ecx = c.esp + 0xCu;  // 00551915 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551919 push ecx
    W32(c.esi, c.edx);  // 0055191A mov [esi], edx
    c.ecx = R32(0x921E04u);  // 0055191C mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00551922 add ecx, 0x744
    W32(c.esp + 0x14u, 0x4C725DDDu);  // 00551928 mov dword ptr [esp+0x14], 0x4C725DDD
    W32(c.esp + 0x10u, c.edi);  // 00551930 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551939);  // 00551934 call 0x00464380
    c.ecx = c.eax;  // 00551939 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551940);  // 0055193B call 0x004612F0
    c.esi = c.eax;  // 00551940 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551942 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 00551947 jbe 0x00551959
        c.esi = R32(c.esi);  // 00551949 mov esi, [esi]
        c.edx = R32(0x8C8DC0u);  // 0055194B mov edx, [0x008C8DC0]
        c.edi = Pop(c);  // 00551951 pop edi
        W32(c.esi, c.edx);  // 00551952 mov [esi], edx
        c.esi = Pop(c);  // 00551954 pop esi
        c.esp = c.esp + 0x8u;  // 00551955 add esp, 0x08
        return Ret(c);  // 00551958 ret
    }
    Push(c, 0x4u);  // 00551959 push 0x04
    Push(c, 0x1u);  // 0055195B push 0x01
    c.ecx = c.esi;  // 0055195D mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551964);  // 0055195F call 0x0045D480
    c.esi = R32(c.esi);  // 00551964 mov esi, [esi]
    c.eax = R32(0x8C8DC0u);  // 00551966 mov eax, [0x008C8DC0]
    c.edi = Pop(c);  // 0055196B pop edi
    W32(c.esi, c.eax);  // 0055196C mov [esi], eax
    c.esi = Pop(c);  // 0055196E pop esi
    c.esp = c.esp + 0x8u;  // 0055196F add esp, 0x08
    return Ret(c);  // 00551972 ret
}

// BroLvl_kasserine_SetupDrones (00551A90): the texts kasserine_drones, c_afrikakorps_KA_Multi_3, w_ge_RFL_WORLD; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_SetupDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00551A90 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00551A93 mov ecx, [0x00921E04]
    Push(c, c.esi);  // 00551A99 push esi
    Push(c, c.edi);  // 00551A9A push edi
    Push(c, 0x80236Cu);  // 00551A9B push 0x80236C
    c.eax = c.esp + 0xCu;  // 00551AA0 lea eax, [esp+0x0C]
    c.edi = 0xE8CC554u;  // 00551AA4 mov edi, 0xE8CC554
    Push(c, c.eax);  // 00551AA9 push eax
    c.ecx = c.ecx + 0x238u;  // 00551AAA add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 00551AB0 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x00551AB9);  // 00551AB4 call 0x00461120
    c.ecx = c.eax;  // 00551AB9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00551AC0);  // 00551ABB call 0x0011DD20
    Push(c, 0x804394u);  // 00551AC0 push 0x804394
    c.ecx = c.esp + 0xCu;  // 00551AC5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00551AC9 push ecx
    c.ecx = R32(0x921E04u);  // 00551ACA mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551AD0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00551AD4 push edx
    c.ecx = c.ecx + 0x814u;  // 00551AD5 add ecx, 0x814
    W32(c.esp + 0x14u, 0x0u);  // 00551ADB mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x1Cu, c.edi);  // 00551AE3 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x00551AEC);  // 00551AE7 call 0x004642B0
    c.ecx = c.eax;  // 00551AEC mov ecx, eax
    CallAt(c, 0x00461230, 0x00551AF3);  // 00551AEE call 0x00461230
    c.ecx = c.eax;  // 00551AF3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00551AFA);  // 00551AF5 call 0x0011DD20
    Push(c, 0x804384u);  // 00551AFA push 0x804384
    c.eax = c.esp + 0x14u;  // 00551AFF lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551B03 push eax
    c.ecx = c.esp + 0x10u;  // 00551B04 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00551B08 push ecx
    c.ecx = R32(0x921E04u);  // 00551B09 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x274u;  // 00551B0F add ecx, 0x274
    W32(c.esp + 0x1Cu, 0x0u);  // 00551B15 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x14u, c.edi);  // 00551B1D mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x00551B26);  // 00551B21 call 0x004642B0
    c.ecx = c.eax;  // 00551B26 mov ecx, eax
    CallAt(c, 0x00461230, 0x00551B2D);  // 00551B28 call 0x00461230
    c.ecx = c.eax;  // 00551B2D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00551B34);  // 00551B2F call 0x0011DD20
    c.esi = R32(0x921E04u);  // 00551B34 mov esi, [0x00921E04]
    c.edx = c.esp + 0x10u;  // 00551B3A lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551B3E push edx
    c.eax = c.esp + 0xCu;  // 00551B3F lea eax, [esp+0x0C]
    c.esi = c.esi + 0x7C8u;  // 00551B43 add esi, 0x7C8
    Push(c, c.eax);  // 00551B49 push eax
    c.ecx = c.esi;  // 00551B4A mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00551B4C mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00551B55);  // 00551B50 call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 00551B55 mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551B5C jnz 0x00551B7F
        c.ecx = R32(0x922EC0u);  // 00551B5E mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x10u;  // 00551B64 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00551B68 push edx
        c.eax = c.esp + 0xCu;  // 00551B69 lea eax, [esp+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 00551B6D mov [esp+0x18], ecx
        Push(c, c.eax);  // 00551B71 push eax
        c.ecx = c.esi;  // 00551B72 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00551B74 mov [esp+0x18], edi
        CallAt(c, 0x004608A0, 0x00551B7D);  // 00551B78 call 0x004608A0
        c.eax = R32(c.eax);  // 00551B7D mov eax, [eax]
    }
    c.ecx = R32(0x8C8DFCu);  // 00551B7F mov ecx, [0x008C8DFC]
    W32(c.eax + 0xCu, c.ecx);  // 00551B85 mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551B88 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x10u;  // 00551B8E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551B92 push edx
    c.eax = c.esp + 0xCu;  // 00551B93 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551B97 push eax
    c.ecx = c.ecx + 0x744u;  // 00551B98 add ecx, 0x744
    W32(c.esp + 0x18u, 0x6E28ADC5u);  // 00551B9E mov dword ptr [esp+0x18], 0x6E28ADC5
    W32(c.esp + 0x10u, c.edi);  // 00551BA6 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551BAF);  // 00551BAA call 0x00464380
    c.ecx = c.eax;  // 00551BAF mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551BB6);  // 00551BB1 call 0x004612F0
    c.esi = c.eax;  // 00551BB6 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551BB8 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00551BBD jnbe 0x00551BCA
        Push(c, 0x4u);  // 00551BBF push 0x04
        Push(c, 0x1u);  // 00551BC1 push 0x01
        c.ecx = c.esi;  // 00551BC3 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551BCA);  // 00551BC5 call 0x0045D480
    }
    c.ecx = R32(0x8C8DCCu);  // 00551BCA mov ecx, [0x008C8DCC]
    c.esi = R32(c.esi);  // 00551BD0 mov esi, [esi]
    W32(c.esi, c.ecx);  // 00551BD2 mov [esi], ecx
    c.ecx = R32(0x921E04u);  // 00551BD4 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x10u;  // 00551BDA lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551BDE push edx
    c.eax = c.esp + 0xCu;  // 00551BDF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551BE3 push eax
    c.ecx = c.ecx + 0x744u;  // 00551BE4 add ecx, 0x744
    W32(c.esp + 0x18u, 0x6E28ADC5u);  // 00551BEA mov dword ptr [esp+0x18], 0x6E28ADC5
    W32(c.esp + 0x10u, c.edi);  // 00551BF2 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551BFB);  // 00551BF6 call 0x00464380
    c.ecx = c.eax;  // 00551BFB mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551C02);  // 00551BFD call 0x004612F0
    c.esi = c.eax;  // 00551C02 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00551C08 jnbe 0x00551C15
        Push(c, 0x5u);  // 00551C0A push 0x05
        Push(c, 0x2u);  // 00551C0C push 0x02
        c.ecx = c.esi;  // 00551C0E mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551C15);  // 00551C10 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 00551C15 mov eax, [esi]
    c.ecx = R32(0x8C8DD8u);  // 00551C17 mov ecx, [0x008C8DD8]
    c.eax = c.eax + 0x4u;  // 00551C1D add eax, 0x04
    W32(c.eax, c.ecx);  // 00551C20 mov [eax], ecx
    c.ecx = R32(0x921E04u);  // 00551C22 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x10u;  // 00551C28 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551C2C push edx
    c.eax = c.esp + 0xCu;  // 00551C2D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551C31 push eax
    c.ecx = c.ecx + 0x744u;  // 00551C32 add ecx, 0x744
    W32(c.esp + 0x18u, 0x6E28ADC5u);  // 00551C38 mov dword ptr [esp+0x18], 0x6E28ADC5
    W32(c.esp + 0x10u, c.edi);  // 00551C40 mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551C49);  // 00551C44 call 0x00464380
    c.ecx = c.eax;  // 00551C49 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551C50);  // 00551C4B call 0x004612F0
    c.esi = c.eax;  // 00551C50 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00551C56 jnbe 0x00551C63
        Push(c, 0x6u);  // 00551C58 push 0x06
        Push(c, 0x3u);  // 00551C5A push 0x03
        c.ecx = c.esi;  // 00551C5C mov ecx, esi
        CallAt(c, 0x0045D480, 0x00551C63);  // 00551C5E call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00551C63 mov esi, [esi]
    c.ecx = R32(0x8C8DF0u);  // 00551C65 mov ecx, [0x008C8DF0]
    c.esi = c.esi + 0x8u;  // 00551C6B add esi, 0x08
    W32(c.esi, c.ecx);  // 00551C6E mov [esi], ecx
    c.ecx = R32(0x921E04u);  // 00551C70 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x10u;  // 00551C76 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00551C7A push edx
    c.eax = c.esp + 0xCu;  // 00551C7B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00551C7F push eax
    c.ecx = c.ecx + 0x744u;  // 00551C80 add ecx, 0x744
    W32(c.esp + 0x18u, 0xD5CDD358u);  // 00551C86 mov dword ptr [esp+0x18], 0xD5CDD358
    W32(c.esp + 0x10u, c.edi);  // 00551C8E mov [esp+0x10], edi
    CallAt(c, 0x00464380, 0x00551C97);  // 00551C92 call 0x00464380
    c.ecx = c.eax;  // 00551C97 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551C9E);  // 00551C99 call 0x004612F0
    c.esi = c.eax;  // 00551C9E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551CA0 mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 00551CA5 jbe 0x00551CB7
        c.esi = R32(c.esi);  // 00551CA7 mov esi, [esi]
        c.ecx = R32(0x8C8DE4u);  // 00551CA9 mov ecx, [0x008C8DE4]
        c.edi = Pop(c);  // 00551CAF pop edi
        W32(c.esi, c.ecx);  // 00551CB0 mov [esi], ecx
        c.esi = Pop(c);  // 00551CB2 pop esi
        c.esp = c.esp + 0x10u;  // 00551CB3 add esp, 0x10
        return Ret(c);  // 00551CB6 ret
    }
    Push(c, 0x4u);  // 00551CB7 push 0x04
    Push(c, 0x1u);  // 00551CB9 push 0x01
    c.ecx = c.esi;  // 00551CBB mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551CC2);  // 00551CBD call 0x0045D480
    c.esi = R32(c.esi);  // 00551CC2 mov esi, [esi]
    c.edx = R32(0x8C8DE4u);  // 00551CC4 mov edx, [0x008C8DE4]
    c.edi = Pop(c);  // 00551CCA pop edi
    W32(c.esi, c.edx);  // 00551CCB mov [esi], edx
    c.esi = Pop(c);  // 00551CCD pop esi
    c.esp = c.esp + 0x10u;  // 00551CCE add esp, 0x10
    return Ret(c);  // 00551CD1 ret
}

// BroLvl_kasserine_SetupGmcTruckDriver (00551CE0): the kass_gmctruck_driver anim set stored and its arrays reserved; the texts kass_gmctruck_driver; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_SetupGmcTruckDriver(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00551CE0 sub esp, 0x08
    c.ecx = R32(0x921E04u);  // 00551CE3 mov ecx, [0x00921E04]
    Push(c, c.esi);  // 00551CE9 push esi
    Push(c, 0x802394u);  // 00551CEA push 0x802394
    c.eax = c.esp + 0x8u;  // 00551CEF lea eax, [esp+0x08]
    c.esi = 0x4D38D81u;  // 00551CF3 mov esi, 0x4D38D81
    Push(c, c.eax);  // 00551CF8 push eax
    c.ecx = c.ecx + 0x238u;  // 00551CF9 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 00551CFF mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x00551D08);  // 00551D03 call 0x00461120
    c.ecx = c.eax;  // 00551D08 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00551D0F);  // 00551D0A call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 00551D0F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00551D13 push ecx
    c.ecx = R32(0x921E04u);  // 00551D14 mov ecx, [0x00921E04]
    c.edx = c.esp + 0xCu;  // 00551D1A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00551D1E push edx
    c.ecx = c.ecx + 0x744u;  // 00551D1F add ecx, 0x744
    W32(c.esp + 0xCu, 0x351DE5u);  // 00551D25 mov dword ptr [esp+0x0C], 0x351DE5
    W32(c.esp + 0x10u, c.esi);  // 00551D2D mov [esp+0x10], esi
    CallAt(c, 0x00464380, 0x00551D36);  // 00551D31 call 0x00464380
    c.ecx = c.eax;  // 00551D36 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00551D3D);  // 00551D38 call 0x004612F0
    c.esi = c.eax;  // 00551D3D mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00551D3F mov eax, [esi+0x08]
    if (int32_t(c.eax) != 0) {  // 00551D44 jbe 0x00551D54
        c.esi = R32(c.esi);  // 00551D46 mov esi, [esi]
        c.eax = R32(0x8C8D24u);  // 00551D48 mov eax, [0x008C8D24]
        W32(c.esi, c.eax);  // 00551D4D mov [esi], eax
        c.esi = Pop(c);  // 00551D4F pop esi
        c.esp = c.esp + 0x8u;  // 00551D50 add esp, 0x08
        return Ret(c);  // 00551D53 ret
    }
    Push(c, 0x4u);  // 00551D54 push 0x04
    Push(c, 0x1u);  // 00551D56 push 0x01
    c.ecx = c.esi;  // 00551D58 mov ecx, esi
    CallAt(c, 0x0045D480, 0x00551D5F);  // 00551D5A call 0x0045D480
    c.esi = R32(c.esi);  // 00551D5F mov esi, [esi]
    c.ecx = R32(0x8C8D24u);  // 00551D61 mov ecx, [0x008C8D24]
    W32(c.esi, c.ecx);  // 00551D67 mov [esi], ecx
    c.esi = Pop(c);  // 00551D69 pop esi
    c.esp = c.esp + 0x8u;  // 00551D6A add esp, 0x08
    return Ret(c);  // 00551D6D ret
}

// BroLvl_kasserine_SetupM3A1Driver (00554090): the kass_m3a1_driver anim set stored and its keys registered; the texts kass_m3a1_driver; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, FUN_00550880, FUN_00550910, FUN_00550b90, FUN_00550fd0, FUN_00551380, FUN_005514e0, FUN_00551550, FUN_00551630, FUN_00551740, FUN_00551980, BroLvl_kasserine_SetupDrones, FUN_00551ce0; a loop
void BroLvl_kasserine_SetupM3A1Driver(X86Context& c) {
    goto loc_00554090;
loc_00551D70:
    c.esp = c.esp - 0x10u;  // 00551D70 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00551D73 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00551D79 push ebx
    Push(c, c.ebp);  // 00551D7A push ebp
    Push(c, c.esi);  // 00551D7B push esi
    Push(c, c.edi);  // 00551D7C push edi
    Push(c, 0x802380u);  // 00551D7D push 0x802380
    c.eax = c.esp + 0x14u;  // 00551D82 lea eax, [esp+0x14]
    c.edi = 0x3CD0D9EDu;  // 00551D86 mov edi, 0x3CD0D9ED
    Push(c, c.eax);  // 00551D8B push eax
    c.ecx = c.ecx + 0x238u;  // 00551D8C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00551D92 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00551D9B);  // 00551D96 call 0x00461120
    c.ecx = c.eax;  // 00551D9B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00551DA2);  // 00551D9D call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00551DA2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00551DA6 push ecx
    c.ecx = R32(0x921E04u);  // 00551DA7 mov ecx, [0x00921E04]
    c.ebx = 0x8AA69263u;  // 00551DAD mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 00551DB2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00551DB8 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00551DBC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00551DC5);  // 00551DC0 call 0x004641E0
    c.esi = c.eax;  // 00551DC5 mov esi, eax
    c.edx = c.esp + 0x18u;  // 00551DC7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00551DCB push edx
    c.eax = c.esp + 0x14u;  // 00551DCC lea eax, [esp+0x14]
    Push(c, c.eax);  // 00551DD0 push eax
    c.ecx = c.esi;  // 00551DD1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551DD8);  // 00551DD3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00551DD8 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00551DDC mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00551DDF xor ebp, ebp
    if (c.eax == c.ecx) {  // 00551DE3 jnz 0x00551E00
        c.ecx = c.esp + 0x18u;  // 00551DE5 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00551DE9 push ecx
        c.edx = c.esp + 0x14u;  // 00551DEA lea edx, [esp+0x14]
        Push(c, c.edx);  // 00551DEE push edx
        c.ecx = c.esi;  // 00551DEF mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551DF1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551DF5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551DFE);  // 00551DF9 call 0x004608A0
        c.eax = R32(c.eax);  // 00551DFE mov eax, [eax]
    }
    c.ecx = R32(0x8C8E08u);  // 00551E00 mov ecx, [0x008C8E08]
    W32(c.eax + 0xCu, c.ecx);  // 00551E06 mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551E09 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551E0F lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 00551E13 mov ebx, 0x3453EC23
    Push(c, c.edx);  // 00551E18 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00551E19 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00551E1F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00551E23 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00551E2C);  // 00551E27 call 0x004641E0
    c.esi = c.eax;  // 00551E2C mov esi, eax
    c.eax = c.esp + 0x10u;  // 00551E2E lea eax, [esp+0x10]
    Push(c, c.eax);  // 00551E32 push eax
    c.ecx = c.esp + 0x1Cu;  // 00551E33 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00551E37 push ecx
    c.ecx = c.esi;  // 00551E38 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551E3F);  // 00551E3A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00551E3F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551E46 jnz 0x00551E63
        c.edx = c.esp + 0x18u;  // 00551E48 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00551E4C push edx
        c.eax = c.esp + 0x14u;  // 00551E4D lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551E51 push eax
        c.ecx = c.esi;  // 00551E52 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551E54 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551E58 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551E61);  // 00551E5C call 0x004608A0
        c.eax = R32(c.eax);  // 00551E61 mov eax, [eax]
    }
    c.ecx = R32(0x8C8E14u);  // 00551E63 mov ecx, [0x008C8E14]
    W32(c.eax + 0xCu, c.ecx);  // 00551E69 mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551E6C mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551E72 lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 00551E76 mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 00551E7B push edx
    c.ecx = c.ecx + 0x19Cu;  // 00551E7C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00551E82 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00551E86 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00551E8F);  // 00551E8A call 0x004641E0
    c.esi = c.eax;  // 00551E8F mov esi, eax
    c.eax = c.esp + 0x10u;  // 00551E91 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00551E95 push eax
    c.ecx = c.esp + 0x1Cu;  // 00551E96 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00551E9A push ecx
    c.ecx = c.esi;  // 00551E9B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551EA2);  // 00551E9D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00551EA2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551EA9 jnz 0x00551EC6
        c.edx = c.esp + 0x18u;  // 00551EAB lea edx, [esp+0x18]
        Push(c, c.edx);  // 00551EAF push edx
        c.eax = c.esp + 0x14u;  // 00551EB0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551EB4 push eax
        c.ecx = c.esi;  // 00551EB5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551EB7 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551EBB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551EC4);  // 00551EBF call 0x004608A0
        c.eax = R32(c.eax);  // 00551EC4 mov eax, [eax]
    }
    c.ecx = R32(0x8C8E20u);  // 00551EC6 mov ecx, [0x008C8E20]
    W32(c.eax + 0xCu, c.ecx);  // 00551ECC mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551ECF mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551ED5 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 00551ED9 mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 00551EDE push edx
    c.ecx = c.ecx + 0x19Cu;  // 00551EDF add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00551EE5 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00551EE9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00551EF2);  // 00551EED call 0x004641E0
    c.esi = c.eax;  // 00551EF2 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00551EF4 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00551EF8 push eax
    c.ecx = c.esp + 0x1Cu;  // 00551EF9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00551EFD push ecx
    c.ecx = c.esi;  // 00551EFE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551F05);  // 00551F00 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00551F05 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551F0C jnz 0x00551F29
        c.edx = c.esp + 0x18u;  // 00551F0E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00551F12 push edx
        c.eax = c.esp + 0x14u;  // 00551F13 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551F17 push eax
        c.ecx = c.esi;  // 00551F18 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551F1A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551F1E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551F27);  // 00551F22 call 0x004608A0
        c.eax = R32(c.eax);  // 00551F27 mov eax, [eax]
    }
    c.ecx = R32(0x8C8E2Cu);  // 00551F29 mov ecx, [0x008C8E2C]
    W32(c.eax + 0xCu, c.ecx);  // 00551F2F mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551F32 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551F38 lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 00551F3C mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 00551F41 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00551F42 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00551F48 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00551F4C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00551F55);  // 00551F50 call 0x004641E0
    c.esi = c.eax;  // 00551F55 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00551F57 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00551F5B push eax
    c.ecx = c.esp + 0x1Cu;  // 00551F5C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00551F60 push ecx
    c.ecx = c.esi;  // 00551F61 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551F68);  // 00551F63 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00551F68 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551F6F jnz 0x00551F8C
        c.edx = c.esp + 0x18u;  // 00551F71 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00551F75 push edx
        c.eax = c.esp + 0x14u;  // 00551F76 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551F7A push eax
        c.ecx = c.esi;  // 00551F7B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551F7D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551F81 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551F8A);  // 00551F85 call 0x004608A0
        c.eax = R32(c.eax);  // 00551F8A mov eax, [eax]
    }
    c.ecx = R32(0x8C8E38u);  // 00551F8C mov ecx, [0x008C8E38]
    W32(c.eax + 0xCu, c.ecx);  // 00551F92 mov [eax+0x0C], ecx
    c.ecx = R32(0x921E04u);  // 00551F95 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00551F9B lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 00551F9F mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 00551FA4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00551FA5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00551FAB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00551FAF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00551FB8);  // 00551FB3 call 0x004641E0
    c.esi = c.eax;  // 00551FB8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00551FBA lea eax, [esp+0x10]
    Push(c, c.eax);  // 00551FBE push eax
    c.ecx = c.esp + 0x1Cu;  // 00551FBF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00551FC3 push ecx
    c.ecx = c.esi;  // 00551FC4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00551FCB);  // 00551FC6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00551FCB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00551FD2 jnz 0x00552000
        c.edx = c.esp + 0x18u;  // 00551FD4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00551FD8 push edx
        c.eax = c.esp + 0x14u;  // 00551FD9 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00551FDD push eax
        c.ecx = c.esi;  // 00551FDE mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00551FE0 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00551FE4 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00551FED);  // 00551FE8 call 0x004608A0
        c.eax = R32(c.eax);  // 00551FED mov eax, [eax]
        c.ecx = R32(0x8C8E44u);  // 00551FEF mov ecx, [0x008C8E44]
        c.edi = Pop(c);  // 00551FF5 pop edi
        c.esi = Pop(c);  // 00551FF6 pop esi
        c.ebp = Pop(c);  // 00551FF7 pop ebp
        W32(c.eax + 0xCu, c.ecx);  // 00551FF8 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 00551FFB pop ebx
        c.esp = c.esp + 0x10u;  // 00551FFC add esp, 0x10
        return Ret(c);  // 00551FFF ret
    }
    c.edx = R32(0x8C8E44u);  // 00552000 mov edx, [0x008C8E44]
    c.edi = Pop(c);  // 00552006 pop edi
    c.esi = Pop(c);  // 00552007 pop esi
    c.ebp = Pop(c);  // 00552008 pop ebp
    W32(c.eax + 0xCu, c.edx);  // 00552009 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 0055200C pop ebx
    c.esp = c.esp + 0x10u;  // 0055200D add esp, 0x10
    return Ret(c);  // 00552010 ret
loc_00554090:
    CallAt(c, 0x00550880, 0x00554095);  // 00554090 call 0x00550880
    CallAt(c, 0x00550910, 0x0055409A);  // 00554095 call 0x00550910
    CallAt(c, 0x00550B90, 0x0055409F);  // 0055409A call 0x00550B90
    CallAt(c, 0x00550FD0, 0x005540A4);  // 0055409F call 0x00550FD0
    CallAt(c, 0x00551380, 0x005540A9);  // 005540A4 call 0x00551380
    CallAt(c, 0x005514E0, 0x005540AE);  // 005540A9 call 0x005514E0
    CallAt(c, 0x00551550, 0x005540B3);  // 005540AE call 0x00551550
    CallAt(c, 0x00551630, 0x005540B8);  // 005540B3 call 0x00551630
    CallAt(c, 0x00551740, 0x005540BD);  // 005540B8 call 0x00551740
    CallAt(c, 0x00551980, 0x005540C2);  // 005540BD call 0x00551980
    CallAt(c, 0x00551A90, 0x005540C7);  // 005540C2 call 0x00551A90
    CallAt(c, 0x00551CE0, 0x005540CC);  // 005540C7 call 0x00551CE0
    goto loc_00551D70;  // 005540CC jmp 0x00551D70
}

// BroLvl_kasserine_ClimbIn (005540E0): the climb_in anim of the entity's set looked up by name hash; the texts climb_in; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScrHandle_GetString2C40, Scr_HashName, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, ScriptString_Release, Scr_Free; the script interface's 0x922214, 0x92261C, 0x922620, 0x9224F4, 0x9224C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_ClimbIn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005540E0 push 0xFFFFFFFF
    Push(c, 0x34B2A9u);  // 005540E2 push 0x34B2A9
    c.eax = R32(c.fs_base);  // 005540E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005540ED push eax
    W32(c.fs_base, c.esp);  // 005540EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005540F5 sub esp, 0x48
    Push(c, c.ebx);  // 005540F8 push ebx
    Push(c, c.ebp);  // 005540F9 push ebp
    c.ebx = 0u;  // 005540FA xor ebx, ebx
    Push(c, c.esi);  // 005540FC push esi
    Push(c, c.edi);  // 005540FD push edi
    W32(c.esp + 0x28u, c.ebx);  // 005540FE mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00554102 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00554106 mov [esp+0x30], ebx
    Push(c, 0x4u);  // 0055410A push 0x04
    Push(c, 0x1u);  // 0055410C push 0x01
    c.ecx = c.esp + 0x30u;  // 0055410E lea ecx, [esp+0x30]
    W32(c.esp + 0x68u, c.ebx);  // 00554112 mov [esp+0x68], ebx
    CallAt(c, 0x00015A90, 0x0055411B);  // 00554116 call 0x00015A90
    c.esi = R32(c.esp + 0x68u);  // 0055411B mov esi, [esp+0x68]
    c.ebp = R32(c.esp + 0x28u);  // 0055411F mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00554123 push esi
    W32(c.ebp, c.esi);  // 00554124 mov [ebp], esi
    CallAt(c, R32(0x922214u), 0x0055412D);  // 00554127 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0055412D add esp, 0x04
    if (c.eax == 0) goto loc_00554337;  // 00554132 jz 0x00554337
    Push(c, c.esi);  // 00554138 push esi
    CallAt(c, 0x0011DB20, 0x0055413E);  // 00554139 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0055413E add esp, 0x04
    if (c.eax == c.ebx) {  // 00554143 jnz 0x0055414A
        c.eax = 0x922E94u;  // 00554145 mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 0055414A push 0x31A2EBC9
    c.ecx = c.eax;  // 0055414F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00554156);  // 00554151 call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 00554156 mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 0055415C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 00554164 mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 0055416A push eax
    c.edx = c.esp + 0x20u;  // 0055416B lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055416F push edx
    Push(c, c.ecx);  // 00554170 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00554171 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00554177 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055417D movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x00554189);  // 00554183 call [0x0092261C]
    c.eax = R32(c.esp + 0x28u);  // 00554189 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0055418D mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00554191 mov edx, [esp+0x30]
    Push(c, c.esi);  // 00554195 push esi
    W32(c.esp + 0x5Cu, c.eax);  // 00554196 mov [esp+0x5C], eax
    W32(c.esp + 0x60u, c.ecx);  // 0055419A mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 0055419E mov [esp+0x64], edx
    CallAt(c, 0x0011DB20, 0x005541A7);  // 005541A2 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 005541A7 add esp, 0x10
    if (c.eax == c.ebx) {  // 005541AC jnz 0x005541B3
        c.eax = 0x922E94u;  // 005541AE mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 005541B3 push 0x31A2EBC9
    c.ecx = c.eax;  // 005541B8 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005541BF);  // 005541BA call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 005541BF mov ecx, [0x00921E04]
    LoadSS(c, 0, R32(0x922EB8u));  // 005541C5 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0x898u);  // 005541CD mov ecx, [ecx+0x898]
    Push(c, c.eax);  // 005541D3 push eax
    c.edx = c.esp + 0x20u;  // 005541D4 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005541D8 push edx
    Push(c, c.ecx);  // 005541D9 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005541DA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005541E0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005541E6 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x005541F2);  // 005541EC call [0x00922620]
    c.xmm[0] = X86Xmm{};  // 005541F2 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x28u);  // 005541F5 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 005541F9 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 005541FD mov edx, [esp+0x30]
    Push(c, c.esi);  // 00554201 push esi
    W32(c.esp + 0x50u, c.eax);  // 00554202 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 00554206 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 0055420A mov [esp+0x58], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0055420E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00554214 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055421A movss [esp+0x34], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00554220 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00554226 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0055422C movss [esp+0x4C], xmm0
    CallAt(c, 0x0011DB20, 0x00554237);  // 00554232 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00554237 add esp, 0x10
    if (c.eax == c.ebx) {  // 0055423C jnz 0x00554243
        c.eax = 0x922E94u;  // 0055423E mov eax, 0x922E94
    }
    Push(c, 0x31A2EBC9u);  // 00554243 push 0x31A2EBC9
    c.ecx = c.eax;  // 00554248 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0055424F);  // 0055424A call 0x00458DA0
    c.ecx = R32(0x921E04u);  // 0055424F mov ecx, [0x00921E04]
    c.ecx = R32(c.ecx + 0x898u);  // 00554255 mov ecx, [ecx+0x898]
    Push(c, c.ebx);  // 0055425B push ebx
    c.edx = c.esp + 0x20u;  // 0055425C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00554260 push edx
    c.edx = c.esp + 0x3Cu;  // 00554261 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00554265 push edx
    Push(c, c.eax);  // 00554266 push eax
    Push(c, c.ecx);  // 00554267 push ecx
    Push(c, c.esi);  // 00554268 push esi
    CallAt(c, R32(0x9224F4u), 0x0055426F);  // 00554269 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0055426F add esp, 0x18
    c.eax = c.esp + 0x10u;  // 00554272 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00554276 push eax
    c.ecx = c.esp + 0x6Cu;  // 00554277 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011A170, 0x00554280);  // 0055427B call 0x0011A170
    c.edi = c.eax;  // 00554280 mov edi, eax
    c.ecx = c.esp + 0x14u;  // 00554282 lea ecx, [esp+0x14]
    Push(c, 0x8044D0u);  // 00554286 push 0x8044D0
    Push(c, c.ecx);  // 0055428B push ecx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0055428C mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D890, 0x00554296);  // 00554291 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00554296 add esp, 0x08
    Push(c, c.eax);  // 00554299 push eax
    c.edx = c.esp + 0x1Cu;  // 0055429A lea edx, [esp+0x1C]
    Push(c, c.edi);  // 0055429E push edi
    Push(c, c.edx);  // 0055429F push edx
    CallAt(c, 0x0011D8B0, 0x005542A5);  // 005542A0 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 005542A5 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005542AB add esp, 0x08
    Push(c, c.eax);  // 005542AE push eax
    c.ecx = c.ecx + 0x19Cu;  // 005542AF add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x005542BA);  // 005542B5 call 0x004641E0
    c.ecx = c.eax;  // 005542BA mov ecx, eax
    CallAt(c, 0x00461030, 0x005542C1);  // 005542BC call 0x00461030
    c.eax = R32(c.eax);  // 005542C1 mov eax, [eax]
    Push(c, c.eax);  // 005542C3 push eax
    c.eax = c.esp + 0x44u;  // 005542C4 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005542C8 push eax
    c.ecx = c.esp + 0x54u;  // 005542C9 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005542CD push ecx
    Push(c, 0xCE00786Eu);  // 005542CE push 0xCE00786E
    Push(c, c.esi);  // 005542D3 push esi
    CallAt(c, R32(0x9224C0u), 0x005542DA);  // 005542D4 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 005542DA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005542DD lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 005542E1 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x005542EA);  // 005542E5 call 0x0011D640
    Push(c, 0x10u);  // 005542EA push 0x10
    CallAt(c, R32(0x922928u), 0x005542F2);  // 005542EC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005542F2 add esp, 0x04
    if (c.eax != c.ebx) {  // 005542F7 jz 0x00554312
        c.edx = R32(c.esp + 0x6Cu);  // 005542F9 mov edx, [esp+0x6C]
        W32(c.eax, 0x7F4A1Cu);  // 005542FD mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x553870u);  // 00554303 mov dword ptr [eax+0x04], 0x553870
        W32(c.eax + 0x8u, c.esi);  // 0055430A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0055430D mov [eax+0x0C], edx
        goto loc_00554314;  // 00554310 jmp 0x00554314
    }
    c.eax = 0u;  // 00554312 xor eax, eax
loc_00554314:
    Push(c, c.ebx);  // 00554314 push ebx
    Push(c, c.eax);  // 00554315 push eax
    Push(c, c.esi);  // 00554316 push esi
    Push(c, c.ebx);  // 00554317 push ebx
    Push(c, c.ebx);  // 00554318 push ebx
    Push(c, c.ebx);  // 00554319 push ebx
    CallAt(c, R32(0x92216Cu), 0x00554320);  // 0055431A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554320 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x988u);  // 00554325 mov ecx, [eax+0x988]
    c.esp = c.esp + 0x18u;  // 0055432B add esp, 0x18
    c.ecx = c.ecx + 1u;  // 0055432E inc ecx
    W32(c.eax + 0x988u, c.ecx);  // 0055432F mov [eax+0x988], ecx
    goto loc_00554343;  // 00554335 jmp 0x00554343
loc_00554337:
    c.eax = R32(0x921E04u);  // 00554337 mov eax, [0x00921E04]
    W8(c.eax + 0x83Du, uint8_t(0x1u));  // 0055433C mov byte ptr [eax+0x83D], 0x01
loc_00554343:
    Push(c, c.ebp);  // 00554343 push ebp
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00554344 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00554351);  // 0055434C call 0x002F5E10
    c.ecx = R32(c.esp + 0x5Cu);  // 00554351 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 00554355 add esp, 0x04
    c.edi = Pop(c);  // 00554358 pop edi
    c.esi = Pop(c);  // 00554359 pop esi
    c.ebp = Pop(c);  // 0055435A pop ebp
    W32(c.fs_base, c.ecx);  // 0055435B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00554362 pop ebx
    c.esp = c.esp + 0x54u;  // 00554363 add esp, 0x54
    return Ret(c);  // 00554366 ret
}

// BroLvl_kasserine_ThreadImport555E60 (00555E60): a piece of BroLvl_kasserine_Ev06LastRun (+0x17C0); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport555E60(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00555E60 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00555E67 jz 0x00555E6E
        c.eax = c.eax + 0x4u;  // 00555E69 add eax, 0x04
        goto loc_00555E70;  // 00555E6C jmp 0x00555E70
    }
    c.eax = 0u;  // 00555E6E xor eax, eax
loc_00555E70:
    c.eax = R32(c.eax);  // 00555E70 mov eax, [eax]
    Push(c, c.ecx);  // 00555E72 push ecx
    c.ecx = c.esp;  // 00555E73 mov ecx, esp
    Push(c, 0x5546A0u);  // 00555E75 push 0x5546A0
    Push(c, 0x0u);  // 00555E7A push 0x00
    Push(c, 0x0u);  // 00555E7C push 0x00
    Push(c, 0x0u);  // 00555E7E push 0x00
    Push(c, 0x0u);  // 00555E80 push 0x00
    W32(c.ecx, c.eax);  // 00555E82 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00555E89);  // 00555E84 call 0x0011A910
    c.ecx = R32(0x921E04u);  // 00555E89 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00555E8F add esp, 0x18
    W32(c.ecx + 0x8C0u, 0x7u);  // 00555E92 mov dword ptr [ecx+0x8C0], 0x07
    return Ret(c);  // 00555E9C ret
}

// BroLvl_kasserine_ThreadImport558E60 (00558E60): a piece of BroLvl_kasserine_Ev06SquadAndTanks (+0xD90); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport558E60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E04u);  // 00558E60 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x87Cu);  // 00558E65 mov ecx, [eax+0x87C]
    c.eax = R32(c.eax + 0x4u);  // 00558E6B mov eax, [eax+0x04]
    Push(c, c.ecx);  // 00558E6E push ecx
    ua = c.ecx; ub = 0x6u;
    c.ecx = c.esp;  // 00558E72 mov ecx, esp
    W32(c.ecx, c.eax);  // 00558E74 mov [ecx], eax
    if (ua == ub) {  // 00558E76 jnz 0x00558E7F
        Push(c, 0x5580D0u);  // 00558E78 push 0x5580D0
        goto loc_00558E84;  // 00558E7D jmp 0x00558E84
    }
    Push(c, 0x5566C0u);  // 00558E7F push 0x5566C0
loc_00558E84:
    Push(c, 0x0u);  // 00558E84 push 0x00
    Push(c, 0x0u);  // 00558E86 push 0x00
    Push(c, 0x0u);  // 00558E88 push 0x00
    Push(c, 0x0u);  // 00558E8A push 0x00
    CallAt(c, 0x0011A910, 0x00558E91);  // 00558E8C call 0x0011A910
    c.ecx = R32(0x921E04u);  // 00558E91 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8C0u, 0x6u);  // 00558E97 mov dword ptr [ecx+0x8C0], 0x06
    c.edx = R32(0x921E04u);  // 00558EA1 mov edx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00558EA7 add esp, 0x18
    W8(c.edx + 0x84Cu, uint8_t(0x1u));  // 00558EAA mov byte ptr [edx+0x84C], 0x01
    return Ret(c);  // 00558EB1 ret
}

// BroLvl_kasserine_ThreadImport55AB50 (0055AB50): a piece of BroLvl_kasserine_Event3Part2 (+0x1C90); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport55AB50(X86Context& c) {
    c.eax = R32(0x921E04u);  // 0055AB50 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055AB57 jz 0x0055AB5E
        c.eax = c.eax + 0x4u;  // 0055AB59 add eax, 0x04
        goto loc_0055AB60;  // 0055AB5C jmp 0x0055AB60
    }
    c.eax = 0u;  // 0055AB5E xor eax, eax
loc_0055AB60:
    c.eax = R32(c.eax);  // 0055AB60 mov eax, [eax]
    Push(c, c.ecx);  // 0055AB62 push ecx
    c.ecx = c.esp;  // 0055AB63 mov ecx, esp
    Push(c, 0x558EC0u);  // 0055AB65 push 0x558EC0
    Push(c, 0x0u);  // 0055AB6A push 0x00
    Push(c, 0x0u);  // 0055AB6C push 0x00
    Push(c, 0x0u);  // 0055AB6E push 0x00
    Push(c, 0x0u);  // 0055AB70 push 0x00
    W32(c.ecx, c.eax);  // 0055AB72 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0055AB79);  // 0055AB74 call 0x0011A910
    c.ecx = R32(0x921E04u);  // 0055AB79 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055AB7F add esp, 0x18
    W32(c.ecx + 0x8C0u, 0x5u);  // 0055AB82 mov dword ptr [ecx+0x8C0], 0x05
    return Ret(c);  // 0055AB8C ret
}

// BroLvl_kasserine_ThreadImport55AFE0 (0055AFE0): a piece of BroLvl_kasserine_Checkpoint4Trucks (+0x450); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport55AFE0(X86Context& c) {
    c.eax = R32(0x921E04u);  // 0055AFE0 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055AFE7 jz 0x0055AFEE
        c.eax = c.eax + 0x4u;  // 0055AFE9 add eax, 0x04
        goto loc_0055AFF0;  // 0055AFEC jmp 0x0055AFF0
    }
    c.eax = 0u;  // 0055AFEE xor eax, eax
loc_0055AFF0:
    c.eax = R32(c.eax);  // 0055AFF0 mov eax, [eax]
    Push(c, c.ecx);  // 0055AFF2 push ecx
    c.ecx = c.esp;  // 0055AFF3 mov ecx, esp
    Push(c, 0x55AB90u);  // 0055AFF5 push 0x55AB90
    Push(c, 0x0u);  // 0055AFFA push 0x00
    Push(c, 0x0u);  // 0055AFFC push 0x00
    Push(c, 0x0u);  // 0055AFFE push 0x00
    Push(c, 0x0u);  // 0055B000 push 0x00
    W32(c.ecx, c.eax);  // 0055B002 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0055B009);  // 0055B004 call 0x0011A910
    c.ecx = R32(0x921E04u);  // 0055B009 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055B00F add esp, 0x18
    W32(c.ecx + 0x8C0u, 0x4u);  // 0055B012 mov dword ptr [ecx+0x8C0], 0x04
    return Ret(c);  // 0055B01C ret
}

// BroLvl_kasserine_ThreadImport560490 (00560490): a piece of BroLvl_kasserine_Ev03HawkinsGetShot (+0x1250); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport560490(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E04u);  // 00560490 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x87Cu);  // 00560495 mov ecx, [eax+0x87C]
    Push(c, c.ecx);  // 0056049B push ecx
    ua = c.ecx; ub = 0x3u;
    c.ecx = c.esp;  // 0056049F mov ecx, esp
    if (ua == ub) {  // 005604A1 jnz 0x005604CE
        c.eax = R32(c.eax + 0x4u);  // 005604A3 mov eax, [eax+0x04]
        Push(c, 0x55F240u);  // 005604A6 push 0x55F240
        Push(c, 0x0u);  // 005604AB push 0x00
        Push(c, 0x0u);  // 005604AD push 0x00
        Push(c, 0x0u);  // 005604AF push 0x00
        Push(c, 0x0u);  // 005604B1 push 0x00
        W32(c.ecx, c.eax);  // 005604B3 mov [ecx], eax
        CallAt(c, 0x0011A910, 0x005604BA);  // 005604B5 call 0x0011A910
        c.ecx = R32(0x921E04u);  // 005604BA mov ecx, [0x00921E04]
        W32(c.ecx + 0x8C0u, 0x3u);  // 005604C0 mov dword ptr [ecx+0x8C0], 0x03
        c.esp = c.esp + 0x18u;  // 005604CA add esp, 0x18
        return Ret(c);  // 005604CD ret
    }
    c.edx = R32(c.eax + 0x4u);  // 005604CE mov edx, [eax+0x04]
    Push(c, 0x55D0B0u);  // 005604D1 push 0x55D0B0
    Push(c, 0x0u);  // 005604D6 push 0x00
    Push(c, 0x0u);  // 005604D8 push 0x00
    Push(c, 0x0u);  // 005604DA push 0x00
    Push(c, 0x0u);  // 005604DC push 0x00
    W32(c.ecx, c.edx);  // 005604DE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005604E5);  // 005604E0 call 0x0011A910
    c.eax = R32(0x921E04u);  // 005604E5 mov eax, [0x00921E04]
    W32(c.eax + 0x8C0u, 0x3u);  // 005604EA mov dword ptr [eax+0x8C0], 0x03
    c.esp = c.esp + 0x18u;  // 005604F4 add esp, 0x18
    return Ret(c);  // 005604F7 ret
}

// BroLvl_kasserine_ThreadImport562230 (00562230): a piece of BroLvl_kasserine_Event2 (+0x1D30); a thread import; calls Scr_AddThreadImport
void BroLvl_kasserine_ThreadImport562230(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00562230 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00562237 jz 0x0056223E
        c.eax = c.eax + 0x4u;  // 00562239 add eax, 0x04
        goto loc_00562240;  // 0056223C jmp 0x00562240
    }
    c.eax = 0u;  // 0056223E xor eax, eax
loc_00562240:
    c.eax = R32(c.eax);  // 00562240 mov eax, [eax]
    Push(c, c.ecx);  // 00562242 push ecx
    c.ecx = c.esp;  // 00562243 mov ecx, esp
    Push(c, 0x560500u);  // 00562245 push 0x560500
    Push(c, 0x0u);  // 0056224A push 0x00
    Push(c, 0x0u);  // 0056224C push 0x00
    Push(c, 0x0u);  // 0056224E push 0x00
    Push(c, 0x0u);  // 00562250 push 0x00
    W32(c.ecx, c.eax);  // 00562252 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00562259);  // 00562254 call 0x0011A910
    c.ecx = R32(0x921E04u);  // 00562259 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8C0u, 0x2u);  // 0056225F mov dword ptr [ecx+0x8C0], 0x02
    c.edx = R32(0x921E04u);  // 00562269 mov edx, [0x00921E04]
    W32(c.edx + 0x93Cu, 0x3u);  // 0056226F mov dword ptr [edx+0x93C], 0x03
    c.eax = R32(0x921E04u);  // 00562279 mov eax, [0x00921E04]
    W32(c.eax + 0x840u, 0x0u);  // 0056227E mov dword ptr [eax+0x840], 0x00
    c.ecx = R32(0x921E04u);  // 00562288 mov ecx, [0x00921E04]
    W32(c.ecx + 0x844u, 0x0u);  // 0056228E mov dword ptr [ecx+0x844], 0x00
    c.edx = R32(0x921E04u);  // 00562298 mov edx, [0x00921E04]
    W32(c.edx + 0x92Cu, 0x0u);  // 0056229E mov dword ptr [edx+0x92C], 0x00
    c.eax = R32(0x921E04u);  // 005622A8 mov eax, [0x00921E04]
    W32(c.eax + 0x950u, 0x8u);  // 005622AD mov dword ptr [eax+0x950], 0x08
    c.ecx = R32(0x921E04u);  // 005622B7 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005622BD add esp, 0x18
    W32(c.ecx + 0x940u, 0x6u);  // 005622C0 mov dword ptr [ecx+0x940], 0x06
    return Ret(c);  // 005622CA ret
}

// LevelScript_kasserine_Main (00564810): the texts InternalMain, entrypoint.inl; calls Scr_Alloc, FUN_00566c80, anim_wad_Anim_Ctor_PROLOGUE; the script interface's 0x9229EC, 0x9229F0, 0x922928, 0x92216C; an SEH frame
void LevelScript_kasserine_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00564810 push 0xFFFFFFFF
    Push(c, 0x34BECFu);  // 00564812 push 0x34BECF
    c.eax = R32(c.fs_base);  // 00564817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056481D push eax
    W32(c.fs_base, c.esp);  // 0056481E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00564825 push ecx
    Push(c, 0x4u);  // 00564826 push 0x04
    Push(c, 0x9A8u);  // 00564828 push 0x9A8
    CallAt(c, 0x002FB3D0, 0x00564832);  // 0056482D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00564832 add esp, 0x08
    W32(c.esp, c.eax);  // 00564835 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0056483A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00564842 jz 0x0056484D
        c.ecx = c.eax;  // 00564844 mov ecx, eax
        CallAt(c, 0x00566C80, 0x0056484B);  // 00564846 call 0x00566C80
        goto loc_0056484F;  // 0056484B jmp 0x0056484F
    }
    c.eax = 0u;  // 0056484D xor eax, eax
loc_0056484F:
    Push(c, c.esi);  // 0056484F push esi
    Push(c, 0x4u);  // 00564850 push 0x04
    Push(c, 0x19Cu);  // 00564852 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00564857 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921E0Cu, c.eax);  // 0056485F mov [0x00921E0C], eax
    W32(0x921E04u, c.eax);  // 00564864 mov [0x00921E04], eax
    W32(0x922EF8u, c.eax);  // 00564869 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0056486E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x00564878);  // 00564873 call 0x002FB3D0
    c.esi = c.eax;  // 00564878 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0056487A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0056487D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00564883 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0056488B jz 0x0056489E
        c.ecx = c.esi;  // 0056488D mov ecx, esi
        CallAt(c, 0x0045D710, 0x00564894);  // 0056488F call 0x0045D710
        W32(c.esi, 0x8040B4u);  // 00564894 mov dword ptr [esi], 0x8040B4
        c.eax = c.esi;  // 0056489A mov eax, esi
        goto loc_005648A0;  // 0056489C jmp 0x005648A0
    }
    c.eax = 0u;  // 0056489E xor eax, eax
loc_005648A0:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005648A0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E10u, c.eax);  // 005648A8 mov [0x00921E10], eax
    W32(0x921E08u, c.eax);  // 005648AD mov [0x00921E08], eax
    W32(0x922EFCu, c.eax);  // 005648B2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 005648B7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x005648C2);  // 005648BC call [0x009229EC]
    c.ecx = R32(0x921E0Cu);  // 005648C2 mov ecx, [0x00921E0C]
    W32(c.ecx + 0x4u, c.eax);  // 005648C8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x005648D1);  // 005648CB call [0x009229F0]
    Push(c, 0xCu);  // 005648D1 push 0x0C
    W32(0x922EECu, c.eax);  // 005648D3 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 005648D8 mov [0x009236DC], eax
    W32(0x921E18u, c.eax);  // 005648DD mov [0x00921E18], eax
    CallAt(c, R32(0x922928u), 0x005648E8);  // 005648E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005648E8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 005648ED pop esi
    if (ua == 0) goto loc_00564915;  // 005648EE jz 0x00564915
    c.ecx = R32(0x921E0Cu);  // 005648F0 mov ecx, [0x00921E0C]
    if (c.ecx != 0) {  // 005648F8 jz 0x005648FF
        c.ecx = c.ecx + 0x4u;  // 005648FA add ecx, 0x04
        goto loc_00564901;  // 005648FD jmp 0x00564901
    }
    c.ecx = 0u;  // 005648FF xor ecx, ecx
loc_00564901:
    W32(c.eax, 0x7F5BA0u);  // 00564901 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x564800u);  // 00564907 mov dword ptr [eax+0x04], 0x564800
    c.edx = R32(c.ecx);  // 0056490E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00564910 mov [eax+0x08], edx
    goto loc_00564917;  // 00564913 jmp 0x00564917
loc_00564915:
    c.eax = 0u;  // 00564915 xor eax, eax
loc_00564917:
    c.ecx = R32(0x921E0Cu);  // 00564917 mov ecx, [0x00921E0C]
    c.ecx = R32(c.ecx + 0x4u);  // 0056491D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 00564920 push 0x01
    Push(c, c.eax);  // 00564922 push eax
    Push(c, c.ecx);  // 00564923 push ecx
    Push(c, 0x7F8B1Cu);  // 00564924 push 0x7F8B1C
    Push(c, 0x0u);  // 00564929 push 0x00
    Push(c, 0x7F8B0Cu);  // 0056492B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x00564936);  // 00564930 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00564936 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0056493A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0056493F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00564946 add esp, 0x28
    return Ret(c);  // 00564949 ret
}

// AeThreadFunctor4_ent_i_str_b_Invoke (00564DB0): calls ScriptString_Copy
void AeThreadFunctor4_ent_i_str_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00564DB0 push ecx
    Push(c, c.esi);  // 00564DB1 push esi
    c.esi = c.ecx;  // 00564DB2 mov esi, ecx
    c.eax = 0u;  // 00564DB4 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 00564DB6 mov al, byte ptr [esi+0x14]
    c.edx = c.esi + 0x10u;  // 00564DB9 lea edx, [esi+0x10]
    Push(c, c.eax);  // 00564DBC push eax
    Push(c, c.ecx);  // 00564DBD push ecx
    c.ecx = c.esp;  // 00564DBE mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00564DC0 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00564DC4 push edx
    CallAt(c, 0x0011D5E0, 0x00564DCA);  // 00564DC5 call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 00564DCA mov eax, [esi+0x0C]
    Push(c, c.eax);  // 00564DCD push eax
    Push(c, c.ecx);  // 00564DCE push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00564DCF mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00564DD2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00564DD4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00564DD8 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00564DDD);  // 00564DDA call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 00564DDD add esp, 0x10
    c.esi = Pop(c);  // 00564DE0 pop esi
    c.ecx = Pop(c);  // 00564DE1 pop ecx
    return Ret(c);  // 00564DE2 ret
}

// AeThreadFunctor4_ent_i_i_str_Invoke (00564EC0): calls ScriptString_Copy
void AeThreadFunctor4_ent_i_i_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00564EC0 push ecx
    Push(c, c.esi);  // 00564EC1 push esi
    c.esi = c.ecx;  // 00564EC2 mov esi, ecx
    Push(c, c.ecx);  // 00564EC4 push ecx
    c.eax = c.esi + 0x14u;  // 00564EC5 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 00564EC8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00564ECA mov [esp+0x08], esp
    Push(c, c.eax);  // 00564ECE push eax
    CallAt(c, 0x0011D5E0, 0x00564ED4);  // 00564ECF call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 00564ED4 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 00564ED7 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 00564EDA push ecx
    Push(c, c.edx);  // 00564EDB push edx
    Push(c, c.ecx);  // 00564EDC push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00564EDD mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00564EE0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00564EE2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00564EE6 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00564EEB);  // 00564EE8 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 00564EEB add esp, 0x10
    c.esi = Pop(c);  // 00564EEE pop esi
    c.ecx = Pop(c);  // 00564EEF pop ecx
    return Ret(c);  // 00564EF0 ret
}

// AeThreadFunctor7_ent_vec_f_str_i_ent_i_KASSRINE_Ctor (00564FA0): calls ScriptString_Copy; an SEH frame; ret 0x20
void AeThreadFunctor7_ent_vec_f_str_i_ent_i_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00564FA0 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 00564FA2 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 00564FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00564FAD push eax
    W32(c.fs_base, c.esp);  // 00564FAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00564FB5 push ecx
    Push(c, c.esi);  // 00564FB6 push esi
    c.esi = c.ecx;  // 00564FB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00564FB9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 00564FBD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00564FC1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00564FC5 mov [esi+0x04], eax
    W32(c.esi, 0x802404u);  // 00564FC8 mov dword ptr [esi], 0x802404
    c.edx = R32(c.ecx);  // 00564FCE mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 00564FD0 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 00564FD4 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 00564FD7 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 00564FD9 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 00564FDC mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00564FDE mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00564FE1 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00564FE4 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 00564FE7 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 00564FEB mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00564FEE mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 00564FF2 mov eax, [edx]
    Push(c, c.ecx);  // 00564FF4 push ecx
    c.ecx = c.esi + 0x1Cu;  // 00564FF5 lea ecx, [esi+0x1C]
    W32(c.esp + 0x14u, 0x0u);  // 00564FF8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x18u, c.eax);  // 00565000 mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x00565008);  // 00565003 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 00565008 mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0056500C mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 0056500E mov ecx, [esp+0x30]
    W32(c.esi + 0x20u, c.eax);  // 00565012 mov [esi+0x20], eax
    c.edx = R32(c.ecx);  // 00565015 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 00565017 mov eax, [esp+0x34]
    W32(c.esi + 0x24u, c.edx);  // 0056501B mov [esi+0x24], edx
    c.ecx = R32(c.eax);  // 0056501E mov ecx, [eax]
    W32(c.esi + 0x28u, c.ecx);  // 00565020 mov [esi+0x28], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00565023 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00565027 mov eax, esi
    c.esi = Pop(c);  // 00565029 pop esi
    W32(c.fs_base, c.ecx);  // 0056502A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565031 add esp, 0x10
    return Ret(c, 0x20);  // 00565034 ret 0x20
}

// AeThreadFunctor7_ent_vec_f_str_i_ent_i_Invoke (00565040): calls ScriptString_Copy
void AeThreadFunctor7_ent_vec_f_str_i_ent_i_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00565040 push ecx
    Push(c, c.esi);  // 00565041 push esi
    c.esi = c.ecx;  // 00565042 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 00565044 mov eax, [esi+0x28]
    Push(c, c.eax);  // 00565047 push eax
    Push(c, c.ecx);  // 00565048 push ecx
    c.ecx = R32(c.esi + 0x24u);  // 00565049 mov ecx, [esi+0x24]
    c.eax = c.esp;  // 0056504C mov eax, esp
    W32(c.eax, c.ecx);  // 0056504E mov [eax], ecx
    c.edx = R32(c.esi + 0x20u);  // 00565050 mov edx, [esi+0x20]
    W32(c.esp + 0xCu, c.esp);  // 00565053 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00565057 push edx
    Push(c, c.ecx);  // 00565058 push ecx
    c.eax = c.esi + 0x1Cu;  // 00565059 lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 0056505C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0056505E mov [esp+0x14], esp
    Push(c, c.eax);  // 00565062 push eax
    CallAt(c, 0x0011D5E0, 0x00565068);  // 00565063 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x18u);  // 00565068 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 0056506B push ecx
    c.edx = c.esi + 0xCu;  // 0056506C lea edx, [esi+0x0C]
    c.ecx = R32(c.edx);  // 0056506F mov ecx, [edx]
    c.esp = c.esp - 0xCu;  // 00565071 sub esp, 0x0C
    c.eax = c.esp;  // 00565074 mov eax, esp
    W32(c.eax, c.ecx);  // 00565076 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00565078 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0056507B mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 0056507E mov [eax+0x04], ecx
    Push(c, c.ecx);  // 00565081 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00565082 mov ecx, [esi+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00565085 mov [eax+0x08], edx
    c.eax = c.esp;  // 00565088 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0056508A mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0056508E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00565093);  // 00565090 call [esi+0x04]
    c.esp = c.esp + 0x24u;  // 00565093 add esp, 0x24
    c.esi = Pop(c);  // 00565096 pop esi
    c.ecx = Pop(c);  // 00565097 pop ecx
    return Ret(c);  // 00565098 ret
}

// AeThreadFunctor5_ent_i_str_b_ent_KASSRINE_Ctor (005650A0): calls ScriptString_Copy; an SEH frame; ret 0x18
void AeThreadFunctor5_ent_i_str_b_ent_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005650A0 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 005650A2 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 005650A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005650AD push eax
    W32(c.fs_base, c.esp);  // 005650AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005650B5 push ecx
    Push(c, c.esi);  // 005650B6 push esi
    c.esi = c.ecx;  // 005650B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 005650B9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 005650BD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 005650C1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 005650C5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 005650C8 mov eax, [esp+0x20]
    W32(c.esi, 0x802410u);  // 005650CC mov dword ptr [esi], 0x802410
    c.edx = R32(c.ecx);  // 005650D2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 005650D4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 005650D7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 005650D9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 005650DD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 005650E0 push edx
    c.ecx = c.esi + 0x10u;  // 005650E1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 005650E4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x005650F1);  // 005650EC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 005650F1 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005650F5 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 005650F7 mov edx, [esp+0x2C]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 005650FB mov byte ptr [esi+0x14], cl
    c.eax = R32(c.edx);  // 005650FE mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00565100 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.eax);  // 00565104 mov [esi+0x18], eax
    c.eax = c.esi;  // 00565107 mov eax, esi
    c.esi = Pop(c);  // 00565109 pop esi
    W32(c.fs_base, c.ecx);  // 0056510A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565111 add esp, 0x10
    return Ret(c, 0x18);  // 00565114 ret 0x18
}

// AeThreadFunctor5_ent_i_str_b_ent_Invoke (00565120): calls ScriptString_Copy
void AeThreadFunctor5_ent_i_str_b_ent_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00565120 push ecx
    Push(c, c.esi);  // 00565121 push esi
    Push(c, c.ecx);  // 00565122 push ecx
    c.esi = c.ecx;  // 00565123 mov esi, ecx
    c.ecx = R32(c.esi + 0x18u);  // 00565125 mov ecx, [esi+0x18]
    c.eax = c.esp;  // 00565128 mov eax, esp
    W32(c.eax, c.ecx);  // 0056512A mov [eax], ecx
    c.edx = 0u;  // 0056512C xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x14u)));  // 0056512E mov dl, byte ptr [esi+0x14]
    W32(c.esp + 0x8u, c.esp);  // 00565131 mov [esp+0x08], esp
    c.eax = c.esi + 0x10u;  // 00565135 lea eax, [esi+0x10]
    Push(c, c.edx);  // 00565138 push edx
    Push(c, c.ecx);  // 00565139 push ecx
    c.ecx = c.esp;  // 0056513A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0056513C mov [esp+0x10], esp
    Push(c, c.eax);  // 00565140 push eax
    CallAt(c, 0x0011D5E0, 0x00565146);  // 00565141 call 0x0011D5E0
    c.ecx = R32(c.esi + 0xCu);  // 00565146 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x8u);  // 00565149 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0056514C push ecx
    Push(c, c.ecx);  // 0056514D push ecx
    c.eax = c.esp;  // 0056514E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00565150 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00565154 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00565159);  // 00565156 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00565159 add esp, 0x14
    c.esi = Pop(c);  // 0056515C pop esi
    c.ecx = Pop(c);  // 0056515D pop ecx
    return Ret(c);  // 0056515E ret
}

// AeThreadFunctor4_ent_i_str_ent_Invoke (005651D0): calls ScriptString_Copy
void AeThreadFunctor4_ent_i_str_ent_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 005651D0 push ecx
    Push(c, c.esi);  // 005651D1 push esi
    Push(c, c.ecx);  // 005651D2 push ecx
    c.esi = c.ecx;  // 005651D3 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 005651D5 mov ecx, [esi+0x14]
    W32(c.esp + 0x8u, c.esp);  // 005651D8 mov [esp+0x08], esp
    c.eax = c.esp;  // 005651DC mov eax, esp
    Push(c, c.ecx);  // 005651DE push ecx
    W32(c.eax, c.ecx);  // 005651DF mov [eax], ecx
    c.edx = c.esi + 0x10u;  // 005651E1 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 005651E4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005651E6 mov [esp+0x0C], esp
    Push(c, c.edx);  // 005651EA push edx
    CallAt(c, 0x0011D5E0, 0x005651F0);  // 005651EB call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 005651F0 mov eax, [esi+0x0C]
    Push(c, c.eax);  // 005651F3 push eax
    Push(c, c.ecx);  // 005651F4 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 005651F5 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 005651F8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005651FA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005651FE mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00565203);  // 00565200 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 00565203 add esp, 0x10
    c.esi = Pop(c);  // 00565206 pop esi
    c.ecx = Pop(c);  // 00565207 pop ecx
    return Ret(c);  // 00565208 ret
}

// AeThreadFunctor3_ent_ent_b_Invoke (00565230): 
void AeThreadFunctor3_ent_ent_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 00565230 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 00565233 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00565235 mov al, byte ptr [ecx+0x10]
    Push(c, c.eax);  // 00565238 push eax
    Push(c, c.ecx);  // 00565239 push ecx
    c.eax = c.esp;  // 0056523A mov eax, esp
    W32(c.eax, c.edx);  // 0056523C mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0056523E mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00565241 push ecx
    c.eax = c.esp;  // 00565242 mov eax, esp
    W32(c.eax, c.edx);  // 00565244 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00565249);  // 00565246 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00565249 add esp, 0x0C
    return Ret(c);  // 0056524C ret
}

// AeThreadFunctor5_ent_arrent_hash_vec_vec_KASSRINE_Ctor (005658D0): calls PtrVector_Assign_PROLOGUE_45C270; an SEH frame; ret 0x18
void AeThreadFunctor5_ent_arrent_hash_vec_vec_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005658D0 push 0xFFFFFFFF
    Push(c, 0x34BEE8u);  // 005658D2 push 0x34BEE8
    c.eax = R32(c.fs_base);  // 005658D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005658DD push eax
    W32(c.fs_base, c.esp);  // 005658DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005658E5 push ecx
    Push(c, c.esi);  // 005658E6 push esi
    c.esi = c.ecx;  // 005658E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 005658E9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 005658ED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 005658F1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 005658F5 mov [esi+0x04], ecx
    W32(c.esi, 0x802D60u);  // 005658F8 mov dword ptr [esi], 0x802D60
    c.ecx = R32(c.edx);  // 005658FE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00565900 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 00565904 mov [esi+0x08], ecx
    c.eax = 0u;  // 00565907 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00565909 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0056590C push edx
    W32(c.esp + 0x14u, c.eax);  // 0056590D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00565911 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00565913 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00565916 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0056591E);  // 00565919 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0056591E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 00565922 mov ecx, [eax]
    c.eax = R32(c.esp + 0x28u);  // 00565924 mov eax, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 00565928 mov [esi+0x18], ecx
    c.ecx = R32(c.eax);  // 0056592B mov ecx, [eax]
    c.edx = c.esi + 0x1Cu;  // 0056592D lea edx, [esi+0x1C]
    W32(c.edx, c.ecx);  // 00565930 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00565932 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 00565935 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 00565938 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0056593B mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x2Cu);  // 0056593E mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 00565942 mov eax, [edx]
    c.ecx = c.esi + 0x28u;  // 00565944 lea ecx, [esi+0x28]
    W32(c.ecx, c.eax);  // 00565947 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 00565949 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 0056594C mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 0056594F mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00565952 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x8u);  // 00565955 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00565959 mov eax, esi
    c.esi = Pop(c);  // 0056595B pop esi
    W32(c.fs_base, c.ecx);  // 0056595C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565963 add esp, 0x10
    return Ret(c, 0x18);  // 00565966 ret 0x18
}

// AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Ctor (005659E0): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy; an SEH frame; ret 0x20
void AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005659E0 push 0xFFFFFFFF
    Push(c, 0x34BF13u);  // 005659E2 push 0x34BF13
    c.eax = R32(c.fs_base);  // 005659E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005659ED push eax
    W32(c.fs_base, c.esp);  // 005659EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005659F5 push ecx
    Push(c, c.esi);  // 005659F6 push esi
    c.esi = c.ecx;  // 005659F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 005659F9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 005659FD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 00565A01 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00565A05 mov [esi+0x04], ecx
    W32(c.esi, 0x802D78u);  // 00565A08 mov dword ptr [esi], 0x802D78
    c.ecx = R32(c.edx);  // 00565A0E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00565A10 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 00565A14 mov [esi+0x08], ecx
    c.eax = 0u;  // 00565A17 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00565A19 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 00565A1C push edx
    W32(c.esp + 0x14u, c.eax);  // 00565A1D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00565A21 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00565A23 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00565A26 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x00565A2E);  // 00565A29 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 00565A2E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 00565A32 mov ecx, [eax]
    c.eax = R32(c.esp + 0x28u);  // 00565A34 mov eax, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 00565A38 mov [esi+0x18], ecx
    c.ecx = R32(c.eax);  // 00565A3B mov ecx, [eax]
    c.edx = c.esi + 0x1Cu;  // 00565A3D lea edx, [esi+0x1C]
    W32(c.edx, c.ecx);  // 00565A40 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00565A42 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 00565A45 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 00565A48 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 00565A4B mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x2Cu);  // 00565A4E mov edx, [esp+0x2C]
    c.eax = R32(c.edx);  // 00565A52 mov eax, [edx]
    c.ecx = c.esi + 0x28u;  // 00565A54 lea ecx, [esi+0x28]
    W32(c.ecx, c.eax);  // 00565A57 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 00565A59 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 00565A5C mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 00565A5F mov edx, [edx+0x08]
    c.eax = R32(c.esp + 0x30u);  // 00565A62 mov eax, [esp+0x30]
    W32(c.ecx + 0x8u, c.edx);  // 00565A66 mov [ecx+0x08], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00565A69 mov cl, byte ptr [eax]
    c.edx = R32(c.esp + 0x34u);  // 00565A6B mov edx, [esp+0x34]
    W8(c.esi + 0x34u, uint8_t((c.ecx & 0xFF)));  // 00565A6F mov byte ptr [esi+0x34], cl
    Push(c, c.edx);  // 00565A72 push edx
    c.ecx = c.esi + 0x38u;  // 00565A73 lea ecx, [esi+0x38]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00565A76 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x00565A80);  // 00565A7B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 00565A80 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00565A84 mov eax, esi
    c.esi = Pop(c);  // 00565A86 pop esi
    W32(c.fs_base, c.ecx);  // 00565A87 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565A8E add esp, 0x10
    return Ret(c, 0x20);  // 00565A91 ret 0x20
}

// AeThreadFunctor5_ent_arrent_hash_vec_vec_Invoke (00565AA0): calls PtrVector_Assign_PROLOGUE_45C270
void AeThreadFunctor5_ent_arrent_hash_vec_vec_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00565AA0 push ecx
    Push(c, c.esi);  // 00565AA1 push esi
    c.esi = c.ecx;  // 00565AA2 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 00565AA4 sub esp, 0x0C
    c.ecx = c.esp;  // 00565AA7 mov ecx, esp
    c.eax = c.esi + 0x28u;  // 00565AA9 lea eax, [esi+0x28]
    c.edx = R32(c.eax);  // 00565AAC mov edx, [eax]
    W32(c.ecx, c.edx);  // 00565AAE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00565AB0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00565AB3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00565AB6 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00565AB9 mov [ecx+0x08], eax
    c.esp = c.esp - 0xCu;  // 00565ABC sub esp, 0x0C
    c.edx = c.esp;  // 00565ABF mov edx, esp
    c.ecx = c.esi + 0x1Cu;  // 00565AC1 lea ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 00565AC4 mov eax, [ecx]
    W32(c.edx, c.eax);  // 00565AC6 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00565AC8 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00565ACB mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 00565ACE mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.ecx);  // 00565AD1 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x18u);  // 00565AD4 mov edx, [esi+0x18]
    Push(c, c.edx);  // 00565AD7 push edx
    c.esp = c.esp - 0xCu;  // 00565AD8 sub esp, 0x0C
    c.ecx = c.esp;  // 00565ADB mov ecx, esp
    c.eax = 0u;  // 00565ADD xor eax, eax
    W32(c.ecx, c.eax);  // 00565ADF mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00565AE1 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00565AE4 mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 00565AE7 lea eax, [esi+0x0C]
    W32(c.esp + 0x2Cu, c.esp);  // 00565AEA mov [esp+0x2C], esp
    Push(c, c.eax);  // 00565AEE push eax
    CallAt(c, 0x0045C270, 0x00565AF4);  // 00565AEF call 0x0045C270
    Push(c, c.ecx);  // 00565AF4 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00565AF5 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00565AF8 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00565AFA mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00565AFE mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00565B03);  // 00565B00 call [esi+0x04]
    c.esp = c.esp + 0x2Cu;  // 00565B03 add esp, 0x2C
    c.esi = Pop(c);  // 00565B06 pop esi
    c.ecx = Pop(c);  // 00565B07 pop ecx
    return Ret(c);  // 00565B08 ret
}

// AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Invoke (00565B50): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270; an SEH frame; no return of its own (runs on or jumps on)
void AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00565B50 push 0xFFFFFFFF
    Push(c, 0x34BF28u);  // 00565B52 push 0x34BF28
    c.eax = R32(c.fs_base);  // 00565B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565B5D push eax
    W32(c.fs_base, c.esp);  // 00565B5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00565B65 sub esp, 0x08
    Push(c, c.esi);  // 00565B68 push esi
    Push(c, c.edi);  // 00565B69 push edi
    c.esi = c.ecx;  // 00565B6A mov esi, ecx
    Push(c, c.ecx);  // 00565B6C push ecx
    c.eax = c.esi + 0x38u;  // 00565B6D lea eax, [esi+0x38]
    c.ecx = c.esp;  // 00565B70 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00565B72 mov [esp+0x0C], esp
    Push(c, c.eax);  // 00565B76 push eax
    CallAt(c, 0x0011D5E0, 0x00565B7C);  // 00565B77 call 0x0011D5E0
    c.ecx = 0u;  // 00565B7C xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x34u)));  // 00565B7E mov cl, byte ptr [esi+0x34]
    c.edx = c.esi + 0x28u;  // 00565B81 lea edx, [esi+0x28]
    c.edi = R32(c.edx);  // 00565B84 mov edi, [edx]
    c.eax = 0u;  // 00565B86 xor eax, eax
    W32(c.esp + 0x1Cu, c.eax);  // 00565B88 mov [esp+0x1C], eax
    Push(c, c.ecx);  // 00565B8C push ecx
    c.esp = c.esp - 0xCu;  // 00565B8D sub esp, 0x0C
    c.ecx = c.esp;  // 00565B90 mov ecx, esp
    W32(c.ecx, c.edi);  // 00565B92 mov [ecx], edi
    c.edi = R32(c.edx + 0x4u);  // 00565B94 mov edi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00565B97 mov edx, [edx+0x08]
    W32(c.ecx + 0x4u, c.edi);  // 00565B9A mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edx);  // 00565B9D mov [ecx+0x08], edx
    c.esp = c.esp - 0xCu;  // 00565BA0 sub esp, 0x0C
    c.edx = c.esp;  // 00565BA3 mov edx, esp
    c.ecx = c.esi + 0x1Cu;  // 00565BA5 lea ecx, [esi+0x1C]
    c.edi = R32(c.ecx);  // 00565BA8 mov edi, [ecx]
    W32(c.edx, c.edi);  // 00565BAA mov [edx], edi
    c.edi = R32(c.ecx + 0x4u);  // 00565BAC mov edi, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00565BAF mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.edi);  // 00565BB2 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ecx);  // 00565BB5 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x18u);  // 00565BB8 mov edx, [esi+0x18]
    Push(c, c.edx);  // 00565BBB push edx
    c.esp = c.esp - 0xCu;  // 00565BBC sub esp, 0x0C
    c.ecx = c.esp;  // 00565BBF mov ecx, esp
    W32(c.ecx, c.eax);  // 00565BC1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00565BC3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00565BC6 mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 00565BC9 lea eax, [esi+0x0C]
    W32(c.esp + 0x3Cu, c.esp);  // 00565BCC mov [esp+0x3C], esp
    Push(c, c.eax);  // 00565BD0 push eax
    CallAt(c, 0x0045C270, 0x00565BD6);  // 00565BD1 call 0x0045C270
    Push(c, c.ecx);  // 00565BD6 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00565BD7 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00565BDA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00565BDC mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00565BE0 mov [eax], ecx
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00565BE2 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00565BED);  // 00565BEA call [esi+0x04]
    c.ecx = R32(c.esp + 0x44u);  // 00565BED mov ecx, [esp+0x44]
    c.esp = c.esp + 0x34u;  // 00565BF1 add esp, 0x34
    c.edi = Pop(c);  // 00565BF4 pop edi
    W32(c.fs_base, c.ecx);  // 00565BF5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00565BFC pop esi
    c.esp = c.esp + 0x14u;  // 00565BFD add esp, 0x14
    return Jump(c, 0x00565C00);  // 00565BFD runs on into 00565C00
}

// Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE (00565C10): calls AeThreadFunctor5_ent_arrent_hash_vec_vec_KASSRINE_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565C10 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565C12 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565C1D push eax
    W32(c.fs_base, c.esp);  // 00565C1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565C25 push ecx
    Push(c, 0x34u);  // 00565C26 push 0x34
    CallAt(c, R32(0x922928u), 0x00565C2E);  // 00565C28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00565C2E add esp, 0x04
    W32(c.esp, c.eax);  // 00565C31 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565C36 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00565C3E jz 0x00565C67
        c.ecx = R32(c.esp + 0x38u);  // 00565C40 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 00565C44 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00565C48 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 00565C49 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 00565C4D push edx
        c.edx = R32(c.esp + 0x34u);  // 00565C4E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 00565C52 push ecx
        Push(c, c.edx);  // 00565C53 push edx
        c.edx = R32(c.esp + 0x34u);  // 00565C54 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 00565C58 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00565C5C push ecx
        Push(c, c.edx);  // 00565C5D push edx
        c.ecx = c.eax;  // 00565C5E mov ecx, eax
        CallAt(c, 0x005658D0, 0x00565C65);  // 00565C60 call 0x005658D0
        goto loc_00565C69;  // 00565C65 jmp 0x00565C69
    }
    c.eax = 0u;  // 00565C67 xor eax, eax
loc_00565C69:
    c.ecx = R32(c.esp + 0x14u);  // 00565C69 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00565C6D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00565C71 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00565C72 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00565C76 push eax
    c.eax = R32(c.esp + 0x28u);  // 00565C77 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00565C7B push edx
    c.edx = R32(c.esp + 0x24u);  // 00565C7C mov edx, [esp+0x24]
    Push(c, c.eax);  // 00565C80 push eax
    Push(c, c.ecx);  // 00565C81 push ecx
    Push(c, c.edx);  // 00565C82 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00565C83 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00565C91);  // 00565C8B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565C91 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00565C95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00565C9C add esp, 0x28
    return Ret(c);  // 00565C9F ret
}

// Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE (00565D30): calls AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565D30 push 0xFFFFFFFF
    Push(c, 0x34BF4Bu);  // 00565D32 push 0x34BF4B
    c.eax = R32(c.fs_base);  // 00565D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565D3D push eax
    W32(c.fs_base, c.esp);  // 00565D3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565D45 push ecx
    Push(c, 0x3Cu);  // 00565D46 push 0x3C
    CallAt(c, R32(0x922928u), 0x00565D4E);  // 00565D48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00565D4E add esp, 0x04
    W32(c.esp, c.eax);  // 00565D51 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00565D56 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00565D5E jz 0x00565D91
        c.ecx = R32(c.esp + 0x40u);  // 00565D60 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 00565D64 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00565D68 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00565D69 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00565D6D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00565D6E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00565D72 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 00565D73 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00565D77 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00565D78 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 00565D7C push ecx
        Push(c, c.edx);  // 00565D7D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 00565D7E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00565D82 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00565D86 push ecx
        Push(c, c.edx);  // 00565D87 push edx
        c.ecx = c.eax;  // 00565D88 mov ecx, eax
        CallAt(c, 0x005659E0, 0x00565D8F);  // 00565D8A call 0x005659E0
        goto loc_00565D93;  // 00565D8F jmp 0x00565D93
    }
    c.eax = 0u;  // 00565D91 xor eax, eax
loc_00565D93:
    c.ecx = R32(c.esp + 0x14u);  // 00565D93 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00565D97 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 00565D9B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00565D9C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 00565DA0 push eax
    c.eax = R32(c.esp + 0x28u);  // 00565DA1 mov eax, [esp+0x28]
    Push(c, c.edx);  // 00565DA5 push edx
    c.edx = R32(c.esp + 0x24u);  // 00565DA6 mov edx, [esp+0x24]
    Push(c, c.eax);  // 00565DAA push eax
    Push(c, c.ecx);  // 00565DAB push ecx
    Push(c, c.edx);  // 00565DAC push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00565DAD mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00565DBB);  // 00565DB5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00565DBB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00565DBF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00565DC6 add esp, 0x28
    return Ret(c);  // 00565DC9 ret
}

// AeThreadFunctor_KASSRINE_DeletingDtor_3 (00565DD0): calls AeThreadFunctor_KASSRINE_Dtor_6; the script interface's 0x92292C; no return of its own (runs on or jumps on)
void AeThreadFunctor_KASSRINE_DeletingDtor_3(X86Context& c) {
    Push(c, c.esi);  // 00565DD0 push esi
    c.esi = c.ecx;  // 00565DD1 mov esi, ecx
    CallAt(c, 0x00565DF0, 0x00565DD8);  // 00565DD3 call 0x00565DF0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00565DDD jz 0x00565DE9
        Push(c, c.esi);  // 00565DDF push esi
        CallAt(c, R32(0x92292Cu), 0x00565DE6);  // 00565DE0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 00565DE6 add esp, 0x04
    }
    c.eax = c.esi;  // 00565DE9 mov eax, esi
    return Jump(c, 0x00565DEB);  // 00565DE9 runs on into 00565DEB
}

// AeThreadFunctor_KASSRINE_DeletingDtor_3_Free (00565DEB): a piece of AeThreadFunctor_KASSRINE_DeletingDtor_3 (+0x1B); ret 0x4
void AeThreadFunctor_KASSRINE_DeletingDtor_3_Free(X86Context& c) {
    c.esi = Pop(c);  // 00565DEB pop esi
    return Ret(c, 0x4);  // 00565DEC ret 0x04
}

// AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Dtor (00565E60): calls ScriptString_Release, Scr_Free; an SEH frame
void AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00565E60 push 0xFFFFFFFF
    Push(c, 0x34BF13u);  // 00565E62 push 0x34BF13
    c.eax = R32(c.fs_base);  // 00565E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00565E6D push eax
    W32(c.fs_base, c.esp);  // 00565E6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00565E75 push ecx
    Push(c, c.esi);  // 00565E76 push esi
    c.esi = c.ecx;  // 00565E77 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00565E79 mov [esp+0x04], esi
    c.ecx = c.esi + 0x38u;  // 00565E7D lea ecx, [esi+0x38]
    W32(c.esp + 0x10u, 0x1u);  // 00565E80 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x00565E8D);  // 00565E88 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 00565E8D mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00565E92 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00565E97 jz 0x00565EA2
        Push(c, c.eax);  // 00565E99 push eax
        CallAt(c, 0x002F5E10, 0x00565E9F);  // 00565E9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00565E9F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00565EA2 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00565EA6 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00565EAC pop esi
    W32(c.fs_base, c.ecx);  // 00565EAD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00565EB4 add esp, 0x10
    return Ret(c);  // 00565EB7 ret
}

// BroLvl_kasserine_Level_Ctor (00566C80): the kasserine level object built (util_wad_Level_Ctor_PROLOGUE); calls util_wad_Level_Ctor_PROLOGUE
void BroLvl_kasserine_Level_Ctor(X86Context& c) {
    Push(c, c.esi);  // 00566C80 push esi
    c.esi = c.ecx;  // 00566C81 mov esi, ecx
    CallAt(c, 0x00465BD0, 0x00566C88);  // 00566C83 call 0x00465BD0
    W32(c.esi, 0x804CFCu);  // 00566C88 mov dword ptr [esi], 0x804CFC
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00566C8E mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x83Du, uint8_t((c.eax & 0xFF)));  // 00566C93 mov byte ptr [esi+0x83D], al
    c.ecx = R32(0x922EC0u);  // 00566C99 mov ecx, [0x00922EC0]
    W32(c.esi + 0x840u, c.ecx);  // 00566C9F mov [esi+0x840], ecx
    c.edx = R32(0x922EC0u);  // 00566CA5 mov edx, [0x00922EC0]
    W32(c.esi + 0x844u, c.edx);  // 00566CAB mov [esi+0x844], edx
    c.eax = 0u;  // 00566CB1 xor eax, eax
    W32(c.esi + 0x848u, c.eax);  // 00566CB3 mov [esi+0x848], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566CB9 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Cu, uint8_t((c.ecx & 0xFF)));  // 00566CBF mov byte ptr [esi+0x84C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566CC5 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Du, uint8_t((c.edx & 0xFF)));  // 00566CCB mov byte ptr [esi+0x84D], dl
    c.ecx = R32(0x922EC0u);  // 00566CD1 mov ecx, [0x00922EC0]
    W32(c.esi + 0x850u, c.ecx);  // 00566CD7 mov [esi+0x850], ecx
    c.edx = R32(0x922EC0u);  // 00566CDD mov edx, [0x00922EC0]
    W32(c.esi + 0x858u, c.edx);  // 00566CE3 mov [esi+0x858], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566CE9 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x85Cu, uint8_t((c.ecx & 0xFF)));  // 00566CEF mov byte ptr [esi+0x85C], cl
    W32(c.esi + 0x860u, c.eax);  // 00566CF5 mov [esi+0x860], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566CFB mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x864u, uint8_t((c.edx & 0xFF)));  // 00566D01 mov byte ptr [esi+0x864], dl
    c.ecx = R32(0x922EB4u);  // 00566D07 mov ecx, [0x00922EB4]
    W32(c.esi + 0x868u, c.ecx);  // 00566D0D mov [esi+0x868], ecx
    W32(c.esi + 0x86Cu, c.eax);  // 00566D13 mov [esi+0x86C], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566D19 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x870u, uint8_t((c.edx & 0xFF)));  // 00566D1F mov byte ptr [esi+0x870], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566D25 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x871u, uint8_t((c.ecx & 0xFF)));  // 00566D2B mov byte ptr [esi+0x871], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566D31 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x872u, uint8_t((c.edx & 0xFF)));  // 00566D37 mov byte ptr [esi+0x872], dl
    c.ecx = R32(0x922EC0u);  // 00566D3D mov ecx, [0x00922EC0]
    W32(c.esi + 0x874u, c.ecx);  // 00566D43 mov [esi+0x874], ecx
    c.edx = R32(0x922EC0u);  // 00566D49 mov edx, [0x00922EC0]
    W32(c.esi + 0x878u, c.edx);  // 00566D4F mov [esi+0x878], edx
    c.ecx = R32(0x922EC0u);  // 00566D55 mov ecx, [0x00922EC0]
    W32(c.esi + 0x87Cu, c.ecx);  // 00566D5B mov [esi+0x87C], ecx
    W32(c.esi + 0x880u, c.eax);  // 00566D61 mov [esi+0x880], eax
    W32(c.esi + 0x884u, c.eax);  // 00566D67 mov [esi+0x884], eax
    W32(c.esi + 0x888u, c.eax);  // 00566D6D mov [esi+0x888], eax
    W32(c.esi + 0x88Cu, c.eax);  // 00566D73 mov [esi+0x88C], eax
    W32(c.esi + 0x890u, c.eax);  // 00566D79 mov [esi+0x890], eax
    W32(c.esi + 0x894u, c.eax);  // 00566D7F mov [esi+0x894], eax
    W32(c.esi + 0x898u, c.eax);  // 00566D85 mov [esi+0x898], eax
    c.edx = R32(0x922EC0u);  // 00566D8B mov edx, [0x00922EC0]
    W32(c.esi + 0x89Cu, c.edx);  // 00566D91 mov [esi+0x89C], edx
    c.ecx = R32(0x922EC0u);  // 00566D97 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8A0u, c.ecx);  // 00566D9D mov [esi+0x8A0], ecx
    c.edx = R32(0x922EC0u);  // 00566DA3 mov edx, [0x00922EC0]
    W32(c.esi + 0x8A4u, c.edx);  // 00566DA9 mov [esi+0x8A4], edx
    W32(c.esi + 0x8ACu, c.eax);  // 00566DAF mov [esi+0x8AC], eax
    W32(c.esi + 0x8B0u, c.eax);  // 00566DB5 mov [esi+0x8B0], eax
    W32(c.esi + 0x8B4u, c.eax);  // 00566DBB mov [esi+0x8B4], eax
    W32(c.esi + 0x8B8u, c.eax);  // 00566DC1 mov [esi+0x8B8], eax
    W32(c.esi + 0x8BCu, c.eax);  // 00566DC7 mov [esi+0x8BC], eax
    c.ecx = R32(0x922EC0u);  // 00566DCD mov ecx, [0x00922EC0]
    W32(c.esi + 0x8C0u, c.ecx);  // 00566DD3 mov [esi+0x8C0], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566DD9 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C4u, uint8_t((c.edx & 0xFF)));  // 00566DDF mov byte ptr [esi+0x8C4], dl
    W32(c.esi + 0x8C8u, c.eax);  // 00566DE5 mov [esi+0x8C8], eax
    W32(c.esi + 0x8CCu, c.eax);  // 00566DEB mov [esi+0x8CC], eax
    W32(c.esi + 0x8D0u, c.eax);  // 00566DF1 mov [esi+0x8D0], eax
    W32(c.esi + 0x8D4u, c.eax);  // 00566DF7 mov [esi+0x8D4], eax
    W32(c.esi + 0x8D8u, c.eax);  // 00566DFD mov [esi+0x8D8], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566E03 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8DCu, uint8_t((c.ecx & 0xFF)));  // 00566E09 mov byte ptr [esi+0x8DC], cl
    W32(c.esi + 0x8E0u, c.eax);  // 00566E0F mov [esi+0x8E0], eax
    c.edx = R32(0x922EB4u);  // 00566E15 mov edx, [0x00922EB4]
    W32(c.esi + 0x8E4u, c.edx);  // 00566E1B mov [esi+0x8E4], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566E21 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8E8u, uint8_t((c.ecx & 0xFF)));  // 00566E27 mov byte ptr [esi+0x8E8], cl
    W32(c.esi + 0x8ECu, c.eax);  // 00566E2D mov [esi+0x8EC], eax
    c.edx = R32(0x922EC0u);  // 00566E33 mov edx, [0x00922EC0]
    W32(c.esi + 0x8F0u, c.edx);  // 00566E39 mov [esi+0x8F0], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566E3F mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F4u, uint8_t((c.ecx & 0xFF)));  // 00566E45 mov byte ptr [esi+0x8F4], cl
    c.edx = R32(0x922EC0u);  // 00566E4B mov edx, [0x00922EC0]
    W32(c.esi + 0x8F8u, c.edx);  // 00566E51 mov [esi+0x8F8], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566E57 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8FCu, uint8_t((c.ecx & 0xFF)));  // 00566E5D mov byte ptr [esi+0x8FC], cl
    W32(c.esi + 0x904u, c.eax);  // 00566E63 mov [esi+0x904], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566E69 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x908u, uint8_t((c.edx & 0xFF)));  // 00566E6F mov byte ptr [esi+0x908], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566E75 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x910u, uint8_t((c.ecx & 0xFF)));  // 00566E7B mov byte ptr [esi+0x910], cl
    c.edx = R32(0x922EB4u);  // 00566E81 mov edx, [0x00922EB4]
    W32(c.esi + 0x914u, c.edx);  // 00566E87 mov [esi+0x914], edx
    W32(c.esi + 0x918u, c.eax);  // 00566E8D mov [esi+0x918], eax
    c.ecx = R32(0x922EC0u);  // 00566E93 mov ecx, [0x00922EC0]
    W32(c.esi + 0x91Cu, c.ecx);  // 00566E99 mov [esi+0x91C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566E9F mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x920u, uint8_t((c.edx & 0xFF)));  // 00566EA5 mov byte ptr [esi+0x920], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566EAB mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x921u, uint8_t((c.ecx & 0xFF)));  // 00566EB1 mov byte ptr [esi+0x921], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566EB7 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x922u, uint8_t((c.edx & 0xFF)));  // 00566EBD mov byte ptr [esi+0x922], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566EC3 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x923u, uint8_t((c.ecx & 0xFF)));  // 00566EC9 mov byte ptr [esi+0x923], cl
    W32(c.esi + 0x924u, c.eax);  // 00566ECF mov [esi+0x924], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566ED5 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x928u, uint8_t((c.edx & 0xFF)));  // 00566EDB mov byte ptr [esi+0x928], dl
    c.ecx = R32(0x922EC0u);  // 00566EE1 mov ecx, [0x00922EC0]
    W32(c.esi + 0x92Cu, c.ecx);  // 00566EE7 mov [esi+0x92C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566EED mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x930u, uint8_t((c.edx & 0xFF)));  // 00566EF3 mov byte ptr [esi+0x930], dl
    W32(c.esi + 0x934u, c.eax);  // 00566EF9 mov [esi+0x934], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566EFF mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x938u, uint8_t((c.ecx & 0xFF)));  // 00566F05 mov byte ptr [esi+0x938], cl
    c.edx = R32(0x922EC0u);  // 00566F0B mov edx, [0x00922EC0]
    W32(c.esi + 0x93Cu, c.edx);  // 00566F11 mov [esi+0x93C], edx
    c.ecx = R32(0x922EC0u);  // 00566F17 mov ecx, [0x00922EC0]
    W32(c.esi + 0x940u, c.ecx);  // 00566F1D mov [esi+0x940], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566F23 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x944u, uint8_t((c.edx & 0xFF)));  // 00566F29 mov byte ptr [esi+0x944], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566F2F mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x945u, uint8_t((c.ecx & 0xFF)));  // 00566F35 mov byte ptr [esi+0x945], cl
    c.edx = R32(0x922EC0u);  // 00566F3B mov edx, [0x00922EC0]
    W32(c.esi + 0x948u, c.edx);  // 00566F41 mov [esi+0x948], edx
    c.ecx = R32(0x922EC0u);  // 00566F47 mov ecx, [0x00922EC0]
    W32(c.esi + 0x950u, c.ecx);  // 00566F4D mov [esi+0x950], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566F53 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x954u, uint8_t((c.edx & 0xFF)));  // 00566F59 mov byte ptr [esi+0x954], dl
    c.ecx = R32(0x922EC0u);  // 00566F5F mov ecx, [0x00922EC0]
    W32(c.esi + 0x958u, c.ecx);  // 00566F65 mov [esi+0x958], ecx
    c.edx = R32(0x922EC0u);  // 00566F6B mov edx, [0x00922EC0]
    W32(c.esi + 0x95Cu, c.edx);  // 00566F71 mov [esi+0x95C], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566F77 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x960u, uint8_t((c.ecx & 0xFF)));  // 00566F7D mov byte ptr [esi+0x960], cl
    c.edx = R32(0x922EC0u);  // 00566F83 mov edx, [0x00922EC0]
    W32(c.esi + 0x964u, c.edx);  // 00566F89 mov [esi+0x964], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566F8F mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Cu, uint8_t((c.ecx & 0xFF)));  // 00566F95 mov byte ptr [esi+0x96C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566F9B mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Du, uint8_t((c.edx & 0xFF)));  // 00566FA1 mov byte ptr [esi+0x96D], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566FA7 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Eu, uint8_t((c.ecx & 0xFF)));  // 00566FAD mov byte ptr [esi+0x96E], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566FB3 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Fu, uint8_t((c.edx & 0xFF)));  // 00566FB9 mov byte ptr [esi+0x96F], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566FBF mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x970u, uint8_t((c.ecx & 0xFF)));  // 00566FC5 mov byte ptr [esi+0x970], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00566FCB mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x978u, uint8_t((c.edx & 0xFF)));  // 00566FD1 mov byte ptr [esi+0x978], dl
    W32(c.esi + 0x97Cu, c.eax);  // 00566FD7 mov [esi+0x97C], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00566FDD mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x980u, uint8_t((c.ecx & 0xFF)));  // 00566FE3 mov byte ptr [esi+0x980], cl
    c.edx = R32(0x922EC0u);  // 00566FE9 mov edx, [0x00922EC0]
    W32(c.esi + 0x984u, c.edx);  // 00566FEF mov [esi+0x984], edx
    c.ecx = R32(0x922EC0u);  // 00566FF5 mov ecx, [0x00922EC0]
    W32(c.esi + 0x988u, c.ecx);  // 00566FFB mov [esi+0x988], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00567001 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x98Cu, uint8_t((c.edx & 0xFF)));  // 00567007 mov byte ptr [esi+0x98C], dl
    W32(c.esi + 0x990u, c.eax);  // 0056700D mov [esi+0x990], eax
    W32(c.esi + 0x994u, c.eax);  // 00567013 mov [esi+0x994], eax
    c.ecx = R32(0x922EC0u);  // 00567019 mov ecx, [0x00922EC0]
    W32(c.esi + 0x998u, c.ecx);  // 0056701F mov [esi+0x998], ecx
    W32(c.esi + 0x99Cu, c.eax);  // 00567025 mov [esi+0x99C], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0056702B mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A4u, uint8_t((c.edx & 0xFF)));  // 00567031 mov byte ptr [esi+0x9A4], dl
    c.eax = c.esi;  // 00567037 mov eax, esi
    c.esi = Pop(c);  // 00567039 pop esi
    return Ret(c);  // 0056703A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531590) { decomp::BroLvl_kasserine_AnimSetNames(ctx); }
DECOMP_FUNC(00531690) { decomp::BroLvl_kasserine_CheckpointHash(ctx); }
DECOMP_FUNC(005317C0) { decomp::BroLvl_kasserine_SkiptoNumber(ctx); }
DECOMP_FUNC(00531A30) { decomp::BroLvl_kasserine_SkiptoNumber_PartA(ctx); }
DECOMP_FUNC(00531A50) { decomp::BroLvl_kasserine_SkiptoNumber_PartB(ctx); }
DECOMP_FUNC(00532010) { decomp::BroLvl_kasserine_DustFogOrigin(ctx); }
DECOMP_FUNC(00532440) { decomp::BroLvl_kasserine_NameNull(ctx); }
DECOMP_FUNC(00532520) { decomp::BroLvl_kasserine_SpawnDroneModel(ctx); }
DECOMP_FUNC(00533740) { decomp::Bro_kasserine__switch_bg_track(ctx); }
DECOMP_FUNC(00535C50) { decomp::BroLvl_kasserine_FriendlyChainNode(ctx); }
DECOMP_FUNC(00536C30) { decomp::BroLvl_kasserine_Call9228C8AtPos(ctx); }
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_kasserine_AnimHandles_kasserine_drones (00536CA0): (key in ecx, out* in eax, value in edx) the kasserine_drones anim handle table
static void LevelScript_kasserine_AnimHandles_kasserine_drones(X86Context& c) {
    if (c.eax <= 0x80A8D7E4u) {  // 00536CA5 jnbe 0x00536E17
        if (c.eax != 0x80A8D7E4u) {  // 00536CAB jz 0x00536DFC
            if (c.eax <= 0x189124F2u) {  // 00536CB6 jnbe 0x00536D6C
                if (c.eax != 0x189124F2u) {  // 00536CBC jz 0x00536D52
                    if (c.eax <= 0x154F2EB1u) {  // 00536CC7 jnbe 0x00536D2C
                        if (c.eax != 0x154F2EB1u) {  // 00536CC9 jz 0x00536D12
                            if (c.eax != 0x38B194u) {  // 00536CD0 jz 0x00536CF7
                                if (c.eax != 0xD360D04u) goto loc_00536EE3;  // 00536CD7 jnz 0x00536EE3
                                if (c.ecx != 0) {  // 00536CDF jz 0x00536CEE
                                    c.eax = R32(0x8C8D54u);  // 00536CE1 mov eax, [0x008C8D54]
                                    W32(c.ecx, c.eax);  // 00536CE6 mov [ecx], eax
                                    c.eax = R32(0x8C8D54u);  // 00536CE8 mov eax, [0x008C8D54]
                                    return Ret(c);  // 00536CED ret
                                }
                                W32(0x8C8D54u, c.edx);  // 00536CEE mov [0x008C8D54], edx
                                c.eax = c.edx;  // 00536CF4 mov eax, edx
                                return Ret(c);  // 00536CF6 ret
                            }
                            if (c.ecx != 0) {  // 00536CF9 jz 0x00536D09
                                c.edx = R32(0x8C8DFCu);  // 00536CFB mov edx, [0x008C8DFC]
                                W32(c.ecx, c.edx);  // 00536D01 mov [ecx], edx
                                c.eax = R32(0x8C8DFCu);  // 00536D03 mov eax, [0x008C8DFC]
                                return Ret(c);  // 00536D08 ret
                            }
                            W32(0x8C8DFCu, c.edx);  // 00536D09 mov [0x008C8DFC], edx
                            c.eax = c.edx;  // 00536D0F mov eax, edx
                            return Ret(c);  // 00536D11 ret
                        }
                        if (c.ecx != 0) {  // 00536D14 jz 0x00536D23
                            c.eax = R32(0x8C8DB4u);  // 00536D16 mov eax, [0x008C8DB4]
                            W32(c.ecx, c.eax);  // 00536D1B mov [ecx], eax
                            c.eax = R32(0x8C8DB4u);  // 00536D1D mov eax, [0x008C8DB4]
                            return Ret(c);  // 00536D22 ret
                        }
                        W32(0x8C8DB4u, c.edx);  // 00536D23 mov [0x008C8DB4], edx
                        c.eax = c.edx;  // 00536D29 mov eax, edx
                        return Ret(c);  // 00536D2B ret
                    }
                    if (c.eax != 0x154F2EB2u) goto loc_00536EE3;  // 00536D31 jnz 0x00536EE3
                    if (c.ecx != 0) {  // 00536D39 jz 0x00536D49
                        c.edx = R32(0x8C8DC0u);  // 00536D3B mov edx, [0x008C8DC0]
                        W32(c.ecx, c.edx);  // 00536D41 mov [ecx], edx
                        c.eax = R32(0x8C8DC0u);  // 00536D43 mov eax, [0x008C8DC0]
                        return Ret(c);  // 00536D48 ret
                    }
                    W32(0x8C8DC0u, c.edx);  // 00536D49 mov [0x008C8DC0], edx
                    c.eax = c.edx;  // 00536D4F mov eax, edx
                    return Ret(c);  // 00536D51 ret
                }
                if (c.ecx != 0) {  // 00536D54 jz 0x00536D63
                    c.eax = R32(0x8C8DE4u);  // 00536D56 mov eax, [0x008C8DE4]
                    W32(c.ecx, c.eax);  // 00536D5B mov [ecx], eax
                    c.eax = R32(0x8C8DE4u);  // 00536D5D mov eax, [0x008C8DE4]
                    return Ret(c);  // 00536D62 ret
                }
                W32(0x8C8DE4u, c.edx);  // 00536D63 mov [0x008C8DE4], edx
                c.eax = c.edx;  // 00536D69 mov eax, edx
                return Ret(c);  // 00536D6B ret
            }
            if (c.eax <= 0x6E82942Fu) {  // 00536D71 jnbe 0x00536DD7
                if (c.eax != 0x6E82942Fu) {  // 00536D73 jz 0x00536DBC
                    if (c.eax != 0x314DB5C1u) {  // 00536D7A jz 0x00536DA2
                        if (c.eax != 0x55D696E2u) goto loc_00536EE3;  // 00536D81 jnz 0x00536EE3
                        if (c.ecx != 0) {  // 00536D89 jz 0x00536D99
                            c.edx = R32(0x8C8D3Cu);  // 00536D8B mov edx, [0x008C8D3C]
                            W32(c.ecx, c.edx);  // 00536D91 mov [ecx], edx
                            c.eax = R32(0x8C8D3Cu);  // 00536D93 mov eax, [0x008C8D3C]
                            return Ret(c);  // 00536D98 ret
                        }
                        W32(0x8C8D3Cu, c.edx);  // 00536D99 mov [0x008C8D3C], edx
                        c.eax = c.edx;  // 00536D9F mov eax, edx
                        return Ret(c);  // 00536DA1 ret
                    }
                    if (c.ecx != 0) {  // 00536DA4 jz 0x00536DB3
                        c.eax = R32(0x8C8D90u);  // 00536DA6 mov eax, [0x008C8D90]
                        W32(c.ecx, c.eax);  // 00536DAB mov [ecx], eax
                        c.eax = R32(0x8C8D90u);  // 00536DAD mov eax, [0x008C8D90]
                        return Ret(c);  // 00536DB2 ret
                    }
                    W32(0x8C8D90u, c.edx);  // 00536DB3 mov [0x008C8D90], edx
                    c.eax = c.edx;  // 00536DB9 mov eax, edx
                    return Ret(c);  // 00536DBB ret
                }
                if (c.ecx != 0) {  // 00536DBE jz 0x00536DCE
                    c.edx = R32(0x8C8D48u);  // 00536DC0 mov edx, [0x008C8D48]
                    W32(c.ecx, c.edx);  // 00536DC6 mov [ecx], edx
                    c.eax = R32(0x8C8D48u);  // 00536DC8 mov eax, [0x008C8D48]
                    return Ret(c);  // 00536DCD ret
                }
                W32(0x8C8D48u, c.edx);  // 00536DCE mov [0x008C8D48], edx
                c.eax = c.edx;  // 00536DD4 mov eax, edx
                return Ret(c);  // 00536DD6 ret
            }
            if (c.eax != 0x7DE0D586u) goto loc_00536EE3;  // 00536DDC jnz 0x00536EE3
            if (c.ecx != 0) {  // 00536DE4 jz 0x00536DF3
                c.eax = R32(0x8C8DF0u);  // 00536DE6 mov eax, [0x008C8DF0]
                W32(c.ecx, c.eax);  // 00536DEB mov [ecx], eax
                c.eax = R32(0x8C8DF0u);  // 00536DED mov eax, [0x008C8DF0]
                return Ret(c);  // 00536DF2 ret
            }
            W32(0x8C8DF0u, c.edx);  // 00536DF3 mov [0x008C8DF0], edx
            c.eax = c.edx;  // 00536DF9 mov eax, edx
            return Ret(c);  // 00536DFB ret
        }
        if (c.ecx != 0) {  // 00536DFE jz 0x00536E0E
            c.edx = R32(0x8C8DA8u);  // 00536E00 mov edx, [0x008C8DA8]
            W32(c.ecx, c.edx);  // 00536E06 mov [ecx], edx
            c.eax = R32(0x8C8DA8u);  // 00536E08 mov eax, [0x008C8DA8]
            return Ret(c);  // 00536E0D ret
        }
        W32(0x8C8DA8u, c.edx);  // 00536E0E mov [0x008C8DA8], edx
        c.eax = c.edx;  // 00536E14 mov eax, edx
        return Ret(c);  // 00536E16 ret
    }
    if (c.eax <= 0xA251A028u) {  // 00536E1C jnbe 0x00536ECE
        if (c.eax != 0xA251A028u) {  // 00536E22 jz 0x00536EB4
            if (c.eax <= 0x9191DA3Au) {  // 00536E2D jnbe 0x00536E92
                if (c.eax != 0x9191DA3Au) {  // 00536E2F jz 0x00536E78
                    if (c.eax != 0x88F4655Fu) {  // 00536E36 jz 0x00536E5D
                        if (c.eax != 0x8D360D04u) goto loc_00536EE3;  // 00536E3D jnz 0x00536EE3
                        if (c.ecx != 0) {  // 00536E45 jz 0x00536E54
                            c.eax = R32(0x8C8D78u);  // 00536E47 mov eax, [0x008C8D78]
                            W32(c.ecx, c.eax);  // 00536E4C mov [ecx], eax
                            c.eax = R32(0x8C8D78u);  // 00536E4E mov eax, [0x008C8D78]
                            return Ret(c);  // 00536E53 ret
                        }
                        W32(0x8C8D78u, c.edx);  // 00536E54 mov [0x008C8D78], edx
                        c.eax = c.edx;  // 00536E5A mov eax, edx
                        return Ret(c);  // 00536E5C ret
                    }
                    if (c.ecx != 0) {  // 00536E5F jz 0x00536E6F
                        c.edx = R32(0x8C8D30u);  // 00536E61 mov edx, [0x008C8D30]
                        W32(c.ecx, c.edx);  // 00536E67 mov [ecx], edx
                        c.eax = R32(0x8C8D30u);  // 00536E69 mov eax, [0x008C8D30]
                        return Ret(c);  // 00536E6E ret
                    }
                    W32(0x8C8D30u, c.edx);  // 00536E6F mov [0x008C8D30], edx
                    c.eax = c.edx;  // 00536E75 mov eax, edx
                    return Ret(c);  // 00536E77 ret
                }
                if (c.ecx != 0) {  // 00536E7A jz 0x00536E89
                    c.eax = R32(0x8C8D6Cu);  // 00536E7C mov eax, [0x008C8D6C]
                    W32(c.ecx, c.eax);  // 00536E81 mov [ecx], eax
                    c.eax = R32(0x8C8D6Cu);  // 00536E83 mov eax, [0x008C8D6C]
                    return Ret(c);  // 00536E88 ret
                }
                W32(0x8C8D6Cu, c.edx);  // 00536E89 mov [0x008C8D6C], edx
                c.eax = c.edx;  // 00536E8F mov eax, edx
                return Ret(c);  // 00536E91 ret
            }
            if (c.eax != 0xA251A010u) goto loc_00536EE3;  // 00536E97 jnz 0x00536EE3
            if (c.ecx != 0) {  // 00536E9B jz 0x00536EAB
                c.edx = R32(0x8C8D9Cu);  // 00536E9D mov edx, [0x008C8D9C]
                W32(c.ecx, c.edx);  // 00536EA3 mov [ecx], edx
                c.eax = R32(0x8C8D9Cu);  // 00536EA5 mov eax, [0x008C8D9C]
                return Ret(c);  // 00536EAA ret
            }
            W32(0x8C8D9Cu, c.edx);  // 00536EAB mov [0x008C8D9C], edx
            c.eax = c.edx;  // 00536EB1 mov eax, edx
            return Ret(c);  // 00536EB3 ret
        }
        if (c.ecx != 0) {  // 00536EB6 jz 0x00536EC5
            c.eax = R32(0x8C8D84u);  // 00536EB8 mov eax, [0x008C8D84]
            W32(c.ecx, c.eax);  // 00536EBD mov [ecx], eax
            c.eax = R32(0x8C8D84u);  // 00536EBF mov eax, [0x008C8D84]
            return Ret(c);  // 00536EC4 ret
        }
        W32(0x8C8D84u, c.edx);  // 00536EC5 mov [0x008C8D84], edx
        c.eax = c.edx;  // 00536ECB mov eax, edx
        return Ret(c);  // 00536ECD ret
    }
    if (c.eax == 0xA251A038u) goto loc_00536F1B;  // 00536ED3 jz 0x00536F1B
    if (c.eax == 0xF2951618u) goto loc_00536F01;  // 00536EDA jz 0x00536F01
    if (c.eax == 0xF295161Bu) goto loc_00536EE6;  // 00536EE1 jz 0x00536EE6
loc_00536EE3:
    c.eax = 0u;  // 00536EE3 xor eax, eax
    return Ret(c);  // 00536EE5 ret
loc_00536EE6:
    if (c.ecx != 0) {  // 00536EE8 jz 0x00536EF8
        c.edx = R32(0x8C8DCCu);  // 00536EEA mov edx, [0x008C8DCC]
        W32(c.ecx, c.edx);  // 00536EF0 mov [ecx], edx
        c.eax = R32(0x8C8DCCu);  // 00536EF2 mov eax, [0x008C8DCC]
        return Ret(c);  // 00536EF7 ret
    }
    W32(0x8C8DCCu, c.edx);  // 00536EF8 mov [0x008C8DCC], edx
    c.eax = c.edx;  // 00536EFE mov eax, edx
    return Ret(c);  // 00536F00 ret
loc_00536F01:
    if (c.ecx != 0) {  // 00536F03 jz 0x00536F12
        c.eax = R32(0x8C8DD8u);  // 00536F05 mov eax, [0x008C8DD8]
        W32(c.ecx, c.eax);  // 00536F0A mov [ecx], eax
        c.eax = R32(0x8C8DD8u);  // 00536F0C mov eax, [0x008C8DD8]
        return Ret(c);  // 00536F11 ret
    }
    W32(0x8C8DD8u, c.edx);  // 00536F12 mov [0x008C8DD8], edx
    c.eax = c.edx;  // 00536F18 mov eax, edx
    return Ret(c);  // 00536F1A ret
loc_00536F1B:
    if (c.ecx != 0) {  // 00536F1D jz 0x00536F2D
        c.edx = R32(0x8C8D60u);  // 00536F1F mov edx, [0x008C8D60]
        W32(c.ecx, c.edx);  // 00536F25 mov [ecx], edx
        c.eax = R32(0x8C8D60u);  // 00536F27 mov eax, [0x008C8D60]
        return Ret(c);  // 00536F2C ret
    }
    W32(0x8C8D60u, c.edx);  // 00536F2D mov [0x008C8D60], edx
    c.eax = c.edx;  // 00536F33 mov eax, edx
    return Ret(c);  // 00536F35 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00536CA0) { decomp::exact::LevelScript_kasserine_AnimHandles_kasserine_drones(ctx); }
namespace decomp::exact {
// LevelScript_kasserine_AnimHandles_kass_m3a1_driver (00536F40): (key in ecx, out* in eax, value in edx) the kass_m3a1_driver anim handle table
static void LevelScript_kasserine_AnimHandles_kass_m3a1_driver(X86Context& c) {
    if (c.ecx <= 0x7CD31C15u) {  // 00536F46 jnbe 0x00536FD2
        if (c.ecx != 0x7CD31C15u) {  // 00536F4C jz 0x00536FB7
            if (c.ecx != 0x502B16BEu) {  // 00536F54 jz 0x00536F9C
                if (c.ecx != 0x505BD938u) {  // 00536F5C jz 0x00536F81
                    if (c.ecx != 0x51F3EFCDu) goto loc_00536FE2;  // 00536F64 jnz 0x00536FE2
                    if (c.eax != 0) {  // 00536F68 jz 0x00536F78
                        c.ecx = R32(0x8C8E14u);  // 00536F6A mov ecx, [0x008C8E14]
                        W32(c.eax, c.ecx);  // 00536F70 mov [eax], ecx
                        c.eax = R32(0x8C8E14u);  // 00536F72 mov eax, [0x008C8E14]
                        return Ret(c);  // 00536F77 ret
                    }
                    W32(0x8C8E14u, c.edx);  // 00536F78 mov [0x008C8E14], edx
                    c.eax = c.edx;  // 00536F7E mov eax, edx
                    return Ret(c);  // 00536F80 ret
                }
                if (c.eax != 0) {  // 00536F83 jz 0x00536F93
                    c.edx = R32(0x8C8E20u);  // 00536F85 mov edx, [0x008C8E20]
                    W32(c.eax, c.edx);  // 00536F8B mov [eax], edx
                    c.eax = R32(0x8C8E20u);  // 00536F8D mov eax, [0x008C8E20]
                    return Ret(c);  // 00536F92 ret
                }
                W32(0x8C8E20u, c.edx);  // 00536F93 mov [0x008C8E20], edx
                c.eax = c.edx;  // 00536F99 mov eax, edx
                return Ret(c);  // 00536F9B ret
            }
            if (c.eax != 0) {  // 00536F9E jz 0x00536FAE
                c.ecx = R32(0x8C8E2Cu);  // 00536FA0 mov ecx, [0x008C8E2C]
                W32(c.eax, c.ecx);  // 00536FA6 mov [eax], ecx
                c.eax = R32(0x8C8E2Cu);  // 00536FA8 mov eax, [0x008C8E2C]
                return Ret(c);  // 00536FAD ret
            }
            W32(0x8C8E2Cu, c.edx);  // 00536FAE mov [0x008C8E2C], edx
            c.eax = c.edx;  // 00536FB4 mov eax, edx
            return Ret(c);  // 00536FB6 ret
        }
        if (c.eax != 0) {  // 00536FB9 jz 0x00536FC9
            c.edx = R32(0x8C8E08u);  // 00536FBB mov edx, [0x008C8E08]
            W32(c.eax, c.edx);  // 00536FC1 mov [eax], edx
            c.eax = R32(0x8C8E08u);  // 00536FC3 mov eax, [0x008C8E08]
            return Ret(c);  // 00536FC8 ret
        }
        W32(0x8C8E08u, c.edx);  // 00536FC9 mov [0x008C8E08], edx
        c.eax = c.edx;  // 00536FCF mov eax, edx
        return Ret(c);  // 00536FD1 ret
    }
    if (c.ecx == 0x8B5E9AC1u) goto loc_00537000;  // 00536FD8 jz 0x00537000
    if (c.ecx == 0xAC5AF40Eu) goto loc_00536FE5;  // 00536FE0 jz 0x00536FE5
loc_00536FE2:
    c.eax = 0u;  // 00536FE2 xor eax, eax
    return Ret(c);  // 00536FE4 ret
loc_00536FE5:
    if (c.eax != 0) {  // 00536FE7 jz 0x00536FF7
        c.ecx = R32(0x8C8E38u);  // 00536FE9 mov ecx, [0x008C8E38]
        W32(c.eax, c.ecx);  // 00536FEF mov [eax], ecx
        c.eax = R32(0x8C8E38u);  // 00536FF1 mov eax, [0x008C8E38]
        return Ret(c);  // 00536FF6 ret
    }
    W32(0x8C8E38u, c.edx);  // 00536FF7 mov [0x008C8E38], edx
    c.eax = c.edx;  // 00536FFD mov eax, edx
    return Ret(c);  // 00536FFF ret
loc_00537000:
    if (c.eax != 0) {  // 00537002 jz 0x00537012
        c.edx = R32(0x8C8E44u);  // 00537004 mov edx, [0x008C8E44]
        W32(c.eax, c.edx);  // 0053700A mov [eax], edx
        c.eax = R32(0x8C8E44u);  // 0053700C mov eax, [0x008C8E44]
        return Ret(c);  // 00537011 ret
    }
    W32(0x8C8E44u, c.edx);  // 00537012 mov [0x008C8E44], edx
    c.eax = c.edx;  // 00537018 mov eax, edx
    return Ret(c);  // 0053701A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00536F40) { decomp::exact::LevelScript_kasserine_AnimHandles_kass_m3a1_driver(ctx); }
DECOMP_FUNC(00537450) { decomp::LevelScript_kasserine_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(005374F0) { decomp::LevelScript_kasserine_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(00537940) { decomp::BroLvl_kasserine_ObjectivesDone(ctx); }
DECOMP_FUNC(00537BF0) { decomp::BroLvl_kasserine_ObjectiveActive(ctx); }
DECOMP_FUNC(00537D30) { decomp::BroLvl_kasserine_SubObjective(ctx); }
DECOMP_FUNC(0053AF90) { decomp::BroLvl_kasserine_KeyStringCall9224F4(ctx); }
DECOMP_FUNC(0053B080) { decomp::BroLvl_kasserine_FriendlyChainTriggers(ctx); }
DECOMP_FUNC(0053B360) { decomp::BroLvl_kasserine_Loop53B360(ctx); }
DECOMP_FUNC(0053B36D) { decomp::BroLvl_kasserine_Loop53B36D(ctx); }
DECOMP_FUNC(0053B390) { decomp::BroLvl_kasserine_PutGunsInHand(ctx); }
DECOMP_FUNC(0053B860) { decomp::BroLvl_kasserine_StartThreadsLoop(ctx); }
DECOMP_FUNC(005419D0) { decomp::BroLvl_kasserine_DeleteAxis(ctx); }
DECOMP_FUNC(00541A4D) { decomp::BroLvl_kasserine_DeleteAxis_Loop(ctx); }
DECOMP_FUNC(005433E0) { decomp::BroLvl_kasserine_ThreadImportInt(ctx); }
DECOMP_FUNC(00545550) { decomp::BroLvl_kasserine_ArgEntitiesCall922520(ctx); }
DECOMP_FUNC(005469D0) { decomp::BroLvl_kasserine_CallFunctionByHash_Loop(ctx); }
DECOMP_FUNC(00549740) { decomp::BroLvl_kasserine_StartEntThreads(ctx); }
DECOMP_FUNC(00549A60) { decomp::BroLvl_kasserine_Ev07StopSitLoop(ctx); }
DECOMP_FUNC(00549C70) { decomp::BroLvl_kasserine_WoundedProne(ctx); }
DECOMP_FUNC(00549E00) { decomp::BroLvl_kasserine_TankInitField629AFC27(ctx); }
DECOMP_FUNC(0054F67A) { decomp::BroLvl_kasserine_ThreadsKeyFieldLoop(ctx); }
DECOMP_FUNC(00550910) { decomp::BroLvl_kasserine_RegisterKey550910(ctx); }
DECOMP_FUNC(00550FD0) { decomp::BroLvl_kasserine_RegisterKeysAndArrays(ctx); }
DECOMP_FUNC(00551380) { decomp::BroLvl_kasserine_RegisterKey551380(ctx); }
DECOMP_FUNC(005514E0) { decomp::BroLvl_kasserine_ReserveArray5514E0(ctx); }
DECOMP_FUNC(00551550) { decomp::BroLvl_kasserine_ReserveArrayAndKey(ctx); }
DECOMP_FUNC(00551630) { decomp::BroLvl_kasserine_ReserveArray551630(ctx); }
DECOMP_FUNC(00551740) { decomp::BroLvl_kasserine_ReserveArray551740(ctx); }
DECOMP_FUNC(00551A90) { decomp::BroLvl_kasserine_SetupDrones(ctx); }
DECOMP_FUNC(00551CE0) { decomp::BroLvl_kasserine_SetupGmcTruckDriver(ctx); }
DECOMP_FUNC(00554090) { decomp::BroLvl_kasserine_SetupM3A1Driver(ctx); }
DECOMP_FUNC(005540E0) { decomp::BroLvl_kasserine_ClimbIn(ctx); }
DECOMP_FUNC(00555E60) { decomp::BroLvl_kasserine_ThreadImport555E60(ctx); }
DECOMP_FUNC(00558E60) { decomp::BroLvl_kasserine_ThreadImport558E60(ctx); }
DECOMP_FUNC(0055AB50) { decomp::BroLvl_kasserine_ThreadImport55AB50(ctx); }
DECOMP_FUNC(0055AFE0) { decomp::BroLvl_kasserine_ThreadImport55AFE0(ctx); }
DECOMP_FUNC(00560490) { decomp::BroLvl_kasserine_ThreadImport560490(ctx); }
DECOMP_FUNC(00562230) { decomp::BroLvl_kasserine_ThreadImport562230(ctx); }
DECOMP_FUNC(00564810) { decomp::LevelScript_kasserine_Main(ctx); }
DECOMP_FUNC(00564DB0) { decomp::AeThreadFunctor4_ent_i_str_b_Invoke(ctx); }
DECOMP_FUNC(00564EC0) { decomp::AeThreadFunctor4_ent_i_i_str_Invoke(ctx); }
DECOMP_FUNC(00564FA0) { decomp::AeThreadFunctor7_ent_vec_f_str_i_ent_i_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00565040) { decomp::AeThreadFunctor7_ent_vec_f_str_i_ent_i_Invoke(ctx); }
DECOMP_FUNC(005650A0) { decomp::AeThreadFunctor5_ent_i_str_b_ent_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00565120) { decomp::AeThreadFunctor5_ent_i_str_b_ent_Invoke(ctx); }
DECOMP_FUNC(005651D0) { decomp::AeThreadFunctor4_ent_i_str_ent_Invoke(ctx); }
DECOMP_FUNC(00565230) { decomp::AeThreadFunctor3_ent_ent_b_Invoke(ctx); }
DECOMP_FUNC(005658D0) { decomp::AeThreadFunctor5_ent_arrent_hash_vec_vec_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(005659E0) { decomp::AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Ctor(ctx); }
DECOMP_FUNC(00565AA0) { decomp::AeThreadFunctor5_ent_arrent_hash_vec_vec_Invoke(ctx); }
DECOMP_FUNC(00565B50) { decomp::AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Invoke(ctx); }
DECOMP_FUNC(00565C10) { decomp::Scr_StartThread_ent_arrent_hash_vec_vec_KASSRINE(ctx); }
DECOMP_FUNC(00565D30) { decomp::Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE(ctx); }
DECOMP_FUNC(00565DD0) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_3(ctx); }
DECOMP_FUNC(00565DEB) { decomp::AeThreadFunctor_KASSRINE_DeletingDtor_3_Free(ctx); }
DECOMP_FUNC(00565E60) { decomp::AeThreadFunctor7_ent_arrent_hash_vec_vec_b_str_KASSRINE_Dtor(ctx); }
DECOMP_FUNC(00566C80) { decomp::BroLvl_kasserine_Level_Ctor(ctx); }
