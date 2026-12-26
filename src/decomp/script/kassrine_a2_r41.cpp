// script / KASSRINE mission section, agent 2 round 41: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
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

// BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06 (005365D0): calls the script interface's GScr_GetEntArray ("pvt_bloomfield_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("pvt_denley_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("sgt_hawkins_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("pvt_kelly_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_1308 (4 times), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xFFFFFFFE, 0x5BD86D7C); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005365D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005365D6 push 0xFFFFFFFF
    Push(c, 0x349BF2u);  // 005365D8 push 0x349BF2
    Push(c, c.eax);  // 005365DD push eax
    c.eax = R32(0x921E04u);  // 005365DE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 005365E3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x860u);  // 005365EA mov ecx, [eax+0x860]
    c.esp = c.esp - 0x8u;  // 005365F0 sub esp, 0x08
    Push(c, c.esi);  // 005365F3 push esi
    Push(c, c.ecx);  // 005365F4 push ecx
    CallAt(c, R32(0x922214u), 0x005365FB);  // 005365F5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005365FB add esp, 0x04
    c.esi = c.esi | 0xFFFFFFFFu;  // 005365FE or esi, 0xFFFFFFFF
    if (c.eax == 0) {  // 00536603 jnz 0x00536697
        Push(c, 0x802A30u);  // 00536609 push 0x802A30
        c.ecx = c.esp + 0x8u;  // 0053660E lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00536617);  // 00536612 call 0x0011EB50
        Push(c, 0x0u);  // 00536617 push 0x00
        Push(c, 0x0u);  // 00536619 push 0x00
        Push(c, 0x0u);  // 0053661B push 0x00
        c.edx = c.esp + 0x10u;  // 0053661D lea edx, [esp+0x10]
        Push(c, 0xD786B4Cu);  // 00536621 push 0xD786B4C
        Push(c, c.edx);  // 00536626 push edx
        W32(c.esp + 0x28u, 0x0u);  // 00536627 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x00536635);  // 0053662F call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 00536635 mov ecx, [0x00921E04]
        W32(c.ecx + 0x860u, c.eax);  // 0053663B mov [ecx+0x860], eax
        c.esp = c.esp + 0x14u;  // 00536641 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 00536644 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00536648 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00536651);  // 0053664C call 0x0011D640
        c.edx = R32(0x921E04u);  // 00536651 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 00536657 mov eax, [edx+0x860]
        Push(c, 0x0u);  // 0053665D push 0x00
        Push(c, c.eax);  // 0053665F push eax
        CallAt(c, R32(0x922520u), 0x00536666);  // 00536660 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00536666 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0053666C add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 0053666F mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 00536675 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0053667B push 0x7F6000
        Push(c, c.ecx);  // 00536680 push ecx
        c.ecx = R32(c.edx + 0x860u);  // 00536681 mov ecx, [edx+0x860]
        c.eax = c.esp;  // 00536687 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00536689 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0053668D mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00536694);  // 0053668F call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00536694 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00536697 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053669D mov eax, [edx+0x860]
    Push(c, 0x0u);  // 005366A3 push 0x00
    Push(c, c.eax);  // 005366A5 push eax
    CallAt(c, R32(0x92255Cu), 0x005366AC);  // 005366A6 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005366AC mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005366B1 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 005366B7 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 005366BD push ecx
    Push(c, c.eax);  // 005366BE push eax
    CallAt(c, R32(0x92268Cu), 0x005366C5);  // 005366BF call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005366C5 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 005366CA mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 005366D0 push 0x00
    Push(c, c.ecx);  // 005366D2 push ecx
    CallAt(c, R32(0x922CACu), 0x005366D9);  // 005366D3 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 005366D9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 005366DF mov eax, [edx+0x860]
    Push(c, c.esi);  // 005366E5 push esi
    Push(c, c.eax);  // 005366E6 push eax
    CallAt(c, R32(0x922CA4u), 0x005366ED);  // 005366E7 call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 005366ED mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 005366F3 mov edx, [ecx+0x934]
    Push(c, c.edx);  // 005366F9 push edx
    CallAt(c, R32(0x922214u), 0x00536700);  // 005366FA call [0x00922214]
    c.esp = c.esp + 0x24u;  // 00536700 add esp, 0x24
    if (c.eax == 0) {  // 00536705 jnz 0x00536799
        Push(c, 0x802A1Cu);  // 0053670B push 0x802A1C
        c.ecx = c.esp + 0x8u;  // 00536710 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00536719);  // 00536714 call 0x0011EB50
        Push(c, 0x0u);  // 00536719 push 0x00
        Push(c, 0x0u);  // 0053671B push 0x00
        Push(c, 0x0u);  // 0053671D push 0x00
        c.eax = c.esp + 0x10u;  // 0053671F lea eax, [esp+0x10]
        Push(c, 0xD786B4Cu);  // 00536723 push 0xD786B4C
        Push(c, c.eax);  // 00536728 push eax
        W32(c.esp + 0x28u, 0x1u);  // 00536729 mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221C4u), 0x00536737);  // 00536731 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 00536737 mov ecx, [0x00921E04]
        W32(c.ecx + 0x934u, c.eax);  // 0053673D mov [ecx+0x934], eax
        c.esp = c.esp + 0x14u;  // 00536743 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 00536746 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0053674A mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00536753);  // 0053674E call 0x0011D640
        c.edx = R32(0x921E04u);  // 00536753 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x934u);  // 00536759 mov eax, [edx+0x934]
        Push(c, 0x0u);  // 0053675F push 0x00
        Push(c, c.eax);  // 00536761 push eax
        CallAt(c, R32(0x922520u), 0x00536768);  // 00536762 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00536768 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0053676E add esp, 0x08
        W32(c.ecx + 0x934u, c.eax);  // 00536771 mov [ecx+0x934], eax
        c.edx = R32(0x921E04u);  // 00536777 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0053677D push 0x7F6000
        Push(c, c.ecx);  // 00536782 push ecx
        c.ecx = R32(c.edx + 0x934u);  // 00536783 mov ecx, [edx+0x934]
        c.eax = c.esp;  // 00536789 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0053678B mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0053678F mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00536796);  // 00536791 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00536796 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00536799 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0053679F mov eax, [edx+0x934]
    Push(c, 0x0u);  // 005367A5 push 0x00
    Push(c, c.eax);  // 005367A7 push eax
    CallAt(c, R32(0x92255Cu), 0x005367AE);  // 005367A8 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005367AE mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005367B3 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 005367B9 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 005367BF push ecx
    Push(c, c.eax);  // 005367C0 push eax
    CallAt(c, R32(0x92268Cu), 0x005367C7);  // 005367C1 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005367C7 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 005367CC mov ecx, [eax+0x934]
    Push(c, 0x0u);  // 005367D2 push 0x00
    Push(c, c.ecx);  // 005367D4 push ecx
    CallAt(c, R32(0x922CACu), 0x005367DB);  // 005367D5 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 005367DB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 005367E1 mov eax, [edx+0x934]
    Push(c, 0xFFFFFFFEu);  // 005367E7 push 0xFFFFFFFE
    Push(c, c.eax);  // 005367E9 push eax
    CallAt(c, R32(0x922CA4u), 0x005367F0);  // 005367EA call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 005367F0 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 005367F6 mov edx, [ecx+0x890]
    Push(c, c.edx);  // 005367FC push edx
    CallAt(c, R32(0x922214u), 0x00536803);  // 005367FD call [0x00922214]
    c.esp = c.esp + 0x24u;  // 00536803 add esp, 0x24
    if (c.eax == 0) {  // 00536808 jnz 0x0053689C
        Push(c, 0x802A04u);  // 0053680E push 0x802A04
        c.ecx = c.esp + 0x8u;  // 00536813 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0053681C);  // 00536817 call 0x0011EB50
        Push(c, 0x0u);  // 0053681C push 0x00
        Push(c, 0x0u);  // 0053681E push 0x00
        Push(c, 0x0u);  // 00536820 push 0x00
        c.eax = c.esp + 0x10u;  // 00536822 lea eax, [esp+0x10]
        Push(c, 0xD786B4Cu);  // 00536826 push 0xD786B4C
        Push(c, c.eax);  // 0053682B push eax
        W32(c.esp + 0x28u, 0x2u);  // 0053682C mov dword ptr [esp+0x28], 0x02
        CallAt(c, R32(0x9221C4u), 0x0053683A);  // 00536834 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0053683A mov ecx, [0x00921E04]
        W32(c.ecx + 0x890u, c.eax);  // 00536840 mov [ecx+0x890], eax
        c.esp = c.esp + 0x14u;  // 00536846 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 00536849 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0053684D mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00536856);  // 00536851 call 0x0011D640
        c.edx = R32(0x921E04u);  // 00536856 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x890u);  // 0053685C mov eax, [edx+0x890]
        Push(c, 0x0u);  // 00536862 push 0x00
        Push(c, c.eax);  // 00536864 push eax
        CallAt(c, R32(0x922520u), 0x0053686B);  // 00536865 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0053686B mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 00536871 add esp, 0x08
        W32(c.ecx + 0x890u, c.eax);  // 00536874 mov [ecx+0x890], eax
        c.edx = R32(0x921E04u);  // 0053687A mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 00536880 push 0x7F6000
        Push(c, c.ecx);  // 00536885 push ecx
        c.ecx = R32(c.edx + 0x890u);  // 00536886 mov ecx, [edx+0x890]
        c.eax = c.esp;  // 0053688C mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0053688E mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 00536892 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00536899);  // 00536894 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00536899 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 0053689C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 005368A2 mov eax, [edx+0x890]
    Push(c, 0x0u);  // 005368A8 push 0x00
    Push(c, c.eax);  // 005368AA push eax
    CallAt(c, R32(0x92255Cu), 0x005368B1);  // 005368AB call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005368B1 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005368B6 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x890u);  // 005368BC mov eax, [eax+0x890]
    Push(c, c.ecx);  // 005368C2 push ecx
    Push(c, c.eax);  // 005368C3 push eax
    CallAt(c, R32(0x92268Cu), 0x005368CA);  // 005368C4 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005368CA mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 005368CF mov ecx, [eax+0x890]
    Push(c, 0x0u);  // 005368D5 push 0x00
    Push(c, c.ecx);  // 005368D7 push ecx
    CallAt(c, R32(0x922CACu), 0x005368DE);  // 005368D8 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 005368DE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 005368E4 mov eax, [edx+0x890]
    Push(c, c.esi);  // 005368EA push esi
    Push(c, c.eax);  // 005368EB push eax
    CallAt(c, R32(0x922CA4u), 0x005368F2);  // 005368EC call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 005368F2 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 005368F8 mov edx, [ecx+0x848]
    Push(c, c.edx);  // 005368FE push edx
    CallAt(c, R32(0x922214u), 0x00536905);  // 005368FF call [0x00922214]
    c.esp = c.esp + 0x24u;  // 00536905 add esp, 0x24
    if (c.eax == 0) {  // 0053690A jnz 0x0053699E
        Push(c, 0x8029F0u);  // 00536910 push 0x8029F0
        c.ecx = c.esp + 0xCu;  // 00536915 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0053691E);  // 00536919 call 0x0011EB50
        Push(c, 0x0u);  // 0053691E push 0x00
        Push(c, 0x0u);  // 00536920 push 0x00
        Push(c, 0x0u);  // 00536922 push 0x00
        c.eax = c.esp + 0x14u;  // 00536924 lea eax, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 00536928 push 0xD786B4C
        Push(c, c.eax);  // 0053692D push eax
        W32(c.esp + 0x28u, 0x3u);  // 0053692E mov dword ptr [esp+0x28], 0x03
        CallAt(c, R32(0x9221C4u), 0x0053693C);  // 00536936 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0053693C mov ecx, [0x00921E04]
        W32(c.ecx + 0x848u, c.eax);  // 00536942 mov [ecx+0x848], eax
        c.esp = c.esp + 0x14u;  // 00536948 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 0053694B lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0053694F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00536958);  // 00536953 call 0x0011D640
        c.edx = R32(0x921E04u);  // 00536958 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x848u);  // 0053695E mov eax, [edx+0x848]
        Push(c, 0x0u);  // 00536964 push 0x00
        Push(c, c.eax);  // 00536966 push eax
        CallAt(c, R32(0x922520u), 0x0053696D);  // 00536967 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0053696D mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 00536973 add esp, 0x08
        W32(c.ecx + 0x848u, c.eax);  // 00536976 mov [ecx+0x848], eax
        c.edx = R32(0x921E04u);  // 0053697C mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 00536982 push 0x7F6000
        Push(c, c.ecx);  // 00536987 push ecx
        c.ecx = R32(c.edx + 0x848u);  // 00536988 mov ecx, [edx+0x848]
        c.eax = c.esp;  // 0053698E mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00536990 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 00536994 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x0053699B);  // 00536996 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0053699B add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 0053699E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 005369A4 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005369AA push 0x00
    Push(c, c.eax);  // 005369AC push eax
    CallAt(c, R32(0x92255Cu), 0x005369B3);  // 005369AD call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005369B3 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005369B8 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x848u);  // 005369BE mov edx, [eax+0x848]
    Push(c, c.ecx);  // 005369C4 push ecx
    Push(c, c.edx);  // 005369C5 push edx
    CallAt(c, R32(0x92268Cu), 0x005369CC);  // 005369C6 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005369CC mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 005369D1 mov ecx, [eax+0x848]
    Push(c, 0x0u);  // 005369D7 push 0x00
    Push(c, c.ecx);  // 005369D9 push ecx
    CallAt(c, R32(0x922CACu), 0x005369E0);  // 005369DA call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 005369E0 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 005369E6 mov eax, [edx+0x848]
    Push(c, 0xFFFFFFFEu);  // 005369EC push 0xFFFFFFFE
    Push(c, c.eax);  // 005369EE push eax
    CallAt(c, R32(0x922CA4u), 0x005369F5);  // 005369EF call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 005369F5 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 005369FB mov edx, [ecx+0x860]
    Push(c, 0x0u);  // 00536A01 push 0x00
    Push(c, c.edx);  // 00536A03 push edx
    CallAt(c, R32(0x922D24u), 0x00536A0A);  // 00536A04 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 00536A0A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 00536A0F mov ecx, [eax+0x934]
    Push(c, 0x0u);  // 00536A15 push 0x00
    Push(c, c.ecx);  // 00536A17 push ecx
    CallAt(c, R32(0x922D24u), 0x00536A1E);  // 00536A18 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 00536A1E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00536A24 mov eax, [edx+0x890]
    Push(c, 0x0u);  // 00536A2A push 0x00
    Push(c, c.eax);  // 00536A2C push eax
    CallAt(c, R32(0x922D24u), 0x00536A33);  // 00536A2D call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 00536A33 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00536A39 mov edx, [ecx+0x848]
    Push(c, 0x0u);  // 00536A3F push 0x00
    Push(c, c.edx);  // 00536A41 push edx
    CallAt(c, R32(0x922D24u), 0x00536A48);  // 00536A42 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 00536A48 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00536A4D add esp, 0x40
    if (c.eax != 0) {  // 00536A52 jz 0x00536A59
        c.eax = c.eax + 0x4u;  // 00536A54 add eax, 0x04
        goto loc_00536A5B;  // 00536A57 jmp 0x00536A5B
    }
    c.eax = 0u;  // 00536A59 xor eax, eax
loc_00536A5B:
    c.eax = R32(c.eax);  // 00536A5B mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 00536A5D push 0x5BD86D7C
    Push(c, c.eax);  // 00536A62 push eax
    CallAt(c, R32(0x9221A4u), 0x00536A69);  // 00536A63 call [0x009221A4]
    c.ecx = R32(c.esp + 0x14u);  // 00536A69 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 00536A6D add esp, 0x08
    W32(c.fs_base, c.ecx);  // 00536A70 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00536A77 pop esi
    c.esp = c.esp + 0x14u;  // 00536A78 add esp, 0x14
    return Ret(c);  // 00536A7B ret
}

// BroLvl_kassrine_script_delay_min_script_delay_max_start (0053BAC0): calls ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, the script interface's GScr_GetTime ("start"), the script interface's Scr_EndOn, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Turret_GetFlag1, Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Turret_GetFlag1, the script interface's GScr_GetTime, the script interface's ScrIface_Alloc ("fire", "fire"), the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomFloat, the script interface's GScr_GetTime, the script interface's GScr_GetTime ("aim", "aim"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_IsAlive; threads of BroScr_Mg42ShootLoop_2, BroScr_TurretStateChangeWait; in an SEH frame, its script strings released
void BroLvl_kassrine_script_delay_min_script_delay_max_start(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0053BAC0 push 0xFFFFFFFF
    Push(c, 0x349FBCu);  // 0053BAC2 push 0x349FBC
    c.eax = R32(c.fs_base);  // 0053BAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053BACD push eax
    W32(c.fs_base, c.esp);  // 0053BACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0053BAD5 sub esp, 0x28
    Push(c, c.ebx);  // 0053BAD8 push ebx
    Push(c, c.ebp);  // 0053BAD9 push ebp
    Push(c, c.esi);  // 0053BADA push esi
    c.esi = R32(c.esp + 0x44u);  // 0053BADB mov esi, [esp+0x44]
    Push(c, c.edi);  // 0053BADF push edi
    Push(c, c.ecx);  // 0053BAE0 push ecx
    c.eax = c.esp;  // 0053BAE1 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053BAE3 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BAE7 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0053BAEE);  // 0053BAE9 call 0x001904F0
    c.eax = R32(c.eax);  // 0053BAEE mov eax, [eax]
    W32(c.esp + 0x18u, c.eax);  // 0053BAF0 mov [esp+0x18], eax
    c.eax = c.esp;  // 0053BAF4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053BAF6 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BAFA mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0053BB01);  // 0053BAFC call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 0053BB01 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0053BB05 subss xmm0, [esp+0x18]
    c.eax = c.esp;  // 0053BB0B mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053BB0D movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.esp);  // 0053BB13 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BB17 mov [eax], esi
    CallAt(c, 0x00194630, 0x0053BB1E);  // 0053BB19 call 0x00194630
    c.ecx = R32(c.eax);  // 0053BB1E mov ecx, [eax]
    c.eax = c.esp;  // 0053BB20 mov eax, esp
    W32(c.esp + 0x14u, c.ecx);  // 0053BB22 mov [esp+0x14], ecx
    W32(c.esp + 0x38u, c.esp);  // 0053BB26 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BB2A mov [eax], esi
    CallAt(c, 0x00193310, 0x0053BB31);  // 0053BB2C call 0x00193310
    LoadSS(c, 0, R32(c.eax));  // 0053BB31 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0053BB35 subss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0053BB3B add esp, 0x04
    Push(c, 0x82C0E0u);  // 0053BB3E push 0x82C0E0
    c.ecx = c.esp + 0x4Cu;  // 0053BB43 lea ecx, [esp+0x4C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0053BB47 movss [esp+0x24], xmm0
    CallAt(c, 0x0011EB50, 0x0053BB52);  // 0053BB4D call 0x0011EB50
    W32(c.esp + 0x40u, 0x0u);  // 0053BB52 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9223C4u), 0x0053BB60);  // 0053BB5A call [0x009223C4]
    c.ebp = R32(c.esp + 0x4Cu);  // 0053BB60 mov ebp, [esp+0x4C]
    Push(c, 0x6730AE8u);  // 0053BB64 push 0x6730AE8
    Push(c, c.ebp);  // 0053BB69 push ebp
    c.ebx = c.eax;  // 0053BB6A mov ebx, eax
    CallAt(c, R32(0x922188u), 0x0053BB72);  // 0053BB6C call [0x00922188]
    Push(c, c.ebp);  // 0053BB72 push ebp
    CallAt(c, R32(0x922210u), 0x0053BB79);  // 0053BB73 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0053BB79 add esp, 0x0C
    if (c.eax == 0) goto loc_0053BE77;  // 0053BB7E jz 0x0053BE77
loc_0053BB84:
    Push(c, c.ebp);  // 0053BB84 push ebp
    CallAt(c, 0x0011DB20, 0x0053BB8A);  // 0053BB85 call 0x0011DB20
    c.edi = c.eax;  // 0053BB8A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0053BB8C add esp, 0x04
    if (c.edi == 0) {  // 0053BB91 jnz 0x0053BB98
        c.edi = 0x922E94u;  // 0053BB93 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0053BB98 push 0x744FCCC2
    c.ecx = c.edi;  // 0053BB9D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053BBA4);  // 0053BB9F call 0x0011DB70
    if (c.eax == 0) {  // 0053BBA6 jnz 0x0053BBC3
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0053BBA8 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4Cu, uint8_t((c.edx & 0xFF)));  // 0053BBAE mov byte ptr [esp+0x4C], dl
        c.eax = R32(c.esp + 0x4Cu);  // 0053BBB2 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 0053BBB6 push eax
        Push(c, 0x744FCCC2u);  // 0053BBB7 push 0x744FCCC2
        c.ecx = c.edi;  // 0053BBBC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053BBC3);  // 0053BBBE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0053BC5D;  // 0053BBC6 jz 0x0053BC5D
    Push(c, 0xCu);  // 0053BBCC push 0x0C
    CallAt(c, R32(0x922928u), 0x0053BBD4);  // 0053BBCE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053BBD4 add esp, 0x04
    if (c.eax != 0) {  // 0053BBD9 jz 0x0053BBED
        W32(c.eax, 0x7F5BA0u);  // 0053BBDB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1818C0u);  // 0053BBE1 mov dword ptr [eax+0x04], 0x1818C0
        W32(c.eax + 0x8u, c.esi);  // 0053BBE8 mov [eax+0x08], esi
        goto loc_0053BBEF;  // 0053BBEB jmp 0x0053BBEF
    }
    c.eax = 0u;  // 0053BBED xor eax, eax
loc_0053BBEF:
    Push(c, 0x0u);  // 0053BBEF push 0x00
    Push(c, c.eax);  // 0053BBF1 push eax
    Push(c, c.esi);  // 0053BBF2 push esi
    Push(c, 0x0u);  // 0053BBF3 push 0x00
    Push(c, 0x0u);  // 0053BBF5 push 0x00
    Push(c, 0x0u);  // 0053BBF7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053BBFF);  // 0053BBF9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053BBFF add esp, 0x18
loc_0053BC02:
    Push(c, c.ebp);  // 0053BC02 push ebp
    CallAt(c, 0x0011DB20, 0x0053BC08);  // 0053BC03 call 0x0011DB20
    c.edi = c.eax;  // 0053BC08 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0053BC0A add esp, 0x04
    if (c.edi == 0) {  // 0053BC0F jnz 0x0053BC16
        c.edi = 0x922E94u;  // 0053BC11 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0053BC16 push 0x744FCCC2
    c.ecx = c.edi;  // 0053BC1B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053BC22);  // 0053BC1D call 0x0011DB70
    if (c.eax == 0) {  // 0053BC24 jnz 0x0053BC41
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053BC26 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0053BC2C mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 0053BC30 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0053BC34 push edx
        Push(c, 0x744FCCC2u);  // 0053BC35 push 0x744FCCC2
        c.ecx = c.edi;  // 0053BC3A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053BC41);  // 0053BC3C call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0053BE5E;  // 0053BC44 jz 0x0053BE5E
    Push(c, c.esi);  // 0053BC4A push esi
    CallAt(c, R32(0x922614u), 0x0053BC51);  // 0053BC4B call [0x00922614]
    Push(c, 0x0u);  // 0053BC51 push 0x00
    CallAt(c, 0x0011E540, 0x0053BC58);  // 0053BC53 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0053BC58 add esp, 0x08
    goto loc_0053BC02;  // 0053BC5B jmp 0x0053BC02
loc_0053BC5D:
    Push(c, c.ebp);  // 0053BC5D push ebp
    CallAt(c, 0x0011DB20, 0x0053BC63);  // 0053BC5E call 0x0011DB20
    c.edi = c.eax;  // 0053BC63 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0053BC65 add esp, 0x04
    if (c.edi == 0) {  // 0053BC6A jnz 0x0053BC71
        c.edi = 0x922E94u;  // 0053BC6C mov edi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 0053BC71 push 0x62B73B4D
    c.ecx = c.edi;  // 0053BC76 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053BC7D);  // 0053BC78 call 0x0011DB70
    if (c.eax == 0) {  // 0053BC7F jnz 0x0053BC9B
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0053BC81 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0053BC86 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0053BC8A mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0053BC8E push ecx
        Push(c, 0x62B73B4Du);  // 0053BC8F push 0x62B73B4D
        c.ecx = c.edi;  // 0053BC94 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053BC9B);  // 0053BC96 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0053BE5E;  // 0053BC9E jnz 0x0053BE5E
    Push(c, c.esi);  // 0053BCA4 push esi
    CallAt(c, R32(0x922614u), 0x0053BCAB);  // 0053BCA5 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 0053BCAB add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0053BDCA;  // 0053BCB0 jz 0x0053BDCA
    CallAt(c, R32(0x9223C4u), 0x0053BCBC);  // 0053BCB6 call [0x009223C4]
    if (int32_t(c.ebx) > int32_t(c.eax)) goto loc_0053BDCA;  // 0053BCBE jnle 0x0053BDCA
    c.edx = c.esp + 0x48u;  // 0053BCC4 lea edx, [esp+0x48]
    Push(c, 0x82C09Cu);  // 0053BCC8 push 0x82C09C
    Push(c, c.edx);  // 0053BCCD push edx
    CallAt(c, 0x0011D7C0, 0x0053BCD3);  // 0053BCCE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0053BCD3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0053BD1E;  // 0053BCD8 jnz 0x0053BD1E
    Push(c, 0x82C09Cu);  // 0053BCDA push 0x82C09C
    c.ecx = c.esp + 0x4Cu;  // 0053BCDF lea ecx, [esp+0x4C]
    CallAt(c, 0x0011DD20, 0x0053BCE8);  // 0053BCE3 call 0x0011DD20
    Push(c, 0xCu);  // 0053BCE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053BCF0);  // 0053BCEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053BCF0 add esp, 0x04
    if (c.eax != 0) {  // 0053BCF5 jz 0x0053BD09
        W32(c.eax, 0x7F5BA0u);  // 0053BCF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1818C0u);  // 0053BCFD mov dword ptr [eax+0x04], 0x1818C0
        W32(c.eax + 0x8u, c.esi);  // 0053BD04 mov [eax+0x08], esi
        goto loc_0053BD0B;  // 0053BD07 jmp 0x0053BD0B
    }
    c.eax = 0u;  // 0053BD09 xor eax, eax
loc_0053BD0B:
    Push(c, 0x0u);  // 0053BD0B push 0x00
    Push(c, c.eax);  // 0053BD0D push eax
    Push(c, c.esi);  // 0053BD0E push esi
    Push(c, 0x0u);  // 0053BD0F push 0x00
    Push(c, 0x0u);  // 0053BD11 push 0x00
    Push(c, 0x0u);  // 0053BD13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053BD1B);  // 0053BD15 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053BD1B add esp, 0x18
loc_0053BD1E:
    c.eax = R32(c.esp + 0x20u);  // 0053BD1E mov eax, [esp+0x20]
    Push(c, c.eax);  // 0053BD22 push eax
    CallAt(c, R32(0x922230u), 0x0053BD29);  // 0053BD23 call [0x00922230]
    c.ecx = R32(c.esp + 0x14u);  // 0053BD29 mov ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ecx);  // 0053BD2D mov [esp+0x28], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0053BD31 fadd [esp+0x28]
    Push(c, 0x10u);  // 0053BD35 push 0x10
    FstpF(c, c.esp + 0x30u);  // 0053BD37 fstp [esp+0x30]
    CallAt(c, R32(0x922928u), 0x0053BD41);  // 0053BD3B call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0053BD41 add esp, 0x08
    if (c.eax != 0) {  // 0053BD46 jz 0x0053BD61
        c.edx = R32(c.esp + 0x28u);  // 0053BD48 mov edx, [esp+0x28]
        W32(c.eax, 0x7F4A70u);  // 0053BD4C mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 0053BD52 mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 0053BD59 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0053BD5C mov [eax+0x0C], edx
        goto loc_0053BD63;  // 0053BD5F jmp 0x0053BD63
    }
    c.eax = 0u;  // 0053BD61 xor eax, eax
loc_0053BD63:
    Push(c, 0x0u);  // 0053BD63 push 0x00
    Push(c, c.eax);  // 0053BD65 push eax
    Push(c, c.esi);  // 0053BD66 push esi
    Push(c, 0x0u);  // 0053BD67 push 0x00
    Push(c, 0x0u);  // 0053BD69 push 0x00
    Push(c, 0x0u);  // 0053BD6B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053BD73);  // 0053BD6D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053BD73 add esp, 0x18
    c.eax = 0xEB04625Eu;  // 0053BD76 mov eax, 0xEB04625E
    Push(c, c.eax);  // 0053BD7B push eax
    Push(c, c.ecx);  // 0053BD7C push ecx
    c.eax = c.esp;  // 0053BD7D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053BD7F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BD83 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053BD8A);  // 0053BD85 call 0x0011E570
    c.eax = R32(c.esp + 0x34u);  // 0053BD8A mov eax, [esp+0x34]
    Push(c, c.eax);  // 0053BD8E push eax
    CallAt(c, R32(0x922230u), 0x0053BD95);  // 0053BD8F call [0x00922230]
    c.ecx = R32(c.esp + 0x20u);  // 0053BD95 mov ecx, [esp+0x20]
    FstpF(c, c.esp + 0x30u);  // 0053BD99 fstp [esp+0x30]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0053BD9D movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x3Cu, c.ecx);  // 0053BDA3 mov [esp+0x3C], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 0053BDA7 addss xmm0, [esp+0x3C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0053BDAD mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 0053BDB5 add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0053BDB8 cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x0053BDC2);  // 0053BDBC call [0x009223C4]
    c.ebx = c.eax + c.edi * 1;  // 0053BDC2 lea ebx, [eax+edi*1]
    goto loc_0053BE5E;  // 0053BDC5 jmp 0x0053BE5E
loc_0053BDCA:
    c.edx = c.esp + 0x48u;  // 0053BDCA lea edx, [esp+0x48]
    Push(c, 0x802DA0u);  // 0053BDCE push 0x802DA0
    Push(c, c.edx);  // 0053BDD3 push edx
    CallAt(c, 0x0011D7C0, 0x0053BDD9);  // 0053BDD4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0053BDD9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0053BDDE jnz 0x0053BDEE
        Push(c, 0x802DA0u);  // 0053BDE0 push 0x802DA0
        c.ecx = c.esp + 0x4Cu;  // 0053BDE5 lea ecx, [esp+0x4C]
        CallAt(c, 0x0011DD20, 0x0053BDEE);  // 0053BDE9 call 0x0011DD20
    }
    CallAt(c, R32(0x9223C4u), 0x0053BDF4);  // 0053BDEE call [0x009223C4]
    c.ecx = c.ebx;  // 0053BDF4 mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 0053BDF6 sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0053BDF8 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0053BDFC mulss xmm0, [0x0083EB4C]
    Push(c, 0x10u);  // 0053BE04 push 0x10
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0053BE06 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x0053BE12);  // 0053BE0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053BE12 add esp, 0x04
    if (c.eax != 0) {  // 0053BE17 jz 0x0053BE32
        c.ecx = R32(c.esp + 0x34u);  // 0053BE19 mov ecx, [esp+0x34]
        W32(c.eax, 0x7F4A70u);  // 0053BE1D mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 0053BE23 mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 0053BE2A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0053BE2D mov [eax+0x0C], ecx
        goto loc_0053BE34;  // 0053BE30 jmp 0x0053BE34
    }
    c.eax = 0u;  // 0053BE32 xor eax, eax
loc_0053BE34:
    Push(c, 0x0u);  // 0053BE34 push 0x00
    Push(c, c.eax);  // 0053BE36 push eax
    Push(c, c.esi);  // 0053BE37 push esi
    Push(c, 0x0u);  // 0053BE38 push 0x00
    Push(c, 0x0u);  // 0053BE3A push 0x00
    Push(c, 0x0u);  // 0053BE3C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053BE44);  // 0053BE3E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053BE44 add esp, 0x18
    c.eax = 0xEB04625Eu;  // 0053BE47 mov eax, 0xEB04625E
    Push(c, c.eax);  // 0053BE4C push eax
    Push(c, c.ecx);  // 0053BE4D push ecx
    c.eax = c.esp;  // 0053BE4E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0053BE50 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0053BE54 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053BE5B);  // 0053BE56 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053BE5B add esp, 0x08
loc_0053BE5E:
    Push(c, 0x0u);  // 0053BE5E push 0x00
    CallAt(c, 0x0011E540, 0x0053BE65);  // 0053BE60 call 0x0011E540
    Push(c, c.ebp);  // 0053BE65 push ebp
    CallAt(c, R32(0x922210u), 0x0053BE6C);  // 0053BE66 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0053BE6C add esp, 0x08
    if (c.eax != 0) goto loc_0053BB84;  // 0053BE71 jnz 0x0053BB84
loc_0053BE77:
    c.ecx = c.esp + 0x48u;  // 0053BE77 lea ecx, [esp+0x48]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0053BE7B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053BE88);  // 0053BE83 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0053BE88 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0053BE8C pop edi
    c.esi = Pop(c);  // 0053BE8D pop esi
    c.ebp = Pop(c);  // 0053BE8E pop ebp
    W32(c.fs_base, c.ecx);  // 0053BE8F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053BE96 pop ebx
    c.esp = c.esp + 0x34u;  // 0053BE97 add esp, 0x34
    return Ret(c);  // 0053BE9A ret
}

// BroLvl_kasserine_Event5InitialBattleCleared (00542130): calls the script interface's GScr_GetEntArray ("ev05_initial_battle_cleared_checker"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsTouching, DynArray_Resize, DynArray_PushBack, the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("friendly_chain_2600"), Scr_WaitTill, the script interface's GScr_GetEntArray ("friendly_chain_2650"), Scr_WaitTill, the script interface's GScr_GetEntArray ("friendly_chain_2700"), Scr_WaitTill, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free (2 times); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Event5InitialBattleCleared(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00542130 push 0xFFFFFFFF
    Push(c, 0x34A720u);  // 00542132 push 0x34A720
    c.eax = R32(c.fs_base);  // 00542137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054213D push eax
    W32(c.fs_base, c.esp);  // 0054213E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00542145 sub esp, 0x2C
    Push(c, c.ebx);  // 00542148 push ebx
    Push(c, c.ebp);  // 00542149 push ebp
    Push(c, c.esi);  // 0054214A push esi
    Push(c, c.edi);  // 0054214B push edi
    Push(c, 0x803A78u);  // 0054214C push 0x803A78
    c.ecx = c.esp + 0x14u;  // 00542151 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054215A);  // 00542155 call 0x0011EB50
    c.edi = 0u;  // 0054215A xor edi, edi
    Push(c, c.edi);  // 0054215C push edi
    Push(c, c.edi);  // 0054215D push edi
    Push(c, c.edi);  // 0054215E push edi
    c.eax = c.esp + 0x1Cu;  // 0054215F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00542163 push 0xD786B4C
    Push(c, c.eax);  // 00542168 push eax
    W32(c.esp + 0x58u, c.edi);  // 00542169 mov [esp+0x58], edi
    CallAt(c, R32(0x9221C4u), 0x00542173);  // 0054216D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00542173 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00542176 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0054217A mov [esp+0x14], eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0054217E mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054218B);  // 00542186 call 0x0011D640
    W32(c.esp + 0x18u, c.edi);  // 0054218B mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0054218F mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00542193 mov [esp+0x20], edi
    c.esi = 0x1u;  // 00542197 mov esi, 0x01
    c.ebx = 0u;  // 0054219C xor ebx, ebx
    W32(c.esp + 0x44u, c.esi);  // 0054219E mov [esp+0x44], esi
    W32(c.esp + 0x24u, c.edi);  // 005421A2 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005421A6 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebx);  // 005421AA mov [esp+0x2C], ebx
    Push(c, 0x83208Cu);  // 005421AE push 0x83208C
    c.ecx = c.esp + 0x14u;  // 005421B3 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005421B7 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x005421C1);  // 005421BC call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005421C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005421C5 push ecx
    c.edx = c.esp + 0x1Cu;  // 005421C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005421CA push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 005421CB mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9223D0u), 0x005421D6);  // 005421D0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005421D6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005421D9 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005421DD mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005421E7);  // 005421E2 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005421E7 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005421EB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 005421EF setnle cl
    if (c.ecx == c.edi) goto loc_00542287;  // 005421F4 jz 0x00542287
    c.ebx = c.ebx;  // 005421FA lea ebx, [ebx]
loc_00542200:
    c.ebp = c.esi - 0x1u;  // 00542200 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00542205 jnb 0x0054220F
        c.eax = R32(c.esp + 0x18u);  // 00542207 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0054220B add eax, edi
        goto loc_00542224;  // 0054220D jmp 0x00542224
    }
    c.ecx = c.esi + 0x3u;  // 0054220F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00542212 push ecx
    Push(c, c.esi);  // 00542213 push esi
    c.ecx = c.esp + 0x20u;  // 00542214 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0054221D);  // 00542218 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0054221D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00542221 lea eax, [edi+edx*1]
loc_00542224:
    c.ecx = R32(c.esp + 0x14u);  // 00542224 mov ecx, [esp+0x14]
    c.eax = R32(c.eax);  // 00542228 mov eax, [eax]
    Push(c, c.ecx);  // 0054222A push ecx
    Push(c, c.eax);  // 0054222B push eax
    CallAt(c, R32(0x922530u), 0x00542232);  // 0054222C call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00542232 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0054226B;  // 00542237 jz 0x0054226B
    if (c.ebp < R32(c.esp + 0x20u)) {  // 0054223D jnb 0x00542248
        c.edx = R32(c.esp + 0x18u);  // 0054223F mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 00542243 lea eax, [edi+edx*1]
        goto loc_0054225D;  // 00542246 jmp 0x0054225D
    }
    c.eax = c.esi + 0x3u;  // 00542248 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0054224B push eax
    Push(c, c.esi);  // 0054224C push esi
    c.ecx = c.esp + 0x20u;  // 0054224D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00542256);  // 00542251 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00542256 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0054225A lea eax, [edi+ecx*1]
loc_0054225D:
    Push(c, c.eax);  // 0054225D push eax
    c.ecx = c.esp + 0x28u;  // 0054225E lea ecx, [esp+0x28]
    CallAt(c, 0x00015B50, 0x00542267);  // 00542262 call 0x00015B50
    c.ebx = R32(c.esp + 0x2Cu);  // 00542267 mov ebx, [esp+0x2C]
loc_0054226B:
    c.eax = R32(c.esp + 0x20u);  // 0054226B mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 0054226F inc esi
    c.ecx = 0u;  // 00542270 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00542272 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00542275 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0054227A setl cl
    if (c.ecx != 0) goto loc_00542200;  // 0054227F jnz 0x00542200
    c.edi = 0u;  // 00542285 xor edi, edi
loc_00542287:
    c.eax = R32(0x921E04u);  // 00542287 mov eax, [0x00921E04]
    if (c.eax != c.edi) {  // 0054228E jz 0x00542295
        c.eax = c.eax + 0x4u;  // 00542290 add eax, 0x04
        goto loc_00542297;  // 00542293 jmp 0x00542297
    }
    c.eax = 0u;  // 00542295 xor eax, eax
loc_00542297:
    c.eax = R32(c.eax);  // 00542297 mov eax, [eax]
    Push(c, 0x2DAEFE40u);  // 00542299 push 0x2DAEFE40
    Push(c, c.eax);  // 0054229E push eax
    CallAt(c, R32(0x922188u), 0x005422A5);  // 0054229F call [0x00922188]
    c.eax = R32(0x921E04u);  // 005422A5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005422AA add esp, 0x08
    Push(c, 0x803A64u);  // 005422AD push 0x803A64
    c.ecx = c.esp + 0x14u;  // 005422B2 lea ecx, [esp+0x14]
    W32(c.eax + 0x878u, 0x9C4u);  // 005422B6 mov dword ptr [eax+0x878], 0x9C4
    CallAt(c, 0x0011EB50, 0x005422C5);  // 005422C0 call 0x0011EB50
    Push(c, c.edi);  // 005422C5 push edi
    Push(c, c.edi);  // 005422C6 push edi
    Push(c, c.edi);  // 005422C7 push edi
    c.ecx = c.esp + 0x1Cu;  // 005422C8 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005422CC push 0xD786B4C
    Push(c, c.ecx);  // 005422D1 push ecx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 005422D2 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x005422DD);  // 005422D7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005422DD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005422E0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005422E4 mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005422E6 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005422F0);  // 005422EB call 0x0011D640
    c.eax = 0xE2A210CFu;  // 005422F0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005422F5 push eax
    Push(c, c.ecx);  // 005422F6 push ecx
    c.eax = c.esp;  // 005422F7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005422F9 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005422FD mov [eax], esi
    CallAt(c, 0x0011E570, 0x00542304);  // 005422FF call 0x0011E570
    c.edx = R32(0x921E04u);  // 00542304 mov edx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054230A add esp, 0x08
    Push(c, 0x803A50u);  // 0054230D push 0x803A50
    c.ecx = c.esp + 0x14u;  // 00542312 lea ecx, [esp+0x14]
    W32(c.edx + 0x878u, 0xA28u);  // 00542316 mov dword ptr [edx+0x878], 0xA28
    CallAt(c, 0x0011EB50, 0x00542325);  // 00542320 call 0x0011EB50
    Push(c, c.edi);  // 00542325 push edi
    Push(c, c.edi);  // 00542326 push edi
    Push(c, c.edi);  // 00542327 push edi
    c.eax = c.esp + 0x1Cu;  // 00542328 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054232C push 0xD786B4C
    Push(c, c.eax);  // 00542331 push eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 00542332 mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221C4u), 0x0054233D);  // 00542337 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054233D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00542340 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00542344 mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00542346 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x00542350);  // 0054234B call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00542350 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00542355 push eax
    Push(c, c.ecx);  // 00542356 push ecx
    c.eax = c.esp;  // 00542357 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00542359 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0054235D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00542364);  // 0054235F call 0x0011E570
    c.ecx = R32(0x921E04u);  // 00542364 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054236A add esp, 0x08
    W32(c.ecx + 0x878u, 0xA5Au);  // 0054236D mov dword ptr [ecx+0x878], 0xA5A
    Push(c, 0x803A3Cu);  // 00542377 push 0x803A3C
    c.ecx = c.esp + 0x14u;  // 0054237C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00542385);  // 00542380 call 0x0011EB50
    Push(c, c.edi);  // 00542385 push edi
    Push(c, c.edi);  // 00542386 push edi
    Push(c, c.edi);  // 00542387 push edi
    c.edx = c.esp + 0x1Cu;  // 00542388 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054238C push 0xD786B4C
    Push(c, c.edx);  // 00542391 push edx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 00542392 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x0054239D);  // 00542397 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054239D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005423A0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005423A4 mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005423A6 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005423B0);  // 005423AB call 0x0011D640
    c.eax = 0xE2A210CFu;  // 005423B0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005423B5 push eax
    Push(c, c.ecx);  // 005423B6 push ecx
    c.eax = c.esp;  // 005423B7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005423B9 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005423BD mov [eax], esi
    CallAt(c, 0x0011E570, 0x005423C4);  // 005423BF call 0x0011E570
    c.eax = R32(0x921E04u);  // 005423C4 mov eax, [0x00921E04]
    W32(c.eax + 0x878u, 0xA8Cu);  // 005423C9 mov dword ptr [eax+0x878], 0xA8C
    c.eax = 0u;  // 005423D3 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005423D5 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edi)) ? 1u : 0u);  // 005423DA setnle al
    if (c.eax == c.edi) goto loc_0054249B;  // 005423DF jz 0x0054249B
    c.esi = 0x1u;  // 005423E5 mov esi, 0x01
    c.ebx = c.ebx;  // 005423EA lea ebx, [ebx]
loc_005423F0:
    c.xmm[0] = X86Xmm{};  // 005423F0 xorps xmm0, xmm0
    c.eax = c.esi - 0x1u;  // 005423F3 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005423F8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005423FE movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00542404 movss [esp+0x38], xmm0
    if (ua < ub) {  // 0054240A jnb 0x00542415
        c.ecx = R32(c.esp + 0x24u);  // 0054240C mov ecx, [esp+0x24]
        c.ebp = c.edi + c.ecx * 1;  // 00542410 lea ebp, [edi+ecx*1]
        goto loc_0054242E;  // 00542413 jmp 0x0054242E
    }
    c.edx = c.esi + 0x3u;  // 00542415 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00542418 push edx
    Push(c, c.esi);  // 00542419 push esi
    c.ecx = c.esp + 0x2Cu;  // 0054241A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00542423);  // 0054241E call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00542423 mov eax, [esp+0x24]
    c.ebx = R32(c.esp + 0x2Cu);  // 00542427 mov ebx, [esp+0x2C]
    c.ebp = c.edi + c.eax * 1;  // 0054242B lea ebp, [edi+eax*1]
loc_0054242E:
    c.ecx = R32(c.ebp);  // 0054242E mov ecx, [ebp]
    Push(c, c.ecx);  // 00542431 push ecx
    CallAt(c, R32(0x922B90u), 0x00542438);  // 00542432 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00542438 add eax, 0x32
    W32(c.esp + 0x18u, c.eax);  // 0054243B mov [esp+0x18], eax
    c.eax = c.esi - 0x1u;  // 0054243F lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 00542442 add esp, 0x04
    if (c.eax >= c.ebx) {  // 00542447 jb 0x00542462
        c.edx = c.esi + 0x3u;  // 00542449 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0054244C push edx
        Push(c, c.esi);  // 0054244D push esi
        c.ecx = c.esp + 0x2Cu;  // 0054244E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00542457);  // 00542452 call 0x00015A90
        c.eax = R32(c.esp + 0x24u);  // 00542457 mov eax, [esp+0x24]
        c.ebx = R32(c.esp + 0x2Cu);  // 0054245B mov ebx, [esp+0x2C]
        c.ebp = c.edi + c.eax * 1;  // 0054245F lea ebp, [edi+eax*1]
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00542462 fild [esp+0x14]
    c.eax = R32(c.ebp);  // 00542466 mov eax, [ebp]
    c.ecx = c.esp + 0x30u;  // 00542469 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0054246D push ecx
    FstpF(c, c.esp + 0x18u);  // 0054246E fstp [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 00542472 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00542476 push edx
    Push(c, c.eax);  // 00542477 push eax
    CallAt(c, R32(0x922558u), 0x0054247E);  // 00542478 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0054247E add esp, 0x0C
    c.esi = c.esi + 1u;  // 00542481 inc esi
    c.ecx = 0u;  // 00542482 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00542484 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00542487 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0054248C setl cl
    c.eax = c.ecx;  // 0054248F mov eax, ecx
    if (c.eax != 0) goto loc_005423F0;  // 00542493 jnz 0x005423F0
    c.edi = 0u;  // 00542499 xor edi, edi
loc_0054249B:
    c.eax = R32(c.esp + 0x24u);  // 0054249B mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005424A1 mov byte ptr [esp+0x44], 0x01
    if (ua != ub) {  // 005424A6 jz 0x005424B1
        Push(c, c.eax);  // 005424A8 push eax
        CallAt(c, 0x002F5E10, 0x005424AE);  // 005424A9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005424AE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005424B1 mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005424B7 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 005424BF jz 0x005424CA
        Push(c, c.eax);  // 005424C1 push eax
        CallAt(c, 0x002F5E10, 0x005424C7);  // 005424C2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005424C7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 005424CA mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 005424CE pop edi
    c.esi = Pop(c);  // 005424CF pop esi
    c.ebp = Pop(c);  // 005424D0 pop ebp
    W32(c.fs_base, c.ecx);  // 005424D1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005424D8 pop ebx
    c.esp = c.esp + 0x38u;  // 005424D9 add esp, 0x38
    return Ret(c);  // 005424DC ret
}

// BroLvl_kasserine_Event6DestroyFirstExit (00543760): calls the script interface's G_CreateCodNote ("event6"), Scr_WaitTill, the script interface's GScr_GetEntArray ("ev06_destroy_first_exit"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev06_destroy_first_exit_target"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Ent_PlaySoundWithNotify ("bldg_exp_b"), the script interface's GScr_PlaySound ("Building_explo"), the script interface's G_StartCodNote, Scr_Wait, the script interface's GScr_GetEntArray ("first_exit_rubble_clip"), BroScr_TriggerOn, the script interface's GScr_DisconnectPaths, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x5B1AF321, 0x450CA000, 0x40000000, 0x3EB851EC, 0xF95C2FCF, 0x3F000000, 0x3F800000, 0xED1E5513); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Event2Dialogue; in an SEH frame, its script strings released
void BroLvl_kasserine_Event6DestroyFirstExit(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00543760 push 0xFFFFFFFF
    Push(c, 0x34A866u);  // 00543762 push 0x34A866
    c.eax = R32(c.fs_base);  // 00543767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054376D push eax
    W32(c.fs_base, c.esp);  // 0054376E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00543775 sub esp, 0x2C
    Push(c, c.ebp);  // 00543778 push ebp
    Push(c, c.esi);  // 00543779 push esi
    Push(c, c.edi);  // 0054377A push edi
    Push(c, 0x7FCF40u);  // 0054377B push 0x7FCF40
    c.ecx = c.esp + 0x10u;  // 00543780 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00543789);  // 00543784 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 00543789 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x0u);  // 0054378F mov dword ptr [esp+0x40], 0x00
    if (ua != 0) {  // 00543797 jz 0x0054379E
        c.eax = c.eax + 0x6u;  // 00543799 add eax, 0x06
        goto loc_005437A0;  // 0054379C jmp 0x005437A0
    }
    c.eax = 0u;  // 0054379E xor eax, eax
loc_005437A0:
    Push(c, 0x1u);  // 005437A0 push 0x01
    Push(c, 0x0u);  // 005437A2 push 0x00
    Push(c, 0x0u);  // 005437A4 push 0x00
    Push(c, 0x5B1AF321u);  // 005437A6 push 0x5B1AF321
    Push(c, c.eax);  // 005437AB push eax
    CallAt(c, R32(0x922A30u), 0x005437B2);  // 005437AC call [0x00922A30]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005437B2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005437B5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005437B8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 005437BC mov [esp+0x10], eax
    W32(c.esp + 0x40u, c.ebp);  // 005437C0 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005437C9);  // 005437C4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005437C9 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005437D0 jz 0x005437D7
        c.ecx = c.eax + 0x4u;  // 005437D2 lea ecx, [eax+0x04]
        goto loc_005437D9;  // 005437D5 jmp 0x005437D9
    }
    c.ecx = 0u;  // 005437D7 xor ecx, ecx
loc_005437D9:
    c.eax = 0x5B1AF321u;  // 005437D9 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 005437DE push eax
    Push(c, c.ecx);  // 005437DF push ecx
    c.ecx = R32(c.ecx);  // 005437E0 mov ecx, [ecx]
    c.eax = c.esp;  // 005437E2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005437E4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005437E8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005437EF);  // 005437EA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005437EF add esp, 0x08
    Push(c, 0x803B80u);  // 005437F2 push 0x803B80
    c.ecx = c.esp + 0x10u;  // 005437F7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00543800);  // 005437FB call 0x0011EB50
    Push(c, 0x0u);  // 00543800 push 0x00
    Push(c, 0x0u);  // 00543802 push 0x00
    Push(c, 0x0u);  // 00543804 push 0x00
    c.edx = c.esp + 0x18u;  // 00543806 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0054380A push 0xD786B4C
    Push(c, c.edx);  // 0054380F push edx
    W32(c.esp + 0x54u, 0x1u);  // 00543810 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0054381E);  // 00543818 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054381E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00543821 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00543825 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 00543827 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00543830);  // 0054382B call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00543830 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00543835 push eax
    Push(c, c.ecx);  // 00543836 push ecx
    c.eax = c.esp;  // 00543837 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00543839 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0054383D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00543844);  // 0054383F call 0x0011E570
    c.eax = R32(0x921E04u);  // 00543844 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00543849 add esp, 0x08
    if (c.eax != 0) {  // 0054384E jz 0x00543855
        c.ecx = c.eax + 0x4u;  // 00543850 lea ecx, [eax+0x04]
        goto loc_00543857;  // 00543853 jmp 0x00543857
    }
    c.ecx = 0u;  // 00543855 xor ecx, ecx
loc_00543857:
    c.xmm[0] = X86Xmm{};  // 00543857 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0054385A mov esi, [ecx]
    Push(c, 0x18u);  // 0054385C push 0x18
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0054385E movss [esp+0x10], xmm0
    c.edi = c.eax + 0x8C0u;  // 00543864 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00543870);  // 0054386A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543870 add esp, 0x04
    if (c.eax != 0) {  // 00543875 jz 0x0054389C
        c.edx = R32(c.esp + 0xCu);  // 00543877 mov edx, [esp+0x0C]
        W32(c.eax, 0x8023D4u);  // 0054387B mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00543881 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00543888 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0054388B mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0054388D mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x6u);  // 00543890 mov dword ptr [eax+0x10], 0x06
        W32(c.eax + 0x14u, c.edx);  // 00543897 mov [eax+0x14], edx
        goto loc_0054389E;  // 0054389A jmp 0x0054389E
    }
    c.eax = 0u;  // 0054389C xor eax, eax
loc_0054389E:
    Push(c, 0x0u);  // 0054389E push 0x00
    Push(c, c.eax);  // 005438A0 push eax
    Push(c, c.esi);  // 005438A1 push esi
    Push(c, 0x0u);  // 005438A2 push 0x00
    Push(c, 0x0u);  // 005438A4 push 0x00
    Push(c, 0x0u);  // 005438A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005438AE);  // 005438A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005438AE add esp, 0x18
    Push(c, 0x803B60u);  // 005438B1 push 0x803B60
    c.ecx = c.esp + 0x10u;  // 005438B6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005438BF);  // 005438BA call 0x0011EB50
    Push(c, 0x0u);  // 005438BF push 0x00
    Push(c, 0x0u);  // 005438C1 push 0x00
    Push(c, 0x0u);  // 005438C3 push 0x00
    c.eax = c.esp + 0x18u;  // 005438C5 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005438C9 push 0xD786B4C
    Push(c, c.eax);  // 005438CE push eax
    W32(c.esp + 0x54u, 0x2u);  // 005438CF mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x005438DD);  // 005438D7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005438DD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005438E0 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005438E4 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005438E6 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005438EF);  // 005438EA call 0x0011D640
    c.ecx = R32(0x921E04u);  // 005438EF mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x924u);  // 005438F5 mov edi, [ecx+0x924]
    Push(c, 0x14u);  // 005438FB push 0x14
    CallAt(c, R32(0x922928u), 0x00543903);  // 005438FD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543903 add esp, 0x04
    if (c.eax != 0) {  // 00543908 jz 0x00543923
        W32(c.eax, 0x802434u);  // 0054390A mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 00543910 mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 00543917 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0054391A mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0054391D mov byte ptr [eax+0x10], 0x01
        goto loc_00543925;  // 00543921 jmp 0x00543925
    }
    c.eax = 0u;  // 00543923 xor eax, eax
loc_00543925:
    Push(c, 0x0u);  // 00543925 push 0x00
    Push(c, c.eax);  // 00543927 push eax
    Push(c, c.edi);  // 00543928 push edi
    Push(c, 0x0u);  // 00543929 push 0x00
    Push(c, 0x0u);  // 0054392B push 0x00
    Push(c, 0x0u);  // 0054392D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543935);  // 0054392F call [0x0092216C]
    c.edx = c.esp + 0x44u;  // 00543935 lea edx, [esp+0x44]
    Push(c, c.esi);  // 00543939 push esi
    Push(c, c.edx);  // 0054393A push edx
    CallAt(c, R32(0x922BA0u), 0x00543941);  // 0054393B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00543941 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00543943 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 0054394B mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054394F mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00543952 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00543956 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00543959 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0054395D push ecx
    c.edx = c.esp + 0x38u;  // 0054395E lea edx, [esp+0x38]
    Push(c, c.edx);  // 00543962 push edx
    W32(c.esp + 0x50u, c.eax);  // 00543963 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00543967 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0054396D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00543973 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x0054397F);  // 00543979 call [0x00922290]
    c.eax = c.esp + 0x54u;  // 0054397F lea eax, [esp+0x54]
    Push(c, c.esi);  // 00543983 push esi
    Push(c, c.eax);  // 00543984 push eax
    CallAt(c, R32(0x922B20u), 0x0054398B);  // 00543985 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054398B mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0054398D mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00543991 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00543994 push 0x450CA000
    c.ecx = c.esp + 0x54u;  // 00543999 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0054399D push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0054399E mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 005439A2 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005439A5 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005439AA push 0x3EB851EC
    W32(c.esp + 0x68u, c.eax);  // 005439AF mov [esp+0x68], eax
    CallAt(c, R32(0x922444u), 0x005439B9);  // 005439B3 call [0x00922444]
    c.esp = c.esp + 0x40u;  // 005439B9 add esp, 0x40
    Push(c, 0x802C78u);  // 005439BC push 0x802C78
    c.ecx = c.esp + 0x10u;  // 005439C1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005439CA);  // 005439C5 call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 005439CA mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 005439CE mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 005439D2 mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 005439D6 push 0x00
    W32(c.esp + 0x24u, c.edx);  // 005439D8 mov [esp+0x24], edx
    Push(c, 0x0u);  // 005439DC push 0x00
    c.edx = c.esp + 0x28u;  // 005439DE lea edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 005439E2 mov [esp+0x2C], eax
    Push(c, c.edx);  // 005439E6 push edx
    c.eax = c.esp + 0x18u;  // 005439E7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005439EB push eax
    Push(c, c.esi);  // 005439EC push esi
    W32(c.esp + 0x54u, 0x3u);  // 005439ED mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x3Cu, c.ecx);  // 005439F5 mov [esp+0x3C], ecx
    CallAt(c, R32(0x9221E0u), 0x005439FF);  // 005439F9 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 005439FF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00543A02 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 00543A06 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00543A0F);  // 00543A0A call 0x0011D640
    Push(c, 0x802C68u);  // 00543A0F push 0x802C68
    c.ecx = c.esp + 0x10u;  // 00543A14 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00543A1D);  // 00543A18 call 0x0011EB50
    Push(c, 0x0u);  // 00543A1D push 0x00
    Push(c, 0x0u);  // 00543A1F push 0x00
    Push(c, 0x0u);  // 00543A21 push 0x00
    c.ecx = c.esp + 0x18u;  // 00543A23 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00543A27 push ecx
    Push(c, c.esi);  // 00543A28 push esi
    W32(c.esp + 0x54u, 0x4u);  // 00543A29 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221DCu), 0x00543A37);  // 00543A31 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00543A37 add esp, 0x14
    W32(c.esp + 0x40u, c.ebp);  // 00543A3A mov [esp+0x40], ebp
    c.ecx = c.esp + 0xCu;  // 00543A3E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00543A47);  // 00543A42 call 0x0011D640
    c.edx = R32(c.esp + 0x10u);  // 00543A47 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 00543A4B push 0x00
    Push(c, 0xF95C2FCFu);  // 00543A4D push 0xF95C2FCF
    Push(c, c.edx);  // 00543A52 push edx
    CallAt(c, R32(0x922A34u), 0x00543A59);  // 00543A53 call [0x00922A34]
    Push(c, 0x3F000000u);  // 00543A59 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00543A63);  // 00543A5E call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00543A63 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00543A68 add esp, 0x10
    Push(c, 0x803B48u);  // 00543A6B push 0x803B48
    c.ecx = c.esp + 0x10u;  // 00543A70 lea ecx, [esp+0x10]
    W8(c.eax + 0x930u, uint8_t(0x0u));  // 00543A74 mov byte ptr [eax+0x930], 0x00
    CallAt(c, 0x0011EB50, 0x00543A80);  // 00543A7B call 0x0011EB50
    Push(c, 0x0u);  // 00543A80 push 0x00
    Push(c, 0x0u);  // 00543A82 push 0x00
    Push(c, 0x0u);  // 00543A84 push 0x00
    c.ecx = c.esp + 0x18u;  // 00543A86 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00543A8A push 0xD786B4C
    Push(c, c.ecx);  // 00543A8F push ecx
    W32(c.esp + 0x54u, 0x5u);  // 00543A90 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x00543A9E);  // 00543A98 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00543A9E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00543AA1 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00543AA5 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 00543AA7 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00543AB0);  // 00543AAB call 0x0011D640
    Push(c, c.ecx);  // 00543AB0 push ecx
    c.eax = c.esp;  // 00543AB1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00543AB3 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00543AB7 mov [eax], esi
    CallAt(c, 0x0019B940, 0x00543ABE);  // 00543AB9 call 0x0019B940
    Push(c, c.esi);  // 00543ABE push esi
    CallAt(c, R32(0x922570u), 0x00543AC5);  // 00543ABF call [0x00922570]
    c.eax = R32(0x921E04u);  // 00543AC5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00543ACA add esp, 0x08
    if (c.eax != 0) {  // 00543ACF jz 0x00543AD6
        c.ecx = c.eax + 0x4u;  // 00543AD1 lea ecx, [eax+0x04]
        goto loc_00543AD8;  // 00543AD4 jmp 0x00543AD8
    }
    c.ecx = 0u;  // 00543AD6 xor ecx, ecx
loc_00543AD8:
    c.xmm[0] = X86Xmm{};  // 00543AD8 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 00543ADB mov esi, [ecx]
    Push(c, 0x18u);  // 00543ADD push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00543ADF movss [esp+0x14], xmm0
    c.edi = c.eax + 0x8C0u;  // 00543AE5 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00543AF1);  // 00543AEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543AF1 add esp, 0x04
    if (c.eax != 0) {  // 00543AF6 jz 0x00543B1D
        c.ecx = R32(c.esp + 0x10u);  // 00543AF8 mov ecx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 00543AFC mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00543B02 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00543B09 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00543B0C mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00543B0E mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x7u);  // 00543B11 mov dword ptr [eax+0x10], 0x07
        W32(c.eax + 0x14u, c.ecx);  // 00543B18 mov [eax+0x14], ecx
        goto loc_00543B1F;  // 00543B1B jmp 0x00543B1F
    }
    c.eax = 0u;  // 00543B1D xor eax, eax
loc_00543B1F:
    Push(c, 0x0u);  // 00543B1F push 0x00
    Push(c, c.eax);  // 00543B21 push eax
    Push(c, c.esi);  // 00543B22 push esi
    Push(c, 0x0u);  // 00543B23 push 0x00
    Push(c, 0x0u);  // 00543B25 push 0x00
    Push(c, 0x0u);  // 00543B27 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543B2F);  // 00543B29 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00543B2F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00543B39);  // 00543B34 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00543B39 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 00543B3E add esp, 0x1C
    if (c.eax != 0) {  // 00543B43 jz 0x00543B4A
        c.eax = c.eax + 0x4u;  // 00543B45 add eax, 0x04
        goto loc_00543B4C;  // 00543B48 jmp 0x00543B4C
    }
    c.eax = 0u;  // 00543B4A xor eax, eax
loc_00543B4C:
    c.edx = R32(c.eax);  // 00543B4C mov edx, [eax]
    Push(c, 0xED1E5513u);  // 00543B4E push 0xED1E5513
    Push(c, c.edx);  // 00543B53 push edx
    CallAt(c, R32(0x9221A4u), 0x00543B5A);  // 00543B54 call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 00543B5A mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 00543B5E add esp, 0x08
    c.edi = Pop(c);  // 00543B61 pop edi
    c.esi = Pop(c);  // 00543B62 pop esi
    W32(c.fs_base, c.ecx);  // 00543B63 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00543B6A pop ebp
    c.esp = c.esp + 0x38u;  // 00543B6B add esp, 0x38
    return Ret(c);  // 00543B6E ret
}

// BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_finished_spawning (0054DAC0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_EndOn, ScrField_hce8a66f4_IsDefined, ScrField_hce8a66f4, the script interface's 0x17710, ScrField_h6e62eedd_IsDefined, ScrField_h6e62eedd, Scr_Wait, ScrField_h02d62a20_IsDefined, ScrField_h02d62a20, the script interface's GScr_ForceSpawn, the script interface's Scr_DoSpawnUnnamed, ScrWait_NotifyName ("finished spawning"), Scr_StartThreadFunctor1 (2 times), BroLvl_kasserine_WaitTill_5324E0, ScrField_script_delay_IsDefined, ScrField_script_delay, Scr_Wait, ScrField_script_delay_min_IsDefined, ScrField_script_delay_max_IsDefined, ScrField_script_delay_max, ScrField_script_delay_min (2 times), the script interface's Scr_RandomFloat (2 times), Scr_Wait (3 times), the script interface's 0x17710
void BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_finished_spawning(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 0054DAC0 sub esp, 0x18
    Push(c, c.ebx);  // 0054DAC3 push ebx
    Push(c, c.ebp);  // 0054DAC4 push ebp
    Push(c, c.esi);  // 0054DAC5 push esi
    c.esi = R32(c.esp + 0x28u);  // 0054DAC6 mov esi, [esp+0x28]
    Push(c, c.edi);  // 0054DACA push edi
    Push(c, c.esi);  // 0054DACB push esi
    CallAt(c, 0x0011DB20, 0x0054DAD1);  // 0054DACC call 0x0011DB20
    c.edi = c.eax;  // 0054DAD1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054DAD3 add esp, 0x04
    if (c.edi == 0) {  // 0054DAD8 jnz 0x0054DADF
        c.edi = 0x922E94u;  // 0054DADA mov edi, 0x922E94
    }
    Push(c, 0xF928FA88u);  // 0054DADF push 0xF928FA88
    c.ecx = c.edi;  // 0054DAE4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054DAEB);  // 0054DAE6 call 0x0011DB70
    if (c.eax == 0) {  // 0054DAED jnz 0x0054DB09
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0054DAEF mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 0054DAF4 mov byte ptr [esp+0x2C], al
        c.ecx = R32(c.esp + 0x2Cu);  // 0054DAF8 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0054DAFC push ecx
        Push(c, 0xF928FA88u);  // 0054DAFD push 0xF928FA88
        c.ecx = c.edi;  // 0054DB02 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054DB09);  // 0054DB04 call 0x0011EA10
    }
    Push(c, c.esi);  // 0054DB09 push esi
    CallAt(c, 0x0011DB20, 0x0054DB0F);  // 0054DB0A call 0x0011DB20
    c.edi = c.eax;  // 0054DB0F mov edi, eax
    c.esp = c.esp + 0x4u;  // 0054DB11 add esp, 0x04
    if (c.edi == 0) {  // 0054DB16 jnz 0x0054DB1D
        c.edi = 0x922E94u;  // 0054DB18 mov edi, 0x922E94
    }
    Push(c, 0xF928FA88u);  // 0054DB1D push 0xF928FA88
    c.ecx = c.edi;  // 0054DB22 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0054DB29);  // 0054DB24 call 0x0011DB70
    if (c.eax == 0) {  // 0054DB2B jnz 0x0054DB48
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054DB2D mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 0054DB33 mov byte ptr [esp+0x2C], dl
        c.eax = R32(c.esp + 0x2Cu);  // 0054DB37 mov eax, [esp+0x2C]
        Push(c, c.eax);  // 0054DB3B push eax
        Push(c, 0xF928FA88u);  // 0054DB3C push 0xF928FA88
        c.ecx = c.edi;  // 0054DB41 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0054DB48);  // 0054DB43 call 0x0011EA10
    }
    Push(c, 0x603369C3u);  // 0054DB48 push 0x603369C3
    Push(c, c.esi);  // 0054DB4D push esi
    W8(c.eax, uint8_t(0x1u));  // 0054DB4E mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922188u), 0x0054DB57);  // 0054DB51 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0054DB57 add esp, 0x04
    c.eax = c.esp;  // 0054DB5A mov eax, esp
    c.ecx = c.esp + 0x30u;  // 0054DB5C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0054DB60 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 0054DB61 mov dword ptr [esp+0x1C], 0x00
    c.ebp = 0x1u;  // 0054DB69 mov ebp, 0x01
    W32(c.eax, c.esi);  // 0054DB6E mov [eax], esi
    CallAt(c, 0x00195BD0, 0x0054DB75);  // 0054DB70 call 0x00195BD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DB75 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DB77 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0054DBAE;  // 0054DB7C jz 0x0054DBAE
    Push(c, c.ecx);  // 0054DB7E push ecx
    c.eax = c.esp;  // 0054DB7F mov eax, esp
    W32(c.eax, c.esi);  // 0054DB81 mov [eax], esi
    CallAt(c, 0x00195B80, 0x0054DB88);  // 0054DB83 call 0x00195B80
    c.edx = R32(c.eax);  // 0054DB88 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 0054DB8A add esp, 0x04
    W32(c.esp + 0x2Cu, c.edx);  // 0054DB8D mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0054DB91 movss xmm0, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0054DB9E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0054DBA2 cvttss2si ebp, xmm0
    if (EvenParity(ua & ub)) goto loc_0054DBAE;  // 0054DBA6 jp 0x0054DBAE
    c.ebp = R32(0x922EC0u);  // 0054DBA8 mov ebp, [0x00922EC0]
loc_0054DBAE:
    Push(c, c.esi);  // 0054DBAE push esi
    CallAt(c, R32(0x922B88u), 0x0054DBB5);  // 0054DBAF call [0x00922B88]
    c.ecx = 0u;  // 0054DBB5 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0054DBB7 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0054DBBC setnle cl
    c.eax = c.ecx;  // 0054DBBF mov eax, ecx
    if (c.eax == 0) goto loc_0054DDEE;  // 0054DBC3 jz 0x0054DDEE
    c.ebx = R32(c.esp + 0x30u);  // 0054DBC9 mov ebx, [esp+0x30]
    c.ecx = c.ecx;  // 0054DBCD lea ecx, [ecx]
loc_0054DBD0:
    Push(c, c.ecx);  // 0054DBD0 push ecx
    c.eax = c.esp;  // 0054DBD1 mov eax, esp
    c.edx = c.esp + 0x30u;  // 0054DBD3 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0054DBD7 push edx
    W32(c.eax, c.esi);  // 0054DBD8 mov [eax], esi
    CallAt(c, 0x00193280, 0x0054DBDF);  // 0054DBDA call 0x00193280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DBDF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DBE1 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0054DBE6 jz 0x0054DC03
        Push(c, c.ecx);  // 0054DBE8 push ecx
        c.eax = c.esp;  // 0054DBE9 mov eax, esp
        W32(c.eax, c.esi);  // 0054DBEB mov [eax], esi
        CallAt(c, 0x00193230, 0x0054DBF2);  // 0054DBED call 0x00193230
        c.eax = R32(c.eax);  // 0054DBF2 mov eax, [eax]
        c.ecx = c.eax;  // 0054DBF4 mov ecx, eax
        Push(c, c.ecx);  // 0054DBF6 push ecx
        W32(c.esp + 0x20u, c.eax);  // 0054DBF7 mov [esp+0x20], eax
        CallAt(c, 0x0011E4F0, 0x0054DC00);  // 0054DBFB call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 0054DC00 add esp, 0x08
    }
    Push(c, c.ecx);  // 0054DC03 push ecx
    c.eax = c.esp;  // 0054DC04 mov eax, esp
    c.edx = c.esp + 0x14u;  // 0054DC06 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0054DC0A push edx
    W32(c.eax, c.esi);  // 0054DC0B mov [eax], esi
    CallAt(c, 0x00191380, 0x0054DC12);  // 0054DC0D call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DC12 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DC14 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0054DC39;  // 0054DC19 jz 0x0054DC39
    Push(c, c.ecx);  // 0054DC1B push ecx
    c.eax = c.esp;  // 0054DC1C mov eax, esp
    W32(c.eax, c.esi);  // 0054DC1E mov [eax], esi
    CallAt(c, 0x00191340, 0x0054DC25);  // 0054DC20 call 0x00191340
    c.ecx = R32(c.eax);  // 0054DC25 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0054DC27 add esp, 0x04
    if (c.ecx == 0) goto loc_0054DC39;  // 0054DC2C jz 0x0054DC39
    Push(c, 0x0u);  // 0054DC2E push 0x00
    Push(c, c.esi);  // 0054DC30 push esi
    CallAt(c, R32(0x922520u), 0x0054DC37);  // 0054DC31 call [0x00922520]
    goto loc_0054DC42;  // 0054DC37 jmp 0x0054DC42
loc_0054DC39:
    Push(c, 0x0u);  // 0054DC39 push 0x00
    Push(c, c.esi);  // 0054DC3B push esi
    CallAt(c, R32(0x922518u), 0x0054DC42);  // 0054DC3C call [0x00922518]
loc_0054DC42:
    c.edi = c.eax;  // 0054DC42 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0054DC44 add esp, 0x08
    Push(c, c.edi);  // 0054DC47 push edi
    CallAt(c, R32(0x922214u), 0x0054DC4E);  // 0054DC48 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054DC4E add esp, 0x04
    if (c.eax == 0) goto loc_0054DDCF;  // 0054DC53 jz 0x0054DDCF
    Push(c, 0x7F6000u);  // 0054DC59 push 0x7F6000
    Push(c, c.ecx);  // 0054DC5E push ecx
    c.eax = c.esp;  // 0054DC5F mov eax, esp
    W32(c.eax, c.edi);  // 0054DC61 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0054DC68);  // 0054DC63 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0054DC68 add esp, 0x08
    if (c.ebx == 0) goto loc_0054DCA0;  // 0054DC6D jz 0x0054DCA0
    c.eax = c.ebx;  // 0054DC6F mov eax, ebx
    c.eax = c.eax - 1u;  // 0054DC71 dec eax
    if (c.eax != 0) {  // 0054DC72 jz 0x0054DC85
        c.eax = c.eax - 1u;  // 0054DC74 dec eax
        if (c.eax != 0) {  // 0054DC75 jz 0x0054DC7E
            c.eax = 0x531240u;  // 0054DC77 mov eax, 0x531240
            goto loc_0054DC8A;  // 0054DC7C jmp 0x0054DC8A
        }
        c.eax = 0x534E60u;  // 0054DC7E mov eax, 0x534E60
        goto loc_0054DC8A;  // 0054DC83 jmp 0x0054DC8A
    }
    c.eax = 0x549FD0u;  // 0054DC85 mov eax, 0x549FD0
loc_0054DC8A:
    Push(c, c.ecx);  // 0054DC8A push ecx
    c.ecx = c.esp;  // 0054DC8B mov ecx, esp
    Push(c, c.eax);  // 0054DC8D push eax
    Push(c, 0x0u);  // 0054DC8E push 0x00
    Push(c, 0x0u);  // 0054DC90 push 0x00
    Push(c, 0x0u);  // 0054DC92 push 0x00
    Push(c, 0x0u);  // 0054DC94 push 0x00
    W32(c.ecx, c.edi);  // 0054DC96 mov [ecx], edi
    CallAt(c, 0x0011A910, 0x0054DC9D);  // 0054DC98 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0054DC9D add esp, 0x18
loc_0054DCA0:
    c.eax = R32(0x921E04u);  // 0054DCA0 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8C0u);  // 0054DCA5 mov eax, [eax+0x8C0]
    c.ecx = 0u;  // 0054DCAB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 0054DCB0 setl cl
    c.eax = c.ecx;  // 0054DCB3 mov eax, ecx
    if (c.eax != 0) {  // 0054DCB7 jz 0x0054DCD3
        Push(c, c.ecx);  // 0054DCB9 push ecx
        c.eax = c.esp;  // 0054DCBA mov eax, esp
        Push(c, 0x534240u);  // 0054DCBC push 0x534240
        Push(c, 0x0u);  // 0054DCC1 push 0x00
        Push(c, 0x0u);  // 0054DCC3 push 0x00
        Push(c, 0x0u);  // 0054DCC5 push 0x00
        Push(c, 0x0u);  // 0054DCC7 push 0x00
        W32(c.eax, c.edi);  // 0054DCC9 mov [eax], edi
        CallAt(c, 0x0011A910, 0x0054DCD0);  // 0054DCCB call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0054DCD0 add esp, 0x18
    }
    Push(c, c.ecx);  // 0054DCD3 push ecx
    c.eax = c.esp;  // 0054DCD4 mov eax, esp
    W32(c.eax, c.edi);  // 0054DCD6 mov [eax], edi
    CallAt(c, 0x005324E0, 0x0054DCDD);  // 0054DCD8 call 0x005324E0
    c.eax = c.esp;  // 0054DCDD mov eax, esp
    c.edx = c.esp + 0x15u;  // 0054DCDF lea edx, [esp+0x15]
    Push(c, c.edx);  // 0054DCE3 push edx
    W32(c.eax, c.esi);  // 0054DCE4 mov [eax], esi
    CallAt(c, 0x00190EC0, 0x0054DCEB);  // 0054DCE6 call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DCEB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DCED add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 0054DCF2 push ecx
    c.eax = c.esp;  // 0054DCF3 mov eax, esp
    W32(c.eax, c.esi);  // 0054DCF5 mov [eax], esi
    if (ua != 0) {  // 0054DCF7 jz 0x0054DD0E
        CallAt(c, 0x00190E70, 0x0054DCFE);  // 0054DCF9 call 0x00190E70
        c.eax = R32(c.eax);  // 0054DCFE mov eax, [eax]
        Push(c, c.eax);  // 0054DD00 push eax
        CallAt(c, 0x0011E4F0, 0x0054DD06);  // 0054DD01 call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 0054DD06 add esp, 0x08
        goto loc_0054DDB1;  // 0054DD09 jmp 0x0054DDB1
    }
    c.ecx = c.esp + 0x16u;  // 0054DD0E lea ecx, [esp+0x16]
    Push(c, c.ecx);  // 0054DD12 push ecx
    CallAt(c, 0x00190540, 0x0054DD18);  // 0054DD13 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DD18 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DD1A add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0054DD95;  // 0054DD1F jz 0x0054DD95
    Push(c, c.ecx);  // 0054DD21 push ecx
    c.eax = c.esp;  // 0054DD22 mov eax, esp
    c.edx = c.esp + 0x17u;  // 0054DD24 lea edx, [esp+0x17]
    Push(c, c.edx);  // 0054DD28 push edx
    W32(c.eax, c.esi);  // 0054DD29 mov [eax], esi
    CallAt(c, 0x0018FB60, 0x0054DD30);  // 0054DD2B call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0054DD30 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0054DD32 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0054DD95;  // 0054DD37 jz 0x0054DD95
    Push(c, c.ecx);  // 0054DD39 push ecx
    c.eax = c.esp;  // 0054DD3A mov eax, esp
    W32(c.eax, c.esi);  // 0054DD3C mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0054DD43);  // 0054DD3E call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 0054DD43 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0054DD47 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0054DD49 movss [esp+0x20], xmm0
    W32(c.eax, c.esi);  // 0054DD4F mov [eax], esi
    CallAt(c, 0x001904F0, 0x0054DD56);  // 0054DD51 call 0x001904F0
    LoadSS(c, 0, R32(c.eax));  // 0054DD56 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0054DD5A mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0054DD5C movss [esp+0x24], xmm0
    W32(c.eax, c.esi);  // 0054DD62 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0054DD69);  // 0054DD64 call 0x001904F0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0054DD69 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0054DD6F subss xmm0, [esp+0x24]
    c.edi = c.eax;  // 0054DD75 mov edi, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0054DD77 movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x0054DD82);  // 0054DD7C call [0x00922230]
    c.eax = R32(c.edi);  // 0054DD82 mov eax, [edi]
    W32(c.esp + 0x28u, c.eax);  // 0054DD84 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 0054DD88 fld [esp+0x28]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0054DD8C fadd st0, st1
    FstpF(c, c.esp);  // 0054DD8E fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0054DD91 fstp st0
    goto loc_0054DDA9;  // 0054DD93 jmp 0x0054DDA9
loc_0054DD95:
    Push(c, 0x40800000u);  // 0054DD95 push 0x40800000
    CallAt(c, R32(0x922230u), 0x0054DDA0);  // 0054DD9A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0054DDA0 fadd [0x0083ECE8]
    FstpF(c, c.esp);  // 0054DDA6 fstp [esp]
loc_0054DDA9:
    CallAt(c, 0x0011E4F0, 0x0054DDAE);  // 0054DDA9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0054DDAE add esp, 0x04
loc_0054DDB1:
    c.edi = R32(c.esp + 0x14u);  // 0054DDB1 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 0054DDB5 push ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0054DDB6 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 0054DDBA movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0054DDC4);  // 0054DDBF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0054DDC4 add esp, 0x04
    c.edi = c.edi + c.ebp;  // 0054DDC7 add edi, ebp
    W32(c.esp + 0x14u, c.edi);  // 0054DDC9 mov [esp+0x14], edi
    goto loc_0054DDDC;  // 0054DDCD jmp 0x0054DDDC
loc_0054DDCF:
    Push(c, 0x40000000u);  // 0054DDCF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0054DDD9);  // 0054DDD4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0054DDD9 add esp, 0x04
loc_0054DDDC:
    Push(c, c.esi);  // 0054DDDC push esi
    CallAt(c, R32(0x922B88u), 0x0054DDE3);  // 0054DDDD call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 0054DDE3 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_0054DBD0;  // 0054DDE8 jnle 0x0054DBD0
loc_0054DDEE:
    c.edi = Pop(c);  // 0054DDEE pop edi
    c.esi = Pop(c);  // 0054DDEF pop esi
    c.ebp = Pop(c);  // 0054DDF0 pop ebp
    c.ebx = Pop(c);  // 0054DDF1 pop ebx
    c.esp = c.esp + 0x18u;  // 0054DDF2 add esp, 0x18
    return Ret(c);  // 0054DDF5 ret
}

// BroLvl_kassrine_DynArray_Resize_TriggerOn_ev06_running_away_enemy_spaw (00557DAD): calls DynArray_Resize, BroScr_TriggerOn, the script interface's GScr_GetEntArray ("ev06_running_away_enemy_spawn01"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, Scr_Wait, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Actor_SetAllowedStances (4 times), the script interface's Ent_SetSightFlags (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0x3F800000, 0x5B5BA628, 0x40000000, 0xC1165808); threads of BroScr_FloodSpawnerTriggerThink, BroLvl_kasserine_Event6DestroyFirstExit, BroLvl_kasserine_Ev06RunningAway; in an SEH frame, its script strings released
void BroLvl_kassrine_DynArray_Resize_TriggerOn_ev06_running_away_enemy_spaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00557DAD lea ecx, [ecx]
loc_00557DB0:
    if (c.esi < c.eax) {  // 00557DB2 jnb 0x00557DBD
        c.eax = R32(c.esp + 0x30u);  // 00557DB4 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 00557DB8 lea eax, [eax+esi*4]
        goto loc_00557DD5;  // 00557DBB jmp 0x00557DD5
    }
    c.eax = c.esi + 0x1u;  // 00557DBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00557DC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00557DC3 push ecx
    Push(c, c.eax);  // 00557DC4 push eax
    c.ecx = c.esp + 0x38u;  // 00557DC5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00557DCE);  // 00557DC9 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00557DCE mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 00557DD2 lea eax, [edx+esi*4]
loc_00557DD5:
    c.eax = R32(c.eax);  // 00557DD5 mov eax, [eax]
    Push(c, c.ecx);  // 00557DD7 push ecx
    c.ecx = c.esp;  // 00557DD8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557DDA mov [esp+0x30], esp
    W32(c.ecx, c.eax);  // 00557DDE mov [ecx], eax
    CallAt(c, 0x0019B940, 0x00557DE5);  // 00557DE0 call 0x0019B940
    c.eax = R32(c.esp + 0x3Cu);  // 00557DE5 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00557DE9 add esp, 0x04
    c.esi = c.esi + 1u;  // 00557DEC inc esi
    c.ecx = 0u;  // 00557DED xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00557DF1 setl cl
    if (c.ecx != c.ebp) goto loc_00557DB0;  // 00557DF6 jnz 0x00557DB0
    Push(c, 0x80469Cu);  // 00557DF8 push 0x80469C
    c.ecx = c.esp + 0x1Cu;  // 00557DFD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00557E06);  // 00557E01 call 0x0011EB50
    Push(c, c.ebp);  // 00557E06 push ebp
    Push(c, c.ebp);  // 00557E07 push ebp
    Push(c, c.ebp);  // 00557E08 push ebp
    c.ecx = c.esp + 0x24u;  // 00557E09 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00557E0D push 0xD786B4C
    Push(c, c.ecx);  // 00557E12 push ecx
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 00557E13 mov byte ptr [esp+0x70], 0x15
    CallAt(c, R32(0x9221C4u), 0x00557E1E);  // 00557E18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00557E1E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00557E21 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00557E25 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00557E27 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00557E30);  // 00557E2B call 0x0011D640
    Push(c, 0xCu);  // 00557E30 push 0x0C
    CallAt(c, R32(0x922928u), 0x00557E38);  // 00557E32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557E38 add esp, 0x04
    if (c.eax != c.ebp) {  // 00557E3D jz 0x00557E51
        W32(c.eax, 0x7F5BA0u);  // 00557E3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00557E45 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00557E4C mov [eax+0x08], esi
        goto loc_00557E53;  // 00557E4F jmp 0x00557E53
    }
    c.eax = 0u;  // 00557E51 xor eax, eax
loc_00557E53:
    Push(c, c.ebp);  // 00557E53 push ebp
    Push(c, c.eax);  // 00557E54 push eax
    Push(c, c.esi);  // 00557E55 push esi
    Push(c, c.ebp);  // 00557E56 push ebp
    Push(c, c.ebp);  // 00557E57 push ebp
    Push(c, c.ebp);  // 00557E58 push ebp
    CallAt(c, R32(0x92216Cu), 0x00557E5F);  // 00557E59 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557E5F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00557E64 add esp, 0x18
    if (c.eax != c.ebp) {  // 00557E69 jz 0x00557E70
        c.eax = c.eax + 0x4u;  // 00557E6B add eax, 0x04
        goto loc_00557E72;  // 00557E6E jmp 0x00557E72
    }
    c.eax = 0u;  // 00557E70 xor eax, eax
loc_00557E72:
    c.esi = R32(c.eax);  // 00557E72 mov esi, [eax]
    Push(c, 0xCu);  // 00557E74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00557E7C);  // 00557E76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557E7C add esp, 0x04
    if (c.eax != c.ebp) {  // 00557E81 jz 0x00557E95
        W32(c.eax, 0x7F5BA0u);  // 00557E83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x543760u);  // 00557E89 mov dword ptr [eax+0x04], 0x543760
        W32(c.eax + 0x8u, c.esi);  // 00557E90 mov [eax+0x08], esi
        goto loc_00557E97;  // 00557E93 jmp 0x00557E97
    }
    c.eax = 0u;  // 00557E95 xor eax, eax
loc_00557E97:
    Push(c, c.ebp);  // 00557E97 push ebp
    Push(c, c.eax);  // 00557E98 push eax
    Push(c, c.esi);  // 00557E99 push esi
    Push(c, c.ebp);  // 00557E9A push ebp
    Push(c, c.ebp);  // 00557E9B push ebp
    Push(c, c.ebp);  // 00557E9C push ebp
    CallAt(c, R32(0x92216Cu), 0x00557EA3);  // 00557E9D call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557EA3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00557EA8 add esp, 0x18
    if (c.eax != c.ebp) {  // 00557EAD jz 0x00557EB4
        c.ecx = c.eax + 0x4u;  // 00557EAF lea ecx, [eax+0x04]
        goto loc_00557EB6;  // 00557EB2 jmp 0x00557EB6
    }
    c.ecx = 0u;  // 00557EB4 xor ecx, ecx
loc_00557EB6:
    c.edx = R32(c.ecx);  // 00557EB6 mov edx, [ecx]
    c.eax = 0xED1E5513u;  // 00557EB8 mov eax, 0xED1E5513
    Push(c, c.eax);  // 00557EBD push eax
    Push(c, c.ecx);  // 00557EBE push ecx
    c.eax = c.esp;  // 00557EBF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00557EC1 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00557EC5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00557ECC);  // 00557EC7 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00557ECC add esp, 0x04
    c.eax = c.esp;  // 00557ECF mov eax, esp
    W32(c.eax, 0x19u);  // 00557ED1 mov dword ptr [eax], 0x19
    W32(c.esp + 0x30u, c.esp);  // 00557ED7 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00557EDB push ecx
    c.eax = c.esp;  // 00557EDC mov eax, esp
    W32(c.eax, 0x8u);  // 00557EDE mov dword ptr [eax], 0x08
    W32(c.esp + 0x34u, c.esp);  // 00557EE4 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00557EE8 push ecx
    c.ecx = R32(0x921E04u);  // 00557EE9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 00557EEF mov edx, [ecx+0x924]
    c.eax = c.esp;  // 00557EF5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00557EF7 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00557EFB mov [eax], edx
    CallAt(c, 0x005394F0, 0x00557F02);  // 00557EFD call 0x005394F0
    Push(c, 0x3F800000u);  // 00557F02 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00557F0C);  // 00557F07 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00557F0C add esp, 0x0C
    c.ecx = c.esp;  // 00557F0F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557F11 mov [esp+0x30], esp
    Push(c, 0x804694u);  // 00557F15 push 0x804694
    CallAt(c, 0x0011EB50, 0x00557F1F);  // 00557F1A call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00557F1F lea eax, [esp+0x30]
    Push(c, c.eax);  // 00557F23 push eax
    CallAt(c, 0x001AA3B0, 0x00557F29);  // 00557F24 call 0x001AA3B0
    c.ecx = R32(c.eax);  // 00557F29 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 00557F2B mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 00557F31 mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 00557F35 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 00557F3B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00557F3F push ecx
    Push(c, c.eax);  // 00557F40 push eax
    CallAt(c, R32(0x922618u), 0x00557F47);  // 00557F41 call [0x00922618]
    c.eax = R32(0x921E04u);  // 00557F47 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00557F4C add esp, 0x10
    if (c.eax != c.ebp) {  // 00557F51 jz 0x00557F58
        c.eax = c.eax + 0x4u;  // 00557F53 add eax, 0x04
        goto loc_00557F5A;  // 00557F56 jmp 0x00557F5A
    }
    c.eax = 0u;  // 00557F58 xor eax, eax
loc_00557F5A:
    c.eax = R32(c.eax);  // 00557F5A mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00557F5C push 0x5B5BA628
    Push(c, c.eax);  // 00557F61 push eax
    CallAt(c, R32(0x9221A4u), 0x00557F68);  // 00557F62 call [0x009221A4]
    Push(c, 0x40000000u);  // 00557F68 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00557F72);  // 00557F6D call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00557F72 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00557F78 mov eax, [edx+0x890]
    Push(c, 0x70B89A4u);  // 00557F7E push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557F83 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557F88 push 0x738B1A5
    Push(c, c.eax);  // 00557F8D push eax
    CallAt(c, R32(0x922710u), 0x00557F94);  // 00557F8E call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557F94 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00557F99 mov eax, [eax+0x848]
    Push(c, 0x70B89A4u);  // 00557F9F push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FA4 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FA9 push 0x738B1A5
    Push(c, c.eax);  // 00557FAE push eax
    CallAt(c, R32(0x922710u), 0x00557FB5);  // 00557FAF call [0x00922710]
    c.ecx = R32(0x921E04u);  // 00557FB5 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00557FBB mov eax, [ecx+0x934]
    Push(c, 0x70B89A4u);  // 00557FC1 push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FC6 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FCB push 0x738B1A5
    Push(c, c.eax);  // 00557FD0 push eax
    CallAt(c, R32(0x922710u), 0x00557FD7);  // 00557FD1 call [0x00922710]
    c.edx = R32(0x921E04u);  // 00557FD7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00557FDD mov eax, [edx+0x860]
    Push(c, 0x70B89A4u);  // 00557FE3 push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FE8 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FED push 0x738B1A5
    Push(c, c.eax);  // 00557FF2 push eax
    CallAt(c, R32(0x922710u), 0x00557FF9);  // 00557FF3 call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557FF9 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 00557FFE mov eax, [eax+0x890]
    c.esp = c.esp + 0x4Cu;  // 00558004 add esp, 0x4C
    Push(c, c.ebp);  // 00558007 push ebp
    Push(c, c.ebp);  // 00558008 push ebp
    Push(c, c.ebp);  // 00558009 push ebp
    Push(c, c.eax);  // 0055800A push eax
    CallAt(c, R32(0x9223A0u), 0x00558011);  // 0055800B call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00558011 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 00558017 mov eax, [ecx+0x848]
    Push(c, c.ebp);  // 0055801D push ebp
    Push(c, c.ebp);  // 0055801E push ebp
    Push(c, c.ebp);  // 0055801F push ebp
    Push(c, c.eax);  // 00558020 push eax
    CallAt(c, R32(0x9223A0u), 0x00558027);  // 00558021 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 00558027 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055802D mov eax, [edx+0x934]
    Push(c, c.ebp);  // 00558033 push ebp
    Push(c, c.ebp);  // 00558034 push ebp
    Push(c, c.ebp);  // 00558035 push ebp
    Push(c, c.eax);  // 00558036 push eax
    CallAt(c, R32(0x9223A0u), 0x0055803D);  // 00558037 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 0055803D mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 00558042 mov eax, [eax+0x860]
    Push(c, c.ebp);  // 00558048 push ebp
    Push(c, c.ebp);  // 00558049 push ebp
    Push(c, c.ebp);  // 0055804A push ebp
    Push(c, c.eax);  // 0055804B push eax
    CallAt(c, R32(0x9223A0u), 0x00558052);  // 0055804C call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00558052 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00558057 add esp, 0x40
    if (c.eax != c.ebp) {  // 0055805C jz 0x00558063
        c.eax = c.eax + 0x4u;  // 0055805E add eax, 0x04
        goto loc_00558065;  // 00558061 jmp 0x00558065
    }
    c.eax = 0u;  // 00558063 xor eax, eax
loc_00558065:
    c.esi = R32(c.eax);  // 00558065 mov esi, [eax]
    Push(c, 0xCu);  // 00558067 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055806F);  // 00558069 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055806F add esp, 0x04
    if (c.eax != c.ebp) {  // 00558074 jz 0x00558088
        W32(c.eax, 0x7F5BA0u);  // 00558076 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x555EA0u);  // 0055807C mov dword ptr [eax+0x04], 0x555EA0
        W32(c.eax + 0x8u, c.esi);  // 00558083 mov [eax+0x08], esi
        goto loc_0055808A;  // 00558086 jmp 0x0055808A
    }
    c.eax = 0u;  // 00558088 xor eax, eax
loc_0055808A:
    Push(c, c.ebp);  // 0055808A push ebp
    Push(c, c.eax);  // 0055808B push eax
    Push(c, c.esi);  // 0055808C push esi
    Push(c, c.ebp);  // 0055808D push ebp
    Push(c, c.ebp);  // 0055808E push ebp
    Push(c, c.ebp);  // 0055808F push ebp
    CallAt(c, R32(0x92216Cu), 0x00558096);  // 00558090 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 00558096 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0055809A add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x5Cu, c.edi);  // 0055809F mov [esp+0x5C], edi
    if (ua != ub) {  // 005580A3 jz 0x005580AE
        Push(c, c.eax);  // 005580A5 push eax
        CallAt(c, 0x002F5E10, 0x005580AB);  // 005580A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005580AB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 005580AE mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 005580B2 pop edi
    c.esi = Pop(c);  // 005580B3 pop esi
    c.ebp = Pop(c);  // 005580B4 pop ebp
    W32(c.fs_base, c.ecx);  // 005580B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005580BC pop ebx
    c.esp = c.esp + 0x50u;  // 005580BD add esp, 0x50
    return Ret(c);  // 005580C0 ret
}

// BroLvl_kasserine_Checkpoint4Trucks (0055AB90): calls BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetEntArray ("checkpoint4"), BroScr_TriggerOn, BroLvl_kassrine_GetOrigin_Spawn_script_origin (2 times), Scr_WaitFrames, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_FindZone ("kasserine_gmc_truck"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev04_vehicles_bone_out_trigger"), Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("objective_done"), BroLvl_kasserine_DeleteAxis, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x93C97595, 0x903F3474); sets to 1 the byte +0x928 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Ev04TrucksBoneOut; in an SEH frame, its script strings released
void BroLvl_kasserine_Checkpoint4Trucks(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0055AB90 push 0xFFFFFFFF
    Push(c, 0x34B737u);  // 0055AB92 push 0x34B737
    c.eax = R32(c.fs_base);  // 0055AB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055AB9D push eax
    W32(c.fs_base, c.esp);  // 0055AB9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0055ABA5 sub esp, 0x18
    Push(c, c.esi);  // 0055ABA8 push esi
    Push(c, c.ecx);  // 0055ABA9 push ecx
    c.ecx = c.esp;  // 0055ABAA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0055ABAC mov [esp+0x0C], esp
    Push(c, 0x804B5Cu);  // 0055ABB0 push 0x804B5C
    CallAt(c, 0x0011EB50, 0x0055ABBA);  // 0055ABB5 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0055ABBA lea eax, [esp+0x08]
    Push(c, c.eax);  // 0055ABBE push eax
    CallAt(c, 0x001AA3B0, 0x0055ABC4);  // 0055ABBF call 0x001AA3B0
    c.ecx = R32(0x921E04u);  // 0055ABC4 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0055ABCA mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0xCu;  // 0055ABD0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0055ABD4 push edx
    Push(c, c.eax);  // 0055ABD5 push eax
    CallAt(c, R32(0x922618u), 0x0055ABDC);  // 0055ABD6 call [0x00922618]
    c.eax = R32(0x921E04u);  // 0055ABDC mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055ABE1 add esp, 0x10
    if (c.eax != 0) {  // 0055ABE6 jz 0x0055ABED
        c.eax = c.eax + 0x4u;  // 0055ABE8 add eax, 0x04
        goto loc_0055ABEF;  // 0055ABEB jmp 0x0055ABEF
    }
    c.eax = 0u;  // 0055ABED xor eax, eax
loc_0055ABEF:
    c.esi = R32(c.eax);  // 0055ABEF mov esi, [eax]
    Push(c, 0xCu);  // 0055ABF1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055ABF9);  // 0055ABF3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055ABF9 add esp, 0x04
    if (c.eax != 0) {  // 0055ABFE jz 0x0055AC12
        W32(c.eax, 0x7F5BA0u);  // 0055AC00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x538F90u);  // 0055AC06 mov dword ptr [eax+0x04], 0x538F90
        W32(c.eax + 0x8u, c.esi);  // 0055AC0D mov [eax+0x08], esi
        goto loc_0055AC14;  // 0055AC10 jmp 0x0055AC14
    }
    c.eax = 0u;  // 0055AC12 xor eax, eax
loc_0055AC14:
    Push(c, 0x0u);  // 0055AC14 push 0x00
    Push(c, c.eax);  // 0055AC16 push eax
    Push(c, c.esi);  // 0055AC17 push esi
    Push(c, 0x0u);  // 0055AC18 push 0x00
    Push(c, 0x0u);  // 0055AC1A push 0x00
    Push(c, 0x0u);  // 0055AC1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055AC24);  // 0055AC1E call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055AC24 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055AC29 add esp, 0x18
    if (c.eax != 0) {  // 0055AC2E jz 0x0055AC35
        c.ecx = c.eax + 0x4u;  // 0055AC30 lea ecx, [eax+0x04]
        goto loc_0055AC37;  // 0055AC33 jmp 0x0055AC37
    }
    c.ecx = 0u;  // 0055AC35 xor ecx, ecx
loc_0055AC37:
    c.eax = 0x5BD86D7Cu;  // 0055AC37 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 0055AC3C push eax
    Push(c, c.ecx);  // 0055AC3D push ecx
    c.ecx = R32(c.ecx);  // 0055AC3E mov ecx, [ecx]
    c.eax = c.esp;  // 0055AC40 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0055AC42 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0055AC46 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0055AC4D);  // 0055AC48 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055AC4D mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x87Cu);  // 0055AC52 mov ecx, [eax+0x87C]
    c.edx = 0u;  // 0055AC58 xor edx, edx
    c.esp = c.esp + 0x8u;  // 0055AC5A add esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 0055AC60 setl dl
    if (c.edx != 0) {  // 0055AC65 jz 0x0055ACBD
        Push(c, 0x804B50u);  // 0055AC67 push 0x804B50
        c.ecx = c.esp + 0xCu;  // 0055AC6C lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0055AC75);  // 0055AC70 call 0x0011EB50
        Push(c, c.ecx);  // 0055AC75 push ecx
        W32(c.esp + 0x10u, c.esp);  // 0055AC76 mov [esp+0x10], esp
        c.esi = c.esp;  // 0055AC7A mov esi, esp
        Push(c, 0x0u);  // 0055AC7C push 0x00
        Push(c, 0x0u);  // 0055AC7E push 0x00
        Push(c, 0x0u);  // 0055AC80 push 0x00
        c.edx = c.esp + 0x18u;  // 0055AC82 lea edx, [esp+0x18]
        Push(c, 0x93C97595u);  // 0055AC86 push 0x93C97595
        Push(c, c.edx);  // 0055AC8B push edx
        W32(c.esp + 0x3Cu, 0x0u);  // 0055AC8C mov dword ptr [esp+0x3C], 0x00
        CallAt(c, R32(0x9221C4u), 0x0055AC9A);  // 0055AC94 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0055AC9A add esp, 0x14
        W32(c.esi, c.eax);  // 0055AC9D mov [esi], eax
        CallAt(c, 0x0019B940, 0x0055ACA4);  // 0055AC9F call 0x0019B940
        c.esp = c.esp + 0x4u;  // 0055ACA4 add esp, 0x04
        c.ecx = c.esp + 0x8u;  // 0055ACA7 lea ecx, [esp+0x08]
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0055ACAB mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0055ACB8);  // 0055ACB3 call 0x0011D640
        goto loc_0055ADB9;  // 0055ACB8 jmp 0x0055ADB9
    }
    if (c.ecx != 0x4u) goto loc_0055ADBE;  // 0055ACC0 jnz 0x0055ADBE
    LoadSS(c, 0, R32(0x804B4Cu));  // 0055ACC6 movss xmm0, dword ptr [0x00804B4C]
    c.eax = R32(c.eax + 0x934u);  // 0055ACCE mov eax, [eax+0x934]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0055ACD4 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x804B48u));  // 0055ACDA movss xmm0, dword ptr [0x00804B48]
    c.edx = R32(c.esp + 0x10u);  // 0055ACE2 mov edx, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 0055ACE6 sub esp, 0x0C
    c.ecx = c.esp;  // 0055ACE9 mov ecx, esp
    W32(c.ecx, c.edx);  // 0055ACEB mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055ACED movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0055ACF3 mov edx, [esp+0x20]
    LoadSS(c, 0, R32(0x7F8040u));  // 0055ACF7 movss xmm0, dword ptr [0x007F8040]
    W32(c.ecx + 0x4u, c.edx);  // 0055ACFF mov [ecx+0x04], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0055AD02 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0055AD08 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 0055AD0C push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0055AD0D mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0055AD10 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0055AD12 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0055AD16 mov [ecx], eax
    CallAt(c, 0x00531AA0, 0x0055AD1D);  // 0055AD18 call 0x00531AA0
    LoadSS(c, 0, R32(0x804B4Cu));  // 0055AD1D movss xmm0, dword ptr [0x00804B4C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055AD25 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F8980u));  // 0055AD2B movss xmm0, dword ptr [0x007F8980]
    c.edx = R32(c.esp + 0x20u);  // 0055AD33 mov edx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0055AD37 add esp, 0x04
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0055AD3A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7F8040u));  // 0055AD40 movss xmm0, dword ptr [0x007F8040]
    c.eax = R32(c.esp + 0x20u);  // 0055AD48 mov eax, [esp+0x20]
    c.ecx = c.esp;  // 0055AD4C mov ecx, esp
    W32(c.ecx, c.edx);  // 0055AD4E mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0055AD50 mov [ecx+0x04], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0055AD53 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0055AD59 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 0055AD5D push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0055AD5E mov [ecx+0x08], edx
    c.ecx = R32(0x921E04u);  // 0055AD61 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0055AD67 mov edx, [ecx+0x860]
    c.eax = c.esp;  // 0055AD6D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0055AD6F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0055AD73 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x0055AD7A);  // 0055AD75 call 0x00531AA0
    Push(c, 0xAu);  // 0055AD7A push 0x0A
    CallAt(c, 0x0011E540, 0x0055AD81);  // 0055AD7C call 0x0011E540
    c.esp = c.esp + 0x10u;  // 0055AD81 add esp, 0x10
    c.ecx = c.esp;  // 0055AD84 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0055AD86 mov [esp+0x10], esp
    Push(c, 0x804B5Cu);  // 0055AD8A push 0x804B5C
    CallAt(c, 0x0011EB50, 0x0055AD94);  // 0055AD8F call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0055AD94 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0055AD98 push eax
    CallAt(c, 0x001AA3B0, 0x0055AD9E);  // 0055AD99 call 0x001AA3B0
    c.ecx = R32(0x921E04u);  // 0055AD9E mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0055ADA4 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 0055ADAA lea edx, [esp+0x10]
    Push(c, c.edx);  // 0055ADAE push edx
    Push(c, c.eax);  // 0055ADAF push eax
    CallAt(c, R32(0x922618u), 0x0055ADB6);  // 0055ADB0 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 0055ADB6 add esp, 0x10
loc_0055ADB9:
    c.eax = R32(0x921E04u);  // 0055ADB9 mov eax, [0x00921E04]
loc_0055ADBE:
    c.ecx = R32(c.eax + 0x7F8u);  // 0055ADBE mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 0055ADC4 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 0055ADCA push ecx
    Push(c, c.eax);  // 0055ADCB push eax
    CallAt(c, R32(0x92268Cu), 0x0055ADD2);  // 0055ADCC call [0x0092268C]
    c.eax = R32(0x921E04u);  // 0055ADD2 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055ADD7 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 0055ADDD mov eax, [eax+0x934]
    Push(c, c.ecx);  // 0055ADE3 push ecx
    Push(c, c.eax);  // 0055ADE4 push eax
    CallAt(c, R32(0x92268Cu), 0x0055ADEB);  // 0055ADE5 call [0x0092268C]
    c.esp = c.esp + 0x10u;  // 0055ADEB add esp, 0x10
    Push(c, 0x804B34u);  // 0055ADEE push 0x804B34
    c.ecx = c.esp + 0xCu;  // 0055ADF3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0055ADFC);  // 0055ADF7 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0055ADFC lea eax, [esp+0x08]
    Push(c, c.eax);  // 0055AE00 push eax
    W32(c.esp + 0x28u, 0x1u);  // 0055AE01 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922494u), 0x0055AE0F);  // 0055AE09 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0055AE0F mov ecx, [0x00921E04]
    W32(c.ecx + 0x968u, c.eax);  // 0055AE15 mov [ecx+0x968], eax
    c.esp = c.esp + 0x4u;  // 0055AE1B add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 0055AE1E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0055AE22 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055AE2F);  // 0055AE2A call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055AE2F mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x968u);  // 0055AE35 mov esi, [edx+0x968]
    Push(c, 0x0u);  // 0055AE3B push 0x00
    Push(c, c.esi);  // 0055AE3D push esi
    CallAt(c, R32(0x9224A4u), 0x0055AE44);  // 0055AE3E call [0x009224A4]
    Push(c, c.esi);  // 0055AE44 push esi
    CallAt(c, 0x0011E780, 0x0055AE4A);  // 0055AE45 call 0x0011E780
    c.eax = R32(0x921E04u);  // 0055AE4A mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055AE4F add esp, 0x0C
    Push(c, 0x804B14u);  // 0055AE52 push 0x804B14
    c.ecx = c.esp + 0xCu;  // 0055AE57 lea ecx, [esp+0x0C]
    W8(c.eax + 0x928u, uint8_t(0x1u));  // 0055AE5B mov byte ptr [eax+0x928], 0x01
    CallAt(c, 0x0011EB50, 0x0055AE67);  // 0055AE62 call 0x0011EB50
    Push(c, 0x0u);  // 0055AE67 push 0x00
    Push(c, 0x0u);  // 0055AE69 push 0x00
    Push(c, 0x0u);  // 0055AE6B push 0x00
    c.ecx = c.esp + 0x14u;  // 0055AE6D lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0055AE71 push 0xD786B4C
    Push(c, c.ecx);  // 0055AE76 push ecx
    W32(c.esp + 0x38u, 0x2u);  // 0055AE77 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x0055AE85);  // 0055AE7F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055AE85 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0055AE88 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0055AE8C mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0055AE8E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055AE9B);  // 0055AE96 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0055AE9B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055AEA0 push eax
    Push(c, c.ecx);  // 0055AEA1 push ecx
    c.eax = c.esp;  // 0055AEA2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0055AEA4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0055AEA8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055AEAF);  // 0055AEAA call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0055AEAF add esp, 0x04
    c.ecx = c.esp;  // 0055AEB2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0055AEB4 mov [esp+0x10], esp
    Push(c, 0x804B0Cu);  // 0055AEB8 push 0x804B0C
    CallAt(c, 0x0011EB50, 0x0055AEC2);  // 0055AEBD call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0055AEC2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0055AEC6 push edx
    CallAt(c, 0x001AA3B0, 0x0055AECC);  // 0055AEC7 call 0x001AA3B0
    c.eax = R32(c.eax);  // 0055AECC mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 0055AECE mov ecx, [0x00921E04]
    c.edx = c.esp + 0xCu;  // 0055AED4 lea edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 0055AED8 mov [esp+0x0C], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 0055AEDC mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 0055AEE2 push edx
    Push(c, c.eax);  // 0055AEE3 push eax
    CallAt(c, R32(0x922618u), 0x0055AEEA);  // 0055AEE4 call [0x00922618]
    c.eax = R32(0x921E04u);  // 0055AEEA mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055AEEF add esp, 0x10
    if (c.eax != 0) {  // 0055AEF4 jz 0x0055AEFB
        c.eax = c.eax + 0x4u;  // 0055AEF6 add eax, 0x04
        goto loc_0055AEFD;  // 0055AEF9 jmp 0x0055AEFD
    }
    c.eax = 0u;  // 0055AEFB xor eax, eax
loc_0055AEFD:
    c.esi = R32(c.eax);  // 0055AEFD mov esi, [eax]
    Push(c, 0xCu);  // 0055AEFF push 0x0C
    CallAt(c, R32(0x922928u), 0x0055AF07);  // 0055AF01 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055AF07 add esp, 0x04
    if (c.eax != 0) {  // 0055AF0C jz 0x0055AF20
        W32(c.eax, 0x7F5BA0u);  // 0055AF0E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54FE50u);  // 0055AF14 mov dword ptr [eax+0x04], 0x54FE50
        W32(c.eax + 0x8u, c.esi);  // 0055AF1B mov [eax+0x08], esi
        goto loc_0055AF22;  // 0055AF1E jmp 0x0055AF22
    }
    c.eax = 0u;  // 0055AF20 xor eax, eax
loc_0055AF22:
    Push(c, 0x0u);  // 0055AF22 push 0x00
    Push(c, c.eax);  // 0055AF24 push eax
    Push(c, c.esi);  // 0055AF25 push esi
    Push(c, 0x0u);  // 0055AF26 push 0x00
    Push(c, 0x0u);  // 0055AF28 push 0x00
    Push(c, 0x0u);  // 0055AF2A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055AF32);  // 0055AF2C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055AF32 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055AF37 add esp, 0x18
    if (c.eax != 0) {  // 0055AF3C jz 0x0055AF43
        c.ecx = c.eax + 0x4u;  // 0055AF3E lea ecx, [eax+0x04]
        goto loc_0055AF45;  // 0055AF41 jmp 0x0055AF45
    }
    c.ecx = 0u;  // 0055AF43 xor ecx, ecx
loc_0055AF45:
    Push(c, 0x802DDCu);  // 0055AF45 push 0x802DDC
    Push(c, c.ecx);  // 0055AF4A push ecx
    c.ecx = R32(c.ecx);  // 0055AF4B mov ecx, [ecx]
    c.eax = c.esp;  // 0055AF4D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0055AF4F mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0055AF53 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055AF5A);  // 0055AF55 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0055AF5A add esp, 0x08
    CallAt(c, 0x005419D0, 0x0055AF62);  // 0055AF5D call 0x005419D0
    c.eax = R32(0x921E04u);  // 0055AF62 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055AF69 jz 0x0055AF70
        c.eax = c.eax + 0x4u;  // 0055AF6B add eax, 0x04
        goto loc_0055AF72;  // 0055AF6E jmp 0x0055AF72
    }
    c.eax = 0u;  // 0055AF70 xor eax, eax
loc_0055AF72:
    c.edx = R32(c.eax);  // 0055AF72 mov edx, [eax]
    Push(c, 0x903F3474u);  // 0055AF74 push 0x903F3474
    Push(c, c.edx);  // 0055AF79 push edx
    CallAt(c, R32(0x9221A4u), 0x0055AF80);  // 0055AF7A call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055AF80 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055AF85 add esp, 0x08
    if (c.eax != 0) {  // 0055AF8A jz 0x0055AF91
        c.eax = c.eax + 0x4u;  // 0055AF8C add eax, 0x04
        goto loc_0055AF93;  // 0055AF8F jmp 0x0055AF93
    }
    c.eax = 0u;  // 0055AF91 xor eax, eax
loc_0055AF93:
    c.esi = R32(c.eax);  // 0055AF93 mov esi, [eax]
    Push(c, 0xCu);  // 0055AF95 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055AF9D);  // 0055AF97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055AF9D add esp, 0x04
    if (c.eax != 0) {  // 0055AFA2 jz 0x0055AFB6
        W32(c.eax, 0x7F5BA0u);  // 0055AFA4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x55AB50u);  // 0055AFAA mov dword ptr [eax+0x04], 0x55AB50
        W32(c.eax + 0x8u, c.esi);  // 0055AFB1 mov [eax+0x08], esi
        goto loc_0055AFB8;  // 0055AFB4 jmp 0x0055AFB8
    }
    c.eax = 0u;  // 0055AFB6 xor eax, eax
loc_0055AFB8:
    Push(c, 0x0u);  // 0055AFB8 push 0x00
    Push(c, c.eax);  // 0055AFBA push eax
    Push(c, c.esi);  // 0055AFBB push esi
    Push(c, 0x0u);  // 0055AFBC push 0x00
    Push(c, 0x0u);  // 0055AFBE push 0x00
    Push(c, 0x0u);  // 0055AFC0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055AFC8);  // 0055AFC2 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 0055AFC8 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0055AFCC add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0055AFCF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0055AFD6 pop esi
    c.esp = c.esp + 0x24u;  // 0055AFD7 add esp, 0x24
    return Ret(c);  // 0055AFDA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005365D0) { decomp::BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06(ctx); }
DECOMP_FUNC(0053BAC0) { decomp::BroLvl_kassrine_script_delay_min_script_delay_max_start(ctx); }
DECOMP_FUNC(00542130) { decomp::BroLvl_kasserine_Event5InitialBattleCleared(ctx); }
DECOMP_FUNC(00543760) { decomp::BroLvl_kasserine_Event6DestroyFirstExit(ctx); }
DECOMP_FUNC(0054DAC0) { decomp::BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find_finished_spawning(ctx); }
DECOMP_FUNC(00557DAD) { decomp::BroLvl_kassrine_DynArray_Resize_TriggerOn_ev06_running_away_enemy_spaw(ctx); }
DECOMP_FUNC(0055AB90) { decomp::BroLvl_kasserine_Checkpoint4Trucks(ctx); }
