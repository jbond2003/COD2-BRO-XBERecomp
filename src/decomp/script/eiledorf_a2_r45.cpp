// script / EILEDORF mission section, agent 2 round 45: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_eiledorf_GetEntArray_WaitTill_bridge_sherman3 (00746600): calls the script interface's GScr_GetEntArray ("bridge_sherman3"), Scr_WaitTill, the script interface's GScr_GetEntArray ("bridge_walk5"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk7"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk6"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk4"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("exp_bridge"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_pontoon1"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("bridge_pontoon2"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("bridge_pontoon3"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's GScr_GetEntArray ("bridge_pontoon4"), the script interface's GScr_RotateTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk1"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk3"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk2"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("bridge_walk8"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("bridge_walk9"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_eiledorf_GetEntArray_WaitTill_bridge_sherman3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00746600 push 0xFFFFFFFF
    Push(c, 0x366160u);  // 00746602 push 0x366160
    c.eax = R32(c.fs_base);  // 00746607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074660D push eax
    W32(c.fs_base, c.esp);  // 0074660E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00746615 sub esp, 0x40
    Push(c, c.ebx);  // 00746618 push ebx
    Push(c, c.esi);  // 00746619 push esi
    Push(c, c.edi);  // 0074661A push edi
    Push(c, 0x81E924u);  // 0074661B push 0x81E924
    c.ecx = c.esp + 0x10u;  // 00746620 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746629);  // 00746624 call 0x0011EB50
    Push(c, 0x1u);  // 00746629 push 0x01
    Push(c, 0x0u);  // 0074662B push 0x00
    Push(c, 0x0u);  // 0074662D push 0x00
    c.eax = c.esp + 0x18u;  // 0074662F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746633 push 0xD786B4C
    Push(c, c.eax);  // 00746638 push eax
    W32(c.esp + 0x68u, 0x0u);  // 00746639 mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x00746647);  // 00746641 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00746647 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074664A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074664D lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00746651 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746653 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074665C);  // 00746657 call 0x0011D640
    Push(c, c.edi);  // 0074665C push edi
    CallAt(c, R32(0x922214u), 0x00746663);  // 0074665D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00746663 add esp, 0x04
    if (c.eax == 0) goto loc_007473D4;  // 00746668 jz 0x007473D4
    c.ecx = R32(0x922030u);  // 0074666E mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x963u)));  // 00746674 mov al, byte ptr [ecx+0x963]
    if ((c.eax & 0xFF) == 0) {  // 0074667C jnz 0x00746698
        c.eax = 0x45574D94u;  // 0074667E mov eax, 0x45574D94
        Push(c, c.eax);  // 00746683 push eax
        Push(c, c.ecx);  // 00746684 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00746685 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00746688 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0074668A mov [esp+0x14], esp
        W32(c.eax, c.ecx);  // 0074668E mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00746695);  // 00746690 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00746695 add esp, 0x08
    }
    Push(c, 0x81ED3Cu);  // 00746698 push 0x81ED3C
    c.ecx = c.esp + 0x10u;  // 0074669D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007466A6);  // 007466A1 call 0x0011EB50
    Push(c, 0x0u);  // 007466A6 push 0x00
    Push(c, 0x0u);  // 007466A8 push 0x00
    Push(c, 0x0u);  // 007466AA push 0x00
    c.edx = c.esp + 0x18u;  // 007466AC lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007466B0 push 0xD786B4C
    Push(c, c.edx);  // 007466B5 push edx
    W32(c.esp + 0x68u, 0x1u);  // 007466B6 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x007466C4);  // 007466BE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007466C4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007466C7 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007466CB mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 007466CD mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x007466D6);  // 007466D1 call 0x0011D640
    Push(c, 0x81EAA4u);  // 007466D6 push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 007466DB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007466E4);  // 007466DF call 0x0011EB50
    Push(c, 0x0u);  // 007466E4 push 0x00
    Push(c, 0x0u);  // 007466E6 push 0x00
    Push(c, 0x0u);  // 007466E8 push 0x00
    c.eax = c.esp + 0x18u;  // 007466EA lea eax, [esp+0x18]
    Push(c, c.eax);  // 007466EE push eax
    Push(c, c.ebx);  // 007466EF push ebx
    W32(c.esp + 0x68u, 0x2u);  // 007466F0 mov dword ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221DCu), 0x007466FE);  // 007466F8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007466FE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746701 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746705 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074670E);  // 00746709 call 0x0011D640
    Push(c, 0x3F800000u);  // 0074670E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00746718);  // 00746713 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00746718 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 0074671B push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 00746720 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746729);  // 00746724 call 0x0011EB50
    Push(c, 0x0u);  // 00746729 push 0x00
    Push(c, 0x0u);  // 0074672B push 0x00
    Push(c, 0xBD1FE198u);  // 0074672D push 0xBD1FE198
    c.ecx = c.esp + 0x18u;  // 00746732 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00746736 push ecx
    Push(c, c.ebx);  // 00746737 push ebx
    W32(c.esp + 0x68u, 0x3u);  // 00746738 mov dword ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x00746746);  // 00746740 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746746 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746749 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074674D mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746756);  // 00746751 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 00746756 lea edx, [esp+0x1C]
    Push(c, c.ebx);  // 0074675A push ebx
    Push(c, c.edx);  // 0074675B push edx
    CallAt(c, R32(0x922B20u), 0x00746762);  // 0074675C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746762 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00746764 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00746768 mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 0074676B push 0x453B8000
    c.ecx = c.esp + 0x1Cu;  // 00746770 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00746774 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00746775 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00746779 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0074677C push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00746781 push 0x3F0CCCCD
    W32(c.esp + 0x30u, c.eax);  // 00746786 mov [esp+0x30], eax
    CallAt(c, R32(0x922444u), 0x00746790);  // 0074678A call [0x00922444]
    Push(c, 0x3E800000u);  // 00746790 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0074679A);  // 00746795 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0074679A add esp, 0x1C
    Push(c, 0x81ED2Cu);  // 0074679D push 0x81ED2C
    c.ecx = c.esp + 0x10u;  // 007467A2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007467AB);  // 007467A6 call 0x0011EB50
    Push(c, 0x0u);  // 007467AB push 0x00
    Push(c, 0x0u);  // 007467AD push 0x00
    Push(c, 0x0u);  // 007467AF push 0x00
    W32(c.esp + 0x60u, 0x4u);  // 007467B1 mov dword ptr [esp+0x60], 0x04
    Push(c, 0xD786B4Cu);  // 007467B9 push 0xD786B4C
    c.edx = c.esp + 0x1Cu;  // 007467BE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007467C2 push edx
    CallAt(c, R32(0x9221C4u), 0x007467C9);  // 007467C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007467C9 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007467CC lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007467D0 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 007467D2 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x007467DB);  // 007467D6 call 0x0011D640
    Push(c, 0x81EAA4u);  // 007467DB push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 007467E0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007467E9);  // 007467E4 call 0x0011EB50
    Push(c, 0x0u);  // 007467E9 push 0x00
    Push(c, 0x0u);  // 007467EB push 0x00
    Push(c, 0x0u);  // 007467ED push 0x00
    c.eax = c.esp + 0x18u;  // 007467EF lea eax, [esp+0x18]
    Push(c, c.eax);  // 007467F3 push eax
    Push(c, c.ebx);  // 007467F4 push ebx
    W32(c.esp + 0x68u, 0x5u);  // 007467F5 mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221DCu), 0x00746803);  // 007467FD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746803 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746806 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074680A mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746813);  // 0074680E call 0x0011D640
    Push(c, 0x3F800000u);  // 00746813 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074681D);  // 00746818 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074681D add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00746820 push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 00746825 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074682E);  // 00746829 call 0x0011EB50
    Push(c, 0x0u);  // 0074682E push 0x00
    Push(c, 0x0u);  // 00746830 push 0x00
    Push(c, 0xBD1FE198u);  // 00746832 push 0xBD1FE198
    c.ecx = c.esp + 0x18u;  // 00746837 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074683B push ecx
    Push(c, c.ebx);  // 0074683C push ebx
    W32(c.esp + 0x68u, 0x6u);  // 0074683D mov dword ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221DCu), 0x0074684B);  // 00746845 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074684B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074684E lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746852 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074685B);  // 00746856 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 0074685B lea edx, [esp+0x1C]
    Push(c, c.ebx);  // 0074685F push ebx
    Push(c, c.edx);  // 00746860 push edx
    CallAt(c, R32(0x922B20u), 0x00746867);  // 00746861 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746867 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00746869 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074686D mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 00746870 push 0x453B8000
    c.ecx = c.esp + 0x1Cu;  // 00746875 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00746879 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0074687A mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0074687E mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00746881 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00746886 push 0x3F0CCCCD
    W32(c.esp + 0x30u, c.eax);  // 0074688B mov [esp+0x30], eax
    CallAt(c, R32(0x922444u), 0x00746895);  // 0074688F call [0x00922444]
    c.edx = c.esp + 0x34u;  // 00746895 lea edx, [esp+0x34]
    Push(c, c.edi);  // 00746899 push edi
    Push(c, c.edx);  // 0074689A push edx
    CallAt(c, R32(0x922B20u), 0x007468A1);  // 0074689B call [0x00922B20]
    c.ecx = R32(c.eax);  // 007468A1 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 007468A3 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 007468A7 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 007468AA mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 007468AE mov eax, [eax+0x08]
    Push(c, c.edi);  // 007468B1 push edi
    W32(c.esp + 0x3Cu, c.eax);  // 007468B2 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B90u), 0x007468BC);  // 007468B6 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 007468BC add eax, 0x32
    W32(c.esp + 0x30u, c.eax);  // 007468BF mov [esp+0x30], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007468C3 fild [esp+0x30]
    c.ecx = c.esp + 0x34u;  // 007468C7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 007468CB push ecx
    FstpF(c, c.esp + 0x34u);  // 007468CC fstp [esp+0x34]
    c.edx = R32(c.esp + 0x34u);  // 007468D0 mov edx, [esp+0x34]
    Push(c, c.edx);  // 007468D4 push edx
    Push(c, c.edi);  // 007468D5 push edi
    CallAt(c, R32(0x922558u), 0x007468DC);  // 007468D6 call [0x00922558]
    c.esp = c.esp + 0x30u;  // 007468DC add esp, 0x30
    c.eax = R32(0x922030u);  // 007468DF mov eax, [0x00922030]
    if (c.eax != 0) {  // 007468E6 jz 0x007468ED
        c.ebx = c.eax + 0x4u;  // 007468E8 lea ebx, [eax+0x04]
        goto loc_007468EF;  // 007468EB jmp 0x007468EF
    }
    c.ebx = 0u;  // 007468ED xor ebx, ebx
loc_007468EF:
    LoadSS(c, 0, R32(0x83EBF4u));  // 007468EF movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 007468F7 push ecx
    c.eax = c.esp;  // 007468F8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007468FA mov [esp+0x10], esp
    Push(c, c.ecx);  // 007468FE push ecx
    W32(c.eax, 0x3u);  // 007468FF mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 00746905 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00746907 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074690B movss [eax], xmm0
    c.eax = c.esp + 0x24u;  // 0074690F lea eax, [esp+0x24]
    Push(c, c.edi);  // 00746913 push edi
    Push(c, c.eax);  // 00746914 push eax
    CallAt(c, R32(0x922B20u), 0x0074691B);  // 00746915 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074691B mov edx, [eax]
    Push(c, c.ecx);  // 0074691D push ecx
    c.ecx = c.esp;  // 0074691E mov ecx, esp
    W32(c.ecx, c.edx);  // 00746920 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00746922 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00746925 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00746928 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0074692B push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0074692C mov [ecx+0x08], eax
    c.ecx = R32(c.ebx);  // 0074692F mov ecx, [ebx]
    c.eax = c.esp;  // 00746931 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00746933 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00746937 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x0074693E);  // 00746939 call 0x007450E0
    Push(c, 0x3E800000u);  // 0074693E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00746948);  // 00746943 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00746948 add esp, 0x1C
    Push(c, 0x81ED1Cu);  // 0074694B push 0x81ED1C
    c.ecx = c.esp + 0x10u;  // 00746950 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746959);  // 00746954 call 0x0011EB50
    Push(c, 0x0u);  // 00746959 push 0x00
    Push(c, 0x0u);  // 0074695B push 0x00
    Push(c, 0x0u);  // 0074695D push 0x00
    c.edx = c.esp + 0x18u;  // 0074695F lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746963 push 0xD786B4C
    Push(c, c.edx);  // 00746968 push edx
    W32(c.esp + 0x68u, 0x7u);  // 00746969 mov dword ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221C4u), 0x00746977);  // 00746971 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746977 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074697A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0074697E mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746980 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746989);  // 00746984 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00746989 push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 0074698E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746997);  // 00746992 call 0x0011EB50
    Push(c, 0x0u);  // 00746997 push 0x00
    Push(c, 0x0u);  // 00746999 push 0x00
    Push(c, 0x0u);  // 0074699B push 0x00
    c.eax = c.esp + 0x18u;  // 0074699D lea eax, [esp+0x18]
    Push(c, c.eax);  // 007469A1 push eax
    Push(c, c.edi);  // 007469A2 push edi
    W32(c.esp + 0x68u, 0x8u);  // 007469A3 mov dword ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221DCu), 0x007469B1);  // 007469AB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007469B1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007469B4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 007469B8 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x007469C1);  // 007469BC call 0x0011D640
    Push(c, 0x3F800000u);  // 007469C1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007469CB);  // 007469C6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007469CB add esp, 0x04
    Push(c, 0x7F7ABCu);  // 007469CE push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 007469D3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007469DC);  // 007469D7 call 0x0011EB50
    Push(c, 0x0u);  // 007469DC push 0x00
    Push(c, 0x0u);  // 007469DE push 0x00
    Push(c, 0xBD1FE198u);  // 007469E0 push 0xBD1FE198
    c.ecx = c.esp + 0x18u;  // 007469E5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007469E9 push ecx
    Push(c, c.edi);  // 007469EA push edi
    W32(c.esp + 0x68u, 0x9u);  // 007469EB mov dword ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9221DCu), 0x007469F9);  // 007469F3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007469F9 add esp, 0x14
    W32(c.esp + 0x54u, c.esi);  // 007469FC mov [esp+0x54], esi
    c.ecx = c.esp + 0xCu;  // 00746A00 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00746A09);  // 00746A04 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 00746A09 lea edx, [esp+0x1C]
    Push(c, c.edi);  // 00746A0D push edi
    Push(c, c.edx);  // 00746A0E push edx
    CallAt(c, R32(0x922B20u), 0x00746A15);  // 00746A0F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746A15 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00746A17 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00746A1B mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 00746A1E push 0x453B8000
    c.ecx = c.esp + 0x1Cu;  // 00746A23 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00746A27 push ecx
    W32(c.esp + 0x24u, c.edx);  // 00746A28 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00746A2C mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00746A2F push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00746A34 push 0x3F0CCCCD
    W32(c.esp + 0x30u, c.eax);  // 00746A39 mov [esp+0x30], eax
    CallAt(c, R32(0x922444u), 0x00746A43);  // 00746A3D call [0x00922444]
    Push(c, 0x3E800000u);  // 00746A43 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00746A4D);  // 00746A48 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00746A4D add esp, 0x1C
    Push(c, 0x81ED0Cu);  // 00746A50 push 0x81ED0C
    c.ecx = c.esp + 0x10u;  // 00746A55 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746A5E);  // 00746A59 call 0x0011EB50
    Push(c, 0x0u);  // 00746A5E push 0x00
    Push(c, 0x0u);  // 00746A60 push 0x00
    Push(c, 0x0u);  // 00746A62 push 0x00
    c.edx = c.esp + 0x18u;  // 00746A64 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746A68 push 0xD786B4C
    Push(c, c.edx);  // 00746A6D push edx
    W32(c.esp + 0x68u, 0xAu);  // 00746A6E mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00746A7C);  // 00746A76 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746A7C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746A7F lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00746A83 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746A85 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746A8E);  // 00746A89 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00746A8E push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 00746A93 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746A9C);  // 00746A97 call 0x0011EB50
    Push(c, 0x0u);  // 00746A9C push 0x00
    Push(c, 0x0u);  // 00746A9E push 0x00
    Push(c, 0x0u);  // 00746AA0 push 0x00
    c.eax = c.esp + 0x18u;  // 00746AA2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00746AA6 push eax
    Push(c, c.edi);  // 00746AA7 push edi
    W32(c.esp + 0x68u, 0xBu);  // 00746AA8 mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221DCu), 0x00746AB6);  // 00746AB0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746AB6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746AB9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746ABD mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746AC6);  // 00746AC1 call 0x0011D640
    Push(c, 0x3F800000u);  // 00746AC6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00746AD0);  // 00746ACB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00746AD0 add esp, 0x04
    Push(c, 0x81ED00u);  // 00746AD3 push 0x81ED00
    c.ecx = c.esp + 0x10u;  // 00746AD8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746AE1);  // 00746ADC call 0x0011EB50
    Push(c, 0x0u);  // 00746AE1 push 0x00
    Push(c, 0x0u);  // 00746AE3 push 0x00
    Push(c, 0xBD1FE198u);  // 00746AE5 push 0xBD1FE198
    c.ecx = c.esp + 0x18u;  // 00746AEA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00746AEE push ecx
    Push(c, c.edi);  // 00746AEF push edi
    W32(c.esp + 0x68u, 0xCu);  // 00746AF0 mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221DCu), 0x00746AFE);  // 00746AF8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746AFE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746B01 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746B05 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746B0E);  // 00746B09 call 0x0011D640
    c.edx = c.esp + 0x1Cu;  // 00746B0E lea edx, [esp+0x1C]
    Push(c, c.edi);  // 00746B12 push edi
    Push(c, c.edx);  // 00746B13 push edx
    CallAt(c, R32(0x922B20u), 0x00746B1A);  // 00746B14 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746B1A mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00746B1C mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00746B20 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00746B23 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00746B27 mov eax, [eax+0x08]
    Push(c, 0x453B8000u);  // 00746B2A push 0x453B8000
    c.ecx = c.esp + 0x1Cu;  // 00746B2F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00746B33 push ecx
    Push(c, 0x40400000u);  // 00746B34 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00746B39 push 0x3F0CCCCD
    W32(c.esp + 0x30u, c.eax);  // 00746B3E mov [esp+0x30], eax
    CallAt(c, R32(0x922444u), 0x00746B48);  // 00746B42 call [0x00922444]
    Push(c, 0x3E800000u);  // 00746B48 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00746B52);  // 00746B4D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00746B52 add esp, 0x1C
    Push(c, 0x81E5B4u);  // 00746B55 push 0x81E5B4
    c.ecx = c.esp + 0x10u;  // 00746B5A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746B63);  // 00746B5E call 0x0011EB50
    Push(c, 0x0u);  // 00746B63 push 0x00
    Push(c, 0x0u);  // 00746B65 push 0x00
    Push(c, 0x0u);  // 00746B67 push 0x00
    c.edx = c.esp + 0x18u;  // 00746B69 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746B6D push 0xD786B4C
    Push(c, c.edx);  // 00746B72 push edx
    W32(c.esp + 0x68u, 0xDu);  // 00746B73 mov dword ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00746B81);  // 00746B7B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746B81 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746B84 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00746B88 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746B8A mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746B93);  // 00746B8E call 0x0011D640
    LoadSS(c, 0, R32(0x83F1A0u));  // 00746B93 movss xmm0, dword ptr [0x0083F1A0]
    Push(c, 0x0u);  // 00746B9B push 0x00
    Push(c, 0x0u);  // 00746B9D push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00746B9F movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x81E5B0u));  // 00746BA5 movss xmm0, dword ptr [0x0081E5B0]
    Push(c, 0x3D4CCCCDu);  // 00746BAD push 0x3D4CCCCD
    c.eax = c.esp + 0x1Cu;  // 00746BB2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00746BB6 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00746BB7 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83ED10u));  // 00746BBD movss xmm0, dword ptr [0x0083ED10]
    Push(c, c.edi);  // 00746BC5 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00746BC6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9227A8u), 0x00746BD2);  // 00746BCC call [0x009227A8]
    c.ecx = c.esp + 0x48u;  // 00746BD2 lea ecx, [esp+0x48]
    Push(c, c.edi);  // 00746BD6 push edi
    Push(c, c.ecx);  // 00746BD7 push ecx
    CallAt(c, R32(0x922B20u), 0x00746BDE);  // 00746BD8 call [0x00922B20]
    c.edx = R32(c.eax);  // 00746BDE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00746BE0 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 00746BE3 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 00746BE5 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00746BE9 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00746BEC movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 00746BF2 push 0x00
    Push(c, 0x3D4CCCCDu);  // 00746BF4 push 0x3D4CCCCD
    c.eax = c.esp + 0x44u;  // 00746BF9 lea eax, [esp+0x44]
    W32(c.esp + 0x40u, c.edx);  // 00746BFD mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00746C01 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83F294u);  // 00746C07 subss xmm0, [0x0083F294]
    Push(c, c.eax);  // 00746C0F push eax
    W32(c.esp + 0x40u, c.ecx);  // 00746C10 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00746C14 movss xmm1, dword ptr [esp+0x40]
    Push(c, c.edi);  // 00746C1A push edi
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00746C1B movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00746C21 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00746C27 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x00746C33);  // 00746C2D call [0x00922794]
    c.esp = c.esp + 0x30u;  // 00746C33 add esp, 0x30
    Push(c, 0x81E5A0u);  // 00746C36 push 0x81E5A0
    c.ecx = c.esp + 0x10u;  // 00746C3B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746C44);  // 00746C3F call 0x0011EB50
    Push(c, 0x0u);  // 00746C44 push 0x00
    Push(c, 0x0u);  // 00746C46 push 0x00
    Push(c, 0x0u);  // 00746C48 push 0x00
    c.ecx = c.esp + 0x18u;  // 00746C4A lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746C4E push 0xD786B4C
    Push(c, c.ecx);  // 00746C53 push ecx
    W32(c.esp + 0x68u, 0xEu);  // 00746C54 mov dword ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00746C62);  // 00746C5C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746C62 add esp, 0x14
    c.edi = c.eax;  // 00746C65 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746C67 mov [esp+0x54], esi
    c.ecx = c.esp + 0xCu;  // 00746C6B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00746C74);  // 00746C6F call 0x0011D640
    LoadSS(c, 0, R32(0x83ECE8u));  // 00746C74 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 00746C7C push 0x00
    Push(c, 0x0u);  // 00746C7E push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00746C80 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83ED04u));  // 00746C86 movss xmm0, dword ptr [0x0083ED04]
    Push(c, 0x3D4CCCCDu);  // 00746C8E push 0x3D4CCCCD
    c.edx = c.esp + 0x28u;  // 00746C93 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00746C97 push edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00746C98 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 00746C9E movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.edi);  // 00746CA6 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00746CA7 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227A8u), 0x00746CB3);  // 00746CAD call [0x009227A8]
    c.eax = c.esp + 0x48u;  // 00746CB3 lea eax, [esp+0x48]
    Push(c, c.edi);  // 00746CB7 push edi
    Push(c, c.eax);  // 00746CB8 push eax
    CallAt(c, R32(0x922B20u), 0x00746CBF);  // 00746CB9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746CBF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00746CC1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00746CC4 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(0x83ECCCu));  // 00746CC7 movss xmm2, dword ptr [0x0083ECCC]
    Push(c, 0x0u);  // 00746CCF push 0x00
    Push(c, 0x0u);  // 00746CD1 push 0x00
    W32(c.esp + 0x34u, c.ecx);  // 00746CD3 mov [esp+0x34], ecx
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 00746CD7 movss xmm3, dword ptr [esp+0x34]
    Push(c, 0x3D4CCCCDu);  // 00746CDD push 0x3D4CCCCD
    c.ecx = c.esp + 0x44u;  // 00746CE2 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edx);  // 00746CE6 mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00746CEA movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 00746CF0 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00746CF4 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7F8040u);  // 00746CFA subss xmm0, [0x007F8040]
    Push(c, c.ecx);  // 00746D02 push ecx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00746D03 addss xmm1, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00746D07 addss xmm3, xmm2
    Push(c, c.edi);  // 00746D0B push edi
    W32(c.esp + 0x4Cu, c.xmm[3].u[0]);  // 00746D0C movss [esp+0x4C], xmm3
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00746D12 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00746D18 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x00746D24);  // 00746D1E call [0x00922794]
    c.esp = c.esp + 0x30u;  // 00746D24 add esp, 0x30
    Push(c, 0x81E590u);  // 00746D27 push 0x81E590
    c.ecx = c.esp + 0x10u;  // 00746D2C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746D35);  // 00746D30 call 0x0011EB50
    Push(c, 0x0u);  // 00746D35 push 0x00
    Push(c, 0x0u);  // 00746D37 push 0x00
    Push(c, 0x0u);  // 00746D39 push 0x00
    c.edx = c.esp + 0x18u;  // 00746D3B lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746D3F push 0xD786B4C
    Push(c, c.edx);  // 00746D44 push edx
    W32(c.esp + 0x68u, 0xFu);  // 00746D45 mov dword ptr [esp+0x68], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00746D53);  // 00746D4D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746D53 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746D56 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00746D5A mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00746D5C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746D65);  // 00746D60 call 0x0011D640
    c.eax = c.esp + 0x34u;  // 00746D65 lea eax, [esp+0x34]
    Push(c, c.edi);  // 00746D69 push edi
    Push(c, c.eax);  // 00746D6A push eax
    CallAt(c, R32(0x922B20u), 0x00746D71);  // 00746D6B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746D71 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00746D73 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00746D76 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00746D79 push 0x00
    Push(c, 0x0u);  // 00746D7B push 0x00
    W32(c.esp + 0x20u, c.ecx);  // 00746D7D mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00746D81 movss xmm2, dword ptr [esp+0x20]
    W32(c.esp + 0x28u, c.eax);  // 00746D87 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00746D8B movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7E5BF4u);  // 00746D91 subss xmm0, [0x007E5BF4]
    W32(c.esp + 0x24u, c.edx);  // 00746D99 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00746D9D movss xmm1, dword ptr [esp+0x24]
    Push(c, 0x3D4CCCCDu);  // 00746DA3 push 0x3D4CCCCD
    c.ecx = c.esp + 0x30u;  // 00746DA8 lea ecx, [esp+0x30]
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 00746DAC movss [esp+0x30], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00746DB2 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00746DB8 movss [esp+0x38], xmm0
    Push(c, c.ecx);  // 00746DBE push ecx
    Push(c, c.edi);  // 00746DBF push edi
    CallAt(c, R32(0x922794u), 0x00746DC6);  // 00746DC0 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00746DC6 add esp, 0x1C
    Push(c, 0x81E580u);  // 00746DC9 push 0x81E580
    c.ecx = c.esp + 0x10u;  // 00746DCE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746DD7);  // 00746DD2 call 0x0011EB50
    Push(c, 0x0u);  // 00746DD7 push 0x00
    Push(c, 0x0u);  // 00746DD9 push 0x00
    Push(c, 0x0u);  // 00746DDB push 0x00
    c.edx = c.esp + 0x18u;  // 00746DDD lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746DE1 push 0xD786B4C
    Push(c, c.edx);  // 00746DE6 push edx
    W32(c.esp + 0x68u, 0x10u);  // 00746DE7 mov dword ptr [esp+0x68], 0x10
    CallAt(c, R32(0x9221C4u), 0x00746DF5);  // 00746DEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746DF5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746DF8 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00746DFC mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 00746DFE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746E07);  // 00746E02 call 0x0011D640
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00746E07 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x0u);  // 00746E0F push 0x00
    Push(c, 0x0u);  // 00746E11 push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00746E13 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x81E5B0u));  // 00746E19 movss xmm0, dword ptr [0x0081E5B0]
    Push(c, 0x3D4CCCCDu);  // 00746E21 push 0x3D4CCCCD
    c.eax = c.esp + 0x28u;  // 00746E26 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00746E2A push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00746E2B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83F294u));  // 00746E31 movss xmm0, dword ptr [0x0083F294]
    Push(c, c.ebx);  // 00746E39 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00746E3A movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227A8u), 0x00746E46);  // 00746E40 call [0x009227A8]
    c.ecx = c.esp + 0x48u;  // 00746E46 lea ecx, [esp+0x48]
    Push(c, c.ebx);  // 00746E4A push ebx
    Push(c, c.ecx);  // 00746E4B push ecx
    CallAt(c, R32(0x922B20u), 0x00746E52);  // 00746E4C call [0x00922B20]
    c.edx = R32(c.eax);  // 00746E52 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00746E54 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 00746E57 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 00746E59 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 00746E5D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00746E60 movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 00746E66 push 0x00
    Push(c, 0x3D4CCCCDu);  // 00746E68 push 0x3D4CCCCD
    c.eax = c.esp + 0x44u;  // 00746E6D lea eax, [esp+0x44]
    W32(c.esp + 0x40u, c.edx);  // 00746E71 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00746E75 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB00u);  // 00746E7B subss xmm0, [0x0083EB00]
    Push(c, c.eax);  // 00746E83 push eax
    W32(c.esp + 0x40u, c.ecx);  // 00746E84 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00746E88 movss xmm1, dword ptr [esp+0x40]
    Push(c, c.ebx);  // 00746E8E push ebx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00746E8F movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00746E95 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00746E9B movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x00746EA7);  // 00746EA1 call [0x00922794]
    Push(c, 0x3E800000u);  // 00746EA7 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00746EB1);  // 00746EAC call 0x0011E4F0
    c.esp = c.esp + 0x34u;  // 00746EB1 add esp, 0x34
    Push(c, 0x81ECF0u);  // 00746EB4 push 0x81ECF0
    c.ecx = c.esp + 0x10u;  // 00746EB9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746EC2);  // 00746EBD call 0x0011EB50
    Push(c, 0x0u);  // 00746EC2 push 0x00
    Push(c, 0x0u);  // 00746EC4 push 0x00
    Push(c, 0x0u);  // 00746EC6 push 0x00
    c.ecx = c.esp + 0x18u;  // 00746EC8 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746ECC push 0xD786B4C
    Push(c, c.ecx);  // 00746ED1 push ecx
    W32(c.esp + 0x68u, 0x11u);  // 00746ED2 mov dword ptr [esp+0x68], 0x11
    CallAt(c, R32(0x9221C4u), 0x00746EE0);  // 00746EDA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746EE0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746EE3 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00746EE7 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 00746EE9 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746EF2);  // 00746EED call 0x0011D640
    Push(c, 0x81EAA4u);  // 00746EF2 push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 00746EF7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746F00);  // 00746EFB call 0x0011EB50
    Push(c, 0x0u);  // 00746F00 push 0x00
    Push(c, 0x0u);  // 00746F02 push 0x00
    Push(c, 0x0u);  // 00746F04 push 0x00
    c.edx = c.esp + 0x18u;  // 00746F06 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00746F0A push edx
    Push(c, c.ebx);  // 00746F0B push ebx
    W32(c.esp + 0x68u, 0x12u);  // 00746F0C mov dword ptr [esp+0x68], 0x12
    CallAt(c, R32(0x9221DCu), 0x00746F1A);  // 00746F14 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746F1A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746F1D lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746F21 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746F2A);  // 00746F25 call 0x0011D640
    Push(c, 0x3F800000u);  // 00746F2A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00746F34);  // 00746F2F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00746F34 add esp, 0x04
    Push(c, 0x7F7ABCu);  // 00746F37 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 00746F3C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746F45);  // 00746F40 call 0x0011EB50
    Push(c, 0x0u);  // 00746F45 push 0x00
    Push(c, 0x0u);  // 00746F47 push 0x00
    Push(c, 0xBD1FE198u);  // 00746F49 push 0xBD1FE198
    c.eax = c.esp + 0x18u;  // 00746F4E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00746F52 push eax
    Push(c, c.ebx);  // 00746F53 push ebx
    W32(c.esp + 0x68u, 0x13u);  // 00746F54 mov dword ptr [esp+0x68], 0x13
    CallAt(c, R32(0x9221DCu), 0x00746F62);  // 00746F5C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00746F62 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746F65 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00746F69 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746F72);  // 00746F6D call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00746F72 lea ecx, [esp+0x34]
    Push(c, c.ebx);  // 00746F76 push ebx
    Push(c, c.ecx);  // 00746F77 push ecx
    CallAt(c, R32(0x922B20u), 0x00746F7E);  // 00746F78 call [0x00922B20]
    c.edx = R32(c.eax);  // 00746F7E mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00746F80 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00746F84 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00746F87 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00746F8B mov edx, [eax+0x08]
    Push(c, 0x453B8000u);  // 00746F8E push 0x453B8000
    c.eax = c.esp + 0x28u;  // 00746F93 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00746F97 push eax
    Push(c, 0x40400000u);  // 00746F98 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00746F9D push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.edx);  // 00746FA2 mov [esp+0x3C], edx
    CallAt(c, R32(0x922444u), 0x00746FAC);  // 00746FA6 call [0x00922444]
    Push(c, 0x3E800000u);  // 00746FAC push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00746FB6);  // 00746FB1 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00746FB6 add esp, 0x1C
    Push(c, 0x81ECE0u);  // 00746FB9 push 0x81ECE0
    c.ecx = c.esp + 0x10u;  // 00746FBE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00746FC7);  // 00746FC2 call 0x0011EB50
    Push(c, 0x0u);  // 00746FC7 push 0x00
    Push(c, 0x0u);  // 00746FC9 push 0x00
    Push(c, 0x0u);  // 00746FCB push 0x00
    c.ecx = c.esp + 0x18u;  // 00746FCD lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00746FD1 push 0xD786B4C
    Push(c, c.ecx);  // 00746FD6 push ecx
    W32(c.esp + 0x68u, 0x14u);  // 00746FD7 mov dword ptr [esp+0x68], 0x14
    CallAt(c, R32(0x9221C4u), 0x00746FE5);  // 00746FDF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746FE5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00746FE8 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00746FEC mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 00746FEE mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00746FF7);  // 00746FF2 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00746FF7 push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 00746FFC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00747005);  // 00747000 call 0x0011EB50
    Push(c, 0x0u);  // 00747005 push 0x00
    Push(c, 0x0u);  // 00747007 push 0x00
    Push(c, 0x0u);  // 00747009 push 0x00
    c.edx = c.esp + 0x18u;  // 0074700B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074700F push edx
    Push(c, c.ebx);  // 00747010 push ebx
    W32(c.esp + 0x68u, 0x15u);  // 00747011 mov dword ptr [esp+0x68], 0x15
    CallAt(c, R32(0x9221DCu), 0x0074701F);  // 00747019 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074701F add esp, 0x14
    W32(c.esp + 0x54u, c.esi);  // 00747022 mov [esp+0x54], esi
    c.ecx = c.esp + 0xCu;  // 00747026 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x0074702F);  // 0074702A call 0x0011D640
    Push(c, 0x3F800000u);  // 0074702F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00747039);  // 00747034 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00747039 add esp, 0x04
    Push(c, 0x7F7ABCu);  // 0074703C push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 00747041 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074704A);  // 00747045 call 0x0011EB50
    Push(c, 0x0u);  // 0074704A push 0x00
    Push(c, 0x0u);  // 0074704C push 0x00
    Push(c, 0xBD1FE198u);  // 0074704E push 0xBD1FE198
    c.eax = c.esp + 0x18u;  // 00747053 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00747057 push eax
    Push(c, c.ebx);  // 00747058 push ebx
    W32(c.esp + 0x68u, 0x16u);  // 00747059 mov dword ptr [esp+0x68], 0x16
    CallAt(c, R32(0x9221DCu), 0x00747067);  // 00747061 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747067 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074706A lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074706E mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747077);  // 00747072 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00747077 lea ecx, [esp+0x34]
    Push(c, c.ebx);  // 0074707B push ebx
    Push(c, c.ecx);  // 0074707C push ecx
    CallAt(c, R32(0x922B20u), 0x00747083);  // 0074707D call [0x00922B20]
    c.edx = R32(c.eax);  // 00747083 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00747085 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00747089 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0074708C mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00747090 mov edx, [eax+0x08]
    Push(c, 0x453B8000u);  // 00747093 push 0x453B8000
    c.eax = c.esp + 0x28u;  // 00747098 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074709C push eax
    Push(c, 0x40400000u);  // 0074709D push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007470A2 push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.edx);  // 007470A7 mov [esp+0x3C], edx
    CallAt(c, R32(0x922444u), 0x007470B1);  // 007470AB call [0x00922444]
    Push(c, 0x3E800000u);  // 007470B1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007470BB);  // 007470B6 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007470BB add esp, 0x1C
    Push(c, 0x81ECD0u);  // 007470BE push 0x81ECD0
    c.ecx = c.esp + 0x10u;  // 007470C3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007470CC);  // 007470C7 call 0x0011EB50
    Push(c, 0x0u);  // 007470CC push 0x00
    Push(c, 0x0u);  // 007470CE push 0x00
    Push(c, 0x0u);  // 007470D0 push 0x00
    c.ecx = c.esp + 0x18u;  // 007470D2 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007470D6 push 0xD786B4C
    Push(c, c.ecx);  // 007470DB push ecx
    W32(c.esp + 0x68u, 0x17u);  // 007470DC mov dword ptr [esp+0x68], 0x17
    CallAt(c, R32(0x9221C4u), 0x007470EA);  // 007470E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007470EA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007470ED lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007470F1 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 007470F3 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x007470FC);  // 007470F7 call 0x0011D640
    Push(c, 0x81EAA4u);  // 007470FC push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 00747101 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074710A);  // 00747105 call 0x0011EB50
    Push(c, 0x0u);  // 0074710A push 0x00
    Push(c, 0x0u);  // 0074710C push 0x00
    Push(c, 0x0u);  // 0074710E push 0x00
    c.edx = c.esp + 0x18u;  // 00747110 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00747114 push edx
    Push(c, c.ebx);  // 00747115 push ebx
    W32(c.esp + 0x68u, 0x18u);  // 00747116 mov dword ptr [esp+0x68], 0x18
    CallAt(c, R32(0x9221DCu), 0x00747124);  // 0074711E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747124 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00747127 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074712B mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747134);  // 0074712F call 0x0011D640
    Push(c, 0x3F800000u);  // 00747134 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074713E);  // 00747139 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074713E add esp, 0x04
    Push(c, 0x7F7ABCu);  // 00747141 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 00747146 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074714F);  // 0074714A call 0x0011EB50
    W32(c.esp + 0x54u, 0x19u);  // 0074714F mov dword ptr [esp+0x54], 0x19
    Push(c, 0x0u);  // 00747157 push 0x00
    Push(c, 0x0u);  // 00747159 push 0x00
    Push(c, 0xBD1FE198u);  // 0074715B push 0xBD1FE198
    c.eax = c.esp + 0x18u;  // 00747160 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00747164 push eax
    Push(c, c.ebx);  // 00747165 push ebx
    CallAt(c, R32(0x9221DCu), 0x0074716C);  // 00747166 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074716C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074716F lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00747173 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074717C);  // 00747177 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0074717C lea ecx, [esp+0x34]
    Push(c, c.ebx);  // 00747180 push ebx
    Push(c, c.ecx);  // 00747181 push ecx
    CallAt(c, R32(0x922B20u), 0x00747188);  // 00747182 call [0x00922B20]
    c.edx = R32(c.eax);  // 00747188 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0074718A mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074718E mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00747191 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00747195 mov edx, [eax+0x08]
    Push(c, 0x453B8000u);  // 00747198 push 0x453B8000
    c.eax = c.esp + 0x28u;  // 0074719D lea eax, [esp+0x28]
    Push(c, c.eax);  // 007471A1 push eax
    Push(c, 0x40400000u);  // 007471A2 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007471A7 push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.edx);  // 007471AC mov [esp+0x3C], edx
    CallAt(c, R32(0x922444u), 0x007471B6);  // 007471B0 call [0x00922444]
    Push(c, 0x3E800000u);  // 007471B6 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007471C0);  // 007471BB call 0x0011E4F0
    Push(c, c.edi);  // 007471C0 push edi
    CallAt(c, R32(0x922540u), 0x007471C7);  // 007471C1 call [0x00922540]
    c.esp = c.esp + 0x20u;  // 007471C7 add esp, 0x20
    Push(c, 0x81ECC0u);  // 007471CA push 0x81ECC0
    c.ecx = c.esp + 0x10u;  // 007471CF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007471D8);  // 007471D3 call 0x0011EB50
    Push(c, 0x0u);  // 007471D8 push 0x00
    Push(c, 0x0u);  // 007471DA push 0x00
    Push(c, 0x0u);  // 007471DC push 0x00
    c.ecx = c.esp + 0x18u;  // 007471DE lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007471E2 push 0xD786B4C
    Push(c, c.ecx);  // 007471E7 push ecx
    W32(c.esp + 0x68u, 0x1Au);  // 007471E8 mov dword ptr [esp+0x68], 0x1A
    CallAt(c, R32(0x9221C4u), 0x007471F6);  // 007471F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007471F6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007471F9 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 007471FD mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 007471FF mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747208);  // 00747203 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00747208 push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 0074720D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00747216);  // 00747211 call 0x0011EB50
    Push(c, 0x0u);  // 00747216 push 0x00
    Push(c, 0x0u);  // 00747218 push 0x00
    Push(c, 0x0u);  // 0074721A push 0x00
    c.edx = c.esp + 0x18u;  // 0074721C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00747220 push edx
    Push(c, c.edi);  // 00747221 push edi
    W32(c.esp + 0x68u, 0x1Bu);  // 00747222 mov dword ptr [esp+0x68], 0x1B
    CallAt(c, R32(0x9221DCu), 0x00747230);  // 0074722A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747230 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00747233 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00747237 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747240);  // 0074723B call 0x0011D640
    Push(c, 0x3F800000u);  // 00747240 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074724A);  // 00747245 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074724A add esp, 0x04
    Push(c, 0x7F7ABCu);  // 0074724D push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 00747252 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074725B);  // 00747256 call 0x0011EB50
    Push(c, 0x0u);  // 0074725B push 0x00
    Push(c, 0x0u);  // 0074725D push 0x00
    Push(c, 0xBD1FE198u);  // 0074725F push 0xBD1FE198
    c.eax = c.esp + 0x18u;  // 00747264 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00747268 push eax
    Push(c, c.edi);  // 00747269 push edi
    W32(c.esp + 0x68u, 0x1Cu);  // 0074726A mov dword ptr [esp+0x68], 0x1C
    CallAt(c, R32(0x9221DCu), 0x00747278);  // 00747272 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747278 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074727B lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074727F mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747288);  // 00747283 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00747288 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0074728C push edi
    Push(c, c.ecx);  // 0074728D push ecx
    CallAt(c, R32(0x922B20u), 0x00747294);  // 0074728E call [0x00922B20]
    c.edx = R32(c.eax);  // 00747294 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00747296 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074729A mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0074729D mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 007472A1 mov edx, [eax+0x08]
    Push(c, 0x453B8000u);  // 007472A4 push 0x453B8000
    c.eax = c.esp + 0x28u;  // 007472A9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007472AD push eax
    Push(c, 0x40400000u);  // 007472AE push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007472B3 push 0x3F0CCCCD
    W32(c.esp + 0x3Cu, c.edx);  // 007472B8 mov [esp+0x3C], edx
    CallAt(c, R32(0x922444u), 0x007472C2);  // 007472BC call [0x00922444]
    Push(c, 0x3E800000u);  // 007472C2 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007472CC);  // 007472C7 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007472CC add esp, 0x1C
    Push(c, 0x81ECB0u);  // 007472CF push 0x81ECB0
    c.ecx = c.esp + 0x10u;  // 007472D4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007472DD);  // 007472D8 call 0x0011EB50
    Push(c, 0x0u);  // 007472DD push 0x00
    Push(c, 0x0u);  // 007472DF push 0x00
    Push(c, 0x0u);  // 007472E1 push 0x00
    c.ecx = c.esp + 0x18u;  // 007472E3 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007472E7 push 0xD786B4C
    Push(c, c.ecx);  // 007472EC push ecx
    W32(c.esp + 0x68u, 0x1Du);  // 007472ED mov dword ptr [esp+0x68], 0x1D
    CallAt(c, R32(0x9221C4u), 0x007472FB);  // 007472F5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007472FB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007472FE lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00747302 mov edi, eax
    W32(c.esp + 0x54u, c.esi);  // 00747304 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074730D);  // 00747308 call 0x0011D640
    Push(c, 0x81EAA4u);  // 0074730D push 0x81EAA4
    c.ecx = c.esp + 0x10u;  // 00747312 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074731B);  // 00747316 call 0x0011EB50
    Push(c, 0x0u);  // 0074731B push 0x00
    Push(c, 0x0u);  // 0074731D push 0x00
    Push(c, 0x0u);  // 0074731F push 0x00
    c.edx = c.esp + 0x18u;  // 00747321 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00747325 push edx
    Push(c, c.edi);  // 00747326 push edi
    W32(c.esp + 0x68u, 0x1Eu);  // 00747327 mov dword ptr [esp+0x68], 0x1E
    CallAt(c, R32(0x9221DCu), 0x00747335);  // 0074732F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747335 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00747338 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 0074733C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x00747345);  // 00747340 call 0x0011D640
    Push(c, 0x3F800000u);  // 00747345 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074734F);  // 0074734A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074734F add esp, 0x04
    Push(c, 0x7F7ABCu);  // 00747352 push 0x7F7ABC
    c.ecx = c.esp + 0x10u;  // 00747357 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00747360);  // 0074735B call 0x0011EB50
    Push(c, 0x0u);  // 00747360 push 0x00
    Push(c, 0x0u);  // 00747362 push 0x00
    Push(c, 0xBD1FE198u);  // 00747364 push 0xBD1FE198
    c.eax = c.esp + 0x18u;  // 00747369 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074736D push eax
    Push(c, c.edi);  // 0074736E push edi
    W32(c.esp + 0x68u, 0x1Fu);  // 0074736F mov dword ptr [esp+0x68], 0x1F
    CallAt(c, R32(0x9221DCu), 0x0074737D);  // 00747377 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074737D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00747380 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.esi);  // 00747384 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0074738D);  // 00747388 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 0074738D lea ecx, [esp+0x40]
    Push(c, c.edi);  // 00747391 push edi
    Push(c, c.ecx);  // 00747392 push ecx
    CallAt(c, R32(0x922B20u), 0x00747399);  // 00747393 call [0x00922B20]
    c.edx = R32(c.eax);  // 00747399 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0074739B mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074739F mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 007473A2 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 007473A6 mov edx, [eax+0x08]
    Push(c, 0x453B8000u);  // 007473A9 push 0x453B8000
    c.eax = c.esp + 0x34u;  // 007473AE lea eax, [esp+0x34]
    Push(c, c.eax);  // 007473B2 push eax
    Push(c, 0x40400000u);  // 007473B3 push 0x40400000
    Push(c, 0x3F000000u);  // 007473B8 push 0x3F000000
    W32(c.esp + 0x48u, c.edx);  // 007473BD mov [esp+0x48], edx
    CallAt(c, R32(0x922444u), 0x007473C7);  // 007473C1 call [0x00922444]
    Push(c, 0x3E800000u);  // 007473C7 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007473D1);  // 007473CC call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007473D1 add esp, 0x1C
loc_007473D4:
    c.ecx = R32(c.esp + 0x4Cu);  // 007473D4 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 007473D8 pop edi
    c.esi = Pop(c);  // 007473D9 pop esi
    W32(c.fs_base, c.ecx);  // 007473DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007473E1 pop ebx
    c.esp = c.esp + 0x4Cu;  // 007473E2 add esp, 0x4C
    return Ret(c);  // 007473E5 ret
}

// BroLvl_eilendorf_Event14Intro (0074D970): calls the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, Scr_Wait, the script interface's GScr_GetEntArray ("genguyaraftb"), the script interface's GScr_GetEntArray ("redshirtsergeant"), the script interface's GScr_GetEntArray ("raft"), BroLvl_eilendorf_RaftGuys, BroLvl_eiledorf_SetLod0Characters_WaitOnObject_742070, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_eiledorf_Event3MgHideTrigger, the script interface's GScr_GetTagOrigin ("tag_player"), the script interface's Player_Teleport, the script interface's Player_Call24EBF0, the script interface's GScr_LinkToTagWithOffset ("tag_player"), the script interface's GScr_PlayerTakeAllWeapons, the script interface's Actor_SetAllowedStances (2 times), the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_CreateCodNote ("eil_open"), Scr_WaitTill (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_StopSound (2 times), the script interface's G_StartCodNote, Scr_Wait, the script interface's G_CreateCodNote ("eil_openB"), Scr_WaitTill (2 times), the script interface's G_StartCodNote, Scr_WaitTill, BroLvl_eilendorf_RaftPaddlers, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "redshirt_sgt_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "redshirt_guy_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_intro_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_intro_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18 (4 times), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("EIL_E01L07_SGT_MoveUpTheR"), Scr_Wait, BroLvl_eiledorf_PlaySound_Wait_Shell_incoming_742CC0, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Mission_Call128430_Undef, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Mission_Call128430_Undef, BroLvl_eilendorf_SetLod2Characters, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("EIL_E01L11_SMI_ScreamingM"), Scr_WaitTill, the script interface's GScr_PlayerGiveWeapon ("bar"), the script interface's GScr_PlayerGiveWeapon ("m1carbine"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerSwitchToWeapon ("bar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's Actor_SetAllowedStances (2 times), Scr_WaitTill (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0xC1165808, 0xAC6B7235, 0xAC6B7236, 0x5B1AF321, 0xF95C2FCF, 0x40400000, 0x3F000000, 0x42000000, 0x3FC00000, 0xF7458E42, 0x40200000, 0x3F800000, 0xF275E839); sets to 1 the bytes +0x5C, +0x260, +0x10 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_WaterExplosionA, BroLvl_eilendorf_WaterExplosionB, BroLvl_eilendorf_WaterExplosionC, BroLvl_eilendorf_WaterExplosionD, BroLvl_eilendorf_WaterMortarImpacts, BroScr_LetterboxFade, BroLvl_eilendorf_PlayerStartNode; in an SEH frame, its script strings released
void BroLvl_eilendorf_Event14Intro(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074D970 push 0xFFFFFFFF
    Push(c, 0x366930u);  // 0074D972 push 0x366930
    c.eax = R32(c.fs_base);  // 0074D977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074D97D push eax
    W32(c.fs_base, c.esp);  // 0074D97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0074D985 sub esp, 0x30
    Push(c, c.ebx);  // 0074D988 push ebx
    Push(c, c.ebp);  // 0074D989 push ebp
    c.ebx = 0u;  // 0074D98A xor ebx, ebx
    Push(c, c.esi);  // 0074D98C push esi
    Push(c, c.edi);  // 0074D98D push edi
    W32(c.esp + 0x34u, c.ebx);  // 0074D98E mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0074D992 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 0074D996 mov [esp+0x3C], ebx
    c.eax = R32(0x922044u);  // 0074D99A mov eax, [0x00922044]
    Push(c, c.ebx);  // 0074D99F push ebx
    Push(c, c.eax);  // 0074D9A0 push eax
    W32(c.esp + 0x50u, c.ebx);  // 0074D9A1 mov [esp+0x50], ebx
    CallAt(c, R32(0x922828u), 0x0074D9AB);  // 0074D9A5 call [0x00922828]
    c.ecx = R32(0x922044u);  // 0074D9AB mov ecx, [0x00922044]
    Push(c, 0x1u);  // 0074D9B1 push 0x01
    Push(c, c.ecx);  // 0074D9B3 push ecx
    CallAt(c, R32(0x922824u), 0x0074D9BA);  // 0074D9B4 call [0x00922824]
    c.edx = R32(0x922044u);  // 0074D9BA mov edx, [0x00922044]
    Push(c, c.ebx);  // 0074D9C0 push ebx
    Push(c, c.edx);  // 0074D9C1 push edx
    CallAt(c, R32(0x922820u), 0x0074D9C8);  // 0074D9C2 call [0x00922820]
    Push(c, 0x3DCCCCCDu);  // 0074D9C8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074D9D2);  // 0074D9CD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0074D9D2 add esp, 0x1C
    Push(c, 0x81E558u);  // 0074D9D5 push 0x81E558
    c.ecx = c.esp + 0x14u;  // 0074D9DA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D9E3);  // 0074D9DE call 0x0011EB50
    Push(c, c.ebx);  // 0074D9E3 push ebx
    Push(c, c.ebx);  // 0074D9E4 push ebx
    Push(c, c.ebx);  // 0074D9E5 push ebx
    c.eax = c.esp + 0x1Cu;  // 0074D9E6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074D9EA push 0xD786B4C
    Push(c, c.eax);  // 0074D9EF push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0074D9F0 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074D9FB);  // 0074D9F5 call [0x009221C4]
    c.ecx = R32(0x922030u);  // 0074D9FB mov ecx, [0x00922030]
    W32(c.ecx + 0x964u, c.eax);  // 0074DA01 mov [ecx+0x964], eax
    c.esp = c.esp + 0x14u;  // 0074DA07 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DA0A lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DA0E mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DA17);  // 0074DA12 call 0x0011D640
    Push(c, 0x81E514u);  // 0074DA17 push 0x81E514
    c.ecx = c.esp + 0x14u;  // 0074DA1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DA25);  // 0074DA20 call 0x0011EB50
    Push(c, c.ebx);  // 0074DA25 push ebx
    Push(c, c.ebx);  // 0074DA26 push ebx
    Push(c, c.ebx);  // 0074DA27 push ebx
    c.edx = c.esp + 0x1Cu;  // 0074DA28 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074DA2C push 0xD786B4C
    Push(c, c.edx);  // 0074DA31 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0074DA32 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074DA3D);  // 0074DA37 call [0x009221C4]
    c.ecx = R32(0x922030u);  // 0074DA3D mov ecx, [0x00922030]
    W32(c.ecx + 0x948u, c.eax);  // 0074DA43 mov [ecx+0x948], eax
    c.esp = c.esp + 0x14u;  // 0074DA49 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DA4C lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DA50 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DA59);  // 0074DA54 call 0x0011D640
    Push(c, 0x815EC8u);  // 0074DA59 push 0x815EC8
    c.ecx = c.esp + 0x14u;  // 0074DA5E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DA67);  // 0074DA62 call 0x0011EB50
    Push(c, c.ebx);  // 0074DA67 push ebx
    Push(c, c.ebx);  // 0074DA68 push ebx
    Push(c, c.ebx);  // 0074DA69 push ebx
    c.edx = c.esp + 0x1Cu;  // 0074DA6A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074DA6E push 0xD786B4C
    Push(c, c.edx);  // 0074DA73 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0074DA74 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0074DA7F);  // 0074DA79 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074DA7F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DA82 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0074DA86 mov edi, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DA88 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DA91);  // 0074DA8C call 0x0011D640
    c.eax = R32(0x922030u);  // 0074DA91 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0074DA98 jz 0x0074DA9F
        c.ecx = c.eax + 0x4u;  // 0074DA9A lea ecx, [eax+0x04]
        goto loc_0074DAA1;  // 0074DA9D jmp 0x0074DAA1
    }
    c.ecx = 0u;  // 0074DA9F xor ecx, ecx
loc_0074DAA1:
    Push(c, c.ecx);  // 0074DAA1 push ecx
    c.ecx = R32(c.ecx);  // 0074DAA2 mov ecx, [ecx]
    c.eax = c.esp;  // 0074DAA4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074DAA6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0074DAAA mov [eax], ecx
    CallAt(c, 0x00743BD0, 0x0074DAB1);  // 0074DAAC call 0x00743BD0
    c.eax = R32(0x922030u);  // 0074DAB1 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074DAB6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DABB jz 0x0074DAC2
        c.ecx = c.eax + 0x4u;  // 0074DABD lea ecx, [eax+0x04]
        goto loc_0074DAC4;  // 0074DAC0 jmp 0x0074DAC4
    }
    c.ecx = 0u;  // 0074DAC2 xor ecx, ecx
loc_0074DAC4:
    c.edx = R32(c.ecx);  // 0074DAC4 mov edx, [ecx]
    Push(c, c.ecx);  // 0074DAC6 push ecx
    c.eax = c.esp;  // 0074DAC7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074DAC9 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0074DACD mov [eax], edx
    CallAt(c, 0x00742070, 0x0074DAD4);  // 0074DACF call 0x00742070
    c.eax = R32(0x922030u);  // 0074DAD4 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074DAD9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DADE jz 0x0074DAE5
        c.eax = c.eax + 0x4u;  // 0074DAE0 add eax, 0x04
        goto loc_0074DAE7;  // 0074DAE3 jmp 0x0074DAE7
    }
    c.eax = 0u;  // 0074DAE5 xor eax, eax
loc_0074DAE7:
    c.esi = R32(c.eax);  // 0074DAE7 mov esi, [eax]
    Push(c, 0xCu);  // 0074DAE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DAF1);  // 0074DAEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DAF1 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DAF6 jz 0x0074DB0A
        W32(c.eax, 0x7F5BA0u);  // 0074DAF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x742350u);  // 0074DAFE mov dword ptr [eax+0x04], 0x742350
        W32(c.eax + 0x8u, c.esi);  // 0074DB05 mov [eax+0x08], esi
        goto loc_0074DB0C;  // 0074DB08 jmp 0x0074DB0C
    }
    c.eax = 0u;  // 0074DB0A xor eax, eax
loc_0074DB0C:
    Push(c, c.ebx);  // 0074DB0C push ebx
    Push(c, c.eax);  // 0074DB0D push eax
    Push(c, c.esi);  // 0074DB0E push esi
    Push(c, c.ebx);  // 0074DB0F push ebx
    Push(c, c.ebx);  // 0074DB10 push ebx
    Push(c, c.ebx);  // 0074DB11 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DB18);  // 0074DB12 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DB18 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DB1D add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DB22 jz 0x0074DB29
        c.eax = c.eax + 0x4u;  // 0074DB24 add eax, 0x04
        goto loc_0074DB2B;  // 0074DB27 jmp 0x0074DB2B
    }
    c.eax = 0u;  // 0074DB29 xor eax, eax
loc_0074DB2B:
    c.esi = R32(c.eax);  // 0074DB2B mov esi, [eax]
    Push(c, 0xCu);  // 0074DB2D push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DB35);  // 0074DB2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DB35 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DB3A jz 0x0074DB4E
        W32(c.eax, 0x7F5BA0u);  // 0074DB3C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x741770u);  // 0074DB42 mov dword ptr [eax+0x04], 0x741770
        W32(c.eax + 0x8u, c.esi);  // 0074DB49 mov [eax+0x08], esi
        goto loc_0074DB50;  // 0074DB4C jmp 0x0074DB50
    }
    c.eax = 0u;  // 0074DB4E xor eax, eax
loc_0074DB50:
    Push(c, c.ebx);  // 0074DB50 push ebx
    Push(c, c.eax);  // 0074DB51 push eax
    Push(c, c.esi);  // 0074DB52 push esi
    Push(c, c.ebx);  // 0074DB53 push ebx
    Push(c, c.ebx);  // 0074DB54 push ebx
    Push(c, c.ebx);  // 0074DB55 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DB5C);  // 0074DB56 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DB5C mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DB61 add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DB66 jz 0x0074DB6D
        c.eax = c.eax + 0x4u;  // 0074DB68 add eax, 0x04
        goto loc_0074DB6F;  // 0074DB6B jmp 0x0074DB6F
    }
    c.eax = 0u;  // 0074DB6D xor eax, eax
loc_0074DB6F:
    c.esi = R32(c.eax);  // 0074DB6F mov esi, [eax]
    Push(c, 0xCu);  // 0074DB71 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DB79);  // 0074DB73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DB79 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DB7E jz 0x0074DB92
        W32(c.eax, 0x7F5BA0u);  // 0074DB80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x741900u);  // 0074DB86 mov dword ptr [eax+0x04], 0x741900
        W32(c.eax + 0x8u, c.esi);  // 0074DB8D mov [eax+0x08], esi
        goto loc_0074DB94;  // 0074DB90 jmp 0x0074DB94
    }
    c.eax = 0u;  // 0074DB92 xor eax, eax
loc_0074DB94:
    Push(c, c.ebx);  // 0074DB94 push ebx
    Push(c, c.eax);  // 0074DB95 push eax
    Push(c, c.esi);  // 0074DB96 push esi
    Push(c, c.ebx);  // 0074DB97 push ebx
    Push(c, c.ebx);  // 0074DB98 push ebx
    Push(c, c.ebx);  // 0074DB99 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DBA0);  // 0074DB9A call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DBA0 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DBA5 add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DBAA jz 0x0074DBB1
        c.eax = c.eax + 0x4u;  // 0074DBAC add eax, 0x04
        goto loc_0074DBB3;  // 0074DBAF jmp 0x0074DBB3
    }
    c.eax = 0u;  // 0074DBB1 xor eax, eax
loc_0074DBB3:
    c.esi = R32(c.eax);  // 0074DBB3 mov esi, [eax]
    Push(c, 0xCu);  // 0074DBB5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DBBD);  // 0074DBB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DBBD add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DBC2 jz 0x0074DBD6
        W32(c.eax, 0x7F5BA0u);  // 0074DBC4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x741A90u);  // 0074DBCA mov dword ptr [eax+0x04], 0x741A90
        W32(c.eax + 0x8u, c.esi);  // 0074DBD1 mov [eax+0x08], esi
        goto loc_0074DBD8;  // 0074DBD4 jmp 0x0074DBD8
    }
    c.eax = 0u;  // 0074DBD6 xor eax, eax
loc_0074DBD8:
    Push(c, c.ebx);  // 0074DBD8 push ebx
    Push(c, c.eax);  // 0074DBD9 push eax
    Push(c, c.esi);  // 0074DBDA push esi
    Push(c, c.ebx);  // 0074DBDB push ebx
    Push(c, c.ebx);  // 0074DBDC push ebx
    Push(c, c.ebx);  // 0074DBDD push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DBE4);  // 0074DBDE call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DBE4 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DBE9 add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DBEE jz 0x0074DBF5
        c.eax = c.eax + 0x4u;  // 0074DBF0 add eax, 0x04
        goto loc_0074DBF7;  // 0074DBF3 jmp 0x0074DBF7
    }
    c.eax = 0u;  // 0074DBF5 xor eax, eax
loc_0074DBF7:
    c.esi = R32(c.eax);  // 0074DBF7 mov esi, [eax]
    Push(c, 0xCu);  // 0074DBF9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DC01);  // 0074DBFB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DC01 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DC06 jz 0x0074DC1A
        W32(c.eax, 0x7F5BA0u);  // 0074DC08 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x741C20u);  // 0074DC0E mov dword ptr [eax+0x04], 0x741C20
        W32(c.eax + 0x8u, c.esi);  // 0074DC15 mov [eax+0x08], esi
        goto loc_0074DC1C;  // 0074DC18 jmp 0x0074DC1C
    }
    c.eax = 0u;  // 0074DC1A xor eax, eax
loc_0074DC1C:
    Push(c, c.ebx);  // 0074DC1C push ebx
    Push(c, c.eax);  // 0074DC1D push eax
    Push(c, c.esi);  // 0074DC1E push esi
    Push(c, c.ebx);  // 0074DC1F push ebx
    Push(c, c.ebx);  // 0074DC20 push ebx
    Push(c, c.ebx);  // 0074DC21 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DC28);  // 0074DC22 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DC28 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DC2D add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DC32 jz 0x0074DC39
        c.ecx = c.eax + 0x4u;  // 0074DC34 lea ecx, [eax+0x04]
        goto loc_0074DC3B;  // 0074DC37 jmp 0x0074DC3B
    }
    c.ecx = 0u;  // 0074DC39 xor ecx, ecx
loc_0074DC3B:
    Push(c, c.ecx);  // 0074DC3B push ecx
    c.ecx = R32(c.ecx);  // 0074DC3C mov ecx, [ecx]
    c.eax = c.esp;  // 0074DC3E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074DC40 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0074DC44 mov [eax], ecx
    CallAt(c, 0x00749040, 0x0074DC4B);  // 0074DC46 call 0x00749040
    c.esp = c.esp + 0x4u;  // 0074DC4B add esp, 0x04
    Push(c, 0x838A54u);  // 0074DC4E push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0074DC53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DC5C);  // 0074DC57 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0074DC5C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0074DC64 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074DC68 push edx
    c.eax = c.esp + 0x20u;  // 0074DC69 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074DC6D push eax
    Push(c, c.edi);  // 0074DC6E push edi
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0074DC6F mov byte ptr [esp+0x54], 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074DC74 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074DC7A movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074DC80 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x0074DC8C);  // 0074DC86 call [0x0092261C]
    c.ecx = R32(c.esp + 0x28u);  // 0074DC8C mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0074DC90 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 0074DC94 mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0074DC98 mov [esp+0x34], ecx
    c.ecx = c.esp + 0x34u;  // 0074DC9C lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 0074DCA0 mov [esp+0x38], edx
    c.edx = R32(0x922044u);  // 0074DCA4 mov edx, [0x00922044]
    Push(c, c.ecx);  // 0074DCAA push ecx
    Push(c, c.edx);  // 0074DCAB push edx
    W32(c.esp + 0x44u, c.eax);  // 0074DCAC mov [esp+0x44], eax
    CallAt(c, R32(0x9227F4u), 0x0074DCB6);  // 0074DCB0 call [0x009227F4]
    c.esp = c.esp + 0x14u;  // 0074DCB6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DCB9 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DCBD mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DCC6);  // 0074DCC1 call 0x0011D640
    c.ecx = R32(0x922044u);  // 0074DCC6 mov ecx, [0x00922044]
    c.xmm[0] = X86Xmm{};  // 0074DCCC xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0074DCCF movss xmm1, dword ptr [0x0083EB64]
    c.eax = c.esp + 0x28u;  // 0074DCD7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074DCDB push eax
    Push(c, c.ecx);  // 0074DCDC push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074DCDD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0074DCE3 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0074DCE9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227FCu), 0x0074DCF5);  // 0074DCEF call [0x009227FC]
    c.esp = c.esp + 0x8u;  // 0074DCF5 add esp, 0x08
    Push(c, 0x838A54u);  // 0074DCF8 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0074DCFD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DD06);  // 0074DD01 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0074DD06 xorps xmm0, xmm0
    c.edx = R32(0x922030u);  // 0074DD09 mov edx, [0x00922030]
    LoadSS(c, 1, R32(0x83EFC8u));  // 0074DD0F movss xmm1, dword ptr [0x0083EFC8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074DD17 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074DD1D movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074DD23 movss [esp+0x30], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074DD29 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83F180u));  // 0074DD2F movss xmm0, dword ptr [0x0083F180]
    Push(c, c.ebx);  // 0074DD37 push ebx
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0074DD38 movss [esp+0x20], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074DD3E movss [esp+0x28], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 0074DD44 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x2Cu;  // 0074DD4A lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0074DD4E push ecx
    c.edx = c.esp + 0x24u;  // 0074DD4F lea edx, [esp+0x24]
    Push(c, c.edx);  // 0074DD53 push edx
    c.ecx = c.esp + 0x1Cu;  // 0074DD54 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074DD58 push ecx
    Push(c, c.edi);  // 0074DD59 push edi
    Push(c, c.eax);  // 0074DD5A push eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0074DD5B mov byte ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9224F4u), 0x0074DD66);  // 0074DD60 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0074DD66 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0074DD69 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DD6D mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DD76);  // 0074DD71 call 0x0011D640
    c.edx = R32(0x922044u);  // 0074DD76 mov edx, [0x00922044]
    Push(c, c.edx);  // 0074DD7C push edx
    CallAt(c, R32(0x9227D0u), 0x0074DD83);  // 0074DD7D call [0x009227D0]
    c.eax = R32(0x922030u);  // 0074DD83 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0074DD88 mov eax, [eax+0x908]
    Push(c, 0xC1165808u);  // 0074DD8E push 0xC1165808
    Push(c, 0xC1165808u);  // 0074DD93 push 0xC1165808
    Push(c, 0xC1165808u);  // 0074DD98 push 0xC1165808
    Push(c, c.eax);  // 0074DD9D push eax
    CallAt(c, R32(0x922710u), 0x0074DDA4);  // 0074DD9E call [0x00922710]
    c.ecx = R32(0x922030u);  // 0074DDA4 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 0074DDAA mov eax, [ecx+0x848]
    Push(c, 0xC1165808u);  // 0074DDB0 push 0xC1165808
    Push(c, 0xC1165808u);  // 0074DDB5 push 0xC1165808
    Push(c, 0xC1165808u);  // 0074DDBA push 0xC1165808
    Push(c, c.eax);  // 0074DDBF push eax
    CallAt(c, R32(0x922710u), 0x0074DDC6);  // 0074DDC0 call [0x00922710]
    c.edx = R32(0x922030u);  // 0074DDC6 mov edx, [0x00922030]
    c.esp = c.esp + 0x24u;  // 0074DDCC add esp, 0x24
    Push(c, 0x81F66Cu);  // 0074DDCF push 0x81F66C
    c.ecx = c.esp + 0x14u;  // 0074DDD4 lea ecx, [esp+0x14]
    W8(c.edx + 0x260u, uint8_t(0x1u));  // 0074DDD8 mov byte ptr [edx+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x0074DDE4);  // 0074DDDF call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074DDE4 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0074DDE9 mov eax, [eax+0x908]
    Push(c, c.ebx);  // 0074DDEF push ebx
    Push(c, c.ebx);  // 0074DDF0 push ebx
    Push(c, 0xAC6B7235u);  // 0074DDF1 push 0xAC6B7235
    c.ecx = c.esp + 0x1Cu;  // 0074DDF6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074DDFA push ecx
    Push(c, c.eax);  // 0074DDFB push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 0074DDFC mov byte ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221E4u), 0x0074DE07);  // 0074DE01 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0074DE07 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DE0A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0074DE0E mov edi, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DE10 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DE19);  // 0074DE14 call 0x0011D640
    c.edx = R32(0x922030u);  // 0074DE19 mov edx, [0x00922030]
    c.eax = 0xAC6B7235u;  // 0074DE1F mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0074DE24 push eax
    Push(c, c.ecx);  // 0074DE25 push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0074DE26 mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0074DE2C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074DE2E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074DE32 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074DE39);  // 0074DE34 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074DE39 add esp, 0x08
    Push(c, 0x81F660u);  // 0074DE3C push 0x81F660
    c.ecx = c.esp + 0x14u;  // 0074DE41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DE4A);  // 0074DE45 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0074DE4A mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 0074DE50 mov eax, [edx+0x948]
    Push(c, c.ebx);  // 0074DE56 push ebx
    Push(c, c.ebx);  // 0074DE57 push ebx
    Push(c, 0xAC6B7236u);  // 0074DE58 push 0xAC6B7236
    c.ecx = c.esp + 0x1Cu;  // 0074DE5D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0074DE61 push ecx
    Push(c, c.eax);  // 0074DE62 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0074DE63 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221E4u), 0x0074DE6E);  // 0074DE68 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0074DE6E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DE71 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0074DE75 mov ebp, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DE77 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DE80);  // 0074DE7B call 0x0011D640
    c.edx = R32(0x922030u);  // 0074DE80 mov edx, [0x00922030]
    c.eax = 0xAC6B7236u;  // 0074DE86 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0074DE8B push eax
    Push(c, c.ecx);  // 0074DE8C push ecx
    c.ecx = R32(c.edx + 0x948u);  // 0074DE8D mov ecx, [edx+0x948]
    c.eax = c.esp;  // 0074DE93 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074DE95 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074DE99 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074DEA0);  // 0074DE9B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074DEA0 add esp, 0x08
    Push(c, 0x81F654u);  // 0074DEA3 push 0x81F654
    c.ecx = c.esp + 0x14u;  // 0074DEA8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074DEB1);  // 0074DEAC call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0074DEB1 mov eax, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 0074DEB5 mov byte ptr [esp+0x48], 0x08
    if (c.eax != c.ebx) {  // 0074DEBC jz 0x0074DEC3
        c.eax = c.eax + 0x6u;  // 0074DEBE add eax, 0x06
        goto loc_0074DEC5;  // 0074DEC1 jmp 0x0074DEC5
    }
    c.eax = 0u;  // 0074DEC3 xor eax, eax
loc_0074DEC5:
    Push(c, 0x1u);  // 0074DEC5 push 0x01
    Push(c, c.ebx);  // 0074DEC7 push ebx
    Push(c, c.ebx);  // 0074DEC8 push ebx
    Push(c, 0x5B1AF321u);  // 0074DEC9 push 0x5B1AF321
    Push(c, c.eax);  // 0074DECE push eax
    CallAt(c, R32(0x922A30u), 0x0074DED5);  // 0074DECF call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0074DED5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074DED8 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0074DEDC mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074DEE0 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074DEE9);  // 0074DEE4 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074DEE9 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0074DEF0 jz 0x0074DEF7
        c.ecx = c.eax + 0x4u;  // 0074DEF2 lea ecx, [eax+0x04]
        goto loc_0074DEF9;  // 0074DEF5 jmp 0x0074DEF9
    }
    c.ecx = 0u;  // 0074DEF7 xor ecx, ecx
loc_0074DEF9:
    c.edx = R32(c.ecx);  // 0074DEF9 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0074DEFB mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0074DF00 push eax
    Push(c, c.ecx);  // 0074DF01 push ecx
    c.eax = c.esp;  // 0074DF02 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074DF04 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0074DF08 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074DF0F);  // 0074DF0A call 0x0011E570
    c.eax = R32(0x922030u);  // 0074DF0F mov eax, [0x00922030]
    W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0074DF14 mov byte ptr [eax+0x260], bl
    c.eax = R32(0x922030u);  // 0074DF1A mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074DF1F add esp, 0x08
    if (c.eax != c.ebx) {  // 0074DF24 jz 0x0074DF2B
        c.ecx = c.eax + 0x4u;  // 0074DF26 lea ecx, [eax+0x04]
        goto loc_0074DF2D;  // 0074DF29 jmp 0x0074DF2D
    }
    c.ecx = 0u;  // 0074DF2B xor ecx, ecx
loc_0074DF2D:
    c.eax = 0x5DA71CC2u;  // 0074DF2D mov eax, 0x5DA71CC2
    Push(c, c.eax);  // 0074DF32 push eax
    Push(c, c.ecx);  // 0074DF33 push ecx
    c.ecx = R32(c.ecx);  // 0074DF34 mov ecx, [ecx]
    c.eax = c.esp;  // 0074DF36 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074DF38 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074DF3C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074DF43);  // 0074DF3E call 0x0011E570
    c.eax = R32(0x922030u);  // 0074DF43 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074DF48 add esp, 0x08
    if (c.eax != c.ebx) {  // 0074DF4D jz 0x0074DF54
        c.eax = c.eax + 0x4u;  // 0074DF4F add eax, 0x04
        goto loc_0074DF56;  // 0074DF52 jmp 0x0074DF56
    }
    c.eax = 0u;  // 0074DF54 xor eax, eax
loc_0074DF56:
    c.esi = R32(c.eax);  // 0074DF56 mov esi, [eax]
    Push(c, 0xCu);  // 0074DF58 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074DF60);  // 0074DF5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DF60 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DF65 jz 0x0074DF79
        W32(c.eax, 0x7F5BA0u);  // 0074DF67 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x748980u);  // 0074DF6D mov dword ptr [eax+0x04], 0x748980
        W32(c.eax + 0x8u, c.esi);  // 0074DF74 mov [eax+0x08], esi
        goto loc_0074DF7B;  // 0074DF77 jmp 0x0074DF7B
    }
    c.eax = 0u;  // 0074DF79 xor eax, eax
loc_0074DF7B:
    Push(c, c.ebx);  // 0074DF7B push ebx
    Push(c, c.eax);  // 0074DF7C push eax
    Push(c, c.esi);  // 0074DF7D push esi
    Push(c, c.ebx);  // 0074DF7E push ebx
    Push(c, c.ebx);  // 0074DF7F push ebx
    Push(c, c.ebx);  // 0074DF80 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DF87);  // 0074DF81 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074DF87 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074DF8C add esp, 0x18
    if (c.eax != c.ebx) {  // 0074DF91 jz 0x0074DF98
        c.eax = c.eax + 0x4u;  // 0074DF93 add eax, 0x04
        goto loc_0074DF9A;  // 0074DF96 jmp 0x0074DF9A
    }
    c.eax = 0u;  // 0074DF98 xor eax, eax
loc_0074DF9A:
    LoadSS(c, 0, R32(0x83EC24u));  // 0074DF9A movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 0074DFA2 mov esi, [eax]
    Push(c, 0x14u);  // 0074DFA4 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0074DFA6 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0074DFB2);  // 0074DFAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074DFB2 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074DFB7 jz 0x0074DFD9
        c.edx = R32(c.esp + 0x18u);  // 0074DFB9 mov edx, [esp+0x18]
        W32(c.eax, 0x8134D8u);  // 0074DFBD mov dword ptr [eax], 0x8134D8
        W32(c.eax + 0x4u, 0x141890u);  // 0074DFC3 mov dword ptr [eax+0x04], 0x141890
        W32(c.eax + 0x8u, c.esi);  // 0074DFCA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0074DFCD mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0074DFD0 mov byte ptr [eax+0x10], 0x01
        W8(c.eax + 0x11u, uint8_t((c.ebx & 0xFF)));  // 0074DFD4 mov byte ptr [eax+0x11], bl
        goto loc_0074DFDB;  // 0074DFD7 jmp 0x0074DFDB
    }
    c.eax = 0u;  // 0074DFD9 xor eax, eax
loc_0074DFDB:
    Push(c, c.ebx);  // 0074DFDB push ebx
    Push(c, c.eax);  // 0074DFDC push eax
    Push(c, c.esi);  // 0074DFDD push esi
    Push(c, c.ebx);  // 0074DFDE push ebx
    Push(c, c.ebx);  // 0074DFDF push ebx
    Push(c, c.ebx);  // 0074DFE0 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074DFE7);  // 0074DFE1 call [0x0092216C]
    Push(c, c.edi);  // 0074DFE7 push edi
    CallAt(c, R32(0x9221ECu), 0x0074DFEE);  // 0074DFE8 call [0x009221EC]
    Push(c, c.ebp);  // 0074DFEE push ebp
    CallAt(c, R32(0x9221ECu), 0x0074DFF5);  // 0074DFEF call [0x009221EC]
    c.eax = R32(c.esp + 0x34u);  // 0074DFF5 mov eax, [esp+0x34]
    Push(c, c.ebx);  // 0074DFF9 push ebx
    Push(c, 0xF95C2FCFu);  // 0074DFFA push 0xF95C2FCF
    Push(c, c.eax);  // 0074DFFF push eax
    CallAt(c, R32(0x922A34u), 0x0074E006);  // 0074E000 call [0x00922A34]
    Push(c, 0x40400000u);  // 0074E006 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0074E010);  // 0074E00B call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 0074E010 add esp, 0x30
    Push(c, 0x81F648u);  // 0074E013 push 0x81F648
    c.ecx = c.esp + 0x14u;  // 0074E018 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074E021);  // 0074E01C call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0074E021 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 0074E027 mov byte ptr [esp+0x48], 0x09
    if (ua != ub) {  // 0074E02C jz 0x0074E033
        c.eax = c.eax + 0x6u;  // 0074E02E add eax, 0x06
        goto loc_0074E035;  // 0074E031 jmp 0x0074E035
    }
    c.eax = 0u;  // 0074E033 xor eax, eax
loc_0074E035:
    Push(c, 0x1u);  // 0074E035 push 0x01
    Push(c, 0x3F000000u);  // 0074E037 push 0x3F000000
    Push(c, c.ebx);  // 0074E03C push ebx
    Push(c, 0x5B1AF321u);  // 0074E03D push 0x5B1AF321
    Push(c, c.eax);  // 0074E042 push eax
    CallAt(c, R32(0x922A30u), 0x0074E049);  // 0074E043 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0074E049 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074E04C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0074E050 mov esi, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E052 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E05B);  // 0074E056 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074E05B mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0074E062 jz 0x0074E069
        c.ecx = c.eax + 0x4u;  // 0074E064 lea ecx, [eax+0x04]
        goto loc_0074E06B;  // 0074E067 jmp 0x0074E06B
    }
    c.ecx = 0u;  // 0074E069 xor ecx, ecx
loc_0074E06B:
    c.eax = 0x5B1AF321u;  // 0074E06B mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0074E070 push eax
    Push(c, c.ecx);  // 0074E071 push ecx
    c.ecx = R32(c.ecx);  // 0074E072 mov ecx, [ecx]
    c.eax = c.esp;  // 0074E074 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E076 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074E07A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074E081);  // 0074E07C call 0x0011E570
    c.eax = R32(0x922030u);  // 0074E081 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074E086 add esp, 0x08
    if (c.eax != c.ebx) {  // 0074E08B jz 0x0074E092
        c.ecx = c.eax + 0x4u;  // 0074E08D lea ecx, [eax+0x04]
        goto loc_0074E094;  // 0074E090 jmp 0x0074E094
    }
    c.ecx = 0u;  // 0074E092 xor ecx, ecx
loc_0074E094:
    c.edx = R32(c.ecx);  // 0074E094 mov edx, [ecx]
    c.eax = 0xF95C2FCFu;  // 0074E096 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0074E09B push eax
    Push(c, c.ecx);  // 0074E09C push ecx
    c.eax = c.esp;  // 0074E09D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E09F mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0074E0A3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074E0AA);  // 0074E0A5 call 0x0011E570
    Push(c, c.ebx);  // 0074E0AA push ebx
    Push(c, 0xF95C2FCFu);  // 0074E0AB push 0xF95C2FCF
    Push(c, c.esi);  // 0074E0B0 push esi
    CallAt(c, R32(0x922A34u), 0x0074E0B7);  // 0074E0B1 call [0x00922A34]
    c.eax = R32(0x922030u);  // 0074E0B7 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0074E0BC add esp, 0x14
    if (c.eax != c.ebx) {  // 0074E0C1 jz 0x0074E0C8
        c.ecx = c.eax + 0x4u;  // 0074E0C3 lea ecx, [eax+0x04]
        goto loc_0074E0CA;  // 0074E0C6 jmp 0x0074E0CA
    }
    c.ecx = 0u;  // 0074E0C8 xor ecx, ecx
loc_0074E0CA:
    c.eax = 0xF95C2FCFu;  // 0074E0CA mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0074E0CF push eax
    Push(c, c.ecx);  // 0074E0D0 push ecx
    c.ecx = R32(c.ecx);  // 0074E0D1 mov ecx, [ecx]
    c.eax = c.esp;  // 0074E0D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E0D5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074E0D9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074E0E0);  // 0074E0DB call 0x0011E570
    c.eax = R32(0x922030u);  // 0074E0E0 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074E0E5 add esp, 0x08
    if (c.eax != c.ebx) {  // 0074E0EA jz 0x0074E0F1
        c.ecx = c.eax + 0x4u;  // 0074E0EC lea ecx, [eax+0x04]
        goto loc_0074E0F3;  // 0074E0EF jmp 0x0074E0F3
    }
    c.ecx = 0u;  // 0074E0F1 xor ecx, ecx
loc_0074E0F3:
    c.edx = R32(c.ecx);  // 0074E0F3 mov edx, [ecx]
    Push(c, c.ecx);  // 0074E0F5 push ecx
    c.eax = c.esp;  // 0074E0F6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074E0F8 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0074E0FC mov [eax], edx
    CallAt(c, 0x00741DE0, 0x0074E103);  // 0074E0FE call 0x00741DE0
    c.eax = R32(0x922030u);  // 0074E103 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074E108 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074E10D jz 0x0074E114
        c.eax = c.eax + 0x4u;  // 0074E10F add eax, 0x04
        goto loc_0074E116;  // 0074E112 jmp 0x0074E116
    }
    c.eax = 0u;  // 0074E114 xor eax, eax
loc_0074E116:
    c.esi = R32(c.eax);  // 0074E116 mov esi, [eax]
    Push(c, 0xCu);  // 0074E118 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074E120);  // 0074E11A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074E120 add esp, 0x04
    if (c.eax != c.ebx) {  // 0074E125 jz 0x0074E139
        W32(c.eax, 0x7F5BA0u);  // 0074E127 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x742610u);  // 0074E12D mov dword ptr [eax+0x04], 0x742610
        W32(c.eax + 0x8u, c.esi);  // 0074E134 mov [eax+0x08], esi
        goto loc_0074E13B;  // 0074E137 jmp 0x0074E13B
    }
    c.eax = 0u;  // 0074E139 xor eax, eax
loc_0074E13B:
    Push(c, c.ebx);  // 0074E13B push ebx
    Push(c, c.eax);  // 0074E13C push eax
    Push(c, c.esi);  // 0074E13D push esi
    Push(c, c.ebx);  // 0074E13E push ebx
    Push(c, c.ebx);  // 0074E13F push ebx
    Push(c, c.ebx);  // 0074E140 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074E147);  // 0074E141 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0074E147 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0074E14A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0074E14F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E158);  // 0074E153 call 0x0011EB50
    Push(c, 0x81F634u);  // 0074E158 push 0x81F634
    c.ecx = c.esp + 0x18u;  // 0074E15D lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 0074E161 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011EB50, 0x0074E16B);  // 0074E166 call 0x0011EB50
    Push(c, c.ebx);  // 0074E16B push ebx
    Push(c, c.ebx);  // 0074E16C push ebx
    c.eax = c.esp + 0x20u;  // 0074E16D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074E171 push eax
    c.ecx = c.esp + 0x20u;  // 0074E172 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074E176 push ecx
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 0074E177 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0074E182);  // 0074E17C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074E182 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0074E188 mov [esp+0x10], eax
    if (ua == ub) {  // 0074E18C jnz 0x0074E192
        W32(c.esp + 0x10u, c.ebx);  // 0074E18E mov [esp+0x10], ebx
    }
    c.edx = R32(0x922030u);  // 0074E192 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 0074E198 mov eax, [edx+0x948]
    c.ecx = c.esp + 0x10u;  // 0074E19E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0074E1A2 push ecx
    Push(c, c.eax);  // 0074E1A3 push eax
    CallAt(c, R32(0x922688u), 0x0074E1AA);  // 0074E1A4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074E1AA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074E1AD lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0074E1B1 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011D640, 0x0074E1BB);  // 0074E1B6 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0074E1BB lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E1BF mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E1C8);  // 0074E1C3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074E1C8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074E1CD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074E1D6);  // 0074E1D1 call 0x0011EB50
    Push(c, 0x81F620u);  // 0074E1D6 push 0x81F620
    c.ecx = c.esp + 0x18u;  // 0074E1DB lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 0074E1DF mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011EB50, 0x0074E1E9);  // 0074E1E4 call 0x0011EB50
    Push(c, c.ebx);  // 0074E1E9 push ebx
    Push(c, c.ebx);  // 0074E1EA push ebx
    c.edx = c.esp + 0x18u;  // 0074E1EB lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E1EF push edx
    c.eax = c.esp + 0x20u;  // 0074E1F0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074E1F4 push eax
    W8(c.esp + 0x58u, uint8_t(0xDu));  // 0074E1F5 mov byte ptr [esp+0x58], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0074E200);  // 0074E1FA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074E200 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0074E206 mov [esp+0x18], eax
    if (ua == ub) {  // 0074E20A jnz 0x0074E210
        W32(c.esp + 0x18u, c.ebx);  // 0074E20C mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922030u);  // 0074E210 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x964u);  // 0074E216 mov eax, [ecx+0x964]
    c.edx = c.esp + 0x18u;  // 0074E21C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E220 push edx
    Push(c, c.eax);  // 0074E221 push eax
    CallAt(c, R32(0x922688u), 0x0074E228);  // 0074E222 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074E228 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074E22B lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0xCu));  // 0074E22F mov byte ptr [esp+0x48], 0x0C
    CallAt(c, 0x0011D640, 0x0074E239);  // 0074E234 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074E239 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E23D mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E246);  // 0074E241 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074E246 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074E24B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074E254);  // 0074E24F call 0x0011EB50
    Push(c, 0x81F60Cu);  // 0074E254 push 0x81F60C
    c.ecx = c.esp + 0x18u;  // 0074E259 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 0074E25D mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011EB50, 0x0074E267);  // 0074E262 call 0x0011EB50
    Push(c, c.ebx);  // 0074E267 push ebx
    Push(c, c.ebx);  // 0074E268 push ebx
    c.eax = c.esp + 0x18u;  // 0074E269 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074E26D push eax
    c.ecx = c.esp + 0x20u;  // 0074E26E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074E272 push ecx
    W8(c.esp + 0x58u, uint8_t(0xFu));  // 0074E273 mov byte ptr [esp+0x58], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0074E27E);  // 0074E278 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074E27E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0074E284 mov [esp+0x18], eax
    if (ua == ub) {  // 0074E288 jnz 0x0074E28E
        W32(c.esp + 0x18u, c.ebx);  // 0074E28A mov [esp+0x18], ebx
    }
    c.edx = R32(0x922030u);  // 0074E28E mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0074E294 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x18u;  // 0074E29A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074E29E push ecx
    Push(c, c.eax);  // 0074E29F push eax
    CallAt(c, R32(0x922688u), 0x0074E2A6);  // 0074E2A0 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074E2A6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074E2A9 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0xEu));  // 0074E2AD mov byte ptr [esp+0x48], 0x0E
    CallAt(c, 0x0011D640, 0x0074E2B7);  // 0074E2B2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074E2B7 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E2BB mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E2C4);  // 0074E2BF call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074E2C4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074E2C9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074E2D2);  // 0074E2CD call 0x0011EB50
    Push(c, 0x81F5F8u);  // 0074E2D2 push 0x81F5F8
    c.ecx = c.esp + 0x18u;  // 0074E2D7 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x10u));  // 0074E2DB mov byte ptr [esp+0x4C], 0x10
    CallAt(c, 0x0011EB50, 0x0074E2E5);  // 0074E2E0 call 0x0011EB50
    Push(c, c.ebx);  // 0074E2E5 push ebx
    Push(c, c.ebx);  // 0074E2E6 push ebx
    c.edx = c.esp + 0x18u;  // 0074E2E7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E2EB push edx
    c.eax = c.esp + 0x20u;  // 0074E2EC lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074E2F0 push eax
    W8(c.esp + 0x58u, uint8_t(0x11u));  // 0074E2F1 mov byte ptr [esp+0x58], 0x11
    CallAt(c, R32(0x9221CCu), 0x0074E2FC);  // 0074E2F6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074E2FC add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0074E302 mov [esp+0x18], eax
    if (ua == ub) {  // 0074E306 jnz 0x0074E30C
        W32(c.esp + 0x18u, c.ebx);  // 0074E308 mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922030u);  // 0074E30C mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074E312 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 0074E318 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E31C push edx
    Push(c, c.eax);  // 0074E31D push eax
    CallAt(c, R32(0x922688u), 0x0074E324);  // 0074E31E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074E324 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074E327 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 0074E32B mov byte ptr [esp+0x48], 0x10
    CallAt(c, 0x0011D640, 0x0074E335);  // 0074E330 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074E335 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E339 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E342);  // 0074E33D call 0x0011D640
    c.eax = R32(0x922030u);  // 0074E342 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x948u);  // 0074E347 mov ecx, [eax+0x948]
    Push(c, 0x42000000u);  // 0074E34D push 0x42000000
    Push(c, c.ecx);  // 0074E352 push ecx
    CallAt(c, R32(0x922DF4u), 0x0074E359);  // 0074E353 call [0x00922DF4]
    c.edx = R32(0x922030u);  // 0074E359 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 0074E35F mov eax, [edx+0x964]
    Push(c, 0x42000000u);  // 0074E365 push 0x42000000
    Push(c, c.eax);  // 0074E36A push eax
    CallAt(c, R32(0x922DF4u), 0x0074E371);  // 0074E36B call [0x00922DF4]
    c.ecx = R32(0x922030u);  // 0074E371 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 0074E377 mov edx, [ecx+0x848]
    Push(c, 0x42000000u);  // 0074E37D push 0x42000000
    Push(c, c.edx);  // 0074E382 push edx
    CallAt(c, R32(0x922DF4u), 0x0074E389);  // 0074E383 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 0074E389 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x908u);  // 0074E38E mov ecx, [eax+0x908]
    Push(c, 0x42000000u);  // 0074E394 push 0x42000000
    Push(c, c.ecx);  // 0074E399 push ecx
    CallAt(c, R32(0x922DF4u), 0x0074E3A0);  // 0074E39A call [0x00922DF4]
    Push(c, 0x3FC00000u);  // 0074E3A0 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0074E3AA);  // 0074E3A5 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 0074E3AA add esp, 0x24
    Push(c, 0x81F5DCu);  // 0074E3AD push 0x81F5DC
    c.ecx = c.esp + 0x1Cu;  // 0074E3B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E3BB);  // 0074E3B6 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0074E3BB mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 0074E3C1 mov eax, [edx+0x948]
    Push(c, c.ebx);  // 0074E3C7 push ebx
    Push(c, 0xF7458E42u);  // 0074E3C8 push 0xF7458E42
    c.ecx = c.esp + 0x20u;  // 0074E3CD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074E3D1 push ecx
    Push(c, c.eax);  // 0074E3D2 push eax
    W8(c.esp + 0x58u, uint8_t(0x12u));  // 0074E3D3 mov byte ptr [esp+0x58], 0x12
    CallAt(c, R32(0x92220Cu), 0x0074E3DE);  // 0074E3D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0074E3DE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0074E3E1 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E3E5 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E3EE);  // 0074E3E9 call 0x0011D640
    Push(c, 0x40200000u);  // 0074E3EE push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0074E3F8);  // 0074E3F3 call 0x0011E4F0
    c.ecx = R32(0x922030u);  // 0074E3F8 mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074E3FE add esp, 0x04
    if (c.ecx != c.ebx) {  // 0074E403 jz 0x0074E40A
        c.edx = c.ecx + 0x4u;  // 0074E405 lea edx, [ecx+0x04]
        goto loc_0074E40C;  // 0074E408 jmp 0x0074E40C
    }
    c.edx = 0u;  // 0074E40A xor edx, edx
loc_0074E40C:
    Push(c, c.ecx);  // 0074E40C push ecx
    c.ecx = R32(c.ecx + 0x948u);  // 0074E40D mov ecx, [ecx+0x948]
    c.eax = c.esp;  // 0074E413 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074E415 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0074E419 mov [eax], ecx
    c.edx = R32(c.edx);  // 0074E41B mov edx, [edx]
    Push(c, c.ecx);  // 0074E41D push ecx
    c.eax = c.esp;  // 0074E41E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E420 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0074E424 mov [eax], edx
    CallAt(c, 0x00742CC0, 0x0074E42B);  // 0074E426 call 0x00742CC0
    c.eax = R32(0x922030u);  // 0074E42B mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x948u);  // 0074E430 mov ecx, [eax+0x948]
    Push(c, c.ecx);  // 0074E436 push ecx
    c.edx = c.esp + 0x28u;  // 0074E437 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0074E43B push edx
    CallAt(c, R32(0x922B20u), 0x0074E442);  // 0074E43C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074E442 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0074E444 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074E448 mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 0074E44B mov ecx, [0x00922030]
    W32(c.esp + 0x3Cu, c.edx);  // 0074E451 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0074E455 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 0074E458 mov [esp+0x40], eax
    c.edx = R32(c.ecx + 0x948u);  // 0074E45C mov edx, [ecx+0x948]
    Push(c, c.edx);  // 0074E462 push edx
    CallAt(c, R32(0x922B90u), 0x0074E469);  // 0074E463 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0074E469 add eax, 0x32
    W32(c.esp + 0x2Cu, c.eax);  // 0074E46C mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0074E470 fild [esp+0x2C]
    c.eax = R32(0x922030u);  // 0074E474 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x948u);  // 0074E479 mov eax, [eax+0x948]
    c.ecx = c.esp + 0x3Cu;  // 0074E47F lea ecx, [esp+0x3C]
    FstpF(c, c.esp + 0x2Cu);  // 0074E483 fstp [esp+0x2C]
    c.edx = R32(c.esp + 0x2Cu);  // 0074E487 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 0074E48B push ecx
    Push(c, c.edx);  // 0074E48C push edx
    Push(c, c.eax);  // 0074E48D push eax
    CallAt(c, R32(0x922558u), 0x0074E494);  // 0074E48E call [0x00922558]
    LoadSS(c, 0, R32(0x83EF38u));  // 0074E494 movss xmm0, dword ptr [0x0083EF38]
    c.esp = c.esp + 0x1Cu;  // 0074E49C add esp, 0x1C
    c.eax = c.esp;  // 0074E49F mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074E4A1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0074E4A5 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x1Cu, c.esp);  // 0074E4AD mov [esp+0x1C], esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074E4B1 movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 0074E4B7 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0074E4BA mov ecx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 0074E4BE sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074E4C1 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EC18u));  // 0074E4C7 movss xmm0, dword ptr [0x0083EC18]
    c.edx = R32(c.esp + 0x30u);  // 0074E4CF mov edx, [esp+0x30]
    c.eax = c.esp;  // 0074E4D3 mov eax, esp
    W32(c.eax, c.ecx);  // 0074E4D5 mov [eax], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0074E4D7 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 0074E4DD mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 0074E4E1 mov [eax+0x04], edx
    c.edx = R32(0x922030u);  // 0074E4E4 mov edx, [0x00922030]
    Push(c, c.ecx);  // 0074E4EA push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0074E4EB mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x948u);  // 0074E4EE mov ecx, [edx+0x948]
    c.eax = c.esp;  // 0074E4F4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0074E4F6 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0074E4FA mov [eax], ecx
    CallAt(c, 0x00132B40, 0x0074E501);  // 0074E4FC call 0x00132B40
    c.edx = R32(0x922030u);  // 0074E501 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 0074E507 mov eax, [edx+0x964]
    Push(c, c.eax);  // 0074E50D push eax
    c.ecx = c.esp + 0x34u;  // 0074E50E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0074E512 push ecx
    CallAt(c, R32(0x922B20u), 0x0074E519);  // 0074E513 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074E519 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0074E51B mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074E51F mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0074E522 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074E526 mov edx, [eax+0x08]
    c.eax = R32(0x922030u);  // 0074E529 mov eax, [0x00922030]
    W32(c.esp + 0x4Cu, c.edx);  // 0074E52E mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x964u);  // 0074E532 mov ecx, [eax+0x964]
    Push(c, c.ecx);  // 0074E538 push ecx
    CallAt(c, R32(0x922B90u), 0x0074E53F);  // 0074E539 call [0x00922B90]
    c.edx = R32(0x922030u);  // 0074E53F mov edx, [0x00922030]
    c.eax = c.eax + 0x32u;  // 0074E545 add eax, 0x32
    W32(c.esp + 0x38u, c.eax);  // 0074E548 mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0074E54C fild [esp+0x38]
    c.eax = R32(c.edx + 0x964u);  // 0074E550 mov eax, [edx+0x964]
    c.ecx = c.esp + 0x48u;  // 0074E556 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0074E55A push ecx
    FstpF(c, c.esp + 0x3Cu);  // 0074E55B fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0074E55F mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0074E563 push edx
    Push(c, c.eax);  // 0074E564 push eax
    CallAt(c, R32(0x922558u), 0x0074E56B);  // 0074E565 call [0x00922558]
    LoadSS(c, 0, R32(0x83EF08u));  // 0074E56B movss xmm0, dword ptr [0x0083EF08]
    c.esp = c.esp + 0x28u;  // 0074E573 add esp, 0x28
    c.eax = c.esp;  // 0074E576 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074E578 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC44u));  // 0074E57C movss xmm0, dword ptr [0x0083EC44]
    W32(c.esp + 0x1Cu, c.esp);  // 0074E584 mov [esp+0x1C], esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074E588 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7B4150u));  // 0074E58E movss xmm0, dword ptr [0x007B4150]
    c.ecx = R32(c.esp + 0x20u);  // 0074E596 mov ecx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 0074E59A sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0074E59D movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EC18u));  // 0074E5A3 movss xmm0, dword ptr [0x0083EC18]
    c.edx = R32(c.esp + 0x30u);  // 0074E5AB mov edx, [esp+0x30]
    c.eax = c.esp;  // 0074E5AF mov eax, esp
    W32(c.eax, c.ecx);  // 0074E5B1 mov [eax], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0074E5B3 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 0074E5B9 mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 0074E5BD mov [eax+0x04], edx
    c.edx = R32(0x922030u);  // 0074E5C0 mov edx, [0x00922030]
    Push(c, c.ecx);  // 0074E5C6 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0074E5C7 mov [eax+0x08], ecx
    c.ecx = R32(c.edx + 0x964u);  // 0074E5CA mov ecx, [edx+0x964]
    c.eax = c.esp;  // 0074E5D0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0074E5D2 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0074E5D6 mov [eax], ecx
    CallAt(c, 0x00132B40, 0x0074E5DD);  // 0074E5D8 call 0x00132B40
    c.eax = R32(0x922030u);  // 0074E5DD mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0074E5E2 add esp, 0x14
    if (c.eax != c.ebx) {  // 0074E5E7 jz 0x0074E5EE
        c.ecx = c.eax + 0x4u;  // 0074E5E9 lea ecx, [eax+0x04]
        goto loc_0074E5F0;  // 0074E5EC jmp 0x0074E5F0
    }
    c.ecx = 0u;  // 0074E5EE xor ecx, ecx
loc_0074E5F0:
    c.edx = R32(c.ecx);  // 0074E5F0 mov edx, [ecx]
    Push(c, c.ecx);  // 0074E5F2 push ecx
    c.eax = c.esp;  // 0074E5F3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074E5F5 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0074E5F9 mov [eax], edx
    CallAt(c, 0x007421E0, 0x0074E600);  // 0074E5FB call 0x007421E0
    Push(c, 0x3F800000u);  // 0074E600 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074E60A);  // 0074E605 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0074E60A add esp, 0x08
    Push(c, 0x81F5C0u);  // 0074E60D push 0x81F5C0
    c.ecx = c.esp + 0x1Cu;  // 0074E612 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E61B);  // 0074E616 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074E61B mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0074E620 mov eax, [eax+0x908]
    Push(c, c.ebx);  // 0074E626 push ebx
    Push(c, 0xF7458E42u);  // 0074E627 push 0xF7458E42
    c.ecx = c.esp + 0x20u;  // 0074E62C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074E630 push ecx
    Push(c, c.eax);  // 0074E631 push eax
    W8(c.esp + 0x58u, uint8_t(0x13u));  // 0074E632 mov byte ptr [esp+0x58], 0x13
    CallAt(c, R32(0x92220Cu), 0x0074E63D);  // 0074E637 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0074E63D add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0074E640 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E644 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E64D);  // 0074E648 call 0x0011D640
    c.edx = R32(0x922030u);  // 0074E64D mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0074E653 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0074E658 push eax
    Push(c, c.ecx);  // 0074E659 push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0074E65A mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0074E660 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E662 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074E666 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074E66D);  // 0074E668 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074E66D add esp, 0x08
    Push(c, 0x81F5BCu);  // 0074E670 push 0x81F5BC
    c.ecx = c.esp + 0x1Cu;  // 0074E675 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E67E);  // 0074E679 call 0x0011EB50
    c.eax = R32(0x922044u);  // 0074E67E mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0074E683 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E687 push edx
    Push(c, c.eax);  // 0074E688 push eax
    W8(c.esp + 0x50u, uint8_t(0x14u));  // 0074E689 mov byte ptr [esp+0x50], 0x14
    CallAt(c, R32(0x9227C4u), 0x0074E694);  // 0074E68E call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0074E694 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0074E697 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E69B mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E6A4);  // 0074E69F call 0x0011D640
    Push(c, 0x81F5B0u);  // 0074E6A4 push 0x81F5B0
    c.ecx = c.esp + 0x1Cu;  // 0074E6A9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E6B2);  // 0074E6AD call 0x0011EB50
    c.edx = R32(0x922044u);  // 0074E6B2 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0074E6B8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074E6BC push ecx
    Push(c, c.edx);  // 0074E6BD push edx
    W8(c.esp + 0x50u, uint8_t(0x15u));  // 0074E6BE mov byte ptr [esp+0x50], 0x15
    CallAt(c, R32(0x9227C4u), 0x0074E6C9);  // 0074E6C3 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0074E6C9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0074E6CC lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E6D0 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E6D9);  // 0074E6D4 call 0x0011D640
    Push(c, 0x839978u);  // 0074E6D9 push 0x839978
    c.ecx = c.esp + 0x1Cu;  // 0074E6DE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E6E7);  // 0074E6E2 call 0x0011EB50
    c.ecx = R32(0x922044u);  // 0074E6E7 mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 0074E6ED lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074E6F1 push eax
    Push(c, c.ecx);  // 0074E6F2 push ecx
    W8(c.esp + 0x50u, uint8_t(0x16u));  // 0074E6F3 mov byte ptr [esp+0x50], 0x16
    CallAt(c, R32(0x9227C4u), 0x0074E6FE);  // 0074E6F8 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0074E6FE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0074E701 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E705 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E70E);  // 0074E709 call 0x0011D640
    Push(c, 0x81F5BCu);  // 0074E70E push 0x81F5BC
    c.ecx = c.esp + 0x1Cu;  // 0074E713 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074E71C);  // 0074E717 call 0x0011EB50
    c.eax = R32(0x922044u);  // 0074E71C mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0074E721 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074E725 push edx
    Push(c, c.eax);  // 0074E726 push eax
    W8(c.esp + 0x50u, uint8_t(0x17u));  // 0074E727 mov byte ptr [esp+0x50], 0x17
    CallAt(c, R32(0x9227E0u), 0x0074E732);  // 0074E72C call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 0074E732 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0074E735 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0074E739 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0074E742);  // 0074E73D call 0x0011D640
    c.eax = R32(0x922030u);  // 0074E742 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0074E749 jz 0x0074E750
        c.eax = c.eax + 0x4u;  // 0074E74B add eax, 0x04
        goto loc_0074E752;  // 0074E74E jmp 0x0074E752
    }
    c.eax = 0u;  // 0074E750 xor eax, eax
loc_0074E752:
    LoadSS(c, 0, R32(0x83EC24u));  // 0074E752 movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 0074E75A mov esi, [eax]
    Push(c, 0x14u);  // 0074E75C push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0074E75E movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0074E76A);  // 0074E764 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074E76A add esp, 0x04
    if (c.eax != c.ebx) {  // 0074E76F jz 0x0074E790
        c.ecx = R32(c.esp + 0x18u);  // 0074E771 mov ecx, [esp+0x18]
        W32(c.eax, 0x8134D8u);  // 0074E775 mov dword ptr [eax], 0x8134D8
        W32(c.eax + 0x4u, 0x141890u);  // 0074E77B mov dword ptr [eax+0x04], 0x141890
        W32(c.eax + 0x8u, c.esi);  // 0074E782 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0074E785 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0074E788 mov byte ptr [eax+0x10], bl
        W8(c.eax + 0x11u, uint8_t((c.ebx & 0xFF)));  // 0074E78B mov byte ptr [eax+0x11], bl
        goto loc_0074E792;  // 0074E78E jmp 0x0074E792
    }
    c.eax = 0u;  // 0074E790 xor eax, eax
loc_0074E792:
    Push(c, c.ebx);  // 0074E792 push ebx
    Push(c, c.eax);  // 0074E793 push eax
    Push(c, c.esi);  // 0074E794 push esi
    Push(c, c.ebx);  // 0074E795 push ebx
    Push(c, c.ebx);  // 0074E796 push ebx
    Push(c, c.ebx);  // 0074E797 push ebx
    CallAt(c, R32(0x92216Cu), 0x0074E79E);  // 0074E798 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074E79E mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074E7A3 add esp, 0x18
    if (c.eax != c.ebx) {  // 0074E7A8 jz 0x0074E7AF
        c.eax = c.eax + 0x4u;  // 0074E7AA add eax, 0x04
        goto loc_0074E7B1;  // 0074E7AD jmp 0x0074E7B1
    }
    c.eax = 0u;  // 0074E7AF xor eax, eax
loc_0074E7B1:
    c.eax = R32(c.eax);  // 0074E7B1 mov eax, [eax]
    Push(c, 0xF275E839u);  // 0074E7B3 push 0xF275E839
    Push(c, c.eax);  // 0074E7B8 push eax
    CallAt(c, R32(0x9221A4u), 0x0074E7BF);  // 0074E7B9 call [0x009221A4]
    c.edx = R32(0x922044u);  // 0074E7BF mov edx, [0x00922044]
    Push(c, 0x1u);  // 0074E7C5 push 0x01
    Push(c, c.edx);  // 0074E7C7 push edx
    CallAt(c, R32(0x922828u), 0x0074E7CE);  // 0074E7C8 call [0x00922828]
    c.eax = R32(0x922044u);  // 0074E7CE mov eax, [0x00922044]
    Push(c, 0x1u);  // 0074E7D3 push 0x01
    Push(c, c.eax);  // 0074E7D5 push eax
    CallAt(c, R32(0x922824u), 0x0074E7DC);  // 0074E7D6 call [0x00922824]
    c.ecx = R32(0x922044u);  // 0074E7DC mov ecx, [0x00922044]
    Push(c, 0x1u);  // 0074E7E2 push 0x01
    Push(c, c.ecx);  // 0074E7E4 push ecx
    CallAt(c, R32(0x922820u), 0x0074E7EB);  // 0074E7E5 call [0x00922820]
    c.edx = R32(0x922030u);  // 0074E7EB mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0074E7F1 mov eax, [edx+0x908]
    Push(c, 0x738B1A5u);  // 0074E7F7 push 0x738B1A5
    Push(c, 0xC1165808u);  // 0074E7FC push 0xC1165808
    Push(c, 0x70B89A4u);  // 0074E801 push 0x70B89A4
    Push(c, c.eax);  // 0074E806 push eax
    CallAt(c, R32(0x922710u), 0x0074E80D);  // 0074E807 call [0x00922710]
    c.eax = R32(0x922030u);  // 0074E80D mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074E812 mov eax, [eax+0x848]
    Push(c, 0x738B1A5u);  // 0074E818 push 0x738B1A5
    Push(c, 0xC1165808u);  // 0074E81D push 0xC1165808
    Push(c, 0x70B89A4u);  // 0074E822 push 0x70B89A4
    Push(c, c.eax);  // 0074E827 push eax
    CallAt(c, R32(0x922710u), 0x0074E82E);  // 0074E828 call [0x00922710]
    c.eax = R32(0x922030u);  // 0074E82E mov eax, [0x00922030]
    c.esp = c.esp + 0x40u;  // 0074E833 add esp, 0x40
    if (c.eax != c.ebx) {  // 0074E838 jz 0x0074E83D
        c.ebx = c.eax + 0x4u;  // 0074E83A lea ebx, [eax+0x04]
    }
    c.eax = 0x54965009u;  // 0074E83D mov eax, 0x54965009
    Push(c, c.eax);  // 0074E842 push eax
    Push(c, c.ecx);  // 0074E843 push ecx
    c.ecx = R32(c.ebx);  // 0074E844 mov ecx, [ebx]
    c.eax = c.esp;  // 0074E846 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074E848 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074E84C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074E853);  // 0074E84E call 0x0011E570
    c.ecx = R32(c.esp + 0x48u);  // 0074E853 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0074E857 add esp, 0x08
    c.edi = Pop(c);  // 0074E85A pop edi
    c.esi = Pop(c);  // 0074E85B pop esi
    c.ebp = Pop(c);  // 0074E85C pop ebp
    W32(c.fs_base, c.ecx);  // 0074E85D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074E864 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0074E865 add esp, 0x3C
    return Ret(c);  // 0074E868 ret
}

// BroLvl_eilendorf_NorthTrenchChains (00753F00): calls Scr_WaitOnObject, the script interface's GScr_GetNode ("targetname", "north_trench_chain1"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("north_trench_germans1"), the script interface's GScr_GetNode ("targetname", "north_trench_chain2"), the script interface's GScr_SetGoalNode, Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("north_trench_germans2"), the script interface's GScr_GetNode ("targetname", "north_trench_chain3"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("north_trench_germans2"), the script interface's GScr_GetNode ("targetname", "north_trench_chain4"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("north_trench_trig4"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk5"), BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans1"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "north_trench_chain5"), the script interface's GScr_SetGoalNode, Scr_Wait, Scr_StartThread_ent_str_f_f_EILEDORF ("north_trench_germans3"), Scr_StartThread_ent_str_f_ORAN ("north_trench_trig4a"), Scr_WaitTill, BroLvl_eilendorf_SetTargetnamesFromOrigins ("north_trench_germans4"), BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("north_trench_germans3"), the script interface's GScr_GetNode ("targetname", "north_trench_chain5a"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("north_trench_germans3"), the script interface's GScr_GetNode ("targetname", "north_trench_chain5b"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("north_trench_germans4"), the script interface's GScr_GetNode ("targetname", "north_trench_chain5c"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("north_trench_germans4"), BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans2"), the script interface's GScr_GetEntArray ("north_trench_trig5"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "north_trench_chain6"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("north_trench_germans4"), Scr_StartThread_ent_str_PROLOGUE ("nb_walk6"), BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans3"), the script interface's GScr_GetEntArray ("north_trench_trig7"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "north_trench_chain7"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_DamageAliveInArray ("north_trench_germans4"), BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("north_trench_germans6"), the script interface's GScr_GetNode ("targetname", "north_trench_chain8"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_FriendlyWaveStayDown, BroLvl_eilendorf_NorthTrenchLastBunker; in an SEH frame, its script strings released
void BroLvl_eilendorf_NorthTrenchChains(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00753F00 push 0xFFFFFFFF
    Push(c, 0x366DDAu);  // 00753F02 push 0x366DDA
    c.eax = R32(c.fs_base);  // 00753F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00753F0D push eax
    W32(c.fs_base, c.esp);  // 00753F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00753F15 sub esp, 0x10
    c.eax = R32(0x922030u);  // 00753F18 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x8C8u);  // 00753F1D mov ecx, [eax+0x8C8]
    Push(c, c.ebx);  // 00753F23 push ebx
    Push(c, c.ebp);  // 00753F24 push ebp
    Push(c, c.esi);  // 00753F25 push esi
    Push(c, c.edi);  // 00753F26 push edi
    Push(c, c.ecx);  // 00753F27 push ecx
    CallAt(c, 0x0011E780, 0x00753F2D);  // 00753F28 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00753F2D add esp, 0x04
    Push(c, 0x82DDA8u);  // 00753F30 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00753F35 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00753F3E);  // 00753F39 call 0x0011EB50
    c.edi = 0u;  // 00753F3E xor edi, edi
    Push(c, 0x81FBC0u);  // 00753F40 push 0x81FBC0
    c.ecx = c.esp + 0x18u;  // 00753F45 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edi);  // 00753F49 mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x00753F52);  // 00753F4D call 0x0011EB50
    Push(c, c.edi);  // 00753F52 push edi
    Push(c, c.edi);  // 00753F53 push edi
    c.edx = c.esp + 0x20u;  // 00753F54 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00753F58 push edx
    c.eax = c.esp + 0x20u;  // 00753F59 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00753F5D push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00753F5E mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x00753F69);  // 00753F63 call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00753F69 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00753F6C add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 00753F71 mov [esp+0x10], eax
    if (ua == ub) {  // 00753F75 jnz 0x00753F7B
        W32(c.esp + 0x10u, c.edi);  // 00753F77 mov [esp+0x10], edi
    }
    c.edx = R32(0x922044u);  // 00753F7B mov edx, [0x00922044]
    c.ecx = c.esp + 0x10u;  // 00753F81 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00753F85 push ecx
    Push(c, c.edx);  // 00753F86 push edx
    CallAt(c, R32(0x922618u), 0x00753F8D);  // 00753F87 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00753F8D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00753F90 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00753F94 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00753F9E);  // 00753F99 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00753F9E lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebp);  // 00753FA2 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00753FAB);  // 00753FA6 call 0x0011D640
    c.esi = R32(0x922030u);  // 00753FAB mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 00753FB3 jz 0x00753FBA
        c.esi = c.esi + 0x4u;  // 00753FB5 add esi, 0x04
        goto loc_00753FBC;  // 00753FB8 jmp 0x00753FBC
    }
    c.esi = 0u;  // 00753FBA xor esi, esi
loc_00753FBC:
    Push(c, c.ecx);  // 00753FBC push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00753FBD mov [esp+0x1C], esp
    c.eax = c.esp;  // 00753FC1 mov eax, esp
    Push(c, c.ecx);  // 00753FC3 push ecx
    c.ecx = c.esp;  // 00753FC4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00753FC6 mov [esp+0x20], esp
    Push(c, 0x81FBA8u);  // 00753FCA push 0x81FBA8
    W32(c.eax, 0x3u);  // 00753FCF mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00753FDA);  // 00753FD5 call 0x0011EB50
    Push(c, c.ecx);  // 00753FDA push ecx
    c.ecx = R32(c.esi);  // 00753FDB mov ecx, [esi]
    c.eax = c.esp;  // 00753FDD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00753FDF mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00753FE3 mov [eax], ecx
    CallAt(c, 0x00749A00, 0x00753FEA);  // 00753FE5 call 0x00749A00
    c.esp = c.esp + 0xCu;  // 00753FEA add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00753FED push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00753FF2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00753FFB);  // 00753FF6 call 0x0011EB50
    Push(c, 0x81FB94u);  // 00753FFB push 0x81FB94
    c.ecx = c.esp + 0x18u;  // 00754000 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x2u);  // 00754004 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x00754011);  // 0075400C call 0x0011EB50
    Push(c, c.edi);  // 00754011 push edi
    Push(c, c.edi);  // 00754012 push edi
    c.edx = c.esp + 0x18u;  // 00754013 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754017 push edx
    c.eax = c.esp + 0x20u;  // 00754018 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075401C push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0075401D mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x00754028);  // 00754022 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754028 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0075402D mov [esp+0x18], eax
    if (ua == ub) {  // 00754031 jnz 0x00754037
        W32(c.esp + 0x18u, c.edi);  // 00754033 mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 00754037 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075403D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00754041 push ecx
    Push(c, c.edx);  // 00754042 push edx
    CallAt(c, R32(0x922618u), 0x00754049);  // 00754043 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754049 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075404C lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 00754050 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x0075405A);  // 00754055 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075405A lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 0075405E mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754067);  // 00754062 call 0x0011D640
    Push(c, 0x3F800000u);  // 00754067 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00754071);  // 0075406C call 0x0011E4F0
    c.esi = R32(0x922030u);  // 00754071 mov esi, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00754077 add esp, 0x04
    if (c.esi != c.edi) {  // 0075407C jz 0x00754083
        c.esi = c.esi + 0x4u;  // 0075407E add esi, 0x04
        goto loc_00754085;  // 00754081 jmp 0x00754085
    }
    c.esi = 0u;  // 00754083 xor esi, esi
loc_00754085:
    Push(c, c.ecx);  // 00754085 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00754086 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075408A mov eax, esp
    Push(c, c.ecx);  // 0075408C push ecx
    c.ecx = c.esp;  // 0075408D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075408F mov [esp+0x20], esp
    Push(c, 0x81F230u);  // 00754093 push 0x81F230
    W32(c.eax, 0x3u);  // 00754098 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x007540A3);  // 0075409E call 0x0011EB50
    Push(c, c.ecx);  // 007540A3 push ecx
    c.ecx = R32(c.esi);  // 007540A4 mov ecx, [esi]
    c.eax = c.esp;  // 007540A6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007540A8 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 007540AC mov [eax], ecx
    CallAt(c, 0x00749A00, 0x007540B3);  // 007540AE call 0x00749A00
    c.esp = c.esp + 0xCu;  // 007540B3 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 007540B6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007540BB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007540C4);  // 007540BF call 0x0011EB50
    c.ebx = 0x4u;  // 007540C4 mov ebx, 0x04
    Push(c, 0x81FB80u);  // 007540C9 push 0x81FB80
    c.ecx = c.esp + 0x18u;  // 007540CE lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007540D2 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007540DB);  // 007540D6 call 0x0011EB50
    Push(c, c.edi);  // 007540DB push edi
    Push(c, c.edi);  // 007540DC push edi
    c.edx = c.esp + 0x18u;  // 007540DD lea edx, [esp+0x18]
    Push(c, c.edx);  // 007540E1 push edx
    c.eax = c.esp + 0x20u;  // 007540E2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007540E6 push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 007540E7 mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221CCu), 0x007540F2);  // 007540EC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007540F2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007540F7 mov [esp+0x18], eax
    if (ua == ub) {  // 007540FB jnz 0x00754101
        W32(c.esp + 0x18u, c.edi);  // 007540FD mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 00754101 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 00754107 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075410B push ecx
    Push(c, c.edx);  // 0075410C push edx
    CallAt(c, R32(0x922618u), 0x00754113);  // 0075410D call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754113 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754116 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0075411A mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754123);  // 0075411E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754123 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754127 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754130);  // 0075412B call 0x0011D640
    c.esi = R32(0x922030u);  // 00754130 mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 00754138 jz 0x0075413F
        c.esi = c.esi + 0x4u;  // 0075413A add esi, 0x04
        goto loc_00754141;  // 0075413D jmp 0x00754141
    }
    c.esi = 0u;  // 0075413F xor esi, esi
loc_00754141:
    Push(c, c.ecx);  // 00754141 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00754142 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00754146 mov eax, esp
    Push(c, c.ecx);  // 00754148 push ecx
    c.ecx = c.esp;  // 00754149 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075414B mov [esp+0x20], esp
    Push(c, 0x81F230u);  // 0075414F push 0x81F230
    W32(c.eax, 0x2u);  // 00754154 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0075415F);  // 0075415A call 0x0011EB50
    Push(c, c.ecx);  // 0075415F push ecx
    c.ecx = R32(c.esi);  // 00754160 mov ecx, [esi]
    c.eax = c.esp;  // 00754162 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00754164 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00754168 mov [eax], ecx
    CallAt(c, 0x00749A00, 0x0075416F);  // 0075416A call 0x00749A00
    c.esp = c.esp + 0xCu;  // 0075416F add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00754172 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754177 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754180);  // 0075417B call 0x0011EB50
    Push(c, 0x81FB6Cu);  // 00754180 push 0x81FB6C
    c.ecx = c.esp + 0x18u;  // 00754185 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x6u);  // 00754189 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011EB50, 0x00754196);  // 00754191 call 0x0011EB50
    Push(c, c.edi);  // 00754196 push edi
    Push(c, c.edi);  // 00754197 push edi
    c.edx = c.esp + 0x18u;  // 00754198 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075419C push edx
    c.eax = c.esp + 0x20u;  // 0075419D lea eax, [esp+0x20]
    Push(c, c.eax);  // 007541A1 push eax
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 007541A2 mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221CCu), 0x007541AD);  // 007541A7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007541AD add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007541B2 mov [esp+0x18], eax
    if (ua == ub) {  // 007541B6 jnz 0x007541BC
        W32(c.esp + 0x18u, c.edi);  // 007541B8 mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 007541BC mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 007541C2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007541C6 push ecx
    Push(c, c.edx);  // 007541C7 push edx
    CallAt(c, R32(0x922618u), 0x007541CE);  // 007541C8 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007541CE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007541D1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 007541D5 mov byte ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D640, 0x007541DF);  // 007541DA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007541DF lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 007541E3 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x007541EC);  // 007541E7 call 0x0011D640
    c.eax = R32(0x922030u);  // 007541EC mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 007541F3 jz 0x007541FA
        c.eax = c.eax + 0x4u;  // 007541F5 add eax, 0x04
        goto loc_007541FC;  // 007541F8 jmp 0x007541FC
    }
    c.eax = 0u;  // 007541FA xor eax, eax
loc_007541FC:
    c.esi = R32(c.eax);  // 007541FC mov esi, [eax]
    Push(c, 0xCu);  // 007541FE push 0x0C
    CallAt(c, R32(0x922928u), 0x00754206);  // 00754200 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00754206 add esp, 0x04
    if (c.eax != c.edi) {  // 0075420B jz 0x0075421F
        W32(c.eax, 0x7F5BA0u);  // 0075420D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x747D70u);  // 00754213 mov dword ptr [eax+0x04], 0x747D70
        W32(c.eax + 0x8u, c.esi);  // 0075421A mov [eax+0x08], esi
        goto loc_00754221;  // 0075421D jmp 0x00754221
    }
    c.eax = 0u;  // 0075421F xor eax, eax
loc_00754221:
    Push(c, c.edi);  // 00754221 push edi
    Push(c, c.eax);  // 00754222 push eax
    Push(c, c.esi);  // 00754223 push esi
    Push(c, c.edi);  // 00754224 push edi
    Push(c, c.edi);  // 00754225 push edi
    Push(c, c.edi);  // 00754226 push edi
    CallAt(c, R32(0x92216Cu), 0x0075422D);  // 00754227 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075422D add esp, 0x18
    Push(c, 0x81E8A0u);  // 00754230 push 0x81E8A0
    c.ecx = c.esp + 0x1Cu;  // 00754235 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075423E);  // 00754239 call 0x0011EB50
    Push(c, 0x1u);  // 0075423E push 0x01
    Push(c, c.edi);  // 00754240 push edi
    Push(c, c.edi);  // 00754241 push edi
    c.eax = c.esp + 0x24u;  // 00754242 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00754246 push 0xD786B4C
    Push(c, c.eax);  // 0075424B push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 0075424C mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x0075425A);  // 00754254 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075425A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075425D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00754261 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00754263 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x0075426C);  // 00754267 call 0x0011D640
    Push(c, c.esi);  // 0075426C push esi
    CallAt(c, R32(0x922214u), 0x00754273);  // 0075426D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00754273 add esp, 0x04
    if (c.eax != 0) {  // 00754278 jz 0x00754291
        c.eax = 0xE2A210CFu;  // 0075427A mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075427F push eax
        Push(c, c.ecx);  // 00754280 push ecx
        c.eax = c.esp;  // 00754281 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00754283 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00754287 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0075428E);  // 00754289 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075428E add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 00754291 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 00754297 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.ecx + 0x99Cu, c.xmm[0].u[0]);  // 0075429F movss [ecx+0x99C], xmm0
    c.edx = R32(0x922030u);  // 007542A7 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 007542AD movss xmm0, dword ptr [0x0083EB98]
    W32(c.edx + 0x888u, c.xmm[0].u[0]);  // 007542B5 movss [edx+0x888], xmm0
    c.eax = R32(0x922030u);  // 007542BD mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 007542C2 movss xmm0, dword ptr [0x008137B0]
    W32(c.eax + 0x97Cu, c.xmm[0].u[0]);  // 007542CA movss [eax+0x97C], xmm0
    c.esi = R32(0x922030u);  // 007542D2 mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 007542DA jz 0x007542E1
        c.esi = c.esi + 0x4u;  // 007542DC add esi, 0x04
        goto loc_007542E3;  // 007542DF jmp 0x007542E3
    }
    c.esi = 0u;  // 007542E1 xor esi, esi
loc_007542E3:
    Push(c, 0x81FB60u);  // 007542E3 push 0x81FB60
    c.ecx = c.esp + 0x1Cu;  // 007542E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007542F1);  // 007542EC call 0x0011EB50
    Push(c, c.eax);  // 007542F1 push eax
    Push(c, c.ecx);  // 007542F2 push ecx
    c.ecx = R32(c.esi);  // 007542F3 mov ecx, [esi]
    c.eax = c.esp;  // 007542F5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007542F7 mov [esp+0x1C], esp
    Push(c, 0x74A330u);  // 007542FB push 0x74A330
    Push(c, c.edi);  // 00754300 push edi
    Push(c, c.edi);  // 00754301 push edi
    Push(c, c.edi);  // 00754302 push edi
    Push(c, c.edi);  // 00754303 push edi
    W32(c.esp + 0x44u, 0x9u);  // 00754304 mov dword ptr [esp+0x44], 0x09
    W32(c.eax, c.ecx);  // 0075430C mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00754313);  // 0075430E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00754313 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00754316 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebp);  // 0075431A mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754323);  // 0075431E call 0x0011D640
    Push(c, c.ecx);  // 00754323 push ecx
    c.ecx = c.esp;  // 00754324 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00754326 mov [esp+0x1C], esp
    Push(c, 0x81FBA8u);  // 0075432A push 0x81FBA8
    CallAt(c, 0x0011EB50, 0x00754334);  // 0075432F call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00754339);  // 00754334 call 0x00749AE0
    c.eax = R32(0x922030u);  // 00754339 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x904u)));  // 0075433E mov cl, byte ptr [eax+0x904]
    c.esp = c.esp + 0x4u;  // 00754344 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 00754349 jnz 0x00754365
        c.edx = R32(c.eax + 0x4u);  // 0075434B mov edx, [eax+0x04]
        c.ecx = 0xC2070D89u;  // 0075434E mov ecx, 0xC2070D89
        Push(c, c.ecx);  // 00754353 push ecx
        Push(c, c.ecx);  // 00754354 push ecx
        c.ecx = c.esp;  // 00754355 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00754357 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0075435B mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00754362);  // 0075435D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00754362 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 00754365 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075436A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754373);  // 0075436E call 0x0011EB50
    c.ebx = 0xAu;  // 00754373 mov ebx, 0x0A
    Push(c, 0x81FB4Cu);  // 00754378 push 0x81FB4C
    c.ecx = c.esp + 0x18u;  // 0075437D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754381 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075438A);  // 00754385 call 0x0011EB50
    Push(c, c.edi);  // 0075438A push edi
    Push(c, c.edi);  // 0075438B push edi
    c.eax = c.esp + 0x18u;  // 0075438C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754390 push eax
    c.ecx = c.esp + 0x20u;  // 00754391 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754395 push ecx
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 00754396 mov byte ptr [esp+0x38], 0x0B
    CallAt(c, R32(0x9221CCu), 0x007543A1);  // 0075439B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007543A1 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007543A6 mov [esp+0x18], eax
    if (ua == ub) {  // 007543AA jnz 0x007543B0
        W32(c.esp + 0x18u, c.edi);  // 007543AC mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 007543B0 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 007543B5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007543B9 push edx
    Push(c, c.eax);  // 007543BA push eax
    CallAt(c, R32(0x922618u), 0x007543C1);  // 007543BB call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007543C1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007543C4 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007543C8 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007543D1);  // 007543CC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007543D1 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 007543D5 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x007543DE);  // 007543D9 call 0x0011D640
    Push(c, 0x3F800000u);  // 007543DE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007543E8);  // 007543E3 call 0x0011E4F0
    c.esi = R32(0x922030u);  // 007543E8 mov esi, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007543EE add esp, 0x04
    if (c.esi != c.edi) {  // 007543F3 jz 0x007543FA
        c.esi = c.esi + 0x4u;  // 007543F5 add esi, 0x04
        goto loc_007543FC;  // 007543F8 jmp 0x007543FC
    }
    c.esi = 0u;  // 007543FA xor esi, esi
loc_007543FC:
    Push(c, 0x81FB34u);  // 007543FC push 0x81FB34
    c.ecx = c.esp + 0x14u;  // 00754401 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075440A);  // 00754405 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0075440A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075440E push ecx
    c.edx = c.esp + 0x18u;  // 0075440F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754413 push edx
    Push(c, c.eax);  // 00754414 push eax
    Push(c, c.ecx);  // 00754415 push ecx
    c.ecx = R32(c.esi);  // 00754416 mov ecx, [esi]
    c.eax = c.esp;  // 00754418 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0075441A mov [esp+0x2C], esp
    Push(c, 0x7497F0u);  // 0075441E push 0x7497F0
    Push(c, 0x0u);  // 00754423 push 0x00
    Push(c, 0x0u);  // 00754425 push 0x00
    Push(c, 0x0u);  // 00754427 push 0x00
    c.edi = 0x18A53A03u;  // 00754429 mov edi, 0x18A53A03
    Push(c, 0x0u);  // 0075442E push 0x00
    W32(c.esp + 0x4Cu, 0xCu);  // 00754430 mov dword ptr [esp+0x4C], 0x0C
    W32(c.esp + 0x3Cu, c.edi);  // 00754438 mov [esp+0x3C], edi
    W32(c.esp + 0x38u, 0x3u);  // 0075443C mov dword ptr [esp+0x38], 0x03
    W32(c.eax, c.ecx);  // 00754444 mov [eax], ecx
    CallAt(c, 0x0075ECA0, 0x0075444B);  // 00754446 call 0x0075ECA0
    c.esp = c.esp + 0x24u;  // 0075444B add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0075444E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754452 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x0075445B);  // 00754456 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075445B mov eax, [0x00922030]
    if (c.eax != 0) {  // 00754462 jz 0x00754469
        c.esi = c.eax + 0x4u;  // 00754464 lea esi, [eax+0x04]
        goto loc_0075446B;  // 00754467 jmp 0x0075446B
    }
    c.esi = 0u;  // 00754469 xor esi, esi
loc_0075446B:
    Push(c, 0x81FB20u);  // 0075446B push 0x81FB20
    c.ecx = c.esp + 0x18u;  // 00754470 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00754479);  // 00754474 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00754479 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075447D push edx
    Push(c, c.eax);  // 0075447E push eax
    Push(c, c.ecx);  // 0075447F push ecx
    c.ecx = R32(c.esi);  // 00754480 mov ecx, [esi]
    c.eax = c.esp;  // 00754482 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00754484 mov [esp+0x28], esp
    Push(c, 0x7452D0u);  // 00754488 push 0x7452D0
    Push(c, 0x0u);  // 0075448D push 0x00
    Push(c, 0x0u);  // 0075448F push 0x00
    Push(c, 0x0u);  // 00754491 push 0x00
    Push(c, 0x0u);  // 00754493 push 0x00
    W32(c.esp + 0x48u, 0xDu);  // 00754495 mov dword ptr [esp+0x48], 0x0D
    W32(c.esp + 0x38u, c.edi);  // 0075449D mov [esp+0x38], edi
    W32(c.eax, c.ecx);  // 007544A1 mov [eax], ecx
    CallAt(c, 0x004B0850, 0x007544A8);  // 007544A3 call 0x004B0850
    c.esp = c.esp + 0x20u;  // 007544A8 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 007544AB lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 007544AF mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x007544B8);  // 007544B3 call 0x0011D640
    c.eax = R32(0x922030u);  // 007544B8 mov eax, [0x00922030]
    if (c.eax != 0) {  // 007544BF jz 0x007544C6
        c.ecx = c.eax + 0x4u;  // 007544C1 lea ecx, [eax+0x04]
        goto loc_007544C8;  // 007544C4 jmp 0x007544C8
    }
    c.ecx = 0u;  // 007544C6 xor ecx, ecx
loc_007544C8:
    c.edx = R32(c.ecx);  // 007544C8 mov edx, [ecx]
    c.eax = c.edi;  // 007544CA mov eax, edi
    Push(c, c.eax);  // 007544CC push eax
    Push(c, c.ecx);  // 007544CD push ecx
    c.eax = c.esp;  // 007544CE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007544D0 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 007544D4 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007544DB);  // 007544D6 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007544DB add esp, 0x04
    c.ecx = c.esp;  // 007544DE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007544E0 mov [esp+0x20], esp
    Push(c, 0x81FB08u);  // 007544E4 push 0x81FB08
    CallAt(c, 0x0011EB50, 0x007544EE);  // 007544E9 call 0x0011EB50
    CallAt(c, 0x0074A790, 0x007544F3);  // 007544EE call 0x0074A790
    c.eax = R32(0x922030u);  // 007544F3 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007544F8 add esp, 0x04
    if (c.eax != 0) {  // 007544FD jz 0x00754504
        c.esi = c.eax + 0x4u;  // 007544FF lea esi, [eax+0x04]
        goto loc_00754506;  // 00754502 jmp 0x00754506
    }
    c.esi = 0u;  // 00754504 xor esi, esi
loc_00754506:
    c.eax = c.edi;  // 00754506 mov eax, edi
    Push(c, c.eax);  // 00754508 push eax
    Push(c, c.ecx);  // 00754509 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0075450A mov [esp+0x24], esp
    c.eax = c.esp;  // 0075450E mov eax, esp
    Push(c, c.ecx);  // 00754510 push ecx
    c.ecx = c.esp;  // 00754511 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00754513 mov [esp+0x28], esp
    Push(c, 0x81FB34u);  // 00754517 push 0x81FB34
    W32(c.eax, 0x2u);  // 0075451C mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00754527);  // 00754522 call 0x0011EB50
    Push(c, c.ecx);  // 00754527 push ecx
    c.ecx = R32(c.esi);  // 00754528 mov ecx, [esi]
    c.eax = c.esp;  // 0075452A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0075452C mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00754530 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x00754537);  // 00754532 call 0x007497F0
    c.esp = c.esp + 0x10u;  // 00754537 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075453A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075453F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754548);  // 00754543 call 0x0011EB50
    c.ebx = 0xEu;  // 00754548 mov ebx, 0x0E
    Push(c, 0x81FAF0u);  // 0075454D push 0x81FAF0
    c.ecx = c.esp + 0x18u;  // 00754552 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754556 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075455F);  // 0075455A call 0x0011EB50
    c.edi = 0u;  // 0075455F xor edi, edi
    Push(c, c.edi);  // 00754561 push edi
    Push(c, c.edi);  // 00754562 push edi
    c.edx = c.esp + 0x18u;  // 00754563 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754567 push edx
    c.eax = c.esp + 0x20u;  // 00754568 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075456C push eax
    W8(c.esp + 0x38u, uint8_t(0xFu));  // 0075456D mov byte ptr [esp+0x38], 0x0F
    CallAt(c, R32(0x9221CCu), 0x00754578);  // 00754572 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754578 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0075457D mov [esp+0x18], eax
    if (ua == ub) {  // 00754581 jnz 0x00754587
        W32(c.esp + 0x18u, c.edi);  // 00754583 mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 00754587 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075458D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00754591 push ecx
    Push(c, c.edx);  // 00754592 push edx
    CallAt(c, R32(0x922618u), 0x00754599);  // 00754593 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754599 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075459C lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 007545A0 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x007545A9);  // 007545A4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007545A9 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 007545AD mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x007545B6);  // 007545B1 call 0x0011D640
    c.esi = R32(0x922030u);  // 007545B6 mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 007545BE jz 0x007545C5
        c.esi = c.esi + 0x4u;  // 007545C0 add esi, 0x04
        goto loc_007545C7;  // 007545C3 jmp 0x007545C7
    }
    c.esi = 0u;  // 007545C5 xor esi, esi
loc_007545C7:
    Push(c, c.ecx);  // 007545C7 push ecx
    W32(c.esp + 0x20u, c.esp);  // 007545C8 mov [esp+0x20], esp
    c.eax = c.esp;  // 007545CC mov eax, esp
    Push(c, c.ecx);  // 007545CE push ecx
    c.ecx = c.esp;  // 007545CF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007545D1 mov [esp+0x24], esp
    Push(c, 0x81FB34u);  // 007545D5 push 0x81FB34
    W32(c.eax, 0x1u);  // 007545DA mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007545E5);  // 007545E0 call 0x0011EB50
    Push(c, c.ecx);  // 007545E5 push ecx
    c.ecx = R32(c.esi);  // 007545E6 mov ecx, [esi]
    c.eax = c.esp;  // 007545E8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007545EA mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007545EE mov [eax], ecx
    CallAt(c, 0x00749A00, 0x007545F5);  // 007545F0 call 0x00749A00
    c.esp = c.esp + 0xCu;  // 007545F5 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 007545F8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007545FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754606);  // 00754601 call 0x0011EB50
    c.ebx = 0x10u;  // 00754606 mov ebx, 0x10
    Push(c, 0x81FAD8u);  // 0075460B push 0x81FAD8
    c.ecx = c.esp + 0x18u;  // 00754610 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754614 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075461D);  // 00754618 call 0x0011EB50
    Push(c, c.edi);  // 0075461D push edi
    Push(c, c.edi);  // 0075461E push edi
    c.edx = c.esp + 0x18u;  // 0075461F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754623 push edx
    c.eax = c.esp + 0x20u;  // 00754624 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00754628 push eax
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 00754629 mov byte ptr [esp+0x38], 0x11
    CallAt(c, R32(0x9221CCu), 0x00754634);  // 0075462E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754634 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00754639 mov [esp+0x18], eax
    if (ua == ub) {  // 0075463D jnz 0x00754643
        W32(c.esp + 0x18u, c.edi);  // 0075463F mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 00754643 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 00754649 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075464D push ecx
    Push(c, c.edx);  // 0075464E push edx
    CallAt(c, R32(0x922618u), 0x00754655);  // 0075464F call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754655 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754658 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0075465C mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754665);  // 00754660 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754665 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754669 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754672);  // 0075466D call 0x0011D640
    c.esi = R32(0x922030u);  // 00754672 mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 0075467A jz 0x00754681
        c.esi = c.esi + 0x4u;  // 0075467C add esi, 0x04
        goto loc_00754683;  // 0075467F jmp 0x00754683
    }
    c.esi = 0u;  // 00754681 xor esi, esi
loc_00754683:
    c.eax = 0xD854F581u;  // 00754683 mov eax, 0xD854F581
    Push(c, c.eax);  // 00754688 push eax
    Push(c, c.ecx);  // 00754689 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0075468A mov [esp+0x24], esp
    c.eax = c.esp;  // 0075468E mov eax, esp
    Push(c, c.ecx);  // 00754690 push ecx
    c.ecx = c.esp;  // 00754691 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00754693 mov [esp+0x28], esp
    Push(c, 0x81FB08u);  // 00754697 push 0x81FB08
    W32(c.eax, 0x3u);  // 0075469C mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x007546A7);  // 007546A2 call 0x0011EB50
    Push(c, c.ecx);  // 007546A7 push ecx
    c.ecx = R32(c.esi);  // 007546A8 mov ecx, [esi]
    c.eax = c.esp;  // 007546AA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007546AC mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007546B0 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x007546B7);  // 007546B2 call 0x007497F0
    c.esp = c.esp + 0x10u;  // 007546B7 add esp, 0x10
    Push(c, 0x82DDA8u);  // 007546BA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007546BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007546C8);  // 007546C3 call 0x0011EB50
    c.ebx = 0x12u;  // 007546C8 mov ebx, 0x12
    Push(c, 0x81FAC0u);  // 007546CD push 0x81FAC0
    c.ecx = c.esp + 0x18u;  // 007546D2 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007546D6 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007546DF);  // 007546DA call 0x0011EB50
    Push(c, c.edi);  // 007546DF push edi
    Push(c, c.edi);  // 007546E0 push edi
    c.edx = c.esp + 0x18u;  // 007546E1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007546E5 push edx
    c.eax = c.esp + 0x20u;  // 007546E6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007546EA push eax
    W8(c.esp + 0x38u, uint8_t(0x13u));  // 007546EB mov byte ptr [esp+0x38], 0x13
    CallAt(c, R32(0x9221CCu), 0x007546F6);  // 007546F0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007546F6 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 007546FB mov [esp+0x18], eax
    if (ua == ub) {  // 007546FF jnz 0x00754705
        W32(c.esp + 0x18u, c.edi);  // 00754701 mov [esp+0x18], edi
    }
    c.edx = R32(0x922044u);  // 00754705 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0075470B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075470F push ecx
    Push(c, c.edx);  // 00754710 push edx
    CallAt(c, R32(0x922618u), 0x00754717);  // 00754711 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754717 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075471A lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0075471E mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754727);  // 00754722 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754727 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 0075472B mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754734);  // 0075472F call 0x0011D640
    c.esi = R32(0x922030u);  // 00754734 mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 0075473C jz 0x00754743
        c.esi = c.esi + 0x4u;  // 0075473E add esi, 0x04
        goto loc_00754745;  // 00754741 jmp 0x00754745
    }
    c.esi = 0u;  // 00754743 xor esi, esi
loc_00754745:
    c.eax = 0xD854F582u;  // 00754745 mov eax, 0xD854F582
    Push(c, c.eax);  // 0075474A push eax
    Push(c, c.ecx);  // 0075474B push ecx
    W32(c.esp + 0x24u, c.esp);  // 0075474C mov [esp+0x24], esp
    c.eax = c.esp;  // 00754750 mov eax, esp
    Push(c, c.ecx);  // 00754752 push ecx
    c.ecx = c.esp;  // 00754753 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00754755 mov [esp+0x28], esp
    Push(c, 0x81FB08u);  // 00754759 push 0x81FB08
    W32(c.eax, 0x3u);  // 0075475E mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00754769);  // 00754764 call 0x0011EB50
    Push(c, c.ecx);  // 00754769 push ecx
    c.ecx = R32(c.esi);  // 0075476A mov ecx, [esi]
    c.eax = c.esp;  // 0075476C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0075476E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00754772 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x00754779);  // 00754774 call 0x007497F0
    c.esp = c.esp + 0xCu;  // 00754779 add esp, 0x0C
    c.ecx = c.esp;  // 0075477C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075477E mov [esp+0x20], esp
    Push(c, 0x81F230u);  // 00754782 push 0x81F230
    CallAt(c, 0x0011EB50, 0x0075478C);  // 00754787 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00754791);  // 0075478C call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 00754791 add esp, 0x04
    Push(c, 0x81E88Cu);  // 00754794 push 0x81E88C
    c.ecx = c.esp + 0x1Cu;  // 00754799 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007547A2);  // 0075479D call 0x0011EB50
    Push(c, 0x1u);  // 007547A2 push 0x01
    Push(c, c.edi);  // 007547A4 push edi
    Push(c, c.edi);  // 007547A5 push edi
    c.edx = c.esp + 0x24u;  // 007547A6 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007547AA push 0xD786B4C
    Push(c, c.edx);  // 007547AF push edx
    W32(c.esp + 0x3Cu, 0x14u);  // 007547B0 mov dword ptr [esp+0x3C], 0x14
    CallAt(c, R32(0x9221C4u), 0x007547BE);  // 007547B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007547BE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007547C1 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 007547C5 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 007547C7 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x007547D0);  // 007547CB call 0x0011D640
    Push(c, c.esi);  // 007547D0 push esi
    CallAt(c, R32(0x922214u), 0x007547D7);  // 007547D1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007547D7 add esp, 0x04
    if (c.eax != 0) {  // 007547DC jz 0x007547F5
        c.eax = 0xE2A210CFu;  // 007547DE mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007547E3 push eax
        Push(c, c.ecx);  // 007547E4 push ecx
        c.eax = c.esp;  // 007547E5 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 007547E7 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 007547EB mov [eax], esi
        CallAt(c, 0x0011E570, 0x007547F2);  // 007547ED call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007547F2 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 007547F5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007547FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754803);  // 007547FE call 0x0011EB50
    c.ebx = 0x15u;  // 00754803 mov ebx, 0x15
    Push(c, 0x81FAACu);  // 00754808 push 0x81FAAC
    c.ecx = c.esp + 0x18u;  // 0075480D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754811 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0075481A);  // 00754815 call 0x0011EB50
    Push(c, c.edi);  // 0075481A push edi
    Push(c, c.edi);  // 0075481B push edi
    c.eax = c.esp + 0x18u;  // 0075481C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754820 push eax
    c.ecx = c.esp + 0x20u;  // 00754821 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754825 push ecx
    W8(c.esp + 0x38u, uint8_t(0x16u));  // 00754826 mov byte ptr [esp+0x38], 0x16
    CallAt(c, R32(0x9221CCu), 0x00754831);  // 0075482B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754831 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00754836 mov [esp+0x18], eax
    if (ua == ub) {  // 0075483A jnz 0x00754840
        W32(c.esp + 0x18u, c.edi);  // 0075483C mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 00754840 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00754845 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754849 push edx
    Push(c, c.eax);  // 0075484A push eax
    CallAt(c, R32(0x922618u), 0x00754851);  // 0075484B call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754851 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754854 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754858 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754861);  // 0075485C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754861 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754865 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x0075486E);  // 00754869 call 0x0011D640
    c.esi = R32(0x922030u);  // 0075486E mov esi, [0x00922030]
    if (c.esi != c.edi) {  // 00754876 jz 0x0075487D
        c.esi = c.esi + 0x4u;  // 00754878 add esi, 0x04
        goto loc_0075487F;  // 0075487B jmp 0x0075487F
    }
    c.esi = 0u;  // 0075487D xor esi, esi
loc_0075487F:
    c.eax = 0x828A8940u;  // 0075487F mov eax, 0x828A8940
    Push(c, c.eax);  // 00754884 push eax
    Push(c, c.ecx);  // 00754885 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00754886 mov [esp+0x24], esp
    c.eax = c.esp;  // 0075488A mov eax, esp
    Push(c, c.ecx);  // 0075488C push ecx
    c.ecx = c.esp;  // 0075488D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0075488F mov [esp+0x28], esp
    Push(c, 0x81FB08u);  // 00754893 push 0x81FB08
    W32(c.eax, 0x3u);  // 00754898 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x007548A3);  // 0075489E call 0x0011EB50
    Push(c, c.ecx);  // 007548A3 push ecx
    c.ecx = R32(c.esi);  // 007548A4 mov ecx, [esi]
    c.eax = c.esp;  // 007548A6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007548A8 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007548AC mov [eax], ecx
    CallAt(c, 0x007497F0, 0x007548B3);  // 007548AE call 0x007497F0
    c.edx = R32(0x922030u);  // 007548B3 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 007548B9 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.edx + 0x99Cu, c.xmm[0].u[0]);  // 007548C1 movss [edx+0x99C], xmm0
    c.eax = R32(0x922030u);  // 007548C9 mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 007548CE movss xmm0, dword ptr [0x0083EB98]
    W32(c.eax + 0x888u, c.xmm[0].u[0]);  // 007548D6 movss [eax+0x888], xmm0
    c.ecx = R32(0x922030u);  // 007548DE mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 007548E4 movss xmm0, dword ptr [0x008137B0]
    W32(c.ecx + 0x97Cu, c.xmm[0].u[0]);  // 007548EC movss [ecx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 007548F4 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 007548F9 add esp, 0x10
    if (c.eax != c.edi) {  // 007548FE jz 0x00754905
        c.esi = c.eax + 0x4u;  // 00754900 lea esi, [eax+0x04]
        goto loc_00754907;  // 00754903 jmp 0x00754907
    }
    c.esi = 0u;  // 00754905 xor esi, esi
loc_00754907:
    Push(c, 0x81FAA0u);  // 00754907 push 0x81FAA0
    c.ecx = c.esp + 0x1Cu;  // 0075490C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00754915);  // 00754910 call 0x0011EB50
    c.edx = R32(c.esi);  // 00754915 mov edx, [esi]
    Push(c, c.eax);  // 00754917 push eax
    Push(c, c.ecx);  // 00754918 push ecx
    c.eax = c.esp;  // 00754919 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075491B mov [esp+0x24], esp
    Push(c, 0x74A330u);  // 0075491F push 0x74A330
    Push(c, c.edi);  // 00754924 push edi
    Push(c, c.edi);  // 00754925 push edi
    Push(c, c.edi);  // 00754926 push edi
    Push(c, c.edi);  // 00754927 push edi
    W32(c.esp + 0x44u, 0x17u);  // 00754928 mov dword ptr [esp+0x44], 0x17
    W32(c.eax, c.edx);  // 00754930 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00754937);  // 00754932 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00754937 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0075493A lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebp);  // 0075493E mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754947);  // 00754942 call 0x0011D640
    Push(c, c.ecx);  // 00754947 push ecx
    c.ecx = c.esp;  // 00754948 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075494A mov [esp+0x20], esp
    Push(c, 0x81FB34u);  // 0075494E push 0x81FB34
    CallAt(c, 0x0011EB50, 0x00754958);  // 00754953 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075495D);  // 00754958 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 0075495D add esp, 0x04
    Push(c, 0x81E864u);  // 00754960 push 0x81E864
    c.ecx = c.esp + 0x1Cu;  // 00754965 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075496E);  // 00754969 call 0x0011EB50
    Push(c, 0x1u);  // 0075496E push 0x01
    Push(c, c.edi);  // 00754970 push edi
    Push(c, c.edi);  // 00754971 push edi
    c.eax = c.esp + 0x24u;  // 00754972 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00754976 push 0xD786B4C
    Push(c, c.eax);  // 0075497B push eax
    W32(c.esp + 0x3Cu, 0x18u);  // 0075497C mov dword ptr [esp+0x3C], 0x18
    CallAt(c, R32(0x9221C4u), 0x0075498A);  // 00754984 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075498A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075498D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00754991 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00754993 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x0075499C);  // 00754997 call 0x0011D640
    Push(c, c.esi);  // 0075499C push esi
    CallAt(c, R32(0x922214u), 0x007549A3);  // 0075499D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007549A3 add esp, 0x04
    if (c.eax != 0) {  // 007549A8 jz 0x007549C1
        c.eax = 0xE2A210CFu;  // 007549AA mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007549AF push eax
        Push(c, c.ecx);  // 007549B0 push ecx
        c.eax = c.esp;  // 007549B1 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 007549B3 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 007549B7 mov [eax], esi
        CallAt(c, 0x0011E570, 0x007549BE);  // 007549B9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007549BE add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 007549C1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007549C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007549CF);  // 007549CA call 0x0011EB50
    c.ebx = 0x19u;  // 007549CF mov ebx, 0x19
    Push(c, 0x81FA8Cu);  // 007549D4 push 0x81FA8C
    c.ecx = c.esp + 0x18u;  // 007549D9 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 007549DD mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007549E6);  // 007549E1 call 0x0011EB50
    Push(c, c.edi);  // 007549E6 push edi
    Push(c, c.edi);  // 007549E7 push edi
    c.ecx = c.esp + 0x18u;  // 007549E8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007549EC push ecx
    c.edx = c.esp + 0x20u;  // 007549ED lea edx, [esp+0x20]
    Push(c, c.edx);  // 007549F1 push edx
    W8(c.esp + 0x38u, uint8_t(0x1Au));  // 007549F2 mov byte ptr [esp+0x38], 0x1A
    CallAt(c, R32(0x9221CCu), 0x007549FD);  // 007549F7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007549FD add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00754A02 mov [esp+0x18], eax
    if (ua == ub) {  // 00754A06 jnz 0x00754A0C
        W32(c.esp + 0x18u, c.edi);  // 00754A08 mov [esp+0x18], edi
    }
    c.ecx = R32(0x922044u);  // 00754A0C mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 00754A12 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754A16 push eax
    Push(c, c.ecx);  // 00754A17 push ecx
    CallAt(c, R32(0x922618u), 0x00754A1E);  // 00754A18 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754A1E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754A21 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754A25 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754A2E);  // 00754A29 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754A2E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754A32 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754A3B);  // 00754A36 call 0x0011D640
    Push(c, c.ecx);  // 00754A3B push ecx
    c.ecx = c.esp;  // 00754A3C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00754A3E mov [esp+0x20], esp
    Push(c, 0x81FB08u);  // 00754A42 push 0x81FB08
    CallAt(c, 0x0011EB50, 0x00754A4C);  // 00754A47 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00754A51);  // 00754A4C call 0x00749AE0
    c.esi = R32(0x922030u);  // 00754A51 mov esi, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00754A57 add esp, 0x04
    if (c.esi != c.edi) {  // 00754A5C jz 0x00754A63
        c.esi = c.esi + 0x4u;  // 00754A5E add esi, 0x04
        goto loc_00754A65;  // 00754A61 jmp 0x00754A65
    }
    c.esi = 0u;  // 00754A63 xor esi, esi
loc_00754A65:
    Push(c, c.ecx);  // 00754A65 push ecx
    W32(c.esp + 0x20u, c.esp);  // 00754A66 mov [esp+0x20], esp
    c.eax = c.esp;  // 00754A6A mov eax, esp
    Push(c, c.ecx);  // 00754A6C push ecx
    c.ecx = c.esp;  // 00754A6D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00754A6F mov [esp+0x24], esp
    Push(c, 0x81F310u);  // 00754A73 push 0x81F310
    W32(c.eax, 0x6u);  // 00754A78 mov dword ptr [eax], 0x06
    CallAt(c, 0x0011EB50, 0x00754A83);  // 00754A7E call 0x0011EB50
    c.edx = R32(c.esi);  // 00754A83 mov edx, [esi]
    Push(c, c.ecx);  // 00754A85 push ecx
    c.eax = c.esp;  // 00754A86 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00754A88 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00754A8C mov [eax], edx
    CallAt(c, 0x00749A00, 0x00754A93);  // 00754A8E call 0x00749A00
    c.esp = c.esp + 0xCu;  // 00754A93 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00754A96 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00754A9B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00754AA4);  // 00754A9F call 0x0011EB50
    c.ebx = 0x1Bu;  // 00754AA4 mov ebx, 0x1B
    Push(c, 0x81FA60u);  // 00754AA9 push 0x81FA60
    c.ecx = c.esp + 0x18u;  // 00754AAE lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00754AB2 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00754ABB);  // 00754AB6 call 0x0011EB50
    Push(c, c.edi);  // 00754ABB push edi
    Push(c, c.edi);  // 00754ABC push edi
    c.eax = c.esp + 0x18u;  // 00754ABD lea eax, [esp+0x18]
    Push(c, c.eax);  // 00754AC1 push eax
    c.ecx = c.esp + 0x20u;  // 00754AC2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00754AC6 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1Cu));  // 00754AC7 mov byte ptr [esp+0x38], 0x1C
    CallAt(c, R32(0x9221CCu), 0x00754AD2);  // 00754ACC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00754AD2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 00754AD7 mov [esp+0x18], eax
    if (ua == ub) {  // 00754ADB jnz 0x00754AE1
        W32(c.esp + 0x18u, c.edi);  // 00754ADD mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 00754AE1 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00754AE6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00754AEA push edx
    Push(c, c.eax);  // 00754AEB push eax
    CallAt(c, R32(0x922618u), 0x00754AF2);  // 00754AEC call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00754AF2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00754AF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00754AF9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00754B02);  // 00754AFD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00754B02 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebp);  // 00754B06 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00754B0F);  // 00754B0A call 0x0011D640
    c.eax = R32(0x922030u);  // 00754B0F mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 00754B16 jz 0x00754B1D
        c.eax = c.eax + 0x4u;  // 00754B18 add eax, 0x04
        goto loc_00754B1F;  // 00754B1B jmp 0x00754B1F
    }
    c.eax = 0u;  // 00754B1D xor eax, eax
loc_00754B1F:
    c.esi = R32(c.eax);  // 00754B1F mov esi, [eax]
    Push(c, 0xCu);  // 00754B21 push 0x0C
    CallAt(c, R32(0x922928u), 0x00754B29);  // 00754B23 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00754B29 add esp, 0x04
    if (c.eax != c.edi) {  // 00754B2E jz 0x00754B42
        W32(c.eax, 0x7F5BA0u);  // 00754B30 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7531D0u);  // 00754B36 mov dword ptr [eax+0x04], 0x7531D0
        W32(c.eax + 0x8u, c.esi);  // 00754B3D mov [eax+0x08], esi
        goto loc_00754B44;  // 00754B40 jmp 0x00754B44
    }
    c.eax = 0u;  // 00754B42 xor eax, eax
loc_00754B44:
    Push(c, c.edi);  // 00754B44 push edi
    Push(c, c.eax);  // 00754B45 push eax
    Push(c, c.esi);  // 00754B46 push esi
    Push(c, c.edi);  // 00754B47 push edi
    Push(c, c.edi);  // 00754B48 push edi
    Push(c, c.edi);  // 00754B49 push edi
    CallAt(c, R32(0x92216Cu), 0x00754B50);  // 00754B4A call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00754B50 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00754B54 add esp, 0x18
    c.edi = Pop(c);  // 00754B57 pop edi
    c.esi = Pop(c);  // 00754B58 pop esi
    c.ebp = Pop(c);  // 00754B59 pop ebp
    W32(c.fs_base, c.ecx);  // 00754B5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00754B61 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00754B62 add esp, 0x1C
    return Ret(c);  // 00754B65 ret
}

// BroLvl_eilendorf_RightBranch (00756500): calls Scr_StartThread_ent_str_f_ORAN ("right_branch_approach"), Scr_WaitTill, Scr_GetEntArray ("right_branch_guys1"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_spawned"), the script interface's ScrEnt_SetGroupname ("right_branch_germans1"), ScrWait_NotifyName ("killed_vierling1"), ScrWait_NotifyName ("killed_vierling2"), ScrWait_NotifyName ("killed_vierling3"), the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_GetNode ("targetname", "fv3_defend_chain"), the script interface's GScr_SetGoalNode, BroLvl_eiledorf_WaitLoop_7498F0 ("right_branch1_clear", "right_branch_germans1"), the script interface's GScr_GetNode ("targetname", "right_bunker_moveup_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("right_bunker_moveup"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "right_branch_inside1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("enter_right_bunker"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk3a"), BroLvl_eiledorf_DamageAliveInArray ("fv_bunker_chargers"), BroLvl_eiledorf_DamageAliveInArray ("fv2_outside_germans"), Scr_Wait, BroLvl_eiledorf_WaitLoop_7498F0 ("right_branch2_clear", "right_branch_germans2"), the script interface's GScr_GetNode ("targetname", "right_branch_inside2"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("post_right_branch"), Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_eiledorf_DamageAliveInArray ("fv3_outside_germans"), the script interface's GScr_GetNode ("targetname", "post_right_branch"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("approaching_center_bunker"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "smith_center_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_center_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("entering_midbunker"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk3b"), the script interface's GScr_GetNode ("targetname", "midbunker_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetNode ("targetname", "smith_center_spot2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "kelly_center_spot2"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, BroLvl_eiledorf_WaitLoop_7498F0 ("midbunker_clear", "midbunker_germans1"), the script interface's Scr_QueueNotify, the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_GetNode ("targetname", "midbunker_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("leaving_midbunker"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "pre_comm_chain"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_eiledorf_WaitLoop_7498F0 ("pre_comm_clear", "pre_comm_germans"), the script interface's GScr_GetEntArray ("start_duckshoot"), the script interface's ScrIface_Alloc (2 times), the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0xC5AEABD2, 0x3DCCCCCD, 0xF6F4128B, 0x781389C6); sets to 1 the bytes +0x54, +0x997, +0x894 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_CommBunkerDoor, BroLvl_eilendorf_Duckshoot; in an SEH frame, its script strings released
void BroLvl_eilendorf_RightBranch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00756500 push 0xFFFFFFFF
    Push(c, 0x36715Cu);  // 00756502 push 0x36715C
    c.eax = R32(c.fs_base);  // 00756507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075650D push eax
    W32(c.fs_base, c.esp);  // 0075650E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00756515 sub esp, 0x1C
    Push(c, c.ebx);  // 00756518 push ebx
    Push(c, c.ebp);  // 00756519 push ebp
    c.ebx = 0u;  // 0075651A xor ebx, ebx
    Push(c, c.esi);  // 0075651C push esi
    Push(c, c.edi);  // 0075651D push edi
    W32(c.esp + 0x20u, c.ebx);  // 0075651E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00756522 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00756526 mov [esp+0x28], ebx
    c.eax = R32(0x922030u);  // 0075652A mov eax, [0x00922030]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, c.ebx);  // 00756531 mov [esp+0x34], ebx
    if (ua != ub) {  // 00756535 jz 0x0075653C
        c.esi = c.eax + 0x4u;  // 00756537 lea esi, [eax+0x04]
        goto loc_0075653E;  // 0075653A jmp 0x0075653E
    }
    c.esi = 0u;  // 0075653C xor esi, esi
loc_0075653E:
    Push(c, 0x81E7CCu);  // 0075653E push 0x81E7CC
    c.ecx = c.esp + 0x18u;  // 00756543 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075654C);  // 00756547 call 0x0011EB50
    c.edx = R32(c.esi);  // 0075654C mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 0075654E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00756552 push ecx
    Push(c, c.eax);  // 00756553 push eax
    Push(c, c.ecx);  // 00756554 push ecx
    c.eax = c.esp;  // 00756555 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00756557 mov [esp+0x1C], esp
    Push(c, 0x7452D0u);  // 0075655B push 0x7452D0
    Push(c, c.ebx);  // 00756560 push ebx
    Push(c, c.ebx);  // 00756561 push ebx
    Push(c, c.ebx);  // 00756562 push ebx
    Push(c, c.ebx);  // 00756563 push ebx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00756564 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x38u, 0xC5AEABD2u);  // 00756569 mov dword ptr [esp+0x38], 0xC5AEABD2
    W32(c.eax, c.edx);  // 00756571 mov [eax], edx
    CallAt(c, 0x004B0850, 0x00756578);  // 00756573 call 0x004B0850
    c.esp = c.esp + 0x20u;  // 00756578 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0075657B lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0075657F mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756588);  // 00756583 call 0x0011D640
    c.eax = R32(0x922030u);  // 00756588 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075658F jz 0x00756596
        c.ecx = c.eax + 0x4u;  // 00756591 lea ecx, [eax+0x04]
        goto loc_00756598;  // 00756594 jmp 0x00756598
    }
    c.ecx = 0u;  // 00756596 xor ecx, ecx
loc_00756598:
    c.eax = 0xC5AEABD2u;  // 00756598 mov eax, 0xC5AEABD2
    Push(c, c.eax);  // 0075659D push eax
    Push(c, c.ecx);  // 0075659E push ecx
    c.ecx = R32(c.ecx);  // 0075659F mov ecx, [ecx]
    c.eax = c.esp;  // 007565A1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007565A3 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007565A7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007565AE);  // 007565A9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007565AE add esp, 0x08
    Push(c, 0x81FF98u);  // 007565B1 push 0x81FF98
    c.ecx = c.esp + 0x14u;  // 007565B6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007565BF);  // 007565BA call 0x0011EB50
    Push(c, c.ebx);  // 007565BF push ebx
    c.edx = c.esp + 0x24u;  // 007565C0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007565C4 push edx
    c.eax = 0xD786B4Cu;  // 007565C5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007565CA push eax
    c.eax = c.esp + 0x1Cu;  // 007565CB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007565CF push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 007565D0 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x007565DA);  // 007565D5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007565DA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 007565DD lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007565E1 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007565EA);  // 007565E5 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 007565EA mov eax, [esp+0x28]
    c.ecx = 0u;  // 007565EE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 007565F2 setnle cl
    if (c.ecx == c.ebx) goto loc_0075671D;  // 007565F7 jz 0x0075671D
    c.ebp = 0u;  // 007565FD xor ebp, ebp
    c.edi = 0x1u;  // 007565FF mov edi, 0x01
loc_00756604:
    c.ecx = c.edi - 0x1u;  // 00756604 lea ecx, [edi-0x01]
    if (c.ecx < c.eax) {  // 00756609 jnb 0x00756614
        c.ecx = R32(c.esp + 0x20u);  // 0075660B mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 0075660F lea eax, [ecx+ebp*1]
        goto loc_00756628;  // 00756612 jmp 0x00756628
    }
    c.edx = c.edi + 0x3u;  // 00756614 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00756617 push edx
    Push(c, c.edi);  // 00756618 push edi
    c.ecx = c.esp + 0x28u;  // 00756619 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00756622);  // 0075661D call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00756622 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 00756626 add eax, ebp
loc_00756628:
    c.eax = R32(c.eax);  // 00756628 mov eax, [eax]
    Push(c, c.ebx);  // 0075662A push ebx
    Push(c, c.eax);  // 0075662B push eax
    CallAt(c, R32(0x922520u), 0x00756632);  // 0075662C call [0x00922520]
    c.esi = c.eax;  // 00756632 mov esi, eax
    Push(c, c.esi);  // 00756634 push esi
    CallAt(c, R32(0x922214u), 0x0075663B);  // 00756635 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0075663B add esp, 0x0C
    if (c.eax == 0) goto loc_00756701;  // 00756640 jz 0x00756701
    c.ecx = R32(c.esp + 0x28u);  // 00756646 mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 0075664A lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0075664F jnb 0x00756659
        c.ecx = R32(c.esp + 0x20u);  // 00756651 mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.ebp;  // 00756655 add ecx, ebp
        goto loc_0075666E;  // 00756657 jmp 0x0075666E
    }
    c.edx = c.edi + 0x3u;  // 00756659 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0075665C push edx
    Push(c, c.edi);  // 0075665D push edi
    c.ecx = c.esp + 0x28u;  // 0075665E lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00756667);  // 00756662 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00756667 mov eax, [esp+0x20]
    c.ecx = c.eax + c.ebp * 1;  // 0075666B lea ecx, [eax+ebp*1]
loc_0075666E:
    c.edx = c.esp + 0x14u;  // 0075666E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00756672 push edx
    CallAt(c, 0x00119EF0, 0x00756678);  // 00756673 call 0x00119EF0
    Push(c, 0x814268u);  // 00756678 push 0x814268
    Push(c, c.eax);  // 0075667D push eax
    c.eax = c.esp + 0x20u;  // 0075667E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00756682 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00756683 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EEC0, 0x0075668D);  // 00756688 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0075668D add esp, 0x08
    c.ecx = c.esp;  // 00756690 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756692 mov [esp+0x20], esp
    Push(c, c.eax);  // 00756696 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00756697 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x007566A1);  // 0075669C call 0x0011D5E0
    Push(c, c.esi);  // 007566A1 push esi
    CallAt(c, R32(0x922B54u), 0x007566A8);  // 007566A2 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 007566A8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007566AB lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 007566AF mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x007566B9);  // 007566B4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007566B9 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007566BD mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007566C6);  // 007566C1 call 0x0011D640
    Push(c, 0x81FF80u);  // 007566C6 push 0x81FF80
    c.ecx = c.esp + 0x14u;  // 007566CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007566D4);  // 007566CF call 0x0011EB50
    Push(c, c.ecx);  // 007566D4 push ecx
    c.edx = c.esp + 0x14u;  // 007566D5 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 007566D9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007566DB mov [esp+0x20], esp
    Push(c, c.edx);  // 007566DF push edx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 007566E0 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D5E0, 0x007566EA);  // 007566E5 call 0x0011D5E0
    Push(c, c.esi);  // 007566EA push esi
    CallAt(c, R32(0x922C1Cu), 0x007566F1);  // 007566EB call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 007566F1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007566F4 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007566F8 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756701);  // 007566FC call 0x0011D640
loc_00756701:
    c.eax = R32(c.esp + 0x28u);  // 00756701 mov eax, [esp+0x28]
    c.edi = c.edi + 1u;  // 00756705 inc edi
    c.edx = 0u;  // 00756706 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 00756708 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0075670B add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00756710 setl dl
    c.ecx = c.edx;  // 00756713 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_00756604;  // 00756717 jnz 0x00756604
loc_0075671D:
    c.eax = R32(0x922030u);  // 0075671D mov eax, [0x00922030]
    if (uint32_t(R8(c.eax + 0x93Du)) == (c.ebx & 0xFF)) {  // 00756728 jnz 0x00756748
        c.eax = R32(c.eax + 0x4u);  // 0075672A mov eax, [eax+0x04]
        Push(c, 0x81ED68u);  // 0075672D push 0x81ED68
        Push(c, c.ecx);  // 00756732 push ecx
        c.ecx = c.esp;  // 00756733 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00756735 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 00756739 mov [ecx], eax
        CallAt(c, 0x0011E750, 0x00756740);  // 0075673B call 0x0011E750
        c.eax = R32(0x922030u);  // 00756740 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 00756745 add esp, 0x08
    }
    if (uint32_t(R8(c.eax + 0x9A0u)) == (c.ebx & 0xFF)) {  // 0075674E jnz 0x0075676E
        c.edx = R32(c.eax + 0x4u);  // 00756750 mov edx, [eax+0x04]
        Push(c, 0x81F154u);  // 00756753 push 0x81F154
        Push(c, c.ecx);  // 00756758 push ecx
        c.ecx = c.esp;  // 00756759 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0075675B mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 0075675F mov [ecx], edx
        CallAt(c, 0x0011E750, 0x00756766);  // 00756761 call 0x0011E750
        c.eax = R32(0x922030u);  // 00756766 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0075676B add esp, 0x08
    }
    if (uint32_t(R8(c.eax + 0x89Cu)) == (c.ebx & 0xFF)) {  // 00756774 jnz 0x00756794
        c.eax = R32(c.eax + 0x4u);  // 00756776 mov eax, [eax+0x04]
        Push(c, 0x81F1B0u);  // 00756779 push 0x81F1B0
        Push(c, c.ecx);  // 0075677E push ecx
        c.ecx = c.esp;  // 0075677F mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00756781 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 00756785 mov [ecx], eax
        CallAt(c, 0x0011E750, 0x0075678C);  // 00756787 call 0x0011E750
        c.eax = R32(0x922030u);  // 0075678C mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 00756791 add esp, 0x08
    }
    c.ecx = R32(0x922044u);  // 00756794 mov ecx, [0x00922044]
    c.eax = R32(c.eax + 0x908u);  // 0075679A mov eax, [eax+0x908]
    Push(c, c.ecx);  // 007567A0 push ecx
    Push(c, c.eax);  // 007567A1 push eax
    CallAt(c, R32(0x92268Cu), 0x007567A8);  // 007567A2 call [0x0092268C]
    c.edx = R32(0x922030u);  // 007567A8 mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 007567AE mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x848u);  // 007567B4 mov eax, [edx+0x848]
    Push(c, c.ecx);  // 007567BA push ecx
    Push(c, c.eax);  // 007567BB push eax
    CallAt(c, R32(0x92268Cu), 0x007567C2);  // 007567BC call [0x0092268C]
    c.esp = c.esp + 0x10u;  // 007567C2 add esp, 0x10
    Push(c, 0x82DDA8u);  // 007567C5 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 007567CA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007567D3);  // 007567CE call 0x0011EB50
    Push(c, 0x81FF6Cu);  // 007567D3 push 0x81FF6C
    c.ecx = c.esp + 0x18u;  // 007567D8 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 007567DC mov byte ptr [esp+0x38], 0x06
    CallAt(c, 0x0011EB50, 0x007567E6);  // 007567E1 call 0x0011EB50
    Push(c, c.ebx);  // 007567E6 push ebx
    Push(c, c.ebx);  // 007567E7 push ebx
    c.edx = c.esp + 0x20u;  // 007567E8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007567EC push edx
    c.eax = c.esp + 0x20u;  // 007567ED lea eax, [esp+0x20]
    Push(c, c.eax);  // 007567F1 push eax
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 007567F2 mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221CCu), 0x007567FD);  // 007567F7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007567FD add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00756803 mov [esp+0x10], eax
    if (ua == ub) {  // 00756807 jnz 0x0075680D
        W32(c.esp + 0x10u, c.ebx);  // 00756809 mov [esp+0x10], ebx
    }
    c.edx = R32(0x922044u);  // 0075680D mov edx, [0x00922044]
    c.ecx = c.esp + 0x10u;  // 00756813 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00756817 push ecx
    Push(c, c.edx);  // 00756818 push edx
    CallAt(c, R32(0x922618u), 0x0075681F);  // 00756819 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075681F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756822 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 00756826 mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D640, 0x00756830);  // 0075682B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00756830 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756834 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0075683D);  // 00756838 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075683D mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00756844 jz 0x0075684B
        c.esi = c.eax + 0x4u;  // 00756846 lea esi, [eax+0x04]
        goto loc_0075684D;  // 00756849 jmp 0x0075684D
    }
    c.esi = 0u;  // 0075684B xor esi, esi
loc_0075684D:
    Push(c, c.ecx);  // 0075684D push ecx
    c.ecx = c.esp;  // 0075684E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756850 mov [esp+0x20], esp
    Push(c, 0x81FF58u);  // 00756854 push 0x81FF58
    CallAt(c, 0x0011EB50, 0x0075685E);  // 00756859 call 0x0011EB50
    Push(c, c.ecx);  // 0075685E push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075685F mov [esp+0x20], esp
    c.eax = c.esp;  // 00756863 mov eax, esp
    Push(c, c.ecx);  // 00756865 push ecx
    c.ecx = c.esp;  // 00756866 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00756868 mov [esp+0x24], esp
    Push(c, 0x81FF80u);  // 0075686C push 0x81FF80
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 00756871 mov byte ptr [esp+0x44], 0x08
    W32(c.eax, 0x2u);  // 00756876 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00756881);  // 0075687C call 0x0011EB50
    Push(c, c.ecx);  // 00756881 push ecx
    c.ecx = R32(c.esi);  // 00756882 mov ecx, [esi]
    c.eax = c.esp;  // 00756884 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00756886 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0075688A mov [eax], ecx
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0075688C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x007498F0, 0x00756895);  // 00756890 call 0x007498F0
    c.esp = c.esp + 0x10u;  // 00756895 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00756898 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075689D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007568A6);  // 007568A1 call 0x0011EB50
    Push(c, 0x81FF3Cu);  // 007568A6 push 0x81FF3C
    c.ecx = c.esp + 0x18u;  // 007568AB lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 007568AF mov byte ptr [esp+0x38], 0x09
    CallAt(c, 0x0011EB50, 0x007568B9);  // 007568B4 call 0x0011EB50
    Push(c, c.ebx);  // 007568B9 push ebx
    Push(c, c.ebx);  // 007568BA push ebx
    c.edx = c.esp + 0x18u;  // 007568BB lea edx, [esp+0x18]
    Push(c, c.edx);  // 007568BF push edx
    c.eax = c.esp + 0x20u;  // 007568C0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007568C4 push eax
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 007568C5 mov byte ptr [esp+0x44], 0x0A
    CallAt(c, R32(0x9221CCu), 0x007568D0);  // 007568CA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007568D0 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 007568D6 mov [esp+0x18], eax
    if (ua == ub) {  // 007568DA jnz 0x007568E0
        W32(c.esp + 0x18u, c.ebx);  // 007568DC mov [esp+0x18], ebx
    }
    c.edx = R32(0x922044u);  // 007568E0 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 007568E6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007568EA push ecx
    Push(c, c.edx);  // 007568EB push edx
    CallAt(c, R32(0x922618u), 0x007568F2);  // 007568EC call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007568F2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007568F5 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x9u));  // 007568F9 mov byte ptr [esp+0x34], 0x09
    CallAt(c, 0x0011D640, 0x00756903);  // 007568FE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756903 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756907 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756910);  // 0075690B call 0x0011D640
    Push(c, 0x81E7B8u);  // 00756910 push 0x81E7B8
    c.ecx = c.esp + 0x1Cu;  // 00756915 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075691E);  // 00756919 call 0x0011EB50
    Push(c, 0x1u);  // 0075691E push 0x01
    Push(c, c.ebx);  // 00756920 push ebx
    Push(c, c.ebx);  // 00756921 push ebx
    c.eax = c.esp + 0x24u;  // 00756922 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00756926 push 0xD786B4C
    Push(c, c.eax);  // 0075692B push eax
    W8(c.esp + 0x48u, uint8_t(0xBu));  // 0075692C mov byte ptr [esp+0x48], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00756937);  // 00756931 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00756937 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075693A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075693E mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756940 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756949);  // 00756944 call 0x0011D640
    Push(c, c.esi);  // 00756949 push esi
    CallAt(c, R32(0x922214u), 0x00756950);  // 0075694A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00756950 add esp, 0x04
    if (c.eax != 0) {  // 00756955 jz 0x0075696E
        c.eax = 0xE2A210CFu;  // 00756957 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075695C push eax
        Push(c, c.ecx);  // 0075695D push ecx
        c.eax = c.esp;  // 0075695E mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00756960 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00756964 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0075696B);  // 00756966 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075696B add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0075696E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756973 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075697C);  // 00756977 call 0x0011EB50
    Push(c, 0x81FF24u);  // 0075697C push 0x81FF24
    c.ecx = c.esp + 0x18u;  // 00756981 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0xCu));  // 00756985 mov byte ptr [esp+0x38], 0x0C
    CallAt(c, 0x0011EB50, 0x0075698F);  // 0075698A call 0x0011EB50
    Push(c, c.ebx);  // 0075698F push ebx
    Push(c, c.ebx);  // 00756990 push ebx
    c.ecx = c.esp + 0x18u;  // 00756991 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00756995 push ecx
    c.edx = c.esp + 0x20u;  // 00756996 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0075699A push edx
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 0075699B mov byte ptr [esp+0x44], 0x0D
    CallAt(c, R32(0x9221CCu), 0x007569A6);  // 007569A0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007569A6 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 007569AC mov [esp+0x18], eax
    if (ua == ub) {  // 007569B0 jnz 0x007569B6
        W32(c.esp + 0x18u, c.ebx);  // 007569B2 mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922044u);  // 007569B6 mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 007569BC lea eax, [esp+0x18]
    Push(c, c.eax);  // 007569C0 push eax
    Push(c, c.ecx);  // 007569C1 push ecx
    CallAt(c, R32(0x922618u), 0x007569C8);  // 007569C2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007569C8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007569CB lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0xCu));  // 007569CF mov byte ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011D640, 0x007569D9);  // 007569D4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007569D9 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007569DD mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007569E6);  // 007569E1 call 0x0011D640
    Push(c, 0x81E7F8u);  // 007569E6 push 0x81E7F8
    c.ecx = c.esp + 0x1Cu;  // 007569EB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007569F4);  // 007569EF call 0x0011EB50
    Push(c, 0x1u);  // 007569F4 push 0x01
    Push(c, c.ebx);  // 007569F6 push ebx
    Push(c, c.ebx);  // 007569F7 push ebx
    c.edx = c.esp + 0x24u;  // 007569F8 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007569FC push 0xD786B4C
    Push(c, c.edx);  // 00756A01 push edx
    W8(c.esp + 0x48u, uint8_t(0xEu));  // 00756A02 mov byte ptr [esp+0x48], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00756A0D);  // 00756A07 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00756A0D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00756A10 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00756A14 mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756A16 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756A1F);  // 00756A1A call 0x0011D640
    Push(c, c.esi);  // 00756A1F push esi
    CallAt(c, R32(0x922214u), 0x00756A26);  // 00756A20 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00756A26 add esp, 0x04
    if (c.eax != 0) {  // 00756A2B jz 0x00756A44
        c.eax = 0xE2A210CFu;  // 00756A2D mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00756A32 push eax
        Push(c, c.ecx);  // 00756A33 push ecx
        c.eax = c.esp;  // 00756A34 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00756A36 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00756A3A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00756A41);  // 00756A3C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00756A41 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00756A44 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00756A4B jz 0x00756A52
        c.esi = c.eax + 0x4u;  // 00756A4D lea esi, [eax+0x04]
        goto loc_00756A54;  // 00756A50 jmp 0x00756A54
    }
    c.esi = 0u;  // 00756A52 xor esi, esi
loc_00756A54:
    Push(c, 0x81FF18u);  // 00756A54 push 0x81FF18
    c.ecx = c.esp + 0x1Cu;  // 00756A59 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00756A62);  // 00756A5D call 0x0011EB50
    Push(c, c.eax);  // 00756A62 push eax
    Push(c, c.ecx);  // 00756A63 push ecx
    c.ecx = R32(c.esi);  // 00756A64 mov ecx, [esi]
    c.eax = c.esp;  // 00756A66 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00756A68 mov [esp+0x24], esp
    Push(c, 0x74A330u);  // 00756A6C push 0x74A330
    Push(c, c.ebx);  // 00756A71 push ebx
    Push(c, c.ebx);  // 00756A72 push ebx
    Push(c, c.ebx);  // 00756A73 push ebx
    Push(c, c.ebx);  // 00756A74 push ebx
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 00756A75 mov byte ptr [esp+0x50], 0x0F
    W32(c.eax, c.ecx);  // 00756A7A mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00756A81);  // 00756A7C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00756A81 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00756A84 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756A88 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756A91);  // 00756A8C call 0x0011D640
    Push(c, c.ecx);  // 00756A91 push ecx
    c.ecx = c.esp;  // 00756A92 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756A94 mov [esp+0x20], esp
    Push(c, 0x81FF04u);  // 00756A98 push 0x81FF04
    CallAt(c, 0x0011EB50, 0x00756AA2);  // 00756A9D call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00756AA7);  // 00756AA2 call 0x00749AE0
    c.ecx = c.esp;  // 00756AA7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756AA9 mov [esp+0x20], esp
    Push(c, 0x81FEF0u);  // 00756AAD push 0x81FEF0
    CallAt(c, 0x0011EB50, 0x00756AB7);  // 00756AB2 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00756ABC);  // 00756AB7 call 0x00749AE0
    Push(c, 0x3DCCCCCDu);  // 00756ABC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00756AC6);  // 00756AC1 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00756AC6 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00756ACB add esp, 0x08
    if (c.eax != c.ebx) {  // 00756AD0 jz 0x00756AD7
        c.esi = c.eax + 0x4u;  // 00756AD2 lea esi, [eax+0x04]
        goto loc_00756AD9;  // 00756AD5 jmp 0x00756AD9
    }
    c.esi = 0u;  // 00756AD7 xor esi, esi
loc_00756AD9:
    Push(c, c.ecx);  // 00756AD9 push ecx
    c.ecx = c.esp;  // 00756ADA mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756ADC mov [esp+0x20], esp
    Push(c, 0x81FEDCu);  // 00756AE0 push 0x81FEDC
    CallAt(c, 0x0011EB50, 0x00756AEA);  // 00756AE5 call 0x0011EB50
    Push(c, c.ecx);  // 00756AEA push ecx
    W32(c.esp + 0x20u, c.esp);  // 00756AEB mov [esp+0x20], esp
    c.eax = c.esp;  // 00756AEF mov eax, esp
    Push(c, c.ecx);  // 00756AF1 push ecx
    c.ecx = c.esp;  // 00756AF2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00756AF4 mov [esp+0x24], esp
    Push(c, 0x81FEC4u);  // 00756AF8 push 0x81FEC4
    W8(c.esp + 0x44u, uint8_t(0x10u));  // 00756AFD mov byte ptr [esp+0x44], 0x10
    W32(c.eax, 0x2u);  // 00756B02 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00756B0D);  // 00756B08 call 0x0011EB50
    c.edx = R32(c.esi);  // 00756B0D mov edx, [esi]
    Push(c, c.ecx);  // 00756B0F push ecx
    c.eax = c.esp;  // 00756B10 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00756B12 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00756B16 mov [eax], edx
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00756B18 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x007498F0, 0x00756B21);  // 00756B1C call 0x007498F0
    c.esp = c.esp + 0x10u;  // 00756B21 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00756B24 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756B29 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756B32);  // 00756B2D call 0x0011EB50
    Push(c, 0x81FEACu);  // 00756B32 push 0x81FEAC
    c.ecx = c.esp + 0x18u;  // 00756B37 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 00756B3B mov byte ptr [esp+0x38], 0x11
    CallAt(c, 0x0011EB50, 0x00756B45);  // 00756B40 call 0x0011EB50
    Push(c, c.ebx);  // 00756B45 push ebx
    Push(c, c.ebx);  // 00756B46 push ebx
    c.eax = c.esp + 0x18u;  // 00756B47 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00756B4B push eax
    c.ecx = c.esp + 0x20u;  // 00756B4C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00756B50 push ecx
    W8(c.esp + 0x44u, uint8_t(0x12u));  // 00756B51 mov byte ptr [esp+0x44], 0x12
    CallAt(c, R32(0x9221CCu), 0x00756B5C);  // 00756B56 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756B5C add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756B62 mov [esp+0x18], eax
    if (ua == ub) {  // 00756B66 jnz 0x00756B6C
        W32(c.esp + 0x18u, c.ebx);  // 00756B68 mov [esp+0x18], ebx
    }
    c.eax = R32(0x922044u);  // 00756B6C mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00756B71 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756B75 push edx
    Push(c, c.eax);  // 00756B76 push eax
    CallAt(c, R32(0x922618u), 0x00756B7D);  // 00756B77 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00756B7D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756B80 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x11u));  // 00756B84 mov byte ptr [esp+0x34], 0x11
    CallAt(c, 0x0011D640, 0x00756B8E);  // 00756B89 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756B8E lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756B92 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756B9B);  // 00756B96 call 0x0011D640
    Push(c, 0x81E7E4u);  // 00756B9B push 0x81E7E4
    c.ecx = c.esp + 0x1Cu;  // 00756BA0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00756BA9);  // 00756BA4 call 0x0011EB50
    Push(c, 0x1u);  // 00756BA9 push 0x01
    Push(c, c.ebx);  // 00756BAB push ebx
    Push(c, c.ebx);  // 00756BAC push ebx
    c.ecx = c.esp + 0x24u;  // 00756BAD lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00756BB1 push 0xD786B4C
    Push(c, c.ecx);  // 00756BB6 push ecx
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 00756BB7 mov byte ptr [esp+0x48], 0x13
    CallAt(c, R32(0x9221C4u), 0x00756BC2);  // 00756BBC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00756BC2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00756BC5 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00756BC9 mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756BCB mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756BD4);  // 00756BCF call 0x0011D640
    Push(c, c.esi);  // 00756BD4 push esi
    CallAt(c, R32(0x922214u), 0x00756BDB);  // 00756BD5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00756BDB add esp, 0x04
    if (c.eax != 0) {  // 00756BE0 jz 0x00756BF9
        c.eax = 0xE2A210CFu;  // 00756BE2 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00756BE7 push eax
        Push(c, c.ecx);  // 00756BE8 push ecx
        c.eax = c.esp;  // 00756BE9 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00756BEB mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00756BEF mov [eax], esi
        CallAt(c, 0x0011E570, 0x00756BF6);  // 00756BF1 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00756BF6 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 00756BF9 mov edx, [0x00922030]
    W8(c.edx + 0x997u, uint8_t(0x1u));  // 00756BFF mov byte ptr [edx+0x997], 0x01
    c.eax = R32(0x922030u);  // 00756C06 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00756C0D jz 0x00756C14
        c.eax = c.eax + 0x4u;  // 00756C0F add eax, 0x04
        goto loc_00756C16;  // 00756C12 jmp 0x00756C16
    }
    c.eax = 0u;  // 00756C14 xor eax, eax
loc_00756C16:
    c.eax = R32(c.eax);  // 00756C16 mov eax, [eax]
    Push(c, 0xF6F4128Bu);  // 00756C18 push 0xF6F4128B
    Push(c, c.eax);  // 00756C1D push eax
    CallAt(c, R32(0x9221A4u), 0x00756C24);  // 00756C1E call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00756C24 add esp, 0x04
    c.ecx = c.esp;  // 00756C27 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00756C29 mov [esp+0x20], esp
    Push(c, 0x81FC70u);  // 00756C2D push 0x81FC70
    CallAt(c, 0x0011EB50, 0x00756C37);  // 00756C32 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00756C3C);  // 00756C37 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 00756C3C add esp, 0x04
    Push(c, 0x82DDA8u);  // 00756C3F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756C44 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756C4D);  // 00756C48 call 0x0011EB50
    Push(c, 0x81E7E4u);  // 00756C4D push 0x81E7E4
    c.ecx = c.esp + 0x18u;  // 00756C52 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x14u));  // 00756C56 mov byte ptr [esp+0x38], 0x14
    CallAt(c, 0x0011EB50, 0x00756C60);  // 00756C5B call 0x0011EB50
    Push(c, c.ebx);  // 00756C60 push ebx
    Push(c, c.ebx);  // 00756C61 push ebx
    c.eax = c.esp + 0x18u;  // 00756C62 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00756C66 push eax
    c.ecx = c.esp + 0x20u;  // 00756C67 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00756C6B push ecx
    W8(c.esp + 0x44u, uint8_t(0x15u));  // 00756C6C mov byte ptr [esp+0x44], 0x15
    CallAt(c, R32(0x9221CCu), 0x00756C77);  // 00756C71 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756C77 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756C7D mov [esp+0x18], eax
    if (ua == ub) {  // 00756C81 jnz 0x00756C87
        W32(c.esp + 0x18u, c.ebx);  // 00756C83 mov [esp+0x18], ebx
    }
    c.eax = R32(0x922044u);  // 00756C87 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 00756C8C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756C90 push edx
    Push(c, c.eax);  // 00756C91 push eax
    CallAt(c, R32(0x922618u), 0x00756C98);  // 00756C92 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00756C98 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756C9B lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x14u));  // 00756C9F mov byte ptr [esp+0x34], 0x14
    CallAt(c, 0x0011D640, 0x00756CA9);  // 00756CA4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756CA9 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756CAD mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756CB6);  // 00756CB1 call 0x0011D640
    Push(c, 0x81FE90u);  // 00756CB6 push 0x81FE90
    c.ecx = c.esp + 0x1Cu;  // 00756CBB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00756CC4);  // 00756CBF call 0x0011EB50
    Push(c, 0x1u);  // 00756CC4 push 0x01
    Push(c, c.ebx);  // 00756CC6 push ebx
    Push(c, c.ebx);  // 00756CC7 push ebx
    c.ecx = c.esp + 0x24u;  // 00756CC8 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00756CCC push 0xD786B4C
    Push(c, c.ecx);  // 00756CD1 push ecx
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 00756CD2 mov byte ptr [esp+0x48], 0x16
    CallAt(c, R32(0x9221C4u), 0x00756CDD);  // 00756CD7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00756CDD add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00756CE0 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00756CE4 mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756CE6 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756CEF);  // 00756CEA call 0x0011D640
    Push(c, c.esi);  // 00756CEF push esi
    CallAt(c, R32(0x922214u), 0x00756CF6);  // 00756CF0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00756CF6 add esp, 0x04
    if (c.eax != 0) {  // 00756CFB jz 0x00756D14
        c.eax = 0xE2A210CFu;  // 00756CFD mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00756D02 push eax
        Push(c, c.ecx);  // 00756D03 push ecx
        c.eax = c.esp;  // 00756D04 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00756D06 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00756D0A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00756D11);  // 00756D0C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00756D11 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 00756D14 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756D19 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756D22);  // 00756D1D call 0x0011EB50
    Push(c, 0x81FE7Cu);  // 00756D22 push 0x81FE7C
    c.ecx = c.esp + 0x18u;  // 00756D27 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x17u));  // 00756D2B mov byte ptr [esp+0x38], 0x17
    CallAt(c, 0x0011EB50, 0x00756D35);  // 00756D30 call 0x0011EB50
    Push(c, c.ebx);  // 00756D35 push ebx
    Push(c, c.ebx);  // 00756D36 push ebx
    c.edx = c.esp + 0x18u;  // 00756D37 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756D3B push edx
    c.eax = c.esp + 0x20u;  // 00756D3C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00756D40 push eax
    W8(c.esp + 0x44u, uint8_t(0x18u));  // 00756D41 mov byte ptr [esp+0x44], 0x18
    CallAt(c, R32(0x9221CCu), 0x00756D4C);  // 00756D46 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756D4C add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756D52 mov [esp+0x18], eax
    if (ua == ub) {  // 00756D56 jnz 0x00756D5C
        W32(c.esp + 0x18u, c.ebx);  // 00756D58 mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922030u);  // 00756D5C mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00756D62 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 00756D68 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756D6C push edx
    Push(c, c.eax);  // 00756D6D push eax
    CallAt(c, R32(0x922688u), 0x00756D74);  // 00756D6E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00756D74 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756D77 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x17u));  // 00756D7B mov byte ptr [esp+0x34], 0x17
    CallAt(c, 0x0011D640, 0x00756D85);  // 00756D80 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756D85 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756D89 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756D92);  // 00756D8D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756D92 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756D97 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756DA0);  // 00756D9B call 0x0011EB50
    Push(c, 0x81FE68u);  // 00756DA0 push 0x81FE68
    c.ecx = c.esp + 0x18u;  // 00756DA5 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x19u));  // 00756DA9 mov byte ptr [esp+0x38], 0x19
    CallAt(c, 0x0011EB50, 0x00756DB3);  // 00756DAE call 0x0011EB50
    Push(c, c.ebx);  // 00756DB3 push ebx
    Push(c, c.ebx);  // 00756DB4 push ebx
    c.eax = c.esp + 0x18u;  // 00756DB5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00756DB9 push eax
    c.ecx = c.esp + 0x20u;  // 00756DBA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00756DBE push ecx
    W8(c.esp + 0x44u, uint8_t(0x1Au));  // 00756DBF mov byte ptr [esp+0x44], 0x1A
    CallAt(c, R32(0x9221CCu), 0x00756DCA);  // 00756DC4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756DCA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756DD0 mov [esp+0x18], eax
    if (ua == ub) {  // 00756DD4 jnz 0x00756DDA
        W32(c.esp + 0x18u, c.ebx);  // 00756DD6 mov [esp+0x18], ebx
    }
    c.edx = R32(0x922030u);  // 00756DDA mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00756DE0 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x18u;  // 00756DE6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00756DEA push ecx
    Push(c, c.eax);  // 00756DEB push eax
    CallAt(c, R32(0x922688u), 0x00756DF2);  // 00756DEC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00756DF2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756DF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x19u));  // 00756DF9 mov byte ptr [esp+0x34], 0x19
    CallAt(c, 0x0011D640, 0x00756E03);  // 00756DFE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756E03 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756E07 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756E10);  // 00756E0B call 0x0011D640
    Push(c, 0x81E794u);  // 00756E10 push 0x81E794
    c.ecx = c.esp + 0x1Cu;  // 00756E15 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00756E1E);  // 00756E19 call 0x0011EB50
    Push(c, 0x1u);  // 00756E1E push 0x01
    Push(c, c.ebx);  // 00756E20 push ebx
    Push(c, c.ebx);  // 00756E21 push ebx
    c.edx = c.esp + 0x24u;  // 00756E22 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00756E26 push 0xD786B4C
    Push(c, c.edx);  // 00756E2B push edx
    W8(c.esp + 0x48u, uint8_t(0x1Bu));  // 00756E2C mov byte ptr [esp+0x48], 0x1B
    CallAt(c, R32(0x9221C4u), 0x00756E37);  // 00756E31 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00756E37 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00756E3A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00756E3E mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756E40 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756E49);  // 00756E44 call 0x0011D640
    Push(c, c.esi);  // 00756E49 push esi
    CallAt(c, R32(0x922214u), 0x00756E50);  // 00756E4A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00756E50 add esp, 0x04
    if (c.eax != 0) {  // 00756E55 jz 0x00756E6E
        c.eax = 0xE2A210CFu;  // 00756E57 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00756E5C push eax
        Push(c, c.ecx);  // 00756E5D push ecx
        c.eax = c.esp;  // 00756E5E mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00756E60 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00756E64 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00756E6B);  // 00756E66 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00756E6B add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00756E6E mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00756E75 jz 0x00756E7C
        c.esi = c.eax + 0x4u;  // 00756E77 lea esi, [eax+0x04]
        goto loc_00756E7E;  // 00756E7A jmp 0x00756E7E
    }
    c.esi = 0u;  // 00756E7C xor esi, esi
loc_00756E7E:
    Push(c, 0x81FE5Cu);  // 00756E7E push 0x81FE5C
    c.ecx = c.esp + 0x1Cu;  // 00756E83 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00756E8C);  // 00756E87 call 0x0011EB50
    Push(c, c.eax);  // 00756E8C push eax
    Push(c, c.ecx);  // 00756E8D push ecx
    c.ecx = R32(c.esi);  // 00756E8E mov ecx, [esi]
    c.eax = c.esp;  // 00756E90 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00756E92 mov [esp+0x24], esp
    Push(c, 0x74A330u);  // 00756E96 push 0x74A330
    Push(c, c.ebx);  // 00756E9B push ebx
    Push(c, c.ebx);  // 00756E9C push ebx
    Push(c, c.ebx);  // 00756E9D push ebx
    Push(c, c.ebx);  // 00756E9E push ebx
    W8(c.esp + 0x50u, uint8_t(0x1Cu));  // 00756E9F mov byte ptr [esp+0x50], 0x1C
    W32(c.eax, c.ecx);  // 00756EA4 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00756EAB);  // 00756EA6 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00756EAB add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00756EAE lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756EB2 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756EBB);  // 00756EB6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756EBB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756EC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756EC9);  // 00756EC4 call 0x0011EB50
    Push(c, 0x81FE48u);  // 00756EC9 push 0x81FE48
    c.ecx = c.esp + 0x18u;  // 00756ECE lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x1Du));  // 00756ED2 mov byte ptr [esp+0x38], 0x1D
    CallAt(c, 0x0011EB50, 0x00756EDC);  // 00756ED7 call 0x0011EB50
    Push(c, c.ebx);  // 00756EDC push ebx
    Push(c, c.ebx);  // 00756EDD push ebx
    c.edx = c.esp + 0x18u;  // 00756EDE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756EE2 push edx
    c.eax = c.esp + 0x20u;  // 00756EE3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00756EE7 push eax
    W8(c.esp + 0x44u, uint8_t(0x1Eu));  // 00756EE8 mov byte ptr [esp+0x44], 0x1E
    CallAt(c, R32(0x9221CCu), 0x00756EF3);  // 00756EED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756EF3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756EF9 mov [esp+0x18], eax
    if (ua == ub) {  // 00756EFD jnz 0x00756F03
        W32(c.esp + 0x18u, c.ebx);  // 00756EFF mov [esp+0x18], ebx
    }
    c.edx = R32(0x922044u);  // 00756F03 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 00756F09 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00756F0D push ecx
    Push(c, c.edx);  // 00756F0E push edx
    CallAt(c, R32(0x922618u), 0x00756F15);  // 00756F0F call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00756F15 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756F18 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1Du));  // 00756F1C mov byte ptr [esp+0x34], 0x1D
    CallAt(c, 0x0011D640, 0x00756F26);  // 00756F21 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756F26 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756F2A mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756F33);  // 00756F2E call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756F33 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756F38 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756F41);  // 00756F3C call 0x0011EB50
    Push(c, 0x81FE34u);  // 00756F41 push 0x81FE34
    c.ecx = c.esp + 0x18u;  // 00756F46 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x1Fu));  // 00756F4A mov byte ptr [esp+0x38], 0x1F
    CallAt(c, 0x0011EB50, 0x00756F54);  // 00756F4F call 0x0011EB50
    Push(c, c.ebx);  // 00756F54 push ebx
    Push(c, c.ebx);  // 00756F55 push ebx
    c.eax = c.esp + 0x18u;  // 00756F56 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00756F5A push eax
    c.ecx = c.esp + 0x20u;  // 00756F5B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00756F5F push ecx
    W8(c.esp + 0x44u, uint8_t(0x20u));  // 00756F60 mov byte ptr [esp+0x44], 0x20
    CallAt(c, R32(0x9221CCu), 0x00756F6B);  // 00756F65 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756F6B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756F71 mov [esp+0x18], eax
    if (ua == ub) {  // 00756F75 jnz 0x00756F7B
        W32(c.esp + 0x18u, c.ebx);  // 00756F77 mov [esp+0x18], ebx
    }
    c.edx = R32(0x922030u);  // 00756F7B mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00756F81 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 00756F87 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00756F8B push ecx
    Push(c, c.eax);  // 00756F8C push eax
    CallAt(c, R32(0x922688u), 0x00756F93);  // 00756F8D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00756F93 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00756F96 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1Fu));  // 00756F9A mov byte ptr [esp+0x34], 0x1F
    CallAt(c, 0x0011D640, 0x00756FA4);  // 00756F9F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00756FA4 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00756FA8 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00756FB1);  // 00756FAC call 0x0011D640
    Push(c, 0x82DDA8u);  // 00756FB1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00756FB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00756FBF);  // 00756FBA call 0x0011EB50
    Push(c, 0x81FE20u);  // 00756FBF push 0x81FE20
    c.ecx = c.esp + 0x18u;  // 00756FC4 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x21u));  // 00756FC8 mov byte ptr [esp+0x38], 0x21
    CallAt(c, 0x0011EB50, 0x00756FD2);  // 00756FCD call 0x0011EB50
    Push(c, c.ebx);  // 00756FD2 push ebx
    Push(c, c.ebx);  // 00756FD3 push ebx
    c.edx = c.esp + 0x18u;  // 00756FD4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00756FD8 push edx
    c.eax = c.esp + 0x20u;  // 00756FD9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00756FDD push eax
    W8(c.esp + 0x44u, uint8_t(0x22u));  // 00756FDE mov byte ptr [esp+0x44], 0x22
    CallAt(c, R32(0x9221CCu), 0x00756FE9);  // 00756FE3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00756FE9 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00756FEF mov [esp+0x18], eax
    if (ua == ub) {  // 00756FF3 jnz 0x00756FF9
        W32(c.esp + 0x18u, c.ebx);  // 00756FF5 mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922030u);  // 00756FF9 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 00756FFF mov eax, [ecx+0x848]
    c.edx = c.esp + 0x18u;  // 00757005 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00757009 push edx
    Push(c, c.eax);  // 0075700A push eax
    CallAt(c, R32(0x922688u), 0x00757011);  // 0075700B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757011 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00757014 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x21u));  // 00757018 mov byte ptr [esp+0x34], 0x21
    CallAt(c, 0x0011D640, 0x00757022);  // 0075701D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00757022 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00757026 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0075702F);  // 0075702A call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0075702F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00757039);  // 00757034 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00757039 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075703E add esp, 0x04
    if (c.eax != c.ebx) {  // 00757043 jz 0x0075704A
        c.esi = c.eax + 0x4u;  // 00757045 lea esi, [eax+0x04]
        goto loc_0075704C;  // 00757048 jmp 0x0075704C
    }
    c.esi = 0u;  // 0075704A xor esi, esi
loc_0075704C:
    Push(c, c.ecx);  // 0075704C push ecx
    c.ecx = c.esp;  // 0075704D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075704F mov [esp+0x20], esp
    Push(c, 0x81FE10u);  // 00757053 push 0x81FE10
    CallAt(c, 0x0011EB50, 0x0075705D);  // 00757058 call 0x0011EB50
    Push(c, c.ecx);  // 0075705D push ecx
    W32(c.esp + 0x20u, c.esp);  // 0075705E mov [esp+0x20], esp
    c.eax = c.esp;  // 00757062 mov eax, esp
    Push(c, c.ecx);  // 00757064 push ecx
    c.ecx = c.esp;  // 00757065 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00757067 mov [esp+0x24], esp
    Push(c, 0x81FC48u);  // 0075706B push 0x81FC48
    W8(c.esp + 0x44u, uint8_t(0x23u));  // 00757070 mov byte ptr [esp+0x44], 0x23
    W32(c.eax, 0x2u);  // 00757075 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00757080);  // 0075707B call 0x0011EB50
    Push(c, c.ecx);  // 00757080 push ecx
    c.ecx = R32(c.esi);  // 00757081 mov ecx, [esi]
    c.eax = c.esp;  // 00757083 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00757085 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00757089 mov [eax], ecx
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0075708B mov byte ptr [esp+0x44], bl
    CallAt(c, 0x007498F0, 0x00757094);  // 0075708F call 0x007498F0
    c.edx = R32(0x922030u);  // 00757094 mov edx, [0x00922030]
    W8(c.edx + 0x894u, uint8_t(0x1u));  // 0075709A mov byte ptr [edx+0x894], 0x01
    c.eax = R32(0x922030u);  // 007570A1 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 007570A6 add esp, 0x10
    if (c.eax != c.ebx) {  // 007570AB jz 0x007570B2
        c.eax = c.eax + 0x4u;  // 007570AD add eax, 0x04
        goto loc_007570B4;  // 007570B0 jmp 0x007570B4
    }
    c.eax = 0u;  // 007570B2 xor eax, eax
loc_007570B4:
    c.eax = R32(c.eax);  // 007570B4 mov eax, [eax]
    Push(c, 0x781389C6u);  // 007570B6 push 0x781389C6
    Push(c, c.eax);  // 007570BB push eax
    CallAt(c, R32(0x9221A4u), 0x007570C2);  // 007570BC call [0x009221A4]
    c.eax = R32(0x922030u);  // 007570C2 mov eax, [0x00922030]
    c.ecx = R32(0x922044u);  // 007570C7 mov ecx, [0x00922044]
    c.eax = R32(c.eax + 0x908u);  // 007570CD mov eax, [eax+0x908]
    Push(c, c.ecx);  // 007570D3 push ecx
    Push(c, c.eax);  // 007570D4 push eax
    CallAt(c, R32(0x92268Cu), 0x007570DB);  // 007570D5 call [0x0092268C]
    c.edx = R32(0x922030u);  // 007570DB mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 007570E1 mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x848u);  // 007570E7 mov eax, [edx+0x848]
    Push(c, c.ecx);  // 007570ED push ecx
    Push(c, c.eax);  // 007570EE push eax
    CallAt(c, R32(0x92268Cu), 0x007570F5);  // 007570EF call [0x0092268C]
    c.esp = c.esp + 0x18u;  // 007570F5 add esp, 0x18
    Push(c, 0x82DDA8u);  // 007570F8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007570FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00757106);  // 00757101 call 0x0011EB50
    Push(c, 0x81FDFCu);  // 00757106 push 0x81FDFC
    c.ecx = c.esp + 0x18u;  // 0075710B lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x24u));  // 0075710F mov byte ptr [esp+0x38], 0x24
    CallAt(c, 0x0011EB50, 0x00757119);  // 00757114 call 0x0011EB50
    Push(c, c.ebx);  // 00757119 push ebx
    Push(c, c.ebx);  // 0075711A push ebx
    c.edx = c.esp + 0x18u;  // 0075711B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075711F push edx
    c.eax = c.esp + 0x20u;  // 00757120 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00757124 push eax
    W8(c.esp + 0x44u, uint8_t(0x25u));  // 00757125 mov byte ptr [esp+0x44], 0x25
    CallAt(c, R32(0x9221CCu), 0x00757130);  // 0075712A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757130 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00757136 mov [esp+0x18], eax
    if (ua == ub) {  // 0075713A jnz 0x00757140
        W32(c.esp + 0x18u, c.ebx);  // 0075713C mov [esp+0x18], ebx
    }
    c.edx = R32(0x922044u);  // 00757140 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 00757146 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0075714A push ecx
    Push(c, c.edx);  // 0075714B push edx
    CallAt(c, R32(0x922618u), 0x00757152);  // 0075714C call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757152 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00757155 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x24u));  // 00757159 mov byte ptr [esp+0x34], 0x24
    CallAt(c, 0x0011D640, 0x00757163);  // 0075715E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00757163 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00757167 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00757170);  // 0075716B call 0x0011D640
    Push(c, 0x81E780u);  // 00757170 push 0x81E780
    c.ecx = c.esp + 0x1Cu;  // 00757175 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075717E);  // 00757179 call 0x0011EB50
    Push(c, 0x1u);  // 0075717E push 0x01
    Push(c, c.ebx);  // 00757180 push ebx
    Push(c, c.ebx);  // 00757181 push ebx
    c.eax = c.esp + 0x24u;  // 00757182 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00757186 push 0xD786B4C
    Push(c, c.eax);  // 0075718B push eax
    W8(c.esp + 0x48u, uint8_t(0x26u));  // 0075718C mov byte ptr [esp+0x48], 0x26
    CallAt(c, R32(0x9221C4u), 0x00757197);  // 00757191 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757197 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075719A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0075719E mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 007571A0 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x007571A9);  // 007571A4 call 0x0011D640
    Push(c, c.esi);  // 007571A9 push esi
    CallAt(c, R32(0x922214u), 0x007571B0);  // 007571AA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007571B0 add esp, 0x04
    if (c.eax != 0) {  // 007571B5 jz 0x007571CE
        c.eax = 0xE2A210CFu;  // 007571B7 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007571BC push eax
        Push(c, c.ecx);  // 007571BD push ecx
        c.eax = c.esp;  // 007571BE mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 007571C0 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 007571C4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x007571CB);  // 007571C6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 007571CB add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 007571CE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007571D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007571DC);  // 007571D7 call 0x0011EB50
    Push(c, 0x81FD18u);  // 007571DC push 0x81FD18
    c.ecx = c.esp + 0x18u;  // 007571E1 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x27u));  // 007571E5 mov byte ptr [esp+0x38], 0x27
    CallAt(c, 0x0011EB50, 0x007571EF);  // 007571EA call 0x0011EB50
    Push(c, c.ebx);  // 007571EF push ebx
    Push(c, c.ebx);  // 007571F0 push ebx
    c.ecx = c.esp + 0x18u;  // 007571F1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007571F5 push ecx
    c.edx = c.esp + 0x20u;  // 007571F6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 007571FA push edx
    W8(c.esp + 0x44u, uint8_t(0x28u));  // 007571FB mov byte ptr [esp+0x44], 0x28
    CallAt(c, R32(0x9221CCu), 0x00757206);  // 00757200 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757206 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0075720C mov [esp+0x18], eax
    if (ua == ub) {  // 00757210 jnz 0x00757216
        W32(c.esp + 0x18u, c.ebx);  // 00757212 mov [esp+0x18], ebx
    }
    c.ecx = R32(0x922044u);  // 00757216 mov ecx, [0x00922044]
    c.eax = c.esp + 0x18u;  // 0075721C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00757220 push eax
    Push(c, c.ecx);  // 00757221 push ecx
    CallAt(c, R32(0x922618u), 0x00757228);  // 00757222 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757228 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075722B lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x27u));  // 0075722F mov byte ptr [esp+0x34], 0x27
    CallAt(c, 0x0011D640, 0x00757239);  // 00757234 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00757239 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0075723D mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00757246);  // 00757241 call 0x0011D640
    c.eax = R32(0x922030u);  // 00757246 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075724D jz 0x00757254
        c.eax = c.eax + 0x4u;  // 0075724F add eax, 0x04
        goto loc_00757256;  // 00757252 jmp 0x00757256
    }
    c.eax = 0u;  // 00757254 xor eax, eax
loc_00757256:
    c.esi = R32(c.eax);  // 00757256 mov esi, [eax]
    Push(c, 0xCu);  // 00757258 push 0x0C
    CallAt(c, R32(0x922928u), 0x00757260);  // 0075725A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00757260 add esp, 0x04
    if (c.eax != c.ebx) {  // 00757265 jz 0x00757279
        W32(c.eax, 0x7F5BA0u);  // 00757267 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73F630u);  // 0075726D mov dword ptr [eax+0x04], 0x73F630
        W32(c.eax + 0x8u, c.esi);  // 00757274 mov [eax+0x08], esi
        goto loc_0075727B;  // 00757277 jmp 0x0075727B
    }
    c.eax = 0u;  // 00757279 xor eax, eax
loc_0075727B:
    Push(c, c.ebx);  // 0075727B push ebx
    Push(c, c.eax);  // 0075727C push eax
    Push(c, c.esi);  // 0075727D push esi
    Push(c, c.ebx);  // 0075727E push ebx
    Push(c, c.ebx);  // 0075727F push ebx
    Push(c, c.ebx);  // 00757280 push ebx
    CallAt(c, R32(0x92216Cu), 0x00757287);  // 00757281 call [0x0092216C]
    c.eax = R32(0x922030u);  // 00757287 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075728C add esp, 0x18
    if (c.eax != c.ebx) {  // 00757291 jz 0x00757298
        c.esi = c.eax + 0x4u;  // 00757293 lea esi, [eax+0x04]
        goto loc_0075729A;  // 00757296 jmp 0x0075729A
    }
    c.esi = 0u;  // 00757298 xor esi, esi
loc_0075729A:
    Push(c, c.ecx);  // 0075729A push ecx
    c.ecx = c.esp;  // 0075729B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075729D mov [esp+0x20], esp
    Push(c, 0x81FDECu);  // 007572A1 push 0x81FDEC
    CallAt(c, 0x0011EB50, 0x007572AB);  // 007572A6 call 0x0011EB50
    Push(c, c.ecx);  // 007572AB push ecx
    W32(c.esp + 0x20u, c.esp);  // 007572AC mov [esp+0x20], esp
    c.eax = c.esp;  // 007572B0 mov eax, esp
    Push(c, c.ecx);  // 007572B2 push ecx
    c.ecx = c.esp;  // 007572B3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007572B5 mov [esp+0x24], esp
    Push(c, 0x81FC34u);  // 007572B9 push 0x81FC34
    W8(c.esp + 0x44u, uint8_t(0x29u));  // 007572BE mov byte ptr [esp+0x44], 0x29
    W32(c.eax, 0x1u);  // 007572C3 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007572CE);  // 007572C9 call 0x0011EB50
    c.edx = R32(c.esi);  // 007572CE mov edx, [esi]
    Push(c, c.ecx);  // 007572D0 push ecx
    c.eax = c.esp;  // 007572D1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007572D3 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 007572D7 mov [eax], edx
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 007572D9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x007498F0, 0x007572E2);  // 007572DD call 0x007498F0
    c.esp = c.esp + 0x10u;  // 007572E2 add esp, 0x10
    Push(c, 0x81FDDCu);  // 007572E5 push 0x81FDDC
    c.ecx = c.esp + 0x1Cu;  // 007572EA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007572F3);  // 007572EE call 0x0011EB50
    Push(c, 0x1u);  // 007572F3 push 0x01
    Push(c, c.ebx);  // 007572F5 push ebx
    Push(c, c.ebx);  // 007572F6 push ebx
    c.eax = c.esp + 0x24u;  // 007572F7 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007572FB push 0xD786B4C
    Push(c, c.eax);  // 00757300 push eax
    W8(c.esp + 0x48u, uint8_t(0x2Au));  // 00757301 mov byte ptr [esp+0x48], 0x2A
    CallAt(c, R32(0x9221C4u), 0x0075730C);  // 00757306 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075730C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075730F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00757313 mov esi, eax
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00757315 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0075731E);  // 00757319 call 0x0011D640
    Push(c, c.esi);  // 0075731E push esi
    CallAt(c, R32(0x922214u), 0x00757325);  // 0075731F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757325 add esp, 0x04
    ua = c.eax;
    c.eax = R32(0x922030u);  // 0075732A mov eax, [0x00922030]
    if (ua == 0) goto loc_0075735F;  // 0075732F jz 0x0075735F
    if (c.eax != c.ebx) {  // 00757333 jz 0x0075733A
        c.eax = c.eax + 0x4u;  // 00757335 add eax, 0x04
        goto loc_0075733C;  // 00757338 jmp 0x0075733C
    }
    c.eax = 0u;  // 0075733A xor eax, eax
loc_0075733C:
    c.esi = R32(c.eax);  // 0075733C mov esi, [eax]
    Push(c, 0xCu);  // 0075733E push 0x0C
    CallAt(c, R32(0x922928u), 0x00757346);  // 00757340 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00757346 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0075738D;  // 0075734B jz 0x0075738D
    W32(c.eax, 0x7F5BA0u);  // 0075734D mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x754B70u);  // 00757353 mov dword ptr [eax+0x04], 0x754B70
    W32(c.eax + 0x8u, c.esi);  // 0075735A mov [eax+0x08], esi
    goto loc_0075738F;  // 0075735D jmp 0x0075738F
loc_0075735F:
    if (c.eax != c.ebx) {  // 00757361 jz 0x00757368
        c.eax = c.eax + 0x4u;  // 00757363 add eax, 0x04
        goto loc_0075736A;  // 00757366 jmp 0x0075736A
    }
    c.eax = 0u;  // 00757368 xor eax, eax
loc_0075736A:
    c.esi = R32(c.eax);  // 0075736A mov esi, [eax]
    Push(c, 0xCu);  // 0075736C push 0x0C
    CallAt(c, R32(0x922928u), 0x00757374);  // 0075736E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00757374 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0075738D;  // 00757379 jz 0x0075738D
    W32(c.eax, 0x7F5BA0u);  // 0075737B mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x755AE0u);  // 00757381 mov dword ptr [eax+0x04], 0x755AE0
    W32(c.eax + 0x8u, c.esi);  // 00757388 mov [eax+0x08], esi
    goto loc_0075738F;  // 0075738B jmp 0x0075738F
loc_0075738D:
    c.eax = 0u;  // 0075738D xor eax, eax
loc_0075738F:
    Push(c, c.ebx);  // 0075738F push ebx
    Push(c, c.eax);  // 00757390 push eax
    Push(c, c.esi);  // 00757391 push esi
    Push(c, c.ebx);  // 00757392 push ebx
    Push(c, c.ebx);  // 00757393 push ebx
    Push(c, c.ebx);  // 00757394 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075739B);  // 00757395 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 0075739B mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0075739F add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 007573A4 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 007573AC jz 0x007573B7
        Push(c, c.eax);  // 007573AE push eax
        CallAt(c, 0x002F5E10, 0x007573B4);  // 007573AF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007573B4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 007573B7 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 007573BB pop edi
    c.esi = Pop(c);  // 007573BC pop esi
    c.ebp = Pop(c);  // 007573BD pop ebp
    W32(c.fs_base, c.ecx);  // 007573BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007573C5 pop ebx
    c.esp = c.esp + 0x28u;  // 007573C6 add esp, 0x28
    return Ret(c);  // 007573C9 ret
}

// BroLvl_eilendorf_SetupFv1 (007573D0): calls the script interface's GScr_GetEntArray ("spawn_fv1_guys"), Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray ("intersection_germans"), BroLvl_eiledorf_DamageAliveInArray ("trench1_germans"), BroLvl_eiledorf_DamageAliveInArray ("bunker1_germans"), BroLvl_eiledorf_DamageAliveInArray ("bunker1_mg"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("setup_fv1"), Scr_WaitTill, BroLvl_eiledorf_WaitLoop_7498F0 ("trench3_clear", "fv1_bunker_germans"), the script interface's GScr_GetNode ("targetname", "pgm197"), the script interface's GScr_SetGoalNode, Scr_StartThread_ent_str_str_PROLOGUE ("leaving_fv1_bunker", "leaving_fv1_bunker"), ScrWait_NotifyName ("leaving_fv1_bunker"), Scr_StartThread_ent_str_PROLOGUE ("nb_walk3"), Scr_GetEntArray ("fv_bunker_chargers"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_spawned"), the script interface's GScr_GetNode ("targetname", "fv1_exit_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("post_fv1_branch"), Scr_WaitTill, Scr_GetEntArray ("fv2_mg_gunner"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize ("fv2_outside_germans"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, the script interface's GScr_GetNode ("targetname", "pgm481"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "post_fv1_chain1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("leaving_fv2"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "post_fv2_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("approaching_fv3"), Scr_WaitTill, BroScr_KillSpawners, the script interface's GScr_GetNode ("targetname", "kelly_fv3_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_fv3_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "fv3_chain"), the script interface's GScr_SetGoalNode, Scr_GetEntArray ("fv3_bunker_mg_guys"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, DynArray_Resize ("fv3_outside_germans"), the script interface's ScrEnt_SetGroupname, the script interface's GScr_GetEntArray ("close_to_fv3"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "kelly_fv3_moveup_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_fv3_moveup_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "fv3_moveup_chain"), the script interface's GScr_SetGoalNode, Scr_Free; sets to 1 the bytes +0x4C, +0x960, +0x897, +0x962, +0x998 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_Flakvierling1Bomb, BroLvl_eilendorf_Flakvierling2, BroLvl_eilendorf_Flakvierling3Bomb, BroLvl_eilendorf_RightBranch; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetupFv1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007573D0 push 0xFFFFFFFF
    Push(c, 0x3672A6u);  // 007573D2 push 0x3672A6
    c.eax = R32(c.fs_base);  // 007573D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007573DD push eax
    W32(c.fs_base, c.esp);  // 007573DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007573E5 sub esp, 0x20
    Push(c, c.ebx);  // 007573E8 push ebx
    Push(c, c.ebp);  // 007573E9 push ebp
    c.ebp = 0u;  // 007573EA xor ebp, ebp
    Push(c, c.esi);  // 007573EC push esi
    Push(c, c.edi);  // 007573ED push edi
    W32(c.esp + 0x24u, c.ebp);  // 007573EE mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 007573F2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 007573F6 mov [esp+0x2C], ebp
    Push(c, 0x81E750u);  // 007573FA push 0x81E750
    c.ecx = c.esp + 0x14u;  // 007573FF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00757403 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x0075740C);  // 00757407 call 0x0011EB50
    Push(c, 0x1u);  // 0075740C push 0x01
    Push(c, c.ebp);  // 0075740E push ebp
    Push(c, c.ebp);  // 0075740F push ebp
    c.eax = c.esp + 0x1Cu;  // 00757410 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00757414 push 0xD786B4C
    Push(c, c.eax);  // 00757419 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0075741A mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00757425);  // 0075741F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757425 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00757428 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0075742C mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0075742E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757438);  // 00757433 call 0x0011D640
    Push(c, c.esi);  // 00757438 push esi
    CallAt(c, R32(0x922214u), 0x0075743F);  // 00757439 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075743F add esp, 0x04
    if (c.eax != 0) {  // 00757444 jz 0x0075745D
        c.eax = 0xE2A210CFu;  // 00757446 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075744B push eax
        Push(c, c.ecx);  // 0075744C push ecx
        c.eax = c.esp;  // 0075744D mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0075744F mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00757453 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0075745A);  // 00757455 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075745A add esp, 0x08
    }
    Push(c, c.ecx);  // 0075745D push ecx
    c.ecx = c.esp;  // 0075745E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00757460 mov [esp+0x20], esp
    Push(c, 0x81F100u);  // 00757464 push 0x81F100
    CallAt(c, 0x0011EB50, 0x0075746E);  // 00757469 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00757473);  // 0075746E call 0x00749AE0
    c.ecx = c.esp;  // 00757473 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00757475 mov [esp+0x20], esp
    Push(c, 0x81EF58u);  // 00757479 push 0x81EF58
    CallAt(c, 0x0011EB50, 0x00757483);  // 0075747E call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x00757488);  // 00757483 call 0x00749AE0
    c.ecx = c.esp;  // 00757488 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075748A mov [esp+0x20], esp
    Push(c, 0x81F03Cu);  // 0075748E push 0x81F03C
    CallAt(c, 0x0011EB50, 0x00757498);  // 00757493 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075749D);  // 00757498 call 0x00749AE0
    c.ecx = c.esp;  // 0075749D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075749F mov [esp+0x20], esp
    Push(c, 0x81F058u);  // 007574A3 push 0x81F058
    CallAt(c, 0x0011EB50, 0x007574AD);  // 007574A8 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x007574B2);  // 007574AD call 0x00749AE0
    c.eax = R32(0x922030u);  // 007574B2 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007574B7 add esp, 0x04
    if (c.eax != c.ebp) {  // 007574BC jz 0x007574C3
        c.eax = c.eax + 0x4u;  // 007574BE add eax, 0x04
        goto loc_007574C5;  // 007574C1 jmp 0x007574C5
    }
    c.eax = 0u;  // 007574C3 xor eax, eax
loc_007574C5:
    c.esi = R32(c.eax);  // 007574C5 mov esi, [eax]
    Push(c, 0xCu);  // 007574C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x007574CF);  // 007574C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007574CF add esp, 0x04
    if (c.eax != c.ebp) {  // 007574D4 jz 0x007574E8
        W32(c.eax, 0x7F5BA0u);  // 007574D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x747B00u);  // 007574DC mov dword ptr [eax+0x04], 0x747B00
        W32(c.eax + 0x8u, c.esi);  // 007574E3 mov [eax+0x08], esi
        goto loc_007574EA;  // 007574E6 jmp 0x007574EA
    }
    c.eax = 0u;  // 007574E8 xor eax, eax
loc_007574EA:
    Push(c, c.ebp);  // 007574EA push ebp
    Push(c, c.eax);  // 007574EB push eax
    Push(c, c.esi);  // 007574EC push esi
    Push(c, c.ebp);  // 007574ED push ebp
    Push(c, c.ebp);  // 007574EE push ebp
    Push(c, c.ebp);  // 007574EF push ebp
    CallAt(c, R32(0x92216Cu), 0x007574F6);  // 007574F0 call [0x0092216C]
    c.eax = R32(0x922030u);  // 007574F6 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007574FB add esp, 0x18
    if (c.eax != c.ebp) {  // 00757500 jz 0x00757507
        c.eax = c.eax + 0x4u;  // 00757502 add eax, 0x04
        goto loc_00757509;  // 00757505 jmp 0x00757509
    }
    c.eax = 0u;  // 00757507 xor eax, eax
loc_00757509:
    c.esi = R32(c.eax);  // 00757509 mov esi, [eax]
    Push(c, 0xCu);  // 0075750B push 0x0C
    CallAt(c, R32(0x922928u), 0x00757513);  // 0075750D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00757513 add esp, 0x04
    if (c.eax != c.ebp) {  // 00757518 jz 0x0075752C
        W32(c.eax, 0x7F5BA0u);  // 0075751A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74C050u);  // 00757520 mov dword ptr [eax+0x04], 0x74C050
        W32(c.eax + 0x8u, c.esi);  // 00757527 mov [eax+0x08], esi
        goto loc_0075752E;  // 0075752A jmp 0x0075752E
    }
    c.eax = 0u;  // 0075752C xor eax, eax
loc_0075752E:
    Push(c, c.ebp);  // 0075752E push ebp
    Push(c, c.eax);  // 0075752F push eax
    Push(c, c.esi);  // 00757530 push esi
    Push(c, c.ebp);  // 00757531 push ebp
    Push(c, c.ebp);  // 00757532 push ebp
    Push(c, c.ebp);  // 00757533 push ebp
    CallAt(c, R32(0x92216Cu), 0x0075753A);  // 00757534 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075753A mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075753F add esp, 0x18
    if (c.eax != c.ebp) {  // 00757544 jz 0x0075754B
        c.eax = c.eax + 0x4u;  // 00757546 add eax, 0x04
        goto loc_0075754D;  // 00757549 jmp 0x0075754D
    }
    c.eax = 0u;  // 0075754B xor eax, eax
loc_0075754D:
    c.esi = R32(c.eax);  // 0075754D mov esi, [eax]
    Push(c, 0xCu);  // 0075754F push 0x0C
    CallAt(c, R32(0x922928u), 0x00757557);  // 00757551 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00757557 add esp, 0x04
    if (c.eax != c.ebp) {  // 0075755C jz 0x00757570
        W32(c.eax, 0x7F5BA0u);  // 0075755E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74C4C0u);  // 00757564 mov dword ptr [eax+0x04], 0x74C4C0
        W32(c.eax + 0x8u, c.esi);  // 0075756B mov [eax+0x08], esi
        goto loc_00757572;  // 0075756E jmp 0x00757572
    }
    c.eax = 0u;  // 00757570 xor eax, eax
loc_00757572:
    Push(c, c.ebp);  // 00757572 push ebp
    Push(c, c.eax);  // 00757573 push eax
    Push(c, c.esi);  // 00757574 push esi
    Push(c, c.ebp);  // 00757575 push ebp
    Push(c, c.ebp);  // 00757576 push ebp
    Push(c, c.ebp);  // 00757577 push ebp
    CallAt(c, R32(0x92216Cu), 0x0075757E);  // 00757578 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075757E mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00757583 add esp, 0x18
    if (c.eax != c.ebp) {  // 00757588 jz 0x0075758F
        c.eax = c.eax + 0x4u;  // 0075758A add eax, 0x04
        goto loc_00757591;  // 0075758D jmp 0x00757591
    }
    c.eax = 0u;  // 0075758F xor eax, eax
loc_00757591:
    c.esi = R32(c.eax);  // 00757591 mov esi, [eax]
    Push(c, 0xCu);  // 00757593 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075759B);  // 00757595 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075759B add esp, 0x04
    if (c.eax != c.ebp) {  // 007575A0 jz 0x007575B4
        W32(c.eax, 0x7F5BA0u);  // 007575A2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x756500u);  // 007575A8 mov dword ptr [eax+0x04], 0x756500
        W32(c.eax + 0x8u, c.esi);  // 007575AF mov [eax+0x08], esi
        goto loc_007575B6;  // 007575B2 jmp 0x007575B6
    }
    c.eax = 0u;  // 007575B4 xor eax, eax
loc_007575B6:
    Push(c, c.ebp);  // 007575B6 push ebp
    Push(c, c.eax);  // 007575B7 push eax
    Push(c, c.esi);  // 007575B8 push esi
    Push(c, c.ebp);  // 007575B9 push ebp
    Push(c, c.ebp);  // 007575BA push ebp
    Push(c, c.ebp);  // 007575BB push ebp
    CallAt(c, R32(0x92216Cu), 0x007575C2);  // 007575BC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007575C2 add esp, 0x18
    Push(c, 0x81E774u);  // 007575C5 push 0x81E774
    c.ecx = c.esp + 0x14u;  // 007575CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007575D3);  // 007575CE call 0x0011EB50
    Push(c, 0x1u);  // 007575D3 push 0x01
    Push(c, c.ebp);  // 007575D5 push ebp
    Push(c, c.ebp);  // 007575D6 push ebp
    c.ecx = c.esp + 0x1Cu;  // 007575D7 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007575DB push 0xD786B4C
    Push(c, c.ecx);  // 007575E0 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 007575E1 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x007575EC);  // 007575E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007575EC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007575EF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007575F3 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007575F5 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x007575FF);  // 007575FA call 0x0011D640
    Push(c, c.esi);  // 007575FF push esi
    CallAt(c, R32(0x922214u), 0x00757606);  // 00757600 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757606 add esp, 0x04
    if (c.eax != 0) {  // 0075760B jz 0x00757624
        c.eax = 0xE2A210CFu;  // 0075760D mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757612 push eax
        Push(c, c.ecx);  // 00757613 push ecx
        c.eax = c.esp;  // 00757614 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00757616 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 0075761A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757621);  // 0075761C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757621 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 00757624 mov edx, [0x00922030]
    W8(c.edx + 0x960u, uint8_t(0x1u));  // 0075762A mov byte ptr [edx+0x960], 0x01
    c.eax = R32(0x922030u);  // 00757631 mov eax, [0x00922030]
    W8(c.eax + 0x897u, uint8_t(0x1u));  // 00757636 mov byte ptr [eax+0x897], 0x01
    c.esi = R32(0x922030u);  // 0075763D mov esi, [0x00922030]
    if (c.esi != c.ebp) {  // 00757645 jz 0x0075764C
        c.esi = c.esi + 0x4u;  // 00757647 add esi, 0x04
        goto loc_0075764E;  // 0075764A jmp 0x0075764E
    }
    c.esi = 0u;  // 0075764C xor esi, esi
loc_0075764E:
    Push(c, c.ecx);  // 0075764E push ecx
    c.ecx = c.esp;  // 0075764F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00757651 mov [esp+0x20], esp
    Push(c, 0x820084u);  // 00757655 push 0x820084
    CallAt(c, 0x0011EB50, 0x0075765F);  // 0075765A call 0x0011EB50
    Push(c, c.ecx);  // 0075765F push ecx
    W32(c.esp + 0x20u, c.esp);  // 00757660 mov [esp+0x20], esp
    c.eax = c.esp;  // 00757664 mov eax, esp
    Push(c, c.ecx);  // 00757666 push ecx
    c.ecx = c.esp;  // 00757667 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00757669 mov [esp+0x24], esp
    Push(c, 0x820070u);  // 0075766D push 0x820070
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00757672 mov byte ptr [esp+0x48], 0x03
    W32(c.eax, 0x4u);  // 00757677 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x00757682);  // 0075767D call 0x0011EB50
    Push(c, c.ecx);  // 00757682 push ecx
    c.ecx = R32(c.esi);  // 00757683 mov ecx, [esi]
    c.eax = c.esp;  // 00757685 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00757687 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0075768B mov [eax], ecx
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0075768D mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x007498F0, 0x00757697);  // 00757692 call 0x007498F0
    c.esp = c.esp + 0x10u;  // 00757697 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0075769A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0075769F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007576A8);  // 007576A3 call 0x0011EB50
    Push(c, 0x820068u);  // 007576A8 push 0x820068
    c.ecx = c.esp + 0x18u;  // 007576AD lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 007576B1 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x007576BB);  // 007576B6 call 0x0011EB50
    Push(c, c.ebp);  // 007576BB push ebp
    Push(c, c.ebp);  // 007576BC push ebp
    c.edx = c.esp + 0x20u;  // 007576BD lea edx, [esp+0x20]
    Push(c, c.edx);  // 007576C1 push edx
    c.eax = c.esp + 0x20u;  // 007576C2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007576C6 push eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 007576C7 mov byte ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221CCu), 0x007576D2);  // 007576CC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007576D2 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 007576D8 mov [esp+0x10], eax
    if (ua == ub) {  // 007576DC jnz 0x007576E2
        W32(c.esp + 0x10u, c.ebp);  // 007576DE mov [esp+0x10], ebp
    }
    c.edx = R32(0x922044u);  // 007576E2 mov edx, [0x00922044]
    c.ecx = c.esp + 0x10u;  // 007576E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007576EC push ecx
    Push(c, c.edx);  // 007576ED push edx
    CallAt(c, R32(0x922618u), 0x007576F4);  // 007576EE call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007576F4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007576F7 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 007576FB mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x00757705);  // 00757700 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00757705 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757709 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757713);  // 0075770E call 0x0011D640
    c.edi = R32(0x922030u);  // 00757713 mov edi, [0x00922030]
    if (c.edi != c.ebp) {  // 0075771B jz 0x00757722
        c.edi = c.edi + 0x4u;  // 0075771D add edi, 0x04
        goto loc_00757724;  // 00757720 jmp 0x00757724
    }
    c.edi = 0u;  // 00757722 xor edi, edi
loc_00757724:
    Push(c, 0x81E760u);  // 00757724 push 0x81E760
    c.ecx = c.esp + 0x1Cu;  // 00757729 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00757732);  // 0075772D call 0x0011EB50
    c.esi = c.eax;  // 00757732 mov esi, eax
    SetLow8(c.ebx, 0x6u);  // 00757734 mov bl, 0x06
    Push(c, 0x81E760u);  // 00757736 push 0x81E760
    c.ecx = c.esp + 0x20u;  // 0075773B lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0075773F mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757748);  // 00757743 call 0x0011EB50
    Push(c, c.esi);  // 00757748 push esi
    Push(c, c.eax);  // 00757749 push eax
    Push(c, c.ecx);  // 0075774A push ecx
    c.ecx = R32(c.edi);  // 0075774B mov ecx, [edi]
    c.eax = c.esp;  // 0075774D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0075774F mov [esp+0x20], esp
    Push(c, 0x745390u);  // 00757753 push 0x745390
    Push(c, c.ebp);  // 00757758 push ebp
    Push(c, c.ebp);  // 00757759 push ebp
    Push(c, c.ebp);  // 0075775A push ebp
    Push(c, c.ebp);  // 0075775B push ebp
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0075775C mov byte ptr [esp+0x58], 0x07
    W32(c.eax, c.ecx);  // 00757761 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x00757768);  // 00757763 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 00757768 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 0075776B lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0075776F mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757778);  // 00757773 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00757778 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0075777C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757786);  // 00757781 call 0x0011D640
    c.eax = R32(0x922030u);  // 00757786 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0075778D jz 0x00757794
        c.ecx = c.eax + 0x4u;  // 0075778F lea ecx, [eax+0x04]
        goto loc_00757796;  // 00757792 jmp 0x00757796
    }
    c.ecx = 0u;  // 00757794 xor ecx, ecx
loc_00757796:
    c.edx = R32(c.ecx);  // 00757796 mov edx, [ecx]
    Push(c, 0x81E760u);  // 00757798 push 0x81E760
    Push(c, c.ecx);  // 0075779D push ecx
    c.eax = c.esp;  // 0075779E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007577A0 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 007577A4 mov [eax], edx
    CallAt(c, 0x0011E750, 0x007577AB);  // 007577A6 call 0x0011E750
    c.eax = R32(0x922030u);  // 007577AB mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 007577B0 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.eax + 0x99Cu, c.xmm[0].u[0]);  // 007577B8 movss [eax+0x99C], xmm0
    c.ecx = R32(0x922030u);  // 007577C0 mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 007577C6 movss xmm0, dword ptr [0x0083EB98]
    W32(c.ecx + 0x888u, c.xmm[0].u[0]);  // 007577CE movss [ecx+0x888], xmm0
    c.edx = R32(0x922030u);  // 007577D6 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 007577DC movss xmm0, dword ptr [0x008137B0]
    W32(c.edx + 0x97Cu, c.xmm[0].u[0]);  // 007577E4 movss [edx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 007577EC mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 007577F1 add esp, 0x08
    if (c.eax != c.ebp) {  // 007577F6 jz 0x007577FD
        c.esi = c.eax + 0x4u;  // 007577F8 lea esi, [eax+0x04]
        goto loc_007577FF;  // 007577FB jmp 0x007577FF
    }
    c.esi = 0u;  // 007577FD xor esi, esi
loc_007577FF:
    Push(c, 0x81FD04u);  // 007577FF push 0x81FD04
    c.ecx = c.esp + 0x20u;  // 00757804 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0075780D);  // 00757808 call 0x0011EB50
    Push(c, c.eax);  // 0075780D push eax
    Push(c, c.ecx);  // 0075780E push ecx
    c.ecx = R32(c.esi);  // 0075780F mov ecx, [esi]
    c.eax = c.esp;  // 00757811 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00757813 mov [esp+0x20], esp
    Push(c, 0x74A330u);  // 00757817 push 0x74A330
    Push(c, c.ebp);  // 0075781C push ebp
    Push(c, c.ebp);  // 0075781D push ebp
    Push(c, c.ebp);  // 0075781E push ebp
    Push(c, c.ebp);  // 0075781F push ebp
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 00757820 mov byte ptr [esp+0x54], 0x08
    W32(c.eax, c.ecx);  // 00757825 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0075782C);  // 00757827 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0075782C add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 0075782F lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757833 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075783D);  // 00757838 call 0x0011D640
    Push(c, 0x81FF04u);  // 0075783D push 0x81FF04
    c.ecx = c.esp + 0x1Cu;  // 00757842 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075784B);  // 00757846 call 0x0011EB50
    Push(c, c.ebp);  // 0075784B push ebp
    c.edx = c.esp + 0x28u;  // 0075784C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00757850 push edx
    c.eax = 0xD786B4Cu;  // 00757851 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00757856 push eax
    c.eax = c.esp + 0x24u;  // 00757857 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0075785B push eax
    W8(c.esp + 0x48u, uint8_t(0x9u));  // 0075785C mov byte ptr [esp+0x48], 0x09
    CallAt(c, 0x0011F5D0, 0x00757866);  // 00757861 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00757866 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00757869 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0075786D mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757877);  // 00757872 call 0x0011D640
    if (R32(c.esp + 0x28u) == c.ebp) goto loc_00757975;  // 0075787B jz 0x00757975
    c.ecx = R32(c.esp + 0x2Cu);  // 00757881 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00757885 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00757889 setnle al
    if (c.eax == 0) goto loc_00757975;  // 0075788E jz 0x00757975
    c.edi = 0u;  // 00757894 xor edi, edi
    c.esi = 0x1u;  // 00757896 mov esi, 0x01
    goto loc_007578A0;  // 0075789B jmp 0x007578A0
loc_007578A0:
    c.ebx = c.esi - 0x1u;  // 007578A0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 007578A5 jnb 0x007578B0
        c.ecx = R32(c.esp + 0x24u);  // 007578A7 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 007578AB lea eax, [edi+ecx*1]
        goto loc_007578C4;  // 007578AE jmp 0x007578C4
    }
    c.edx = c.esi + 0x3u;  // 007578B0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007578B3 push edx
    Push(c, c.esi);  // 007578B4 push esi
    c.ecx = c.esp + 0x2Cu;  // 007578B5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007578BE);  // 007578B9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007578BE mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 007578C2 add eax, edi
loc_007578C4:
    c.eax = R32(c.eax);  // 007578C4 mov eax, [eax]
    Push(c, 0x0u);  // 007578C6 push 0x00
    Push(c, c.eax);  // 007578C8 push eax
    CallAt(c, R32(0x922520u), 0x007578CF);  // 007578C9 call [0x00922520]
    c.ebp = c.eax;  // 007578CF mov ebp, eax
    Push(c, c.ebp);  // 007578D1 push ebp
    CallAt(c, R32(0x922214u), 0x007578D8);  // 007578D2 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 007578D8 add esp, 0x0C
    if (c.eax == 0) goto loc_0075795B;  // 007578DD jz 0x0075795B
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 007578E3 jnb 0x007578ED
        c.ecx = R32(c.esp + 0x24u);  // 007578E5 mov ecx, [esp+0x24]
        c.ecx = c.ecx + c.edi;  // 007578E9 add ecx, edi
        goto loc_00757902;  // 007578EB jmp 0x00757902
    }
    c.edx = c.esi + 0x3u;  // 007578ED lea edx, [esi+0x03]
    Push(c, c.edx);  // 007578F0 push edx
    Push(c, c.esi);  // 007578F1 push esi
    c.ecx = c.esp + 0x2Cu;  // 007578F2 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007578FB);  // 007578F6 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007578FB mov eax, [esp+0x24]
    c.ecx = c.edi + c.eax * 1;  // 007578FF lea ecx, [edi+eax*1]
loc_00757902:
    c.edx = c.esp + 0x18u;  // 00757902 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00757906 push edx
    CallAt(c, 0x00119EF0, 0x0075790C);  // 00757907 call 0x00119EF0
    Push(c, 0x814268u);  // 0075790C push 0x814268
    Push(c, c.eax);  // 00757911 push eax
    c.eax = c.esp + 0x24u;  // 00757912 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757916 push eax
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 00757917 mov byte ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011EEC0, 0x00757921);  // 0075791C call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00757921 add esp, 0x08
    c.ecx = c.esp;  // 00757924 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00757926 mov [esp+0x18], esp
    Push(c, c.eax);  // 0075792A push eax
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 0075792B mov byte ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D5E0, 0x00757935);  // 00757930 call 0x0011D5E0
    Push(c, c.ebp);  // 00757935 push ebp
    CallAt(c, R32(0x922B54u), 0x0075793C);  // 00757936 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0075793C add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0075793F lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0xAu));  // 00757943 mov byte ptr [esp+0x38], 0x0A
    CallAt(c, 0x0011D640, 0x0075794D);  // 00757948 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075794D lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757951 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075795B);  // 00757956 call 0x0011D640
loc_0075795B:
    c.ecx = R32(c.esp + 0x2Cu);  // 0075795B mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0075795F inc esi
    c.eax = 0u;  // 00757960 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00757962 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00757965 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0075796A setl al
    if (c.eax != 0) goto loc_007578A0;  // 0075796F jnz 0x007578A0
loc_00757975:
    Push(c, 0x82DDA8u);  // 00757975 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075797A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00757983);  // 0075797E call 0x0011EB50
    Push(c, 0x820058u);  // 00757983 push 0x820058
    c.ecx = c.esp + 0x18u;  // 00757988 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 0075798C mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011EB50, 0x00757996);  // 00757991 call 0x0011EB50
    c.ebp = 0u;  // 00757996 xor ebp, ebp
    Push(c, c.ebp);  // 00757998 push ebp
    Push(c, c.ebp);  // 00757999 push ebp
    c.eax = c.esp + 0x18u;  // 0075799A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075799E push eax
    c.ecx = c.esp + 0x20u;  // 0075799F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007579A3 push ecx
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 007579A4 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, R32(0x9221CCu), 0x007579AF);  // 007579A9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007579AF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 007579B5 mov [esp+0x18], eax
    if (ua == ub) {  // 007579B9 jnz 0x007579BF
        W32(c.esp + 0x18u, c.ebp);  // 007579BB mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 007579BF mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 007579C4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007579C8 push edx
    Push(c, c.eax);  // 007579C9 push eax
    CallAt(c, R32(0x922618u), 0x007579D0);  // 007579CA call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007579D0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007579D3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0xCu));  // 007579D7 mov byte ptr [esp+0x38], 0x0C
    CallAt(c, 0x0011D640, 0x007579E1);  // 007579DC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007579E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007579E5 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x007579EF);  // 007579EA call 0x0011D640
    Push(c, 0x81E740u);  // 007579EF push 0x81E740
    c.ecx = c.esp + 0x1Cu;  // 007579F4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007579FD);  // 007579F8 call 0x0011EB50
    Push(c, 0x1u);  // 007579FD push 0x01
    Push(c, c.ebp);  // 007579FF push ebp
    Push(c, c.ebp);  // 00757A00 push ebp
    c.ecx = c.esp + 0x24u;  // 00757A01 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00757A05 push 0xD786B4C
    Push(c, c.ecx);  // 00757A0A push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 00757A0B mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00757A16);  // 00757A10 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757A16 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00757A19 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00757A1D mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757A1F mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757A29);  // 00757A24 call 0x0011D640
    Push(c, c.esi);  // 00757A29 push esi
    CallAt(c, R32(0x922214u), 0x00757A30);  // 00757A2A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757A30 add esp, 0x04
    if (c.eax != 0) {  // 00757A35 jz 0x00757A4E
        c.eax = 0xE2A210CFu;  // 00757A37 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757A3C push eax
        Push(c, c.ecx);  // 00757A3D push ecx
        c.eax = c.esp;  // 00757A3E mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00757A40 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00757A44 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757A4B);  // 00757A46 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757A4B add esp, 0x08
    }
    Push(c, 0x820048u);  // 00757A4E push 0x820048
    c.ecx = c.esp + 0x1Cu;  // 00757A53 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00757A5C);  // 00757A57 call 0x0011EB50
    Push(c, c.ebp);  // 00757A5C push ebp
    c.edx = c.esp + 0x28u;  // 00757A5D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00757A61 push edx
    c.eax = 0x2D36ED4Eu;  // 00757A62 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00757A67 push eax
    c.eax = c.esp + 0x24u;  // 00757A68 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757A6C push eax
    W8(c.esp + 0x48u, uint8_t(0xFu));  // 00757A6D mov byte ptr [esp+0x48], 0x0F
    CallAt(c, 0x0011F5D0, 0x00757A77);  // 00757A72 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00757A77 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00757A7A lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757A7E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757A88);  // 00757A83 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00757A88 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00757A8C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00757A90 setnle al
    if (c.eax == c.ebp) goto loc_00757C5E;  // 00757A95 jz 0x00757C5E
    c.edi = 0u;  // 00757A9B xor edi, edi
    c.esi = 0x1u;  // 00757A9D mov esi, 0x01
loc_00757AA2:
    c.ebx = c.esi - 0x1u;  // 00757AA2 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00757AA7 jnb 0x00757AB2
        c.ecx = R32(c.esp + 0x24u);  // 00757AA9 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00757AAD lea eax, [edi+ecx*1]
        goto loc_00757AC6;  // 00757AB0 jmp 0x00757AC6
    }
    c.edx = c.esi + 0x3u;  // 00757AB2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00757AB5 push edx
    Push(c, c.esi);  // 00757AB6 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757AB7 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757AC0);  // 00757ABB call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00757AC0 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00757AC4 add eax, edi
loc_00757AC6:
    c.ecx = R32(c.eax);  // 00757AC6 mov ecx, [eax]
    Push(c, c.ecx);  // 00757AC8 push ecx
    CallAt(c, R32(0x922214u), 0x00757ACF);  // 00757AC9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757ACF add esp, 0x04
    if (c.eax == 0) goto loc_00757C44;  // 00757AD4 jz 0x00757C44
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757ADE jnb 0x00757AE9
        c.edx = R32(c.esp + 0x24u);  // 00757AE0 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 00757AE4 lea eax, [edi+edx*1]
        goto loc_00757AFE;  // 00757AE7 jmp 0x00757AFE
    }
    c.eax = c.esi + 0x3u;  // 00757AE9 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00757AEC push eax
    Push(c, c.esi);  // 00757AED push esi
    c.ecx = c.esp + 0x2Cu;  // 00757AEE lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757AF7);  // 00757AF2 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00757AF7 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 00757AFB lea eax, [edi+ecx*1]
loc_00757AFE:
    c.eax = R32(c.eax);  // 00757AFE mov eax, [eax]
    Push(c, c.eax);  // 00757B00 push eax
    CallAt(c, R32(0x922210u), 0x00757B07);  // 00757B01 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00757B07 add esp, 0x04
    if (c.eax == 0) goto loc_00757C44;  // 00757B0C jz 0x00757C44
    Push(c, 0x81FEF0u);  // 00757B12 push 0x81FEF0
    c.ecx = c.esp + 0x1Cu;  // 00757B17 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00757B20);  // 00757B1B call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x10u));  // 00757B24 mov byte ptr [esp+0x38], 0x10
    if (ua < ub) {  // 00757B29 jnb 0x00757B34
        c.edx = R32(c.esp + 0x24u);  // 00757B2B mov edx, [esp+0x24]
        c.ebp = c.edi + c.edx * 1;  // 00757B2F lea ebp, [edi+edx*1]
        goto loc_00757B49;  // 00757B32 jmp 0x00757B49
    }
    c.eax = c.esi + 0x3u;  // 00757B34 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00757B37 push eax
    Push(c, c.esi);  // 00757B38 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757B39 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757B42);  // 00757B3D call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00757B42 mov ecx, [esp+0x24]
    c.ebp = c.edi + c.ecx * 1;  // 00757B46 lea ebp, [edi+ecx*1]
loc_00757B49:
    Push(c, c.ecx);  // 00757B49 push ecx
    c.edx = c.esp + 0x1Cu;  // 00757B4A lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00757B4E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00757B50 mov [esp+0x24], esp
    Push(c, c.edx);  // 00757B54 push edx
    CallAt(c, 0x0011D5E0, 0x00757B5A);  // 00757B55 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 00757B5A mov eax, [ebp]
    Push(c, c.eax);  // 00757B5D push eax
    CallAt(c, R32(0x922C1Cu), 0x00757B64);  // 00757B5E call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00757B64 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757B67 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757B6B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757B75);  // 00757B70 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757B79 jnb 0x00757B84
        c.ecx = R32(c.esp + 0x24u);  // 00757B7B mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00757B7F lea eax, [edi+ecx*1]
        goto loc_00757B98;  // 00757B82 jmp 0x00757B98
    }
    c.edx = c.esi + 0x3u;  // 00757B84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00757B87 push edx
    Push(c, c.esi);  // 00757B88 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757B89 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757B92);  // 00757B8D call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00757B92 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 00757B96 add eax, edi
loc_00757B98:
    c.eax = R32(c.eax);  // 00757B98 mov eax, [eax]
    Push(c, c.eax);  // 00757B9A push eax
    CallAt(c, R32(0x922730u), 0x00757BA1);  // 00757B9B call [0x00922730]
    c.esp = c.esp + 0x4u;  // 00757BA1 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00757BA4 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00757BA9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757BB2);  // 00757BAD call 0x0011EB50
    Push(c, 0x820040u);  // 00757BB2 push 0x820040
    c.ecx = c.esp + 0x14u;  // 00757BB7 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x11u));  // 00757BBB mov byte ptr [esp+0x3C], 0x11
    CallAt(c, 0x0011EB50, 0x00757BC5);  // 00757BC0 call 0x0011EB50
    Push(c, 0x0u);  // 00757BC5 push 0x00
    Push(c, 0x0u);  // 00757BC7 push 0x00
    c.ecx = c.esp + 0x24u;  // 00757BC9 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757BCD push ecx
    c.edx = c.esp + 0x1Cu;  // 00757BCE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757BD2 push edx
    W8(c.esp + 0x48u, uint8_t(0x12u));  // 00757BD3 mov byte ptr [esp+0x48], 0x12
    CallAt(c, R32(0x9221CCu), 0x00757BDE);  // 00757BD8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757BDE add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x14u, c.eax);  // 00757BE4 mov [esp+0x14], eax
    if (ua == ub) {  // 00757BE8 jnz 0x00757BF2
        W32(c.esp + 0x14u, 0x0u);  // 00757BEA mov dword ptr [esp+0x14], 0x00
    }
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00757BF6 jnb 0x00757C00
        c.eax = R32(c.esp + 0x24u);  // 00757BF8 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 00757BFC add eax, edi
        goto loc_00757C15;  // 00757BFE jmp 0x00757C15
    }
    c.ecx = c.esi + 0x3u;  // 00757C00 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00757C03 push ecx
    Push(c, c.esi);  // 00757C04 push esi
    c.ecx = c.esp + 0x2Cu;  // 00757C05 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00757C0E);  // 00757C09 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00757C0E mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00757C12 lea eax, [edi+edx*1]
loc_00757C15:
    c.eax = R32(c.eax);  // 00757C15 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00757C17 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00757C1B push ecx
    Push(c, c.eax);  // 00757C1C push eax
    CallAt(c, R32(0x922688u), 0x00757C23);  // 00757C1D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757C23 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00757C26 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x11u));  // 00757C2A mov byte ptr [esp+0x38], 0x11
    CallAt(c, 0x0011D640, 0x00757C34);  // 00757C2F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00757C34 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757C38 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757C42);  // 00757C3D call 0x0011D640
    c.ebp = 0u;  // 00757C42 xor ebp, ebp
loc_00757C44:
    c.ecx = R32(c.esp + 0x2Cu);  // 00757C44 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00757C48 inc esi
    c.eax = 0u;  // 00757C49 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00757C4B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00757C4E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00757C53 setl al
    if (c.eax != c.ebp) goto loc_00757AA2;  // 00757C58 jnz 0x00757AA2
loc_00757C5E:
    Push(c, 0x82DDA8u);  // 00757C5E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757C63 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757C6C);  // 00757C67 call 0x0011EB50
    SetLow8(c.ebx, 0x13u);  // 00757C6C mov bl, 0x13
    Push(c, 0x81F174u);  // 00757C6E push 0x81F174
    c.ecx = c.esp + 0x1Cu;  // 00757C73 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757C77 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757C80);  // 00757C7B call 0x0011EB50
    Push(c, c.ebp);  // 00757C80 push ebp
    Push(c, c.ebp);  // 00757C81 push ebp
    c.eax = c.esp + 0x1Cu;  // 00757C82 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757C86 push eax
    c.ecx = c.esp + 0x24u;  // 00757C87 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757C8B push ecx
    W8(c.esp + 0x48u, uint8_t(0x14u));  // 00757C8C mov byte ptr [esp+0x48], 0x14
    CallAt(c, R32(0x9221CCu), 0x00757C97);  // 00757C91 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757C97 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757C9D mov [esp+0x1C], eax
    if (ua == ub) {  // 00757CA1 jnz 0x00757CA7
        W32(c.esp + 0x1Cu, c.ebp);  // 00757CA3 mov [esp+0x1C], ebp
    }
    c.eax = R32(0x922044u);  // 00757CA7 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757CAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757CB0 push edx
    Push(c, c.eax);  // 00757CB1 push eax
    CallAt(c, R32(0x922618u), 0x00757CB8);  // 00757CB2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757CB8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757CBB lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757CBF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757CC8);  // 00757CC3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757CC8 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757CCC mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757CD6);  // 00757CD1 call 0x0011D640
    Push(c, 0x81E724u);  // 00757CD6 push 0x81E724
    c.ecx = c.esp + 0x20u;  // 00757CDB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757CE4);  // 00757CDF call 0x0011EB50
    Push(c, 0x1u);  // 00757CE4 push 0x01
    Push(c, c.ebp);  // 00757CE6 push ebp
    Push(c, c.ebp);  // 00757CE7 push ebp
    c.ecx = c.esp + 0x28u;  // 00757CE8 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00757CEC push 0xD786B4C
    Push(c, c.ecx);  // 00757CF1 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x15u));  // 00757CF2 mov byte ptr [esp+0x4C], 0x15
    CallAt(c, R32(0x9221C4u), 0x00757CFD);  // 00757CF7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757CFD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00757D00 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00757D04 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757D06 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757D10);  // 00757D0B call 0x0011D640
    Push(c, c.esi);  // 00757D10 push esi
    CallAt(c, R32(0x922214u), 0x00757D17);  // 00757D11 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757D17 add esp, 0x04
    if (c.eax != 0) {  // 00757D1C jz 0x00757D35
        c.eax = 0xE2A210CFu;  // 00757D1E mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757D23 push eax
        Push(c, c.ecx);  // 00757D24 push ecx
        c.eax = c.esp;  // 00757D25 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00757D27 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00757D2B mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757D32);  // 00757D2D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757D32 add esp, 0x08
    }
    c.edx = R32(0x922030u);  // 00757D35 mov edx, [0x00922030]
    Push(c, 0x82DDA8u);  // 00757D3B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757D40 lea ecx, [esp+0x18]
    W8(c.edx + 0x962u, uint8_t(0x1u));  // 00757D44 mov byte ptr [edx+0x962], 0x01
    CallAt(c, 0x0011EB50, 0x00757D50);  // 00757D4B call 0x0011EB50
    SetLow8(c.ebx, 0x16u);  // 00757D50 mov bl, 0x16
    Push(c, 0x820030u);  // 00757D52 push 0x820030
    c.ecx = c.esp + 0x1Cu;  // 00757D57 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757D5B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757D64);  // 00757D5F call 0x0011EB50
    Push(c, c.ebp);  // 00757D64 push ebp
    Push(c, c.ebp);  // 00757D65 push ebp
    c.eax = c.esp + 0x1Cu;  // 00757D66 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757D6A push eax
    c.ecx = c.esp + 0x24u;  // 00757D6B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757D6F push ecx
    W8(c.esp + 0x48u, uint8_t(0x17u));  // 00757D70 mov byte ptr [esp+0x48], 0x17
    CallAt(c, R32(0x9221CCu), 0x00757D7B);  // 00757D75 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757D7B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757D81 mov [esp+0x1C], eax
    if (ua == ub) {  // 00757D85 jnz 0x00757D8B
        W32(c.esp + 0x1Cu, c.ebp);  // 00757D87 mov [esp+0x1C], ebp
    }
    c.eax = R32(0x922044u);  // 00757D8B mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757D90 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757D94 push edx
    Push(c, c.eax);  // 00757D95 push eax
    CallAt(c, R32(0x922618u), 0x00757D9C);  // 00757D96 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757D9C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757D9F lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757DA3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757DAC);  // 00757DA7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757DAC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757DB0 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757DBA);  // 00757DB5 call 0x0011D640
    Push(c, 0x81E81Cu);  // 00757DBA push 0x81E81C
    c.ecx = c.esp + 0x20u;  // 00757DBF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757DC8);  // 00757DC3 call 0x0011EB50
    Push(c, 0x1u);  // 00757DC8 push 0x01
    Push(c, c.ebp);  // 00757DCA push ebp
    Push(c, c.ebp);  // 00757DCB push ebp
    c.ecx = c.esp + 0x28u;  // 00757DCC lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00757DD0 push 0xD786B4C
    Push(c, c.ecx);  // 00757DD5 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x18u));  // 00757DD6 mov byte ptr [esp+0x4C], 0x18
    CallAt(c, R32(0x9221C4u), 0x00757DE1);  // 00757DDB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00757DE1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00757DE4 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00757DE8 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757DEA mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757DF4);  // 00757DEF call 0x0011D640
    Push(c, c.esi);  // 00757DF4 push esi
    CallAt(c, R32(0x922214u), 0x00757DFB);  // 00757DF5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00757DFB add esp, 0x04
    if (c.eax != 0) {  // 00757E00 jz 0x00757E19
        c.eax = 0xE2A210CFu;  // 00757E02 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00757E07 push eax
        Push(c, c.ecx);  // 00757E08 push ecx
        c.eax = c.esp;  // 00757E09 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00757E0B mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00757E0F mov [eax], esi
        CallAt(c, 0x0011E570, 0x00757E16);  // 00757E11 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00757E16 add esp, 0x08
    }
    Push(c, c.ecx);  // 00757E19 push ecx
    c.eax = c.esp;  // 00757E1A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00757E1C mov [esp+0x24], esp
    W32(c.eax, 0x40Bu);  // 00757E20 mov dword ptr [eax], 0x40B
    CallAt(c, 0x001A61F0, 0x00757E2B);  // 00757E26 call 0x001A61F0
    c.edx = R32(0x922030u);  // 00757E2B mov edx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00757E31 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00757E34 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757E39 lea ecx, [esp+0x18]
    W8(c.edx + 0x998u, uint8_t(0x1u));  // 00757E3D mov byte ptr [edx+0x998], 0x01
    CallAt(c, 0x0011EB50, 0x00757E49);  // 00757E44 call 0x0011EB50
    SetLow8(c.ebx, 0x19u);  // 00757E49 mov bl, 0x19
    Push(c, 0x820020u);  // 00757E4B push 0x820020
    c.ecx = c.esp + 0x1Cu;  // 00757E50 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757E54 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757E5D);  // 00757E58 call 0x0011EB50
    Push(c, c.ebp);  // 00757E5D push ebp
    Push(c, c.ebp);  // 00757E5E push ebp
    c.eax = c.esp + 0x1Cu;  // 00757E5F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757E63 push eax
    c.ecx = c.esp + 0x24u;  // 00757E64 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757E68 push ecx
    W8(c.esp + 0x48u, uint8_t(0x1Au));  // 00757E69 mov byte ptr [esp+0x48], 0x1A
    CallAt(c, R32(0x9221CCu), 0x00757E74);  // 00757E6E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757E74 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757E7A mov [esp+0x1C], eax
    if (ua == ub) {  // 00757E7E jnz 0x00757E84
        W32(c.esp + 0x1Cu, c.ebp);  // 00757E80 mov [esp+0x1C], ebp
    }
    c.edx = R32(0x922030u);  // 00757E84 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00757E8A mov eax, [edx+0x848]
    c.ecx = c.esp + 0x1Cu;  // 00757E90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00757E94 push ecx
    Push(c, c.eax);  // 00757E95 push eax
    CallAt(c, R32(0x922688u), 0x00757E9C);  // 00757E96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757E9C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757E9F lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757EA3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757EAC);  // 00757EA7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757EAC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757EB0 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757EBA);  // 00757EB5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00757EBA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757EBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757EC8);  // 00757EC3 call 0x0011EB50
    SetLow8(c.ebx, 0x1Bu);  // 00757EC8 mov bl, 0x1B
    Push(c, 0x820010u);  // 00757ECA push 0x820010
    c.ecx = c.esp + 0x1Cu;  // 00757ECF lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757ED3 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757EDC);  // 00757ED7 call 0x0011EB50
    c.edi = 0u;  // 00757EDC xor edi, edi
    Push(c, c.edi);  // 00757EDE push edi
    Push(c, c.edi);  // 00757EDF push edi
    c.edx = c.esp + 0x1Cu;  // 00757EE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757EE4 push edx
    c.eax = c.esp + 0x24u;  // 00757EE5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00757EE9 push eax
    W8(c.esp + 0x48u, uint8_t(0x1Cu));  // 00757EEA mov byte ptr [esp+0x48], 0x1C
    CallAt(c, R32(0x9221CCu), 0x00757EF5);  // 00757EEF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757EF5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757EFB mov [esp+0x1C], eax
    if (ua == ub) {  // 00757EFF jnz 0x00757F05
        W32(c.esp + 0x1Cu, c.edi);  // 00757F01 mov [esp+0x1C], edi
    }
    c.ecx = R32(0x922030u);  // 00757F05 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00757F0B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 00757F11 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757F15 push edx
    Push(c, c.eax);  // 00757F16 push eax
    CallAt(c, R32(0x922688u), 0x00757F1D);  // 00757F17 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00757F1D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757F20 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757F24 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757F2D);  // 00757F28 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757F2D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757F31 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757F3B);  // 00757F36 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00757F3B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00757F40 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00757F49);  // 00757F44 call 0x0011EB50
    SetLow8(c.ebx, 0x1Du);  // 00757F49 mov bl, 0x1D
    Push(c, 0x820004u);  // 00757F4B push 0x820004
    c.ecx = c.esp + 0x1Cu;  // 00757F50 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00757F54 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00757F5D);  // 00757F58 call 0x0011EB50
    Push(c, c.edi);  // 00757F5D push edi
    Push(c, c.edi);  // 00757F5E push edi
    c.eax = c.esp + 0x1Cu;  // 00757F5F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00757F63 push eax
    c.ecx = c.esp + 0x24u;  // 00757F64 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00757F68 push ecx
    W8(c.esp + 0x48u, uint8_t(0x1Eu));  // 00757F69 mov byte ptr [esp+0x48], 0x1E
    CallAt(c, R32(0x9221CCu), 0x00757F74);  // 00757F6E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00757F74 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 00757F7A mov [esp+0x1C], eax
    if (ua == ub) {  // 00757F7E jnz 0x00757F84
        W32(c.esp + 0x1Cu, c.edi);  // 00757F80 mov [esp+0x1C], edi
    }
    c.eax = R32(0x922044u);  // 00757F84 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 00757F89 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00757F8D push edx
    Push(c, c.eax);  // 00757F8E push eax
    CallAt(c, R32(0x922618u), 0x00757F95);  // 00757F8F call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00757F95 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00757F98 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00757F9C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00757FA5);  // 00757FA0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00757FA5 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757FA9 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757FB3);  // 00757FAE call 0x0011D640
    Push(c, 0x81FFF0u);  // 00757FB3 push 0x81FFF0
    c.ecx = c.esp + 0x20u;  // 00757FB8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00757FC1);  // 00757FBC call 0x0011EB50
    Push(c, c.edi);  // 00757FC1 push edi
    c.ecx = c.esp + 0x28u;  // 00757FC2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00757FC6 push ecx
    c.eax = 0x2D36ED4Eu;  // 00757FC7 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00757FCC push eax
    c.edx = c.esp + 0x28u;  // 00757FCD lea edx, [esp+0x28]
    Push(c, c.edx);  // 00757FD1 push edx
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 00757FD2 mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011F5D0, 0x00757FDC);  // 00757FD7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00757FDC add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00757FDF lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00757FE3 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00757FED);  // 00757FE8 call 0x0011D640
    if (R32(c.esp + 0x28u) == c.edi) goto loc_0075812D;  // 00757FF1 jz 0x0075812D
    c.ecx = R32(c.esp + 0x2Cu);  // 00757FF7 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00757FFB xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00757FFF setnle al
    if (c.eax == c.edi) goto loc_0075812D;  // 00758004 jz 0x0075812D
    c.esi = 0x1u;  // 0075800A mov esi, 0x01
    SetLow8(c.ebx, 0x20u);  // 0075800F mov bl, 0x20
loc_00758011:
    c.ebp = c.esi - 0x1u;  // 00758011 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00758016 jnb 0x00758020
        c.eax = R32(c.esp + 0x24u);  // 00758018 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0075801C add eax, edi
        goto loc_00758035;  // 0075801E jmp 0x00758035
    }
    c.ecx = c.esi + 0x3u;  // 00758020 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00758023 push ecx
    Push(c, c.esi);  // 00758024 push esi
    c.ecx = c.esp + 0x2Cu;  // 00758025 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0075802E);  // 00758029 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0075802E mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 00758032 lea eax, [edi+edx*1]
loc_00758035:
    c.eax = R32(c.eax);  // 00758035 mov eax, [eax]
    Push(c, c.eax);  // 00758037 push eax
    CallAt(c, R32(0x922214u), 0x0075803E);  // 00758038 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075803E add esp, 0x04
    if (c.eax == 0) goto loc_00758111;  // 00758043 jz 0x00758111
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 0075804D jnb 0x00758058
        c.ecx = R32(c.esp + 0x24u);  // 0075804F mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 00758053 lea eax, [edi+ecx*1]
        goto loc_0075806C;  // 00758056 jmp 0x0075806C
    }
    c.edx = c.esi + 0x3u;  // 00758058 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0075805B push edx
    Push(c, c.esi);  // 0075805C push esi
    c.ecx = c.esp + 0x2Cu;  // 0075805D lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00758066);  // 00758061 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00758066 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0075806A add eax, edi
loc_0075806C:
    c.eax = R32(c.eax);  // 0075806C mov eax, [eax]
    Push(c, c.eax);  // 0075806E push eax
    CallAt(c, R32(0x922210u), 0x00758075);  // 0075806F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00758075 add esp, 0x04
    if (c.eax == 0) goto loc_00758111;  // 0075807A jz 0x00758111
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00758084 jnb 0x0075808F
        c.ecx = R32(c.esp + 0x24u);  // 00758086 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 0075808A lea eax, [edi+ecx*1]
        goto loc_007580A3;  // 0075808D jmp 0x007580A3
    }
    c.edx = c.esi + 0x3u;  // 0075808F lea edx, [esi+0x03]
    Push(c, c.edx);  // 00758092 push edx
    Push(c, c.esi);  // 00758093 push esi
    c.ecx = c.esp + 0x2Cu;  // 00758094 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0075809D);  // 00758098 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0075809D mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 007580A1 add eax, edi
loc_007580A3:
    c.eax = R32(c.eax);  // 007580A3 mov eax, [eax]
    Push(c, c.eax);  // 007580A5 push eax
    CallAt(c, R32(0x922730u), 0x007580AC);  // 007580A6 call [0x00922730]
    c.esp = c.esp + 0x4u;  // 007580AC add esp, 0x04
    Push(c, 0x81FC70u);  // 007580AF push 0x81FC70
    c.ecx = c.esp + 0x20u;  // 007580B4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007580BD);  // 007580B8 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007580C1 mov byte ptr [esp+0x38], bl
    if (ua < ub) {  // 007580C5 jnb 0x007580D0
        c.ecx = R32(c.esp + 0x24u);  // 007580C7 mov ecx, [esp+0x24]
        c.ebp = c.edi + c.ecx * 1;  // 007580CB lea ebp, [edi+ecx*1]
        goto loc_007580E5;  // 007580CE jmp 0x007580E5
    }
    c.edx = c.esi + 0x3u;  // 007580D0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007580D3 push edx
    Push(c, c.esi);  // 007580D4 push esi
    c.ecx = c.esp + 0x2Cu;  // 007580D5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007580DE);  // 007580D9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007580DE mov eax, [esp+0x24]
    c.ebp = c.edi + c.eax * 1;  // 007580E2 lea ebp, [edi+eax*1]
loc_007580E5:
    Push(c, c.ecx);  // 007580E5 push ecx
    c.edx = c.esp + 0x20u;  // 007580E6 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 007580EA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007580EC mov [esp+0x24], esp
    Push(c, c.edx);  // 007580F0 push edx
    CallAt(c, 0x0011D5E0, 0x007580F6);  // 007580F1 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 007580F6 mov eax, [ebp]
    Push(c, c.eax);  // 007580F9 push eax
    CallAt(c, R32(0x922C1Cu), 0x00758100);  // 007580FA call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00758100 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00758103 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758107 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758111);  // 0075810C call 0x0011D640
loc_00758111:
    c.ecx = R32(c.esp + 0x2Cu);  // 00758111 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00758115 inc esi
    c.eax = 0u;  // 00758116 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00758118 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0075811B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00758120 setl al
    if (c.eax != 0) goto loc_00758011;  // 00758125 jnz 0x00758011
    c.edi = 0u;  // 0075812B xor edi, edi
loc_0075812D:
    Push(c, 0x81E80Cu);  // 0075812D push 0x81E80C
    c.ecx = c.esp + 0x20u;  // 00758132 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0075813B);  // 00758136 call 0x0011EB50
    Push(c, 0x1u);  // 0075813B push 0x01
    Push(c, c.edi);  // 0075813D push edi
    Push(c, c.edi);  // 0075813E push edi
    c.eax = c.esp + 0x28u;  // 0075813F lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00758143 push 0xD786B4C
    Push(c, c.eax);  // 00758148 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x21u));  // 00758149 mov byte ptr [esp+0x4C], 0x21
    CallAt(c, R32(0x9221C4u), 0x00758154);  // 0075814E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758154 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00758157 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0075815B mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0075815D mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758167);  // 00758162 call 0x0011D640
    Push(c, c.esi);  // 00758167 push esi
    CallAt(c, R32(0x922214u), 0x0075816E);  // 00758168 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075816E add esp, 0x04
    if (c.eax != 0) {  // 00758173 jz 0x0075818C
        c.eax = 0xE2A210CFu;  // 00758175 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075817A push eax
        Push(c, c.ecx);  // 0075817B push ecx
        c.eax = c.esp;  // 0075817C mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0075817E mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00758182 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00758189);  // 00758184 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00758189 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0075818C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00758191 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075819A);  // 00758195 call 0x0011EB50
    SetLow8(c.ebx, 0x22u);  // 0075819A mov bl, 0x22
    Push(c, 0x81FFD8u);  // 0075819C push 0x81FFD8
    c.ecx = c.esp + 0x1Cu;  // 007581A1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 007581A5 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x007581AE);  // 007581A9 call 0x0011EB50
    Push(c, c.edi);  // 007581AE push edi
    Push(c, c.edi);  // 007581AF push edi
    c.ecx = c.esp + 0x1Cu;  // 007581B0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007581B4 push ecx
    c.edx = c.esp + 0x24u;  // 007581B5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 007581B9 push edx
    W8(c.esp + 0x48u, uint8_t(0x23u));  // 007581BA mov byte ptr [esp+0x48], 0x23
    CallAt(c, R32(0x9221CCu), 0x007581C5);  // 007581BF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007581C5 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 007581CB mov [esp+0x1C], eax
    if (ua == ub) {  // 007581CF jnz 0x007581D5
        W32(c.esp + 0x1Cu, c.edi);  // 007581D1 mov [esp+0x1C], edi
    }
    c.eax = R32(0x922030u);  // 007581D5 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 007581DA mov eax, [eax+0x848]
    c.ecx = c.esp + 0x1Cu;  // 007581E0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007581E4 push ecx
    Push(c, c.eax);  // 007581E5 push eax
    CallAt(c, R32(0x922688u), 0x007581EC);  // 007581E6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007581EC add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007581EF lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007581F3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007581FC);  // 007581F7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007581FC lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758200 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075820A);  // 00758205 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075820A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0075820F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758218);  // 00758213 call 0x0011EB50
    SetLow8(c.ebx, 0x24u);  // 00758218 mov bl, 0x24
    Push(c, 0x81FFC0u);  // 0075821A push 0x81FFC0
    c.ecx = c.esp + 0x1Cu;  // 0075821F lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00758223 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x0075822C);  // 00758227 call 0x0011EB50
    c.esi = 0u;  // 0075822C xor esi, esi
    Push(c, c.esi);  // 0075822E push esi
    Push(c, c.esi);  // 0075822F push esi
    c.edx = c.esp + 0x1Cu;  // 00758230 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00758234 push edx
    c.eax = c.esp + 0x24u;  // 00758235 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00758239 push eax
    W8(c.esp + 0x48u, uint8_t(0x25u));  // 0075823A mov byte ptr [esp+0x48], 0x25
    CallAt(c, R32(0x9221CCu), 0x00758245);  // 0075823F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00758245 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 0075824B mov [esp+0x1C], eax
    if (ua == ub) {  // 0075824F jnz 0x00758255
        W32(c.esp + 0x1Cu, c.esi);  // 00758251 mov [esp+0x1C], esi
    }
    c.ecx = R32(0x922030u);  // 00758255 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0075825B mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 00758261 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00758265 push edx
    Push(c, c.eax);  // 00758266 push eax
    CallAt(c, R32(0x922688u), 0x0075826D);  // 00758267 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075826D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00758270 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00758274 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x0075827D);  // 00758278 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0075827D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00758281 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0075828B);  // 00758286 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075828B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00758290 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758299);  // 00758294 call 0x0011EB50
    SetLow8(c.ebx, 0x26u);  // 00758299 mov bl, 0x26
    Push(c, 0x81FFACu);  // 0075829B push 0x81FFAC
    c.ecx = c.esp + 0x1Cu;  // 007582A0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 007582A4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x007582AD);  // 007582A8 call 0x0011EB50
    Push(c, c.esi);  // 007582AD push esi
    Push(c, c.esi);  // 007582AE push esi
    c.eax = c.esp + 0x1Cu;  // 007582AF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007582B3 push eax
    c.ecx = c.esp + 0x24u;  // 007582B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007582B8 push ecx
    W8(c.esp + 0x48u, uint8_t(0x27u));  // 007582B9 mov byte ptr [esp+0x48], 0x27
    CallAt(c, R32(0x9221CCu), 0x007582C4);  // 007582BE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007582C4 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 007582CA mov [esp+0x1C], eax
    if (ua == ub) {  // 007582CE jnz 0x007582D4
        W32(c.esp + 0x1Cu, c.esi);  // 007582D0 mov [esp+0x1C], esi
    }
    c.eax = R32(0x922044u);  // 007582D4 mov eax, [0x00922044]
    c.edx = c.esp + 0x1Cu;  // 007582D9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007582DD push edx
    Push(c, c.eax);  // 007582DE push eax
    CallAt(c, R32(0x922618u), 0x007582E5);  // 007582DF call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007582E5 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 007582E8 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007582EC mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x007582F5);  // 007582F0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 007582F5 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 007582F9 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00758303);  // 007582FE call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00758303 mov eax, [esp+0x24]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00758309 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00758311 jz 0x0075831C
        Push(c, c.eax);  // 00758313 push eax
        CallAt(c, 0x002F5E10, 0x00758319);  // 00758314 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00758319 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0075831C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00758320 pop edi
    c.esi = Pop(c);  // 00758321 pop esi
    c.ebp = Pop(c);  // 00758322 pop ebp
    W32(c.fs_base, c.ecx);  // 00758323 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075832A pop ebx
    c.esp = c.esp + 0x2Cu;  // 0075832B add esp, 0x2C
    return Ret(c);  // 0075832E ret
}

// BroLvl_eiledorf_GetEntArray_SetHealth_bridge_sherman1 (007589F0): calls the script interface's GScr_GetEntArray ("bridge_sherman1"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("bridge_sherman2"), the script interface's ScrEnt_SetHealth, the script interface's GScr_GetEntArray ("bridge_sherman3"), the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "bridge_sherman_path1"), the script interface's GScr_GetVehicleNode ("targetname", "bridge_sherman_path2"), the script interface's GScr_GetVehicleNode ("targetname", "bridge_sherman_path3"), the script interface's GScr_Vehicle_AttachPath (3 times), the script interface's GScr_GetEntArray ("t_start_bridge_shermans"), Scr_WaitTill, Scr_Wait, the script interface's GScr_Vehicle_StartPath (3 times), Scr_Wait, the script interface's GScr_Vehicle_SetSpeed (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("start_mortar_walk"), Scr_WaitTill, Scr_HashName ("stop_event3_mortars"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("mortar_walk1"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("mortar_walk2"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("mortar_walk5"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, BroLvl_eiledorf_IsAlive_GetOrigin_default, Scr_Wait, the script interface's GScr_GetEntArray ("mortar_walk4"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("mortar_walk3"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_GetEntArray ("mortar_walk6"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("mortar_walk7"), the script interface's GScr_PlaySound ("nebel_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x3F800000, 0x41000000, 0xBD1FE198, 0x453B8000, 0x40400000, 0x3F0CCCCD, 0x3E800000, 0x8B33DE19, 0x99535DCF); sets to 1 the byte +0x958 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_TanksPassedCorner; in an SEH frame, its script strings released
void BroLvl_eiledorf_GetEntArray_SetHealth_bridge_sherman1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007589F0 push 0xFFFFFFFF
    Push(c, 0x367412u);  // 007589F2 push 0x367412
    c.eax = R32(c.fs_base);  // 007589F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007589FD push eax
    W32(c.fs_base, c.esp);  // 007589FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00758A05 sub esp, 0x44
    Push(c, c.ebx);  // 00758A08 push ebx
    Push(c, c.ebp);  // 00758A09 push ebp
    Push(c, c.esi);  // 00758A0A push esi
    Push(c, c.edi);  // 00758A0B push edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 00758A0C or esi, 0xFFFFFFFF
    Push(c, 0x81E944u);  // 00758A0F push 0x81E944
    c.ecx = c.esp + 0x14u;  // 00758A14 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esi);  // 00758A18 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00758A1C mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00758A20 mov [esp+0x24], esi
    CallAt(c, 0x0011EB50, 0x00758A29);  // 00758A24 call 0x0011EB50
    Push(c, 0x0u);  // 00758A29 push 0x00
    Push(c, 0x0u);  // 00758A2B push 0x00
    Push(c, 0x0u);  // 00758A2D push 0x00
    c.eax = c.esp + 0x1Cu;  // 00758A2F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00758A33 push 0xD786B4C
    Push(c, c.eax);  // 00758A38 push eax
    W32(c.esp + 0x70u, 0x0u);  // 00758A39 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x00758A47);  // 00758A41 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758A47 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00758A4A lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00758A4E mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758A50 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758A59);  // 00758A54 call 0x0011D640
    Push(c, 0xF4240u);  // 00758A59 push 0xF4240
    Push(c, c.edi);  // 00758A5E push edi
    CallAt(c, R32(0x922B94u), 0x00758A65);  // 00758A5F call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00758A65 add esp, 0x08
    Push(c, 0x81E934u);  // 00758A68 push 0x81E934
    c.ecx = c.esp + 0x14u;  // 00758A6D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758A76);  // 00758A71 call 0x0011EB50
    Push(c, 0x0u);  // 00758A76 push 0x00
    Push(c, 0x0u);  // 00758A78 push 0x00
    Push(c, 0x0u);  // 00758A7A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00758A7C lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00758A80 push 0xD786B4C
    Push(c, c.ecx);  // 00758A85 push ecx
    W32(c.esp + 0x70u, 0x1u);  // 00758A86 mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x00758A94);  // 00758A8E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758A94 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00758A97 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00758A9B mov ebx, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758A9D mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758AA6);  // 00758AA1 call 0x0011D640
    Push(c, 0xF4240u);  // 00758AA6 push 0xF4240
    Push(c, c.ebx);  // 00758AAB push ebx
    CallAt(c, R32(0x922B94u), 0x00758AB2);  // 00758AAC call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00758AB2 add esp, 0x08
    Push(c, 0x81E924u);  // 00758AB5 push 0x81E924
    c.ecx = c.esp + 0x14u;  // 00758ABA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758AC3);  // 00758ABE call 0x0011EB50
    Push(c, 0x0u);  // 00758AC3 push 0x00
    Push(c, 0x0u);  // 00758AC5 push 0x00
    Push(c, 0x0u);  // 00758AC7 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00758AC9 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00758ACD push 0xD786B4C
    Push(c, c.edx);  // 00758AD2 push edx
    W32(c.esp + 0x70u, 0x2u);  // 00758AD3 mov dword ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x00758AE1);  // 00758ADB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758AE1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00758AE4 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00758AE8 mov ebp, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758AEA mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758AF3);  // 00758AEE call 0x0011D640
    Push(c, 0xF4240u);  // 00758AF3 push 0xF4240
    Push(c, c.ebp);  // 00758AF8 push ebp
    CallAt(c, R32(0x922B94u), 0x00758AFF);  // 00758AF9 call [0x00922B94]
    Push(c, 0xCu);  // 00758AFF push 0x0C
    CallAt(c, R32(0x922928u), 0x00758B07);  // 00758B01 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00758B07 add esp, 0x0C
    if (c.eax != 0) {  // 00758B0C jz 0x00758B20
        W32(c.eax, 0x7F5BA0u);  // 00758B0E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x758940u);  // 00758B14 mov dword ptr [eax+0x04], 0x758940
        W32(c.eax + 0x8u, c.edi);  // 00758B1B mov [eax+0x08], edi
        goto loc_00758B22;  // 00758B1E jmp 0x00758B22
    }
    c.eax = 0u;  // 00758B20 xor eax, eax
loc_00758B22:
    Push(c, 0x0u);  // 00758B22 push 0x00
    Push(c, c.eax);  // 00758B24 push eax
    Push(c, c.edi);  // 00758B25 push edi
    Push(c, 0x0u);  // 00758B26 push 0x00
    Push(c, 0x0u);  // 00758B28 push 0x00
    Push(c, 0x0u);  // 00758B2A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758B32);  // 00758B2C call [0x0092216C]
    Push(c, 0xCu);  // 00758B32 push 0x0C
    CallAt(c, R32(0x922928u), 0x00758B3A);  // 00758B34 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00758B3A add esp, 0x1C
    if (c.eax != 0) {  // 00758B3F jz 0x00758B53
        W32(c.eax, 0x7F5BA0u);  // 00758B41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x758940u);  // 00758B47 mov dword ptr [eax+0x04], 0x758940
        W32(c.eax + 0x8u, c.ebx);  // 00758B4E mov [eax+0x08], ebx
        goto loc_00758B55;  // 00758B51 jmp 0x00758B55
    }
    c.eax = 0u;  // 00758B53 xor eax, eax
loc_00758B55:
    Push(c, 0x0u);  // 00758B55 push 0x00
    Push(c, c.eax);  // 00758B57 push eax
    Push(c, c.ebx);  // 00758B58 push ebx
    Push(c, 0x0u);  // 00758B59 push 0x00
    Push(c, 0x0u);  // 00758B5B push 0x00
    Push(c, 0x0u);  // 00758B5D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758B65);  // 00758B5F call [0x0092216C]
    Push(c, 0xCu);  // 00758B65 push 0x0C
    CallAt(c, R32(0x922928u), 0x00758B6D);  // 00758B67 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00758B6D add esp, 0x1C
    if (c.eax != 0) {  // 00758B72 jz 0x00758B86
        W32(c.eax, 0x7F5BA0u);  // 00758B74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x758940u);  // 00758B7A mov dword ptr [eax+0x04], 0x758940
        W32(c.eax + 0x8u, c.ebp);  // 00758B81 mov [eax+0x08], ebp
        goto loc_00758B88;  // 00758B84 jmp 0x00758B88
    }
    c.eax = 0u;  // 00758B86 xor eax, eax
loc_00758B88:
    Push(c, 0x0u);  // 00758B88 push 0x00
    Push(c, c.eax);  // 00758B8A push eax
    Push(c, c.ebp);  // 00758B8B push ebp
    Push(c, 0x0u);  // 00758B8C push 0x00
    Push(c, 0x0u);  // 00758B8E push 0x00
    Push(c, 0x0u);  // 00758B90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758B98);  // 00758B92 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 00758B98 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00758BA2);  // 00758B9D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00758BA2 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 00758BA5 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00758BAA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758BB3);  // 00758BAE call 0x0011EB50
    Push(c, 0x820160u);  // 00758BB3 push 0x820160
    c.ecx = c.esp + 0x14u;  // 00758BB8 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0x3u);  // 00758BBC mov dword ptr [esp+0x60], 0x03
    CallAt(c, 0x0011EB50, 0x00758BC9);  // 00758BC4 call 0x0011EB50
    Push(c, 0x0u);  // 00758BC9 push 0x00
    Push(c, 0x0u);  // 00758BCB push 0x00
    c.eax = c.esp + 0x1Cu;  // 00758BCD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00758BD1 push eax
    c.ecx = c.esp + 0x1Cu;  // 00758BD2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00758BD6 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 00758BD7 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221D0u), 0x00758BE2);  // 00758BDC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00758BE2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00758BE5 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00758BE9 mov [esp+0x18], eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00758BED mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D640, 0x00758BF7);  // 00758BF2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00758BF7 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00758BFB mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758C04);  // 00758BFF call 0x0011D640
    Push(c, 0x82DDA8u);  // 00758C04 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00758C09 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758C12);  // 00758C0D call 0x0011EB50
    Push(c, 0x820148u);  // 00758C12 push 0x820148
    c.ecx = c.esp + 0x18u;  // 00758C17 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x5u);  // 00758C1B mov dword ptr [esp+0x60], 0x05
    CallAt(c, 0x0011EB50, 0x00758C28);  // 00758C23 call 0x0011EB50
    Push(c, 0x0u);  // 00758C28 push 0x00
    Push(c, 0x0u);  // 00758C2A push 0x00
    c.edx = c.esp + 0x18u;  // 00758C2C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00758C30 push edx
    c.eax = c.esp + 0x20u;  // 00758C31 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00758C35 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 00758C36 mov byte ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221D0u), 0x00758C41);  // 00758C3B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00758C41 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00758C44 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 00758C48 mov [esp+0x1C], eax
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00758C4C mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x00758C56);  // 00758C51 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00758C56 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.esi);  // 00758C5A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758C63);  // 00758C5E call 0x0011D640
    Push(c, 0x82DDA8u);  // 00758C63 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00758C68 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758C71);  // 00758C6C call 0x0011EB50
    Push(c, 0x820130u);  // 00758C71 push 0x820130
    c.ecx = c.esp + 0x18u;  // 00758C76 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x7u);  // 00758C7A mov dword ptr [esp+0x60], 0x07
    CallAt(c, 0x0011EB50, 0x00758C87);  // 00758C82 call 0x0011EB50
    Push(c, 0x0u);  // 00758C87 push 0x00
    Push(c, 0x0u);  // 00758C89 push 0x00
    c.ecx = c.esp + 0x18u;  // 00758C8B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00758C8F push ecx
    c.edx = c.esp + 0x20u;  // 00758C90 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00758C94 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 00758C95 mov byte ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221D0u), 0x00758CA0);  // 00758C9A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00758CA0 add esp, 0x10
    W32(c.esp + 0x20u, c.eax);  // 00758CA3 mov [esp+0x20], eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 00758CA7 mov byte ptr [esp+0x5C], 0x07
    c.ecx = c.esp + 0x14u;  // 00758CAC lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00758CB5);  // 00758CB0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00758CB5 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.esi);  // 00758CB9 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758CC2);  // 00758CBD call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00758CC2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00758CC6 push eax
    Push(c, c.edi);  // 00758CC7 push edi
    CallAt(c, R32(0x92287Cu), 0x00758CCE);  // 00758CC8 call [0x0092287C]
    c.ecx = c.esp + 0x24u;  // 00758CCE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00758CD2 push ecx
    Push(c, c.ebx);  // 00758CD3 push ebx
    CallAt(c, R32(0x92287Cu), 0x00758CDA);  // 00758CD4 call [0x0092287C]
    c.edx = c.esp + 0x30u;  // 00758CDA lea edx, [esp+0x30]
    Push(c, c.edx);  // 00758CDE push edx
    Push(c, c.ebp);  // 00758CDF push ebp
    CallAt(c, R32(0x92287Cu), 0x00758CE6);  // 00758CE0 call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 00758CE6 add esp, 0x18
    Push(c, 0x81E568u);  // 00758CE9 push 0x81E568
    c.ecx = c.esp + 0x18u;  // 00758CEE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758CF7);  // 00758CF2 call 0x0011EB50
    Push(c, 0x1u);  // 00758CF7 push 0x01
    Push(c, 0x0u);  // 00758CF9 push 0x00
    Push(c, 0x0u);  // 00758CFB push 0x00
    c.eax = c.esp + 0x20u;  // 00758CFD lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00758D01 push 0xD786B4C
    Push(c, c.eax);  // 00758D06 push eax
    W32(c.esp + 0x70u, 0x9u);  // 00758D07 mov dword ptr [esp+0x70], 0x09
    CallAt(c, R32(0x9221C4u), 0x00758D15);  // 00758D0F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758D15 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00758D18 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00758D1C mov [esp+0x10], eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758D20 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758D29);  // 00758D24 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00758D29 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00758D2D push ecx
    CallAt(c, R32(0x922214u), 0x00758D34);  // 00758D2E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00758D34 add esp, 0x04
    if (c.eax != 0) {  // 00758D39 jz 0x00758D56
        c.edx = R32(c.esp + 0x10u);  // 00758D3B mov edx, [esp+0x10]
        c.eax = 0xE2A210CFu;  // 00758D3F mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00758D44 push eax
        Push(c, c.ecx);  // 00758D45 push ecx
        c.eax = c.esp;  // 00758D46 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00758D48 mov [esp+0x1C], esp
        W32(c.eax, c.edx);  // 00758D4C mov [eax], edx
        CallAt(c, 0x0011E570, 0x00758D53);  // 00758D4E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00758D53 add esp, 0x08
    }
    Push(c, 0x3F800000u);  // 00758D56 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00758D60);  // 00758D5B call 0x0011E4F0
    Push(c, c.edi);  // 00758D60 push edi
    CallAt(c, R32(0x922880u), 0x00758D67);  // 00758D61 call [0x00922880]
    Push(c, c.ebx);  // 00758D67 push ebx
    CallAt(c, R32(0x922880u), 0x00758D6E);  // 00758D68 call [0x00922880]
    Push(c, c.ebp);  // 00758D6E push ebp
    CallAt(c, R32(0x922880u), 0x00758D75);  // 00758D6F call [0x00922880]
    Push(c, 0x3DCCCCCDu);  // 00758D75 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00758D7F);  // 00758D7A call 0x0011E4F0
    Push(c, 0x3F800000u);  // 00758D7F push 0x3F800000
    Push(c, 0x41000000u);  // 00758D84 push 0x41000000
    Push(c, c.edi);  // 00758D89 push edi
    CallAt(c, R32(0x922890u), 0x00758D90);  // 00758D8A call [0x00922890]
    Push(c, 0x3F800000u);  // 00758D90 push 0x3F800000
    Push(c, 0x41000000u);  // 00758D95 push 0x41000000
    Push(c, c.ebx);  // 00758D9A push ebx
    CallAt(c, R32(0x922890u), 0x00758DA1);  // 00758D9B call [0x00922890]
    Push(c, 0x3F800000u);  // 00758DA1 push 0x3F800000
    Push(c, 0x41000000u);  // 00758DA6 push 0x41000000
    Push(c, c.ebp);  // 00758DAB push ebp
    CallAt(c, R32(0x922890u), 0x00758DB2);  // 00758DAC call [0x00922890]
    Push(c, 0xCu);  // 00758DB2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00758DBA);  // 00758DB4 call [0x00922928]
    c.esp = c.esp + 0x3Cu;  // 00758DBA add esp, 0x3C
    if (c.eax != 0) {  // 00758DBF jz 0x00758DD3
        W32(c.eax, 0x7F5BA0u);  // 00758DC1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x746460u);  // 00758DC7 mov dword ptr [eax+0x04], 0x746460
        W32(c.eax + 0x8u, c.ebp);  // 00758DCE mov [eax+0x08], ebp
        goto loc_00758DD5;  // 00758DD1 jmp 0x00758DD5
    }
    c.eax = 0u;  // 00758DD3 xor eax, eax
loc_00758DD5:
    Push(c, 0x0u);  // 00758DD5 push 0x00
    Push(c, c.eax);  // 00758DD7 push eax
    Push(c, c.ebp);  // 00758DD8 push ebp
    Push(c, 0x0u);  // 00758DD9 push 0x00
    Push(c, 0x0u);  // 00758DDB push 0x00
    Push(c, 0x0u);  // 00758DDD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758DE5);  // 00758DDF call [0x0092216C]
    Push(c, 0xCu);  // 00758DE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00758DED);  // 00758DE7 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00758DED add esp, 0x1C
    if (c.eax != 0) {  // 00758DF2 jz 0x00758E06
        W32(c.eax, 0x7F5BA0u);  // 00758DF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73E360u);  // 00758DFA mov dword ptr [eax+0x04], 0x73E360
        W32(c.eax + 0x8u, c.ebx);  // 00758E01 mov [eax+0x08], ebx
        goto loc_00758E08;  // 00758E04 jmp 0x00758E08
    }
    c.eax = 0u;  // 00758E06 xor eax, eax
loc_00758E08:
    Push(c, 0x0u);  // 00758E08 push 0x00
    Push(c, c.eax);  // 00758E0A push eax
    Push(c, c.ebx);  // 00758E0B push ebx
    Push(c, 0x0u);  // 00758E0C push 0x00
    Push(c, 0x0u);  // 00758E0E push 0x00
    Push(c, 0x0u);  // 00758E10 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758E18);  // 00758E12 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00758E18 add esp, 0x18
    c.eax = 0x485DE552u;  // 00758E1B mov eax, 0x485DE552
    Push(c, c.eax);  // 00758E20 push eax
    Push(c, c.ecx);  // 00758E21 push ecx
    c.eax = c.esp;  // 00758E22 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00758E24 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00758E28 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00758E2F);  // 00758E2A call 0x0011E570
    Push(c, 0xCu);  // 00758E2F push 0x0C
    CallAt(c, R32(0x922928u), 0x00758E37);  // 00758E31 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00758E37 add esp, 0x0C
    if (c.eax != 0) {  // 00758E3C jz 0x00758E50
        W32(c.eax, 0x7F5BA0u);  // 00758E3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x746300u);  // 00758E44 mov dword ptr [eax+0x04], 0x746300
        W32(c.eax + 0x8u, c.edi);  // 00758E4B mov [eax+0x08], edi
        goto loc_00758E52;  // 00758E4E jmp 0x00758E52
    }
    c.eax = 0u;  // 00758E50 xor eax, eax
loc_00758E52:
    Push(c, 0x0u);  // 00758E52 push 0x00
    Push(c, c.eax);  // 00758E54 push eax
    Push(c, c.edi);  // 00758E55 push edi
    Push(c, 0x0u);  // 00758E56 push 0x00
    Push(c, 0x0u);  // 00758E58 push 0x00
    Push(c, 0x0u);  // 00758E5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758E62);  // 00758E5C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00758E62 add esp, 0x18
    Push(c, 0x81E5F4u);  // 00758E65 push 0x81E5F4
    c.ecx = c.esp + 0x18u;  // 00758E6A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758E73);  // 00758E6E call 0x0011EB50
    Push(c, 0x1u);  // 00758E73 push 0x01
    Push(c, 0x0u);  // 00758E75 push 0x00
    Push(c, 0x0u);  // 00758E77 push 0x00
    c.eax = c.esp + 0x20u;  // 00758E79 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00758E7D push 0xD786B4C
    Push(c, c.eax);  // 00758E82 push eax
    W32(c.esp + 0x70u, 0xAu);  // 00758E83 mov dword ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00758E91);  // 00758E8B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758E91 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00758E94 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00758E98 mov ebp, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758E9A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758EA3);  // 00758E9E call 0x0011D640
    Push(c, c.ebp);  // 00758EA3 push ebp
    CallAt(c, R32(0x922214u), 0x00758EAA);  // 00758EA4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00758EAA add esp, 0x04
    if (c.eax != 0) {  // 00758EAF jz 0x00758EC8
        c.eax = 0xE2A210CFu;  // 00758EB1 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 00758EB6 push eax
        Push(c, c.ecx);  // 00758EB7 push ecx
        c.eax = c.esp;  // 00758EB8 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00758EBA mov [esp+0x1C], esp
        W32(c.eax, c.ebp);  // 00758EBE mov [eax], ebp
        CallAt(c, 0x0011E570, 0x00758EC5);  // 00758EC0 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00758EC5 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00758EC8 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00758ECF jz 0x00758ED6
        c.ebp = c.eax + 0x4u;  // 00758ED1 lea ebp, [eax+0x04]
        goto loc_00758ED8;  // 00758ED4 jmp 0x00758ED8
    }
    c.ebp = 0u;  // 00758ED6 xor ebp, ebp
loc_00758ED8:
    c.ecx = c.esp + 0x14u;  // 00758ED8 lea ecx, [esp+0x14]
    Push(c, 0x82011Cu);  // 00758EDC push 0x82011C
    Push(c, c.ecx);  // 00758EE1 push ecx
    CallAt(c, 0x0011D890, 0x00758EE7);  // 00758EE2 call 0x0011D890
    c.eax = R32(c.eax);  // 00758EE7 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 00758EE9 mov ecx, [ebp]
    Push(c, c.eax);  // 00758EEC push eax
    Push(c, c.ecx);  // 00758EED push ecx
    CallAt(c, R32(0x9221A4u), 0x00758EF4);  // 00758EEE call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00758EF4 add esp, 0x10
    Push(c, 0x82010Cu);  // 00758EF7 push 0x82010C
    c.ecx = c.esp + 0x18u;  // 00758EFC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758F05);  // 00758F00 call 0x0011EB50
    Push(c, 0x0u);  // 00758F05 push 0x00
    Push(c, 0x0u);  // 00758F07 push 0x00
    Push(c, 0x0u);  // 00758F09 push 0x00
    c.edx = c.esp + 0x20u;  // 00758F0B lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00758F0F push 0xD786B4C
    Push(c, c.edx);  // 00758F14 push edx
    W32(c.esp + 0x70u, 0xBu);  // 00758F15 mov dword ptr [esp+0x70], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00758F23);  // 00758F1D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758F23 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00758F26 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00758F2A mov ebp, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00758F2C mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758F35);  // 00758F30 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00758F35 push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 00758F3A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758F43);  // 00758F3E call 0x0011EB50
    Push(c, 0x0u);  // 00758F43 push 0x00
    Push(c, 0x0u);  // 00758F45 push 0x00
    Push(c, 0x0u);  // 00758F47 push 0x00
    c.eax = c.esp + 0x20u;  // 00758F49 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00758F4D push eax
    Push(c, c.ebp);  // 00758F4E push ebp
    W32(c.esp + 0x70u, 0xCu);  // 00758F4F mov dword ptr [esp+0x70], 0x0C
    CallAt(c, R32(0x9221DCu), 0x00758F5D);  // 00758F57 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00758F5D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00758F60 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00758F64 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758F6D);  // 00758F68 call 0x0011D640
    Push(c, 0x3F800000u);  // 00758F6D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00758F77);  // 00758F72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00758F77 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00758F7A push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00758F7F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00758F88);  // 00758F83 call 0x0011EB50
    Push(c, 0x0u);  // 00758F88 push 0x00
    Push(c, 0x0u);  // 00758F8A push 0x00
    Push(c, 0xBD1FE198u);  // 00758F8C push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 00758F91 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00758F95 push ecx
    Push(c, c.ebp);  // 00758F96 push ebp
    W32(c.esp + 0x70u, 0xDu);  // 00758F97 mov dword ptr [esp+0x70], 0x0D
    CallAt(c, R32(0x9221DCu), 0x00758FA5);  // 00758F9F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00758FA5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00758FA8 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00758FAC mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00758FB5);  // 00758FB0 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 00758FB5 lea edx, [esp+0x3C]
    Push(c, c.ebp);  // 00758FB9 push ebp
    Push(c, c.edx);  // 00758FBA push edx
    CallAt(c, R32(0x922B20u), 0x00758FC1);  // 00758FBB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00758FC1 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00758FC3 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00758FC7 mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 00758FCA push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 00758FCF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00758FD3 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00758FD4 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00758FD8 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00758FDB push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00758FE0 push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 00758FE5 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x00758FEF);  // 00758FE9 call [0x00922444]
    Push(c, 0x3E800000u);  // 00758FEF push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00758FF9);  // 00758FF4 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00758FF9 add esp, 0x1C
    Push(c, 0x8200FCu);  // 00758FFC push 0x8200FC
    c.ecx = c.esp + 0x18u;  // 00759001 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075900A);  // 00759005 call 0x0011EB50
    Push(c, 0x0u);  // 0075900A push 0x00
    Push(c, 0x0u);  // 0075900C push 0x00
    Push(c, 0x0u);  // 0075900E push 0x00
    c.edx = c.esp + 0x20u;  // 00759010 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00759014 push 0xD786B4C
    Push(c, c.edx);  // 00759019 push edx
    W32(c.esp + 0x70u, 0xEu);  // 0075901A mov dword ptr [esp+0x70], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00759028);  // 00759022 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00759028 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0075902B lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0075902F mov ebp, eax
    W32(c.esp + 0x5Cu, c.esi);  // 00759031 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0075903A);  // 00759035 call 0x0011D640
    Push(c, 0x81EAA4u);  // 0075903A push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 0075903F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759048);  // 00759043 call 0x0011EB50
    Push(c, 0x0u);  // 00759048 push 0x00
    Push(c, 0x0u);  // 0075904A push 0x00
    Push(c, 0x0u);  // 0075904C push 0x00
    c.eax = c.esp + 0x20u;  // 0075904E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00759052 push eax
    Push(c, c.ebp);  // 00759053 push ebp
    W32(c.esp + 0x70u, 0xFu);  // 00759054 mov dword ptr [esp+0x70], 0x0F
    CallAt(c, R32(0x9221DCu), 0x00759062);  // 0075905C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759062 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759065 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759069 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759072);  // 0075906D call 0x0011D640
    Push(c, 0x3F800000u);  // 00759072 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075907C);  // 00759077 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0075907C add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 0075907F push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00759084 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075908D);  // 00759088 call 0x0011EB50
    Push(c, 0x0u);  // 0075908D push 0x00
    Push(c, 0x0u);  // 0075908F push 0x00
    Push(c, 0xBD1FE198u);  // 00759091 push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 00759096 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075909A push ecx
    Push(c, c.ebp);  // 0075909B push ebp
    W32(c.esp + 0x70u, 0x10u);  // 0075909C mov dword ptr [esp+0x70], 0x10
    CallAt(c, R32(0x9221DCu), 0x007590AA);  // 007590A4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007590AA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007590AD lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 007590B1 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x007590BA);  // 007590B5 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 007590BA lea edx, [esp+0x3C]
    Push(c, c.ebp);  // 007590BE push ebp
    Push(c, c.edx);  // 007590BF push edx
    CallAt(c, R32(0x922B20u), 0x007590C6);  // 007590C0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007590C6 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 007590C8 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007590CC mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 007590CF push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 007590D4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007590D8 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007590D9 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 007590DD mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 007590E0 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007590E5 push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 007590EA mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x007590F4);  // 007590EE call [0x00922444]
    c.edx = c.esp + 0x54u;  // 007590F4 lea edx, [esp+0x54]
    Push(c, c.edi);  // 007590F8 push edi
    Push(c, c.edx);  // 007590F9 push edx
    CallAt(c, R32(0x922B20u), 0x00759100);  // 007590FA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00759100 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00759102 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00759106 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00759109 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0075910D mov eax, [eax+0x08]
    Push(c, c.edi);  // 00759110 push edi
    W32(c.esp + 0x50u, c.eax);  // 00759111 mov [esp+0x50], eax
    CallAt(c, R32(0x922B90u), 0x0075911B);  // 00759115 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0075911B add eax, 0x32
    W32(c.esp + 0x38u, c.eax);  // 0075911E mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00759122 fild [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 00759126 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0075912A push ecx
    FstpF(c, c.esp + 0x3Cu);  // 0075912B fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0075912F mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00759133 push edx
    Push(c, c.edi);  // 00759134 push edi
    CallAt(c, R32(0x922558u), 0x0075913B);  // 00759135 call [0x00922558]
    c.eax = R32(0x922030u);  // 0075913B mov eax, [0x00922030]
    c.esp = c.esp + 0x30u;  // 00759140 add esp, 0x30
    if (c.eax != 0) {  // 00759145 jz 0x0075914C
        c.ebp = c.eax + 0x4u;  // 00759147 lea ebp, [eax+0x04]
        goto loc_0075914E;  // 0075914A jmp 0x0075914E
    }
    c.ebp = 0u;  // 0075914C xor ebp, ebp
loc_0075914E:
    LoadSS(c, 0, R32(0x83EBF4u));  // 0075914E movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 00759156 push ecx
    c.eax = c.esp;  // 00759157 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00759159 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0075915D push ecx
    W32(c.eax, 0x3u);  // 0075915E mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 00759164 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00759166 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0075916A movss [eax], xmm0
    c.eax = c.esp + 0x44u;  // 0075916E lea eax, [esp+0x44]
    Push(c, c.edi);  // 00759172 push edi
    Push(c, c.eax);  // 00759173 push eax
    CallAt(c, R32(0x922B20u), 0x0075917A);  // 00759174 call [0x00922B20]
    c.edx = R32(c.eax);  // 0075917A mov edx, [eax]
    Push(c, c.ecx);  // 0075917C push ecx
    c.ecx = c.esp;  // 0075917D mov ecx, esp
    W32(c.ecx, c.edx);  // 0075917F mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00759181 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00759184 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00759187 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0075918A push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0075918B mov [ecx+0x08], eax
    c.ecx = R32(c.ebp);  // 0075918E mov ecx, [ebp]
    c.eax = c.esp;  // 00759191 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00759193 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00759197 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x0075919E);  // 00759199 call 0x007450E0
    c.eax = R32(0x922030u);  // 0075919E mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007591A3 add esp, 0x18
    if (c.eax != 0) {  // 007591A8 jz 0x007591AF
        c.eax = c.eax + 0x4u;  // 007591AA add eax, 0x04
        goto loc_007591B1;  // 007591AD jmp 0x007591B1
    }
    c.eax = 0u;  // 007591AF xor eax, eax
loc_007591B1:
    c.eax = R32(c.eax);  // 007591B1 mov eax, [eax]
    Push(c, 0x8B33DE19u);  // 007591B3 push 0x8B33DE19
    Push(c, c.eax);  // 007591B8 push eax
    CallAt(c, R32(0x9221A4u), 0x007591BF);  // 007591B9 call [0x009221A4]
    Push(c, 0x3E800000u);  // 007591BF push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007591C9);  // 007591C4 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 007591C9 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x9B4u);  // 007591CE mov ecx, [eax+0x9B4]
    c.esp = c.esp + 0xCu;  // 007591D4 add esp, 0x0C
    if (c.ecx != 0x1u) goto loc_00759398;  // 007591DA jnz 0x00759398
    Push(c, 0x81EC50u);  // 007591E0 push 0x81EC50
    c.ecx = c.esp + 0x18u;  // 007591E5 lea ecx, [esp+0x18]
    W32(c.eax + 0x9B4u, 0x2u);  // 007591E9 mov dword ptr [eax+0x9B4], 0x02
    CallAt(c, 0x0011EB50, 0x007591F8);  // 007591F3 call 0x0011EB50
    Push(c, 0x0u);  // 007591F8 push 0x00
    Push(c, 0x0u);  // 007591FA push 0x00
    Push(c, 0x0u);  // 007591FC push 0x00
    c.edx = c.esp + 0x20u;  // 007591FE lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00759202 push 0xD786B4C
    Push(c, c.edx);  // 00759207 push edx
    W32(c.esp + 0x70u, 0x11u);  // 00759208 mov dword ptr [esp+0x70], 0x11
    CallAt(c, R32(0x9221C4u), 0x00759216);  // 00759210 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00759216 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759219 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0075921D mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 0075921F mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759228);  // 00759223 call 0x0011D640
    Push(c, 0x81EAA4u);  // 00759228 push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 0075922D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759236);  // 00759231 call 0x0011EB50
    Push(c, 0x0u);  // 00759236 push 0x00
    Push(c, 0x0u);  // 00759238 push 0x00
    Push(c, 0x0u);  // 0075923A push 0x00
    c.eax = c.esp + 0x20u;  // 0075923C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00759240 push eax
    Push(c, c.edi);  // 00759241 push edi
    W32(c.esp + 0x70u, 0x12u);  // 00759242 mov dword ptr [esp+0x70], 0x12
    CallAt(c, R32(0x9221DCu), 0x00759250);  // 0075924A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759250 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759253 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759257 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759260);  // 0075925B call 0x0011D640
    Push(c, 0x3F800000u);  // 00759260 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075926A);  // 00759265 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0075926A add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 0075926D push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00759272 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075927B);  // 00759276 call 0x0011EB50
    Push(c, 0x0u);  // 0075927B push 0x00
    Push(c, 0x0u);  // 0075927D push 0x00
    Push(c, 0xBD1FE198u);  // 0075927F push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 00759284 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759288 push ecx
    Push(c, c.edi);  // 00759289 push edi
    W32(c.esp + 0x70u, 0x13u);  // 0075928A mov dword ptr [esp+0x70], 0x13
    CallAt(c, R32(0x9221DCu), 0x00759298);  // 00759292 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759298 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0075929B lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 0075929F mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x007592A8);  // 007592A3 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 007592A8 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 007592AC push edi
    Push(c, c.edx);  // 007592AD push edx
    CallAt(c, R32(0x922B20u), 0x007592B4);  // 007592AE call [0x00922B20]
    c.ecx = R32(c.eax);  // 007592B4 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 007592B6 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007592BA mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 007592BD push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 007592C2 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007592C6 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007592C7 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 007592CB mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 007592CE push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007592D3 push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 007592D8 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x007592E2);  // 007592DC call [0x00922444]
    c.edx = c.esp + 0x54u;  // 007592E2 lea edx, [esp+0x54]
    Push(c, c.ebx);  // 007592E6 push ebx
    Push(c, c.edx);  // 007592E7 push edx
    CallAt(c, R32(0x922B20u), 0x007592EE);  // 007592E8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007592EE mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 007592F0 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 007592F4 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 007592F7 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 007592FB mov eax, [eax+0x08]
    Push(c, c.ebx);  // 007592FE push ebx
    W32(c.esp + 0x50u, c.eax);  // 007592FF mov [esp+0x50], eax
    CallAt(c, R32(0x922B90u), 0x00759309);  // 00759303 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00759309 add eax, 0x32
    W32(c.esp + 0x38u, c.eax);  // 0075930C mov [esp+0x38], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00759310 fild [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 00759314 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00759318 push ecx
    FstpF(c, c.esp + 0x3Cu);  // 00759319 fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0075931D mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00759321 push edx
    Push(c, c.ebx);  // 00759322 push ebx
    CallAt(c, R32(0x922558u), 0x00759329);  // 00759323 call [0x00922558]
    c.eax = R32(0x922030u);  // 00759329 mov eax, [0x00922030]
    c.esp = c.esp + 0x30u;  // 0075932E add esp, 0x30
    if (c.eax != 0) {  // 00759333 jz 0x0075933A
        c.edi = c.eax + 0x4u;  // 00759335 lea edi, [eax+0x04]
        goto loc_0075933C;  // 00759338 jmp 0x0075933C
    }
    c.edi = 0u;  // 0075933A xor edi, edi
loc_0075933C:
    LoadSS(c, 0, R32(0x83EBF4u));  // 0075933C movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 00759344 push ecx
    c.eax = c.esp;  // 00759345 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00759347 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0075934B push ecx
    W32(c.eax, 0x3u);  // 0075934C mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 00759352 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00759354 mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00759358 movss [eax], xmm0
    c.eax = c.esp + 0x44u;  // 0075935C lea eax, [esp+0x44]
    Push(c, c.ebx);  // 00759360 push ebx
    Push(c, c.eax);  // 00759361 push eax
    CallAt(c, R32(0x922B20u), 0x00759368);  // 00759362 call [0x00922B20]
    c.edx = R32(c.eax);  // 00759368 mov edx, [eax]
    Push(c, c.ecx);  // 0075936A push ecx
    c.ecx = c.esp;  // 0075936B mov ecx, esp
    W32(c.ecx, c.edx);  // 0075936D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0075936F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00759372 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00759375 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00759378 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00759379 mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 0075937C mov ecx, [edi]
    c.eax = c.esp;  // 0075937E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00759380 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00759384 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x0075938B);  // 00759386 call 0x007450E0
    Push(c, 0x3E800000u);  // 0075938B push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00759395);  // 00759390 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00759395 add esp, 0x1C
loc_00759398:
    Push(c, 0x8200ECu);  // 00759398 push 0x8200EC
    c.ecx = c.esp + 0x18u;  // 0075939D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007593A6);  // 007593A1 call 0x0011EB50
    Push(c, 0x0u);  // 007593A6 push 0x00
    Push(c, 0x0u);  // 007593A8 push 0x00
    Push(c, 0x0u);  // 007593AA push 0x00
    c.edx = c.esp + 0x20u;  // 007593AC lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007593B0 push 0xD786B4C
    Push(c, c.edx);  // 007593B5 push edx
    W32(c.esp + 0x70u, 0x14u);  // 007593B6 mov dword ptr [esp+0x70], 0x14
    CallAt(c, R32(0x9221C4u), 0x007593C4);  // 007593BE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007593C4 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007593C7 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 007593CB mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 007593CD mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x007593D6);  // 007593D1 call 0x0011D640
    Push(c, 0x81EAA4u);  // 007593D6 push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 007593DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007593E4);  // 007593DF call 0x0011EB50
    Push(c, 0x0u);  // 007593E4 push 0x00
    Push(c, 0x0u);  // 007593E6 push 0x00
    Push(c, 0x0u);  // 007593E8 push 0x00
    c.eax = c.esp + 0x20u;  // 007593EA lea eax, [esp+0x20]
    Push(c, c.eax);  // 007593EE push eax
    Push(c, c.edi);  // 007593EF push edi
    W32(c.esp + 0x70u, 0x15u);  // 007593F0 mov dword ptr [esp+0x70], 0x15
    CallAt(c, R32(0x9221DCu), 0x007593FE);  // 007593F8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007593FE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759401 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759405 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0075940E);  // 00759409 call 0x0011D640
    Push(c, 0x3F800000u);  // 0075940E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00759418);  // 00759413 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00759418 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 0075941B push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00759420 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759429);  // 00759424 call 0x0011EB50
    Push(c, 0x0u);  // 00759429 push 0x00
    Push(c, 0x0u);  // 0075942B push 0x00
    Push(c, 0xBD1FE198u);  // 0075942D push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 00759432 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759436 push ecx
    Push(c, c.edi);  // 00759437 push edi
    W32(c.esp + 0x70u, 0x16u);  // 00759438 mov dword ptr [esp+0x70], 0x16
    CallAt(c, R32(0x9221DCu), 0x00759446);  // 00759440 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759446 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759449 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 0075944D mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759456);  // 00759451 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 00759456 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0075945A push edi
    Push(c, c.edx);  // 0075945B push edx
    CallAt(c, R32(0x922B20u), 0x00759462);  // 0075945C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00759462 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00759464 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00759468 mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 0075946B push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 00759470 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00759474 push ecx
    W32(c.esp + 0x38u, c.edx);  // 00759475 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00759479 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0075947C push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00759481 push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 00759486 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x00759490);  // 0075948A call [0x00922444]
    Push(c, 0x3E800000u);  // 00759490 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0075949A);  // 00759495 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0075949A add esp, 0x1C
    Push(c, 0x8200DCu);  // 0075949D push 0x8200DC
    c.ecx = c.esp + 0x18u;  // 007594A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007594AB);  // 007594A6 call 0x0011EB50
    Push(c, 0x0u);  // 007594AB push 0x00
    Push(c, 0x0u);  // 007594AD push 0x00
    Push(c, 0x0u);  // 007594AF push 0x00
    W32(c.esp + 0x68u, 0x17u);  // 007594B1 mov dword ptr [esp+0x68], 0x17
    Push(c, 0xD786B4Cu);  // 007594B9 push 0xD786B4C
    c.edx = c.esp + 0x24u;  // 007594BE lea edx, [esp+0x24]
    Push(c, c.edx);  // 007594C2 push edx
    CallAt(c, R32(0x9221C4u), 0x007594C9);  // 007594C3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007594C9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007594CC lea ecx, [esp+0x14]
    c.edi = c.eax;  // 007594D0 mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 007594D2 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x007594DB);  // 007594D6 call 0x0011D640
    Push(c, 0x81EAA4u);  // 007594DB push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 007594E0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007594E9);  // 007594E4 call 0x0011EB50
    Push(c, 0x0u);  // 007594E9 push 0x00
    Push(c, 0x0u);  // 007594EB push 0x00
    Push(c, 0x0u);  // 007594ED push 0x00
    c.eax = c.esp + 0x20u;  // 007594EF lea eax, [esp+0x20]
    Push(c, c.eax);  // 007594F3 push eax
    Push(c, c.edi);  // 007594F4 push edi
    W32(c.esp + 0x70u, 0x18u);  // 007594F5 mov dword ptr [esp+0x70], 0x18
    CallAt(c, R32(0x9221DCu), 0x00759503);  // 007594FD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759503 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759506 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 0075950A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759513);  // 0075950E call 0x0011D640
    Push(c, 0x3F800000u);  // 00759513 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075951D);  // 00759518 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0075951D add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00759520 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 00759525 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075952E);  // 00759529 call 0x0011EB50
    Push(c, 0x0u);  // 0075952E push 0x00
    Push(c, 0x0u);  // 00759530 push 0x00
    Push(c, 0xBD1FE198u);  // 00759532 push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 00759537 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075953B push ecx
    Push(c, c.edi);  // 0075953C push edi
    W32(c.esp + 0x70u, 0x19u);  // 0075953D mov dword ptr [esp+0x70], 0x19
    CallAt(c, R32(0x9221DCu), 0x0075954B);  // 00759545 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0075954B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0075954E lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759552 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0075955B);  // 00759556 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 0075955B lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0075955F push edi
    Push(c, c.edx);  // 00759560 push edx
    CallAt(c, R32(0x922B20u), 0x00759567);  // 00759561 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00759567 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00759569 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075956D mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 00759570 push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 00759575 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00759579 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0075957A mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0075957E mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00759581 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 00759586 push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 0075958B mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x00759595);  // 0075958F call [0x00922444]
    Push(c, 0x3E800000u);  // 00759595 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0075959F);  // 0075959A call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0075959F add esp, 0x1C
    Push(c, 0x8200CCu);  // 007595A2 push 0x8200CC
    c.ecx = c.esp + 0x18u;  // 007595A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007595B0);  // 007595AB call 0x0011EB50
    Push(c, 0x0u);  // 007595B0 push 0x00
    Push(c, 0x0u);  // 007595B2 push 0x00
    Push(c, 0x0u);  // 007595B4 push 0x00
    c.edx = c.esp + 0x20u;  // 007595B6 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007595BA push 0xD786B4C
    Push(c, c.edx);  // 007595BF push edx
    W32(c.esp + 0x70u, 0x1Au);  // 007595C0 mov dword ptr [esp+0x70], 0x1A
    CallAt(c, R32(0x9221C4u), 0x007595CE);  // 007595C8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007595CE add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007595D1 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 007595D5 mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 007595D7 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x007595E0);  // 007595DB call 0x0011D640
    Push(c, 0x81EAA4u);  // 007595E0 push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 007595E5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007595EE);  // 007595E9 call 0x0011EB50
    Push(c, 0x0u);  // 007595EE push 0x00
    Push(c, 0x0u);  // 007595F0 push 0x00
    Push(c, 0x0u);  // 007595F2 push 0x00
    c.eax = c.esp + 0x20u;  // 007595F4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007595F8 push eax
    Push(c, c.edi);  // 007595F9 push edi
    W32(c.esp + 0x70u, 0x1Bu);  // 007595FA mov dword ptr [esp+0x70], 0x1B
    CallAt(c, R32(0x9221DCu), 0x00759608);  // 00759602 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759608 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0075960B lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 0075960F mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759618);  // 00759613 call 0x0011D640
    Push(c, 0x3F800000u);  // 00759618 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00759622);  // 0075961D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00759622 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00759625 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 0075962A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759633);  // 0075962E call 0x0011EB50
    Push(c, 0x0u);  // 00759633 push 0x00
    Push(c, 0x0u);  // 00759635 push 0x00
    Push(c, 0xBD1FE198u);  // 00759637 push 0xBD1FE198
    c.ecx = c.esp + 0x20u;  // 0075963C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00759640 push ecx
    Push(c, c.edi);  // 00759641 push edi
    W32(c.esp + 0x70u, 0x1Cu);  // 00759642 mov dword ptr [esp+0x70], 0x1C
    CallAt(c, R32(0x9221DCu), 0x00759650);  // 0075964A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759650 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759653 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759657 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759660);  // 0075965B call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 00759660 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 00759664 push edi
    Push(c, c.edx);  // 00759665 push edx
    CallAt(c, R32(0x922B20u), 0x0075966C);  // 00759666 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075966C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0075966E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00759672 mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 00759675 push 0x453B8000
    c.ecx = c.esp + 0x30u;  // 0075967A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0075967E push ecx
    W32(c.esp + 0x38u, c.edx);  // 0075967F mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00759683 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00759686 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 0075968B push 0x3F0CCCCD
    W32(c.esp + 0x44u, c.eax);  // 00759690 mov [esp+0x44], eax
    CallAt(c, R32(0x922444u), 0x0075969A);  // 00759694 call [0x00922444]
    Push(c, 0x3E800000u);  // 0075969A push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007596A4);  // 0075969F call 0x0011E4F0
    c.edx = R32(0x922030u);  // 007596A4 mov edx, [0x00922030]
    W8(c.edx + 0x958u, uint8_t(0x1u));  // 007596AA mov byte ptr [edx+0x958], 0x01
    c.eax = R32(0x922030u);  // 007596B1 mov eax, [0x00922030]
    c.esp = c.esp + 0x1Cu;  // 007596B6 add esp, 0x1C
    if (c.eax != 0) {  // 007596BB jz 0x007596C2
        c.eax = c.eax + 0x4u;  // 007596BD add eax, 0x04
        goto loc_007596C4;  // 007596C0 jmp 0x007596C4
    }
    c.eax = 0u;  // 007596C2 xor eax, eax
loc_007596C4:
    c.eax = R32(c.eax);  // 007596C4 mov eax, [eax]
    Push(c, 0x99535DCFu);  // 007596C6 push 0x99535DCF
    Push(c, c.eax);  // 007596CB push eax
    CallAt(c, R32(0x9221A4u), 0x007596D2);  // 007596CC call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007596D2 add esp, 0x08
    Push(c, 0x8200BCu);  // 007596D5 push 0x8200BC
    c.ecx = c.esp + 0x18u;  // 007596DA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007596E3);  // 007596DE call 0x0011EB50
    Push(c, 0x0u);  // 007596E3 push 0x00
    Push(c, 0x0u);  // 007596E5 push 0x00
    Push(c, 0x0u);  // 007596E7 push 0x00
    c.eax = c.esp + 0x20u;  // 007596E9 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007596ED push 0xD786B4C
    Push(c, c.eax);  // 007596F2 push eax
    W32(c.esp + 0x70u, 0x1Du);  // 007596F3 mov dword ptr [esp+0x70], 0x1D
    CallAt(c, R32(0x9221C4u), 0x00759701);  // 007596FB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00759701 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759704 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00759708 mov edi, eax
    W32(c.esp + 0x5Cu, c.esi);  // 0075970A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759713);  // 0075970E call 0x0011D640
    Push(c, 0x81EAA4u);  // 00759713 push 0x81EAA4
    c.ecx = c.esp + 0x18u;  // 00759718 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759721);  // 0075971C call 0x0011EB50
    Push(c, 0x0u);  // 00759721 push 0x00
    Push(c, 0x0u);  // 00759723 push 0x00
    Push(c, 0x0u);  // 00759725 push 0x00
    c.ecx = c.esp + 0x20u;  // 00759727 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075972B push ecx
    Push(c, c.edi);  // 0075972C push edi
    W32(c.esp + 0x70u, 0x1Eu);  // 0075972D mov dword ptr [esp+0x70], 0x1E
    CallAt(c, R32(0x9221DCu), 0x0075973B);  // 00759735 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0075973B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0075973E lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 00759742 mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x0075974B);  // 00759746 call 0x0011D640
    Push(c, 0x3F800000u);  // 0075974B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00759755);  // 00759750 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00759755 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00759758 push 0x7F7C7C
    c.ecx = c.esp + 0x18u;  // 0075975D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00759766);  // 00759761 call 0x0011EB50
    Push(c, 0x0u);  // 00759766 push 0x00
    Push(c, 0x0u);  // 00759768 push 0x00
    Push(c, 0xBD1FE198u);  // 0075976A push 0xBD1FE198
    c.edx = c.esp + 0x20u;  // 0075976F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00759773 push edx
    Push(c, c.edi);  // 00759774 push edi
    W32(c.esp + 0x70u, 0x1Fu);  // 00759775 mov dword ptr [esp+0x70], 0x1F
    CallAt(c, R32(0x9221DCu), 0x00759783);  // 0075977D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00759783 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00759786 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.esi);  // 0075978A mov [esp+0x5C], esi
    CallAt(c, 0x0011D640, 0x00759793);  // 0075978E call 0x0011D640
    c.eax = c.esp + 0x48u;  // 00759793 lea eax, [esp+0x48]
    Push(c, c.edi);  // 00759797 push edi
    Push(c, c.eax);  // 00759798 push eax
    CallAt(c, R32(0x922B20u), 0x0075979F);  // 00759799 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075979F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 007597A1 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 007597A5 mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 007597A8 push 0x453B8000
    c.ecx = c.esp + 0x3Cu;  // 007597AD lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007597B1 push ecx
    W32(c.esp + 0x44u, c.edx);  // 007597B2 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 007597B6 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 007597B9 push 0x40400000
    Push(c, 0x3F0CCCCDu);  // 007597BE push 0x3F0CCCCD
    W32(c.esp + 0x50u, c.eax);  // 007597C3 mov [esp+0x50], eax
    CallAt(c, R32(0x922444u), 0x007597CD);  // 007597C7 call [0x00922444]
    Push(c, 0x3E800000u);  // 007597CD push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007597D7);  // 007597D2 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x70u);  // 007597D7 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x1Cu;  // 007597DB add esp, 0x1C
    c.edi = Pop(c);  // 007597DE pop edi
    c.esi = Pop(c);  // 007597DF pop esi
    W32(c.fs_base, c.ecx);  // 007597E0 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 007597E7 pop ebp
    c.ebx = Pop(c);  // 007597E8 pop ebx
    c.esp = c.esp + 0x50u;  // 007597E9 add esp, 0x50
    return Ret(c);  // 007597EC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00746600) { decomp::BroLvl_eiledorf_GetEntArray_WaitTill_bridge_sherman3(ctx); }
DECOMP_FUNC(0074D970) { decomp::BroLvl_eilendorf_Event14Intro(ctx); }
DECOMP_FUNC(00753F00) { decomp::BroLvl_eilendorf_NorthTrenchChains(ctx); }
DECOMP_FUNC(00756500) { decomp::BroLvl_eilendorf_RightBranch(ctx); }
DECOMP_FUNC(007573D0) { decomp::BroLvl_eilendorf_SetupFv1(ctx); }
DECOMP_FUNC(007589F0) { decomp::BroLvl_eiledorf_GetEntArray_SetHealth_bridge_sherman1(ctx); }
