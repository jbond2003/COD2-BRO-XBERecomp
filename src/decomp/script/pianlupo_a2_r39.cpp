// script / PIANLUPO mission section, agent 2 round 39: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_EndOn_ScrPathNode_GetAngles_PIA_E08L21_HAW_GetUpThere (00605490): calls the script interface's Scr_EndOn, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E08L21_HAW_GetUpThere"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_ScrPathNode_GetAngles_PIA_E08L21_HAW_GetUpThere(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00605490 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00605496 push 0xFFFFFFFF
    Push(c, 0x3532BAu);  // 00605498 push 0x3532BA
    Push(c, c.eax);  // 0060549D push eax
    c.eax = R32(0x921F04u);  // 0060549E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006054A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 006054AA sub esp, 0x60
    ua = c.eax;
    Push(c, c.ebx);  // 006054AF push ebx
    Push(c, c.ebp);  // 006054B0 push ebp
    Push(c, c.esi);  // 006054B1 push esi
    Push(c, c.edi);  // 006054B2 push edi
    if (ua != 0) {  // 006054B3 jz 0x006054BA
        c.eax = c.eax + 0x4u;  // 006054B5 add eax, 0x04
        goto loc_006054BC;  // 006054B8 jmp 0x006054BC
    }
    c.eax = 0u;  // 006054BA xor eax, eax
loc_006054BC:
    c.eax = R32(c.eax);  // 006054BC mov eax, [eax]
    Push(c, 0xAA9E101Bu);  // 006054BE push 0xAA9E101B
    Push(c, c.eax);  // 006054C3 push eax
    CallAt(c, R32(0x922188u), 0x006054CA);  // 006054C4 call [0x00922188]
    c.eax = R32(0x921F04u);  // 006054CA mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x83Cu);  // 006054CF mov edx, [eax+0x83C]
    c.esi = R32(c.esp + 0x8Cu);  // 006054D5 mov esi, [esp+0x8C]
    c.edi = R32(c.esp + 0x88u);  // 006054DC mov edi, [esp+0x88]
    c.ebx = 0x2u;  // 006054E3 mov ebx, 0x02
    c.edx = c.edx | c.ebx;  // 006054E8 or edx, ebx
    W32(c.eax + 0x83Cu, c.edx);  // 006054EA mov [eax+0x83C], edx
    c.eax = R32(0x921F04u);  // 006054F0 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 006054F5 mov cl, byte ptr [eax+0x83C]
    c.esp = c.esp + 0x8u;  // 006054FB add esp, 0x08
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) == 0) goto loc_00605599;  // 00605500 jz 0x00605599
    c.ebp = 0x54E3B2B6u;  // 00605506 mov ebp, 0x54E3B2B6
    goto loc_00605510;  // 0060550B jmp 0x00605510
loc_00605510:
    c.ecx = c.esp + 0x40u;  // 00605510 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00605514 push esi
    Push(c, c.ecx);  // 00605515 push ecx
    CallAt(c, R32(0x922AC0u), 0x0060551C);  // 00605516 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0060551C mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0060551E mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 00605522 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00605525 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00605529 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0060552C lea eax, [esp+0x54]
    Push(c, c.esi);  // 00605530 push esi
    Push(c, c.eax);  // 00605531 push eax
    W32(c.esp + 0x28u, c.edx);  // 00605532 mov [esp+0x28], edx
    CallAt(c, R32(0x922AB8u), 0x0060553C);  // 00605536 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0060553C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0060553E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605542 mov edx, [eax+0x04]
    c.ecx = R32(0x8C9FC8u);  // 00605545 mov ecx, [0x008C9FC8]
    W32(c.esp + 0x30u, c.edx);  // 0060554B mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0060554F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00605552 push ecx
    c.edx = c.esp + 0x24u;  // 00605553 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00605557 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00605558 mov [esp+0x3C], eax
    c.eax = c.esp + 0x34u;  // 0060555C lea eax, [esp+0x34]
    Push(c, c.eax);  // 00605560 push eax
    Push(c, 0x54E3B2B6u);  // 00605561 push 0x54E3B2B6
    Push(c, c.edi);  // 00605566 push edi
    CallAt(c, R32(0x9224C0u), 0x0060556D);  // 00605567 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060556D add esp, 0x24
    Push(c, c.ebp);  // 00605570 push ebp
    Push(c, c.ecx);  // 00605571 push ecx
    c.eax = c.esp;  // 00605572 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 00605574 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 0060557B mov [eax], edi
    CallAt(c, 0x0011E570, 0x00605582);  // 0060557D call 0x0011E570
    c.ecx = R32(0x921F04u);  // 00605582 mov ecx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x83Cu)));  // 00605588 mov al, byte ptr [ecx+0x83C]
    c.esp = c.esp + 0x8u;  // 0060558E add esp, 0x08
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) != 0) goto loc_00605510;  // 00605593 jnz 0x00605510
loc_00605599:
    Push(c, 0x80E080u);  // 00605599 push 0x80E080
    c.ecx = c.esp + 0x84u;  // 0060559E lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x006055AA);  // 006055A5 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006055AA mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006055B0 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 006055B6 push 0x00
    Push(c, 0x87C3B29Fu);  // 006055B8 push 0x87C3B29F
    c.ecx = c.esp + 0x88u;  // 006055BD lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 006055C4 push ecx
    Push(c, c.eax);  // 006055C5 push eax
    W32(c.esp + 0x88u, 0x0u);  // 006055C6 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x92220Cu), 0x006055D7);  // 006055D1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006055D7 add esp, 0x10
    c.ecx = c.esp + 0x80u;  // 006055DA lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 006055E1 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006055EE);  // 006055E9 call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 006055EE lea edx, [esp+0x4C]
    Push(c, c.esi);  // 006055F2 push esi
    Push(c, c.edx);  // 006055F3 push edx
    CallAt(c, R32(0x922AC0u), 0x006055FA);  // 006055F4 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 006055FA mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006055FC mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00605600 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00605603 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00605607 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0060560A lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0060560E push esi
    Push(c, c.ecx);  // 0060560F push ecx
    W32(c.esp + 0x34u, c.eax);  // 00605610 mov [esp+0x34], eax
    CallAt(c, R32(0x922AB8u), 0x0060561A);  // 00605614 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0060561A mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0060561C mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00605620 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00605623 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00605627 mov edx, [eax+0x08]
    c.eax = R32(0x8C9FBCu);  // 0060562A mov eax, [0x008C9FBC]
    Push(c, c.eax);  // 0060562F push eax
    c.ecx = c.esp + 0x30u;  // 00605630 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00605634 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00605635 mov [esp+0x30], edx
    c.edx = c.esp + 0x28u;  // 00605639 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0060563D push edx
    Push(c, 0x54E3B2B6u);  // 0060563E push 0x54E3B2B6
    Push(c, c.edi);  // 00605643 push edi
    CallAt(c, R32(0x9224C0u), 0x0060564A);  // 00605644 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060564A add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0060564D mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00605652 push eax
    Push(c, c.ecx);  // 00605653 push ecx
    c.eax = c.esp;  // 00605654 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 00605656 mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 0060565D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00605664);  // 0060565F call 0x0011E570
    c.ebx = 0x54E3B2B6u;  // 00605664 mov ebx, 0x54E3B2B6
loc_00605669:
    c.esp = c.esp + 0x8u;  // 00605669 add esp, 0x08
    c.eax = c.esp + 0x58u;  // 0060566C lea eax, [esp+0x58]
    Push(c, c.esi);  // 00605670 push esi
    Push(c, c.eax);  // 00605671 push eax
    CallAt(c, R32(0x922AC0u), 0x00605678);  // 00605672 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00605678 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0060567A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060567E mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00605681 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00605685 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 00605688 lea ecx, [esp+0x6C]
    Push(c, c.esi);  // 0060568C push esi
    Push(c, c.ecx);  // 0060568D push ecx
    W32(c.esp + 0x40u, c.eax);  // 0060568E mov [esp+0x40], eax
    CallAt(c, R32(0x922AB8u), 0x00605698);  // 00605692 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00605698 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0060569A mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060569E mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 006056A1 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 006056A5 mov edx, [eax+0x08]
    c.eax = R32(0x8C9FC8u);  // 006056A8 mov eax, [0x008C9FC8]
    Push(c, c.eax);  // 006056AD push eax
    c.ecx = c.esp + 0x3Cu;  // 006056AE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006056B2 push ecx
    W32(c.esp + 0x54u, c.edx);  // 006056B3 mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 006056B7 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006056BB push edx
    Push(c, 0x54E3B2B6u);  // 006056BC push 0x54E3B2B6
    Push(c, c.edi);  // 006056C1 push edi
    CallAt(c, R32(0x9224C0u), 0x006056C8);  // 006056C2 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006056C8 add esp, 0x24
    Push(c, c.ebx);  // 006056CB push ebx
    Push(c, c.ecx);  // 006056CC push ecx
    c.eax = c.esp;  // 006056CD mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 006056CF mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 006056D6 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006056DD);  // 006056D8 call 0x0011E570
    goto loc_00605669;  // 006056DD jmp 0x00605669
}

// BroLvl_pianlupo_HowitzerFire (00607740): calls the script interface's GScr_GetTagOrigin ("tag_flash"), the script interface's GScr_GetTagAngles ("tag_flash"), the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_SetOrigin, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_PlaySound ("howitzer_turret"), the script interface's GScr_PlaySound ("howitzer_fire"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_pianlupo_HowitzerFire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607740 push 0xFFFFFFFF
    Push(c, 0x353588u);  // 00607742 push 0x353588
    c.eax = R32(c.fs_base);  // 00607747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060774D push eax
    W32(c.fs_base, c.esp);  // 0060774E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00607755 sub esp, 0x40
    Push(c, c.esi);  // 00607758 push esi
    Push(c, c.edi);  // 00607759 push edi
    Push(c, 0x8389C0u);  // 0060775A push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 0060775F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00607768);  // 00607763 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00607768 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x58u);  // 00607770 mov esi, [esp+0x58]
    c.eax = c.esp + 0x8u;  // 00607774 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00607778 push eax
    c.ecx = c.esp + 0x10u;  // 00607779 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060777D push ecx
    Push(c, c.esi);  // 0060777E push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 0060777F mov dword ptr [esp+0x5C], 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00607787 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060778D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00607793 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x0060779F);  // 00607799 call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 0060779F mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x18u);  // 006077A3 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 006077A7 mov eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ecx);  // 006077AB mov [esp+0x2C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 006077AF or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006077B2 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006077B5 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edx);  // 006077B9 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 006077BD mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.edi);  // 006077C1 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x006077CA);  // 006077C5 call 0x0011D640
    Push(c, 0x8389C0u);  // 006077CA push 0x8389C0
    c.ecx = c.esp + 0xCu;  // 006077CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006077D8);  // 006077D3 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006077D8 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x8u;  // 006077E0 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006077E4 push edx
    c.eax = c.esp + 0x10u;  // 006077E5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006077E9 push eax
    Push(c, c.esi);  // 006077EA push esi
    W32(c.esp + 0x5Cu, 0x1u);  // 006077EB mov dword ptr [esp+0x5C], 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006077F3 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006077F9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006077FF movss [esp+0x20], xmm0
    CallAt(c, R32(0x922620u), 0x0060780B);  // 00607805 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 0060780B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0060780E lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 00607812 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060781B);  // 00607816 call 0x0011D640
    Push(c, 0x83AB88u);  // 0060781B push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00607820 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00607829);  // 00607824 call 0x0011EB50
    Push(c, 0x0u);  // 00607829 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0060782B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0060782F push ecx
    c.edx = c.esp + 0x10u;  // 00607830 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00607834 push edx
    W32(c.esp + 0x5Cu, 0x2u);  // 00607835 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9222F0u), 0x00607843);  // 0060783D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00607843 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00607846 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060784A mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0060784C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00607855);  // 00607850 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00607855 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 00607859 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0060785D sub esp, 0x0C
    c.eax = c.esp;  // 00607860 mov eax, esp
    W32(c.eax, c.ecx);  // 00607862 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00607864 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00607868 mov [eax+0x04], edx
    Push(c, c.esi);  // 0060786B push esi
    W32(c.eax + 0x8u, c.ecx);  // 0060786C mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00607875);  // 0060786F call [0x00922B24]
    c.eax = R32(c.esp + 0x1Cu);  // 00607875 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00607879 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0060787D add esp, 0x04
    c.edx = c.esp;  // 00607880 mov edx, esp
    W32(c.edx, c.eax);  // 00607882 mov [edx], eax
    c.eax = R32(c.esp + 0x20u);  // 00607884 mov eax, [esp+0x20]
    W32(c.edx + 0x4u, c.ecx);  // 00607888 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0060788B push esi
    W32(c.edx + 0x8u, c.eax);  // 0060788C mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00607895);  // 0060788F call [0x00922BA4]
    c.ecx = R32(0x921F04u);  // 00607895 mov ecx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x83Cu)));  // 0060789B mov al, byte ptr [ecx+0x83C]
    c.esp = c.esp + 0x10u;  // 006078A1 add esp, 0x10
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 006078A6 jz 0x006078E5
        c.edx = c.esp + 0x30u;  // 006078A8 lea edx, [esp+0x30]
        Push(c, c.esi);  // 006078AC push esi
        Push(c, c.edx);  // 006078AD push edx
        CallAt(c, R32(0x922B20u), 0x006078B4);  // 006078AE call [0x00922B20]
        c.ecx = R32(c.eax);  // 006078B4 mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 006078B6 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x4u);  // 006078BA mov edx, [eax+0x04]
        Push(c, 0x44ED8000u);  // 006078BD push 0x44ED8000
        Push(c, 0x44FA0000u);  // 006078C2 push 0x44FA0000
        W32(c.esp + 0x20u, c.edx);  // 006078C7 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 006078CB mov eax, [eax+0x08]
        c.ecx = c.esp + 0x1Cu;  // 006078CE lea ecx, [esp+0x1C]
        Push(c, 0x42960000u);  // 006078D2 push 0x42960000
        Push(c, c.ecx);  // 006078D7 push ecx
        W32(c.esp + 0x2Cu, c.eax);  // 006078D8 mov [esp+0x2C], eax
        CallAt(c, R32(0x922428u), 0x006078E2);  // 006078DC call [0x00922428]
        c.esp = c.esp + 0x18u;  // 006078E2 add esp, 0x18
    }
    Push(c, 0x7FF7E8u);  // 006078E5 push 0x7FF7E8
    c.ecx = c.esp + 0xCu;  // 006078EA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006078F3);  // 006078EE call 0x0011EB50
    Push(c, 0x0u);  // 006078F3 push 0x00
    Push(c, 0x0u);  // 006078F5 push 0x00
    Push(c, 0x0u);  // 006078F7 push 0x00
    c.edx = c.esp + 0x14u;  // 006078F9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006078FD push edx
    Push(c, c.esi);  // 006078FE push esi
    W32(c.esp + 0x64u, 0x3u);  // 006078FF mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221DCu), 0x0060790D);  // 00607907 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060790D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00607910 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 00607914 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060791D);  // 00607918 call 0x0011D640
    Push(c, 0x7FF7D8u);  // 0060791D push 0x7FF7D8
    c.ecx = c.esp + 0xCu;  // 00607922 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060792B);  // 00607926 call 0x0011EB50
    Push(c, 0x0u);  // 0060792B push 0x00
    Push(c, 0x0u);  // 0060792D push 0x00
    Push(c, 0x0u);  // 0060792F push 0x00
    c.eax = c.esp + 0x14u;  // 00607931 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00607935 push eax
    Push(c, c.esi);  // 00607936 push esi
    W32(c.esp + 0x64u, 0x4u);  // 00607937 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221DCu), 0x00607945);  // 0060793F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00607945 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00607948 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 0060794C mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00607955);  // 00607950 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00607955 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00607959 push esi
    Push(c, c.ecx);  // 0060795A push ecx
    CallAt(c, R32(0x922B20u), 0x00607961);  // 0060795B call [0x00922B20]
    c.edx = R32(c.eax);  // 00607961 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00607963 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00607967 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0060796A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060796E mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 00607971 push 0x44FA0000
    c.eax = c.esp + 0x30u;  // 00607976 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0060797A push eax
    Push(c, 0x40000000u);  // 0060797B push 0x40000000
    Push(c, 0x3EBD70A4u);  // 00607980 push 0x3EBD70A4
    W32(c.esp + 0x44u, c.edx);  // 00607985 mov [esp+0x44], edx
    CallAt(c, R32(0x922444u), 0x0060798F);  // 00607989 call [0x00922444]
    Push(c, 0x40000000u);  // 0060798F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00607999);  // 00607994 call 0x0011E4F0
    Push(c, c.esi);  // 00607999 push esi
    CallAt(c, R32(0x922540u), 0x006079A0);  // 0060799A call [0x00922540]
    c.ecx = R32(c.esp + 0x68u);  // 006079A0 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 006079A4 add esp, 0x20
    c.edi = Pop(c);  // 006079A7 pop edi
    W32(c.fs_base, c.ecx);  // 006079A8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006079AF pop esi
    c.esp = c.esp + 0x4Cu;  // 006079B0 add esp, 0x4C
    return Ret(c);  // 006079B3 ret
}

// BroLvl_pianlupo_EndOnString_GetOrigin_ev5_mg_end (0060F5F0): calls Scr_EndOnString ("ev5_mg end"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_HudSetTextByHash, Scr_WaitExact, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, Scr_Wait, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_WaitExact, the script interface's GScr_MissionFailed (notify hashes 0xFFFFFFFF, 0x9D1059F4, 0x40400000, 0x3F800000, 0x40000000); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_GetOrigin_ev5_mg_end(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0060F5F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060F5F6 push 0xFFFFFFFF
    Push(c, 0x353D5Eu);  // 0060F5F8 push 0x353D5E
    Push(c, c.eax);  // 0060F5FD push eax
    c.eax = R32(0x921F04u);  // 0060F5FE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060F603 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0060F60A sub esp, 0x68
    ua = c.eax;
    Push(c, c.esi);  // 0060F60F push esi
    if (ua != 0) {  // 0060F610 jz 0x0060F617
        c.eax = c.eax + 0x4u;  // 0060F612 add eax, 0x04
        goto loc_0060F619;  // 0060F615 jmp 0x0060F619
    }
    c.eax = 0u;  // 0060F617 xor eax, eax
loc_0060F619:
    c.eax = R32(c.eax);  // 0060F619 mov eax, [eax]
    Push(c, 0x80ED04u);  // 0060F61B push 0x80ED04
    Push(c, c.ecx);  // 0060F620 push ecx
    c.ecx = c.esp;  // 0060F621 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0060F623 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 0060F627 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0060F62E);  // 0060F629 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0060F62E add esp, 0x08
loc_0060F631:
    c.ecx = R32(0x921F04u);  // 0060F631 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x958u);  // 0060F637 mov edx, [ecx+0x958]
    Push(c, c.edx);  // 0060F63D push edx
    c.eax = c.esp + 0x40u;  // 0060F63E lea eax, [esp+0x40]
    Push(c, c.eax);  // 0060F642 push eax
    CallAt(c, R32(0x922B20u), 0x0060F649);  // 0060F643 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060F649 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0060F64B mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060F64F mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0060F652 mov ecx, [0x00921F04]
    W32(c.esp + 0x18u, c.edx);  // 0060F658 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0060F65C mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 0060F65F mov [esp+0x1C], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 0060F663 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 0060F669 push edx
    c.eax = c.esp + 0x54u;  // 0060F66A lea eax, [esp+0x54]
    Push(c, c.eax);  // 0060F66E push eax
    CallAt(c, R32(0x922B20u), 0x0060F675);  // 0060F66F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060F675 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0060F677 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060F67B mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0060F67E mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0060F682 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 0060F685 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0060F689 push ecx
    c.edx = c.esp + 0x2Cu;  // 0060F68A lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0060F68E push edx
    W32(c.esp + 0x38u, c.eax);  // 0060F68F mov [esp+0x38], eax
    CallAt(c, R32(0x922268u), 0x0060F699);  // 0060F693 call [0x00922268]
    x87_push(c, double(F(0x83EDB0u)));  // 0060F699 fld [0x0083EDB0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0060F69F fxch st1
    c.esp = c.esp + 0x18u;  // 0060F6A1 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0060F6A4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0060F6A6 fstp st0
    if (da > db) {  // 0060F6A8 jbe 0x0060F73B
        Push(c, 0x9D1059F4u);  // 0060F6AE push 0x9D1059F4
        CallAt(c, R32(0x922364u), 0x0060F6B9);  // 0060F6B3 call [0x00922364]
        Push(c, 0x40400000u);  // 0060F6B9 push 0x40400000
        CallAt(c, 0x0011E4B0, 0x0060F6C3);  // 0060F6BE call 0x0011E4B0
        c.eax = R32(0x921F04u);  // 0060F6C3 mov eax, [0x00921F04]
        c.ecx = R32(c.eax + 0x958u);  // 0060F6C8 mov ecx, [eax+0x958]
        Push(c, c.ecx);  // 0060F6CE push ecx
        c.edx = c.esp + 0x60u;  // 0060F6CF lea edx, [esp+0x60]
        Push(c, c.edx);  // 0060F6D3 push edx
        CallAt(c, R32(0x922B20u), 0x0060F6DA);  // 0060F6D4 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060F6DA mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 0060F6DC mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060F6E0 mov edx, [eax+0x04]
        c.ecx = R32(0x921F04u);  // 0060F6E3 mov ecx, [0x00921F04]
        W32(c.esp + 0x38u, c.edx);  // 0060F6E9 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 0060F6ED mov eax, [eax+0x08]
        W32(c.esp + 0x3Cu, c.eax);  // 0060F6F0 mov [esp+0x3C], eax
        c.edx = R32(c.ecx + 0x7F8u);  // 0060F6F4 mov edx, [ecx+0x7F8]
        Push(c, c.edx);  // 0060F6FA push edx
        c.eax = c.esp + 0x74u;  // 0060F6FB lea eax, [esp+0x74]
        Push(c, c.eax);  // 0060F6FF push eax
        CallAt(c, R32(0x922B20u), 0x0060F706);  // 0060F700 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0060F706 mov ecx, [eax]
        W32(c.esp + 0x48u, c.ecx);  // 0060F708 mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x4u);  // 0060F70C mov edx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.edx);  // 0060F70F mov [esp+0x4C], edx
        c.eax = R32(c.eax + 0x8u);  // 0060F713 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x3Cu;  // 0060F716 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 0060F71A push ecx
        c.edx = c.esp + 0x4Cu;  // 0060F71B lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0060F71F push edx
        W32(c.esp + 0x58u, c.eax);  // 0060F720 mov [esp+0x58], eax
        CallAt(c, R32(0x922268u), 0x0060F72A);  // 0060F724 call [0x00922268]
        x87_push(c, double(F(0x83EDB0u)));  // 0060F72A fld [0x0083EDB0]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0060F730 fxch st1
        c.esp = c.esp + 0x20u;  // 0060F732 add esp, 0x20
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0060F735 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0060F737 fstp st0
        if (da > db) goto loc_0060F74D;  // 0060F739 jnbe 0x0060F74D
    }
    Push(c, 0x3F800000u);  // 0060F73B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060F745);  // 0060F740 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060F745 add esp, 0x04
    goto loc_0060F631;  // 0060F748 jmp 0x0060F631
loc_0060F74D:
    c.esi = R32(0x921F04u);  // 0060F74D mov esi, [0x00921F04]
    c.eax = c.esp + 0x8u;  // 0060F753 lea eax, [esp+0x08]
    Push(c, 0x7F64F4u);  // 0060F757 push 0x7F64F4
    Push(c, c.eax);  // 0060F75C push eax
    c.esi = c.esi + 0x958u;  // 0060F75D add esi, 0x958
    CallAt(c, 0x0011D890, 0x0060F768);  // 0060F763 call 0x0011D890
    c.eax = R32(c.eax);  // 0060F768 mov eax, [eax]
    c.esi = R32(c.esi);  // 0060F76A mov esi, [esi]
    Push(c, c.eax);  // 0060F76C push eax
    Push(c, c.esi);  // 0060F76D push esi
    CallAt(c, R32(0x9221A4u), 0x0060F774);  // 0060F76E call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 0060F774 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 0060F777 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0060F77D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0060F783 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0060F789 movss [esp+0x48], xmm0
    c.edx = R32(c.ecx + 0x958u);  // 0060F78F mov edx, [ecx+0x958]
    Push(c, c.edx);  // 0060F795 push edx
    CallAt(c, R32(0x922B90u), 0x0060F79C);  // 0060F796 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 0060F79C add eax, 0x64
    W32(c.esp + 0x1Cu, c.eax);  // 0060F79F mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0060F7A3 fild [esp+0x1C]
    c.eax = R32(0x921F04u);  // 0060F7A7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 0060F7AC mov eax, [eax+0x958]
    c.ecx = c.esp + 0x44u;  // 0060F7B2 lea ecx, [esp+0x44]
    FstpF(c, c.esp + 0x1Cu);  // 0060F7B6 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 0060F7BA mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0060F7BE push ecx
    Push(c, c.edx);  // 0060F7BF push edx
    Push(c, c.eax);  // 0060F7C0 push eax
    CallAt(c, R32(0x922558u), 0x0060F7C7);  // 0060F7C1 call [0x00922558]
    Push(c, 0x40000000u);  // 0060F7C7 push 0x40000000
    CallAt(c, 0x0011E4B0, 0x0060F7D1);  // 0060F7CC call 0x0011E4B0
    c.esp = c.esp + 0x24u;  // 0060F7D1 add esp, 0x24
    Push(c, 0x80ED3Cu);  // 0060F7D4 push 0x80ED3C
    c.ecx = c.esp + 0x8u;  // 0060F7D9 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060F7E2);  // 0060F7DD call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0060F7E2 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0060F7E6 push eax
    W32(c.esp + 0x78u, 0x0u);  // 0060F7E7 mov dword ptr [esp+0x78], 0x00
    CallAt(c, R32(0x922438u), 0x0060F7F5);  // 0060F7EF call [0x00922438]
    c.esp = c.esp + 0x4u;  // 0060F7F5 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0060F7F8 lea ecx, [esp+0x04]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0060F7FC mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F809);  // 0060F804 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 0060F809 mov ecx, [esp+0x6C]
    W32(c.fs_base, c.ecx);  // 0060F80D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060F814 pop esi
    c.esp = c.esp + 0x74u;  // 0060F815 add esp, 0x74
    return Ret(c);  // 0060F818 ret
}

// BroLvl_pianlupo_EndOn_RandomFloat_m1_fire_world_flash (00610AB0): calls the script interface's Scr_EndOn (2 times), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_IsAlive, the script interface's Scr_RandomInt (2 times), the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_PlaySound ("m1_fire_world_flash"), the script interface's GScr_PlaySound ("garand_fire"), Scr_WaitTill, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_IsAlive; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_RandomFloat_m1_fire_world_flash(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00610AB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00610AB6 push 0xFFFFFFFF
    Push(c, 0x353EA4u);  // 00610AB8 push 0x353EA4
    Push(c, c.eax);  // 00610ABD push eax
    W32(c.fs_base, c.esp);  // 00610ABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 00610AC5 sub esp, 0x6C
    Push(c, c.ebx);  // 00610AC8 push ebx
    Push(c, c.ebp);  // 00610AC9 push ebp
    Push(c, c.esi);  // 00610ACA push esi
    c.esi = R32(c.esp + 0x88u);  // 00610ACB mov esi, [esp+0x88]
    Push(c, c.edi);  // 00610AD2 push edi
    Push(c, 0xA9055BAAu);  // 00610AD3 push 0xA9055BAA
    Push(c, c.esi);  // 00610AD8 push esi
    CallAt(c, R32(0x922188u), 0x00610ADF);  // 00610AD9 call [0x00922188]
    Push(c, 0x6730AE8u);  // 00610ADF push 0x6730AE8
    Push(c, c.esi);  // 00610AE4 push esi
    CallAt(c, R32(0x922188u), 0x00610AEB);  // 00610AE5 call [0x00922188]
    Push(c, 0x40000000u);  // 00610AEB push 0x40000000
    CallAt(c, R32(0x922230u), 0x00610AF6);  // 00610AF0 call [0x00922230]
    FstpF(c, c.esp + 0x10u);  // 00610AF6 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 00610AFA add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x00610B02);  // 00610AFD call 0x0011E4F0
    Push(c, c.esi);  // 00610B02 push esi
    CallAt(c, R32(0x922210u), 0x00610B09);  // 00610B03 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 00610B09 add esp, 0x08
    if (c.eax == 0) goto loc_00610D06;  // 00610B0E jz 0x00610D06
    c.ebp = R32(c.esp + 0x90u);  // 00610B14 mov ebp, [esp+0x90]
    goto loc_00610B20;  // 00610B1B jmp 0x00610B20
loc_00610B20:
    Push(c, 0x7u);  // 00610B20 push 0x07
    CallAt(c, R32(0x92222Cu), 0x00610B28);  // 00610B22 call [0x0092222C]
    c.ebx = c.eax;  // 00610B28 mov ebx, eax
    Push(c, 0x1u);  // 00610B2A push 0x01
    c.ebx = c.ebx + 0x2u;  // 00610B2C add ebx, 0x02
    CallAt(c, R32(0x92222Cu), 0x00610B35);  // 00610B2F call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00610B35 add esp, 0x08
    c.eax = c.eax + 1u;  // 00610B38 inc eax
    c.ecx = 0u;  // 00610B39 xor ecx, ecx
    c.edi = 0u;  // 00610B3B xor edi, edi
    SetLow8(c.ecx, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 00610B3F setnle cl
    W32(c.esp + 0x14u, c.eax);  // 00610B42 mov [esp+0x14], eax
    if (c.ecx == 0) goto loc_00610C67;  // 00610B48 jz 0x00610C67
    c.edi = c.edi;  // 00610B4E mov edi, edi
loc_00610B50:
    c.eax = c.esp + 0x4Cu;  // 00610B50 lea eax, [esp+0x4C]
    Push(c, c.ebp);  // 00610B54 push ebp
    Push(c, c.eax);  // 00610B55 push eax
    CallAt(c, R32(0x922AC0u), 0x00610B5C);  // 00610B56 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00610B5C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00610B5E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610B62 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00610B65 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00610B69 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 00610B6C lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00610B70 push esi
    Push(c, c.ecx);  // 00610B71 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00610B72 mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00610B7C);  // 00610B76 call [0x00922B20]
    c.edx = R32(c.eax);  // 00610B7C mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00610B7E mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00610B82 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00610B85 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00610B89 mov edx, [eax+0x08]
    c.eax = R32(0x8CF5B8u);  // 00610B8C mov eax, [0x008CF5B8]
    Push(c, c.eax);  // 00610B91 push eax
    c.ecx = c.esp + 0x30u;  // 00610B92 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00610B96 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00610B97 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 00610B9B lea edx, [esp+0x40]
    Push(c, c.edx);  // 00610B9F push edx
    Push(c, 0x54E3B2B6u);  // 00610BA0 push 0x54E3B2B6
    Push(c, c.esi);  // 00610BA5 push esi
    CallAt(c, R32(0x9224C0u), 0x00610BAC);  // 00610BA6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00610BAC add esp, 0x24
    Push(c, 0x80E364u);  // 00610BAF push 0x80E364
    c.ecx = c.esp + 0x90u;  // 00610BB4 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00610BC0);  // 00610BBB call 0x0011EB50
    Push(c, 0x0u);  // 00610BC0 push 0x00
    Push(c, 0x0u);  // 00610BC2 push 0x00
    Push(c, 0x0u);  // 00610BC4 push 0x00
    c.eax = c.esp + 0x98u;  // 00610BC6 lea eax, [esp+0x98]
    Push(c, c.eax);  // 00610BCD push eax
    Push(c, c.esi);  // 00610BCE push esi
    W32(c.esp + 0x98u, 0x0u);  // 00610BCF mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x9221DCu), 0x00610BE0);  // 00610BDA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00610BE0 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 00610BE3 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00610BEA mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610BFA);  // 00610BF5 call 0x0011D640
    Push(c, 0x80EEE0u);  // 00610BFA push 0x80EEE0
    c.ecx = c.esp + 0x14u;  // 00610BFF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610C08);  // 00610C03 call 0x0011EB50
    Push(c, 0x0u);  // 00610C08 push 0x00
    Push(c, 0x0u);  // 00610C0A push 0x00
    Push(c, 0x0u);  // 00610C0C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00610C0E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00610C12 push ecx
    Push(c, c.esi);  // 00610C13 push esi
    W32(c.esp + 0x98u, 0x1u);  // 00610C14 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221DCu), 0x00610C25);  // 00610C1F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00610C25 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00610C28 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00610C2C mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610C3C);  // 00610C37 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00610C3C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00610C41 push eax
    Push(c, c.ecx);  // 00610C42 push ecx
    c.eax = c.esp;  // 00610C43 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00610C45 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00610C49 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00610C50);  // 00610C4B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00610C50 add esp, 0x08
    c.edi = c.edi + 1u;  // 00610C53 inc edi
    c.eax = 0u;  // 00610C54 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00610C58 setl al
    if (c.eax != 0) goto loc_00610B50;  // 00610C5D jnz 0x00610B50
    c.eax = R32(c.esp + 0x14u);  // 00610C63 mov eax, [esp+0x14]
loc_00610C67:
    c.ecx = 0u;  // 00610C67 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00610C6B setnle cl
    if (c.ecx == 0) goto loc_00610CF4;  // 00610C70 jz 0x00610CF4
    c.ebx = 0x54E3B2B6u;  // 00610C76 mov ebx, 0x54E3B2B6
    c.edi = c.eax;  // 00610C7B mov edi, eax
    c.ecx = c.ecx;  // 00610C7D lea ecx, [ecx]
loc_00610C80:
    c.edx = c.esp + 0x64u;  // 00610C80 lea edx, [esp+0x64]
    Push(c, c.ebp);  // 00610C84 push ebp
    Push(c, c.edx);  // 00610C85 push edx
    CallAt(c, R32(0x922AC0u), 0x00610C8C);  // 00610C86 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00610C8C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00610C8E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610C92 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00610C95 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00610C99 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00610C9C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00610CA0 push esi
    Push(c, c.ecx);  // 00610CA1 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00610CA2 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00610CAC);  // 00610CA6 call [0x00922B20]
    c.edx = R32(c.eax);  // 00610CAC mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00610CAE mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00610CB2 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00610CB5 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00610CB9 mov edx, [eax+0x08]
    c.eax = R32(0x8CF39Cu);  // 00610CBC mov eax, [0x008CF39C]
    Push(c, c.eax);  // 00610CC1 push eax
    c.ecx = c.esp + 0x48u;  // 00610CC2 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00610CC6 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00610CC7 mov [esp+0x60], edx
    c.edx = c.esp + 0x58u;  // 00610CCB lea edx, [esp+0x58]
    Push(c, c.edx);  // 00610CCF push edx
    Push(c, 0x54E3B2B6u);  // 00610CD0 push 0x54E3B2B6
    Push(c, c.esi);  // 00610CD5 push esi
    CallAt(c, R32(0x9224C0u), 0x00610CDC);  // 00610CD6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00610CDC add esp, 0x24
    Push(c, c.ebx);  // 00610CDF push ebx
    Push(c, c.ecx);  // 00610CE0 push ecx
    c.eax = c.esp;  // 00610CE1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00610CE3 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00610CE7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00610CEE);  // 00610CE9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00610CEE add esp, 0x08
    c.edi = c.edi - 1u;  // 00610CF1 dec edi
    if (c.edi != 0) goto loc_00610C80;  // 00610CF2 jnz 0x00610C80
loc_00610CF4:
    Push(c, c.esi);  // 00610CF4 push esi
    CallAt(c, R32(0x922210u), 0x00610CFB);  // 00610CF5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00610CFB add esp, 0x04
    if (c.eax != 0) goto loc_00610B20;  // 00610D00 jnz 0x00610B20
loc_00610D06:
    c.ecx = R32(c.esp + 0x7Cu);  // 00610D06 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 00610D0A pop edi
    c.esi = Pop(c);  // 00610D0B pop esi
    c.ebp = Pop(c);  // 00610D0C pop ebp
    W32(c.fs_base, c.ecx);  // 00610D0D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00610D14 pop ebx
    c.esp = c.esp + 0x78u;  // 00610D15 add esp, 0x78
    return Ret(c);  // 00610D18 ret
}

// BroLvl_pianlupo_RandomInt_ScrPathNode_GetAngles_m1_fire_world_flash (00610B1D): calls the script interface's Scr_RandomInt (2 times), the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_PlaySound ("m1_fire_world_flash"), the script interface's GScr_PlaySound ("garand_fire"), Scr_WaitTill, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_IsAlive; in an SEH frame, its script strings released
void BroLvl_pianlupo_RandomInt_ScrPathNode_GetAngles_m1_fire_world_flash(X86Context& c) {
    c.ecx = c.ecx;  // 00610B1D lea ecx, [ecx]
loc_00610B20:
    Push(c, 0x7u);  // 00610B20 push 0x07
    CallAt(c, R32(0x92222Cu), 0x00610B28);  // 00610B22 call [0x0092222C]
    c.ebx = c.eax;  // 00610B28 mov ebx, eax
    Push(c, 0x1u);  // 00610B2A push 0x01
    c.ebx = c.ebx + 0x2u;  // 00610B2C add ebx, 0x02
    CallAt(c, R32(0x92222Cu), 0x00610B35);  // 00610B2F call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 00610B35 add esp, 0x08
    c.eax = c.eax + 1u;  // 00610B38 inc eax
    c.ecx = 0u;  // 00610B39 xor ecx, ecx
    c.edi = 0u;  // 00610B3B xor edi, edi
    SetLow8(c.ecx, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 00610B3F setnle cl
    W32(c.esp + 0x14u, c.eax);  // 00610B42 mov [esp+0x14], eax
    if (c.ecx == 0) goto loc_00610C67;  // 00610B48 jz 0x00610C67
    c.edi = c.edi;  // 00610B4E mov edi, edi
loc_00610B50:
    c.eax = c.esp + 0x4Cu;  // 00610B50 lea eax, [esp+0x4C]
    Push(c, c.ebp);  // 00610B54 push ebp
    Push(c, c.eax);  // 00610B55 push eax
    CallAt(c, R32(0x922AC0u), 0x00610B5C);  // 00610B56 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00610B5C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00610B5E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610B62 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00610B65 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00610B69 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 00610B6C lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00610B70 push esi
    Push(c, c.ecx);  // 00610B71 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00610B72 mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00610B7C);  // 00610B76 call [0x00922B20]
    c.edx = R32(c.eax);  // 00610B7C mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00610B7E mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00610B82 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00610B85 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00610B89 mov edx, [eax+0x08]
    c.eax = R32(0x8CF5B8u);  // 00610B8C mov eax, [0x008CF5B8]
    Push(c, c.eax);  // 00610B91 push eax
    c.ecx = c.esp + 0x30u;  // 00610B92 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00610B96 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00610B97 mov [esp+0x48], edx
    c.edx = c.esp + 0x40u;  // 00610B9B lea edx, [esp+0x40]
    Push(c, c.edx);  // 00610B9F push edx
    Push(c, 0x54E3B2B6u);  // 00610BA0 push 0x54E3B2B6
    Push(c, c.esi);  // 00610BA5 push esi
    CallAt(c, R32(0x9224C0u), 0x00610BAC);  // 00610BA6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00610BAC add esp, 0x24
    Push(c, 0x80E364u);  // 00610BAF push 0x80E364
    c.ecx = c.esp + 0x90u;  // 00610BB4 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00610BC0);  // 00610BBB call 0x0011EB50
    Push(c, 0x0u);  // 00610BC0 push 0x00
    Push(c, 0x0u);  // 00610BC2 push 0x00
    Push(c, 0x0u);  // 00610BC4 push 0x00
    c.eax = c.esp + 0x98u;  // 00610BC6 lea eax, [esp+0x98]
    Push(c, c.eax);  // 00610BCD push eax
    Push(c, c.esi);  // 00610BCE push esi
    W32(c.esp + 0x98u, 0x0u);  // 00610BCF mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x9221DCu), 0x00610BE0);  // 00610BDA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00610BE0 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 00610BE3 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00610BEA mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610BFA);  // 00610BF5 call 0x0011D640
    Push(c, 0x80EEE0u);  // 00610BFA push 0x80EEE0
    c.ecx = c.esp + 0x14u;  // 00610BFF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00610C08);  // 00610C03 call 0x0011EB50
    Push(c, 0x0u);  // 00610C08 push 0x00
    Push(c, 0x0u);  // 00610C0A push 0x00
    Push(c, 0x0u);  // 00610C0C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00610C0E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00610C12 push ecx
    Push(c, c.esi);  // 00610C13 push esi
    W32(c.esp + 0x98u, 0x1u);  // 00610C14 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221DCu), 0x00610C25);  // 00610C1F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00610C25 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00610C28 lea ecx, [esp+0x10]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00610C2C mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00610C3C);  // 00610C37 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 00610C3C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00610C41 push eax
    Push(c, c.ecx);  // 00610C42 push ecx
    c.eax = c.esp;  // 00610C43 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00610C45 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00610C49 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00610C50);  // 00610C4B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00610C50 add esp, 0x08
    c.edi = c.edi + 1u;  // 00610C53 inc edi
    c.eax = 0u;  // 00610C54 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00610C58 setl al
    if (c.eax != 0) goto loc_00610B50;  // 00610C5D jnz 0x00610B50
    c.eax = R32(c.esp + 0x14u);  // 00610C63 mov eax, [esp+0x14]
loc_00610C67:
    c.ecx = 0u;  // 00610C67 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00610C6B setnle cl
    if (c.ecx == 0) goto loc_00610CF4;  // 00610C70 jz 0x00610CF4
    c.ebx = 0x54E3B2B6u;  // 00610C76 mov ebx, 0x54E3B2B6
    c.edi = c.eax;  // 00610C7B mov edi, eax
    c.ecx = c.ecx;  // 00610C7D lea ecx, [ecx]
loc_00610C80:
    c.edx = c.esp + 0x64u;  // 00610C80 lea edx, [esp+0x64]
    Push(c, c.ebp);  // 00610C84 push ebp
    Push(c, c.edx);  // 00610C85 push edx
    CallAt(c, R32(0x922AC0u), 0x00610C8C);  // 00610C86 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00610C8C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00610C8E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00610C92 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00610C95 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00610C99 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00610C9C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00610CA0 push esi
    Push(c, c.ecx);  // 00610CA1 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00610CA2 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00610CAC);  // 00610CA6 call [0x00922B20]
    c.edx = R32(c.eax);  // 00610CAC mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00610CAE mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00610CB2 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00610CB5 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00610CB9 mov edx, [eax+0x08]
    c.eax = R32(0x8CF39Cu);  // 00610CBC mov eax, [0x008CF39C]
    Push(c, c.eax);  // 00610CC1 push eax
    c.ecx = c.esp + 0x48u;  // 00610CC2 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00610CC6 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00610CC7 mov [esp+0x60], edx
    c.edx = c.esp + 0x58u;  // 00610CCB lea edx, [esp+0x58]
    Push(c, c.edx);  // 00610CCF push edx
    Push(c, 0x54E3B2B6u);  // 00610CD0 push 0x54E3B2B6
    Push(c, c.esi);  // 00610CD5 push esi
    CallAt(c, R32(0x9224C0u), 0x00610CDC);  // 00610CD6 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00610CDC add esp, 0x24
    Push(c, c.ebx);  // 00610CDF push ebx
    Push(c, c.ecx);  // 00610CE0 push ecx
    c.eax = c.esp;  // 00610CE1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00610CE3 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00610CE7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00610CEE);  // 00610CE9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00610CEE add esp, 0x08
    c.edi = c.edi - 1u;  // 00610CF1 dec edi
    if (c.edi != 0) goto loc_00610C80;  // 00610CF2 jnz 0x00610C80
loc_00610CF4:
    Push(c, c.esi);  // 00610CF4 push esi
    CallAt(c, R32(0x922210u), 0x00610CFB);  // 00610CF5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00610CFB add esp, 0x04
    if (c.eax != 0) goto loc_00610B20;  // 00610D00 jnz 0x00610B20
    c.ecx = R32(c.esp + 0x7Cu);  // 00610D06 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 00610D0A pop edi
    c.esi = Pop(c);  // 00610D0B pop esi
    c.ebp = Pop(c);  // 00610D0C pop ebp
    W32(c.fs_base, c.ecx);  // 00610D0D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00610D14 pop ebx
    c.esp = c.esp + 0x78u;  // 00610D15 add esp, 0x78
    return Ret(c);  // 00610D18 ret
}

// BroLvl_pianlupo_EndOn_WaitTill_goal (00613C40): calls the script interface's Scr_EndOn, Scr_WaitTill, ScrWait_NotifyName ("goal"), the script interface's ScrActor_SetInt_7e8, the script interface's GScr_GetEntArray ("ev5_bridge_frontside_goal"), ScrWait_NotifyName ("trigger"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev5_bridge_backside_goal"), ScrWait_NotifyName ("trigger"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_SetGoalPosFromNode, the script interface's Scr_QueueNotify, Scr_WaitFrames (notify hashes 0xFFFFFFFF, 0xCF5A61C0, 0x39B02C64); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_WaitTill_goal(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00613C40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00613C46 push 0xFFFFFFFF
    Push(c, 0x3540F4u);  // 00613C48 push 0x3540F4
    Push(c, c.eax);  // 00613C4D push eax
    W32(c.fs_base, c.esp);  // 00613C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00613C55 sub esp, 0x08
    Push(c, c.ebp);  // 00613C58 push ebp
    Push(c, c.esi);  // 00613C59 push esi
    Push(c, c.edi);  // 00613C5A push edi
    c.edi = R32(c.esp + 0x24u);  // 00613C5B mov edi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 00613C5F push 0x6730AE8
    Push(c, c.edi);  // 00613C64 push edi
    CallAt(c, R32(0x922188u), 0x00613C6B);  // 00613C65 call [0x00922188]
    c.eax = R32(0x921F04u);  // 00613C6B mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00613C70 add esp, 0x08
    if (c.eax != 0) {  // 00613C75 jz 0x00613C7C
        c.ecx = c.eax + 0x4u;  // 00613C77 lea ecx, [eax+0x04]
        goto loc_00613C7E;  // 00613C7A jmp 0x00613C7E
    }
    c.ecx = 0u;  // 00613C7C xor ecx, ecx
loc_00613C7E:
    c.eax = 0x13667E49u;  // 00613C7E mov eax, 0x13667E49
    Push(c, c.eax);  // 00613C83 push eax
    Push(c, c.ecx);  // 00613C84 push ecx
    c.ecx = R32(c.ecx);  // 00613C85 mov ecx, [ecx]
    c.eax = c.esp;  // 00613C87 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00613C89 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00613C8D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00613C94);  // 00613C8F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00613C94 add esp, 0x08
    Push(c, 0x83AD18u);  // 00613C97 push 0x83AD18
    Push(c, c.ecx);  // 00613C9C push ecx
    c.eax = c.esp;  // 00613C9D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00613C9F mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00613CA3 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00613CAA);  // 00613CA5 call 0x0011E750
    Push(c, 0x0u);  // 00613CAA push 0x00
    Push(c, c.edi);  // 00613CAC push edi
    CallAt(c, R32(0x922D14u), 0x00613CB3);  // 00613CAD call [0x00922D14]
    c.esp = c.esp + 0x10u;  // 00613CB3 add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00613CB6 or ebp, 0xFFFFFFFF
    c.esp = c.esp;  // 00613CB9 lea esp, [esp]
loc_00613CC0:
    Push(c, 0x80F1A8u);  // 00613CC0 push 0x80F1A8
    c.ecx = c.esp + 0x28u;  // 00613CC5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00613CCE);  // 00613CC9 call 0x0011EB50
    Push(c, 0x0u);  // 00613CCE push 0x00
    Push(c, 0x0u);  // 00613CD0 push 0x00
    Push(c, 0x0u);  // 00613CD2 push 0x00
    c.edx = c.esp + 0x30u;  // 00613CD4 lea edx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00613CD8 push 0xD786B4C
    Push(c, c.edx);  // 00613CDD push edx
    W32(c.esp + 0x30u, 0x0u);  // 00613CDE mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00613CEC);  // 00613CE6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00613CEC add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00613CEF lea ecx, [esp+0x24]
    c.esi = c.eax;  // 00613CF3 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 00613CF5 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x00613CFE);  // 00613CF9 call 0x0011D640
    Push(c, c.esi);  // 00613CFE push esi
    CallAt(c, R32(0x922214u), 0x00613D05);  // 00613CFF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00613D05 add esp, 0x04
    if (c.eax != 0) {  // 00613D0A jz 0x00613D22
        Push(c, 0x83AA58u);  // 00613D0C push 0x83AA58
        Push(c, c.ecx);  // 00613D11 push ecx
        c.eax = c.esp;  // 00613D12 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00613D14 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 00613D18 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00613D1F);  // 00613D1A call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00613D1F add esp, 0x08
    }
    Push(c, c.edi);  // 00613D22 push edi
    CallAt(c, 0x0011DB20, 0x00613D28);  // 00613D23 call 0x0011DB20
    c.esi = c.eax;  // 00613D28 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00613D2A add esp, 0x04
    if (c.esi == 0) {  // 00613D2F jnz 0x00613D36
        c.esi = 0x922E94u;  // 00613D31 mov esi, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 00613D36 push 0x4F6B3C6
    c.ecx = c.esi;  // 00613D3B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00613D42);  // 00613D3D call 0x0011DB70
    if (c.eax == 0) {  // 00613D44 jnz 0x00613D53
        Push(c, c.eax);  // 00613D46 push eax
        Push(c, 0x4F6B3C6u);  // 00613D47 push 0x4F6B3C6
        c.ecx = c.esi;  // 00613D4C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00613D53);  // 00613D4E call 0x0011EA10
    }
    Push(c, c.eax);  // 00613D53 push eax
    Push(c, c.edi);  // 00613D54 push edi
    CallAt(c, R32(0x922688u), 0x00613D5B);  // 00613D55 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00613D5B add esp, 0x08
    Push(c, 0x80F18Cu);  // 00613D5E push 0x80F18C
    c.ecx = c.esp + 0x10u;  // 00613D63 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00613D6C);  // 00613D67 call 0x0011EB50
    Push(c, 0x0u);  // 00613D6C push 0x00
    Push(c, 0x0u);  // 00613D6E push 0x00
    Push(c, 0x0u);  // 00613D70 push 0x00
    c.eax = c.esp + 0x18u;  // 00613D72 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00613D76 push 0xD786B4C
    Push(c, c.eax);  // 00613D7B push eax
    W32(c.esp + 0x30u, 0x1u);  // 00613D7C mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x00613D8A);  // 00613D84 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00613D8A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00613D8D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00613D91 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 00613D93 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x00613D9C);  // 00613D97 call 0x0011D640
    Push(c, c.esi);  // 00613D9C push esi
    CallAt(c, R32(0x922214u), 0x00613DA3);  // 00613D9D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00613DA3 add esp, 0x04
    if (c.eax != 0) {  // 00613DA8 jz 0x00613DC0
        Push(c, 0x83AA58u);  // 00613DAA push 0x83AA58
        Push(c, c.ecx);  // 00613DAF push ecx
        c.eax = c.esp;  // 00613DB0 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00613DB2 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 00613DB6 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00613DBD);  // 00613DB8 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00613DBD add esp, 0x08
    }
    Push(c, c.edi);  // 00613DC0 push edi
    CallAt(c, 0x0011DB20, 0x00613DC6);  // 00613DC1 call 0x0011DB20
    c.esi = c.eax;  // 00613DC6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00613DC8 add esp, 0x04
    if (c.esi == 0) {  // 00613DCD jnz 0x00613DD4
        c.esi = 0x922E94u;  // 00613DCF mov esi, 0x922E94
    }
    Push(c, 0xCF5A61C0u);  // 00613DD4 push 0xCF5A61C0
    c.ecx = c.esi;  // 00613DD9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00613DE0);  // 00613DDB call 0x0011DB70
    if (c.eax == 0) {  // 00613DE2 jnz 0x00613DF1
        Push(c, c.eax);  // 00613DE4 push eax
        Push(c, 0xCF5A61C0u);  // 00613DE5 push 0xCF5A61C0
        c.ecx = c.esi;  // 00613DEA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00613DF1);  // 00613DEC call 0x0011EA10
    }
    Push(c, c.eax);  // 00613DF1 push eax
    Push(c, c.edi);  // 00613DF2 push edi
    CallAt(c, R32(0x922688u), 0x00613DF9);  // 00613DF3 call [0x00922688]
    c.eax = R32(0x921F04u);  // 00613DF9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00613DFE add esp, 0x08
    if (c.eax != 0) {  // 00613E03 jz 0x00613E0A
        c.eax = c.eax + 0x4u;  // 00613E05 add eax, 0x04
        goto loc_00613E0C;  // 00613E08 jmp 0x00613E0C
    }
    c.eax = 0u;  // 00613E0A xor eax, eax
loc_00613E0C:
    c.ecx = R32(c.eax);  // 00613E0C mov ecx, [eax]
    Push(c, 0x39B02C64u);  // 00613E0E push 0x39B02C64
    Push(c, c.ecx);  // 00613E13 push ecx
    CallAt(c, R32(0x9221A4u), 0x00613E1A);  // 00613E14 call [0x009221A4]
    Push(c, 0x0u);  // 00613E1A push 0x00
    CallAt(c, 0x0011E540, 0x00613E21);  // 00613E1C call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00613E21 add esp, 0x0C
    goto loc_00613CC0;  // 00613E24 jmp 0x00613CC0
}

// BroLvl_pianlupo_GetAI_DynArray_Resize_axis (0061E4D0): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait (2 times), the script interface's GScr_PlaySoundWithNotify ("PIA_E03L04_HAW_EveryoneOk"), Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetAI_DynArray_Resize_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061E4D0 push 0xFFFFFFFF
    Push(c, 0x354B90u);  // 0061E4D2 push 0x354B90
    c.eax = R32(c.fs_base);  // 0061E4D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061E4DD push eax
    W32(c.fs_base, c.esp);  // 0061E4DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0061E4E5 sub esp, 0x28
    Push(c, c.ebx);  // 0061E4E8 push ebx
    c.ebx = 0u;  // 0061E4E9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0061E4EB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0061E4EF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0061E4F3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 0061E4F7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 0061E4FC lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 0061E500 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0061E509);  // 0061E504 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0061E509 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0061E50D push eax
    c.ecx = c.esp + 0xCu;  // 0061E50E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061E512 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0061E513 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x0061E51E);  // 0061E518 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0061E51E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0061E521 lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0061E525 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0061E52E);  // 0061E529 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061E52E mov ecx, [esp+0x10]
    c.eax = 0u;  // 0061E532 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061E536 setnle al
    if (c.eax == c.ebx) goto loc_0061E64F;  // 0061E53B jz 0x0061E64F
    Push(c, c.ebp);  // 0061E541 push ebp
    Push(c, c.esi);  // 0061E542 push esi
    Push(c, c.edi);  // 0061E543 push edi
    c.edi = 0u;  // 0061E544 xor edi, edi
    c.esi = 0x1u;  // 0061E546 mov esi, 0x01
    goto loc_0061E550;  // 0061E54B jmp 0x0061E550
loc_0061E550:
    c.ebp = c.esi - 0x1u;  // 0061E550 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061E555 jnb 0x0061E560
        c.edx = R32(c.esp + 0x14u);  // 0061E557 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E55B lea eax, [edi+edx*1]
        goto loc_0061E575;  // 0061E55E jmp 0x0061E575
    }
    c.eax = c.esi + 0x3u;  // 0061E560 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E563 push eax
    Push(c, c.esi);  // 0061E564 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E565 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E56E);  // 0061E569 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E56E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E572 lea eax, [edi+ecx*1]
loc_0061E575:
    c.edx = R32(c.eax);  // 0061E575 mov edx, [eax]
    Push(c, c.edx);  // 0061E577 push edx
    c.eax = c.esp + 0x30u;  // 0061E578 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061E57C push eax
    CallAt(c, R32(0x922B20u), 0x0061E583);  // 0061E57D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061E583 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0061E585 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061E589 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0061E58C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061E590 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0061E593 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 0061E597 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0061E59B add esp, 0x08
    if (c.ebp < c.eax) {  // 0061E5A0 jnb 0x0061E5AB
        c.ecx = R32(c.esp + 0x14u);  // 0061E5A2 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0061E5A6 lea eax, [edi+ecx*1]
        goto loc_0061E5BF;  // 0061E5A9 jmp 0x0061E5BF
    }
    c.edx = c.esi + 0x3u;  // 0061E5AB lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061E5AE push edx
    Push(c, c.esi);  // 0061E5AF push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E5B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E5B9);  // 0061E5B4 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0061E5B9 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0061E5BD add eax, edi
loc_0061E5BF:
    c.ecx = R32(c.eax);  // 0061E5BF mov ecx, [eax]
    Push(c, c.ecx);  // 0061E5C1 push ecx
    CallAt(c, R32(0x922B90u), 0x0061E5C8);  // 0061E5C2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0061E5C8 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0061E5CB mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0061E5CF mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E5D3 add esp, 0x04
    if (c.ebp < c.eax) {  // 0061E5D8 jnb 0x0061E5E3
        c.edx = R32(c.esp + 0x14u);  // 0061E5DA mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E5DE lea eax, [edi+edx*1]
        goto loc_0061E5F8;  // 0061E5E1 jmp 0x0061E5F8
    }
    c.eax = c.esi + 0x3u;  // 0061E5E3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E5E6 push eax
    Push(c, c.esi);  // 0061E5E7 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E5E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E5F1);  // 0061E5EC call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E5F1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E5F5 lea eax, [edi+ecx*1]
loc_0061E5F8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0061E5F8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0061E5FC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0061E5FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061E602 push edx
    FstpF(c, c.esp + 0x14u);  // 0061E603 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0061E607 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061E60B push ecx
    Push(c, c.eax);  // 0061E60C push eax
    CallAt(c, R32(0x922558u), 0x0061E613);  // 0061E60D call [0x00922558]
    Push(c, 0x3FC00000u);  // 0061E613 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0061E618 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0061E623);  // 0061E61D call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0061E623 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0061E627 add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0061E62F);  // 0061E62A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 0061E62F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E633 add esp, 0x04
    c.esi = c.esi + 1u;  // 0061E636 inc esi
    c.eax = 0u;  // 0061E637 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061E639 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061E63C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061E641 setl al
    if (c.eax != c.ebx) goto loc_0061E550;  // 0061E646 jnz 0x0061E550
    c.edi = Pop(c);  // 0061E64C pop edi
    c.esi = Pop(c);  // 0061E64D pop esi
    c.ebp = Pop(c);  // 0061E64E pop ebp
loc_0061E64F:
    Push(c, 0x3F800000u);  // 0061E64F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0061E659);  // 0061E654 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061E659 add esp, 0x04
    Push(c, 0x8101E8u);  // 0061E65C push 0x8101E8
    c.ecx = c.esp + 0x8u;  // 0061E661 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0061E66A);  // 0061E665 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0061E66A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0061E66F mov eax, [eax+0x880]
    Push(c, c.ebx);  // 0061E675 push ebx
    Push(c, 0x87C3B29Fu);  // 0061E676 push 0x87C3B29F
    c.ecx = c.esp + 0xCu;  // 0061E67B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061E67F push ecx
    Push(c, c.eax);  // 0061E680 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0061E681 mov byte ptr [esp+0x44], 0x02
    CallAt(c, R32(0x92220Cu), 0x0061E68C);  // 0061E686 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061E68C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0061E68F lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0061E693 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0061E69C);  // 0061E697 call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0061E69C mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0061E6A2 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061E6AA pop ebx
    if (ua != ub) {  // 0061E6AB jz 0x0061E6B6
        Push(c, c.eax);  // 0061E6AD push eax
        CallAt(c, 0x002F5E10, 0x0061E6B3);  // 0061E6AE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061E6B3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0061E6B6 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0061E6BA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0061E6C1 add esp, 0x34
    return Ret(c);  // 0061E6C4 ret
}

// BroLvl_pianlupo_EndOn_WaitTill_ev5_bridge_ai_touch (00620980): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_GetEntArray ("ev5_bridge_ai_touch"), Scr_Wait, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsTouching, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_Free; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_WaitTill_ev5_bridge_ai_touch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00620980 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00620986 push 0xFFFFFFFF
    Push(c, 0x354E2Eu);  // 00620988 push 0x354E2E
    Push(c, c.eax);  // 0062098D push eax
    c.eax = R32(0x921F04u);  // 0062098E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00620993 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0062099A sub esp, 0x18
    Push(c, c.ebx);  // 0062099D push ebx
    Push(c, c.ebp);  // 0062099E push ebp
    c.ebx = 0u;  // 0062099F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006209A3 push esi
    Push(c, c.edi);  // 006209A4 push edi
    if (ua != ub) {  // 006209A5 jz 0x006209AC
        c.eax = c.eax + 0x4u;  // 006209A7 add eax, 0x04
        goto loc_006209AE;  // 006209AA jmp 0x006209AE
    }
    c.eax = 0u;  // 006209AC xor eax, eax
loc_006209AE:
    c.eax = R32(c.eax);  // 006209AE mov eax, [eax]
    Push(c, 0x39B02C64u);  // 006209B0 push 0x39B02C64
    Push(c, c.eax);  // 006209B5 push eax
    CallAt(c, R32(0x922188u), 0x006209BC);  // 006209B6 call [0x00922188]
    c.eax = R32(0x921F04u);  // 006209BC mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006209C1 add esp, 0x08
    if (c.eax != c.ebx) {  // 006209C6 jz 0x006209CD
        c.ecx = c.eax + 0x4u;  // 006209C8 lea ecx, [eax+0x04]
        goto loc_006209CF;  // 006209CB jmp 0x006209CF
    }
    c.ecx = 0u;  // 006209CD xor ecx, ecx
loc_006209CF:
    c.eax = 0x13667E49u;  // 006209CF mov eax, 0x13667E49
    Push(c, c.eax);  // 006209D4 push eax
    Push(c, c.ecx);  // 006209D5 push ecx
    c.ecx = R32(c.ecx);  // 006209D6 mov ecx, [ecx]
    c.eax = c.esp;  // 006209D8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006209DA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006209DE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006209E5);  // 006209E0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006209E5 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 006209E8 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006209EC mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006209F0 mov [esp+0x24], ebx
    Push(c, 0x810498u);  // 006209F4 push 0x810498
    c.ecx = c.esp + 0x14u;  // 006209F9 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 006209FD mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00620A06);  // 00620A01 call 0x0011EB50
    Push(c, c.ebx);  // 00620A06 push ebx
    Push(c, c.ebx);  // 00620A07 push ebx
    Push(c, c.ebx);  // 00620A08 push ebx
    c.edx = c.esp + 0x1Cu;  // 00620A09 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00620A0D push 0xD786B4C
    Push(c, c.edx);  // 00620A12 push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00620A13 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x00620A1E);  // 00620A18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00620A1E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00620A21 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00620A25 mov [esp+0x18], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00620A29 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00620A32);  // 00620A2D call 0x0011D640
loc_00620A32:
    Push(c, 0x3F000000u);  // 00620A32 push 0x3F000000
    W32(c.esp + 0x14u, c.ebx);  // 00620A37 mov [esp+0x14], ebx
    CallAt(c, 0x0011E4F0, 0x00620A40);  // 00620A3B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00620A40 add esp, 0x04
    Push(c, 0x83208Cu);  // 00620A43 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 00620A48 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00620A51);  // 00620A4C call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00620A51 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00620A55 push eax
    c.ecx = c.esp + 0x20u;  // 00620A56 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00620A5A push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00620A5B mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9223D0u), 0x00620A66);  // 00620A60 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00620A66 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00620A69 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00620A6D mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00620A76);  // 00620A71 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00620A76 mov ecx, [esp+0x24]
    c.eax = 0u;  // 00620A7A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00620A7E setnle al
    if (c.eax == c.ebx) goto loc_00620B28;  // 00620A83 jz 0x00620B28
    c.edi = 0u;  // 00620A89 xor edi, edi
    c.esi = 0x1u;  // 00620A8B mov esi, 0x01
loc_00620A90:
    c.ebp = c.esi - 0x1u;  // 00620A90 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00620A95 jnb 0x00620AA0
        c.edx = R32(c.esp + 0x1Cu);  // 00620A97 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00620A9B lea eax, [edi+edx*1]
        goto loc_00620AB5;  // 00620A9E jmp 0x00620AB5
    }
    c.eax = c.esi + 0x3u;  // 00620AA0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00620AA3 push eax
    Push(c, c.esi);  // 00620AA4 push esi
    c.ecx = c.esp + 0x24u;  // 00620AA5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00620AAE);  // 00620AA9 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00620AAE mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00620AB2 lea eax, [edi+ecx*1]
loc_00620AB5:
    c.eax = R32(c.eax);  // 00620AB5 mov eax, [eax]
    Push(c, c.eax);  // 00620AB7 push eax
    CallAt(c, R32(0x922210u), 0x00620ABE);  // 00620AB8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00620ABE add esp, 0x04
    if (c.eax == 0) goto loc_00620B02;  // 00620AC3 jz 0x00620B02
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00620AC9 jnb 0x00620AD4
        c.edx = R32(c.esp + 0x1Cu);  // 00620ACB mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00620ACF lea eax, [edi+edx*1]
        goto loc_00620AE9;  // 00620AD2 jmp 0x00620AE9
    }
    c.eax = c.esi + 0x3u;  // 00620AD4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00620AD7 push eax
    Push(c, c.esi);  // 00620AD8 push esi
    c.ecx = c.esp + 0x24u;  // 00620AD9 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00620AE2);  // 00620ADD call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00620AE2 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00620AE6 lea eax, [edi+ecx*1]
loc_00620AE9:
    c.edx = R32(c.esp + 0x18u);  // 00620AE9 mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 00620AED mov eax, [eax]
    Push(c, c.edx);  // 00620AEF push edx
    Push(c, c.eax);  // 00620AF0 push eax
    CallAt(c, R32(0x922530u), 0x00620AF7);  // 00620AF1 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00620AF7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00620B02;  // 00620AFC jz 0x00620B02
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 00620AFE inc [esp+0x10]
loc_00620B02:
    c.ecx = R32(c.esp + 0x24u);  // 00620B02 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 00620B06 inc esi
    c.edx = 0u;  // 00620B07 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00620B09 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00620B0C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00620B11 setl dl
    c.eax = c.edx;  // 00620B14 mov eax, edx
    if (c.eax != c.ebx) goto loc_00620A90;  // 00620B18 jnz 0x00620A90
    if (R32(c.esp + 0x10u) != c.ebx) goto loc_00620A32;  // 00620B22 jnz 0x00620A32
loc_00620B28:
    Push(c, c.ecx);  // 00620B28 push ecx
    c.ecx = c.esp;  // 00620B29 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00620B2B mov [esp+0x1C], esp
    Push(c, 0x810494u);  // 00620B2F push 0x810494
    CallAt(c, 0x0011EB50, 0x00620B39);  // 00620B34 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00620B39 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00620B3D push eax
    CallAt(c, 0x001AA3B0, 0x00620B43);  // 00620B3E call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00620B43 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00620B49 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00620B4F push eax
    Push(c, c.ecx);  // 00620B50 push ecx
    CallAt(c, R32(0x922618u), 0x00620B57);  // 00620B51 call [0x00922618]
    c.eax = R32(c.esp + 0x2Cu);  // 00620B57 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00620B5B add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00620B60 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00620B68 jz 0x00620B73
        Push(c, c.eax);  // 00620B6A push eax
        CallAt(c, 0x002F5E10, 0x00620B70);  // 00620B6B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00620B70 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00620B73 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00620B77 pop edi
    c.esi = Pop(c);  // 00620B78 pop esi
    c.ebp = Pop(c);  // 00620B79 pop ebp
    W32(c.fs_base, c.ecx);  // 00620B7A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00620B81 pop ebx
    c.esp = c.esp + 0x24u;  // 00620B82 add esp, 0x24
    return Ret(c);  // 00620B85 ret
}

// BroLvl_pianlupo_Wait_DynArray_Resize (006264F0): calls Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_GetInt_7e8, DynArray_Resize (2 times), the script interface's ScrActor_GetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, Scr_Free; in an SEH frame, its script strings released
void BroLvl_pianlupo_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006264F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006264F6 push 0xFFFFFFFF
    Push(c, 0x355357u);  // 006264F8 push 0x355357
    Push(c, c.eax);  // 006264FD push eax
    W32(c.fs_base, c.esp);  // 006264FE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00626505 push ebx
    Push(c, c.ebp);  // 00626506 push ebp
    Push(c, c.esi);  // 00626507 push esi
    Push(c, c.edi);  // 00626508 push edi
    c.ecx = R32(c.esp + 0x34u);  // 00626509 mov ecx, [esp+0x34]
    c.ebp = 0u;  // 0062650D xor ebp, ebp
    W32(c.esp + 0x34u, c.ecx);  // 0062650F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00626513 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00626520 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebp);  // 00626524 mov [esp+0x18], ebp
    if (EvenParity(ua & ub)) {  // 00626528 jnp 0x00626533
        Push(c, c.ecx);  // 0062652A push ecx
        CallAt(c, 0x0011E4F0, 0x00626530);  // 0062652B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00626530 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 00626533 mov edx, [esp+0x2C]
    c.ebx = R32(c.esp + 0x24u);  // 00626537 mov ebx, [esp+0x24]
    c.eax = 0u;  // 0062653B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0062653F setnle al
    if (c.eax == c.ebp) goto loc_0062666C;  // 00626544 jz 0x0062666C
    c.esi = 0x1u;  // 0062654A mov esi, 0x01
loc_00626550:
    c.ecx = R32(c.esp + 0x2Cu);  // 00626550 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 00626554 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00626559 jb 0x0062656D
        c.eax = c.esi + 0x3u;  // 0062655B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0062655E push eax
        Push(c, c.esi);  // 0062655F push esi
        c.ecx = c.esp + 0x2Cu;  // 00626560 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00626569);  // 00626564 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00626569 mov ebx, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 0062656D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00626570 mov eax, edi
    c.eax = R32(c.eax);  // 00626572 mov eax, [eax]
    Push(c, c.eax);  // 00626574 push eax
    CallAt(c, R32(0x922210u), 0x0062657B);  // 00626575 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0062657B add esp, 0x04
    if (c.eax == 0) goto loc_00626650;  // 00626580 jz 0x00626650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 00626586 mov al, byte ptr [esp+0x30]
    if ((c.eax & 0xFF) == 0x1u) {  // 0062658C jnz 0x006265EC
        c.ecx = R32(c.esp + 0x2Cu);  // 0062658E mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 00626592 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00626597 jb 0x006265AE
            c.ecx = c.esi + 0x3u;  // 00626599 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 0062659C push ecx
            Push(c, c.esi);  // 0062659D push esi
            c.ecx = c.esp + 0x2Cu;  // 0062659E lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006265A7);  // 006265A2 call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 006265A7 mov ebx, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006265AB lea edi, [ebx+ebp*1]
        }
        c.eax = c.edi;  // 006265AE mov eax, edi
        c.edx = R32(c.eax);  // 006265B0 mov edx, [eax]
        Push(c, c.edx);  // 006265B2 push edx
        CallAt(c, R32(0x922D10u), 0x006265B9);  // 006265B3 call [0x00922D10]
        c.esp = c.esp + 0x4u;  // 006265B9 add esp, 0x04
        if (c.eax == 0x1u) goto loc_00626650;  // 006265BF jz 0x00626650
        c.ecx = R32(c.esp + 0x2Cu);  // 006265C5 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006265C9 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006265CE jb 0x006265E5
            c.eax = c.esi + 0x3u;  // 006265D0 lea eax, [esi+0x03]
            Push(c, c.eax);  // 006265D3 push eax
            Push(c, c.esi);  // 006265D4 push esi
            c.ecx = c.esp + 0x2Cu;  // 006265D5 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006265DE);  // 006265D9 call 0x00015A90
            c.ebx = R32(c.esp + 0x24u);  // 006265DE mov ebx, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006265E2 lea edi, [ebx+ebp*1]
        }
        c.ecx = R32(c.edi);  // 006265E5 mov ecx, [edi]
        Push(c, 0x1u);  // 006265E7 push 0x01
        Push(c, c.ecx);  // 006265E9 push ecx
        goto loc_00626647;  // 006265EA jmp 0x00626647
    }
    if ((c.eax & 0xFF) != 0) goto loc_00626650;  // 006265EE jnz 0x00626650
    c.ecx = R32(c.esp + 0x2Cu);  // 006265F0 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006265F4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006265F9 jb 0x00626610
        c.edx = c.esi + 0x3u;  // 006265FB lea edx, [esi+0x03]
        Push(c, c.edx);  // 006265FE push edx
        Push(c, c.esi);  // 006265FF push esi
        c.ecx = c.esp + 0x2Cu;  // 00626600 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00626609);  // 00626604 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 00626609 mov ebx, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 0062660D lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 00626610 mov eax, edi
    c.eax = R32(c.eax);  // 00626612 mov eax, [eax]
    Push(c, c.eax);  // 00626614 push eax
    CallAt(c, R32(0x922D10u), 0x0062661B);  // 00626615 call [0x00922D10]
    c.esp = c.esp + 0x4u;  // 0062661B add esp, 0x04
    if (c.eax == 0) goto loc_00626650;  // 00626620 jz 0x00626650
    c.ecx = R32(c.esp + 0x2Cu);  // 00626622 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 00626626 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0062662B jb 0x00626642
        c.ecx = c.esi + 0x3u;  // 0062662D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00626630 push ecx
        Push(c, c.esi);  // 00626631 push esi
        c.ecx = c.esp + 0x2Cu;  // 00626632 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0062663B);  // 00626636 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 0062663B mov ebx, [esp+0x24]
        c.edi = c.ebx + c.ebp * 1;  // 0062663F lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00626642 mov edx, [edi]
    Push(c, 0x0u);  // 00626644 push 0x00
    Push(c, c.edx);  // 00626646 push edx
loc_00626647:
    CallAt(c, R32(0x922D14u), 0x0062664D);  // 00626647 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 0062664D add esp, 0x08
loc_00626650:
    c.edx = R32(c.esp + 0x2Cu);  // 00626650 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00626654 inc esi
    c.ecx = 0u;  // 00626655 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00626657 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0062665A add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0062665F setl cl
    c.eax = c.ecx;  // 00626662 mov eax, ecx
    if (c.eax != 0) goto loc_00626550;  // 00626666 jnz 0x00626550
loc_0062666C:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062666E mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00626676 jz 0x00626681
        Push(c, c.ebx);  // 00626678 push ebx
        CallAt(c, 0x002F5E10, 0x0062667E);  // 00626679 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062667E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00626681 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00626685 pop edi
    c.esi = Pop(c);  // 00626686 pop esi
    c.ebp = Pop(c);  // 00626687 pop ebp
    W32(c.fs_base, c.ecx);  // 00626688 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062668F pop ebx
    c.esp = c.esp + 0xCu;  // 00626690 add esp, 0x0C
    return Ret(c);  // 00626693 ret
}

// BroLvl_pianlupo_EndOnString_Wait_ev5_mg_end (0062BEF0): calls Scr_EndOnString ("ev5_mg end"), Scr_Wait (2 times), the script interface's GScr_GetEntArray ("ev5_mg2_spawner"), the script interface's 0x176B0, the script interface's GScr_IsSentient, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrEnt_SetTargetname ("ev_mg2_guy"), the script interface's Actor_SetAllowedStances, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOnString_Wait_ev5_mg_end(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0062BEF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062BEF6 push 0xFFFFFFFF
    Push(c, 0x355957u);  // 0062BEF8 push 0x355957
    Push(c, c.eax);  // 0062BEFD push eax
    c.eax = R32(0x921F04u);  // 0062BEFE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0062BF03 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0062BF0A sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 0062BF0F push ebx
    Push(c, c.esi);  // 0062BF10 push esi
    if (ua != 0) {  // 0062BF11 jz 0x0062BF18
        c.eax = c.eax + 0x4u;  // 0062BF13 add eax, 0x04
        goto loc_0062BF1A;  // 0062BF16 jmp 0x0062BF1A
    }
    c.eax = 0u;  // 0062BF18 xor eax, eax
loc_0062BF1A:
    c.eax = R32(c.eax);  // 0062BF1A mov eax, [eax]
    Push(c, 0x80ED04u);  // 0062BF1C push 0x80ED04
    Push(c, c.ecx);  // 0062BF21 push ecx
    c.ecx = c.esp;  // 0062BF22 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BF24 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 0062BF28 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x0062BF2F);  // 0062BF2A call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0062BF2F add esp, 0x08
    c.ebx = 0x1u;  // 0062BF32 mov ebx, 0x01
    goto loc_0062BF40;  // 0062BF37 jmp 0x0062BF40
loc_0062BF40:
    c.eax = R32(0x921F04u);  // 0062BF40 mov eax, [0x00921F04]
    if (uint32_t(R8(c.eax + 0x994u)) != (c.ebx & 0xFF)) {  // 0062BF4B jz 0x0062BF55
        if (uint32_t(R8(c.eax + 0x934u)) != (c.ebx & 0xFF)) goto loc_0062BF64;  // 0062BF53 jnz 0x0062BF64
    }
    Push(c, 0x3F000000u);  // 0062BF55 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0062BF5F);  // 0062BF5A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BF5F add esp, 0x04
    goto loc_0062BF40;  // 0062BF62 jmp 0x0062BF40
loc_0062BF64:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x91Cu)));  // 0062BF64 cvtsi2ss xmm0, [eax+0x91C]
    Push(c, c.ecx);  // 0062BF6C push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0062BF6D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062BF77);  // 0062BF72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BF77 add esp, 0x04
    Push(c, 0x810DF8u);  // 0062BF7A push 0x810DF8
    c.ecx = c.esp + 0xCu;  // 0062BF7F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BF88);  // 0062BF83 call 0x0011EB50
    Push(c, 0x0u);  // 0062BF88 push 0x00
    Push(c, 0x0u);  // 0062BF8A push 0x00
    Push(c, 0x0u);  // 0062BF8C push 0x00
    c.ecx = c.esp + 0x14u;  // 0062BF8E lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062BF92 push 0xD786B4C
    Push(c, c.ecx);  // 0062BF97 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 0062BF98 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062BFA6);  // 0062BFA0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062BFA6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0062BFA9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0062BFAD mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BFAF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BFBC);  // 0062BFB7 call 0x0011D640
    Push(c, 0x32u);  // 0062BFBC push 0x32
    Push(c, c.esi);  // 0062BFBE push esi
    CallAt(c, R32(0x922B8Cu), 0x0062BFC5);  // 0062BFBF call [0x00922B8C]
    Push(c, c.esi);  // 0062BFC5 push esi
    CallAt(c, R32(0x922220u), 0x0062BFCC);  // 0062BFC6 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 0062BFCC add esp, 0x0C
    if (c.eax != 0) goto loc_0062C0E6;  // 0062BFD1 jnz 0x0062C0E6
    Push(c, c.eax);  // 0062BFD7 push eax
    Push(c, c.esi);  // 0062BFD8 push esi
    CallAt(c, R32(0x922520u), 0x0062BFDF);  // 0062BFD9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062BFDF add esp, 0x08
    Push(c, 0x7F6000u);  // 0062BFE2 push 0x7F6000
    Push(c, c.ecx);  // 0062BFE7 push ecx
    c.esi = c.eax;  // 0062BFE8 mov esi, eax
    c.eax = c.esp;  // 0062BFEA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BFEC mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0062BFF0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062BFF7);  // 0062BFF2 call 0x0011E750
    Push(c, 0x40800000u);  // 0062BFF7 push 0x40800000
    Push(c, c.esi);  // 0062BFFC push esi
    CallAt(c, R32(0x922DF4u), 0x0062C003);  // 0062BFFD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062C003 push 0x461C4000
    Push(c, c.esi);  // 0062C008 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062C00F);  // 0062C009 call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 0062C00F add esp, 0x18
    Push(c, 0x810DECu);  // 0062C012 push 0x810DEC
    c.ecx = c.esp + 0xCu;  // 0062C017 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062C020);  // 0062C01B call 0x0011EB50
    Push(c, c.ecx);  // 0062C020 push ecx
    c.edx = c.esp + 0xCu;  // 0062C021 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0062C025 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062C027 mov [esp+0x10], esp
    Push(c, c.edx);  // 0062C02B push edx
    W32(c.esp + 0x20u, c.ebx);  // 0062C02C mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x0062C035);  // 0062C030 call 0x0011D5E0
    Push(c, c.esi);  // 0062C035 push esi
    CallAt(c, R32(0x922B54u), 0x0062C03C);  // 0062C036 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0062C03C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0062C03F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062C043 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062C050);  // 0062C04B call 0x0011D640
    Push(c, 0x70B89A4u);  // 0062C050 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062C055 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062C05A push 0x70B89A4
    Push(c, c.esi);  // 0062C05F push esi
    CallAt(c, R32(0x922710u), 0x0062C066);  // 0062C060 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062C066 mov eax, [0x00921F04]
    W32(c.eax + 0x888u, c.esi);  // 0062C06B mov [eax+0x888], esi
    c.ecx = R32(0x921F04u);  // 0062C071 mov ecx, [0x00921F04]
    Push(c, 0xCu);  // 0062C077 push 0x0C
    W8(c.ecx + 0x934u, uint8_t((c.ebx & 0xFF)));  // 0062C079 mov byte ptr [ecx+0x934], bl
    CallAt(c, R32(0x922928u), 0x0062C085);  // 0062C07F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0062C085 add esp, 0x14
    if (c.eax != 0) {  // 0062C08A jz 0x0062C09E
        W32(c.eax, 0x7F5BA0u);  // 0062C08C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F510u);  // 0062C092 mov dword ptr [eax+0x04], 0x60F510
        W32(c.eax + 0x8u, c.esi);  // 0062C099 mov [eax+0x08], esi
        goto loc_0062C0A0;  // 0062C09C jmp 0x0062C0A0
    }
    c.eax = 0u;  // 0062C09E xor eax, eax
loc_0062C0A0:
    Push(c, 0x0u);  // 0062C0A0 push 0x00
    Push(c, c.eax);  // 0062C0A2 push eax
    Push(c, c.esi);  // 0062C0A3 push esi
    Push(c, 0x0u);  // 0062C0A4 push 0x00
    Push(c, 0x0u);  // 0062C0A6 push 0x00
    Push(c, 0x0u);  // 0062C0A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C0B0);  // 0062C0AA call [0x0092216C]
    Push(c, 0xCu);  // 0062C0B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062C0B8);  // 0062C0B2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062C0B8 add esp, 0x1C
    if (c.eax != 0) {  // 0062C0BD jz 0x0062C0D1
        W32(c.eax, 0x7F5BA0u);  // 0062C0BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620E20u);  // 0062C0C5 mov dword ptr [eax+0x04], 0x620E20
        W32(c.eax + 0x8u, c.esi);  // 0062C0CC mov [eax+0x08], esi
        goto loc_0062C0D3;  // 0062C0CF jmp 0x0062C0D3
    }
    c.eax = 0u;  // 0062C0D1 xor eax, eax
loc_0062C0D3:
    Push(c, 0x0u);  // 0062C0D3 push 0x00
    Push(c, c.eax);  // 0062C0D5 push eax
    Push(c, c.esi);  // 0062C0D6 push esi
    Push(c, 0x0u);  // 0062C0D7 push 0x00
    Push(c, 0x0u);  // 0062C0D9 push 0x00
    Push(c, 0x0u);  // 0062C0DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062C0E3);  // 0062C0DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062C0E3 add esp, 0x18
loc_0062C0E6:
    c.ecx = R32(c.esp + 0x10u);  // 0062C0E6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062C0EA pop esi
    W32(c.fs_base, c.ecx);  // 0062C0EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062C0F2 pop ebx
    c.esp = c.esp + 0x14u;  // 0062C0F3 add esp, 0x14
    return Ret(c);  // 0062C0F6 ret
}

// BroLvl_pianlupo_Event8Mortars (00632F10): calls Scr_GetEntArray ("ev8_very_far_mortars"), Scr_GetEntArray ("ev8_close_mortars"), the script interface's GScr_GetEntArray ("ev8_guys_flying_trig_real", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetEntArray ("ev8_make_guys_fly_trig", "trigger"), ScrWait_NotifyName, Scr_StartThread_ent_arrent_hash_hash_PROLOGUE (2 times), Scr_Free (2 times); sets to 1 the bytes +0x38, +0x34, +0x34, +0x34, +0x34 of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoop; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event8Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632F10 push 0xFFFFFFFF
    Push(c, 0x356241u);  // 00632F12 push 0x356241
    c.eax = R32(c.fs_base);  // 00632F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00632F1D push eax
    W32(c.fs_base, c.esp);  // 00632F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00632F25 sub esp, 0x24
    Push(c, c.ebx);  // 00632F28 push ebx
    c.ebx = 0u;  // 00632F29 xor ebx, ebx
    Push(c, c.esi);  // 00632F2B push esi
    W32(c.esp + 0x20u, c.ebx);  // 00632F2C mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00632F30 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00632F34 mov [esp+0x28], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00632F38 mov [esp+0x34], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00632F3C mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00632F40 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00632F44 mov [esp+0x1C], ebx
    Push(c, 0x811550u);  // 00632F48 push 0x811550
    c.ecx = c.esp + 0xCu;  // 00632F4D lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00632F51 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x00632F5B);  // 00632F56 call 0x0011EB50
    Push(c, c.ebx);  // 00632F5B push ebx
    c.ecx = c.esp + 0x24u;  // 00632F5C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00632F60 push ecx
    c.eax = 0xD786B4Cu;  // 00632F61 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632F66 push eax
    c.edx = c.esp + 0x14u;  // 00632F67 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00632F6B push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00632F6C mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x00632F76);  // 00632F71 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00632F76 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00632F79 lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00632F7D mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00632F87);  // 00632F82 call 0x0011D640
    Push(c, 0x81153Cu);  // 00632F87 push 0x81153C
    c.ecx = c.esp + 0xCu;  // 00632F8C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00632F95);  // 00632F90 call 0x0011EB50
    Push(c, c.ebx);  // 00632F95 push ebx
    c.ecx = c.esp + 0x18u;  // 00632F96 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00632F9A push ecx
    c.eax = 0xD786B4Cu;  // 00632F9B mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632FA0 push eax
    c.edx = c.esp + 0x14u;  // 00632FA1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00632FA5 push edx
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00632FA6 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011F5D0, 0x00632FB0);  // 00632FAB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00632FB0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00632FB3 lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00632FB7 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00632FC1);  // 00632FBC call 0x0011D640
    Push(c, 0x811520u);  // 00632FC1 push 0x811520
    c.ecx = c.esp + 0xCu;  // 00632FC6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00632FCF);  // 00632FCA call 0x0011EB50
    Push(c, 0x83AA58u);  // 00632FCF push 0x83AA58
    Push(c, c.ecx);  // 00632FD4 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00632FD5 mov [esp+0x14], esp
    c.esi = c.esp;  // 00632FD9 mov esi, esp
    Push(c, c.ebx);  // 00632FDB push ebx
    Push(c, c.ebx);  // 00632FDC push ebx
    Push(c, c.ebx);  // 00632FDD push ebx
    c.eax = c.esp + 0x1Cu;  // 00632FDE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00632FE2 push 0xD786B4C
    Push(c, c.eax);  // 00632FE7 push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00632FE8 mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x00632FF3);  // 00632FED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00632FF3 add esp, 0x14
    W32(c.esi, c.eax);  // 00632FF6 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00632FFD);  // 00632FF8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00632FFD add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00633000 lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00633004 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x0063300E);  // 00633009 call 0x0011D640
    Push(c, 0x811508u);  // 0063300E push 0x811508
    c.ecx = c.esp + 0xCu;  // 00633013 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063301C);  // 00633017 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0063301C push 0x83AA58
    Push(c, c.ecx);  // 00633021 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00633022 mov [esp+0x14], esp
    c.esi = c.esp;  // 00633026 mov esi, esp
    Push(c, c.ebx);  // 00633028 push ebx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 00633029 mov byte ptr [esp+0x40], 0x05
    Push(c, c.ebx);  // 0063302E push ebx
    Push(c, c.ebx);  // 0063302F push ebx
    c.ecx = c.esp + 0x1Cu;  // 00633030 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00633034 push 0xD786B4C
    Push(c, c.ecx);  // 00633039 push ecx
    CallAt(c, R32(0x9221C4u), 0x00633040);  // 0063303A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00633040 add esp, 0x14
    W32(c.esi, c.eax);  // 00633043 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0063304A);  // 00633045 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063304A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0063304D lea ecx, [esp+0x08]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00633051 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x0063305B);  // 00633056 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063305B mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00633062 jz 0x00633069
        c.ecx = c.eax + 0x4u;  // 00633064 lea ecx, [eax+0x04]
        goto loc_0063306B;  // 00633067 jmp 0x0063306B
    }
    c.ecx = 0u;  // 00633069 xor ecx, ecx
loc_0063306B:
    c.edx = c.esp + 0x8u;  // 0063306B lea edx, [esp+0x08]
    Push(c, c.edx);  // 0063306F push edx
    c.eax = c.esp + 0x10u;  // 00633070 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00633074 push eax
    c.edx = c.esp + 0x28u;  // 00633075 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00633079 push edx
    Push(c, c.ecx);  // 0063307A push ecx
    c.ecx = R32(c.ecx);  // 0063307B mov ecx, [ecx]
    c.eax = c.esp;  // 0063307D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063307F mov [esp+0x20], esp
    Push(c, 0x170A90u);  // 00633083 push 0x170A90
    Push(c, c.ebx);  // 00633088 push ebx
    Push(c, c.ebx);  // 00633089 push ebx
    Push(c, c.ebx);  // 0063308A push ebx
    Push(c, c.ebx);  // 0063308B push ebx
    W32(c.esp + 0x2Cu, 0xC90EB997u);  // 0063308C mov dword ptr [esp+0x2C], 0xC90EB997
    W32(c.esp + 0x30u, 0x13D37340u);  // 00633094 mov dword ptr [esp+0x30], 0x13D37340
    W32(c.eax, c.ecx);  // 0063309C mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006330A3);  // 0063309E call 0x0045DEF0
    c.eax = R32(0x921F04u);  // 006330A3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 006330A8 add esp, 0x24
    if (c.eax != c.ebx) {  // 006330AD jz 0x006330B4
        c.ecx = c.eax + 0x4u;  // 006330AF lea ecx, [eax+0x04]
        goto loc_006330B6;  // 006330B2 jmp 0x006330B6
    }
    c.ecx = 0u;  // 006330B4 xor ecx, ecx
loc_006330B6:
    c.edx = c.esp + 0xCu;  // 006330B6 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006330BA push edx
    c.eax = c.esp + 0xCu;  // 006330BB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006330BF push eax
    c.edx = c.esp + 0x1Cu;  // 006330C0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006330C4 push edx
    Push(c, c.ecx);  // 006330C5 push ecx
    c.ecx = R32(c.ecx);  // 006330C6 mov ecx, [ecx]
    c.eax = c.esp;  // 006330C8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006330CA mov [esp+0x20], esp
    Push(c, 0x170A90u);  // 006330CE push 0x170A90
    Push(c, c.ebx);  // 006330D3 push ebx
    Push(c, c.ebx);  // 006330D4 push ebx
    Push(c, c.ebx);  // 006330D5 push ebx
    Push(c, c.ebx);  // 006330D6 push ebx
    W32(c.esp + 0x30u, 0x5ADF6764u);  // 006330D7 mov dword ptr [esp+0x30], 0x5ADF6764
    W32(c.esp + 0x2Cu, 0xEC0FCFFBu);  // 006330DF mov dword ptr [esp+0x2C], 0xEC0FCFFB
    W32(c.eax, c.ecx);  // 006330E7 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x006330EE);  // 006330E9 call 0x0045DEF0
    c.eax = R32(c.esp + 0x38u);  // 006330EE mov eax, [esp+0x38]
    c.esp = c.esp + 0x24u;  // 006330F2 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006330F7 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 006330FB jz 0x00633106
        Push(c, c.eax);  // 006330FD push eax
        CallAt(c, 0x002F5E10, 0x00633103);  // 006330FE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633103 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00633106 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0063310C mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 00633114 jz 0x0063311F
        Push(c, c.eax);  // 00633116 push eax
        CallAt(c, 0x002F5E10, 0x0063311C);  // 00633117 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063311C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0063311F mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 00633123 pop esi
    W32(c.fs_base, c.ecx);  // 00633124 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063312B pop ebx
    c.esp = c.esp + 0x30u;  // 0063312C add esp, 0x30
    return Ret(c);  // 0063312F ret
}

// BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning (006365AD): calls DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_TAC_11_SpreadOutF"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_DEN_Watchout"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_DEN_BLO_Watchthatf"), the script interface's GScr_GetEntArray ("ev5_ruins_spawn_trig1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; threads of BroLvl_piano_lupo_Event5RuinsWave2Trigger; in an SEH frame, its script strings released
void BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 006365AD lea ecx, [ecx]
loc_006365B0:
    c.ebp = c.edi - 0x1u;  // 006365B0 lea ebp, [edi-0x01]
    if (c.ebp < c.ecx) {  // 006365B5 jnb 0x006365BF
        c.eax = R32(c.esp + 0x1Cu);  // 006365B7 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebx;  // 006365BB add eax, ebx
        goto loc_006365D4;  // 006365BD jmp 0x006365D4
    }
    c.ecx = c.edi + 0x3u;  // 006365BF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 006365C2 push ecx
    Push(c, c.edi);  // 006365C3 push edi
    c.ecx = c.esp + 0x24u;  // 006365C4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006365CD);  // 006365C8 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006365CD mov edx, [esp+0x1C]
    c.eax = c.ebx + c.edx * 1;  // 006365D1 lea eax, [ebx+edx*1]
loc_006365D4:
    c.eax = R32(c.eax);  // 006365D4 mov eax, [eax]
    Push(c, 0x0u);  // 006365D6 push 0x00
    Push(c, c.eax);  // 006365D8 push eax
    CallAt(c, R32(0x922520u), 0x006365DF);  // 006365D9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006365DF add esp, 0x08
    Push(c, 0x7F6000u);  // 006365E2 push 0x7F6000
    Push(c, c.ecx);  // 006365E7 push ecx
    c.esi = c.eax;  // 006365E8 mov esi, eax
    c.eax = c.esp;  // 006365EA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006365EC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006365F0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006365F7);  // 006365F2 call 0x0011E750
    Push(c, 0x40800000u);  // 006365F7 push 0x40800000
    Push(c, c.esi);  // 006365FC push esi
    CallAt(c, R32(0x922DF4u), 0x00636603);  // 006365FD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00636603 push 0x461C4000
    Push(c, c.esi);  // 00636608 push esi
    CallAt(c, R32(0x922D0Cu), 0x0063660F);  // 00636609 call [0x00922D0C]
    c.eax = R32(c.esp + 0x3Cu);  // 0063660F mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00636613 add esp, 0x18
    if (c.ebp < c.eax) {  // 00636618 jnb 0x00636623
        c.eax = R32(c.esp + 0x1Cu);  // 0063661A mov eax, [esp+0x1C]
        c.ebp = c.ebx + c.eax * 1;  // 0063661E lea ebp, [ebx+eax*1]
        goto loc_00636638;  // 00636621 jmp 0x00636638
    }
    c.ecx = c.edi + 0x3u;  // 00636623 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00636626 push ecx
    Push(c, c.edi);  // 00636627 push edi
    c.ecx = c.esp + 0x24u;  // 00636628 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00636631);  // 0063662C call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00636631 mov edx, [esp+0x1C]
    c.ebp = c.ebx + c.edx * 1;  // 00636635 lea ebp, [ebx+edx*1]
loc_00636638:
    Push(c, 0x10u);  // 00636638 push 0x10
    CallAt(c, R32(0x922928u), 0x00636640);  // 0063663A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636640 add esp, 0x04
    if (c.eax != 0) {  // 00636645 jz 0x0063665F
        W32(c.eax, 0x7F4A28u);  // 00636647 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x613800u);  // 0063664D mov dword ptr [eax+0x04], 0x613800
        W32(c.eax + 0x8u, c.esi);  // 00636654 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 00636657 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0063665A mov [eax+0x0C], ecx
        goto loc_00636661;  // 0063665D jmp 0x00636661
    }
    c.eax = 0u;  // 0063665F xor eax, eax
loc_00636661:
    Push(c, 0x0u);  // 00636661 push 0x00
    Push(c, c.eax);  // 00636663 push eax
    Push(c, c.esi);  // 00636664 push esi
    Push(c, 0x0u);  // 00636665 push 0x00
    Push(c, 0x0u);  // 00636667 push 0x00
    Push(c, 0x0u);  // 00636669 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636671);  // 0063666B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 00636671 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00636675 add esp, 0x18
    c.edi = c.edi + 1u;  // 00636678 inc edi
    c.eax = 0u;  // 00636679 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 0063667B add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 0063667E lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00636683 setl al
    if (c.eax != 0) goto loc_006365B0;  // 00636688 jnz 0x006365B0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0063668E or ebp, 0xFFFFFFFF
    c.ebx = 0u;  // 00636691 xor ebx, ebx
    Push(c, 0x40400000u);  // 00636693 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063669D);  // 00636698 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063669D add esp, 0x04
    Push(c, 0x811654u);  // 006366A0 push 0x811654
    c.ecx = c.esp + 0x14u;  // 006366A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006366AE);  // 006366A9 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006366AE mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 006366B3 mov eax, [eax+0x854]
    Push(c, c.ebx);  // 006366B9 push ebx
    Push(c, c.ebx);  // 006366BA push ebx
    c.ecx = c.esp + 0x18u;  // 006366BB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006366BF push ecx
    Push(c, c.eax);  // 006366C0 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006366C1 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x92220Cu), 0x006366CC);  // 006366C6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006366CC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006366CF lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006366D3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006366DD);  // 006366D8 call 0x0011D640
    Push(c, 0x40400000u);  // 006366DD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006366E7);  // 006366E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006366E7 add esp, 0x04
    Push(c, 0x81163Cu);  // 006366EA push 0x81163C
    c.ecx = c.esp + 0x14u;  // 006366EF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006366F8);  // 006366F3 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006366F8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006366FE mov eax, [edx+0x880]
    Push(c, c.ebx);  // 00636704 push ebx
    Push(c, c.ebx);  // 00636705 push ebx
    c.ecx = c.esp + 0x18u;  // 00636706 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063670A push ecx
    Push(c, c.eax);  // 0063670B push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0063670C mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x92220Cu), 0x00636717);  // 00636711 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00636717 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0063671A lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0063671E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00636728);  // 00636723 call 0x0011D640
    Push(c, 0x40A00000u);  // 00636728 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00636732);  // 0063672D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00636732 add esp, 0x04
    Push(c, 0x811624u);  // 00636735 push 0x811624
    c.ecx = c.esp + 0x14u;  // 0063673A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00636743);  // 0063673E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00636743 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00636749 mov eax, [edx+0x960]
    Push(c, c.ebx);  // 0063674F push ebx
    Push(c, c.ebx);  // 00636750 push ebx
    c.ecx = c.esp + 0x18u;  // 00636751 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00636755 push ecx
    Push(c, c.eax);  // 00636756 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00636757 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x92220Cu), 0x00636762);  // 0063675C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00636762 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00636765 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00636769 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00636773);  // 0063676E call 0x0011D640
    Push(c, 0x80E3CCu);  // 00636773 push 0x80E3CC
    c.ecx = c.esp + 0x18u;  // 00636778 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00636781);  // 0063677C call 0x0011EB50
    Push(c, c.ebx);  // 00636781 push ebx
    Push(c, c.ebx);  // 00636782 push ebx
    Push(c, c.ebx);  // 00636783 push ebx
    c.edx = c.esp + 0x20u;  // 00636784 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00636788 push 0xD786B4C
    Push(c, c.edx);  // 0063678D push edx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0063678E mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221C4u), 0x00636799);  // 00636793 call [0x009221C4]
    Push(c, 0xCu);  // 00636799 push 0x0C
    c.esi = c.eax;  // 0063679B mov esi, eax
    CallAt(c, R32(0x922928u), 0x006367A3);  // 0063679D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006367A3 add esp, 0x18
    if (c.eax != c.ebx) {  // 006367A8 jz 0x006367BC
        W32(c.eax, 0x7F5BA0u);  // 006367AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006367B0 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006367B7 mov [eax+0x08], esi
        goto loc_006367BE;  // 006367BA jmp 0x006367BE
    }
    c.eax = 0u;  // 006367BC xor eax, eax
loc_006367BE:
    Push(c, c.ebx);  // 006367BE push ebx
    Push(c, c.eax);  // 006367BF push eax
    Push(c, c.esi);  // 006367C0 push esi
    Push(c, c.ebx);  // 006367C1 push ebx
    Push(c, c.ebx);  // 006367C2 push ebx
    Push(c, c.ebx);  // 006367C3 push ebx
    CallAt(c, R32(0x92216Cu), 0x006367CA);  // 006367C4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006367CA add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006367CD lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006367D1 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006367DB);  // 006367D6 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006367DB mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.ebp);  // 006367E1 mov [esp+0x30], ebp
    if (ua != ub) {  // 006367E5 jz 0x006367F0
        Push(c, c.eax);  // 006367E7 push eax
        CallAt(c, 0x002F5E10, 0x006367ED);  // 006367E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006367ED add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006367F0 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006367F4 pop edi
    c.esi = Pop(c);  // 006367F5 pop esi
    c.ebp = Pop(c);  // 006367F6 pop ebp
    W32(c.fs_base, c.ecx);  // 006367F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006367FE pop ebx
    c.esp = c.esp + 0x24u;  // 006367FF add esp, 0x24
    return Ret(c);  // 00636802 ret
}

// BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini (00642C70): calls the script interface's Scr_EndOn, StringMap_Index_PROLOGUE_461120 ("tracer_flak_distant_mini"), Scr_GetEntArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_hash_PIANLUPO, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x48 of an object it holds (the level object for a notify); threads of BroScr_SpawnLoopSoundOrigin; in an SEH frame, its script strings released
void BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00642C70 push 0xFFFFFFFF
    Push(c, 0x357259u);  // 00642C72 push 0x357259
    c.eax = R32(c.fs_base);  // 00642C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00642C7D push eax
    W32(c.fs_base, c.esp);  // 00642C7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00642C85 sub esp, 0x2C
    Push(c, c.ebx);  // 00642C88 push ebx
    Push(c, c.esi);  // 00642C89 push esi
    Push(c, c.edi);  // 00642C8A push edi
    c.eax = R32(c.esp + 0x4Cu);  // 00642C8B mov eax, [esp+0x4C]
    c.ebx = 0u;  // 00642C8F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, c.ebx);  // 00642C93 mov [esp+0x40], ebx
    if (ua == ub) goto loc_00642E12;  // 00642C97 jz 0x00642E12
    c.eax = R32(0x921F04u);  // 00642C9D mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00642CA4 jz 0x00642CAB
        c.eax = c.eax + 0x4u;  // 00642CA6 add eax, 0x04
        goto loc_00642CAD;  // 00642CA9 jmp 0x00642CAD
    }
    c.eax = 0u;  // 00642CAB xor eax, eax
loc_00642CAD:
    c.ecx = R32(c.esp + 0x68u);  // 00642CAD mov ecx, [esp+0x68]
    c.eax = R32(c.eax);  // 00642CB1 mov eax, [eax]
    Push(c, c.ecx);  // 00642CB3 push ecx
    Push(c, c.eax);  // 00642CB4 push eax
    CallAt(c, R32(0x922188u), 0x00642CBB);  // 00642CB5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00642CBB add esp, 0x08
    W32(c.esp + 0x14u, c.ebx);  // 00642CBE mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00642CC2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00642CC6 mov [esp+0x1C], ebx
    c.ecx = R32(0x921F04u);  // 00642CCA mov ecx, [0x00921F04]
    Push(c, 0x81238Cu);  // 00642CD0 push 0x81238C
    c.edx = c.esp + 0x10u;  // 00642CD5 lea edx, [esp+0x10]
    c.edi = 0x856FEC1Cu;  // 00642CD9 mov edi, 0x856FEC1C
    Push(c, c.edx);  // 00642CDE push edx
    c.ecx = c.ecx + 0x57Cu;  // 00642CDF add ecx, 0x57C
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00642CE5 mov byte ptr [esp+0x48], 0x01
    W32(c.esp + 0x14u, c.edi);  // 00642CEA mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x00642CF3);  // 00642CEE call 0x00461120
    c.ecx = c.eax;  // 00642CF3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00642CFA);  // 00642CF5 call 0x0011DD20
    Push(c, c.ebx);  // 00642CFA push ebx
    c.ecx = c.esp + 0x18u;  // 00642CFB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00642CFF push ecx
    c.eax = 0xD786B4Cu;  // 00642D00 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00642D05 push eax
    c.edx = c.esp + 0x58u;  // 00642D06 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00642D0A push edx
    CallAt(c, 0x0011F5D0, 0x00642D10);  // 00642D0B call 0x0011F5D0
    c.eax = R32(c.esp + 0x28u);  // 00642D10 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00642D14 add esp, 0x10
    if (c.eax == c.ebx) goto loc_00642DFD;  // 00642D19 jz 0x00642DFD
    c.ecx = R32(c.esp + 0x1Cu);  // 00642D1F mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00642D23 xor eax, eax
    c.esi = 0u;  // 00642D25 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00642D29 setnle al
    if (c.eax == c.ebx) goto loc_00642DFD;  // 00642D2E jz 0x00642DFD
    W32(c.esp + 0xCu, c.edi);  // 00642D34 mov [esp+0x0C], edi
    goto loc_00642D40;  // 00642D38 jmp 0x00642D40
loc_00642D40:
    c.eax = R32(0x921F04u);  // 00642D40 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00642D47 jz 0x00642D4E
        c.edi = c.eax + 0x4u;  // 00642D49 lea edi, [eax+0x04]
        goto loc_00642D50;  // 00642D4C jmp 0x00642D50
    }
    c.edi = 0u;  // 00642D4E xor edi, edi
loc_00642D50:
    if (c.esi < c.ecx) {  // 00642D52 jnb 0x00642D5D
        c.eax = R32(c.esp + 0x14u);  // 00642D54 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 00642D58 lea eax, [eax+esi*4]
        goto loc_00642D75;  // 00642D5B jmp 0x00642D75
    }
    c.eax = c.esi + 0x1u;  // 00642D5D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00642D60 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00642D63 push ecx
    Push(c, c.eax);  // 00642D64 push eax
    c.ecx = c.esp + 0x1Cu;  // 00642D65 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00642D6E);  // 00642D69 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00642D6E mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 00642D72 lea eax, [edx+esi*4]
loc_00642D75:
    c.eax = R32(c.eax);  // 00642D75 mov eax, [eax]
    Push(c, c.eax);  // 00642D77 push eax
    c.ecx = c.esp + 0x30u;  // 00642D78 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00642D7C push ecx
    CallAt(c, R32(0x922B20u), 0x00642D83);  // 00642D7D call [0x00922B20]
    c.edx = R32(c.eax);  // 00642D83 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00642D85 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00642D88 add esp, 0x08
    W32(c.esp + 0x20u, c.edx);  // 00642D8B mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 00642D8F mov edx, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00642D92 mov [esp+0x24], ecx
    c.eax = c.esp + 0x68u;  // 00642D96 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642D9A push eax
    W32(c.esp + 0x2Cu, c.edx);  // 00642D9B mov [esp+0x2C], edx
    c.ecx = c.esp + 0x68u;  // 00642D9F lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00642DA3 push ecx
    c.edx = c.esp + 0x68u;  // 00642DA4 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00642DA8 push edx
    c.eax = c.esp + 0x68u;  // 00642DA9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642DAD push eax
    c.ecx = c.esp + 0x68u;  // 00642DAE lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00642DB2 push ecx
    c.edx = c.esp + 0x68u;  // 00642DB3 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00642DB7 push edx
    c.eax = c.esp + 0x68u;  // 00642DB8 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00642DBC push eax
    c.ecx = c.esp + 0x3Cu;  // 00642DBD lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00642DC1 push ecx
    c.edx = c.esp + 0x2Cu;  // 00642DC2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00642DC6 push edx
    Push(c, c.ecx);  // 00642DC7 push ecx
    c.ecx = R32(c.edi);  // 00642DC8 mov ecx, [edi]
    c.eax = c.esp;  // 00642DCA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00642DCC mov [esp+0x38], esp
    Push(c, 0x1653B0u);  // 00642DD0 push 0x1653B0
    Push(c, c.ebx);  // 00642DD5 push ebx
    Push(c, c.ebx);  // 00642DD6 push ebx
    Push(c, c.ebx);  // 00642DD7 push ebx
    Push(c, c.ebx);  // 00642DD8 push ebx
    W32(c.eax, c.ecx);  // 00642DD9 mov [eax], ecx
    CallAt(c, 0x00660510, 0x00642DE0);  // 00642DDB call 0x00660510
    Push(c, c.ebx);  // 00642DE0 push ebx
    CallAt(c, 0x0011E540, 0x00642DE6);  // 00642DE1 call 0x0011E540
    c.ecx = R32(c.esp + 0x5Cu);  // 00642DE6 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x40u;  // 00642DEA add esp, 0x40
    c.esi = c.esi + 1u;  // 00642DED inc esi
    c.eax = 0u;  // 00642DEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00642DF2 setl al
    if (c.eax != c.ebx) goto loc_00642D40;  // 00642DF7 jnz 0x00642D40
loc_00642DFD:
    c.eax = R32(c.esp + 0x14u);  // 00642DFD mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00642E03 mov byte ptr [esp+0x40], bl
    if (ua == ub) goto loc_00642E12;  // 00642E07 jz 0x00642E12
    Push(c, c.eax);  // 00642E09 push eax
    CallAt(c, 0x002F5E10, 0x00642E0F);  // 00642E0A call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00642E0F add esp, 0x04
loc_00642E12:
    c.ecx = c.esp + 0x4Cu;  // 00642E12 lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00642E16 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642E23);  // 00642E1E call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00642E23 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00642E27 pop edi
    c.esi = Pop(c);  // 00642E28 pop esi
    W32(c.fs_base, c.ecx);  // 00642E29 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00642E30 pop ebx
    c.esp = c.esp + 0x38u;  // 00642E31 add esp, 0x38
    return Ret(c);  // 00642E34 ret
}

// BroLvl_pianlupo_Event6Start (00645080): calls the script interface's GScr_GetEntArray ("ev6_start_trig", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_SetGoalEntity (4 times), BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_HashName ("naval guy move up 4"), the script interface's Scr_QueueNotify (notify hash 0xFFFFFFFF); sets to 1 the byte +0x8F0 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Event6FlakPuffs; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event6Start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00645080 push 0xFFFFFFFF
    Push(c, 0x357429u);  // 00645082 push 0x357429
    c.eax = R32(c.fs_base);  // 00645087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064508D push eax
    W32(c.fs_base, c.esp);  // 0064508E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00645095 sub esp, 0x0C
    Push(c, c.esi);  // 00645098 push esi
    Push(c, 0x811D8Cu);  // 00645099 push 0x811D8C
    c.ecx = c.esp + 0x8u;  // 0064509E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006450A7);  // 006450A2 call 0x0011EB50
    Push(c, 0x83AA58u);  // 006450A7 push 0x83AA58
    Push(c, c.ecx);  // 006450AC push ecx
    W32(c.esp + 0x10u, c.esp);  // 006450AD mov [esp+0x10], esp
    c.esi = c.esp;  // 006450B1 mov esi, esp
    Push(c, 0x0u);  // 006450B3 push 0x00
    Push(c, 0x0u);  // 006450B5 push 0x00
    Push(c, 0x0u);  // 006450B7 push 0x00
    c.eax = c.esp + 0x18u;  // 006450B9 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006450BD push 0xD786B4C
    Push(c, c.eax);  // 006450C2 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006450C3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x006450D1);  // 006450CB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006450D1 add esp, 0x14
    W32(c.esi, c.eax);  // 006450D4 mov [esi], eax
    CallAt(c, 0x0011E750, 0x006450DB);  // 006450D6 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006450DB add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006450DE lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006450E2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006450EF);  // 006450EA call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006450EF mov ecx, [0x00921F04]
    W8(c.ecx + 0x8F0u, uint8_t(0x1u));  // 006450F5 mov byte ptr [ecx+0x8F0], 0x01
    c.eax = R32(0x921F04u);  // 006450FC mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00645103 jz 0x0064510A
        c.eax = c.eax + 0x4u;  // 00645105 add eax, 0x04
        goto loc_0064510C;  // 00645108 jmp 0x0064510C
    }
    c.eax = 0u;  // 0064510A xor eax, eax
loc_0064510C:
    c.esi = R32(c.eax);  // 0064510C mov esi, [eax]
    Push(c, 0xCu);  // 0064510E push 0x0C
    CallAt(c, R32(0x922928u), 0x00645116);  // 00645110 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00645116 add esp, 0x04
    if (c.eax != 0) {  // 0064511B jz 0x0064512F
        W32(c.eax, 0x7F5BA0u);  // 0064511D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621460u);  // 00645123 mov dword ptr [eax+0x04], 0x621460
        W32(c.eax + 0x8u, c.esi);  // 0064512A mov [eax+0x08], esi
        goto loc_00645131;  // 0064512D jmp 0x00645131
    }
    c.eax = 0u;  // 0064512F xor eax, eax
loc_00645131:
    Push(c, 0x0u);  // 00645131 push 0x00
    Push(c, c.eax);  // 00645133 push eax
    Push(c, c.esi);  // 00645134 push esi
    Push(c, 0x0u);  // 00645135 push 0x00
    Push(c, 0x0u);  // 00645137 push 0x00
    Push(c, 0x0u);  // 00645139 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645141);  // 0064513B call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00645141 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00645146 add esp, 0x18
    if (c.eax != 0) {  // 0064514B jz 0x00645152
        c.eax = c.eax + 0x4u;  // 0064514D add eax, 0x04
        goto loc_00645154;  // 00645150 jmp 0x00645154
    }
    c.eax = 0u;  // 00645152 xor eax, eax
loc_00645154:
    c.esi = R32(c.eax);  // 00645154 mov esi, [eax]
    Push(c, 0xCu);  // 00645156 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064515E);  // 00645158 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064515E add esp, 0x04
    if (c.eax != 0) {  // 00645163 jz 0x00645177
        W32(c.eax, 0x7F5BA0u);  // 00645165 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644AD0u);  // 0064516B mov dword ptr [eax+0x04], 0x644AD0
        W32(c.eax + 0x8u, c.esi);  // 00645172 mov [eax+0x08], esi
        goto loc_00645179;  // 00645175 jmp 0x00645179
    }
    c.eax = 0u;  // 00645177 xor eax, eax
loc_00645179:
    Push(c, 0x0u);  // 00645179 push 0x00
    Push(c, c.eax);  // 0064517B push eax
    Push(c, c.esi);  // 0064517C push esi
    Push(c, 0x0u);  // 0064517D push 0x00
    Push(c, 0x0u);  // 0064517F push 0x00
    Push(c, 0x0u);  // 00645181 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645189);  // 00645183 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00645189 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064518E add esp, 0x18
    if (c.eax != 0) {  // 00645193 jz 0x0064519A
        c.ecx = c.eax + 0x4u;  // 00645195 lea ecx, [eax+0x04]
        goto loc_0064519C;  // 00645198 jmp 0x0064519C
    }
    c.ecx = 0u;  // 0064519A xor ecx, ecx
loc_0064519C:
    c.edx = R32(c.ecx);  // 0064519C mov edx, [ecx]
    c.eax = 0x9666B665u;  // 0064519E mov eax, 0x9666B665
    Push(c, c.eax);  // 006451A3 push eax
    Push(c, c.ecx);  // 006451A4 push ecx
    c.eax = c.esp;  // 006451A5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006451A7 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006451AB mov [eax], edx
    CallAt(c, 0x0011E570, 0x006451B2);  // 006451AD call 0x0011E570
    c.eax = R32(0x921F04u);  // 006451B2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006451B7 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x880u);  // 006451BD mov edx, [eax+0x880]
    Push(c, c.ecx);  // 006451C3 push ecx
    Push(c, c.edx);  // 006451C4 push edx
    CallAt(c, R32(0x92268Cu), 0x006451CB);  // 006451C5 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 006451CB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006451D0 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 006451D6 mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 006451DC push ecx
    Push(c, c.edx);  // 006451DD push edx
    CallAt(c, R32(0x92268Cu), 0x006451E4);  // 006451DE call [0x0092268C]
    c.eax = R32(0x921F04u);  // 006451E4 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006451E9 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x960u);  // 006451EF mov edx, [eax+0x960]
    Push(c, c.ecx);  // 006451F5 push ecx
    Push(c, c.edx);  // 006451F6 push edx
    CallAt(c, R32(0x92268Cu), 0x006451FD);  // 006451F7 call [0x0092268C]
    c.eax = R32(0x921F04u);  // 006451FD mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00645202 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x854u);  // 00645208 mov edx, [eax+0x854]
    Push(c, c.ecx);  // 0064520E push ecx
    Push(c, c.edx);  // 0064520F push edx
    CallAt(c, R32(0x92268Cu), 0x00645216);  // 00645210 call [0x0092268C]
    c.esp = c.esp + 0x24u;  // 00645216 add esp, 0x24
    c.ecx = c.esp;  // 00645219 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0064521B mov [esp+0x0C], esp
    Push(c, 0x812698u);  // 0064521F push 0x812698
    CallAt(c, 0x0011EB50, 0x00645229);  // 00645224 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00645229 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0064522D push eax
    CallAt(c, 0x001AA3B0, 0x00645233);  // 0064522E call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00645233 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00645239 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 0064523F push eax
    Push(c, c.edx);  // 00645240 push edx
    CallAt(c, R32(0x922618u), 0x00645247);  // 00645241 call [0x00922618]
    c.eax = R32(0x921F04u);  // 00645247 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064524C add esp, 0x10
    if (c.eax != 0) {  // 00645251 jz 0x00645258
        c.esi = c.eax + 0x4u;  // 00645253 lea esi, [eax+0x04]
        goto loc_0064525A;  // 00645256 jmp 0x0064525A
    }
    c.esi = 0u;  // 00645258 xor esi, esi
loc_0064525A:
    c.eax = c.esp + 0xCu;  // 0064525A lea eax, [esp+0x0C]
    Push(c, 0x80E258u);  // 0064525E push 0x80E258
    Push(c, c.eax);  // 00645263 push eax
    CallAt(c, 0x0011D890, 0x00645269);  // 00645264 call 0x0011D890
    c.ecx = R32(c.eax);  // 00645269 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0064526B mov edx, [esi]
    Push(c, c.ecx);  // 0064526D push ecx
    Push(c, c.edx);  // 0064526E push edx
    CallAt(c, R32(0x9221A4u), 0x00645275);  // 0064526F call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 00645275 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00645279 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0064527C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00645283 pop esi
    c.esp = c.esp + 0x18u;  // 00645284 add esp, 0x18
    return Ret(c);  // 00645287 ret
}

// BroLvl_pianlupo_BinocularArtillery (006487A0): calls Scr_EndOnString ("artillery_fired"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTillOutputEnt_ORAN, ScrWait_NotifyName ("binoc_artillery_done"), Scr_Wait, the script interface's Client_GetCurrentWeaponName, the script interface's GScr_IsTouching ("binoculars"), the script interface's Client_GetFlag20, the script interface's GScr_GetTime, ScrIface_Jump9E8, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x884 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_BinocularArtillery(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006487A0 push 0xFFFFFFFF
    Push(c, 0x357601u);  // 006487A2 push 0x357601
    c.eax = R32(c.fs_base);  // 006487A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006487AD push eax
    W32(c.fs_base, c.esp);  // 006487AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006487B5 push ecx
    Push(c, c.ebp);  // 006487B6 push ebp
    Push(c, c.esi);  // 006487B7 push esi
    Push(c, c.edi);  // 006487B8 push edi
    c.edi = R32(c.esp + 0x20u);  // 006487B9 mov edi, [esp+0x20]
    Push(c, 0x811748u);  // 006487BD push 0x811748
    Push(c, c.ecx);  // 006487C2 push ecx
    c.eax = c.esp;  // 006487C3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006487C5 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 006487C9 mov [eax], edi
    CallAt(c, 0x0011D930, 0x006487D0);  // 006487CB call 0x0011D930
    Push(c, c.edi);  // 006487D0 push edi
    CallAt(c, 0x0011DB20, 0x006487D6);  // 006487D1 call 0x0011DB20
    c.esi = c.eax;  // 006487D6 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006487D8 add esp, 0x0C
    if (c.esi == 0) {  // 006487DD jnz 0x006487E4
        c.esi = 0x922E94u;  // 006487DF mov esi, 0x922E94
    }
    Push(c, 0x11452C7u);  // 006487E4 push 0x11452C7
    c.ecx = c.esi;  // 006487E9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006487F0);  // 006487EB call 0x0011DB70
    if (c.eax == 0) {  // 006487F2 jnz 0x0064880E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006487F4 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 006487F9 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 006487FD mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 00648801 push ecx
        Push(c, 0x11452C7u);  // 00648802 push 0x11452C7
        c.ecx = c.esi;  // 00648807 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064880E);  // 00648809 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0064880E mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9223C4u), 0x00648817);  // 00648811 call [0x009223C4]
    Push(c, c.edi);  // 00648817 push edi
    c.ebp = c.eax;  // 00648818 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x0064881F);  // 0064881A call 0x0011DB20
    c.esi = c.eax;  // 0064881F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00648821 add esp, 0x04
    if (c.esi == 0) {  // 00648826 jnz 0x0064882D
        c.esi = 0x922E94u;  // 00648828 mov esi, 0x922E94
    }
    Push(c, 0x662486E7u);  // 0064882D push 0x662486E7
    c.ecx = c.esi;  // 00648832 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00648839);  // 00648834 call 0x0011DB70
    if (c.eax == 0) {  // 0064883B jnz 0x0064884F
        c.eax = R32(0x922EC0u);  // 0064883D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00648842 push eax
        Push(c, 0x662486E7u);  // 00648843 push 0x662486E7
        c.ecx = c.esi;  // 00648848 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0064884F);  // 0064884A call 0x0011EA10
    }
    Push(c, 0x0u);  // 0064884F push 0x00
    c.ecx = c.esp + 0x10u;  // 00648851 lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 00648855 mov [eax], ebp
    W32(c.esp + 0x24u, 0x0u);  // 00648857 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5D0, 0x00648864);  // 0064885F call 0x0011D5D0
    c.ebp = R32(c.esp + 0x24u);  // 00648864 mov ebp, [esp+0x24]
    W32(c.esp + 0x18u, 0x0u);  // 00648868 mov dword ptr [esp+0x18], 0x00
loc_00648870:
    c.edx = c.esp + 0x20u;  // 00648870 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00648874 push edx
    c.eax = 0xE2A210CFu;  // 00648875 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0064887A push eax
    Push(c, c.ecx);  // 0064887B push ecx
    c.eax = c.esp;  // 0064887C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0064887E mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00648882 mov [eax], edi
    CallAt(c, 0x004B1590, 0x00648889);  // 00648884 call 0x004B1590
    c.eax = R32(0x921F04u);  // 00648889 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x870u);  // 0064888E mov ecx, [eax+0x870]
    c.esp = c.esp + 0xCu;  // 00648894 add esp, 0x0C
    if (c.ecx != 0) {  // 00648899 jz 0x006488C0
        c.eax = R32(c.eax + 0x4u);  // 0064889B mov eax, [eax+0x04]
        Push(c, 0x80E378u);  // 0064889E push 0x80E378
        Push(c, c.ecx);  // 006488A3 push ecx
        c.ecx = c.esp;  // 006488A4 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 006488A6 mov [esp+0x2C], esp
        W32(c.ecx, c.eax);  // 006488AA mov [ecx], eax
        CallAt(c, 0x0011E750, 0x006488B1);  // 006488AC call 0x0011E750
        Push(c, 0x40000000u);  // 006488B1 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x006488BB);  // 006488B6 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 006488BB add esp, 0x0C
        goto loc_00648870;  // 006488BE jmp 0x00648870
    }
    c.eax = R32(c.eax + 0x7F8u);  // 006488C0 mov eax, [eax+0x7F8]
    if (R32(c.esp + 0x20u) != c.eax) goto loc_00648870;  // 006488CA jnz 0x00648870
    c.ecx = c.esp + 0xCu;  // 006488CC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006488D0 push ecx
    Push(c, c.eax);  // 006488D1 push eax
    CallAt(c, R32(0x9227D4u), 0x006488D8);  // 006488D2 call [0x009227D4]
    c.edx = c.esp + 0x14u;  // 006488D8 lea edx, [esp+0x14]
    Push(c, 0x810C74u);  // 006488DC push 0x810C74
    Push(c, c.edx);  // 006488E1 push edx
    CallAt(c, 0x0011D7C0, 0x006488E7);  // 006488E2 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006488E7 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_00648870;  // 006488EC jz 0x00648870
    Push(c, c.ebp);  // 006488EE push ebp
    CallAt(c, R32(0x922214u), 0x006488F5);  // 006488EF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006488F5 add esp, 0x04
    if (c.eax != 0) {  // 006488FA jz 0x0064891A
        c.eax = R32(0x921F04u);  // 006488FC mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x7F8u);  // 00648901 mov eax, [eax+0x7F8]
        Push(c, c.ebp);  // 00648907 push ebp
        Push(c, c.eax);  // 00648908 push eax
        CallAt(c, R32(0x922530u), 0x0064890F);  // 00648909 call [0x00922530]
        c.esp = c.esp + 0x8u;  // 0064890F add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00648870;  // 00648914 jz 0x00648870
    }
    c.ecx = R32(0x921F04u);  // 0064891A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00648920 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 00648926 push eax
    CallAt(c, R32(0x922810u), 0x0064892D);  // 00648927 call [0x00922810]
    c.esp = c.esp + 0x4u;  // 0064892D add esp, 0x04
    if (c.eax == 0) goto loc_00648870;  // 00648932 jz 0x00648870
    CallAt(c, R32(0x9223C4u), 0x0064893E);  // 00648938 call [0x009223C4]
    c.edx = R32(0x921F04u);  // 0064893E mov edx, [0x00921F04]
    c.esi = c.eax;  // 00648944 mov esi, eax
    c.eax = R32(c.edx + 0x4u);  // 00648946 mov eax, [edx+0x04]
    Push(c, c.eax);  // 00648949 push eax
    CallAt(c, 0x0011DB20, 0x0064894F);  // 0064894A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0064894F add esp, 0x04
    if (c.eax == 0) {  // 00648954 jnz 0x0064895B
        c.eax = 0x922E94u;  // 00648956 mov eax, 0x922E94
    }
    Push(c, c.esi);  // 0064895B push esi
    Push(c, 0x662486E7u);  // 0064895C push 0x662486E7
    c.ecx = c.eax;  // 00648961 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x00648968);  // 00648963 call 0x0011EA10
    c.eax = R32(0x921F04u);  // 00648968 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x884u)));  // 0064896D mov cl, byte ptr [eax+0x884]
    if ((c.ecx & 0xFF) != 0) goto loc_006489B4;  // 00648975 jnz 0x006489B4
    Push(c, 0xCu);  // 00648977 push 0x0C
    W8(c.eax + 0x884u, uint8_t(0x1u));  // 00648979 mov byte ptr [eax+0x884], 0x01
    CallAt(c, R32(0x922928u), 0x00648986);  // 00648980 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648986 add esp, 0x04
    if (c.eax != 0) {  // 0064898B jz 0x0064899F
        W32(c.eax, 0x7F5BA0u);  // 0064898D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x645A30u);  // 00648993 mov dword ptr [eax+0x04], 0x645A30
        W32(c.eax + 0x8u, c.edi);  // 0064899A mov [eax+0x08], edi
        goto loc_006489A1;  // 0064899D jmp 0x006489A1
    }
    c.eax = 0u;  // 0064899F xor eax, eax
loc_006489A1:
    Push(c, 0x0u);  // 006489A1 push 0x00
    Push(c, c.eax);  // 006489A3 push eax
    Push(c, c.edi);  // 006489A4 push edi
    Push(c, 0x0u);  // 006489A5 push 0x00
    Push(c, 0x0u);  // 006489A7 push 0x00
    Push(c, 0x0u);  // 006489A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006489B1);  // 006489AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006489B1 add esp, 0x18
loc_006489B4:
    Push(c, 0x10u);  // 006489B4 push 0x10
    CallAt(c, R32(0x922928u), 0x006489BC);  // 006489B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006489BC add esp, 0x04
    if (c.eax != 0) {  // 006489C1 jz 0x006489D8
        W32(c.eax, 0x7F4A28u);  // 006489C3 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x637A90u);  // 006489C9 mov dword ptr [eax+0x04], 0x637A90
        W32(c.eax + 0x8u, c.edi);  // 006489D0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 006489D3 mov [eax+0x0C], ebp
        goto loc_006489DA;  // 006489D6 jmp 0x006489DA
    }
    c.eax = 0u;  // 006489D8 xor eax, eax
loc_006489DA:
    Push(c, 0x0u);  // 006489DA push 0x00
    Push(c, c.eax);  // 006489DC push eax
    Push(c, c.edi);  // 006489DD push edi
    Push(c, 0x0u);  // 006489DE push 0x00
    Push(c, 0x0u);  // 006489E0 push 0x00
    Push(c, 0x0u);  // 006489E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006489EA);  // 006489E4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006489EA add esp, 0x18
    goto loc_00648870;  // 006489ED jmp 0x00648870
}

// BroLvl_pianlupo_StringMap_Index_PROLOGUE_461120_UseAnimTree (0064CA50): calls StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's Scr_EndOn, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_pianlupo_StringMap_Index_PROLOGUE_461120_UseAnimTree(X86Context& c) {
    Push(c, c.ebp);  // 0064CA50 push ebp
    c.ebp = c.esp;  // 0064CA51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0064CA53 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x4Cu;  // 0064CA56 sub esp, 0x4C
    c.ecx = R32(0x921F04u);  // 0064CA59 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 0064CA5F push ebx
    Push(c, c.esi);  // 0064CA60 push esi
    Push(c, c.edi);  // 0064CA61 push edi
    c.eax = c.esp + 0xCu;  // 0064CA62 lea eax, [esp+0x0C]
    c.edi = 0xC324C26u;  // 0064CA66 mov edi, 0xC324C26
    Push(c, c.eax);  // 0064CA6B push eax
    c.ecx = c.ecx + 0x238u;  // 0064CA6C add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 0064CA72 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x0064CA7B);  // 0064CA76 call 0x00461120
    c.esi = R32(c.ebp + 0x8u);  // 0064CA7B mov esi, [ebp+0x08]
    Push(c, c.eax);  // 0064CA7E push eax
    Push(c, c.esi);  // 0064CA7F push esi
    CallAt(c, R32(0x9225F0u), 0x0064CA86);  // 0064CA80 call [0x009225F0]
    c.eax = R32(c.ebp + 0xCu);  // 0064CA86 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x8u;  // 0064CA89 add esp, 0x08
    if (c.eax != 0) goto loc_0064CB7C;  // 0064CA8E jnz 0x0064CB7C
    Push(c, 0x47F0CB39u);  // 0064CA94 push 0x47F0CB39
    Push(c, c.esi);  // 0064CA99 push esi
    CallAt(c, R32(0x922188u), 0x0064CAA0);  // 0064CA9A call [0x00922188]
    W32(c.esp + 0x1Cu, 0xB30011DBu);  // 0064CAA0 mov dword ptr [esp+0x1C], 0xB30011DB
    W32(c.esp + 0x18u, c.edi);  // 0064CAA8 mov [esp+0x18], edi
    c.ebx = 0x54E3B2B6u;  // 0064CAAC mov ebx, 0x54E3B2B6
loc_0064CAB1:
    c.esp = c.esp + 0x8u;  // 0064CAB1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064CAB4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0064CAB8 push ecx
    c.ecx = R32(0x921F04u);  // 0064CAB9 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 0064CABF add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064CACA);  // 0064CAC5 call 0x004641E0
    c.edi = c.eax;  // 0064CACA mov edi, eax
    c.edx = c.esp + 0x14u;  // 0064CACC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0064CAD0 push edx
    c.eax = c.esp + 0x10u;  // 0064CAD1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064CAD5 push eax
    c.ecx = c.edi;  // 0064CAD6 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0064CADD);  // 0064CAD8 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0064CADD mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064CAE0 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064CAE6 jnz 0x0064CB0F
        c.ecx = c.esp + 0x18u;  // 0064CAE8 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0064CAEC push ecx
        c.edx = c.esp + 0x24u;  // 0064CAED lea edx, [esp+0x24]
        Push(c, c.edx);  // 0064CAF1 push edx
        c.ecx = c.edi;  // 0064CAF2 mov ecx, edi
        W32(c.esp + 0x20u, 0xB30011DBu);  // 0064CAF4 mov dword ptr [esp+0x20], 0xB30011DB
        W32(c.esp + 0x24u, 0x0u);  // 0064CAFC mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064CB09);  // 0064CB04 call 0x004608A0
        c.eax = R32(c.eax);  // 0064CB09 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064CB0B mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0064CB0F mov edi, [eax+0x0C]
    c.eax = c.esp + 0x40u;  // 0064CB12 lea eax, [esp+0x40]
    Push(c, c.esi);  // 0064CB16 push esi
    Push(c, c.eax);  // 0064CB17 push eax
    CallAt(c, R32(0x922BA0u), 0x0064CB1E);  // 0064CB18 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064CB1E mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0064CB20 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064CB24 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0064CB27 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0064CB2B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0064CB2E lea ecx, [esp+0x54]
    Push(c, c.esi);  // 0064CB32 push esi
    Push(c, c.ecx);  // 0064CB33 push ecx
    W32(c.esp + 0x40u, c.eax);  // 0064CB34 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0064CB3E);  // 0064CB38 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064CB3E mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0064CB40 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064CB44 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0064CB47 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064CB4B mov edx, [eax+0x08]
    Push(c, c.edi);  // 0064CB4E push edi
    c.eax = c.esp + 0x3Cu;  // 0064CB4F lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0064CB53 push eax
    c.ecx = c.esp + 0x4Cu;  // 0064CB54 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0064CB58 push ecx
    Push(c, 0x54E3B2B6u);  // 0064CB59 push 0x54E3B2B6
    Push(c, c.esi);  // 0064CB5E push esi
    W32(c.esp + 0x60u, c.edx);  // 0064CB5F mov [esp+0x60], edx
    CallAt(c, R32(0x9224C0u), 0x0064CB69);  // 0064CB63 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064CB69 add esp, 0x24
    Push(c, c.ebx);  // 0064CB6C push ebx
    Push(c, c.ecx);  // 0064CB6D push ecx
    c.eax = c.esp;  // 0064CB6E mov eax, esp
    W32(c.eax, c.esi);  // 0064CB70 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064CB77);  // 0064CB72 call 0x0011E570
    goto loc_0064CAB1;  // 0064CB77 jmp 0x0064CAB1
loc_0064CB7C:
    if (c.eax != 0x1u) goto loc_0064CC6B;  // 0064CB7F jnz 0x0064CC6B
    W32(c.esp + 0x10u, 0x4D9C5D07u);  // 0064CB85 mov dword ptr [esp+0x10], 0x4D9C5D07
    W32(c.esp + 0x14u, c.edi);  // 0064CB8D mov [esp+0x14], edi
    c.ebx = 0x54E3B2B6u;  // 0064CB91 mov ebx, 0x54E3B2B6
    goto loc_0064CBA0;  // 0064CB96 jmp 0x0064CBA0
loc_0064CBA0:
    c.ecx = R32(0x921F04u);  // 0064CBA0 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x14u;  // 0064CBA6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0064CBAA push edx
    c.ecx = c.ecx + 0x19Cu;  // 0064CBAB add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0064CBB6);  // 0064CBB1 call 0x004641E0
    c.edi = c.eax;  // 0064CBB6 mov edi, eax
    c.eax = c.esp + 0x10u;  // 0064CBB8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0064CBBC push eax
    c.ecx = c.esp + 0x10u;  // 0064CBBD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0064CBC1 push ecx
    c.ecx = c.edi;  // 0064CBC2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0064CBC9);  // 0064CBC4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0064CBC9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0064CBCC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0064CBD2 jnz 0x0064CBFB
        c.edx = c.esp + 0x18u;  // 0064CBD4 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0064CBD8 push edx
        c.eax = c.esp + 0x24u;  // 0064CBD9 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0064CBDD push eax
        c.ecx = c.edi;  // 0064CBDE mov ecx, edi
        W32(c.esp + 0x20u, 0x4D9C5D07u);  // 0064CBE0 mov dword ptr [esp+0x20], 0x4D9C5D07
        W32(c.esp + 0x24u, 0x0u);  // 0064CBE8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0064CBF5);  // 0064CBF0 call 0x004608A0
        c.eax = R32(c.eax);  // 0064CBF5 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0064CBF7 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0064CBFB mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x4Cu;  // 0064CBFE lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0064CC02 push esi
    Push(c, c.ecx);  // 0064CC03 push ecx
    CallAt(c, R32(0x922BA0u), 0x0064CC0A);  // 0064CC04 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0064CC0A mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0064CC0C mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064CC10 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0064CC13 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064CC17 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0064CC1A lea eax, [esp+0x48]
    Push(c, c.esi);  // 0064CC1E push esi
    Push(c, c.eax);  // 0064CC1F push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0064CC20 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0064CC2A);  // 0064CC24 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0064CC2A mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0064CC2C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064CC30 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0064CC33 push edi
    W32(c.esp + 0x40u, c.edx);  // 0064CC34 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064CC38 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0064CC3B lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0064CC3F push ecx
    c.edx = c.esp + 0x40u;  // 0064CC40 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0064CC44 push edx
    Push(c, 0x54E3B2B6u);  // 0064CC45 push 0x54E3B2B6
    Push(c, c.esi);  // 0064CC4A push esi
    W32(c.esp + 0x54u, c.eax);  // 0064CC4B mov [esp+0x54], eax
    CallAt(c, R32(0x9224C0u), 0x0064CC55);  // 0064CC4F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0064CC55 add esp, 0x24
    Push(c, c.ebx);  // 0064CC58 push ebx
    Push(c, c.ecx);  // 0064CC59 push ecx
    c.eax = c.esp;  // 0064CC5A mov eax, esp
    W32(c.eax, c.esi);  // 0064CC5C mov [eax], esi
    CallAt(c, 0x0011E570, 0x0064CC63);  // 0064CC5E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0064CC63 add esp, 0x08
    goto loc_0064CBA0;  // 0064CC66 jmp 0x0064CBA0
loc_0064CC6B:
    c.edi = Pop(c);  // 0064CC6B pop edi
    c.esi = Pop(c);  // 0064CC6C pop esi
    c.ebx = Pop(c);  // 0064CC6D pop ebx
    c.esp = c.ebp;  // 0064CC6E mov esp, ebp
    c.ebp = Pop(c);  // 0064CC70 pop ebp
    return Ret(c);  // 0064CC71 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00605490) { decomp::BroLvl_pianlupo_EndOn_ScrPathNode_GetAngles_PIA_E08L21_HAW_GetUpThere(ctx); }
DECOMP_FUNC(00607740) { decomp::BroLvl_pianlupo_HowitzerFire(ctx); }
DECOMP_FUNC(0060F5F0) { decomp::BroLvl_pianlupo_EndOnString_GetOrigin_ev5_mg_end(ctx); }
DECOMP_FUNC(00610AB0) { decomp::BroLvl_pianlupo_EndOn_RandomFloat_m1_fire_world_flash(ctx); }
DECOMP_FUNC(00610B1D) { decomp::BroLvl_pianlupo_RandomInt_ScrPathNode_GetAngles_m1_fire_world_flash(ctx); }
DECOMP_FUNC(00613C40) { decomp::BroLvl_pianlupo_EndOn_WaitTill_goal(ctx); }
DECOMP_FUNC(0061E4D0) { decomp::BroLvl_pianlupo_GetAI_DynArray_Resize_axis(ctx); }
DECOMP_FUNC(00620980) { decomp::BroLvl_pianlupo_EndOn_WaitTill_ev5_bridge_ai_touch(ctx); }
DECOMP_FUNC(006264F0) { decomp::BroLvl_pianlupo_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(0062BEF0) { decomp::BroLvl_pianlupo_EndOnString_Wait_ev5_mg_end(ctx); }
DECOMP_FUNC(00632F10) { decomp::BroLvl_pianlupo_Event8Mortars(ctx); }
DECOMP_FUNC(006365AD) { decomp::BroLvl_pianlupo_DynArray_Resize_ForceSpawn_finished_spawning(ctx); }
DECOMP_FUNC(00642C70) { decomp::BroLvl_pianlupo_EndOn_StringMap_Index_PROLOGUE_461120_tracer_flak_distant_mini(ctx); }
DECOMP_FUNC(00645080) { decomp::BroLvl_pianlupo_Event6Start(ctx); }
DECOMP_FUNC(006487A0) { decomp::BroLvl_pianlupo_BinocularArtillery(ctx); }
DECOMP_FUNC(0064CA50) { decomp::BroLvl_pianlupo_StringMap_Index_PROLOGUE_461120_UseAnimTree(ctx); }
