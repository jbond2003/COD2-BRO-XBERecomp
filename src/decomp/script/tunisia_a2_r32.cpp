// script / TUNISIA mission section, agent 2 round 32: tunisia level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_Event3Event4Spots (004BD670): calls the script interface's GScr_GetEntArray ("event4_panzer_1_spot"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_panzerIV_desert_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("event4_panzer_2_spot"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_panzerIV_desert_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("event3_flak2_spot"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("flak88_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("m13_dead_01"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("m13_dead_02"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("m13_dead_03"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("m13_dead_04"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetEntArray ("m13_dead_05"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_m13_d1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_Spawn ("script_model"), the script interface's GScr_SetModel ("v_stuart_d1"), the script interface's ScrEnt_SetAngles, the script interface's GScr_Spawn ("script_model"), the script interface's GScr_SetModel ("flak88_d1"), the script interface's ScrEnt_SetAngles; in an SEH frame, its script strings released
void BroLvl_tunisia_Event3Event4Spots(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BD670 push 0xFFFFFFFF
    Push(c, 0x343D64u);  // 004BD672 push 0x343D64
    c.eax = R32(c.fs_base);  // 004BD677 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BD67D push eax
    W32(c.fs_base, c.esp);  // 004BD67E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004BD685 sub esp, 0x1C
    Push(c, c.ebx);  // 004BD688 push ebx
    Push(c, c.esi);  // 004BD689 push esi
    Push(c, c.edi);  // 004BD68A push edi
    Push(c, 0x7FDE78u);  // 004BD68B push 0x7FDE78
    c.ecx = c.esp + 0x10u;  // 004BD690 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BD699);  // 004BD694 call 0x0011EB50
    Push(c, 0x0u);  // 004BD699 push 0x00
    Push(c, 0x0u);  // 004BD69B push 0x00
    Push(c, 0x0u);  // 004BD69D push 0x00
    c.eax = c.esp + 0x18u;  // 004BD69F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BD6A3 push 0xD786B4C
    Push(c, c.eax);  // 004BD6A8 push eax
    W32(c.esp + 0x44u, 0x0u);  // 004BD6A9 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BD6B7);  // 004BD6B1 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004BD6B7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004BD6BA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BD6BD lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BD6C1 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 004BD6C3 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BD6CC);  // 004BD6C7 call 0x0011D640
    Push(c, c.edi);  // 004BD6CC push edi
    CallAt(c, R32(0x922214u), 0x004BD6D3);  // 004BD6CD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD6D3 add esp, 0x04
    if (c.eax != 0) {  // 004BD6D8 jz 0x004BD795
        Push(c, 0x83AB98u);  // 004BD6DE push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BD6E3 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD6EC);  // 004BD6E7 call 0x0011EB50
        c.ecx = c.esp + 0x1Cu;  // 004BD6EC lea ecx, [esp+0x1C]
        Push(c, c.edi);  // 004BD6F0 push edi
        Push(c, c.ecx);  // 004BD6F1 push ecx
        W32(c.esp + 0x38u, 0x1u);  // 004BD6F2 mov dword ptr [esp+0x38], 0x01
        CallAt(c, R32(0x922B20u), 0x004BD700);  // 004BD6FA call [0x00922B20]
        c.edx = R32(c.eax);  // 004BD700 mov edx, [eax]
        W32(c.esp + 0x18u, c.edx);  // 004BD702 mov [esp+0x18], edx
        c.ecx = R32(c.eax + 0x4u);  // 004BD706 mov ecx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 004BD709 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x8u);  // 004BD70D mov edx, [eax+0x08]
        Push(c, 0x0u);  // 004BD710 push 0x00
        c.eax = c.esp + 0x1Cu;  // 004BD712 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004BD716 push eax
        c.ecx = c.esp + 0x1Cu;  // 004BD717 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BD71B push ecx
        W32(c.esp + 0x2Cu, c.edx);  // 004BD71C mov [esp+0x2C], edx
        CallAt(c, R32(0x9222F0u), 0x004BD726);  // 004BD720 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BD726 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BD729 lea ecx, [esp+0x0C]
        c.ebx = c.eax;  // 004BD72D mov ebx, eax
        W32(c.esp + 0x30u, c.esi);  // 004BD72F mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD738);  // 004BD733 call 0x0011D640
        Push(c, 0x7FDE60u);  // 004BD738 push 0x7FDE60
        c.ecx = c.esp + 0x10u;  // 004BD73D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD746);  // 004BD741 call 0x0011EB50
        Push(c, 0x0u);  // 004BD746 push 0x00
        c.edx = c.esp + 0x10u;  // 004BD748 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004BD74C push edx
        Push(c, c.ebx);  // 004BD74D push ebx
        W32(c.esp + 0x3Cu, 0x2u);  // 004BD74E mov dword ptr [esp+0x3C], 0x02
        CallAt(c, R32(0x922548u), 0x004BD75C);  // 004BD756 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BD75C add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BD75F lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BD763 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD76C);  // 004BD767 call 0x0011D640
        c.eax = c.esp + 0x1Cu;  // 004BD76C lea eax, [esp+0x1C]
        Push(c, c.edi);  // 004BD770 push edi
        Push(c, c.eax);  // 004BD771 push eax
        CallAt(c, R32(0x922BA0u), 0x004BD778);  // 004BD772 call [0x00922BA0]
        c.edx = R32(c.eax);  // 004BD778 mov edx, [eax]
        Push(c, c.ecx);  // 004BD77A push ecx
        c.ecx = c.esp;  // 004BD77B mov ecx, esp
        W32(c.ecx, c.edx);  // 004BD77D mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 004BD77F mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BD782 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 004BD785 mov [ecx+0x04], edx
        Push(c, c.ebx);  // 004BD788 push ebx
        W32(c.ecx + 0x8u, c.eax);  // 004BD789 mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BD792);  // 004BD78C call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BD792 add esp, 0x10
    }
    Push(c, 0x7FDE48u);  // 004BD795 push 0x7FDE48
    c.ecx = c.esp + 0x10u;  // 004BD79A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BD7A3);  // 004BD79E call 0x0011EB50
    Push(c, 0x0u);  // 004BD7A3 push 0x00
    Push(c, 0x0u);  // 004BD7A5 push 0x00
    Push(c, 0x0u);  // 004BD7A7 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BD7A9 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BD7AD push 0xD786B4C
    Push(c, c.ecx);  // 004BD7B2 push ecx
    W32(c.esp + 0x44u, 0x3u);  // 004BD7B3 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221C4u), 0x004BD7C1);  // 004BD7BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD7C1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BD7C4 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 004BD7C8 mov ebx, eax
    W32(c.esp + 0x30u, c.esi);  // 004BD7CA mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BD7D3);  // 004BD7CE call 0x0011D640
    Push(c, c.ebx);  // 004BD7D3 push ebx
    CallAt(c, R32(0x922214u), 0x004BD7DA);  // 004BD7D4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD7DA add esp, 0x04
    if (c.eax != 0) {  // 004BD7DF jz 0x004BD89C
        Push(c, 0x83AB98u);  // 004BD7E5 push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BD7EA lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD7F3);  // 004BD7EE call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BD7F3 lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 004BD7F7 push ebx
        Push(c, c.edx);  // 004BD7F8 push edx
        W32(c.esp + 0x38u, 0x4u);  // 004BD7F9 mov dword ptr [esp+0x38], 0x04
        CallAt(c, R32(0x922B20u), 0x004BD807);  // 004BD801 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BD807 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BD809 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BD80D mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BD810 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BD814 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BD817 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BD819 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BD81D push ecx
        c.edx = c.esp + 0x1Cu;  // 004BD81E lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BD822 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BD823 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BD82D);  // 004BD827 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BD82D add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BD830 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BD834 mov edi, eax
        W32(c.esp + 0x30u, c.esi);  // 004BD836 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD83F);  // 004BD83A call 0x0011D640
        Push(c, 0x7FDE60u);  // 004BD83F push 0x7FDE60
        c.ecx = c.esp + 0x10u;  // 004BD844 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD84D);  // 004BD848 call 0x0011EB50
        Push(c, 0x0u);  // 004BD84D push 0x00
        c.eax = c.esp + 0x10u;  // 004BD84F lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BD853 push eax
        Push(c, c.edi);  // 004BD854 push edi
        W32(c.esp + 0x3Cu, 0x5u);  // 004BD855 mov dword ptr [esp+0x3C], 0x05
        CallAt(c, R32(0x922548u), 0x004BD863);  // 004BD85D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BD863 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BD866 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BD86A mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD873);  // 004BD86E call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BD873 lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BD877 push ebx
        Push(c, c.ecx);  // 004BD878 push ecx
        CallAt(c, R32(0x922BA0u), 0x004BD87F);  // 004BD879 call [0x00922BA0]
        Push(c, c.ecx);  // 004BD87F push ecx
        c.ecx = R32(c.eax);  // 004BD880 mov ecx, [eax]
        c.edx = c.esp;  // 004BD882 mov edx, esp
        W32(c.edx, c.ecx);  // 004BD884 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BD886 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BD889 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BD88C mov [edx+0x04], ecx
        Push(c, c.edi);  // 004BD88F push edi
        W32(c.edx + 0x8u, c.eax);  // 004BD890 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BD899);  // 004BD893 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BD899 add esp, 0x10
    }
    Push(c, 0x7FDE34u);  // 004BD89C push 0x7FDE34
    c.ecx = c.esp + 0x10u;  // 004BD8A1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BD8AA);  // 004BD8A5 call 0x0011EB50
    Push(c, 0x0u);  // 004BD8AA push 0x00
    Push(c, 0x0u);  // 004BD8AC push 0x00
    Push(c, 0x0u);  // 004BD8AE push 0x00
    c.ecx = c.esp + 0x18u;  // 004BD8B0 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BD8B4 push 0xD786B4C
    Push(c, c.ecx);  // 004BD8B9 push ecx
    W32(c.esp + 0x44u, 0x6u);  // 004BD8BA mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221C4u), 0x004BD8C8);  // 004BD8C2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD8C8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BD8CB lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BD8CF mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 004BD8D1 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BD8DA);  // 004BD8D5 call 0x0011D640
    Push(c, c.edi);  // 004BD8DA push edi
    CallAt(c, R32(0x922214u), 0x004BD8E1);  // 004BD8DB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD8E1 add esp, 0x04
    if (c.eax != 0) {  // 004BD8E6 jz 0x004BD9A3
        Push(c, 0x83AB98u);  // 004BD8EC push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BD8F1 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD8FA);  // 004BD8F5 call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BD8FA lea edx, [esp+0x1C]
        Push(c, c.edi);  // 004BD8FE push edi
        Push(c, c.edx);  // 004BD8FF push edx
        W32(c.esp + 0x38u, 0x7u);  // 004BD900 mov dword ptr [esp+0x38], 0x07
        CallAt(c, R32(0x922B20u), 0x004BD90E);  // 004BD908 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BD90E mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BD910 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BD914 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BD917 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BD91B mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BD91E push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BD920 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BD924 push ecx
        c.edx = c.esp + 0x1Cu;  // 004BD925 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BD929 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BD92A mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BD934);  // 004BD92E call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BD934 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BD937 lea ecx, [esp+0x0C]
        c.ebx = c.eax;  // 004BD93B mov ebx, eax
        W32(c.esp + 0x30u, c.esi);  // 004BD93D mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD946);  // 004BD941 call 0x0011D640
        Push(c, 0x7FDE28u);  // 004BD946 push 0x7FDE28
        c.ecx = c.esp + 0x10u;  // 004BD94B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BD954);  // 004BD94F call 0x0011EB50
        Push(c, 0x0u);  // 004BD954 push 0x00
        c.eax = c.esp + 0x10u;  // 004BD956 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BD95A push eax
        Push(c, c.ebx);  // 004BD95B push ebx
        W32(c.esp + 0x3Cu, 0x8u);  // 004BD95C mov dword ptr [esp+0x3C], 0x08
        CallAt(c, R32(0x922548u), 0x004BD96A);  // 004BD964 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BD96A add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BD96D lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BD971 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BD97A);  // 004BD975 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BD97A lea ecx, [esp+0x1C]
        Push(c, c.edi);  // 004BD97E push edi
        Push(c, c.ecx);  // 004BD97F push ecx
        CallAt(c, R32(0x922BA0u), 0x004BD986);  // 004BD980 call [0x00922BA0]
        Push(c, c.ecx);  // 004BD986 push ecx
        c.ecx = R32(c.eax);  // 004BD987 mov ecx, [eax]
        c.edx = c.esp;  // 004BD989 mov edx, esp
        W32(c.edx, c.ecx);  // 004BD98B mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BD98D mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BD990 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BD993 mov [edx+0x04], ecx
        Push(c, c.ebx);  // 004BD996 push ebx
        W32(c.edx + 0x8u, c.eax);  // 004BD997 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BD9A0);  // 004BD99A call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BD9A0 add esp, 0x10
    }
    Push(c, 0x7FDE1Cu);  // 004BD9A3 push 0x7FDE1C
    c.ecx = c.esp + 0x10u;  // 004BD9A8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BD9B1);  // 004BD9AC call 0x0011EB50
    Push(c, 0x0u);  // 004BD9B1 push 0x00
    Push(c, 0x0u);  // 004BD9B3 push 0x00
    Push(c, 0x0u);  // 004BD9B5 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BD9B7 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BD9BB push 0xD786B4C
    Push(c, c.ecx);  // 004BD9C0 push ecx
    W32(c.esp + 0x44u, 0x9u);  // 004BD9C1 mov dword ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9221C4u), 0x004BD9CF);  // 004BD9C9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BD9CF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BD9D2 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BD9D6 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 004BD9D8 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BD9E1);  // 004BD9DC call 0x0011D640
    Push(c, c.edi);  // 004BD9E1 push edi
    CallAt(c, R32(0x922214u), 0x004BD9E8);  // 004BD9E2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BD9E8 add esp, 0x04
    if (c.eax != 0) {  // 004BD9ED jz 0x004BDAAA
        Push(c, 0x83AB98u);  // 004BD9F3 push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BD9F8 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDA01);  // 004BD9FC call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BDA01 lea edx, [esp+0x1C]
        Push(c, c.edi);  // 004BDA05 push edi
        Push(c, c.edx);  // 004BDA06 push edx
        W32(c.esp + 0x38u, 0xAu);  // 004BDA07 mov dword ptr [esp+0x38], 0x0A
        CallAt(c, R32(0x922B20u), 0x004BDA15);  // 004BDA0F call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BDA15 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BDA17 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BDA1B mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BDA1E mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BDA22 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BDA25 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BDA27 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BDA2B push ecx
        c.edx = c.esp + 0x1Cu;  // 004BDA2C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BDA30 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BDA31 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BDA3B);  // 004BDA35 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BDA3B add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BDA3E lea ecx, [esp+0x0C]
        c.ebx = c.eax;  // 004BDA42 mov ebx, eax
        W32(c.esp + 0x30u, c.esi);  // 004BDA44 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDA4D);  // 004BDA48 call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BDA4D push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BDA52 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDA5B);  // 004BDA56 call 0x0011EB50
        Push(c, 0x0u);  // 004BDA5B push 0x00
        c.eax = c.esp + 0x10u;  // 004BDA5D lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BDA61 push eax
        Push(c, c.ebx);  // 004BDA62 push ebx
        W32(c.esp + 0x3Cu, 0xBu);  // 004BDA63 mov dword ptr [esp+0x3C], 0x0B
        CallAt(c, R32(0x922548u), 0x004BDA71);  // 004BDA6B call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BDA71 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BDA74 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BDA78 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDA81);  // 004BDA7C call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BDA81 lea ecx, [esp+0x1C]
        Push(c, c.edi);  // 004BDA85 push edi
        Push(c, c.ecx);  // 004BDA86 push ecx
        CallAt(c, R32(0x922BA0u), 0x004BDA8D);  // 004BDA87 call [0x00922BA0]
        Push(c, c.ecx);  // 004BDA8D push ecx
        c.ecx = R32(c.eax);  // 004BDA8E mov ecx, [eax]
        c.edx = c.esp;  // 004BDA90 mov edx, esp
        W32(c.edx, c.ecx);  // 004BDA92 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BDA94 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BDA97 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BDA9A mov [edx+0x04], ecx
        Push(c, c.ebx);  // 004BDA9D push ebx
        W32(c.edx + 0x8u, c.eax);  // 004BDA9E mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BDAA7);  // 004BDAA1 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BDAA7 add esp, 0x10
    }
    Push(c, 0x7FDE10u);  // 004BDAAA push 0x7FDE10
    c.ecx = c.esp + 0x10u;  // 004BDAAF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDAB8);  // 004BDAB3 call 0x0011EB50
    Push(c, 0x0u);  // 004BDAB8 push 0x00
    Push(c, 0x0u);  // 004BDABA push 0x00
    Push(c, 0x0u);  // 004BDABC push 0x00
    c.ecx = c.esp + 0x18u;  // 004BDABE lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BDAC2 push 0xD786B4C
    Push(c, c.ecx);  // 004BDAC7 push ecx
    W32(c.esp + 0x44u, 0xCu);  // 004BDAC8 mov dword ptr [esp+0x44], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004BDAD6);  // 004BDAD0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BDAD6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BDAD9 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 004BDADD mov ebx, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDADF mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDAE8);  // 004BDAE3 call 0x0011D640
    Push(c, c.ebx);  // 004BDAE8 push ebx
    CallAt(c, R32(0x922214u), 0x004BDAEF);  // 004BDAE9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BDAEF add esp, 0x04
    if (c.eax != 0) {  // 004BDAF4 jz 0x004BDBB1
        Push(c, 0x83AB98u);  // 004BDAFA push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BDAFF lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDB08);  // 004BDB03 call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BDB08 lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDB0C push ebx
        Push(c, c.edx);  // 004BDB0D push edx
        W32(c.esp + 0x38u, 0xDu);  // 004BDB0E mov dword ptr [esp+0x38], 0x0D
        CallAt(c, R32(0x922B20u), 0x004BDB1C);  // 004BDB16 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BDB1C mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BDB1E mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BDB22 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BDB25 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BDB29 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BDB2C push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BDB2E lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BDB32 push ecx
        c.edx = c.esp + 0x1Cu;  // 004BDB33 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BDB37 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BDB38 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BDB42);  // 004BDB3C call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BDB42 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BDB45 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BDB49 mov edi, eax
        W32(c.esp + 0x30u, c.esi);  // 004BDB4B mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDB54);  // 004BDB4F call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BDB54 push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BDB59 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDB62);  // 004BDB5D call 0x0011EB50
        Push(c, 0x0u);  // 004BDB62 push 0x00
        c.eax = c.esp + 0x10u;  // 004BDB64 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BDB68 push eax
        Push(c, c.edi);  // 004BDB69 push edi
        W32(c.esp + 0x3Cu, 0xEu);  // 004BDB6A mov dword ptr [esp+0x3C], 0x0E
        CallAt(c, R32(0x922548u), 0x004BDB78);  // 004BDB72 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BDB78 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BDB7B lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BDB7F mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDB88);  // 004BDB83 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BDB88 lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDB8C push ebx
        Push(c, c.ecx);  // 004BDB8D push ecx
        CallAt(c, R32(0x922BA0u), 0x004BDB94);  // 004BDB8E call [0x00922BA0]
        Push(c, c.ecx);  // 004BDB94 push ecx
        c.ecx = R32(c.eax);  // 004BDB95 mov ecx, [eax]
        c.edx = c.esp;  // 004BDB97 mov edx, esp
        W32(c.edx, c.ecx);  // 004BDB99 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BDB9B mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BDB9E mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BDBA1 mov [edx+0x04], ecx
        Push(c, c.edi);  // 004BDBA4 push edi
        W32(c.edx + 0x8u, c.eax);  // 004BDBA5 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BDBAE);  // 004BDBA8 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BDBAE add esp, 0x10
    }
    Push(c, 0x7FDE04u);  // 004BDBB1 push 0x7FDE04
    c.ecx = c.esp + 0x10u;  // 004BDBB6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDBBF);  // 004BDBBA call 0x0011EB50
    Push(c, 0x0u);  // 004BDBBF push 0x00
    Push(c, 0x0u);  // 004BDBC1 push 0x00
    Push(c, 0x0u);  // 004BDBC3 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BDBC5 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BDBC9 push 0xD786B4C
    Push(c, c.ecx);  // 004BDBCE push ecx
    W32(c.esp + 0x44u, 0xFu);  // 004BDBCF mov dword ptr [esp+0x44], 0x0F
    CallAt(c, R32(0x9221C4u), 0x004BDBDD);  // 004BDBD7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BDBDD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BDBE0 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 004BDBE4 mov ebx, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDBE6 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDBEF);  // 004BDBEA call 0x0011D640
    Push(c, c.ebx);  // 004BDBEF push ebx
    CallAt(c, R32(0x922214u), 0x004BDBF6);  // 004BDBF0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BDBF6 add esp, 0x04
    if (c.eax != 0) {  // 004BDBFB jz 0x004BDCB8
        Push(c, 0x83AB98u);  // 004BDC01 push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BDC06 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDC0F);  // 004BDC0A call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BDC0F lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDC13 push ebx
        Push(c, c.edx);  // 004BDC14 push edx
        W32(c.esp + 0x38u, 0x10u);  // 004BDC15 mov dword ptr [esp+0x38], 0x10
        CallAt(c, R32(0x922B20u), 0x004BDC23);  // 004BDC1D call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BDC23 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BDC25 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BDC29 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BDC2C mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BDC30 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BDC33 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BDC35 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BDC39 push ecx
        c.edx = c.esp + 0x1Cu;  // 004BDC3A lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BDC3E push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BDC3F mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BDC49);  // 004BDC43 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BDC49 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BDC4C lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BDC50 mov edi, eax
        W32(c.esp + 0x30u, c.esi);  // 004BDC52 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDC5B);  // 004BDC56 call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BDC5B push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BDC60 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDC69);  // 004BDC64 call 0x0011EB50
        Push(c, 0x0u);  // 004BDC69 push 0x00
        c.eax = c.esp + 0x10u;  // 004BDC6B lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BDC6F push eax
        Push(c, c.edi);  // 004BDC70 push edi
        W32(c.esp + 0x3Cu, 0x11u);  // 004BDC71 mov dword ptr [esp+0x3C], 0x11
        CallAt(c, R32(0x922548u), 0x004BDC7F);  // 004BDC79 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BDC7F add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BDC82 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BDC86 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDC8F);  // 004BDC8A call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BDC8F lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDC93 push ebx
        Push(c, c.ecx);  // 004BDC94 push ecx
        CallAt(c, R32(0x922BA0u), 0x004BDC9B);  // 004BDC95 call [0x00922BA0]
        Push(c, c.ecx);  // 004BDC9B push ecx
        c.ecx = R32(c.eax);  // 004BDC9C mov ecx, [eax]
        c.edx = c.esp;  // 004BDC9E mov edx, esp
        W32(c.edx, c.ecx);  // 004BDCA0 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BDCA2 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BDCA5 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BDCA8 mov [edx+0x04], ecx
        Push(c, c.edi);  // 004BDCAB push edi
        W32(c.edx + 0x8u, c.eax);  // 004BDCAC mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BDCB5);  // 004BDCAF call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BDCB5 add esp, 0x10
    }
    Push(c, 0x7FDDF8u);  // 004BDCB8 push 0x7FDDF8
    c.ecx = c.esp + 0x10u;  // 004BDCBD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDCC6);  // 004BDCC1 call 0x0011EB50
    Push(c, 0x0u);  // 004BDCC6 push 0x00
    Push(c, 0x0u);  // 004BDCC8 push 0x00
    Push(c, 0x0u);  // 004BDCCA push 0x00
    c.ecx = c.esp + 0x18u;  // 004BDCCC lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BDCD0 push 0xD786B4C
    Push(c, c.ecx);  // 004BDCD5 push ecx
    W32(c.esp + 0x44u, 0x12u);  // 004BDCD6 mov dword ptr [esp+0x44], 0x12
    CallAt(c, R32(0x9221C4u), 0x004BDCE4);  // 004BDCDE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BDCE4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BDCE7 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 004BDCEB mov ebx, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDCED mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDCF6);  // 004BDCF1 call 0x0011D640
    Push(c, c.ebx);  // 004BDCF6 push ebx
    CallAt(c, R32(0x922214u), 0x004BDCFD);  // 004BDCF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BDCFD add esp, 0x04
    if (c.eax != 0) {  // 004BDD02 jz 0x004BDDBF
        Push(c, 0x83AB98u);  // 004BDD08 push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BDD0D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDD16);  // 004BDD11 call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BDD16 lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDD1A push ebx
        Push(c, c.edx);  // 004BDD1B push edx
        W32(c.esp + 0x38u, 0x13u);  // 004BDD1C mov dword ptr [esp+0x38], 0x13
        CallAt(c, R32(0x922B20u), 0x004BDD2A);  // 004BDD24 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BDD2A mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BDD2C mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BDD30 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BDD33 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BDD37 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BDD3A push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BDD3C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BDD40 push ecx
        c.edx = c.esp + 0x1Cu;  // 004BDD41 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BDD45 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BDD46 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BDD50);  // 004BDD4A call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BDD50 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BDD53 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BDD57 mov edi, eax
        W32(c.esp + 0x30u, c.esi);  // 004BDD59 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDD62);  // 004BDD5D call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BDD62 push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BDD67 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDD70);  // 004BDD6B call 0x0011EB50
        Push(c, 0x0u);  // 004BDD70 push 0x00
        c.eax = c.esp + 0x10u;  // 004BDD72 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BDD76 push eax
        Push(c, c.edi);  // 004BDD77 push edi
        W32(c.esp + 0x3Cu, 0x14u);  // 004BDD78 mov dword ptr [esp+0x3C], 0x14
        CallAt(c, R32(0x922548u), 0x004BDD86);  // 004BDD80 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BDD86 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BDD89 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BDD8D mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDD96);  // 004BDD91 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BDD96 lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDD9A push ebx
        Push(c, c.ecx);  // 004BDD9B push ecx
        CallAt(c, R32(0x922BA0u), 0x004BDDA2);  // 004BDD9C call [0x00922BA0]
        Push(c, c.ecx);  // 004BDDA2 push ecx
        c.ecx = R32(c.eax);  // 004BDDA3 mov ecx, [eax]
        c.edx = c.esp;  // 004BDDA5 mov edx, esp
        W32(c.edx, c.ecx);  // 004BDDA7 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BDDA9 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BDDAC mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BDDAF mov [edx+0x04], ecx
        Push(c, c.edi);  // 004BDDB2 push edi
        W32(c.edx + 0x8u, c.eax);  // 004BDDB3 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BDDBC);  // 004BDDB6 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BDDBC add esp, 0x10
    }
    Push(c, 0x7FDDECu);  // 004BDDBF push 0x7FDDEC
    c.ecx = c.esp + 0x10u;  // 004BDDC4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDDCD);  // 004BDDC8 call 0x0011EB50
    Push(c, 0x0u);  // 004BDDCD push 0x00
    Push(c, 0x0u);  // 004BDDCF push 0x00
    Push(c, 0x0u);  // 004BDDD1 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BDDD3 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BDDD7 push 0xD786B4C
    Push(c, c.ecx);  // 004BDDDC push ecx
    W32(c.esp + 0x44u, 0x15u);  // 004BDDDD mov dword ptr [esp+0x44], 0x15
    CallAt(c, R32(0x9221C4u), 0x004BDDEB);  // 004BDDE5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BDDEB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BDDEE lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 004BDDF2 mov ebx, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDDF4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDDFD);  // 004BDDF8 call 0x0011D640
    Push(c, c.ebx);  // 004BDDFD push ebx
    CallAt(c, R32(0x922214u), 0x004BDE04);  // 004BDDFE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BDE04 add esp, 0x04
    if (c.eax != 0) {  // 004BDE09 jz 0x004BDEC6
        Push(c, 0x83AB98u);  // 004BDE0F push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BDE14 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDE1D);  // 004BDE18 call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BDE1D lea edx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDE21 push ebx
        Push(c, c.edx);  // 004BDE22 push edx
        W32(c.esp + 0x38u, 0x16u);  // 004BDE23 mov dword ptr [esp+0x38], 0x16
        CallAt(c, R32(0x922B20u), 0x004BDE31);  // 004BDE2B call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BDE31 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BDE33 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BDE37 mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BDE3A mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BDE3E mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BDE41 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BDE43 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BDE47 push ecx
        c.edx = c.esp + 0x1Cu;  // 004BDE48 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BDE4C push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BDE4D mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BDE57);  // 004BDE51 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BDE57 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BDE5A lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BDE5E mov edi, eax
        W32(c.esp + 0x30u, c.esi);  // 004BDE60 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDE69);  // 004BDE64 call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BDE69 push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BDE6E lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BDE77);  // 004BDE72 call 0x0011EB50
        Push(c, 0x0u);  // 004BDE77 push 0x00
        c.eax = c.esp + 0x10u;  // 004BDE79 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BDE7D push eax
        Push(c, c.edi);  // 004BDE7E push edi
        W32(c.esp + 0x3Cu, 0x17u);  // 004BDE7F mov dword ptr [esp+0x3C], 0x17
        CallAt(c, R32(0x922548u), 0x004BDE8D);  // 004BDE87 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BDE8D add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BDE90 lea ecx, [esp+0x0C]
        W32(c.esp + 0x30u, c.esi);  // 004BDE94 mov [esp+0x30], esi
        CallAt(c, 0x0011D640, 0x004BDE9D);  // 004BDE98 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004BDE9D lea ecx, [esp+0x1C]
        Push(c, c.ebx);  // 004BDEA1 push ebx
        Push(c, c.ecx);  // 004BDEA2 push ecx
        CallAt(c, R32(0x922BA0u), 0x004BDEA9);  // 004BDEA3 call [0x00922BA0]
        Push(c, c.ecx);  // 004BDEA9 push ecx
        c.ecx = R32(c.eax);  // 004BDEAA mov ecx, [eax]
        c.edx = c.esp;  // 004BDEAC mov edx, esp
        W32(c.edx, c.ecx);  // 004BDEAE mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BDEB0 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BDEB3 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BDEB6 mov [edx+0x04], ecx
        Push(c, c.edi);  // 004BDEB9 push edi
        W32(c.edx + 0x8u, c.eax);  // 004BDEBA mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BDEC3);  // 004BDEBD call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BDEC3 add esp, 0x10
    }
    Push(c, 0x83AB98u);  // 004BDEC6 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 004BDECB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDED4);  // 004BDECF call 0x0011EB50
    LoadSS(c, 0, R32(0x7FDDE8u));  // 004BDED4 movss xmm0, dword ptr [0x007FDDE8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004BDEDC movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FDDE4u));  // 004BDEE2 movss xmm0, dword ptr [0x007FDDE4]
    Push(c, 0x0u);  // 004BDEEA push 0x00
    c.ecx = c.esp + 0x14u;  // 004BDEEC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BDEF0 push ecx
    c.edx = c.esp + 0x14u;  // 004BDEF1 lea edx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BDEF5 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FDDE0u));  // 004BDEFB movss xmm0, dword ptr [0x007FDDE0]
    Push(c, c.edx);  // 004BDF03 push edx
    W32(c.esp + 0x3Cu, 0x18u);  // 004BDF04 mov dword ptr [esp+0x3C], 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BDF0C movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x004BDF18);  // 004BDF12 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004BDF18 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004BDF1B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BDF1F mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDF21 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDF2A);  // 004BDF25 call 0x0011D640
    Push(c, 0x7FDDD4u);  // 004BDF2A push 0x7FDDD4
    c.ecx = c.esp + 0x10u;  // 004BDF2F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDF38);  // 004BDF33 call 0x0011EB50
    Push(c, 0x0u);  // 004BDF38 push 0x00
    c.eax = c.esp + 0x10u;  // 004BDF3A lea eax, [esp+0x10]
    Push(c, c.eax);  // 004BDF3E push eax
    Push(c, c.edi);  // 004BDF3F push edi
    W32(c.esp + 0x3Cu, 0x19u);  // 004BDF40 mov dword ptr [esp+0x3C], 0x19
    CallAt(c, R32(0x922548u), 0x004BDF4E);  // 004BDF48 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004BDF4E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004BDF51 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 004BDF55 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BDF5E);  // 004BDF59 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004BDF5E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FDDD0u));  // 004BDF61 movss xmm1, dword ptr [0x007FDDD0]
    c.esp = c.esp - 0xCu;  // 004BDF69 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BDF6C movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 004BDF72 mov edx, [esp+0x1C]
    c.ecx = c.esp;  // 004BDF76 mov ecx, esp
    W32(c.ecx, c.edx);  // 004BDF78 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004BDF7A movss [esp+0x20], xmm1
    c.eax = R32(c.esp + 0x20u);  // 004BDF80 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BDF84 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 004BDF8A mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 004BDF8E mov [ecx+0x04], eax
    Push(c, c.edi);  // 004BDF91 push edi
    W32(c.ecx + 0x8u, c.edx);  // 004BDF92 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004BDF9B);  // 004BDF95 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004BDF9B add esp, 0x10
    Push(c, 0x83AB98u);  // 004BDF9E push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 004BDFA3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BDFAC);  // 004BDFA7 call 0x0011EB50
    LoadSS(c, 0, R32(0x7FDDCCu));  // 004BDFAC movss xmm0, dword ptr [0x007FDDCC]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004BDFB4 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7FDDC8u));  // 004BDFBA movss xmm0, dword ptr [0x007FDDC8]
    Push(c, 0x0u);  // 004BDFC2 push 0x00
    c.eax = c.esp + 0x14u;  // 004BDFC4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BDFC8 push eax
    c.ecx = c.esp + 0x14u;  // 004BDFC9 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BDFCD movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FDDC4u));  // 004BDFD3 movss xmm0, dword ptr [0x007FDDC4]
    Push(c, c.ecx);  // 004BDFDB push ecx
    W32(c.esp + 0x3Cu, 0x1Au);  // 004BDFDC mov dword ptr [esp+0x3C], 0x1A
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BDFE4 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x004BDFF0);  // 004BDFEA call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004BDFF0 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004BDFF3 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BDFF7 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 004BDFF9 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BE002);  // 004BDFFD call 0x0011D640
    Push(c, 0x7FDE28u);  // 004BE002 push 0x7FDE28
    c.ecx = c.esp + 0x10u;  // 004BE007 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BE010);  // 004BE00B call 0x0011EB50
    W32(c.esp + 0x30u, 0x1Bu);  // 004BE010 mov dword ptr [esp+0x30], 0x1B
    Push(c, 0x0u);  // 004BE018 push 0x00
    c.edx = c.esp + 0x10u;  // 004BE01A lea edx, [esp+0x10]
    Push(c, c.edx);  // 004BE01E push edx
    Push(c, c.edi);  // 004BE01F push edi
    CallAt(c, R32(0x922548u), 0x004BE026);  // 004BE020 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004BE026 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004BE029 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 004BE02D mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004BE036);  // 004BE031 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004BE036 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FDDC0u));  // 004BE039 movss xmm1, dword ptr [0x007FDDC0]
    c.esp = c.esp - 0xCu;  // 004BE041 sub esp, 0x0C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BE044 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 004BE04A mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 004BE04E mov eax, esp
    W32(c.eax, c.ecx);  // 004BE050 mov [eax], ecx
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004BE052 movss [esp+0x20], xmm1
    c.edx = R32(c.esp + 0x20u);  // 004BE058 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BE05C movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 004BE062 mov ecx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 004BE066 mov [eax+0x04], edx
    Push(c, c.edi);  // 004BE069 push edi
    W32(c.eax + 0x8u, c.ecx);  // 004BE06A mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x004BE073);  // 004BE06D call [0x00922BA4]
    c.ecx = R32(c.esp + 0x38u);  // 004BE073 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 004BE077 add esp, 0x10
    c.edi = Pop(c);  // 004BE07A pop edi
    c.esi = Pop(c);  // 004BE07B pop esi
    W32(c.fs_base, c.ecx);  // 004BE07C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BE083 pop ebx
    c.esp = c.esp + 0x28u;  // 004BE084 add esp, 0x28
    return Ret(c);  // 004BE087 ret
}

// BroLvl_tunisia_GetFunctionByHash (004D9AB0): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_tunisia_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 004D9AB0 mov eax, [esp+0x04]
    if (c.eax > 0x810BB259u) goto loc_004DA9CE;  // 004D9AB9 jnbe 0x004DA9CE
    if (c.eax == 0x810BB259u) goto loc_004D9C00;  // 004D9ABF jz 0x004D9C00
    if (c.eax > 0x32222D6Eu) goto loc_004DA370;  // 004D9ACA jnbe 0x004DA370
    if (c.eax == 0x32222D6Eu) goto loc_004D9C00;  // 004D9AD0 jz 0x004D9C00
    if (c.eax > 0x185CAC5Bu) goto loc_004DA031;  // 004D9ADB jnbe 0x004DA031
    if (c.eax == 0x185CAC5Bu) goto loc_004D9C00;  // 004D9AE1 jz 0x004D9C00
    if (c.eax > 0x95A5675u) goto loc_004D9E3F;  // 004D9AEC jnbe 0x004D9E3F
    if (c.eax == 0x95A5675u) goto loc_004DA426;  // 004D9AF2 jz 0x004DA426
    if (c.eax > 0x53FE992u) goto loc_004D9CF8;  // 004D9AFD jnbe 0x004D9CF8
    if (c.eax == 0x53FE992u) goto loc_004D9CBB;  // 004D9B03 jz 0x004D9CBB
    if (c.eax > 0x398AE8u) goto loc_004D9BDE;  // 004D9B0E jnbe 0x004D9BDE
    if (c.eax == 0x398AE8u) goto loc_004D9BA5;  // 004D9B14 jz 0x004D9BA5
    if (c.eax <= 0x32BC4Bu) {  // 004D9B1F jnbe 0x004D9B47
        if (c.eax == 0x32BC4Bu) goto loc_004DA1ED;  // 004D9B21 jz 0x004DA1ED
        if (c.eax == 0x1B227u) goto loc_004DA8EB;  // 004D9B2C jz 0x004DA8EB
        if (c.eax == 0x30B1C2u) goto loc_004D9D33;  // 004D9B37 jz 0x004D9D33
        zf = c.eax == 0x325B53u;  // 004D9B3D cmp eax, 0x325B53
        goto loc_004D9D2D;  // 004D9B42 jmp 0x004D9D2D
    }
    if (c.eax == 0x339844u) goto loc_004D9DED;  // 004D9B4C jz 0x004D9DED
    if (c.eax == 0x382B25u) goto loc_004D9C00;  // 004D9B57 jz 0x004D9C00
    zf = c.eax == 0x38B194u;  // 004D9B5D cmp eax, 0x38B194
loc_004D9B62:
    if (!zf) goto loc_004D9C38;  // 004D9B62 jnz 0x004D9C38
loc_004D9B68:
    c.eax = R32(c.esp + 0x8u);  // 004D9B68 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9B6E jz 0x004D9B76
        W32(c.eax, 0x0u);  // 004D9B70 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9B76 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9B7C jz 0x004D9B84
        W32(c.eax, 0x458F30u);  // 004D9B7E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9B84 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9B8A jz 0x004D9B92
        W32(c.eax, 0x0u);  // 004D9B8C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9B92 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9B98 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9B9E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9BA4 ret
loc_004D9BA5:
    c.eax = R32(c.esp + 0x8u);  // 004D9BA5 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9BAB jz 0x004D9BB3
        W32(c.eax, 0x0u);  // 004D9BAD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9BB3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9BB9 jz 0x004D9BC1
        W32(c.eax, 0x458F30u);  // 004D9BBB mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9BC1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9BC7 jz 0x004D9BCF
        W32(c.eax, 0x0u);  // 004D9BC9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9BCF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9BD5 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9BD7 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9BDD ret
loc_004D9BDE:
    if (c.eax > 0x2F1DFC6u) goto loc_004D9C74;  // 004D9BE3 jnbe 0x004D9C74
    if (c.eax == 0x2F1DFC6u) goto loc_004D9C00;  // 004D9BE9 jz 0x004D9C00
    if (c.eax == 0x1757A0Eu) goto loc_004D9C3B;  // 004D9BF0 jz 0x004D9C3B
    if (c.eax == 0x26E8E55u) goto loc_004D9C00;  // 004D9BF7 jz 0x004D9C00
    zf = c.eax == 0x2D62A20u;  // 004D9BF9 cmp eax, 0x2D62A20
loc_004D9BFE:
    if (!zf) goto loc_004D9C38;  // 004D9BFE jnz 0x004D9C38
loc_004D9C00:
    c.eax = R32(c.esp + 0x8u);  // 004D9C00 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9C06 jz 0x004D9C0E
        W32(c.eax, 0x11DA60u);  // 004D9C08 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9C0E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9C14 jz 0x004D9C1C
        W32(c.eax, 0x458F30u);  // 004D9C16 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9C1C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9C22 jz 0x004D9C2A
        W32(c.eax, 0x11DA70u);  // 004D9C24 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9C2A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9C30 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9C32 mov dword ptr [eax], 0x458EC0
loc_004D9C38:
    return Ret(c);  // 004D9C38 ret
loc_004D9C39:
    if (!zf) goto loc_004D9C38;  // 004D9C39 jnz 0x004D9C38
loc_004D9C3B:
    c.eax = R32(c.esp + 0x8u);  // 004D9C3B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9C41 jz 0x004D9C49
        W32(c.eax, 0x11DA40u);  // 004D9C43 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9C49 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9C4F jz 0x004D9C57
        W32(c.eax, 0x458ED0u);  // 004D9C51 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9C57 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9C5D jz 0x004D9C65
        W32(c.eax, 0x11DA90u);  // 004D9C5F mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9C65 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9C6B jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9C6D mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9C73 ret
loc_004D9C74:
    if (c.eax == 0x3375C37u) goto loc_004D9C00;  // 004D9C79 jz 0x004D9C00
    zf = c.eax == 0x5374CC6u;  // 004D9C7B cmp eax, 0x5374CC6
loc_004D9C80:
    if (!zf) goto loc_004D9C38;  // 004D9C80 jnz 0x004D9C38
loc_004D9C82:
    c.eax = R32(c.esp + 0x8u);  // 004D9C82 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9C88 jz 0x004D9C90
        W32(c.eax, 0x0u);  // 004D9C8A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9C90 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9C96 jz 0x004D9C9E
        W32(c.eax, 0x458F30u);  // 004D9C98 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9C9E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9CA4 jz 0x004D9CAC
        W32(c.eax, 0x0u);  // 004D9CA6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9CAC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9CB2 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9CB4 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9CBA ret
loc_004D9CBB:
    c.eax = R32(c.esp + 0x8u);  // 004D9CBB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9CC1 jz 0x004D9CC9
        W32(c.eax, 0x0u);  // 004D9CC3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9CC9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9CCF jz 0x004D9CD7
        W32(c.eax, 0x45E600u);  // 004D9CD1 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9CD7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9CDD jz 0x004D9CE5
        W32(c.eax, 0x0u);  // 004D9CDF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9CE5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9CEB jz 0x004D9C38
    W32(c.eax, 0x45E660u);  // 004D9CF1 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 004D9CF7 ret
loc_004D9CF8:
    if (c.eax > 0x6F63273u) goto loc_004D9DBF;  // 004D9CFD jnbe 0x004D9DBF
    if (c.eax == 0x6F63273u) goto loc_004D9C00;  // 004D9D03 jz 0x004D9C00
    if (c.eax > 0x5D2529Au) goto loc_004D9D70;  // 004D9D0E jnbe 0x004D9D70
    if (c.eax == 0x5D2529Au) goto loc_004D9D82;  // 004D9D10 jz 0x004D9D82
    if (c.eax == 0x5903940u) goto loc_004D9C00;  // 004D9D17 jz 0x004D9C00
    if (c.eax == 0x5A82FEDu) goto loc_004D9C00;  // 004D9D22 jz 0x004D9C00
    zf = c.eax == 0x5C4CEB7u;  // 004D9D28 cmp eax, 0x5C4CEB7
loc_004D9D2D:
    if (!zf) goto loc_004D9C38;  // 004D9D2D jnz 0x004D9C38
loc_004D9D33:
    c.eax = R32(c.esp + 0x8u);  // 004D9D33 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9D39 jz 0x004D9D41
        W32(c.eax, 0x0u);  // 004D9D3B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9D41 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9D47 jz 0x004D9D4F
        W32(c.eax, 0x45CFD0u);  // 004D9D49 mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9D4F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9D55 jz 0x004D9D5D
        W32(c.eax, 0x0u);  // 004D9D57 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9D5D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9D63 jz 0x004D9C38
    W32(c.eax, 0x45E330u);  // 004D9D69 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004D9D6F ret
loc_004D9D70:
    if (c.eax == 0x605894Eu) goto loc_004D9D33;  // 004D9D75 jz 0x004D9D33
    zf = c.eax == 0x62BEA65u;  // 004D9D77 cmp eax, 0x62BEA65
loc_004D9D7C:
    if (!zf) goto loc_004D9C38;  // 004D9D7C jnz 0x004D9C38
loc_004D9D82:
    c.eax = R32(c.esp + 0x8u);  // 004D9D82 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9D88 jz 0x004D9D90
        W32(c.eax, 0x11EFC0u);  // 004D9D8A mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9D90 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9D96 jz 0x004D9D9E
        W32(c.eax, 0x458E70u);  // 004D9D98 mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9D9E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9DA4 jz 0x004D9DAC
        W32(c.eax, 0x11DAC0u);  // 004D9DA6 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9DAC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9DB2 jz 0x004D9C38
    W32(c.eax, 0x45BC10u);  // 004D9DB8 mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 004D9DBE ret
loc_004D9DBF:
    if (c.eax > 0x7355C08u) goto loc_004D9E2A;  // 004D9DC4 jnbe 0x004D9E2A
    if (c.eax == 0x7355C08u) goto loc_004D9C3B;  // 004D9DC6 jz 0x004D9C3B
    if (c.eax == 0x70009E5u) goto loc_004D9C3B;  // 004D9DD1 jz 0x004D9C3B
    if (c.eax == 0x70B8A34u) goto loc_004D9C00;  // 004D9DDC jz 0x004D9C00
    zf = c.eax == 0x718B2C3u;  // 004D9DE2 cmp eax, 0x718B2C3
loc_004D9DE7:
    if (!zf) goto loc_004D9C38;  // 004D9DE7 jnz 0x004D9C38
loc_004D9DED:
    c.eax = R32(c.esp + 0x8u);  // 004D9DED mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9DF3 jz 0x004D9DFB
        W32(c.eax, 0x0u);  // 004D9DF5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9DFB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9E01 jz 0x004D9E09
        W32(c.eax, 0x458E20u);  // 004D9E03 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9E09 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9E0F jz 0x004D9E17
        W32(c.eax, 0x0u);  // 004D9E11 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9E17 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9E1D jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9E23 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9E29 ret
loc_004D9E2A:
    if (c.eax == 0x86550BEu) goto loc_004D9C00;  // 004D9E2F jz 0x004D9C00
    zf = c.eax == 0x881AAD6u;  // 004D9E35 cmp eax, 0x881AAD6
    goto loc_004D9BFE;  // 004D9E3A jmp 0x004D9BFE
loc_004D9E3F:
    if (c.eax > 0x12993A44u) goto loc_004D9F67;  // 004D9E44 jnbe 0x004D9F67
    if (c.eax == 0x12993A44u) goto loc_004D9F2A;  // 004D9E4A jz 0x004D9F2A
    if (c.eax > 0xD60FB3Du) goto loc_004D9EE8;  // 004D9E55 jnbe 0x004D9EE8
    if (c.eax == 0xD60FB3Du) goto loc_004DA1ED;  // 004D9E5B jz 0x004DA1ED
    if (c.eax <= 0xBFD0E20u) {  // 004D9E66 jnbe 0x004D9E8E
        if (c.eax == 0xBFD0E20u) goto loc_004D9C00;  // 004D9E68 jz 0x004D9C00
        if (c.eax == 0xAA8C328u) goto loc_004D9DED;  // 004D9E73 jz 0x004D9DED
        if (c.eax == 0xAEDCB08u) goto loc_004D9D82;  // 004D9E7E jz 0x004D9D82
        zf = c.eax == 0xBC3EFC4u;  // 004D9E84 cmp eax, 0xBC3EFC4
        goto loc_004D9BFE;  // 004D9E89 jmp 0x004D9BFE
    }
    if (c.eax == 0xC4D3FA0u) goto loc_004D9D82;  // 004D9E93 jz 0x004D9D82
    if (c.eax == 0xCA29C7Fu) goto loc_004D9EAB;  // 004D9E9E jz 0x004D9EAB
    zf = c.eax == 0xCCEE5C1u;  // 004D9EA0 cmp eax, 0xCCEE5C1
loc_004D9EA5:
    if (!zf) goto loc_004D9C38;  // 004D9EA5 jnz 0x004D9C38
loc_004D9EAB:
    c.eax = R32(c.esp + 0x8u);  // 004D9EAB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9EB1 jz 0x004D9EB9
        W32(c.eax, 0x0u);  // 004D9EB3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9EB9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9EBF jz 0x004D9EC7
        W32(c.eax, 0x458F30u);  // 004D9EC1 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9EC7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9ECD jz 0x004D9ED5
        W32(c.eax, 0x0u);  // 004D9ECF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9ED5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9EDB jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004D9EE1 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004D9EE7 ret
loc_004D9EE8:
    if (c.eax <= 0xF865995u) {  // 004D9EED jnbe 0x004D9F15
        if (c.eax == 0xF865995u) goto loc_004D9C00;  // 004D9EEF jz 0x004D9C00
        if (c.eax == 0xE22C955u) goto loc_004D9C00;  // 004D9EFA jz 0x004D9C00
        if (c.eax == 0xE297820u) goto loc_004D9C00;  // 004D9F05 jz 0x004D9C00
        zf = c.eax == 0xE625B35u;  // 004D9F0B cmp eax, 0xE625B35
        goto loc_004D9BFE;  // 004D9F10 jmp 0x004D9BFE
    }
    if (c.eax == 0xFC14A52u) goto loc_004D9DED;  // 004D9F1A jz 0x004D9DED
    zf = c.eax == 0xFEDDBEAu;  // 004D9F20 cmp eax, 0xFEDDBEA
    goto loc_004D9BFE;  // 004D9F25 jmp 0x004D9BFE
loc_004D9F2A:
    c.eax = R32(c.esp + 0x8u);  // 004D9F2A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9F30 jz 0x004D9F38
        W32(c.eax, 0x0u);  // 004D9F32 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004D9F38 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004D9F3E jz 0x004D9F46
        W32(c.eax, 0x45BC20u);  // 004D9F40 mov dword ptr [eax], 0x45BC20
    }
    c.eax = R32(c.esp + 0x10u);  // 004D9F46 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004D9F4C jz 0x004D9F54
        W32(c.eax, 0x0u);  // 004D9F4E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004D9F54 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004D9F5A jz 0x004D9C38
    W32(c.eax, 0x45BC80u);  // 004D9F60 mov dword ptr [eax], 0x45BC80
    return Ret(c);  // 004D9F66 ret
loc_004D9F67:
    if (c.eax <= 0x166FE566u) {  // 004D9F6C jnbe 0x004D9FB6
        if (c.eax == 0x166FE566u) goto loc_004D9C3B;  // 004D9F6E jz 0x004D9C3B
        if (c.eax <= 0x14B95ADAu) {  // 004D9F79 jnbe 0x004D9FA1
            if (c.eax == 0x14B95ADAu) goto loc_004D9DED;  // 004D9F7B jz 0x004D9DED
            if (c.eax == 0x14264808u) goto loc_004D9C3B;  // 004D9F86 jz 0x004D9C3B
            if (c.eax == 0x142A3D9Eu) goto loc_004D9D82;  // 004D9F91 jz 0x004D9D82
            zf = c.eax == 0x147BEB00u;  // 004D9F97 cmp eax, 0x147BEB00
            goto loc_004D9BFE;  // 004D9F9C jmp 0x004D9BFE
        }
        if (c.eax == 0x16246D58u) goto loc_004D9C00;  // 004D9FA6 jz 0x004D9C00
        zf = c.eax == 0x1666E7CFu;  // 004D9FAC cmp eax, 0x1666E7CF
        goto loc_004D9C39;  // 004D9FB1 jmp 0x004D9C39
    }
    if (c.eax <= 0x175567A8u) {  // 004D9FBB jnbe 0x004D9FE3
        if (c.eax == 0x175567A8u) goto loc_004D9EAB;  // 004D9FBD jz 0x004D9EAB
        if (c.eax == 0x16E6CF7Eu) goto loc_004D9D82;  // 004D9FC8 jz 0x004D9D82
        if (c.eax == 0x17138232u) goto loc_004D9D82;  // 004D9FD3 jz 0x004D9D82
        zf = c.eax == 0x1751689Cu;  // 004D9FD9 cmp eax, 0x1751689C
        goto loc_004D9BFE;  // 004D9FDE jmp 0x004D9BFE
    }
    if (c.eax != 0x1791F035u) {  // 004D9FE8 jz 0x004D9FF4
        zf = c.eax == 0x185C2BEBu;  // 004D9FEA cmp eax, 0x185C2BEB
        goto loc_004DA8E5;  // 004D9FEF jmp 0x004DA8E5
    }
    c.eax = R32(c.esp + 0x8u);  // 004D9FF4 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004D9FFA jz 0x004DA002
        W32(c.eax, 0x0u);  // 004D9FFC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA002 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA008 jz 0x004DA010
        W32(c.eax, 0x45E150u);  // 004DA00A mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA010 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA016 jz 0x004DA01E
        W32(c.eax, 0x0u);  // 004DA018 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA01E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA024 jz 0x004D9C38
    W32(c.eax, 0x45E330u);  // 004DA02A mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004DA030 ret
loc_004DA031:
    if (c.eax <= 0x230139DEu) {  // 004DA036 jnbe 0x004DA180
        if (c.eax == 0x230139DEu) goto loc_004D9B68;  // 004DA03C jz 0x004D9B68
        if (c.eax <= 0x1EA97196u) {  // 004DA047 jnbe 0x004DA0EF
            if (c.eax == 0x1EA97196u) goto loc_004D9DED;  // 004DA04D jz 0x004D9DED
            if (c.eax <= 0x1B231515u) {  // 004DA058 jnbe 0x004DA0AD
                if (c.eax == 0x1B231515u) goto loc_004D9D82;  // 004DA05A jz 0x004D9D82
                if (c.eax <= 0x19738AF8u) {  // 004DA065 jnbe 0x004DA08D
                    if (c.eax == 0x19738AF8u) goto loc_004D9DED;  // 004DA067 jz 0x004D9DED
                    if (c.eax == 0x185DADCAu) goto loc_004D9DED;  // 004DA072 jz 0x004D9DED
                    if (c.eax == 0x18B0887Bu) goto loc_004D9DED;  // 004DA07D jz 0x004D9DED
                    zf = c.eax == 0x18CD6AF8u;  // 004DA083 cmp eax, 0x18CD6AF8
                    goto loc_004D9BFE;  // 004DA088 jmp 0x004D9BFE
                }
                if (c.eax == 0x19A3D654u) goto loc_004D9DED;  // 004DA092 jz 0x004D9DED
                if (c.eax == 0x1A7E7545u) goto loc_004D9D82;  // 004DA09D jz 0x004D9D82
                zf = c.eax == 0x1AA720D8u;  // 004DA0A3 cmp eax, 0x1AA720D8
                goto loc_004D9BFE;  // 004DA0A8 jmp 0x004D9BFE
            }
            if (c.eax <= 0x1DE0C645u) {  // 004DA0B2 jnbe 0x004DA0DA
                if (c.eax == 0x1DE0C645u) goto loc_004D9EAB;  // 004DA0B4 jz 0x004D9EAB
                if (c.eax == 0x1CC418A4u) goto loc_004D9D82;  // 004DA0BF jz 0x004D9D82
                if (c.eax == 0x1CC76848u) goto loc_004D9D82;  // 004DA0CA jz 0x004D9D82
                zf = c.eax == 0x1CCAAAF3u;  // 004DA0D0 cmp eax, 0x1CCAAAF3
                goto loc_004D9BFE;  // 004DA0D5 jmp 0x004D9BFE
            }
            if (c.eax == 0x1E0D2E88u) goto loc_004D9D82;  // 004DA0DF jz 0x004D9D82
            zf = c.eax == 0x1E46F957u;  // 004DA0E5 cmp eax, 0x1E46F957
            goto loc_004D9DE7;  // 004DA0EA jmp 0x004D9DE7
        }
        if (c.eax <= 0x22282CA0u) {  // 004DA0F4 jnbe 0x004DA13E
            if (c.eax == 0x22282CA0u) goto loc_004D9D82;  // 004DA0F6 jz 0x004D9D82
            if (c.eax <= 0x210B183Cu) {  // 004DA101 jnbe 0x004DA129
                if (c.eax == 0x210B183Cu) goto loc_004D9D82;  // 004DA103 jz 0x004D9D82
                if (c.eax == 0x1EE3F374u) goto loc_004D9C00;  // 004DA10E jz 0x004D9C00
                if (c.eax == 0x1FBF2135u) goto loc_004D9D82;  // 004DA119 jz 0x004D9D82
                zf = c.eax == 0x20B11EFCu;  // 004DA11F cmp eax, 0x20B11EFC
                goto loc_004D9BFE;  // 004DA124 jmp 0x004D9BFE
            }
            if (c.eax == 0x217D7784u) goto loc_004D9DED;  // 004DA12E jz 0x004D9DED
            zf = c.eax == 0x2181000Bu;  // 004DA134 cmp eax, 0x2181000B
            goto loc_004D9EA5;  // 004DA139 jmp 0x004D9EA5
        }
        if (c.eax <= 0x22950D34u) {  // 004DA143 jnbe 0x004DA16B
            if (c.eax == 0x22950D34u) goto loc_004D9D82;  // 004DA145 jz 0x004D9D82
            if (c.eax == 0x2263CE3Du) goto loc_004D9C00;  // 004DA150 jz 0x004D9C00
            if (c.eax == 0x2266F963u) goto loc_004D9C00;  // 004DA15B jz 0x004D9C00
            zf = c.eax == 0x227464A0u;  // 004DA161 cmp eax, 0x227464A0
            goto loc_004D9BFE;  // 004DA166 jmp 0x004D9BFE
        }
        if (c.eax == 0x2297B461u) goto loc_004D9C3B;  // 004DA170 jz 0x004D9C3B
        zf = c.eax == 0x22CB4CDDu;  // 004DA176 cmp eax, 0x22CB4CDD
        goto loc_004D9D7C;  // 004DA17B jmp 0x004D9D7C
    }
    if (c.eax > 0x2CDBAAD4u) goto loc_004DA2A6;  // 004DA185 jnbe 0x004DA2A6
    if (c.eax == 0x2CDBAAD4u) goto loc_004D9DED;  // 004DA18B jz 0x004D9DED
    if (c.eax > 0x27F6BBD8u) goto loc_004DA22A;  // 004DA196 jnbe 0x004DA22A
    if (c.eax == 0x27F6BBD8u) goto loc_004D9C00;  // 004DA19C jz 0x004D9C00
    if (c.eax <= 0x262B2A4Bu) {  // 004DA1A7 jnbe 0x004DA1CB
        if (c.eax == 0x262B2A4Bu) goto loc_004D9DED;  // 004DA1A9 jz 0x004D9DED
        if (c.eax == 0x236FC839u) goto loc_004DA1ED;  // 004DA1B4 jz 0x004DA1ED
        if (c.eax == 0x257ACBA4u) goto loc_004D9C00;  // 004DA1BB jz 0x004D9C00
        zf = c.eax == 0x25BF26C6u;  // 004DA1C1 cmp eax, 0x25BF26C6
        goto loc_004D9C39;  // 004DA1C6 jmp 0x004D9C39
    }
    if (c.eax == 0x2663B762u) goto loc_004D9C00;  // 004DA1D0 jz 0x004D9C00
    if (c.eax == 0x27CC2178u) goto loc_004DA1ED;  // 004DA1DB jz 0x004DA1ED
    zf = c.eax == 0x27ED5A85u;  // 004DA1DD cmp eax, 0x27ED5A85
    goto loc_004D9BFE;  // 004DA1E2 jmp 0x004D9BFE
loc_004DA1E7:
    if (!zf) goto loc_004D9C38;  // 004DA1E7 jnz 0x004D9C38
loc_004DA1ED:
    c.eax = R32(c.esp + 0x8u);  // 004DA1ED mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA1F3 jz 0x004DA1FB
        W32(c.eax, 0x0u);  // 004DA1F5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA1FB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA201 jz 0x004DA209
        W32(c.eax, 0x458F30u);  // 004DA203 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA209 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA20F jz 0x004DA217
        W32(c.eax, 0x0u);  // 004DA211 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA217 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA21D jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004DA223 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004DA229 ret
loc_004DA22A:
    if (c.eax <= 0x2A11980Eu) {  // 004DA22F jnbe 0x004DA253
        if (c.eax == 0x2A11980Eu) goto loc_004D9D82;  // 004DA231 jz 0x004D9D82
        if (c.eax == 0x2861269Au) goto loc_004D9C00;  // 004DA23C jz 0x004D9C00
        if (c.eax == 0x28667A5Bu) goto loc_004DA1ED;  // 004DA247 jz 0x004DA1ED
        zf = c.eax == 0x28CE30A6u;  // 004DA249 cmp eax, 0x28CE30A6
        goto loc_004D9D7C;  // 004DA24E jmp 0x004D9D7C
    }
    if (c.eax == 0x2AFA5406u) goto loc_004D9EAB;  // 004DA258 jz 0x004D9EAB
    if (c.eax != 0x2CD69A2Au) goto loc_004D9C38;  // 004DA263 jnz 0x004D9C38
    c.eax = R32(c.esp + 0x8u);  // 004DA269 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA26F jz 0x004DA277
        W32(c.eax, 0x0u);  // 004DA271 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA277 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA27D jz 0x004DA285
        W32(c.eax, 0x45E270u);  // 004DA27F mov dword ptr [eax], 0x45E270
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA285 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA28B jz 0x004DA293
        W32(c.eax, 0x0u);  // 004DA28D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA293 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA299 jz 0x004D9C38
    W32(c.eax, 0x45E330u);  // 004DA29F mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004DA2A5 ret
loc_004DA2A6:
    if (c.eax <= 0x2EECEFB8u) {  // 004DA2AB jnbe 0x004DA2F5
        if (c.eax == 0x2EECEFB8u) goto loc_004D9DED;  // 004DA2AD jz 0x004D9DED
        if (c.eax <= 0x2DF5BA35u) {  // 004DA2B8 jnbe 0x004DA2E0
            if (c.eax == 0x2DF5BA35u) goto loc_004D9C00;  // 004DA2BA jz 0x004D9C00
            if (c.eax == 0x2D4A70B5u) goto loc_004D9C3B;  // 004DA2C5 jz 0x004D9C3B
            if (c.eax == 0x2D7DB3F6u) goto loc_004D9B68;  // 004DA2D0 jz 0x004D9B68
            zf = c.eax == 0x2DAE9972u;  // 004DA2D6 cmp eax, 0x2DAE9972
            goto loc_004D9D7C;  // 004DA2DB jmp 0x004D9D7C
        }
        if (c.eax == 0x2E267BEBu) goto loc_004DA1ED;  // 004DA2E5 jz 0x004DA1ED
        zf = c.eax == 0x2EBDBC24u;  // 004DA2EB cmp eax, 0x2EBDBC24
        goto loc_004D9BFE;  // 004DA2F0 jmp 0x004D9BFE
    }
    if (c.eax <= 0x2F68C7A5u) {  // 004DA2FA jnbe 0x004DA35B
        if (c.eax == 0x2F68C7A5u) goto loc_004DA1ED;  // 004DA2FC jz 0x004DA1ED
        if (c.eax == 0x2F2D9764u) goto loc_004D9C00;  // 004DA307 jz 0x004D9C00
        if (c.eax != 0x2F31323Bu) {  // 004DA312 jz 0x004DA31E
            zf = c.eax == 0x2F66B4D8u;  // 004DA314 cmp eax, 0x2F66B4D8
            goto loc_004D9BFE;  // 004DA319 jmp 0x004D9BFE
        }
        c.eax = R32(c.esp + 0x8u);  // 004DA31E mov eax, [esp+0x08]
        if (c.eax != 0) {  // 004DA324 jz 0x004DA32C
            W32(c.eax, 0x0u);  // 004DA326 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 004DA32C mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 004DA332 jz 0x004DA33A
            W32(c.eax, 0x458F30u);  // 004DA334 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 004DA33A mov eax, [esp+0x10]
        if (c.eax != 0) {  // 004DA340 jz 0x004DA348
            W32(c.eax, 0x0u);  // 004DA342 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 004DA348 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_004D9C38;  // 004DA34E jz 0x004D9C38
        W32(c.eax, 0x458EC0u);  // 004DA354 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 004DA35A ret
    }
    if (c.eax == 0x30248704u) goto loc_004D9B68;  // 004DA360 jz 0x004D9B68
    zf = c.eax == 0x31AAF853u;  // 004DA366 cmp eax, 0x31AAF853
    goto loc_004DA1E7;  // 004DA36B jmp 0x004DA1E7
loc_004DA370:
    if (c.eax > 0x6671D055u) goto loc_004DA6C6;  // 004DA375 jnbe 0x004DA6C6
    if (c.eax == 0x6671D055u) goto loc_004DA1ED;  // 004DA37B jz 0x004DA1ED
    if (c.eax > 0x4CED49F6u) goto loc_004DA509;  // 004DA386 jnbe 0x004DA509
    if (c.eax == 0x4CED49F6u) goto loc_004D9D33;  // 004DA38C jz 0x004D9D33
    if (c.eax > 0x41A569D7u) goto loc_004DA478;  // 004DA397 jnbe 0x004DA478
    if (c.eax == 0x41A569D7u) goto loc_004D9C3B;  // 004DA39D jz 0x004D9C3B
    if (c.eax <= 0x380A75C4u) {  // 004DA3A8 jnbe 0x004DA3FD
        if (c.eax == 0x380A75C4u) goto loc_004D9C00;  // 004DA3AA jz 0x004D9C00
        if (c.eax <= 0x34314719u) {  // 004DA3B5 jnbe 0x004DA3DD
            if (c.eax == 0x34314719u) goto loc_004D9DED;  // 004DA3B7 jz 0x004D9DED
            if (c.eax == 0x32292CF8u) goto loc_004D9C00;  // 004DA3C2 jz 0x004D9C00
            if (c.eax == 0x33197128u) goto loc_004D9D82;  // 004DA3CD jz 0x004D9D82
            zf = c.eax == 0x33A4EA6Cu;  // 004DA3D3 cmp eax, 0x33A4EA6C
            goto loc_004D9BFE;  // 004DA3D8 jmp 0x004D9BFE
        }
        if (c.eax == 0x358AD77Bu) goto loc_004D9EAB;  // 004DA3E2 jz 0x004D9EAB
        if (c.eax == 0x35EE66AFu) goto loc_004D9C3B;  // 004DA3ED jz 0x004D9C3B
        zf = c.eax == 0x35F3ABC6u;  // 004DA3F3 cmp eax, 0x35F3ABC6
        goto loc_004D9D7C;  // 004DA3F8 jmp 0x004D9D7C
    }
    if (c.eax > 0x3D130364u) goto loc_004DA463;  // 004DA402 jnbe 0x004DA463
    if (c.eax == 0x3D130364u) goto loc_004D9B68;  // 004DA404 jz 0x004D9B68
    if (c.eax == 0x384AD510u) goto loc_004DA426;  // 004DA40F jz 0x004DA426
    if (c.eax == 0x3873520Au) goto loc_004D9C3B;  // 004DA416 jz 0x004D9C3B
    zf = c.eax == 0x3BFCF651u;  // 004DA41C cmp eax, 0x3BFCF651
    goto loc_004D9D7C;  // 004DA421 jmp 0x004D9D7C
loc_004DA426:
    c.eax = R32(c.esp + 0x8u);  // 004DA426 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA42C jz 0x004DA434
        W32(c.eax, 0x0u);  // 004DA42E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA434 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA43A jz 0x004DA442
        W32(c.eax, 0x458F30u);  // 004DA43C mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA442 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA448 jz 0x004DA450
        W32(c.eax, 0x0u);  // 004DA44A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA450 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA456 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004DA45C mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004DA462 ret
loc_004DA463:
    if (c.eax == 0x3DBA7DEAu) goto loc_004D9C3B;  // 004DA468 jz 0x004D9C3B
    zf = c.eax == 0x3FD9BE84u;  // 004DA46E cmp eax, 0x3FD9BE84
    goto loc_004D9EA5;  // 004DA473 jmp 0x004D9EA5
loc_004DA478:
    if (c.eax <= 0x484FD687u) {  // 004DA47D jnbe 0x004DA4C7
        if (c.eax == 0x484FD687u) goto loc_004D9C00;  // 004DA47F jz 0x004D9C00
        if (c.eax <= 0x460BF109u) {  // 004DA48A jnbe 0x004DA4B2
            if (c.eax == 0x460BF109u) goto loc_004D9C00;  // 004DA48C jz 0x004D9C00
            if (c.eax == 0x41A849D7u) goto loc_004D9D82;  // 004DA497 jz 0x004D9D82
            if (c.eax == 0x4225D5C5u) goto loc_004DA1ED;  // 004DA4A2 jz 0x004DA1ED
            zf = c.eax == 0x42F377F3u;  // 004DA4A8 cmp eax, 0x42F377F3
            goto loc_004D9EA5;  // 004DA4AD jmp 0x004D9EA5
        }
        if (c.eax == 0x46861906u) goto loc_004D9D82;  // 004DA4B7 jz 0x004D9D82
        zf = c.eax == 0x474F5086u;  // 004DA4BD cmp eax, 0x474F5086
        goto loc_004D9C80;  // 004DA4C2 jmp 0x004D9C80
    }
    if (c.eax <= 0x4C5A47B9u) {  // 004DA4CC jnbe 0x004DA4F4
        if (c.eax == 0x4C5A47B9u) goto loc_004D9C00;  // 004DA4CE jz 0x004D9C00
        if (c.eax == 0x4A3B5A6Cu) goto loc_004D9C00;  // 004DA4D9 jz 0x004D9C00
        if (c.eax == 0x4AF51227u) goto loc_004D9C00;  // 004DA4E4 jz 0x004D9C00
        zf = c.eax == 0x4B1FAFE5u;  // 004DA4EA cmp eax, 0x4B1FAFE5
        goto loc_004D9BFE;  // 004DA4EF jmp 0x004D9BFE
    }
    if (c.eax == 0x4C7E3571u) goto loc_004D9C00;  // 004DA4F9 jz 0x004D9C00
    zf = c.eax == 0x4C9E9556u;  // 004DA4FF cmp eax, 0x4C9E9556
    goto loc_004DA1E7;  // 004DA504 jmp 0x004DA1E7
loc_004DA509:
    if (c.eax > 0x5CD3D8B8u) goto loc_004DA635;  // 004DA50E jnbe 0x004DA635
    if (c.eax == 0x5CD3D8B8u) goto loc_004D9C00;  // 004DA514 jz 0x004D9C00
    if (c.eax > 0x552CFCABu) goto loc_004DA5F3;  // 004DA51F jnbe 0x004DA5F3
    if (c.eax == 0x552CFCABu) goto loc_004D9DED;  // 004DA525 jz 0x004D9DED
    if (c.eax > 0x512D9463u) goto loc_004DA5D3;  // 004DA530 jnbe 0x004DA5D3
    if (c.eax == 0x512D9463u) goto loc_004DA596;  // 004DA536 jz 0x004DA596
    if (c.eax == 0x4D917BA7u) goto loc_004D9C00;  // 004DA53D jz 0x004D9C00
    if (c.eax == 0x4DE32B74u) goto loc_004D9EAB;  // 004DA548 jz 0x004D9EAB
    if (c.eax != 0x4F7C0A56u) goto loc_004D9C38;  // 004DA553 jnz 0x004D9C38
loc_004DA559:
    c.eax = R32(c.esp + 0x8u);  // 004DA559 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA55F jz 0x004DA567
        W32(c.eax, 0x0u);  // 004DA561 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA567 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA56D jz 0x004DA575
        W32(c.eax, 0x45D030u);  // 004DA56F mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA575 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA57B jz 0x004DA583
        W32(c.eax, 0x0u);  // 004DA57D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA583 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA589 jz 0x004D9C38
    W32(c.eax, 0x45E330u);  // 004DA58F mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004DA595 ret
loc_004DA596:
    c.eax = R32(c.esp + 0x8u);  // 004DA596 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA59C jz 0x004DA5A4
        W32(c.eax, 0x0u);  // 004DA59E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA5A4 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA5AA jz 0x004DA5B2
        W32(c.eax, 0x45E1B0u);  // 004DA5AC mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA5B2 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA5B8 jz 0x004DA5C0
        W32(c.eax, 0x0u);  // 004DA5BA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA5C0 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA5C6 jz 0x004D9C38
    W32(c.eax, 0x45E330u);  // 004DA5CC mov dword ptr [eax], 0x45E330
    return Ret(c);  // 004DA5D2 ret
loc_004DA5D3:
    if (c.eax == 0x515816FAu) goto loc_004D9C3B;  // 004DA5D8 jz 0x004D9C3B
    if (c.eax == 0x521B4BF0u) goto loc_004D9C00;  // 004DA5E3 jz 0x004D9C00
    zf = c.eax == 0x54E90118u;  // 004DA5E9 cmp eax, 0x54E90118
    goto loc_004D9BFE;  // 004DA5EE jmp 0x004D9BFE
loc_004DA5F3:
    if (c.eax <= 0x58489939u) {  // 004DA5F8 jnbe 0x004DA620
        if (c.eax == 0x58489939u) goto loc_004D9D82;  // 004DA5FA jz 0x004D9D82
        if (c.eax == 0x5553515Du) goto loc_004DA1ED;  // 004DA605 jz 0x004DA1ED
        if (c.eax == 0x55576ED6u) goto loc_004D9D82;  // 004DA610 jz 0x004D9D82
        zf = c.eax == 0x56AED3DAu;  // 004DA616 cmp eax, 0x56AED3DA
        goto loc_004D9BFE;  // 004DA61B jmp 0x004D9BFE
    }
    if (c.eax == 0x599FDCF6u) goto loc_004D9C00;  // 004DA625 jz 0x004D9C00
    zf = c.eax == 0x59CB9DD1u;  // 004DA62B cmp eax, 0x59CB9DD1
    goto loc_004D9EA5;  // 004DA630 jmp 0x004D9EA5
loc_004DA635:
    if (c.eax <= 0x60A41C54u) {  // 004DA63A jnbe 0x004DA684
        if (c.eax == 0x60A41C54u) goto loc_004D9C00;  // 004DA63C jz 0x004D9C00
        if (c.eax <= 0x60046515u) {  // 004DA647 jnbe 0x004DA66F
            if (c.eax == 0x60046515u) goto loc_004D9C00;  // 004DA649 jz 0x004D9C00
            if (c.eax == 0x5E1A2A0Cu) goto loc_004D9C00;  // 004DA654 jz 0x004D9C00
            if (c.eax == 0x5E241A2Au) goto loc_004D9D33;  // 004DA65F jz 0x004D9D33
            zf = c.eax == 0x5F01D656u;  // 004DA665 cmp eax, 0x5F01D656
            goto loc_004D9BFE;  // 004DA66A jmp 0x004D9BFE
        }
        if (c.eax == 0x602384D4u) goto loc_004D9DED;  // 004DA674 jz 0x004D9DED
        zf = c.eax == 0x6067ECE3u;  // 004DA67A cmp eax, 0x6067ECE3
        goto loc_004D9BFE;  // 004DA67F jmp 0x004D9BFE
    }
    if (c.eax <= 0x644536D0u) {  // 004DA689 jnbe 0x004DA6B1
        if (c.eax == 0x644536D0u) goto loc_004D9C00;  // 004DA68B jz 0x004D9C00
        if (c.eax == 0x60D7DF22u) goto loc_004D9C00;  // 004DA696 jz 0x004D9C00
        if (c.eax == 0x62271501u) goto loc_004D9C00;  // 004DA6A1 jz 0x004D9C00
        zf = c.eax == 0x629AFC27u;  // 004DA6A7 cmp eax, 0x629AFC27
        goto loc_004D9BFE;  // 004DA6AC jmp 0x004D9BFE
    }
    if (c.eax == 0x64D387A6u) goto loc_004D9D82;  // 004DA6B6 jz 0x004D9D82
    zf = c.eax == 0x65637EE2u;  // 004DA6BC cmp eax, 0x65637EE2
    goto loc_004DB59C;  // 004DA6C1 jmp 0x004DB59C
loc_004DA6C6:
    if (c.eax <= 0x766FE577u) {  // 004DA6CB jnbe 0x004DA852
        if (c.eax == 0x766FE577u) goto loc_004D9C3B;  // 004DA6D1 jz 0x004D9C3B
        if (c.eax <= 0x6E688ECDu) {  // 004DA6DC jnbe 0x004DA7C1
            if (c.eax == 0x6E688ECDu) goto loc_004DA1ED;  // 004DA6E2 jz 0x004DA1ED
            if (c.eax <= 0x6BD99ABBu) {  // 004DA6ED jnbe 0x004DA77F
                if (c.eax != 0x6BD99ABBu) {  // 004DA6F3 jz 0x004DA742
                    if (c.eax <= 0x677E856Bu) {  // 004DA6FA jnbe 0x004DA722
                        if (c.eax == 0x677E856Bu) goto loc_004DA596;  // 004DA6FC jz 0x004DA596
                        if (c.eax == 0x66973BEEu) goto loc_004D9B68;  // 004DA707 jz 0x004D9B68
                        if (c.eax == 0x66A44409u) goto loc_004D9B68;  // 004DA712 jz 0x004D9B68
                        zf = c.eax == 0x66DB43F0u;  // 004DA718 cmp eax, 0x66DB43F0
                        goto loc_004D9C39;  // 004DA71D jmp 0x004D9C39
                    }
                    if (c.eax == 0x682EA6E9u) goto loc_004D9B68;  // 004DA727 jz 0x004D9B68
                    if (c.eax == 0x6937C3B9u) goto loc_004D9C3B;  // 004DA732 jz 0x004D9C3B
                    zf = c.eax == 0x6A80EC39u;  // 004DA738 cmp eax, 0x6A80EC39
                    goto loc_004D9C39;  // 004DA73D jmp 0x004D9C39
                }
                c.eax = R32(c.esp + 0x8u);  // 004DA742 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DA748 jz 0x004DA750
                    W32(c.eax, 0x0u);  // 004DA74A mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DA750 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DA756 jz 0x004DA75E
                    W32(c.eax, 0x458F30u);  // 004DA758 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 004DA75E mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DA764 jz 0x004DA76C
                    W32(c.eax, 0x0u);  // 004DA766 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DA76C mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DA772 jz 0x004D9C38
                W32(c.eax, 0x458EC0u);  // 004DA778 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 004DA77E ret
            }
            if (c.eax <= 0x6D482943u) {  // 004DA784 jnbe 0x004DA7AC
                if (c.eax == 0x6D482943u) goto loc_004D9D82;  // 004DA786 jz 0x004D9D82
                if (c.eax == 0x6C663E5Fu) goto loc_004D9C3B;  // 004DA791 jz 0x004D9C3B
                if (c.eax == 0x6C663F49u) goto loc_004D9C3B;  // 004DA79C jz 0x004D9C3B
                zf = c.eax == 0x6CFAD87Au;  // 004DA7A2 cmp eax, 0x6CFAD87A
                goto loc_004D9D7C;  // 004DA7A7 jmp 0x004D9D7C
            }
            if (c.eax == 0x6DCB7C56u) goto loc_004D9C82;  // 004DA7B1 jz 0x004D9C82
            zf = c.eax == 0x6E62EEDDu;  // 004DA7B7 cmp eax, 0x6E62EEDD
            goto loc_004D9C39;  // 004DA7BC jmp 0x004D9C39
        }
        if (c.eax <= 0x73623F0Du) {  // 004DA7C6 jnbe 0x004DA810
            if (c.eax == 0x73623F0Du) goto loc_004D9C00;  // 004DA7C8 jz 0x004D9C00
            if (c.eax <= 0x7212D405u) {  // 004DA7D3 jnbe 0x004DA7FB
                if (c.eax == 0x7212D405u) goto loc_004D9C00;  // 004DA7D5 jz 0x004D9C00
                if (c.eax == 0x6F631B0Eu) goto loc_004D9EAB;  // 004DA7E0 jz 0x004D9EAB
                if (c.eax == 0x6FF72745u) goto loc_004DA8EB;  // 004DA7EB jz 0x004DA8EB
                zf = c.eax == 0x70C2E5BBu;  // 004DA7F1 cmp eax, 0x70C2E5BB
                goto loc_004D9BFE;  // 004DA7F6 jmp 0x004D9BFE
            }
            if (c.eax == 0x7212D513u) goto loc_004D9C00;  // 004DA800 jz 0x004D9C00
            zf = c.eax == 0x72E59FFDu;  // 004DA806 cmp eax, 0x72E59FFD
            goto loc_004D9EA5;  // 004DA80B jmp 0x004D9EA5
        }
        if (c.eax <= 0x75C85F71u) {  // 004DA815 jnbe 0x004DA83D
            if (c.eax == 0x75C85F71u) goto loc_004D9DED;  // 004DA817 jz 0x004D9DED
            if (c.eax == 0x747CDE6Cu) goto loc_004D9C00;  // 004DA822 jz 0x004D9C00
            if (c.eax == 0x75545F54u) goto loc_004D9D82;  // 004DA82D jz 0x004D9D82
            zf = c.eax == 0x7599373Du;  // 004DA833 cmp eax, 0x7599373D
            goto loc_004D9BFE;  // 004DA838 jmp 0x004D9BFE
        }
        if (c.eax == 0x75F8CAEAu) goto loc_004D9D82;  // 004DA842 jz 0x004D9D82
        zf = c.eax == 0x764918AEu;  // 004DA848 cmp eax, 0x764918AE
        goto loc_004D9EA5;  // 004DA84D jmp 0x004D9EA5
    }
    if (c.eax > 0x7BC62F6Eu) goto loc_004DA93D;  // 004DA857 jnbe 0x004DA93D
    if (c.eax == 0x7BC62F6Eu) goto loc_004D9EAB;  // 004DA85D jz 0x004D9EAB
    if (c.eax <= 0x7954A99Eu) {  // 004DA868 jnbe 0x004DA8BD
        if (c.eax == 0x7954A99Eu) goto loc_004D9C00;  // 004DA86A jz 0x004D9C00
        if (c.eax <= 0x7790B9A1u) {  // 004DA875 jnbe 0x004DA89D
            if (c.eax == 0x7790B9A1u) goto loc_004D9C00;  // 004DA877 jz 0x004D9C00
            if (c.eax == 0x77123C0Fu) goto loc_004D9C00;  // 004DA882 jz 0x004D9C00
            if (c.eax == 0x77123D19u) goto loc_004D9C00;  // 004DA88D jz 0x004D9C00
            zf = c.eax == 0x77749BE9u;  // 004DA893 cmp eax, 0x77749BE9
            goto loc_004D9BFE;  // 004DA898 jmp 0x004D9BFE
        }
        if (c.eax == 0x77F1E6FAu) goto loc_004D9C00;  // 004DA8A2 jz 0x004D9C00
        if (c.eax == 0x78063481u) goto loc_004D9C00;  // 004DA8AD jz 0x004D9C00
        zf = c.eax == 0x788065EBu;  // 004DA8B3 cmp eax, 0x788065EB
        goto loc_004D9DE7;  // 004DA8B8 jmp 0x004D9DE7
    }
    if (c.eax > 0x7B1E85BAu) goto loc_004DA928;  // 004DA8C2 jnbe 0x004DA928
    if (c.eax == 0x7B1E85BAu) goto loc_004D9C00;  // 004DA8C4 jz 0x004D9C00
    if (c.eax == 0x7A6BF1DDu) goto loc_004D9D82;  // 004DA8CF jz 0x004D9D82
    if (c.eax == 0x7AB1FDF4u) goto loc_004D9C00;  // 004DA8DA jz 0x004D9C00
    zf = c.eax == 0x7AEB941Au;  // 004DA8E0 cmp eax, 0x7AEB941A
loc_004DA8E5:
    if (!zf) goto loc_004D9C38;  // 004DA8E5 jnz 0x004D9C38
loc_004DA8EB:
    c.eax = R32(c.esp + 0x8u);  // 004DA8EB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DA8F1 jz 0x004DA8F9
        W32(c.eax, 0x0u);  // 004DA8F3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DA8F9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DA8FF jz 0x004DA907
        W32(c.eax, 0x458E40u);  // 004DA901 mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 004DA907 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DA90D jz 0x004DA915
        W32(c.eax, 0x0u);  // 004DA90F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DA915 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DA91B jz 0x004D9C38
    W32(c.eax, 0x458F20u);  // 004DA921 mov dword ptr [eax], 0x458F20
    return Ret(c);  // 004DA927 ret
loc_004DA928:
    if (c.eax == 0x7B6F1CB4u) goto loc_004D9DED;  // 004DA92D jz 0x004D9DED
    zf = c.eax == 0x7B74EA2Fu;  // 004DA933 cmp eax, 0x7B74EA2F
    goto loc_004D9BFE;  // 004DA938 jmp 0x004D9BFE
loc_004DA93D:
    if (c.eax <= 0x8064B64Fu) {  // 004DA942 jnbe 0x004DA98C
        if (c.eax == 0x8064B64Fu) goto loc_004D9D82;  // 004DA944 jz 0x004D9D82
        if (c.eax <= 0x7FA1FC35u) {  // 004DA94F jnbe 0x004DA977
            if (c.eax == 0x7FA1FC35u) goto loc_004D9C00;  // 004DA951 jz 0x004D9C00
            if (c.eax == 0x7C52AC8Eu) goto loc_004D9D82;  // 004DA95C jz 0x004D9D82
            if (c.eax == 0x7D9F2C49u) goto loc_004DA1ED;  // 004DA967 jz 0x004DA1ED
            zf = c.eax == 0x7F3C9F90u;  // 004DA96D cmp eax, 0x7F3C9F90
            goto loc_004D9BFE;  // 004DA972 jmp 0x004D9BFE
        }
        if (c.eax == 0x8007A3D3u) goto loc_004D9D82;  // 004DA97C jz 0x004D9D82
        zf = c.eax == 0x8035694Du;  // 004DA982 cmp eax, 0x8035694D
        goto loc_004D9D7C;  // 004DA987 jmp 0x004D9D7C
    }
    if (c.eax <= 0x80CAB64Fu) {  // 004DA991 jnbe 0x004DA9B9
        if (c.eax == 0x80CAB64Fu) goto loc_004D9C00;  // 004DA993 jz 0x004D9C00
        if (c.eax == 0x80658B23u) goto loc_004D9C00;  // 004DA99E jz 0x004D9C00
        if (c.eax == 0x807116C4u) goto loc_004D9C3B;  // 004DA9A9 jz 0x004D9C3B
        zf = c.eax == 0x80BDB846u;  // 004DA9AF cmp eax, 0x80BDB846
        goto loc_004D9DE7;  // 004DA9B4 jmp 0x004D9DE7
    }
    if (c.eax == 0x81047339u) goto loc_004D9D82;  // 004DA9BE jz 0x004D9D82
    zf = c.eax == 0x8109A0A9u;  // 004DA9C4 cmp eax, 0x8109A0A9
    goto loc_004D9BFE;  // 004DA9C9 jmp 0x004D9BFE
loc_004DA9CE:
    if (c.eax <= 0xBE944753u) {  // 004DA9D3 jnbe 0x004DAF81
        if (c.eax == 0xBE944753u) goto loc_004D9DED;  // 004DA9D9 jz 0x004D9DED
        if (c.eax <= 0xA0A79061u) {  // 004DA9E4 jnbe 0x004DACBB
            if (c.eax == 0xA0A79061u) goto loc_004D9C00;  // 004DA9EA jz 0x004D9C00
            if (c.eax <= 0x93655872u) {  // 004DA9F5 jnbe 0x004DAB3F
                if (c.eax == 0x93655872u) goto loc_004D9C3B;  // 004DA9FB jz 0x004D9C3B
                if (c.eax <= 0x88C31FB5u) {  // 004DAA06 jnbe 0x004DAAAE
                    if (c.eax == 0x88C31FB5u) goto loc_004D9C00;  // 004DAA0C jz 0x004D9C00
                    if (c.eax <= 0x83CCAF2Au) {  // 004DAA17 jnbe 0x004DAA6C
                        if (c.eax == 0x83CCAF2Au) goto loc_004D9DED;  // 004DAA19 jz 0x004D9DED
                        if (c.eax <= 0x81EA0DD3u) {  // 004DAA24 jnbe 0x004DAA4C
                            if (c.eax == 0x81EA0DD3u) goto loc_004D9D82;  // 004DAA26 jz 0x004D9D82
                            if (c.eax == 0x8135A338u) goto loc_004D9C00;  // 004DAA31 jz 0x004D9C00
                            if (c.eax == 0x8166D37Cu) goto loc_004D9C3B;  // 004DAA3C jz 0x004D9C3B
                            zf = c.eax == 0x8177124Fu;  // 004DAA42 cmp eax, 0x8177124F
                            goto loc_004D9BFE;  // 004DAA47 jmp 0x004D9BFE
                        }
                        if (c.eax == 0x81F1FDCBu) goto loc_004D9EAB;  // 004DAA51 jz 0x004D9EAB
                        if (c.eax == 0x83048760u) goto loc_004D9D82;  // 004DAA5C jz 0x004D9D82
                        zf = c.eax == 0x838D6A89u;  // 004DAA62 cmp eax, 0x838D6A89
                        goto loc_004D9C39;  // 004DAA67 jmp 0x004D9C39
                    }
                    if (c.eax <= 0x85644AAAu) {  // 004DAA71 jnbe 0x004DAA99
                        if (c.eax == 0x85644AAAu) goto loc_004DA559;  // 004DAA73 jz 0x004DA559
                        if (c.eax == 0x846E35F4u) goto loc_004D9C00;  // 004DAA7E jz 0x004D9C00
                        if (c.eax == 0x846E4EEAu) goto loc_004DA8EB;  // 004DAA89 jz 0x004DA8EB
                        zf = c.eax == 0x8473DD9Du;  // 004DAA8F cmp eax, 0x8473DD9D
                        goto loc_004D9BFE;  // 004DAA94 jmp 0x004D9BFE
                    }
                    if (c.eax == 0x872C50BFu) goto loc_004D9C00;  // 004DAA9E jz 0x004D9C00
                    zf = c.eax == 0x88260B0Du;  // 004DAAA4 cmp eax, 0x88260B0D
                    goto loc_004D9DE7;  // 004DAAA9 jmp 0x004D9DE7
                }
                if (c.eax <= 0x8CB5047Au) {  // 004DAAB3 jnbe 0x004DAAFD
                    if (c.eax == 0x8CB5047Au) goto loc_004D9EAB;  // 004DAAB5 jz 0x004D9EAB
                    if (c.eax <= 0x8BBE4822u) {  // 004DAAC0 jnbe 0x004DAAE8
                        if (c.eax == 0x8BBE4822u) goto loc_004D9C00;  // 004DAAC2 jz 0x004D9C00
                        if (c.eax == 0x8903EF3Cu) goto loc_004D9DED;  // 004DAACD jz 0x004D9DED
                        if (c.eax == 0x8969D6D6u) goto loc_004D9D33;  // 004DAAD8 jz 0x004D9D33
                        zf = c.eax == 0x8B05303Fu;  // 004DAADE cmp eax, 0x8B05303F
                        goto loc_004DA8E5;  // 004DAAE3 jmp 0x004DA8E5
                    }
                    if (c.eax == 0x8BBF13FEu) goto loc_004D9C00;  // 004DAAED jz 0x004D9C00
                    zf = c.eax == 0x8C05EF86u;  // 004DAAF3 cmp eax, 0x8C05EF86
                    goto loc_004D9BFE;  // 004DAAF8 jmp 0x004D9BFE
                }
                if (c.eax <= 0x916AA46Cu) {  // 004DAB02 jnbe 0x004DAB2A
                    if (c.eax == 0x916AA46Cu) goto loc_004D9C00;  // 004DAB04 jz 0x004D9C00
                    if (c.eax == 0x8EF2AD7Cu) goto loc_004D9C00;  // 004DAB0F jz 0x004D9C00
                    if (c.eax == 0x900ED884u) goto loc_004D9C00;  // 004DAB1A jz 0x004D9C00
                    zf = c.eax == 0x90E6CDC7u;  // 004DAB20 cmp eax, 0x90E6CDC7
                    goto loc_004DA1E7;  // 004DAB25 jmp 0x004DA1E7
                }
                if (c.eax == 0x93348A05u) goto loc_004D9B68;  // 004DAB2F jz 0x004D9B68
                zf = c.eax == 0x93572AC3u;  // 004DAB35 cmp eax, 0x93572AC3
                goto loc_004D9D7C;  // 004DAB3A jmp 0x004D9D7C
            }
            if (c.eax <= 0x9A652FCDu) {  // 004DAB44 jnbe 0x004DABEC
                if (c.eax == 0x9A652FCDu) goto loc_004D9C00;  // 004DAB4A jz 0x004D9C00
                if (c.eax <= 0x97C82B3Du) {  // 004DAB55 jnbe 0x004DABAA
                    if (c.eax == 0x97C82B3Du) goto loc_004D9C00;  // 004DAB57 jz 0x004D9C00
                    if (c.eax <= 0x95EC6A8Du) {  // 004DAB62 jnbe 0x004DAB8A
                        if (c.eax == 0x95EC6A8Du) goto loc_004D9C00;  // 004DAB64 jz 0x004D9C00
                        if (c.eax == 0x93C3CF6Cu) goto loc_004D9C00;  // 004DAB6F jz 0x004D9C00
                        if (c.eax == 0x94CE2DCBu) goto loc_004D9C00;  // 004DAB7A jz 0x004D9C00
                        zf = c.eax == 0x95B9EDC3u;  // 004DAB80 cmp eax, 0x95B9EDC3
                        goto loc_004D9BFE;  // 004DAB85 jmp 0x004D9BFE
                    }
                    if (c.eax == 0x96F9883Fu) goto loc_004D9C00;  // 004DAB8F jz 0x004D9C00
                    if (c.eax == 0x976440C4u) goto loc_004D9D82;  // 004DAB9A jz 0x004D9D82
                    zf = c.eax == 0x97C730FDu;  // 004DABA0 cmp eax, 0x97C730FD
                    goto loc_004D9EA5;  // 004DABA5 jmp 0x004D9EA5
                }
                if (c.eax <= 0x99CB8902u) {  // 004DABAF jnbe 0x004DABD7
                    if (c.eax == 0x99CB8902u) goto loc_004D9C00;  // 004DABB1 jz 0x004D9C00
                    if (c.eax == 0x98B54D9Fu) goto loc_004D9C3B;  // 004DABBC jz 0x004D9C3B
                    if (c.eax == 0x98D8D171u) goto loc_004D9DED;  // 004DABC7 jz 0x004D9DED
                    zf = c.eax == 0x99CA82D7u;  // 004DABCD cmp eax, 0x99CA82D7
                    goto loc_004D9D7C;  // 004DABD2 jmp 0x004D9D7C
                }
                if (c.eax == 0x99CCF0CCu) goto loc_004D9C00;  // 004DABDC jz 0x004D9C00
                zf = c.eax == 0x9A44DF1Eu;  // 004DABE2 cmp eax, 0x9A44DF1E
                goto loc_004D9C39;  // 004DABE7 jmp 0x004D9C39
            }
            if (c.eax <= 0x9DC74345u) {  // 004DABF1 jnbe 0x004DAC3B
                if (c.eax == 0x9DC74345u) goto loc_004D9B68;  // 004DABF3 jz 0x004D9B68
                if (c.eax <= 0x9C0E3C3Du) {  // 004DABFE jnbe 0x004DAC26
                    if (c.eax == 0x9C0E3C3Du) goto loc_004D9C00;  // 004DAC00 jz 0x004D9C00
                    if (c.eax == 0x9A7145F5u) goto loc_004D9B68;  // 004DAC0B jz 0x004D9B68
                    if (c.eax == 0x9AEC9C1Au) goto loc_004D9C00;  // 004DAC16 jz 0x004D9C00
                    zf = c.eax == 0x9AF3E4C4u;  // 004DAC1C cmp eax, 0x9AF3E4C4
                    goto loc_004D9B62;  // 004DAC21 jmp 0x004D9B62
                }
                if (c.eax == 0x9C1519ACu) goto loc_004D9D82;  // 004DAC2B jz 0x004D9D82
                zf = c.eax == 0x9CAD0B77u;  // 004DAC31 cmp eax, 0x9CAD0B77
                goto loc_004D9BFE;  // 004DAC36 jmp 0x004D9BFE
            }
            if (c.eax <= 0x9F19950Cu) {  // 004DAC40 jnbe 0x004DACA6
                if (c.eax == 0x9F19950Cu) goto loc_004D9D82;  // 004DAC42 jz 0x004D9D82
                if (c.eax == 0x9E8B61C4u) goto loc_004D9D82;  // 004DAC4D jz 0x004D9D82
                if (c.eax == 0x9ECCE58Au) goto loc_004D9D33;  // 004DAC58 jz 0x004D9D33
                if (c.eax != 0x9EF08B23u) goto loc_004D9C38;  // 004DAC63 jnz 0x004D9C38
                c.eax = R32(c.esp + 0x8u);  // 004DAC69 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DAC6F jz 0x004DAC77
                    W32(c.eax, 0x0u);  // 004DAC71 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DAC77 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DAC7D jz 0x004DAC85
                    W32(c.eax, 0x45E1B0u);  // 004DAC7F mov dword ptr [eax], 0x45E1B0
                }
                c.eax = R32(c.esp + 0x10u);  // 004DAC85 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DAC8B jz 0x004DAC93
                    W32(c.eax, 0x0u);  // 004DAC8D mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DAC93 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DAC99 jz 0x004D9C38
                W32(c.eax, 0x45E330u);  // 004DAC9F mov dword ptr [eax], 0x45E330
                return Ret(c);  // 004DACA5 ret
            }
            if (c.eax == 0xA027AABFu) goto loc_004D9C00;  // 004DACAB jz 0x004D9C00
            zf = c.eax == 0xA066A2F6u;  // 004DACB1 cmp eax, 0xA066A2F6
            goto loc_004D9D7C;  // 004DACB6 jmp 0x004D9D7C
        }
        if (c.eax <= 0xAFF9C3B8u) {  // 004DACC0 jnbe 0x004DAE43
            if (c.eax == 0xAFF9C3B8u) goto loc_004D9C3B;  // 004DACC6 jz 0x004D9C3B
            if (c.eax <= 0xAA35A0B5u) {  // 004DACD1 jnbe 0x004DAD79
                if (c.eax == 0xAA35A0B5u) goto loc_004D9C00;  // 004DACD7 jz 0x004D9C00
                if (c.eax <= 0xA33A251Du) {  // 004DACE2 jnbe 0x004DAD37
                    if (c.eax == 0xA33A251Du) goto loc_004D9C82;  // 004DACE4 jz 0x004D9C82
                    if (c.eax <= 0xA22FA6BAu) {  // 004DACEF jnbe 0x004DAD17
                        if (c.eax == 0xA22FA6BAu) goto loc_004D9C3B;  // 004DACF1 jz 0x004D9C3B
                        if (c.eax == 0xA171373Fu) goto loc_004D9C3B;  // 004DACFC jz 0x004D9C3B
                        if (c.eax == 0xA1763CC1u) goto loc_004D9D82;  // 004DAD07 jz 0x004D9D82
                        zf = c.eax == 0xA1930943u;  // 004DAD0D cmp eax, 0xA1930943
                        goto loc_004D9BFE;  // 004DAD12 jmp 0x004D9BFE
                    }
                    if (c.eax == 0xA264FBF5u) goto loc_004D9D82;  // 004DAD1C jz 0x004D9D82
                    if (c.eax == 0xA287DC52u) goto loc_004D9DED;  // 004DAD27 jz 0x004D9DED
                    zf = c.eax == 0xA31C116Eu;  // 004DAD2D cmp eax, 0xA31C116E
                    goto loc_004D9BFE;  // 004DAD32 jmp 0x004D9BFE
                }
                if (c.eax <= 0xA7AD4A18u) {  // 004DAD3C jnbe 0x004DAD64
                    if (c.eax == 0xA7AD4A18u) goto loc_004D9C00;  // 004DAD3E jz 0x004D9C00
                    if (c.eax == 0xA3B8E90Eu) goto loc_004D9C3B;  // 004DAD49 jz 0x004D9C3B
                    if (c.eax == 0xA3D681E3u) goto loc_004D9D82;  // 004DAD54 jz 0x004D9D82
                    zf = c.eax == 0xA78B2C24u;  // 004DAD5A cmp eax, 0xA78B2C24
                    goto loc_004DB59C;  // 004DAD5F jmp 0x004DB59C
                }
                if (c.eax == 0xA8CD6CB7u) goto loc_004D9C00;  // 004DAD69 jz 0x004D9C00
                zf = c.eax == 0xA8CE4655u;  // 004DAD6F cmp eax, 0xA8CE4655
                goto loc_004D9BFE;  // 004DAD74 jmp 0x004D9BFE
            }
            if (c.eax <= 0xAD8F34A0u) {  // 004DAD7E jnbe 0x004DADC8
                if (c.eax == 0xAD8F34A0u) goto loc_004D9C00;  // 004DAD80 jz 0x004D9C00
                if (c.eax <= 0xAC835695u) {  // 004DAD8B jnbe 0x004DADB3
                    if (c.eax == 0xAC835695u) goto loc_004D9DED;  // 004DAD8D jz 0x004D9DED
                    if (c.eax == 0xAA3CDDDEu) goto loc_004D9DED;  // 004DAD98 jz 0x004D9DED
                    if (c.eax == 0xAA7E54B7u) goto loc_004D9C00;  // 004DADA3 jz 0x004D9C00
                    zf = c.eax == 0xABC1DF0Au;  // 004DADA9 cmp eax, 0xABC1DF0A
                    goto loc_004D9BFE;  // 004DADAE jmp 0x004D9BFE
                }
                if (c.eax == 0xAC91E5FBu) goto loc_004D9C00;  // 004DADB8 jz 0x004D9C00
                zf = c.eax == 0xAD6D6FD5u;  // 004DADBE cmp eax, 0xAD6D6FD5
                goto loc_004D9BFE;  // 004DADC3 jmp 0x004D9BFE
            }
            if (c.eax <= 0xAEE61F94u) {  // 004DADCD jnbe 0x004DAE2E
                if (c.eax == 0xAEE61F94u) goto loc_004D9D82;  // 004DADCF jz 0x004D9D82
                if (c.eax != 0xAEAE4E0Bu) {  // 004DADDA jz 0x004DADF1
                    if (c.eax == 0xAEB1527Du) goto loc_004D9B68;  // 004DADE1 jz 0x004D9B68
                    zf = c.eax == 0xAEE44119u;  // 004DADE7 cmp eax, 0xAEE44119
                    goto loc_004DB59C;  // 004DADEC jmp 0x004DB59C
                }
                c.eax = R32(c.esp + 0x8u);  // 004DADF1 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DADF7 jz 0x004DADFF
                    W32(c.eax, 0x0u);  // 004DADF9 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DADFF mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DAE05 jz 0x004DAE0D
                    W32(c.eax, 0x45E2D0u);  // 004DAE07 mov dword ptr [eax], 0x45E2D0
                }
                c.eax = R32(c.esp + 0x10u);  // 004DAE0D mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DAE13 jz 0x004DAE1B
                    W32(c.eax, 0x0u);  // 004DAE15 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DAE1B mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DAE21 jz 0x004D9C38
                W32(c.eax, 0x45E330u);  // 004DAE27 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 004DAE2D ret
            }
            if (c.eax == 0xAF6FD78Fu) goto loc_004DA1ED;  // 004DAE33 jz 0x004DA1ED
            zf = c.eax == 0xAFF32D79u;  // 004DAE39 cmp eax, 0xAFF32D79
            goto loc_004D9D7C;  // 004DAE3E jmp 0x004D9D7C
        }
        if (c.eax <= 0xB66101F1u) {  // 004DAE48 jnbe 0x004DAEF0
            if (c.eax == 0xB66101F1u) goto loc_004D9C00;  // 004DAE4E jz 0x004D9C00
            if (c.eax <= 0xB3845CC4u) {  // 004DAE59 jnbe 0x004DAEAE
                if (c.eax == 0xB3845CC4u) goto loc_004D9C3B;  // 004DAE5B jz 0x004D9C3B
                if (c.eax <= 0xB217897Fu) {  // 004DAE66 jnbe 0x004DAE8E
                    if (c.eax == 0xB217897Fu) goto loc_004DA8EB;  // 004DAE68 jz 0x004DA8EB
                    if (c.eax == 0xB0996BDCu) goto loc_004D9D33;  // 004DAE73 jz 0x004D9D33
                    if (c.eax == 0xB13F0C5Eu) goto loc_004D9D82;  // 004DAE7E jz 0x004D9D82
                    zf = c.eax == 0xB1812439u;  // 004DAE84 cmp eax, 0xB1812439
                    goto loc_004D9B62;  // 004DAE89 jmp 0x004D9B62
                }
                if (c.eax == 0xB2F8556Fu) goto loc_004D9DED;  // 004DAE93 jz 0x004D9DED
                if (c.eax == 0xB31E91B0u) goto loc_004D9C00;  // 004DAE9E jz 0x004D9C00
                zf = c.eax == 0xB330B301u;  // 004DAEA4 cmp eax, 0xB330B301
                goto loc_004D9BFE;  // 004DAEA9 jmp 0x004D9BFE
            }
            if (c.eax <= 0xB5EA7CDFu) {  // 004DAEB3 jnbe 0x004DAEDB
                if (c.eax == 0xB5EA7CDFu) goto loc_004D9C00;  // 004DAEB5 jz 0x004D9C00
                if (c.eax == 0xB42C3B83u) goto loc_004D9C00;  // 004DAEC0 jz 0x004D9C00
                if (c.eax == 0xB527D7F6u) goto loc_004D9D33;  // 004DAECB jz 0x004D9D33
                zf = c.eax == 0xB5B3A1F8u;  // 004DAED1 cmp eax, 0xB5B3A1F8
                goto loc_004D9BFE;  // 004DAED6 jmp 0x004D9BFE
            }
            if (c.eax == 0xB5EF42C3u) goto loc_004D9C00;  // 004DAEE0 jz 0x004D9C00
            zf = c.eax == 0xB61A7388u;  // 004DAEE6 cmp eax, 0xB61A7388
            goto loc_004D9BFE;  // 004DAEEB jmp 0x004D9BFE
        }
        if (c.eax <= 0xB8EAFADDu) {  // 004DAEF5 jnbe 0x004DAF3F
            if (c.eax == 0xB8EAFADDu) goto loc_004D9D82;  // 004DAEF7 jz 0x004D9D82
            if (c.eax <= 0xB8826C68u) {  // 004DAF02 jnbe 0x004DAF2A
                if (c.eax == 0xB8826C68u) goto loc_004D9C00;  // 004DAF04 jz 0x004D9C00
                if (c.eax == 0xB6ABDC5Eu) goto loc_004D9D82;  // 004DAF0F jz 0x004D9D82
                if (c.eax == 0xB7F3F874u) goto loc_004D9EAB;  // 004DAF1A jz 0x004D9EAB
                zf = c.eax == 0xB873524Fu;  // 004DAF20 cmp eax, 0xB873524F
                goto loc_004D9C39;  // 004DAF25 jmp 0x004D9C39
            }
            if (c.eax == 0xB89AEC99u) goto loc_004DA559;  // 004DAF2F jz 0x004DA559
            zf = c.eax == 0xB8E86881u;  // 004DAF35 cmp eax, 0xB8E86881
            goto loc_004D9B62;  // 004DAF3A jmp 0x004D9B62
        }
        if (c.eax <= 0xBB86CAB1u) {  // 004DAF44 jnbe 0x004DAF6C
            if (c.eax == 0xBB86CAB1u) goto loc_004D9C00;  // 004DAF46 jz 0x004D9C00
            if (c.eax == 0xB9766E80u) goto loc_004DA8EB;  // 004DAF51 jz 0x004DA8EB
            if (c.eax == 0xBAD1EF6Du) goto loc_004D9EAB;  // 004DAF5C jz 0x004D9EAB
            zf = c.eax == 0xBB50E708u;  // 004DAF62 cmp eax, 0xBB50E708
            goto loc_004D9EA5;  // 004DAF67 jmp 0x004D9EA5
        }
        if (c.eax == 0xBE149B8Cu) goto loc_004D9C3B;  // 004DAF71 jz 0x004D9C3B
        zf = c.eax == 0xBE5F9A9Fu;  // 004DAF77 cmp eax, 0xBE5F9A9F
        goto loc_004D9BFE;  // 004DAF7C jmp 0x004D9BFE
    }
    if (c.eax <= 0xDD7E1820u) {  // 004DAF86 jnbe 0x004DB2CE
        if (c.eax == 0xDD7E1820u) goto loc_004D9C00;  // 004DAF8C jz 0x004D9C00
        if (c.eax <= 0xCC043125u) {  // 004DAF97 jnbe 0x004DB190
            if (c.eax == 0xCC043125u) goto loc_004DA1ED;  // 004DAF9D jz 0x004DA1ED
            if (c.eax <= 0xC511E266u) {  // 004DAFA8 jnbe 0x004DB0C6
                if (c.eax != 0xC511E266u) {  // 004DAFAE jz 0x004DB089
                    if (c.eax <= 0xC0F54BD3u) {  // 004DAFB9 jnbe 0x004DB00E
                        if (c.eax == 0xC0F54BD3u) goto loc_004D9DED;  // 004DAFBB jz 0x004D9DED
                        if (c.eax <= 0xC07C63AAu) {  // 004DAFC6 jnbe 0x004DAFEE
                            if (c.eax == 0xC07C63AAu) goto loc_004D9C00;  // 004DAFC8 jz 0x004D9C00
                            if (c.eax == 0xBF1ECAAAu) goto loc_004D9D82;  // 004DAFD3 jz 0x004D9D82
                            if (c.eax == 0xBF9DC6E4u) goto loc_004D9C00;  // 004DAFDE jz 0x004D9C00
                            zf = c.eax == 0xBFC60F36u;  // 004DAFE4 cmp eax, 0xBFC60F36
                            goto loc_004D9EA5;  // 004DAFE9 jmp 0x004D9EA5
                        }
                        if (c.eax == 0xC0BB2676u) goto loc_004D9DED;  // 004DAFF3 jz 0x004D9DED
                        if (c.eax == 0xC0F54BD1u) goto loc_004D9DED;  // 004DAFFE jz 0x004D9DED
                        zf = c.eax == 0xC0F54BD2u;  // 004DB004 cmp eax, 0xC0F54BD2
                        goto loc_004D9DE7;  // 004DB009 jmp 0x004D9DE7
                    }
                    if (c.eax <= 0xC3F4BDFCu) {  // 004DB013 jnbe 0x004DB03B
                        if (c.eax == 0xC3F4BDFCu) goto loc_004DB5A2;  // 004DB015 jz 0x004DB5A2
                        if (c.eax == 0xC0F54BD4u) goto loc_004D9DED;  // 004DB020 jz 0x004D9DED
                        if (c.eax == 0xC25F482Cu) goto loc_004D9D82;  // 004DB02B jz 0x004D9D82
                        zf = c.eax == 0xC271A9CFu;  // 004DB031 cmp eax, 0xC271A9CF
                        goto loc_004D9D7C;  // 004DB036 jmp 0x004D9D7C
                    }
                    if (c.eax != 0xC4813666u) {  // 004DB040 jz 0x004DB04C
                        zf = c.eax == 0xC4A03F16u;  // 004DB042 cmp eax, 0xC4A03F16
                        goto loc_004D9D2D;  // 004DB047 jmp 0x004D9D2D
                    }
                    c.eax = R32(c.esp + 0x8u);  // 004DB04C mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 004DB052 jz 0x004DB05A
                        W32(c.eax, 0x0u);  // 004DB054 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 004DB05A mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 004DB060 jz 0x004DB068
                        W32(c.eax, 0x458EF0u);  // 004DB062 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 004DB068 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 004DB06E jz 0x004DB076
                        W32(c.eax, 0x0u);  // 004DB070 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 004DB076 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_004D9C38;  // 004DB07C jz 0x004D9C38
                    W32(c.eax, 0x458F20u);  // 004DB082 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 004DB088 ret
                }
                c.eax = R32(c.esp + 0x8u);  // 004DB089 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DB08F jz 0x004DB097
                    W32(c.eax, 0x0u);  // 004DB091 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DB097 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DB09D jz 0x004DB0A5
                    W32(c.eax, 0x458F30u);  // 004DB09F mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 004DB0A5 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DB0AB jz 0x004DB0B3
                    W32(c.eax, 0x0u);  // 004DB0AD mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DB0B3 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DB0B9 jz 0x004D9C38
                W32(c.eax, 0x458EC0u);  // 004DB0BF mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 004DB0C5 ret
            }
            if (c.eax <= 0xC8B638D8u) {  // 004DB0CB jnbe 0x004DB115
                if (c.eax == 0xC8B638D8u) goto loc_004D9C3B;  // 004DB0CD jz 0x004D9C3B
                if (c.eax <= 0xC54B0523u) {  // 004DB0D8 jnbe 0x004DB100
                    if (c.eax == 0xC54B0523u) goto loc_004D9DED;  // 004DB0DA jz 0x004D9DED
                    if (c.eax == 0xC51219A9u) goto loc_004DA1ED;  // 004DB0E5 jz 0x004DA1ED
                    if (c.eax == 0xC5121AEEu) goto loc_004D9D33;  // 004DB0F0 jz 0x004D9D33
                    zf = c.eax == 0xC548BCB7u;  // 004DB0F6 cmp eax, 0xC548BCB7
                    goto loc_004D9D2D;  // 004DB0FB jmp 0x004D9D2D
                }
                if (c.eax == 0xC6C08C3Fu) goto loc_004D9C00;  // 004DB105 jz 0x004D9C00
                zf = c.eax == 0xC786FA48u;  // 004DB10B cmp eax, 0xC786FA48
                goto loc_004D9BFE;  // 004DB110 jmp 0x004D9BFE
            }
            if (c.eax <= 0xCBA2ABE2u) {  // 004DB11A jnbe 0x004DB17B
                if (c.eax != 0xCBA2ABE2u) {  // 004DB11C jz 0x004DB13E
                    if (c.eax == 0xC8B639CEu) goto loc_004D9C3B;  // 004DB123 jz 0x004D9C3B
                    if (c.eax == 0xC904BB71u) goto loc_004D9C00;  // 004DB12E jz 0x004D9C00
                    zf = c.eax == 0xCAEBA6A6u;  // 004DB134 cmp eax, 0xCAEBA6A6
                    goto loc_004D9EA5;  // 004DB139 jmp 0x004D9EA5
                }
                c.eax = R32(c.esp + 0x8u);  // 004DB13E mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DB144 jz 0x004DB14C
                    W32(c.eax, 0x0u);  // 004DB146 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DB14C mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DB152 jz 0x004DB15A
                    W32(c.eax, 0x4E9BC0u);  // 004DB154 mov dword ptr [eax], 0x4E9BC0
                }
                c.eax = R32(c.esp + 0x10u);  // 004DB15A mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DB160 jz 0x004DB168
                    W32(c.eax, 0x0u);  // 004DB162 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DB168 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DB16E jz 0x004D9C38
                W32(c.eax, 0x4E9AA0u);  // 004DB174 mov dword ptr [eax], 0x4E9AA0
                return Ret(c);  // 004DB17A ret
            }
            if (c.eax == 0xCBFBA6D8u) goto loc_004D9C00;  // 004DB180 jz 0x004D9C00
            zf = c.eax == 0xCBFFAC0Du;  // 004DB186 cmp eax, 0xCBFFAC0D
            goto loc_004D9EA5;  // 004DB18B jmp 0x004D9EA5
        }
        if (c.eax <= 0xD66DCF8Cu) {  // 004DB195 jnbe 0x004DB23D
            if (c.eax == 0xD66DCF8Cu) goto loc_004D9C00;  // 004DB19B jz 0x004D9C00
            if (c.eax <= 0xD1C52A4Fu) {  // 004DB1A6 jnbe 0x004DB1FB
                if (c.eax == 0xD1C52A4Fu) goto loc_004D9D82;  // 004DB1A8 jz 0x004D9D82
                if (c.eax <= 0xCD84C908u) {  // 004DB1B3 jnbe 0x004DB1DB
                    if (c.eax == 0xCD84C908u) goto loc_004D9C00;  // 004DB1B5 jz 0x004D9C00
                    if (c.eax == 0xCC045C84u) goto loc_004DA8EB;  // 004DB1C0 jz 0x004DA8EB
                    if (c.eax == 0xCC2BACA1u) goto loc_004D9D82;  // 004DB1CB jz 0x004D9D82
                    zf = c.eax == 0xCC9734DCu;  // 004DB1D1 cmp eax, 0xCC9734DC
                    goto loc_004DA1E7;  // 004DB1D6 jmp 0x004DA1E7
                }
                if (c.eax == 0xCE29C482u) goto loc_004D9C00;  // 004DB1E0 jz 0x004D9C00
                if (c.eax == 0xCE8A66F4u) goto loc_004D9C3B;  // 004DB1EB jz 0x004D9C3B
                zf = c.eax == 0xCF1E52A5u;  // 004DB1F1 cmp eax, 0xCF1E52A5
                goto loc_004DA1E7;  // 004DB1F6 jmp 0x004DA1E7
            }
            if (c.eax <= 0xD510F90Eu) {  // 004DB200 jnbe 0x004DB228
                if (c.eax == 0xD510F90Eu) goto loc_004DA1ED;  // 004DB202 jz 0x004DA1ED
                if (c.eax == 0xD1FFDC84u) goto loc_004D9C00;  // 004DB20D jz 0x004D9C00
                if (c.eax == 0xD4133AF2u) goto loc_004D9C00;  // 004DB218 jz 0x004D9C00
                zf = c.eax == 0xD4D42A1Du;  // 004DB21E cmp eax, 0xD4D42A1D
                goto loc_004D9DE7;  // 004DB223 jmp 0x004D9DE7
            }
            if (c.eax == 0xD553F35Au) goto loc_004D9C00;  // 004DB22D jz 0x004D9C00
            zf = c.eax == 0xD57E151Du;  // 004DB233 cmp eax, 0xD57E151D
            goto loc_004D9DE7;  // 004DB238 jmp 0x004D9DE7
        }
        if (c.eax <= 0xD91B375Du) {  // 004DB242 jnbe 0x004DB28C
            if (c.eax == 0xD91B375Du) goto loc_004DA8EB;  // 004DB244 jz 0x004DA8EB
            if (c.eax <= 0xD850F89Eu) {  // 004DB24F jnbe 0x004DB277
                if (c.eax == 0xD850F89Eu) goto loc_004DB5A2;  // 004DB251 jz 0x004DB5A2
                if (c.eax == 0xD6EAFAD9u) goto loc_004D9D82;  // 004DB25C jz 0x004D9D82
                if (c.eax == 0xD70ABFB1u) goto loc_004D9D82;  // 004DB267 jz 0x004D9D82
                zf = c.eax == 0xD82F7174u;  // 004DB26D cmp eax, 0xD82F7174
                goto loc_004D9EA5;  // 004DB272 jmp 0x004D9EA5
            }
            if (c.eax == 0xD8DBB2BBu) goto loc_004D9D82;  // 004DB27C jz 0x004D9D82
            zf = c.eax == 0xD8E13E71u;  // 004DB282 cmp eax, 0xD8E13E71
            goto loc_004D9DE7;  // 004DB287 jmp 0x004D9DE7
        }
        if (c.eax <= 0xDBCF23C0u) {  // 004DB291 jnbe 0x004DB2B9
            if (c.eax == 0xDBCF23C0u) goto loc_004D9DED;  // 004DB293 jz 0x004D9DED
            if (c.eax == 0xD91E5C5Bu) goto loc_004D9D82;  // 004DB29E jz 0x004D9D82
            if (c.eax == 0xD952B5CFu) goto loc_004DA1ED;  // 004DB2A9 jz 0x004DA1ED
            zf = c.eax == 0xDA24DBE7u;  // 004DB2AF cmp eax, 0xDA24DBE7
            goto loc_004DA1E7;  // 004DB2B4 jmp 0x004DA1E7
        }
        if (c.eax == 0xDC26B4C4u) goto loc_004D9DED;  // 004DB2BE jz 0x004D9DED
        zf = c.eax == 0xDCE273FBu;  // 004DB2C4 cmp eax, 0xDCE273FB
        goto loc_004D9EA5;  // 004DB2C9 jmp 0x004D9EA5
    }
    if (c.eax <= 0xEC070BE6u) {  // 004DB2D3 jnbe 0x004DB4A1
        if (c.eax == 0xEC070BE6u) goto loc_004D9C00;  // 004DB2D9 jz 0x004D9C00
        if (c.eax <= 0xE2A39A33u) {  // 004DB2E4 jnbe 0x004DB3CE
            if (c.eax == 0xE2A39A33u) goto loc_004D9D33;  // 004DB2EA jz 0x004D9D33
            if (c.eax <= 0xE0B632E1u) {  // 004DB2F5 jnbe 0x004DB38C
                if (c.eax == 0xE0B632E1u) goto loc_004D9B68;  // 004DB2FB jz 0x004D9B68
                if (c.eax <= 0xDEDBF624u) {  // 004DB306 jnbe 0x004DB32E
                    if (c.eax == 0xDEDBF624u) goto loc_004D9DED;  // 004DB308 jz 0x004D9DED
                    if (c.eax == 0xDDFA2C42u) goto loc_004D9DED;  // 004DB313 jz 0x004D9DED
                    if (c.eax == 0xDE065107u) goto loc_004D9C00;  // 004DB31E jz 0x004D9C00
                    zf = c.eax == 0xDECA7F50u;  // 004DB324 cmp eax, 0xDECA7F50
                    goto loc_004D9D2D;  // 004DB329 jmp 0x004D9D2D
                }
                if (c.eax == 0xDF09FD77u) goto loc_004D9C3B;  // 004DB333 jz 0x004D9C3B
                if (c.eax == 0xDFE2186Cu) goto loc_004D9D82;  // 004DB33E jz 0x004D9D82
                if (c.eax != 0xE057503Bu) goto loc_004D9C38;  // 004DB349 jnz 0x004D9C38
                c.eax = R32(c.esp + 0x8u);  // 004DB34F mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DB355 jz 0x004DB35D
                    W32(c.eax, 0x0u);  // 004DB357 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DB35D mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DB363 jz 0x004DB36B
                    W32(c.eax, 0x458F30u);  // 004DB365 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 004DB36B mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DB371 jz 0x004DB379
                    W32(c.eax, 0x0u);  // 004DB373 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DB379 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DB37F jz 0x004D9C38
                W32(c.eax, 0x458EC0u);  // 004DB385 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 004DB38B ret
            }
            if (c.eax <= 0xE223AAD3u) {  // 004DB391 jnbe 0x004DB3B9
                if (c.eax == 0xE223AAD3u) goto loc_004D9C00;  // 004DB393 jz 0x004D9C00
                if (c.eax == 0xE0B632E2u) goto loc_004D9B68;  // 004DB39E jz 0x004D9B68
                if (c.eax == 0xE0E46B1Du) goto loc_004D9D82;  // 004DB3A9 jz 0x004D9D82
                zf = c.eax == 0xE104FD5Cu;  // 004DB3AF cmp eax, 0xE104FD5C
                goto loc_004D9D2D;  // 004DB3B4 jmp 0x004D9D2D
            }
            if (c.eax == 0xE223C6AAu) goto loc_004D9C3B;  // 004DB3BE jz 0x004D9C3B
            zf = c.eax == 0xE29137E5u;  // 004DB3C4 cmp eax, 0xE29137E5
            goto loc_004D9DE7;  // 004DB3C9 jmp 0x004D9DE7
        }
        if (c.eax <= 0xE5F891D2u) {  // 004DB3D3 jnbe 0x004DB45F
            if (c.eax == 0xE5F891D2u) goto loc_004D9C00;  // 004DB3D9 jz 0x004D9C00
            if (c.eax <= 0xE33CB884u) {  // 004DB3E4 jnbe 0x004DB44A
                if (c.eax == 0xE33CB884u) goto loc_004D9D82;  // 004DB3E6 jz 0x004D9D82
                if (c.eax == 0xE2C9CCDDu) goto loc_004D9C00;  // 004DB3F1 jz 0x004D9C00
                if (c.eax == 0xE2E8D8A5u) goto loc_004DA8EB;  // 004DB3FC jz 0x004DA8EB
                if (c.eax != 0xE337F297u) goto loc_004D9C38;  // 004DB407 jnz 0x004D9C38
                c.eax = R32(c.esp + 0x8u);  // 004DB40D mov eax, [esp+0x08]
                if (c.eax != 0) {  // 004DB413 jz 0x004DB41B
                    W32(c.eax, 0x0u);  // 004DB415 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 004DB41B mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 004DB421 jz 0x004DB429
                    W32(c.eax, 0x45E210u);  // 004DB423 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 004DB429 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 004DB42F jz 0x004DB437
                    W32(c.eax, 0x0u);  // 004DB431 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 004DB437 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_004D9C38;  // 004DB43D jz 0x004D9C38
                W32(c.eax, 0x45E330u);  // 004DB443 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 004DB449 ret
            }
            if (c.eax == 0xE5D3774Fu) goto loc_004D9D82;  // 004DB44F jz 0x004D9D82
            zf = c.eax == 0xE5D3A68Du;  // 004DB455 cmp eax, 0xE5D3A68D
            goto loc_004D9D7C;  // 004DB45A jmp 0x004D9D7C
        }
        if (c.eax <= 0xEA4A313Au) {  // 004DB464 jnbe 0x004DB48C
            if (c.eax == 0xEA4A313Au) goto loc_004D9C00;  // 004DB466 jz 0x004D9C00
            if (c.eax == 0xE6F61FA4u) goto loc_004D9D82;  // 004DB471 jz 0x004D9D82
            if (c.eax == 0xE6F61FA7u) goto loc_004D9D82;  // 004DB47C jz 0x004D9D82
            zf = c.eax == 0xE86F599Au;  // 004DB482 cmp eax, 0xE86F599A
            goto loc_004D9D7C;  // 004DB487 jmp 0x004D9D7C
        }
        if (c.eax == 0xEC02FC10u) goto loc_004D9D82;  // 004DB491 jz 0x004D9D82
        zf = c.eax == 0xEC05B8E0u;  // 004DB497 cmp eax, 0xEC05B8E0
        goto loc_004D9D7C;  // 004DB49C jmp 0x004D9D7C
    }
    if (c.eax <= 0xEF260D98u) {  // 004DB4A6 jnbe 0x004DB54E
        if (c.eax == 0xEF260D98u) goto loc_004D9D33;  // 004DB4AC jz 0x004D9D33
        if (c.eax <= 0xED4F70C4u) {  // 004DB4B7 jnbe 0x004DB50C
            if (c.eax == 0xED4F70C4u) goto loc_004D9DED;  // 004DB4B9 jz 0x004D9DED
            if (c.eax <= 0xEC0BD591u) {  // 004DB4C4 jnbe 0x004DB4EC
                if (c.eax == 0xEC0BD591u) goto loc_004D9D82;  // 004DB4C6 jz 0x004D9D82
                if (c.eax == 0xEC099BBCu) goto loc_004D9D82;  // 004DB4D1 jz 0x004D9D82
                if (c.eax == 0xEC0A1800u) goto loc_004D9C3B;  // 004DB4DC jz 0x004D9C3B
                zf = c.eax == 0xEC0B8919u;  // 004DB4E2 cmp eax, 0xEC0B8919
                goto loc_004D9D7C;  // 004DB4E7 jmp 0x004D9D7C
            }
            if (c.eax == 0xEC299128u) goto loc_004D9DED;  // 004DB4F1 jz 0x004D9DED
            if (c.eax == 0xEC2BCFDDu) goto loc_004D9D82;  // 004DB4FC jz 0x004D9D82
            zf = c.eax == 0xEC5D0F65u;  // 004DB502 cmp eax, 0xEC5D0F65
            goto loc_004D9BFE;  // 004DB507 jmp 0x004D9BFE
        }
        if (c.eax <= 0xEE885A52u) {  // 004DB511 jnbe 0x004DB539
            if (c.eax == 0xEE885A52u) goto loc_004D9C00;  // 004DB513 jz 0x004D9C00
            if (c.eax == 0xED6F4CCCu) goto loc_004D9DED;  // 004DB51E jz 0x004D9DED
            if (c.eax == 0xEDC6DDD3u) goto loc_004D9BA5;  // 004DB529 jz 0x004D9BA5
            zf = c.eax == 0xEE367AFAu;  // 004DB52F cmp eax, 0xEE367AFA
            goto loc_004D9BFE;  // 004DB534 jmp 0x004D9BFE
        }
        if (c.eax == 0xEEAD8089u) goto loc_004DA1ED;  // 004DB53E jz 0x004DA1ED
        zf = c.eax == 0xEEADF3F2u;  // 004DB544 cmp eax, 0xEEADF3F2
        goto loc_004DA1E7;  // 004DB549 jmp 0x004DA1E7
    }
    if (c.eax > 0xF8CB7452u) goto loc_004DB5DF;  // 004DB553 jnbe 0x004DB5DF
    if (c.eax == 0xF8CB7452u) goto loc_004D9D82;  // 004DB559 jz 0x004D9D82
    if (c.eax <= 0xF3B8DCE5u) {  // 004DB564 jnbe 0x004DB58C
        if (c.eax == 0xF3B8DCE5u) goto loc_004D9C00;  // 004DB566 jz 0x004D9C00
        if (c.eax == 0xEF6522F9u) goto loc_004DA1ED;  // 004DB571 jz 0x004DA1ED
        if (c.eax == 0xEFB05F93u) goto loc_004D9C3B;  // 004DB57C jz 0x004D9C3B
        zf = c.eax == 0xF203DF5Eu;  // 004DB582 cmp eax, 0xF203DF5E
        goto loc_004D9D7C;  // 004DB587 jmp 0x004D9D7C
    }
    if (c.eax == 0xF56955A1u) goto loc_004D9C00;  // 004DB591 jz 0x004D9C00
    zf = c.eax == 0xF8B8E073u;  // 004DB597 cmp eax, 0xF8B8E073
loc_004DB59C:
    if (!zf) goto loc_004D9C38;  // 004DB59C jnz 0x004D9C38
loc_004DB5A2:
    c.eax = R32(c.esp + 0x8u);  // 004DB5A2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 004DB5A8 jz 0x004DB5B0
        W32(c.eax, 0x0u);  // 004DB5AA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 004DB5B0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 004DB5B6 jz 0x004DB5BE
        W32(c.eax, 0x458F30u);  // 004DB5B8 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 004DB5BE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 004DB5C4 jz 0x004DB5CC
        W32(c.eax, 0x0u);  // 004DB5C6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 004DB5CC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_004D9C38;  // 004DB5D2 jz 0x004D9C38
    W32(c.eax, 0x458EC0u);  // 004DB5D8 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 004DB5DE ret
loc_004DB5DF:
    if (c.eax <= 0xFD2768EAu) {  // 004DB5E4 jnbe 0x004DB60C
        if (c.eax == 0xFD2768EAu) goto loc_004D9BA5;  // 004DB5E6 jz 0x004D9BA5
        if (c.eax == 0xFA79D674u) goto loc_004D9EAB;  // 004DB5F1 jz 0x004D9EAB
        if (c.eax == 0xFA9A8384u) goto loc_004D9C00;  // 004DB5FC jz 0x004D9C00
        zf = c.eax == 0xFBAC8485u;  // 004DB602 cmp eax, 0xFBAC8485
        goto loc_004D9BFE;  // 004DB607 jmp 0x004D9BFE
    }
    if (c.eax == 0xFD6181BDu) goto loc_004D9C00;  // 004DB611 jz 0x004D9C00
    zf = c.eax == 0xFF7C2A57u;  // 004DB617 cmp eax, 0xFF7C2A57
    goto loc_004D9D7C;  // 004DB61C jmp 0x004D9D7C
}

// BroLvl_tunisia_BuildHashMaps2_4E0AC0 (004E0AC0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13 (the same code as BroLvl_oran_BuildHashMaps2, 0x004963B0, of ORAN)
void BroLvl_tunisia_BuildHashMaps2_4E0AC0(X86Context& c) {
    Push(c, c.ebp);  // 004E0AC0 push ebp
    c.ebp = c.esp;  // 004E0AC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E0AC3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E0AC6 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E0AC9 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E0ACF push ebx
    Push(c, c.ebp);  // 004E0AD0 push ebp
    Push(c, c.esi);  // 004E0AD1 push esi
    Push(c, c.edi);  // 004E0AD2 push edi
    c.eax = c.esp + 0x10u;  // 004E0AD3 lea eax, [esp+0x10]
    c.ebp = 0x8AA69263u;  // 004E0AD7 mov ebp, 0x8AA69263
    c.edi = 0xCF1554D2u;  // 004E0ADC mov edi, 0xCF1554D2
    Push(c, c.eax);  // 004E0AE1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0AE2 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebp);  // 004E0AE8 mov [esp+0x1C], ebp
    W32(c.esp + 0x14u, c.edi);  // 004E0AEC mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E0AF5);  // 004E0AF0 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 004E0AF5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004E0AF9 push ecx
    c.esi = c.eax;  // 004E0AFA mov esi, eax
    c.edx = c.esp + 0x14u;  // 004E0AFC lea edx, [esp+0x14]
    Push(c, c.edx);  // 004E0B00 push edx
    c.ecx = c.esi;  // 004E0B01 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0B08);  // 004E0B03 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E0B08 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E0B0C mov ecx, [esi+0x08]
    c.ebx = 0u;  // 004E0B0F xor ebx, ebx
    if (c.eax == c.ecx) {  // 004E0B13 jnz 0x004E0B30
        c.eax = c.esp + 0x18u;  // 004E0B15 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0B19 push eax
        c.ecx = c.esp + 0x14u;  // 004E0B1A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0B1E push ecx
        c.ecx = c.esi;  // 004E0B1F mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0B21 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0B25 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0B2E);  // 004E0B29 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0B2E mov eax, [eax]
    }
    c.edx = R32(0x8C7190u);  // 004E0B30 mov edx, [0x008C7190]
    W32(c.eax + 0xCu, c.edx);  // 004E0B36 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0B39 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0B3F lea eax, [esp+0x18]
    c.ebp = 0x3453EC23u;  // 004E0B43 mov ebp, 0x3453EC23
    Push(c, c.eax);  // 004E0B48 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0B49 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0B4F mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0B53 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0B5C);  // 004E0B57 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0B5C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0B60 push ecx
    c.esi = c.eax;  // 004E0B61 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0B63 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0B67 push edx
    c.ecx = c.esi;  // 004E0B68 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0B6F);  // 004E0B6A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0B6F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0B76 jnz 0x004E0B93
        c.eax = c.esp + 0x18u;  // 004E0B78 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0B7C push eax
        c.ecx = c.esp + 0x14u;  // 004E0B7D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0B81 push ecx
        c.ecx = c.esi;  // 004E0B82 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0B84 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0B88 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0B91);  // 004E0B8C call 0x004608A0
        c.eax = R32(c.eax);  // 004E0B91 mov eax, [eax]
    }
    c.edx = R32(0x8C719Cu);  // 004E0B93 mov edx, [0x008C719C]
    W32(c.eax + 0xCu, c.edx);  // 004E0B99 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0B9C mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0BA2 lea eax, [esp+0x18]
    c.ebp = 0x8BD5B2F2u;  // 004E0BA6 mov ebp, 0x8BD5B2F2
    Push(c, c.eax);  // 004E0BAB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0BAC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0BB2 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0BB6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0BBF);  // 004E0BBA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0BBF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0BC3 push ecx
    c.esi = c.eax;  // 004E0BC4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0BC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0BCA push edx
    c.ecx = c.esi;  // 004E0BCB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0BD2);  // 004E0BCD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0BD2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0BD9 jnz 0x004E0BF6
        c.eax = c.esp + 0x18u;  // 004E0BDB lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0BDF push eax
        c.ecx = c.esp + 0x14u;  // 004E0BE0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0BE4 push ecx
        c.ecx = c.esi;  // 004E0BE5 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0BE7 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0BEB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0BF4);  // 004E0BEF call 0x004608A0
        c.eax = R32(c.eax);  // 004E0BF4 mov eax, [eax]
    }
    c.edx = R32(0x8C71A8u);  // 004E0BF6 mov edx, [0x008C71A8]
    W32(c.eax + 0xCu, c.edx);  // 004E0BFC mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0BFF mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0C05 lea eax, [esp+0x18]
    c.ebp = 0x345EAC56u;  // 004E0C09 mov ebp, 0x345EAC56
    Push(c, c.eax);  // 004E0C0E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0C0F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0C15 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0C19 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0C22);  // 004E0C1D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0C22 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0C26 push ecx
    c.esi = c.eax;  // 004E0C27 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0C29 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0C2D push edx
    c.ecx = c.esi;  // 004E0C2E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0C35);  // 004E0C30 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0C35 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0C3C jnz 0x004E0C59
        c.eax = c.esp + 0x18u;  // 004E0C3E lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0C42 push eax
        c.ecx = c.esp + 0x14u;  // 004E0C43 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0C47 push ecx
        c.ecx = c.esi;  // 004E0C48 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0C4A mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0C4E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0C57);  // 004E0C52 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0C57 mov eax, [eax]
    }
    c.edx = R32(0x8C71B4u);  // 004E0C59 mov edx, [0x008C71B4]
    W32(c.eax + 0xCu, c.edx);  // 004E0C5F mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0C62 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0C68 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D6Au;  // 004E0C6C mov ebp, 0x8BA57D6A
    Push(c, c.eax);  // 004E0C71 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0C72 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0C78 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0C7C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0C85);  // 004E0C80 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0C85 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0C89 push ecx
    c.esi = c.eax;  // 004E0C8A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0C8C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0C90 push edx
    c.ecx = c.esi;  // 004E0C91 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0C98);  // 004E0C93 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0C98 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0C9F jnz 0x004E0CBC
        c.eax = c.esp + 0x18u;  // 004E0CA1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0CA5 push eax
        c.ecx = c.esp + 0x14u;  // 004E0CA6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0CAA push ecx
        c.ecx = c.esi;  // 004E0CAB mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0CAD mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0CB1 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0CBA);  // 004E0CB5 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0CBA mov eax, [eax]
    }
    c.edx = R32(0x8C71C0u);  // 004E0CBC mov edx, [0x008C71C0]
    W32(c.eax + 0xCu, c.edx);  // 004E0CC2 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0CC5 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0CCB lea eax, [esp+0x18]
    c.ebp = 0x95F5A760u;  // 004E0CCF mov ebp, 0x95F5A760
    Push(c, c.eax);  // 004E0CD4 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0CD5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0CDB mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0CDF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0CE8);  // 004E0CE3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0CE8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0CEC push ecx
    c.esi = c.eax;  // 004E0CED mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0CEF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0CF3 push edx
    c.ecx = c.esi;  // 004E0CF4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0CFB);  // 004E0CF6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0CFB mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0D02 jnz 0x004E0D1F
        c.eax = c.esp + 0x18u;  // 004E0D04 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0D08 push eax
        c.ecx = c.esp + 0x14u;  // 004E0D09 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0D0D push ecx
        c.ecx = c.esi;  // 004E0D0E mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0D10 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0D14 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0D1D);  // 004E0D18 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0D1D mov eax, [eax]
    }
    c.edx = R32(0x8C71CCu);  // 004E0D1F mov edx, [0x008C71CC]
    W32(c.eax + 0xCu, c.edx);  // 004E0D25 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0D28 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0D2E lea eax, [esp+0x18]
    c.ebp = 0xBEB4F706u;  // 004E0D32 mov ebp, 0xBEB4F706
    Push(c, c.eax);  // 004E0D37 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0D38 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0D3E mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0D42 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0D4B);  // 004E0D46 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0D4B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0D4F push ecx
    c.esi = c.eax;  // 004E0D50 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0D52 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0D56 push edx
    c.ecx = c.esi;  // 004E0D57 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0D5E);  // 004E0D59 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0D5E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0D65 jnz 0x004E0D82
        c.eax = c.esp + 0x18u;  // 004E0D67 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0D6B push eax
        c.ecx = c.esp + 0x14u;  // 004E0D6C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0D70 push ecx
        c.ecx = c.esi;  // 004E0D71 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0D73 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0D77 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0D80);  // 004E0D7B call 0x004608A0
        c.eax = R32(c.eax);  // 004E0D80 mov eax, [eax]
    }
    c.edx = R32(0x8C71D8u);  // 004E0D82 mov edx, [0x008C71D8]
    W32(c.eax + 0xCu, c.edx);  // 004E0D88 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0D8B mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0D91 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D74u;  // 004E0D95 mov ebp, 0x8BA57D74
    Push(c, c.eax);  // 004E0D9A push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0D9B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0DA1 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0DA5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0DAE);  // 004E0DA9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0DAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0DB2 push ecx
    c.esi = c.eax;  // 004E0DB3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0DB5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0DB9 push edx
    c.ecx = c.esi;  // 004E0DBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0DC1);  // 004E0DBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0DC1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0DC8 jnz 0x004E0DE5
        c.eax = c.esp + 0x18u;  // 004E0DCA lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0DCE push eax
        c.ecx = c.esp + 0x14u;  // 004E0DCF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0DD3 push ecx
        c.ecx = c.esi;  // 004E0DD4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0DD6 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0DDA mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0DE3);  // 004E0DDE call 0x004608A0
        c.eax = R32(c.eax);  // 004E0DE3 mov eax, [eax]
    }
    c.edx = R32(0x8C71E4u);  // 004E0DE5 mov edx, [0x008C71E4]
    W32(c.eax + 0xCu, c.edx);  // 004E0DEB mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0DEE mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0DF4 lea eax, [esp+0x18]
    c.ebp = 0x95F5DF60u;  // 004E0DF8 mov ebp, 0x95F5DF60
    Push(c, c.eax);  // 004E0DFD push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0DFE add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0E04 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0E08 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0E11);  // 004E0E0C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0E11 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0E15 push ecx
    c.esi = c.eax;  // 004E0E16 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0E18 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0E1C push edx
    c.ecx = c.esi;  // 004E0E1D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0E24);  // 004E0E1F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0E24 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0E2B jnz 0x004E0E48
        c.eax = c.esp + 0x18u;  // 004E0E2D lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0E31 push eax
        c.ecx = c.esp + 0x14u;  // 004E0E32 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0E36 push ecx
        c.ecx = c.esi;  // 004E0E37 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0E39 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0E3D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0E46);  // 004E0E41 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0E46 mov eax, [eax]
    }
    c.edx = R32(0x8C71F0u);  // 004E0E48 mov edx, [0x008C71F0]
    W32(c.eax + 0xCu, c.edx);  // 004E0E4E mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0E51 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0E57 lea eax, [esp+0x18]
    c.ebp = 0xBEBBF706u;  // 004E0E5B mov ebp, 0xBEBBF706
    Push(c, c.eax);  // 004E0E60 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0E61 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0E67 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0E6B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0E74);  // 004E0E6F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0E74 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0E78 push ecx
    c.esi = c.eax;  // 004E0E79 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0E7B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0E7F push edx
    c.ecx = c.esi;  // 004E0E80 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0E87);  // 004E0E82 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0E87 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0E8E jnz 0x004E0EAB
        c.eax = c.esp + 0x18u;  // 004E0E90 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0E94 push eax
        c.ecx = c.esp + 0x14u;  // 004E0E95 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0E99 push ecx
        c.ecx = c.esi;  // 004E0E9A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0E9C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0EA0 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0EA9);  // 004E0EA4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0EA9 mov eax, [eax]
    }
    c.edx = R32(0x8C71FCu);  // 004E0EAB mov edx, [0x008C71FC]
    W32(c.eax + 0xCu, c.edx);  // 004E0EB1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0EB4 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0EBA lea eax, [esp+0x18]
    c.ebp = 0x8AA69263u;  // 004E0EBE mov ebp, 0x8AA69263
    c.edi = 0xCDC78F5u;  // 004E0EC3 mov edi, 0xCDC78F5
    Push(c, c.eax);  // 004E0EC8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0EC9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0ECF mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0ED3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0EDC);  // 004E0ED7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0EDC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0EE0 push ecx
    c.esi = c.eax;  // 004E0EE1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0EE3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0EE7 push edx
    c.ecx = c.esi;  // 004E0EE8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0EEF);  // 004E0EEA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0EEF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0EF6 jnz 0x004E0F13
        c.eax = c.esp + 0x18u;  // 004E0EF8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0EFC push eax
        c.ecx = c.esp + 0x14u;  // 004E0EFD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0F01 push ecx
        c.ecx = c.esi;  // 004E0F02 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0F04 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0F08 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0F11);  // 004E0F0C call 0x004608A0
        c.eax = R32(c.eax);  // 004E0F11 mov eax, [eax]
    }
    c.edx = R32(0x8C7220u);  // 004E0F13 mov edx, [0x008C7220]
    W32(c.eax + 0xCu, c.edx);  // 004E0F19 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0F1C mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0F22 lea eax, [esp+0x18]
    c.ebp = 0x140AAA8Fu;  // 004E0F26 mov ebp, 0x140AAA8F
    Push(c, c.eax);  // 004E0F2B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0F2C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0F32 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0F36 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0F3F);  // 004E0F3A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0F3F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0F43 push ecx
    c.esi = c.eax;  // 004E0F44 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0F46 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0F4A push edx
    c.ecx = c.esi;  // 004E0F4B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0F52);  // 004E0F4D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0F52 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0F59 jnz 0x004E0F76
        c.eax = c.esp + 0x18u;  // 004E0F5B lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0F5F push eax
        c.ecx = c.esp + 0x14u;  // 004E0F60 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0F64 push ecx
        c.ecx = c.esi;  // 004E0F65 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0F67 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0F6B mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0F74);  // 004E0F6F call 0x004608A0
        c.eax = R32(c.eax);  // 004E0F74 mov eax, [eax]
    }
    c.edx = R32(0x8C7238u);  // 004E0F76 mov edx, [0x008C7238]
    W32(c.eax + 0xCu, c.edx);  // 004E0F7C mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0F7F mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0F85 lea eax, [esp+0x18]
    c.ebp = 0x3453EC23u;  // 004E0F89 mov ebp, 0x3453EC23
    Push(c, c.eax);  // 004E0F8E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0F8F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0F95 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0F99 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0FA2);  // 004E0F9D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0FA2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0FA6 push ecx
    c.esi = c.eax;  // 004E0FA7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0FA9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0FAD push edx
    c.ecx = c.esi;  // 004E0FAE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0FB5);  // 004E0FB0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0FB5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0FBC jnz 0x004E0FD9
        c.eax = c.esp + 0x18u;  // 004E0FBE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0FC2 push eax
        c.ecx = c.esp + 0x14u;  // 004E0FC3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0FC7 push ecx
        c.ecx = c.esi;  // 004E0FC8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E0FCA mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E0FCE mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E0FD7);  // 004E0FD2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0FD7 mov eax, [eax]
    }
    c.edx = R32(0x8C722Cu);  // 004E0FD9 mov edx, [0x008C722C]
    W32(c.eax + 0xCu, c.edx);  // 004E0FDF mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0FE2 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0FE8 lea eax, [esp+0x18]
    c.ebp = 0x8BD5B2F2u;  // 004E0FEC mov ebp, 0x8BD5B2F2
    Push(c, c.eax);  // 004E0FF1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0FF2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E0FF8 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E0FFC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1005);  // 004E1000 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1005 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1009 push ecx
    c.esi = c.eax;  // 004E100A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E100C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1010 push edx
    c.ecx = c.esi;  // 004E1011 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1018);  // 004E1013 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1018 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E101F jnz 0x004E103C
        c.eax = c.esp + 0x18u;  // 004E1021 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1025 push eax
        c.ecx = c.esp + 0x14u;  // 004E1026 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E102A push ecx
        c.ecx = c.esi;  // 004E102B mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E102D mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1031 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E103A);  // 004E1035 call 0x004608A0
        c.eax = R32(c.eax);  // 004E103A mov eax, [eax]
    }
    c.edx = R32(0x8C7268u);  // 004E103C mov edx, [0x008C7268]
    W32(c.eax + 0xCu, c.edx);  // 004E1042 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1045 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E104B lea eax, [esp+0x18]
    c.ebp = 0x345EAC56u;  // 004E104F mov ebp, 0x345EAC56
    Push(c, c.eax);  // 004E1054 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1055 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E105B mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E105F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1068);  // 004E1063 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1068 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E106C push ecx
    c.esi = c.eax;  // 004E106D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E106F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1073 push edx
    c.ecx = c.esi;  // 004E1074 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E107B);  // 004E1076 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E107B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1082 jnz 0x004E109F
        c.eax = c.esp + 0x18u;  // 004E1084 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1088 push eax
        c.ecx = c.esp + 0x14u;  // 004E1089 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E108D push ecx
        c.ecx = c.esi;  // 004E108E mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E1090 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1094 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E109D);  // 004E1098 call 0x004608A0
        c.eax = R32(c.eax);  // 004E109D mov eax, [eax]
    }
    c.edx = R32(0x8C7274u);  // 004E109F mov edx, [0x008C7274]
    W32(c.eax + 0xCu, c.edx);  // 004E10A5 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E10A8 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E10AE lea eax, [esp+0x18]
    c.ebp = 0x8BA57D6Au;  // 004E10B2 mov ebp, 0x8BA57D6A
    Push(c, c.eax);  // 004E10B7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E10B8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E10BE mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E10C2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E10CB);  // 004E10C6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E10CB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E10CF push ecx
    c.esi = c.eax;  // 004E10D0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E10D2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E10D6 push edx
    c.ecx = c.esi;  // 004E10D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E10DE);  // 004E10D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E10DE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E10E5 jnz 0x004E1102
        c.eax = c.esp + 0x18u;  // 004E10E7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E10EB push eax
        c.ecx = c.esp + 0x14u;  // 004E10EC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E10F0 push ecx
        c.ecx = c.esi;  // 004E10F1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E10F3 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E10F7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1100);  // 004E10FB call 0x004608A0
        c.eax = R32(c.eax);  // 004E1100 mov eax, [eax]
    }
    c.edx = R32(0x8C7280u);  // 004E1102 mov edx, [0x008C7280]
    W32(c.eax + 0xCu, c.edx);  // 004E1108 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E110B mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1111 lea eax, [esp+0x18]
    c.ebp = 0x95F5A760u;  // 004E1115 mov ebp, 0x95F5A760
    Push(c, c.eax);  // 004E111A push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E111B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1121 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E1125 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E112E);  // 004E1129 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E112E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1132 push ecx
    c.esi = c.eax;  // 004E1133 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1135 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1139 push edx
    c.ecx = c.esi;  // 004E113A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1141);  // 004E113C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1141 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1148 jnz 0x004E1165
        c.eax = c.esp + 0x18u;  // 004E114A lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E114E push eax
        c.ecx = c.esp + 0x14u;  // 004E114F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1153 push ecx
        c.ecx = c.esi;  // 004E1154 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E1156 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E115A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1163);  // 004E115E call 0x004608A0
        c.eax = R32(c.eax);  // 004E1163 mov eax, [eax]
    }
    c.edx = R32(0x8C728Cu);  // 004E1165 mov edx, [0x008C728C]
    W32(c.eax + 0xCu, c.edx);  // 004E116B mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E116E mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1174 lea eax, [esp+0x18]
    c.ebp = 0xBEB4F706u;  // 004E1178 mov ebp, 0xBEB4F706
    Push(c, c.eax);  // 004E117D push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E117E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1184 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E1188 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1191);  // 004E118C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1191 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1195 push ecx
    c.esi = c.eax;  // 004E1196 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1198 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E119C push edx
    c.ecx = c.esi;  // 004E119D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E11A4);  // 004E119F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E11A4 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E11AB jnz 0x004E11C8
        c.eax = c.esp + 0x18u;  // 004E11AD lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E11B1 push eax
        c.ecx = c.esp + 0x14u;  // 004E11B2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E11B6 push ecx
        c.ecx = c.esi;  // 004E11B7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E11B9 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E11BD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E11C6);  // 004E11C1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E11C6 mov eax, [eax]
    }
    c.edx = R32(0x8C7298u);  // 004E11C8 mov edx, [0x008C7298]
    W32(c.eax + 0xCu, c.edx);  // 004E11CE mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E11D1 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E11D7 lea eax, [esp+0x18]
    c.ebp = 0x8BA57D74u;  // 004E11DB mov ebp, 0x8BA57D74
    Push(c, c.eax);  // 004E11E0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E11E1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E11E7 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E11EB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E11F4);  // 004E11EF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E11F4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E11F8 push ecx
    c.esi = c.eax;  // 004E11F9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E11FB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E11FF push edx
    c.ecx = c.esi;  // 004E1200 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1207);  // 004E1202 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1207 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E120E jnz 0x004E122B
        c.eax = c.esp + 0x18u;  // 004E1210 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1214 push eax
        c.ecx = c.esp + 0x14u;  // 004E1215 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1219 push ecx
        c.ecx = c.esi;  // 004E121A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E121C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1220 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1229);  // 004E1224 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1229 mov eax, [eax]
    }
    c.edx = R32(0x8C72A4u);  // 004E122B mov edx, [0x008C72A4]
    W32(c.eax + 0xCu, c.edx);  // 004E1231 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1234 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E123A lea eax, [esp+0x18]
    c.ebp = 0x95F5DF60u;  // 004E123E mov ebp, 0x95F5DF60
    Push(c, c.eax);  // 004E1243 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1244 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E124A mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E124E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1257);  // 004E1252 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1257 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E125B push ecx
    c.esi = c.eax;  // 004E125C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E125E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1262 push edx
    c.ecx = c.esi;  // 004E1263 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E126A);  // 004E1265 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E126A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1271 jnz 0x004E128E
        c.eax = c.esp + 0x18u;  // 004E1273 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1277 push eax
        c.ecx = c.esp + 0x14u;  // 004E1278 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E127C push ecx
        c.ecx = c.esi;  // 004E127D mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E127F mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1283 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E128C);  // 004E1287 call 0x004608A0
        c.eax = R32(c.eax);  // 004E128C mov eax, [eax]
    }
    c.edx = R32(0x8C72B0u);  // 004E128E mov edx, [0x008C72B0]
    W32(c.eax + 0xCu, c.edx);  // 004E1294 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1297 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E129D lea eax, [esp+0x18]
    c.ebp = 0xBEBBF706u;  // 004E12A1 mov ebp, 0xBEBBF706
    Push(c, c.eax);  // 004E12A6 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E12A7 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E12AD mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E12B1 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E12BA);  // 004E12B5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E12BA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E12BE push ecx
    c.esi = c.eax;  // 004E12BF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E12C1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E12C5 push edx
    c.ecx = c.esi;  // 004E12C6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E12CD);  // 004E12C8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E12CD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E12D4 jnz 0x004E12F1
        c.eax = c.esp + 0x18u;  // 004E12D6 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E12DA push eax
        c.ecx = c.esp + 0x14u;  // 004E12DB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E12DF push ecx
        c.ecx = c.esi;  // 004E12E0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E12E2 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E12E6 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E12EF);  // 004E12EA call 0x004608A0
        c.eax = R32(c.eax);  // 004E12EF mov eax, [eax]
    }
    c.edx = R32(0x8C72BCu);  // 004E12F1 mov edx, [0x008C72BC]
    W32(c.eax + 0xCu, c.edx);  // 004E12F7 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E12FA mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1300 lea eax, [esp+0x18]
    c.ebp = 0x8AF9A2F2u;  // 004E1304 mov ebp, 0x8AF9A2F2
    Push(c, c.eax);  // 004E1309 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E130A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1310 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E1314 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E131D);  // 004E1318 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E131D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1321 push ecx
    c.esi = c.eax;  // 004E1322 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1324 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1328 push edx
    c.ecx = c.esi;  // 004E1329 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1330);  // 004E132B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1330 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1337 jnz 0x004E1354
        c.eax = c.esp + 0x18u;  // 004E1339 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E133D push eax
        c.ecx = c.esp + 0x14u;  // 004E133E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1342 push ecx
        c.ecx = c.esi;  // 004E1343 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E1345 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1349 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1352);  // 004E134D call 0x004608A0
        c.eax = R32(c.eax);  // 004E1352 mov eax, [eax]
    }
    c.edx = R32(0x8C7244u);  // 004E1354 mov edx, [0x008C7244]
    W32(c.eax + 0xCu, c.edx);  // 004E135A mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E135D mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1363 lea eax, [esp+0x18]
    c.ebp = 0xE0D0EEA0u;  // 004E1367 mov ebp, 0xE0D0EEA0
    Push(c, c.eax);  // 004E136C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E136D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1373 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E1377 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1380);  // 004E137B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1380 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1384 push ecx
    c.esi = c.eax;  // 004E1385 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1387 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E138B push edx
    c.ecx = c.esi;  // 004E138C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1393);  // 004E138E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1393 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E139A jnz 0x004E13B7
        c.eax = c.esp + 0x18u;  // 004E139C lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E13A0 push eax
        c.ecx = c.esp + 0x14u;  // 004E13A1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E13A5 push ecx
        c.ecx = c.esi;  // 004E13A6 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E13A8 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E13AC mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E13B5);  // 004E13B0 call 0x004608A0
        c.eax = R32(c.eax);  // 004E13B5 mov eax, [eax]
    }
    c.edx = R32(0x8C7214u);  // 004E13B7 mov edx, [0x008C7214]
    W32(c.eax + 0xCu, c.edx);  // 004E13BD mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E13C0 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E13C6 lea eax, [esp+0x18]
    c.ebp = 0x8A8B7C57u;  // 004E13CA mov ebp, 0x8A8B7C57
    Push(c, c.eax);  // 004E13CF push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E13D0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E13D6 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E13DA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E13E3);  // 004E13DE call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E13E3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E13E7 push ecx
    c.esi = c.eax;  // 004E13E8 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E13EA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E13EE push edx
    c.ecx = c.esi;  // 004E13EF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E13F6);  // 004E13F1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E13F6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E13FD jnz 0x004E141A
        c.eax = c.esp + 0x18u;  // 004E13FF lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1403 push eax
        c.ecx = c.esp + 0x14u;  // 004E1404 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1408 push ecx
        c.ecx = c.esi;  // 004E1409 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E140B mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E140F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1418);  // 004E1413 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1418 mov eax, [eax]
    }
    c.edx = R32(0x8C7250u);  // 004E141A mov edx, [0x008C7250]
    W32(c.eax + 0xCu, c.edx);  // 004E1420 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1423 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1429 lea eax, [esp+0x18]
    c.ebp = 0x8A8B7C54u;  // 004E142D mov ebp, 0x8A8B7C54
    Push(c, c.eax);  // 004E1432 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1433 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1439 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E143D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1446);  // 004E1441 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1446 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E144A push ecx
    c.esi = c.eax;  // 004E144B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E144D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1451 push edx
    c.ecx = c.esi;  // 004E1452 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1459);  // 004E1454 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1459 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1460 jnz 0x004E147D
        c.eax = c.esp + 0x18u;  // 004E1462 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1466 push eax
        c.ecx = c.esp + 0x14u;  // 004E1467 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E146B push ecx
        c.ecx = c.esi;  // 004E146C mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E146E mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1472 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E147B);  // 004E1476 call 0x004608A0
        c.eax = R32(c.eax);  // 004E147B mov eax, [eax]
    }
    c.edx = R32(0x8C725Cu);  // 004E147D mov edx, [0x008C725C]
    W32(c.eax + 0xCu, c.edx);  // 004E1483 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1486 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E148C lea eax, [esp+0x18]
    c.edi = 0xCDC78F6u;  // 004E1490 mov edi, 0xCDC78F6
    Push(c, c.eax);  // 004E1495 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1496 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 004E149C mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 004E14A4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E14AD);  // 004E14A8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E14AD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E14B1 push ecx
    c.esi = c.eax;  // 004E14B2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E14B4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E14B8 push edx
    c.ecx = c.esi;  // 004E14B9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E14C0);  // 004E14BB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E14C0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E14C7 jnz 0x004E14E8
        c.eax = c.esp + 0x18u;  // 004E14C9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E14CD push eax
        c.ecx = c.esp + 0x14u;  // 004E14CE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E14D2 push ecx
        c.ecx = c.esi;  // 004E14D3 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004E14D5 mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004E14DD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E14E6);  // 004E14E1 call 0x004608A0
        c.eax = R32(c.eax);  // 004E14E6 mov eax, [eax]
    }
    c.edx = R32(0x8C72D4u);  // 004E14E8 mov edx, [0x008C72D4]
    W32(c.eax + 0xCu, c.edx);  // 004E14EE mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E14F1 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E14F7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E14FB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E14FC add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004E1502 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 004E150A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1513);  // 004E150E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1513 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1517 push ecx
    c.esi = c.eax;  // 004E1518 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E151A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E151E push edx
    c.ecx = c.esi;  // 004E151F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1526);  // 004E1521 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1526 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E152D jnz 0x004E154E
        c.eax = c.esp + 0x18u;  // 004E152F lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1533 push eax
        c.ecx = c.esp + 0x14u;  // 004E1534 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1538 push ecx
        c.ecx = c.esi;  // 004E1539 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 004E153B mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 004E1543 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E154C);  // 004E1547 call 0x004608A0
        c.eax = R32(c.eax);  // 004E154C mov eax, [eax]
    }
    c.edx = R32(0x8C72ECu);  // 004E154E mov edx, [0x008C72EC]
    W32(c.eax + 0xCu, c.edx);  // 004E1554 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1557 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E155D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1561 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1562 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 004E1568 mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 004E1570 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1579);  // 004E1574 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1579 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E157D push ecx
    c.esi = c.eax;  // 004E157E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1580 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1584 push edx
    c.ecx = c.esi;  // 004E1585 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E158C);  // 004E1587 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E158C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1593 jnz 0x004E15B4
        c.eax = c.esp + 0x18u;  // 004E1595 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1599 push eax
        c.ecx = c.esp + 0x14u;  // 004E159A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E159E push ecx
        c.ecx = c.esi;  // 004E159F mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 004E15A1 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 004E15A9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E15B2);  // 004E15AD call 0x004608A0
        c.eax = R32(c.eax);  // 004E15B2 mov eax, [eax]
    }
    c.edx = R32(0x8C72E0u);  // 004E15B4 mov edx, [0x008C72E0]
    W32(c.eax + 0xCu, c.edx);  // 004E15BA mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E15BD mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E15C3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E15C7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E15C8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004E15CE mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E15D6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E15DF);  // 004E15DA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E15DF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E15E3 push ecx
    c.esi = c.eax;  // 004E15E4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E15E6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E15EA push edx
    c.ecx = c.esi;  // 004E15EB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E15F2);  // 004E15ED call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E15F2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E15F9 jnz 0x004E161A
        c.eax = c.esp + 0x18u;  // 004E15FB lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E15FF push eax
        c.ecx = c.esp + 0x14u;  // 004E1600 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1604 push ecx
        c.ecx = c.esi;  // 004E1605 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004E1607 mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E160F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1618);  // 004E1613 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1618 mov eax, [eax]
    }
    c.edx = R32(0x8C731Cu);  // 004E161A mov edx, [0x008C731C]
    W32(c.eax + 0xCu, c.edx);  // 004E1620 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1623 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1629 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E162D push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E162E add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 004E1634 mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 004E163C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1645);  // 004E1640 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1645 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1649 push ecx
    c.esi = c.eax;  // 004E164A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E164C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1650 push edx
    c.ecx = c.esi;  // 004E1651 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1658);  // 004E1653 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1658 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E165F jnz 0x004E1680
        c.eax = c.esp + 0x18u;  // 004E1661 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1665 push eax
        c.ecx = c.esp + 0x14u;  // 004E1666 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E166A push ecx
        c.ecx = c.esi;  // 004E166B mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 004E166D mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 004E1675 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E167E);  // 004E1679 call 0x004608A0
        c.eax = R32(c.eax);  // 004E167E mov eax, [eax]
    }
    c.edx = R32(0x8C7328u);  // 004E1680 mov edx, [0x008C7328]
    W32(c.eax + 0xCu, c.edx);  // 004E1686 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1689 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E168F lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1693 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1694 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 004E169A mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 004E16A2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E16AB);  // 004E16A6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E16AB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E16AF push ecx
    c.esi = c.eax;  // 004E16B0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E16B2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E16B6 push edx
    c.ecx = c.esi;  // 004E16B7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E16BE);  // 004E16B9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E16BE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E16C5 jnz 0x004E16E6
        c.eax = c.esp + 0x18u;  // 004E16C7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E16CB push eax
        c.ecx = c.esp + 0x14u;  // 004E16CC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E16D0 push ecx
        c.ecx = c.esi;  // 004E16D1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 004E16D3 mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 004E16DB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E16E4);  // 004E16DF call 0x004608A0
        c.eax = R32(c.eax);  // 004E16E4 mov eax, [eax]
    }
    c.edx = R32(0x8C7334u);  // 004E16E6 mov edx, [0x008C7334]
    W32(c.eax + 0xCu, c.edx);  // 004E16EC mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E16EF mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E16F5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E16F9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E16FA add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 004E1700 mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 004E1708 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1711);  // 004E170C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1711 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1715 push ecx
    c.esi = c.eax;  // 004E1716 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1718 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E171C push edx
    c.ecx = c.esi;  // 004E171D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1724);  // 004E171F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1724 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E172B jnz 0x004E174C
        c.eax = c.esp + 0x18u;  // 004E172D lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1731 push eax
        c.ecx = c.esp + 0x14u;  // 004E1732 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1736 push ecx
        c.ecx = c.esi;  // 004E1737 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 004E1739 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 004E1741 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E174A);  // 004E1745 call 0x004608A0
        c.eax = R32(c.eax);  // 004E174A mov eax, [eax]
    }
    c.edx = R32(0x8C7340u);  // 004E174C mov edx, [0x008C7340]
    W32(c.eax + 0xCu, c.edx);  // 004E1752 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1755 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E175B lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E175F push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1760 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 004E1766 mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 004E176E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1777);  // 004E1772 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1777 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E177B push ecx
    c.esi = c.eax;  // 004E177C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E177E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1782 push edx
    c.ecx = c.esi;  // 004E1783 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E178A);  // 004E1785 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E178A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1791 jnz 0x004E17B2
        c.eax = c.esp + 0x18u;  // 004E1793 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1797 push eax
        c.ecx = c.esp + 0x14u;  // 004E1798 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E179C push ecx
        c.ecx = c.esi;  // 004E179D mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 004E179F mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 004E17A7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E17B0);  // 004E17AB call 0x004608A0
        c.eax = R32(c.eax);  // 004E17B0 mov eax, [eax]
    }
    c.edx = R32(0x8C734Cu);  // 004E17B2 mov edx, [0x008C734C]
    W32(c.eax + 0xCu, c.edx);  // 004E17B8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E17BB mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E17C1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E17C5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E17C6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 004E17CC mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 004E17D4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E17DD);  // 004E17D8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E17DD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E17E1 push ecx
    c.esi = c.eax;  // 004E17E2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E17E4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E17E8 push edx
    c.ecx = c.esi;  // 004E17E9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E17F0);  // 004E17EB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E17F0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E17F7 jnz 0x004E1818
        c.eax = c.esp + 0x18u;  // 004E17F9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E17FD push eax
        c.ecx = c.esp + 0x14u;  // 004E17FE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1802 push ecx
        c.ecx = c.esi;  // 004E1803 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 004E1805 mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 004E180D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1816);  // 004E1811 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1816 mov eax, [eax]
    }
    c.edx = R32(0x8C7358u);  // 004E1818 mov edx, [0x008C7358]
    W32(c.eax + 0xCu, c.edx);  // 004E181E mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1821 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1827 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E182B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E182C add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 004E1832 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 004E183A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1843);  // 004E183E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1843 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1847 push ecx
    c.esi = c.eax;  // 004E1848 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E184A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E184E push edx
    c.ecx = c.esi;  // 004E184F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1856);  // 004E1851 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1856 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E185D jnz 0x004E187E
        c.eax = c.esp + 0x18u;  // 004E185F lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1863 push eax
        c.ecx = c.esp + 0x14u;  // 004E1864 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1868 push ecx
        c.ecx = c.esi;  // 004E1869 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 004E186B mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 004E1873 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E187C);  // 004E1877 call 0x004608A0
        c.eax = R32(c.eax);  // 004E187C mov eax, [eax]
    }
    c.edx = R32(0x8C7364u);  // 004E187E mov edx, [0x008C7364]
    W32(c.eax + 0xCu, c.edx);  // 004E1884 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1887 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E188D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1891 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1892 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 004E1898 mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 004E18A0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E18A9);  // 004E18A4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E18A9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E18AD push ecx
    c.esi = c.eax;  // 004E18AE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E18B0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E18B4 push edx
    c.ecx = c.esi;  // 004E18B5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E18BC);  // 004E18B7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E18BC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E18C3 jnz 0x004E18E4
        c.eax = c.esp + 0x18u;  // 004E18C5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E18C9 push eax
        c.ecx = c.esp + 0x14u;  // 004E18CA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E18CE push ecx
        c.ecx = c.esi;  // 004E18CF mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 004E18D1 mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 004E18D9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E18E2);  // 004E18DD call 0x004608A0
        c.eax = R32(c.eax);  // 004E18E2 mov eax, [eax]
    }
    c.edx = R32(0x8C7370u);  // 004E18E4 mov edx, [0x008C7370]
    W32(c.eax + 0xCu, c.edx);  // 004E18EA mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E18ED mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E18F3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E18F7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E18F8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 004E18FE mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E1906 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E190F);  // 004E190A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E190F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1913 push ecx
    c.esi = c.eax;  // 004E1914 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1916 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E191A push edx
    c.ecx = c.esi;  // 004E191B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1922);  // 004E191D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1922 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1929 jnz 0x004E194A
        c.eax = c.esp + 0x18u;  // 004E192B lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E192F push eax
        c.ecx = c.esp + 0x14u;  // 004E1930 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1934 push ecx
        c.ecx = c.esi;  // 004E1935 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 004E1937 mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E193F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1948);  // 004E1943 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1948 mov eax, [eax]
    }
    c.edx = R32(0x8C72F8u);  // 004E194A mov edx, [0x008C72F8]
    W32(c.eax + 0xCu, c.edx);  // 004E1950 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1953 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1959 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E195D push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E195E add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 004E1964 mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 004E196C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1975);  // 004E1970 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1975 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1979 push ecx
    c.esi = c.eax;  // 004E197A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E197C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1980 push edx
    c.ecx = c.esi;  // 004E1981 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1988);  // 004E1983 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1988 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E198F jnz 0x004E19B0
        c.eax = c.esp + 0x18u;  // 004E1991 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1995 push eax
        c.ecx = c.esp + 0x14u;  // 004E1996 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E199A push ecx
        c.ecx = c.esi;  // 004E199B mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 004E199D mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 004E19A5 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E19AE);  // 004E19A9 call 0x004608A0
        c.eax = R32(c.eax);  // 004E19AE mov eax, [eax]
    }
    c.edx = R32(0x8C72C8u);  // 004E19B0 mov edx, [0x008C72C8]
    W32(c.eax + 0xCu, c.edx);  // 004E19B6 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E19B9 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E19BF lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E19C3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E19C4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 004E19CA mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 004E19D2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E19DB);  // 004E19D6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E19DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E19DF push ecx
    c.esi = c.eax;  // 004E19E0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E19E2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E19E6 push edx
    c.ecx = c.esi;  // 004E19E7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E19EE);  // 004E19E9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E19EE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E19F5 jnz 0x004E1A16
        c.eax = c.esp + 0x18u;  // 004E19F7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E19FB push eax
        c.ecx = c.esp + 0x14u;  // 004E19FC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1A00 push ecx
        c.ecx = c.esi;  // 004E1A01 mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004E1A03 mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 004E1A0B mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1A14);  // 004E1A0F call 0x004608A0
        c.eax = R32(c.eax);  // 004E1A14 mov eax, [eax]
    }
    c.edx = R32(0x8C7304u);  // 004E1A16 mov edx, [0x008C7304]
    W32(c.eax + 0xCu, c.edx);  // 004E1A1C mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1A1F mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1A25 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1A29 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1A2A add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E1A30 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E1A34 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1A3D);  // 004E1A38 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1A3D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1A41 push ecx
    c.esi = c.eax;  // 004E1A42 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1A44 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1A48 push edx
    c.ecx = c.esi;  // 004E1A49 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1A50);  // 004E1A4B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1A50 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1A57 jnz 0x004E1A74
        c.eax = c.esp + 0x18u;  // 004E1A59 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1A5D push eax
        c.ecx = c.esp + 0x14u;  // 004E1A5E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1A62 push ecx
        c.ecx = c.esi;  // 004E1A63 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E1A65 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E1A69 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1A72);  // 004E1A6D call 0x004608A0
        c.eax = R32(c.eax);  // 004E1A72 mov eax, [eax]
    }
    c.edx = R32(0x8C7310u);  // 004E1A74 mov edx, [0x008C7310]
    W32(c.eax + 0xCu, c.edx);  // 004E1A7A mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1A7D mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1A83 lea eax, [esp+0x18]
    c.edi = 0xCDC78F7u;  // 004E1A87 mov edi, 0xCDC78F7
    Push(c, c.eax);  // 004E1A8C push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1A8D add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 004E1A93 mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 004E1A9B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1AA4);  // 004E1A9F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1AA4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1AA8 push ecx
    c.esi = c.eax;  // 004E1AA9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1AAB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1AAF push edx
    c.ecx = c.esi;  // 004E1AB0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1AB7);  // 004E1AB2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1AB7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1ABE jnz 0x004E1ADF
        c.eax = c.esp + 0x18u;  // 004E1AC0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1AC4 push eax
        c.ecx = c.esp + 0x14u;  // 004E1AC5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1AC9 push ecx
        c.ecx = c.esi;  // 004E1ACA mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004E1ACC mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004E1AD4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1ADD);  // 004E1AD8 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1ADD mov eax, [eax]
    }
    c.edx = R32(0x8C7388u);  // 004E1ADF mov edx, [0x008C7388]
    W32(c.eax + 0xCu, c.edx);  // 004E1AE5 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1AE8 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1AEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1AF2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1AF3 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004E1AF9 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 004E1B01 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1B0A);  // 004E1B05 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1B0A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1B0E push ecx
    c.esi = c.eax;  // 004E1B0F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1B11 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1B15 push edx
    c.ecx = c.esi;  // 004E1B16 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1B1D);  // 004E1B18 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1B1D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1B24 jnz 0x004E1B45
        c.eax = c.esp + 0x18u;  // 004E1B26 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1B2A push eax
        c.ecx = c.esp + 0x14u;  // 004E1B2B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1B2F push ecx
        c.ecx = c.esi;  // 004E1B30 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 004E1B32 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 004E1B3A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1B43);  // 004E1B3E call 0x004608A0
        c.eax = R32(c.eax);  // 004E1B43 mov eax, [eax]
    }
    c.edx = R32(0x8C73A0u);  // 004E1B45 mov edx, [0x008C73A0]
    W32(c.eax + 0xCu, c.edx);  // 004E1B4B mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1B4E mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1B54 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1B58 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1B59 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 004E1B5F mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 004E1B67 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1B70);  // 004E1B6B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1B70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1B74 push ecx
    c.esi = c.eax;  // 004E1B75 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1B77 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1B7B push edx
    c.ecx = c.esi;  // 004E1B7C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1B83);  // 004E1B7E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1B83 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1B8A jnz 0x004E1BAB
        c.eax = c.esp + 0x18u;  // 004E1B8C lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1B90 push eax
        c.ecx = c.esp + 0x14u;  // 004E1B91 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1B95 push ecx
        c.ecx = c.esi;  // 004E1B96 mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 004E1B98 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 004E1BA0 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1BA9);  // 004E1BA4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1BA9 mov eax, [eax]
    }
    c.edx = R32(0x8C7394u);  // 004E1BAB mov edx, [0x008C7394]
    W32(c.eax + 0xCu, c.edx);  // 004E1BB1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1BB4 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1BBA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1BBE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1BBF add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004E1BC5 mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E1BCD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1BD6);  // 004E1BD1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1BD6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1BDA push ecx
    c.esi = c.eax;  // 004E1BDB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1BDD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1BE1 push edx
    c.ecx = c.esi;  // 004E1BE2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1BE9);  // 004E1BE4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1BE9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1BF0 jnz 0x004E1C11
        c.eax = c.esp + 0x18u;  // 004E1BF2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1BF6 push eax
        c.ecx = c.esp + 0x14u;  // 004E1BF7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1BFB push ecx
        c.ecx = c.esi;  // 004E1BFC mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004E1BFE mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E1C06 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1C0F);  // 004E1C0A call 0x004608A0
        c.eax = R32(c.eax);  // 004E1C0F mov eax, [eax]
    }
    c.edx = R32(0x8C73D0u);  // 004E1C11 mov edx, [0x008C73D0]
    W32(c.eax + 0xCu, c.edx);  // 004E1C17 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1C1A mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1C20 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1C24 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1C25 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 004E1C2B mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 004E1C33 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1C3C);  // 004E1C37 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1C3C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1C40 push ecx
    c.esi = c.eax;  // 004E1C41 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1C43 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1C47 push edx
    c.ecx = c.esi;  // 004E1C48 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1C4F);  // 004E1C4A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1C4F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1C56 jnz 0x004E1C77
        c.eax = c.esp + 0x18u;  // 004E1C58 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1C5C push eax
        c.ecx = c.esp + 0x14u;  // 004E1C5D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1C61 push ecx
        c.ecx = c.esi;  // 004E1C62 mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 004E1C64 mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 004E1C6C mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1C75);  // 004E1C70 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1C75 mov eax, [eax]
    }
    c.edx = R32(0x8C73DCu);  // 004E1C77 mov edx, [0x008C73DC]
    W32(c.eax + 0xCu, c.edx);  // 004E1C7D mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1C80 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1C86 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1C8A push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1C8B add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 004E1C91 mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 004E1C99 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1CA2);  // 004E1C9D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1CA2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1CA6 push ecx
    c.esi = c.eax;  // 004E1CA7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1CA9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1CAD push edx
    c.ecx = c.esi;  // 004E1CAE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1CB5);  // 004E1CB0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1CB5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1CBC jnz 0x004E1CDD
        c.eax = c.esp + 0x18u;  // 004E1CBE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1CC2 push eax
        c.ecx = c.esp + 0x14u;  // 004E1CC3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1CC7 push ecx
        c.ecx = c.esi;  // 004E1CC8 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 004E1CCA mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 004E1CD2 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1CDB);  // 004E1CD6 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1CDB mov eax, [eax]
    }
    c.edx = R32(0x8C73E8u);  // 004E1CDD mov edx, [0x008C73E8]
    W32(c.eax + 0xCu, c.edx);  // 004E1CE3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1CE6 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1CEC lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1CF0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1CF1 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 004E1CF7 mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 004E1CFF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1D08);  // 004E1D03 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1D08 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1D0C push ecx
    c.esi = c.eax;  // 004E1D0D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1D0F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1D13 push edx
    c.ecx = c.esi;  // 004E1D14 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1D1B);  // 004E1D16 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1D1B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1D22 jnz 0x004E1D43
        c.eax = c.esp + 0x18u;  // 004E1D24 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1D28 push eax
        c.ecx = c.esp + 0x14u;  // 004E1D29 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1D2D push ecx
        c.ecx = c.esi;  // 004E1D2E mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 004E1D30 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 004E1D38 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1D41);  // 004E1D3C call 0x004608A0
        c.eax = R32(c.eax);  // 004E1D41 mov eax, [eax]
    }
    c.edx = R32(0x8C73F4u);  // 004E1D43 mov edx, [0x008C73F4]
    W32(c.eax + 0xCu, c.edx);  // 004E1D49 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1D4C mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1D52 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1D56 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1D57 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 004E1D5D mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 004E1D65 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1D6E);  // 004E1D69 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1D6E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1D72 push ecx
    c.esi = c.eax;  // 004E1D73 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1D75 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1D79 push edx
    c.ecx = c.esi;  // 004E1D7A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1D81);  // 004E1D7C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1D81 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1D88 jnz 0x004E1DA9
        c.eax = c.esp + 0x18u;  // 004E1D8A lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1D8E push eax
        c.ecx = c.esp + 0x14u;  // 004E1D8F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1D93 push ecx
        c.ecx = c.esi;  // 004E1D94 mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 004E1D96 mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 004E1D9E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1DA7);  // 004E1DA2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1DA7 mov eax, [eax]
    }
    c.edx = R32(0x8C7400u);  // 004E1DA9 mov edx, [0x008C7400]
    W32(c.eax + 0xCu, c.edx);  // 004E1DAF mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1DB2 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1DB8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1DBC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1DBD add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 004E1DC3 mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 004E1DCB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1DD4);  // 004E1DCF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1DD4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1DD8 push ecx
    c.esi = c.eax;  // 004E1DD9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1DDB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1DDF push edx
    c.ecx = c.esi;  // 004E1DE0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1DE7);  // 004E1DE2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1DE7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1DEE jnz 0x004E1E0F
        c.eax = c.esp + 0x18u;  // 004E1DF0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1DF4 push eax
        c.ecx = c.esp + 0x14u;  // 004E1DF5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1DF9 push ecx
        c.ecx = c.esi;  // 004E1DFA mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 004E1DFC mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 004E1E04 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1E0D);  // 004E1E08 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1E0D mov eax, [eax]
    }
    c.edx = R32(0x8C740Cu);  // 004E1E0F mov edx, [0x008C740C]
    W32(c.eax + 0xCu, c.edx);  // 004E1E15 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1E18 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1E1E lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1E22 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1E23 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 004E1E29 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 004E1E31 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1E3A);  // 004E1E35 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1E3A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1E3E push ecx
    c.esi = c.eax;  // 004E1E3F mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1E41 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1E45 push edx
    c.ecx = c.esi;  // 004E1E46 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1E4D);  // 004E1E48 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1E4D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1E54 jnz 0x004E1E75
        c.eax = c.esp + 0x18u;  // 004E1E56 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1E5A push eax
        c.ecx = c.esp + 0x14u;  // 004E1E5B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1E5F push ecx
        c.ecx = c.esi;  // 004E1E60 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 004E1E62 mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 004E1E6A mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1E73);  // 004E1E6E call 0x004608A0
        c.eax = R32(c.eax);  // 004E1E73 mov eax, [eax]
    }
    c.edx = R32(0x8C7418u);  // 004E1E75 mov edx, [0x008C7418]
    W32(c.eax + 0xCu, c.edx);  // 004E1E7B mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1E7E mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1E84 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1E88 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1E89 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 004E1E8F mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 004E1E97 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1EA0);  // 004E1E9B call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1EA0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1EA4 push ecx
    c.esi = c.eax;  // 004E1EA5 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1EA7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1EAB push edx
    c.ecx = c.esi;  // 004E1EAC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1EB3);  // 004E1EAE call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1EB3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1EBA jnz 0x004E1EDB
        c.eax = c.esp + 0x18u;  // 004E1EBC lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1EC0 push eax
        c.ecx = c.esp + 0x14u;  // 004E1EC1 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1EC5 push ecx
        c.ecx = c.esi;  // 004E1EC6 mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 004E1EC8 mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 004E1ED0 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1ED9);  // 004E1ED4 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1ED9 mov eax, [eax]
    }
    c.edx = R32(0x8C7424u);  // 004E1EDB mov edx, [0x008C7424]
    W32(c.eax + 0xCu, c.edx);  // 004E1EE1 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1EE4 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1EEA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1EEE push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1EEF add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 004E1EF5 mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E1EFD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1F06);  // 004E1F01 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1F06 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1F0A push ecx
    c.esi = c.eax;  // 004E1F0B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1F0D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1F11 push edx
    c.ecx = c.esi;  // 004E1F12 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1F19);  // 004E1F14 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1F19 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1F20 jnz 0x004E1F41
        c.eax = c.esp + 0x18u;  // 004E1F22 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1F26 push eax
        c.ecx = c.esp + 0x14u;  // 004E1F27 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1F2B push ecx
        c.ecx = c.esi;  // 004E1F2C mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 004E1F2E mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E1F36 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1F3F);  // 004E1F3A call 0x004608A0
        c.eax = R32(c.eax);  // 004E1F3F mov eax, [eax]
    }
    c.edx = R32(0x8C73ACu);  // 004E1F41 mov edx, [0x008C73AC]
    W32(c.eax + 0xCu, c.edx);  // 004E1F47 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1F4A mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1F50 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1F54 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1F55 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 004E1F5B mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 004E1F63 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1F6C);  // 004E1F67 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1F6C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1F70 push ecx
    c.esi = c.eax;  // 004E1F71 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1F73 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1F77 push edx
    c.ecx = c.esi;  // 004E1F78 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1F7F);  // 004E1F7A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1F7F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1F86 jnz 0x004E1FA7
        c.eax = c.esp + 0x18u;  // 004E1F88 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1F8C push eax
        c.ecx = c.esp + 0x14u;  // 004E1F8D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1F91 push ecx
        c.ecx = c.esi;  // 004E1F92 mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 004E1F94 mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 004E1F9C mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E1FA5);  // 004E1FA0 call 0x004608A0
        c.eax = R32(c.eax);  // 004E1FA5 mov eax, [eax]
    }
    c.edx = R32(0x8C737Cu);  // 004E1FA7 mov edx, [0x008C737C]
    W32(c.eax + 0xCu, c.edx);  // 004E1FAD mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E1FB0 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E1FB6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E1FBA push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E1FBB add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 004E1FC1 mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 004E1FC9 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E1FD2);  // 004E1FCD call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E1FD2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E1FD6 push ecx
    c.esi = c.eax;  // 004E1FD7 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E1FD9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E1FDD push edx
    c.ecx = c.esi;  // 004E1FDE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E1FE5);  // 004E1FE0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E1FE5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E1FEC jnz 0x004E200D
        c.eax = c.esp + 0x18u;  // 004E1FEE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E1FF2 push eax
        c.ecx = c.esp + 0x14u;  // 004E1FF3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E1FF7 push ecx
        c.ecx = c.esi;  // 004E1FF8 mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004E1FFA mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 004E2002 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E200B);  // 004E2006 call 0x004608A0
        c.eax = R32(c.eax);  // 004E200B mov eax, [eax]
    }
    c.edx = R32(0x8C73B8u);  // 004E200D mov edx, [0x008C73B8]
    W32(c.eax + 0xCu, c.edx);  // 004E2013 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2016 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E201C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2020 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2021 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E2027 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E202B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2034);  // 004E202F call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2034 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2038 push ecx
    c.esi = c.eax;  // 004E2039 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E203B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E203F push edx
    c.ecx = c.esi;  // 004E2040 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2047);  // 004E2042 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2047 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E204E jnz 0x004E206B
        c.eax = c.esp + 0x18u;  // 004E2050 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2054 push eax
        c.ecx = c.esp + 0x14u;  // 004E2055 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2059 push ecx
        c.ecx = c.esi;  // 004E205A mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E205C mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E2060 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2069);  // 004E2064 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2069 mov eax, [eax]
    }
    c.edx = R32(0x8C73C4u);  // 004E206B mov edx, [0x008C73C4]
    W32(c.eax + 0xCu, c.edx);  // 004E2071 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2074 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E207A lea eax, [esp+0x18]
    c.edi = 0xCDC78F0u;  // 004E207E mov edi, 0xCDC78F0
    Push(c, c.eax);  // 004E2083 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2084 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 004E208A mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.edi);  // 004E2092 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E209B);  // 004E2096 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E209B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E209F push ecx
    c.esi = c.eax;  // 004E20A0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E20A2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E20A6 push edx
    c.ecx = c.esi;  // 004E20A7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E20AE);  // 004E20A9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E20AE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E20B5 jnz 0x004E20D6
        c.eax = c.esp + 0x18u;  // 004E20B7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E20BB push eax
        c.ecx = c.esp + 0x14u;  // 004E20BC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E20C0 push ecx
        c.ecx = c.esi;  // 004E20C1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004E20C3 mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004E20CB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E20D4);  // 004E20CF call 0x004608A0
        c.eax = R32(c.eax);  // 004E20D4 mov eax, [eax]
    }
    c.edx = R32(0x8C743Cu);  // 004E20D6 mov edx, [0x008C743C]
    W32(c.eax + 0xCu, c.edx);  // 004E20DC mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E20DF mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E20E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E20E9 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E20EA add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004E20F0 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.edi);  // 004E20F8 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2101);  // 004E20FC call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2101 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2105 push ecx
    c.esi = c.eax;  // 004E2106 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2108 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E210C push edx
    c.ecx = c.esi;  // 004E210D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2114);  // 004E210F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2114 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E211B jnz 0x004E213C
        c.eax = c.esp + 0x18u;  // 004E211D lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2121 push eax
        c.ecx = c.esp + 0x14u;  // 004E2122 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2126 push ecx
        c.ecx = c.esi;  // 004E2127 mov ecx, esi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 004E2129 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 004E2131 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E213A);  // 004E2135 call 0x004608A0
        c.eax = R32(c.eax);  // 004E213A mov eax, [eax]
    }
    c.edx = R32(0x8C7454u);  // 004E213C mov edx, [0x008C7454]
    W32(c.eax + 0xCu, c.edx);  // 004E2142 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2145 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E214B lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E214F push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2150 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 004E2156 mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.edi);  // 004E215E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2167);  // 004E2162 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2167 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E216B push ecx
    c.esi = c.eax;  // 004E216C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E216E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2172 push edx
    c.ecx = c.esi;  // 004E2173 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E217A);  // 004E2175 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E217A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2181 jnz 0x004E21A2
        c.eax = c.esp + 0x18u;  // 004E2183 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2187 push eax
        c.ecx = c.esp + 0x14u;  // 004E2188 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E218C push ecx
        c.ecx = c.esi;  // 004E218D mov ecx, esi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 004E218F mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 004E2197 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E21A0);  // 004E219B call 0x004608A0
        c.eax = R32(c.eax);  // 004E21A0 mov eax, [eax]
    }
    c.edx = R32(0x8C7448u);  // 004E21A2 mov edx, [0x008C7448]
    W32(c.eax + 0xCu, c.edx);  // 004E21A8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E21AB mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E21B1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E21B5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E21B6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004E21BC mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E21C4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E21CD);  // 004E21C8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E21CD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E21D1 push ecx
    c.esi = c.eax;  // 004E21D2 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E21D4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E21D8 push edx
    c.ecx = c.esi;  // 004E21D9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E21E0);  // 004E21DB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E21E0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E21E7 jnz 0x004E2208
        c.eax = c.esp + 0x18u;  // 004E21E9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E21ED push eax
        c.ecx = c.esp + 0x14u;  // 004E21EE lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E21F2 push ecx
        c.ecx = c.esi;  // 004E21F3 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004E21F5 mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E21FD mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2206);  // 004E2201 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2206 mov eax, [eax]
    }
    c.edx = R32(0x8C7484u);  // 004E2208 mov edx, [0x008C7484]
    W32(c.eax + 0xCu, c.edx);  // 004E220E mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2211 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2217 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E221B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E221C add ecx, 0x19C
    W32(c.esp + 0x14u, 0x345EAC56u);  // 004E2222 mov dword ptr [esp+0x14], 0x345EAC56
    W32(c.esp + 0x1Cu, c.edi);  // 004E222A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2233);  // 004E222E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2233 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2237 push ecx
    c.esi = c.eax;  // 004E2238 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E223A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E223E push edx
    c.ecx = c.esi;  // 004E223F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2246);  // 004E2241 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2246 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E224D jnz 0x004E226E
        c.eax = c.esp + 0x18u;  // 004E224F lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2253 push eax
        c.ecx = c.esp + 0x14u;  // 004E2254 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2258 push ecx
        c.ecx = c.esi;  // 004E2259 mov ecx, esi
        W32(c.esp + 0x20u, 0x345EAC56u);  // 004E225B mov dword ptr [esp+0x20], 0x345EAC56
        W32(c.esp + 0x24u, c.ebx);  // 004E2263 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E226C);  // 004E2267 call 0x004608A0
        c.eax = R32(c.eax);  // 004E226C mov eax, [eax]
    }
    c.edx = R32(0x8C7490u);  // 004E226E mov edx, [0x008C7490]
    W32(c.eax + 0xCu, c.edx);  // 004E2274 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2277 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E227D lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2281 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2282 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D6Au);  // 004E2288 mov dword ptr [esp+0x14], 0x8BA57D6A
    W32(c.esp + 0x1Cu, c.edi);  // 004E2290 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2299);  // 004E2294 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2299 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E229D push ecx
    c.esi = c.eax;  // 004E229E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E22A0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E22A4 push edx
    c.ecx = c.esi;  // 004E22A5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E22AC);  // 004E22A7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E22AC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E22B3 jnz 0x004E22D4
        c.eax = c.esp + 0x18u;  // 004E22B5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E22B9 push eax
        c.ecx = c.esp + 0x14u;  // 004E22BA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E22BE push ecx
        c.ecx = c.esi;  // 004E22BF mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D6Au);  // 004E22C1 mov dword ptr [esp+0x20], 0x8BA57D6A
        W32(c.esp + 0x24u, c.ebx);  // 004E22C9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E22D2);  // 004E22CD call 0x004608A0
        c.eax = R32(c.eax);  // 004E22D2 mov eax, [eax]
    }
    c.edx = R32(0x8C749Cu);  // 004E22D4 mov edx, [0x008C749C]
    W32(c.eax + 0xCu, c.edx);  // 004E22DA mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E22DD mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E22E3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E22E7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E22E8 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5A760u);  // 004E22EE mov dword ptr [esp+0x14], 0x95F5A760
    W32(c.esp + 0x1Cu, c.edi);  // 004E22F6 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E22FF);  // 004E22FA call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E22FF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2303 push ecx
    c.esi = c.eax;  // 004E2304 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2306 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E230A push edx
    c.ecx = c.esi;  // 004E230B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2312);  // 004E230D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2312 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2319 jnz 0x004E233A
        c.eax = c.esp + 0x18u;  // 004E231B lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E231F push eax
        c.ecx = c.esp + 0x14u;  // 004E2320 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2324 push ecx
        c.ecx = c.esi;  // 004E2325 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5A760u);  // 004E2327 mov dword ptr [esp+0x20], 0x95F5A760
        W32(c.esp + 0x24u, c.ebx);  // 004E232F mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2338);  // 004E2333 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2338 mov eax, [eax]
    }
    c.edx = R32(0x8C74A8u);  // 004E233A mov edx, [0x008C74A8]
    W32(c.eax + 0xCu, c.edx);  // 004E2340 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2343 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2349 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E234D push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E234E add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEB4F706u);  // 004E2354 mov dword ptr [esp+0x14], 0xBEB4F706
    W32(c.esp + 0x1Cu, c.edi);  // 004E235C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2365);  // 004E2360 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2365 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2369 push ecx
    c.esi = c.eax;  // 004E236A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E236C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2370 push edx
    c.ecx = c.esi;  // 004E2371 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2378);  // 004E2373 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2378 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E237F jnz 0x004E23A0
        c.eax = c.esp + 0x18u;  // 004E2381 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2385 push eax
        c.ecx = c.esp + 0x14u;  // 004E2386 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E238A push ecx
        c.ecx = c.esi;  // 004E238B mov ecx, esi
        W32(c.esp + 0x20u, 0xBEB4F706u);  // 004E238D mov dword ptr [esp+0x20], 0xBEB4F706
        W32(c.esp + 0x24u, c.ebx);  // 004E2395 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E239E);  // 004E2399 call 0x004608A0
        c.eax = R32(c.eax);  // 004E239E mov eax, [eax]
    }
    c.edx = R32(0x8C74B4u);  // 004E23A0 mov edx, [0x008C74B4]
    W32(c.eax + 0xCu, c.edx);  // 004E23A6 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E23A9 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E23AF lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E23B3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E23B4 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BA57D74u);  // 004E23BA mov dword ptr [esp+0x14], 0x8BA57D74
    W32(c.esp + 0x1Cu, c.edi);  // 004E23C2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E23CB);  // 004E23C6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E23CB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E23CF push ecx
    c.esi = c.eax;  // 004E23D0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E23D2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E23D6 push edx
    c.ecx = c.esi;  // 004E23D7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E23DE);  // 004E23D9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E23DE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E23E5 jnz 0x004E2406
        c.eax = c.esp + 0x18u;  // 004E23E7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E23EB push eax
        c.ecx = c.esp + 0x14u;  // 004E23EC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E23F0 push ecx
        c.ecx = c.esi;  // 004E23F1 mov ecx, esi
        W32(c.esp + 0x20u, 0x8BA57D74u);  // 004E23F3 mov dword ptr [esp+0x20], 0x8BA57D74
        W32(c.esp + 0x24u, c.ebx);  // 004E23FB mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2404);  // 004E23FF call 0x004608A0
        c.eax = R32(c.eax);  // 004E2404 mov eax, [eax]
    }
    c.edx = R32(0x8C74C0u);  // 004E2406 mov edx, [0x008C74C0]
    W32(c.eax + 0xCu, c.edx);  // 004E240C mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E240F mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2415 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2419 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E241A add ecx, 0x19C
    W32(c.esp + 0x14u, 0x95F5DF60u);  // 004E2420 mov dword ptr [esp+0x14], 0x95F5DF60
    W32(c.esp + 0x1Cu, c.edi);  // 004E2428 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2431);  // 004E242C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2431 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2435 push ecx
    c.esi = c.eax;  // 004E2436 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2438 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E243C push edx
    c.ecx = c.esi;  // 004E243D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2444);  // 004E243F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2444 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E244B jnz 0x004E246C
        c.eax = c.esp + 0x18u;  // 004E244D lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2451 push eax
        c.ecx = c.esp + 0x14u;  // 004E2452 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2456 push ecx
        c.ecx = c.esi;  // 004E2457 mov ecx, esi
        W32(c.esp + 0x20u, 0x95F5DF60u);  // 004E2459 mov dword ptr [esp+0x20], 0x95F5DF60
        W32(c.esp + 0x24u, c.ebx);  // 004E2461 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E246A);  // 004E2465 call 0x004608A0
        c.eax = R32(c.eax);  // 004E246A mov eax, [eax]
    }
    c.edx = R32(0x8C74CCu);  // 004E246C mov edx, [0x008C74CC]
    W32(c.eax + 0xCu, c.edx);  // 004E2472 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2475 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E247B lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E247F push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2480 add ecx, 0x19C
    W32(c.esp + 0x14u, 0xBEBBF706u);  // 004E2486 mov dword ptr [esp+0x14], 0xBEBBF706
    W32(c.esp + 0x1Cu, c.edi);  // 004E248E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2497);  // 004E2492 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2497 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E249B push ecx
    c.esi = c.eax;  // 004E249C mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E249E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E24A2 push edx
    c.ecx = c.esi;  // 004E24A3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E24AA);  // 004E24A5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E24AA mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E24B1 jnz 0x004E24D2
        c.eax = c.esp + 0x18u;  // 004E24B3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E24B7 push eax
        c.ecx = c.esp + 0x14u;  // 004E24B8 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E24BC push ecx
        c.ecx = c.esi;  // 004E24BD mov ecx, esi
        W32(c.esp + 0x20u, 0xBEBBF706u);  // 004E24BF mov dword ptr [esp+0x20], 0xBEBBF706
        W32(c.esp + 0x24u, c.ebx);  // 004E24C7 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E24D0);  // 004E24CB call 0x004608A0
        c.eax = R32(c.eax);  // 004E24D0 mov eax, [eax]
    }
    c.edx = R32(0x8C74D8u);  // 004E24D2 mov edx, [0x008C74D8]
    W32(c.eax + 0xCu, c.edx);  // 004E24D8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E24DB mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E24E1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E24E5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E24E6 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AF9A2F2u);  // 004E24EC mov dword ptr [esp+0x14], 0x8AF9A2F2
    W32(c.esp + 0x1Cu, c.edi);  // 004E24F4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E24FD);  // 004E24F8 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E24FD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2501 push ecx
    c.esi = c.eax;  // 004E2502 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2504 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2508 push edx
    c.ecx = c.esi;  // 004E2509 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2510);  // 004E250B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2510 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2517 jnz 0x004E2538
        c.eax = c.esp + 0x18u;  // 004E2519 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E251D push eax
        c.ecx = c.esp + 0x14u;  // 004E251E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2522 push ecx
        c.ecx = c.esi;  // 004E2523 mov ecx, esi
        W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 004E2525 mov dword ptr [esp+0x20], 0x8AF9A2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E252D mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2536);  // 004E2531 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2536 mov eax, [eax]
    }
    c.edx = R32(0x8C7460u);  // 004E2538 mov edx, [0x008C7460]
    W32(c.eax + 0xCu, c.edx);  // 004E253E mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E2541 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2547 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E254B push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E254C add ecx, 0x19C
    W32(c.esp + 0x14u, 0xE0D0EEA0u);  // 004E2552 mov dword ptr [esp+0x14], 0xE0D0EEA0
    W32(c.esp + 0x1Cu, c.edi);  // 004E255A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E2563);  // 004E255E call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2563 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2567 push ecx
    c.esi = c.eax;  // 004E2568 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E256A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E256E push edx
    c.ecx = c.esi;  // 004E256F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E2576);  // 004E2571 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2576 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E257D jnz 0x004E259E
        c.eax = c.esp + 0x18u;  // 004E257F lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2583 push eax
        c.ecx = c.esp + 0x14u;  // 004E2584 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2588 push ecx
        c.ecx = c.esi;  // 004E2589 mov ecx, esi
        W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 004E258B mov dword ptr [esp+0x20], 0xE0D0EEA0
        W32(c.esp + 0x24u, c.ebx);  // 004E2593 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E259C);  // 004E2597 call 0x004608A0
        c.eax = R32(c.eax);  // 004E259C mov eax, [eax]
    }
    c.edx = R32(0x8C7430u);  // 004E259E mov edx, [0x008C7430]
    W32(c.eax + 0xCu, c.edx);  // 004E25A4 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E25A7 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E25AD lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E25B1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E25B2 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8A8B7C57u);  // 004E25B8 mov dword ptr [esp+0x14], 0x8A8B7C57
    W32(c.esp + 0x1Cu, c.edi);  // 004E25C0 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E25C9);  // 004E25C4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E25C9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E25CD push ecx
    c.esi = c.eax;  // 004E25CE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E25D0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E25D4 push edx
    c.ecx = c.esi;  // 004E25D5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E25DC);  // 004E25D7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E25DC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E25E3 jnz 0x004E2604
        c.eax = c.esp + 0x18u;  // 004E25E5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E25E9 push eax
        c.ecx = c.esp + 0x14u;  // 004E25EA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E25EE push ecx
        c.ecx = c.esi;  // 004E25EF mov ecx, esi
        W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004E25F1 mov dword ptr [esp+0x20], 0x8A8B7C57
        W32(c.esp + 0x24u, c.ebx);  // 004E25F9 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2602);  // 004E25FD call 0x004608A0
        c.eax = R32(c.eax);  // 004E2602 mov eax, [eax]
    }
    c.edx = R32(0x8C746Cu);  // 004E2604 mov edx, [0x008C746C]
    W32(c.eax + 0xCu, c.edx);  // 004E260A mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E260D mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2613 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2617 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2618 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 004E261E mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 004E2622 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E262B);  // 004E2626 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E262B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E262F push ecx
    c.esi = c.eax;  // 004E2630 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2632 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2636 push edx
    c.ecx = c.esi;  // 004E2637 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E263E);  // 004E2639 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E263E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E2645 jnz 0x004E2662
        c.eax = c.esp + 0x18u;  // 004E2647 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E264B push eax
        c.ecx = c.esp + 0x14u;  // 004E264C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2650 push ecx
        c.ecx = c.esi;  // 004E2651 mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 004E2653 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebx);  // 004E2657 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2660);  // 004E265B call 0x004608A0
        c.eax = R32(c.eax);  // 004E2660 mov eax, [eax]
    }
    c.edx = R32(0x8C7478u);  // 004E2662 mov edx, [0x008C7478]
    W32(c.eax + 0xCu, c.edx);  // 004E2668 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E266B mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2671 lea eax, [esp+0x18]
    c.esi = 0xCDC78F1u;  // 004E2675 mov esi, 0xCDC78F1
    Push(c, c.eax);  // 004E267A push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E267B add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8AA69263u);  // 004E2681 mov dword ptr [esp+0x14], 0x8AA69263
    W32(c.esp + 0x1Cu, c.esi);  // 004E2689 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x004E2692);  // 004E268D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E2692 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2696 push ecx
    c.edi = c.eax;  // 004E2697 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2699 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E269D push edx
    c.ecx = c.edi;  // 004E269E mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004E26A5);  // 004E26A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E26A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 004E26AC jnz 0x004E26CD
        c.eax = c.esp + 0x18u;  // 004E26AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E26B2 push eax
        c.ecx = c.esp + 0x14u;  // 004E26B3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E26B7 push ecx
        c.ecx = c.edi;  // 004E26B8 mov ecx, edi
        W32(c.esp + 0x20u, 0x8AA69263u);  // 004E26BA mov dword ptr [esp+0x20], 0x8AA69263
        W32(c.esp + 0x24u, c.ebx);  // 004E26C2 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E26CB);  // 004E26C6 call 0x004608A0
        c.eax = R32(c.eax);  // 004E26CB mov eax, [eax]
    }
    c.edx = R32(0x8C74F0u);  // 004E26CD mov edx, [0x008C74F0]
    W32(c.eax + 0xCu, c.edx);  // 004E26D3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E26D6 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E26DC lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E26E0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E26E1 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x140AAA8Fu);  // 004E26E7 mov dword ptr [esp+0x14], 0x140AAA8F
    W32(c.esp + 0x1Cu, c.esi);  // 004E26EF mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x004E26F8);  // 004E26F3 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E26F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E26FC push ecx
    c.edi = c.eax;  // 004E26FD mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 004E26FF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2703 push edx
    c.ecx = c.edi;  // 004E2704 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004E270B);  // 004E2706 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E270B mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 004E2712 jnz 0x004E2733
        c.eax = c.esp + 0x18u;  // 004E2714 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E2718 push eax
        c.ecx = c.esp + 0x14u;  // 004E2719 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E271D push ecx
        c.ecx = c.edi;  // 004E271E mov ecx, edi
        W32(c.esp + 0x20u, 0x140AAA8Fu);  // 004E2720 mov dword ptr [esp+0x20], 0x140AAA8F
        W32(c.esp + 0x24u, c.ebx);  // 004E2728 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2731);  // 004E272C call 0x004608A0
        c.eax = R32(c.eax);  // 004E2731 mov eax, [eax]
    }
    c.edx = R32(0x8C7508u);  // 004E2733 mov edx, [0x008C7508]
    W32(c.eax + 0xCu, c.edx);  // 004E2739 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E273C mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E2742 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2746 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E2747 add ecx, 0x19C
    W32(c.esp + 0x14u, 0x3453EC23u);  // 004E274D mov dword ptr [esp+0x14], 0x3453EC23
    W32(c.esp + 0x1Cu, c.esi);  // 004E2755 mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x004E275E);  // 004E2759 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E275E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E2762 push ecx
    c.edi = c.eax;  // 004E2763 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 004E2765 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E2769 push edx
    c.ecx = c.edi;  // 004E276A mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004E2771);  // 004E276C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E2771 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 004E2778 jnz 0x004E2799
        c.eax = c.esp + 0x18u;  // 004E277A lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E277E push eax
        c.ecx = c.esp + 0x14u;  // 004E277F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E2783 push ecx
        c.ecx = c.edi;  // 004E2784 mov ecx, edi
        W32(c.esp + 0x20u, 0x3453EC23u);  // 004E2786 mov dword ptr [esp+0x20], 0x3453EC23
        W32(c.esp + 0x24u, c.ebx);  // 004E278E mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E2797);  // 004E2792 call 0x004608A0
        c.eax = R32(c.eax);  // 004E2797 mov eax, [eax]
    }
    c.edx = R32(0x8C74FCu);  // 004E2799 mov edx, [0x008C74FC]
    W32(c.eax + 0xCu, c.edx);  // 004E279F mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E27A2 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E27A8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E27AC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E27AD add ecx, 0x19C
    W32(c.esp + 0x14u, 0x8BD5B2F2u);  // 004E27B3 mov dword ptr [esp+0x14], 0x8BD5B2F2
    W32(c.esp + 0x1Cu, c.esi);  // 004E27BB mov [esp+0x1C], esi
    CallAt(c, 0x004641E0, 0x004E27C4);  // 004E27BF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E27C4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E27C8 push ecx
    c.edi = c.eax;  // 004E27C9 mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 004E27CB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E27CF push edx
    c.ecx = c.edi;  // 004E27D0 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004E27D7);  // 004E27D2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E27D7 mov eax, [esp+0x18]
    if (c.eax == R32(c.edi + 0x8u)) {  // 004E27DE jnz 0x004E27FF
        c.eax = c.esp + 0x18u;  // 004E27E0 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E27E4 push eax
        c.ecx = c.esp + 0x14u;  // 004E27E5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E27E9 push ecx
        c.ecx = c.edi;  // 004E27EA mov ecx, edi
        W32(c.esp + 0x20u, 0x8BD5B2F2u);  // 004E27EC mov dword ptr [esp+0x20], 0x8BD5B2F2
        W32(c.esp + 0x24u, c.ebx);  // 004E27F4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x004E27FD);  // 004E27F8 call 0x004608A0
        c.eax = R32(c.eax);  // 004E27FD mov eax, [eax]
    }
    c.edx = R32(0x8C7538u);  // 004E27FF mov edx, [0x008C7538]
    W32(c.eax + 0xCu, c.edx);  // 004E2805 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 004E2808 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E280C push eax
    c.ecx = c.esp + 0x14u;  // 004E280D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E2811 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2812 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2818 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x345EAC56u);  // 004E281E mov dword ptr [esp+0x20], 0x345EAC56
    W32(c.esp + 0x18u, c.esi);  // 004E2826 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E282F);  // 004E282A call 0x004641E0
    c.ecx = c.eax;  // 004E282F mov ecx, eax
    CallAt(c, 0x00461030, 0x004E2836);  // 004E2831 call 0x00461030
    c.edx = R32(0x8C7544u);  // 004E2836 mov edx, [0x008C7544]
    W32(c.eax, c.edx);  // 004E283C mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E283E lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2842 push eax
    c.ecx = c.esp + 0x14u;  // 004E2843 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E2847 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2848 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E284E add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8BA57D6Au);  // 004E2854 mov dword ptr [esp+0x20], 0x8BA57D6A
    W32(c.esp + 0x18u, c.esi);  // 004E285C mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E2865);  // 004E2860 call 0x004641E0
    c.ecx = c.eax;  // 004E2865 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E286C);  // 004E2867 call 0x00461030
    c.edx = R32(0x8C7550u);  // 004E286C mov edx, [0x008C7550]
    W32(c.eax, c.edx);  // 004E2872 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E2874 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2878 push eax
    c.ecx = c.esp + 0x14u;  // 004E2879 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E287D push ecx
    c.ecx = R32(0x921D6Cu);  // 004E287E mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2884 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x95F5A760u);  // 004E288A mov dword ptr [esp+0x20], 0x95F5A760
    W32(c.esp + 0x18u, c.esi);  // 004E2892 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E289B);  // 004E2896 call 0x004641E0
    c.ecx = c.eax;  // 004E289B mov ecx, eax
    CallAt(c, 0x00461030, 0x004E28A2);  // 004E289D call 0x00461030
    c.edx = R32(0x8C755Cu);  // 004E28A2 mov edx, [0x008C755C]
    W32(c.eax, c.edx);  // 004E28A8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E28AA lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E28AE push eax
    c.ecx = c.esp + 0x14u;  // 004E28AF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E28B3 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E28B4 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E28BA add ecx, 0x19C
    W32(c.esp + 0x20u, 0xBEB4F706u);  // 004E28C0 mov dword ptr [esp+0x20], 0xBEB4F706
    W32(c.esp + 0x18u, c.esi);  // 004E28C8 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E28D1);  // 004E28CC call 0x004641E0
    c.ecx = c.eax;  // 004E28D1 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E28D8);  // 004E28D3 call 0x00461030
    c.edx = R32(0x8C7568u);  // 004E28D8 mov edx, [0x008C7568]
    W32(c.eax, c.edx);  // 004E28DE mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E28E0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E28E4 push eax
    c.ecx = c.esp + 0x14u;  // 004E28E5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E28E9 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E28EA mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E28F0 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8BA57D74u);  // 004E28F6 mov dword ptr [esp+0x20], 0x8BA57D74
    W32(c.esp + 0x18u, c.esi);  // 004E28FE mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E2907);  // 004E2902 call 0x004641E0
    c.ecx = c.eax;  // 004E2907 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E290E);  // 004E2909 call 0x00461030
    c.edx = R32(0x8C7574u);  // 004E290E mov edx, [0x008C7574]
    W32(c.eax, c.edx);  // 004E2914 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E2916 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E291A push eax
    c.ecx = c.esp + 0x14u;  // 004E291B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E291F push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2920 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2926 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x95F5DF60u);  // 004E292C mov dword ptr [esp+0x20], 0x95F5DF60
    W32(c.esp + 0x18u, c.esi);  // 004E2934 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E293D);  // 004E2938 call 0x004641E0
    c.ecx = c.eax;  // 004E293D mov ecx, eax
    CallAt(c, 0x00461030, 0x004E2944);  // 004E293F call 0x00461030
    c.edx = R32(0x8C7580u);  // 004E2944 mov edx, [0x008C7580]
    W32(c.eax, c.edx);  // 004E294A mov [eax], edx
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 004E294C mov dword ptr [esp+0x18], 0xBEBBF706
    c.eax = c.esp + 0x18u;  // 004E2954 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2958 push eax
    c.ecx = c.esp + 0x14u;  // 004E2959 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E295D push ecx
    c.ecx = R32(0x921D6Cu);  // 004E295E mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2964 add ecx, 0x19C
    W32(c.esp + 0x18u, c.esi);  // 004E296A mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E2973);  // 004E296E call 0x004641E0
    c.ecx = c.eax;  // 004E2973 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E297A);  // 004E2975 call 0x00461030
    c.edx = R32(0x8C758Cu);  // 004E297A mov edx, [0x008C758C]
    W32(c.eax, c.edx);  // 004E2980 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E2982 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2986 push eax
    c.ecx = c.esp + 0x14u;  // 004E2987 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E298B push ecx
    c.ecx = R32(0x921D6Cu);  // 004E298C mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2992 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8AF9A2F2u);  // 004E2998 mov dword ptr [esp+0x20], 0x8AF9A2F2
    W32(c.esp + 0x18u, c.esi);  // 004E29A0 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E29A9);  // 004E29A4 call 0x004641E0
    c.ecx = c.eax;  // 004E29A9 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E29B0);  // 004E29AB call 0x00461030
    c.edx = R32(0x8C7514u);  // 004E29B0 mov edx, [0x008C7514]
    W32(c.eax, c.edx);  // 004E29B6 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E29B8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E29BC push eax
    c.ecx = c.esp + 0x14u;  // 004E29BD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E29C1 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E29C2 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E29C8 add ecx, 0x19C
    W32(c.esp + 0x20u, 0xE0D0EEA0u);  // 004E29CE mov dword ptr [esp+0x20], 0xE0D0EEA0
    W32(c.esp + 0x18u, c.esi);  // 004E29D6 mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E29DF);  // 004E29DA call 0x004641E0
    c.ecx = c.eax;  // 004E29DF mov ecx, eax
    CallAt(c, 0x00461030, 0x004E29E6);  // 004E29E1 call 0x00461030
    c.edx = R32(0x8C74E4u);  // 004E29E6 mov edx, [0x008C74E4]
    W32(c.eax, c.edx);  // 004E29EC mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E29EE lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E29F2 push eax
    c.ecx = c.esp + 0x14u;  // 004E29F3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E29F7 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E29F8 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E29FE add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8A8B7C57u);  // 004E2A04 mov dword ptr [esp+0x20], 0x8A8B7C57
    W32(c.esp + 0x18u, c.esi);  // 004E2A0C mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E2A15);  // 004E2A10 call 0x004641E0
    c.ecx = c.eax;  // 004E2A15 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E2A1C);  // 004E2A17 call 0x00461030
    c.edx = R32(0x8C7520u);  // 004E2A1C mov edx, [0x008C7520]
    W32(c.eax, c.edx);  // 004E2A22 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E2A24 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2A28 push eax
    c.ecx = c.esp + 0x14u;  // 004E2A29 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E2A2D push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2A2E mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2A34 add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebp);  // 004E2A3A mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 004E2A3E mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x004E2A47);  // 004E2A42 call 0x004641E0
    c.ecx = c.eax;  // 004E2A47 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E2A4E);  // 004E2A49 call 0x00461030
    c.edx = R32(0x8C752Cu);  // 004E2A4E mov edx, [0x008C752C]
    W32(c.eax, c.edx);  // 004E2A54 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004E2A56 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E2A5A push eax
    c.ecx = c.esp + 0x14u;  // 004E2A5B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E2A5F push ecx
    c.ecx = R32(0x921D6Cu);  // 004E2A60 mov ecx, [0x00921D6C]
    c.ecx = c.ecx + 0x19Cu;  // 004E2A66 add ecx, 0x19C
    W32(c.esp + 0x20u, 0x8AA69263u);  // 004E2A6C mov dword ptr [esp+0x20], 0x8AA69263
    W32(c.esp + 0x18u, 0xC966B4D2u);  // 004E2A74 mov dword ptr [esp+0x18], 0xC966B4D2
    CallAt(c, 0x004641E0, 0x004E2A81);  // 004E2A7C call 0x004641E0
    c.ecx = c.eax;  // 004E2A81 mov ecx, eax
    CallAt(c, 0x00461030, 0x004E2A88);  // 004E2A83 call 0x00461030
    c.edx = R32(0x8C7208u);  // 004E2A88 mov edx, [0x008C7208]
    c.edi = Pop(c);  // 004E2A8E pop edi
    W32(c.eax, c.edx);  // 004E2A8F mov [eax], edx
    c.esi = Pop(c);  // 004E2A91 pop esi
    c.ebp = Pop(c);  // 004E2A92 pop ebp
    c.ebx = Pop(c);  // 004E2A93 pop ebx
    c.esp = c.ebp;  // 004E2A94 mov esp, ebp
    c.ebp = Pop(c);  // 004E2A96 pop ebp
    return Ret(c);  // 004E2A97 ret
}

// LevelScript_tunisia_CallFunctionByHash (004E7D20): calls Scr_StartThreadFunctor1 (8 times), Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (18 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1 (15 times), Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (2 times); threads of Bro__treefall_callbacked__treefall, BroLvl_tunisia_Event6Vehicles, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, Bro__spawner_gmi__KillFriends_Damage_Think, BroScr_SetupStackers, BroLvl_tunisia_CrossroadsInfantry, BroLvl_tunisia_Event4SchreckEast, Bro_tunisia2__DestroyTruck, BroLvl_tunisia_Event4SchreckWest, Bro_tunisia3__event8_DestroyCar, Bro_tunisia__crossroads_DestroyWall2, Bro_tunisia2__event6_EnemyReinforcements, Bro_tunisia2__event3_DestroyNorthBuilding, Bro_tunisia3__FlakDamageTrigger, BroScr_WindowBreakSetup, Bro__window_gmi__new_window_break, Bro_tunisia2__event3_FlakBunkerShot, Bro_tunisia_utility__PrintBlockadeTextForward, Bro_tunisia3__Event7DestroyKubel, Bro__spawner_gmi__Allies_Death, BroLvl_tunisia_Event4Panzers, Bro_tunisia__event1_EnableBlocker, BroLvl_tunisia_Event2Defenders, Bro__util__Switch_Music, BroScr_AiSpawnInit, Bro_tunisia__crossroads_DestroyBuilding2, Bro_tunisia2__event4_DestroyPanzer1Wall, Bro_tunisia__crossroads_DestroyWall, Bro_tunisia2__SandbagThrowMG42_a, BroScr_SetupSpawnerTriggers, BroLvl_tunisia_TankjackGuys, Bro_tunisia2__event4_DestroyWestBuildingDoorway, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, BroScr_SetupExploders, Bro_tunisia2__event6_NotifyAboutReinforcements, Bro_tunisia2__event3_NotifyFlakDeath, BroScr_PanzerfaustAmmoBox, Bro_tunisia2__event4_DestroySouthBuildingCorner, Bro_tunisia3__event8_DestroyTruck2, Bro_tunisia3__event8_DestroyTruck3, Bro_tunisia3__event8_DestroyTruck1, BroScr_MgUserGoToNode, Bro_tunisia_flakgun__GuyPain, Bro_tunisia2__event3_NotifyMG42Death, Bro_tunisia_flakgun__GuyDeath, BroScr_EmptyFunc, Bro_tunisia2__ThrowMG42_a, Bro__spawner_gmi__tanksquish, BroScr_SetupStackers_2, Bro_tunisia2__event4_DestroyWestBuildingWallA, Bro_tunisia2__event4_DestroyWestBuildingWallB, BroLvl_tunisia_SetupEvent4Panzer1Targets, Bro_tunisia_utility__GenericExploder, BroLvl_tunisia_SetupEvent4Panzer2Targets, Bro__spawner_gmi__friendly_wave_callback, Bro_tunisia_utility__PrintBlockadeTextBack, Bro_tunisia2__event4_AddFriendlyTargetsToTank, Bro_tunisia2__event5_DestroyRubbleA, Bro_tunisia__event2_DestroyGarage_b, Bro_tunisia2__event5_DestroyRubbleB, Bro_tunisia__event2_DestroyGarage_a, Bro_tunisia2__event6_StartAction, Bro__spawner_gmi__Axis_Death, Bro_tunisia__crossroads_DestroyBuilding, Bro_tunisia2__event3_HandleLeadTankDeath, Bro_tunisia_utility__CommendPlayer, Bro_tunisia_utility__DestroyObject, Bro_tunisia__event2_DestroyWall_b, Bro_tunisia__event2_DestroyWall_a, Bro_tunisia__event2_DestroyWall_c, Bro_tunisia2__event3_MGWallShot, BroScr_DeleteEnt, BroScr_GetGameSkill
void LevelScript_tunisia_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004E7D20 mov eax, [esp+0x04]
    if (c.eax <= 0x8431C3EBu) {  // 004E7D29 jnbe 0x004E83C8
        if (c.eax != 0x8431C3EBu) {  // 004E7D2F jz 0x004E83A7
            if (c.eax <= 0x4AB682B8u) {  // 004E7D3A jnbe 0x004E80B4
                if (c.eax != 0x4AB682B8u) {  // 004E7D40 jz 0x004E8093
                    if (c.eax <= 0x27F863D9u) {  // 004E7D4B jnbe 0x004E7F12
                        if (c.eax != 0x27F863D9u) {  // 004E7D51 jz 0x004E7F05
                            if (c.eax <= 0xC0AB7A8u) {  // 004E7D5C jnbe 0x004E7E5B
                                if (c.eax != 0xC0AB7A8u) {  // 004E7D62 jz 0x004E7E4E
                                    if (c.eax <= 0x4FA9306u) {  // 004E7D6D jnbe 0x004E7DF4
                                        if (c.eax != 0x4FA9306u) {  // 004E7D73 jz 0x004E7DD3
                                            if (c.eax != 0x24380Au) {  // 004E7D7A jz 0x004E7DC1
                                                if (c.eax != 0x14D3772u) {  // 004E7D81 jz 0x004E7DA0
                                                    if (c.eax != 0x3305D88u) goto loc_004E89BD;  // 004E7D88 jnz 0x004E89BD
                                                    c.eax = c.esp + 0xCu;  // 004E7D8E lea eax, [esp+0x0C]
                                                    Push(c, c.eax);  // 004E7D92 push eax
                                                    Push(c, c.ecx);  // 004E7D93 push ecx
                                                    c.eax = c.esp;  // 004E7D94 mov eax, esp
                                                    Push(c, 0x1288E0u);  // 004E7D96 push 0x1288E0
                                                    goto loc_004E8996;  // 004E7D9B jmp 0x004E8996
                                                }
                                                c.edx = R32(c.esp + 0x8u);  // 004E7DA0 mov edx, [esp+0x08]
                                                Push(c, c.ecx);  // 004E7DA4 push ecx
                                                c.eax = c.esp;  // 004E7DA5 mov eax, esp
                                                Push(c, 0x4E75A0u);  // 004E7DA7 push 0x4E75A0
                                                Push(c, 0x0u);  // 004E7DAC push 0x00
                                                Push(c, 0x0u);  // 004E7DAE push 0x00
                                                Push(c, 0x0u);  // 004E7DB0 push 0x00
                                                Push(c, 0x0u);  // 004E7DB2 push 0x00
                                                W32(c.eax, c.edx);  // 004E7DB4 mov [eax], edx
                                                CallAt(c, 0x0011A910, 0x004E7DBB);  // 004E7DB6 call 0x0011A910
                                                c.esp = c.esp + 0x18u;  // 004E7DBB add esp, 0x18
                                                SetLow8(c.eax, 0x1u);  // 004E7DBE mov al, 0x01
                                                return Ret(c);  // 004E7DC0 ret
                                            }
                                            c.eax = c.esp + 0xCu;  // 004E7DC1 lea eax, [esp+0x0C]
                                            Push(c, c.eax);  // 004E7DC5 push eax
                                            Push(c, c.ecx);  // 004E7DC6 push ecx
                                            c.eax = c.esp;  // 004E7DC7 mov eax, esp
                                            Push(c, 0x19B6B0u);  // 004E7DC9 push 0x19B6B0
                                            goto loc_004E8996;  // 004E7DCE jmp 0x004E8996
                                        }
                                        c.edx = R32(c.esp + 0x8u);  // 004E7DD3 mov edx, [esp+0x08]
                                        Push(c, c.ecx);  // 004E7DD7 push ecx
                                        c.eax = c.esp;  // 004E7DD8 mov eax, esp
                                        Push(c, 0x4BB220u);  // 004E7DDA push 0x4BB220
                                        Push(c, 0x0u);  // 004E7DDF push 0x00
                                        Push(c, 0x0u);  // 004E7DE1 push 0x00
                                        Push(c, 0x0u);  // 004E7DE3 push 0x00
                                        Push(c, 0x0u);  // 004E7DE5 push 0x00
                                        W32(c.eax, c.edx);  // 004E7DE7 mov [eax], edx
                                        CallAt(c, 0x0011A910, 0x004E7DEE);  // 004E7DE9 call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 004E7DEE add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 004E7DF1 mov al, 0x01
                                        return Ret(c);  // 004E7DF3 ret
                                    }
                                    if (c.eax != 0x515C11Cu) {  // 004E7DF9 jz 0x004E7E2D
                                        if (c.eax != 0xBC95135u) goto loc_004E89BD;  // 004E7E00 jnz 0x004E89BD
                                        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004E7E06 cvttss2si eax, [esp+0x14]
                                        c.ecx = c.esp + 0xCu;  // 004E7E0C lea ecx, [esp+0x0C]
                                        Push(c, c.ecx);  // 004E7E10 push ecx
                                        c.edx = c.esp + 0x8u;  // 004E7E11 lea edx, [esp+0x08]
                                        Push(c, c.edx);  // 004E7E15 push edx
                                        Push(c, c.ecx);  // 004E7E16 push ecx
                                        c.ecx = R32(c.esp + 0x14u);  // 004E7E17 mov ecx, [esp+0x14]
                                        W32(c.esp + 0x10u, c.eax);  // 004E7E1B mov [esp+0x10], eax
                                        c.eax = c.esp;  // 004E7E1F mov eax, esp
                                        W32(c.eax, c.ecx);  // 004E7E21 mov [eax], ecx
                                        Push(c, 0x19B540u);  // 004E7E23 push 0x19B540
                                        goto loc_004E84FC;  // 004E7E28 jmp 0x004E84FC
                                    }
                                    c.edx = R32(c.esp + 0x8u);  // 004E7E2D mov edx, [esp+0x08]
                                    Push(c, c.ecx);  // 004E7E31 push ecx
                                    c.eax = c.esp;  // 004E7E32 mov eax, esp
                                    Push(c, 0x14F560u);  // 004E7E34 push 0x14F560
                                    Push(c, 0x0u);  // 004E7E39 push 0x00
                                    Push(c, 0x0u);  // 004E7E3B push 0x00
                                    Push(c, 0x0u);  // 004E7E3D push 0x00
                                    Push(c, 0x0u);  // 004E7E3F push 0x00
                                    W32(c.eax, c.edx);  // 004E7E41 mov [eax], edx
                                    CallAt(c, 0x0011A910, 0x004E7E48);  // 004E7E43 call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 004E7E48 add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 004E7E4B mov al, 0x01
                                    return Ret(c);  // 004E7E4D ret
                                }
                                Push(c, c.ecx);  // 004E7E4E push ecx
                                c.eax = c.esp;  // 004E7E4F mov eax, esp
                                Push(c, 0x4C0310u);  // 004E7E51 push 0x4C0310
                                goto loc_004E89E9;  // 004E7E56 jmp 0x004E89E9
                            }
                            if (c.eax <= 0x113A5AC0u) {  // 004E7E60 jnbe 0x004E7EC5
                                if (c.eax != 0x113A5AC0u) {  // 004E7E62 jz 0x004E7EA4
                                    if (c.eax != 0xCE82411u) {  // 004E7E69 jz 0x004E7E97
                                        if (c.eax != 0x11334AC0u) goto loc_004E89BD;  // 004E7E70 jnz 0x004E89BD
                                        c.edx = R32(c.esp + 0x8u);  // 004E7E76 mov edx, [esp+0x08]
                                        Push(c, c.ecx);  // 004E7E7A push ecx
                                        c.eax = c.esp;  // 004E7E7B mov eax, esp
                                        Push(c, 0x4C26D0u);  // 004E7E7D push 0x4C26D0
                                        Push(c, 0x0u);  // 004E7E82 push 0x00
                                        Push(c, 0x0u);  // 004E7E84 push 0x00
                                        Push(c, 0x0u);  // 004E7E86 push 0x00
                                        Push(c, 0x0u);  // 004E7E88 push 0x00
                                        W32(c.eax, c.edx);  // 004E7E8A mov [eax], edx
                                        CallAt(c, 0x0011A910, 0x004E7E91);  // 004E7E8C call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 004E7E91 add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 004E7E94 mov al, 0x01
                                        return Ret(c);  // 004E7E96 ret
                                    }
                                    Push(c, c.ecx);  // 004E7E97 push ecx
                                    c.eax = c.esp;  // 004E7E98 mov eax, esp
                                    Push(c, 0x4B51A0u);  // 004E7E9A push 0x4B51A0
                                    goto loc_004E89E9;  // 004E7E9F jmp 0x004E89E9
                                }
                                c.edx = R32(c.esp + 0x8u);  // 004E7EA4 mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 004E7EA8 push ecx
                                c.eax = c.esp;  // 004E7EA9 mov eax, esp
                                Push(c, 0x4C25C0u);  // 004E7EAB push 0x4C25C0
                                Push(c, 0x0u);  // 004E7EB0 push 0x00
                                Push(c, 0x0u);  // 004E7EB2 push 0x00
                                Push(c, 0x0u);  // 004E7EB4 push 0x00
                                Push(c, 0x0u);  // 004E7EB6 push 0x00
                                W32(c.eax, c.edx);  // 004E7EB8 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x004E7EBF);  // 004E7EBA call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 004E7EBF add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 004E7EC2 mov al, 0x01
                                return Ret(c);  // 004E7EC4 ret
                            }
                            if (c.eax != 0x12A5B139u) {  // 004E7ECA jz 0x004E7EE4
                                if (c.eax != 0x1DCF5A9Bu) goto loc_004E89BD;  // 004E7ED1 jnz 0x004E89BD
                                Push(c, c.ecx);  // 004E7ED7 push ecx
                                c.eax = c.esp;  // 004E7ED8 mov eax, esp
                                Push(c, 0x4B6300u);  // 004E7EDA push 0x4B6300
                                goto loc_004E89E9;  // 004E7EDF jmp 0x004E89E9
                            }
                            c.edx = R32(c.esp + 0x8u);  // 004E7EE4 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 004E7EE8 push ecx
                            c.eax = c.esp;  // 004E7EE9 mov eax, esp
                            Push(c, 0x4BB1B0u);  // 004E7EEB push 0x4BB1B0
                            Push(c, 0x0u);  // 004E7EF0 push 0x00
                            Push(c, 0x0u);  // 004E7EF2 push 0x00
                            Push(c, 0x0u);  // 004E7EF4 push 0x00
                            Push(c, 0x0u);  // 004E7EF6 push 0x00
                            W32(c.eax, c.edx);  // 004E7EF8 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x004E7EFF);  // 004E7EFA call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 004E7EFF add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 004E7F02 mov al, 0x01
                            return Ret(c);  // 004E7F04 ret
                        }
                        Push(c, c.ecx);  // 004E7F05 push ecx
                        c.eax = c.esp;  // 004E7F06 mov eax, esp
                        Push(c, 0x4D4850u);  // 004E7F08 push 0x4D4850
                        goto loc_004E89E9;  // 004E7F0D jmp 0x004E89E9
                    }
                    if (c.eax <= 0x38FFB3DFu) {  // 004E7F17 jnbe 0x004E7FF8
                        if (c.eax != 0x38FFB3DFu) {  // 004E7F1D jz 0x004E7FE6
                            if (c.eax <= 0x31EB39A0u) {  // 004E7F28 jnbe 0x004E7F7E
                                if (c.eax != 0x31EB39A0u) {  // 004E7F2A jz 0x004E7F6C
                                    if (c.eax != 0x296D134Cu) {  // 004E7F31 jz 0x004E7F5F
                                        if (c.eax != 0x29932397u) goto loc_004E89BD;  // 004E7F38 jnz 0x004E89BD
                                        c.edx = R32(c.esp + 0x8u);  // 004E7F3E mov edx, [esp+0x08]
                                        Push(c, c.ecx);  // 004E7F42 push ecx
                                        c.eax = c.esp;  // 004E7F43 mov eax, esp
                                        Push(c, 0x4BCF40u);  // 004E7F45 push 0x4BCF40
                                        Push(c, 0x0u);  // 004E7F4A push 0x00
                                        Push(c, 0x0u);  // 004E7F4C push 0x00
                                        Push(c, 0x0u);  // 004E7F4E push 0x00
                                        Push(c, 0x0u);  // 004E7F50 push 0x00
                                        W32(c.eax, c.edx);  // 004E7F52 mov [eax], edx
                                        CallAt(c, 0x0011A910, 0x004E7F59);  // 004E7F54 call 0x0011A910
                                        c.esp = c.esp + 0x18u;  // 004E7F59 add esp, 0x18
                                        SetLow8(c.eax, 0x1u);  // 004E7F5C mov al, 0x01
                                        return Ret(c);  // 004E7F5E ret
                                    }
                                    Push(c, c.ecx);  // 004E7F5F push ecx
                                    c.eax = c.esp;  // 004E7F60 mov eax, esp
                                    Push(c, 0x4B5F50u);  // 004E7F62 push 0x4B5F50
                                    goto loc_004E89E9;  // 004E7F67 jmp 0x004E89E9
                                }
                                c.edx = c.esp + 0xCu;  // 004E7F6C lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 004E7F70 push edx
                                Push(c, c.ecx);  // 004E7F71 push ecx
                                c.eax = c.esp;  // 004E7F72 mov eax, esp
                                Push(c, 0x4CE2D0u);  // 004E7F74 push 0x4CE2D0
                                goto loc_004E8996;  // 004E7F79 jmp 0x004E8996
                            }
                            if (c.eax != 0x3628E4EBu) {  // 004E7F83 jz 0x004E7FB1
                                if (c.eax != 0x37332270u) goto loc_004E89BD;  // 004E7F8A jnz 0x004E89BD
                                c.edx = R32(c.esp + 0x8u);  // 004E7F90 mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 004E7F94 push ecx
                                c.eax = c.esp;  // 004E7F95 mov eax, esp
                                Push(c, 0x128FF0u);  // 004E7F97 push 0x128FF0
                                Push(c, 0x0u);  // 004E7F9C push 0x00
                                Push(c, 0x0u);  // 004E7F9E push 0x00
                                Push(c, 0x0u);  // 004E7FA0 push 0x00
                                Push(c, 0x0u);  // 004E7FA2 push 0x00
                                W32(c.eax, c.edx);  // 004E7FA4 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x004E7FAB);  // 004E7FA6 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 004E7FAB add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 004E7FAE mov al, 0x01
                                return Ret(c);  // 004E7FB0 ret
                            }
                            c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004E7FB1 cvttss2si eax, [esp+0x14]
                            c.ecx = c.esp + 0x4u;  // 004E7FB7 lea ecx, [esp+0x04]
                            Push(c, c.ecx);  // 004E7FBB push ecx
                            c.edx = c.esp + 0x10u;  // 004E7FBC lea edx, [esp+0x10]
                            Push(c, c.edx);  // 004E7FC0 push edx
                            Push(c, c.ecx);  // 004E7FC1 push ecx
                            c.ecx = R32(c.esp + 0x14u);  // 004E7FC2 mov ecx, [esp+0x14]
                            W32(c.esp + 0x10u, c.eax);  // 004E7FC6 mov [esp+0x10], eax
                            c.eax = c.esp;  // 004E7FCA mov eax, esp
                            Push(c, 0x123C00u);  // 004E7FCC push 0x123C00
                            Push(c, 0x0u);  // 004E7FD1 push 0x00
                            Push(c, 0x0u);  // 004E7FD3 push 0x00
                            Push(c, 0x0u);  // 004E7FD5 push 0x00
                            Push(c, 0x0u);  // 004E7FD7 push 0x00
                            W32(c.eax, c.ecx);  // 004E7FD9 mov [eax], ecx
                            CallAt(c, 0x0045AD90, 0x004E7FE0);  // 004E7FDB call 0x0045AD90
                            c.esp = c.esp + 0x20u;  // 004E7FE0 add esp, 0x20
                            SetLow8(c.eax, 0x1u);  // 004E7FE3 mov al, 0x01
                            return Ret(c);  // 004E7FE5 ret
                        }
                        c.edx = c.esp + 0xCu;  // 004E7FE6 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 004E7FEA push edx
                        Push(c, c.ecx);  // 004E7FEB push ecx
                        c.eax = c.esp;  // 004E7FEC mov eax, esp
                        Push(c, 0x4CD7B0u);  // 004E7FEE push 0x4CD7B0
                        goto loc_004E8996;  // 004E7FF3 jmp 0x004E8996
                    }
                    if (c.eax <= 0x3A523A33u) {  // 004E7FFD jnbe 0x004E8053
                        if (c.eax != 0x3A523A33u) {  // 004E7FFF jz 0x004E8041
                            if (c.eax != 0x39469AD8u) {  // 004E8006 jz 0x004E8034
                                if (c.eax != 0x39AD5484u) goto loc_004E89BD;  // 004E800D jnz 0x004E89BD
                                c.edx = R32(c.esp + 0x8u);  // 004E8013 mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 004E8017 push ecx
                                c.eax = c.esp;  // 004E8018 mov eax, esp
                                Push(c, 0x4B8DD0u);  // 004E801A push 0x4B8DD0
                                Push(c, 0x0u);  // 004E801F push 0x00
                                Push(c, 0x0u);  // 004E8021 push 0x00
                                Push(c, 0x0u);  // 004E8023 push 0x00
                                Push(c, 0x0u);  // 004E8025 push 0x00
                                W32(c.eax, c.edx);  // 004E8027 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x004E802E);  // 004E8029 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 004E802E add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 004E8031 mov al, 0x01
                                return Ret(c);  // 004E8033 ret
                            }
                            Push(c, c.ecx);  // 004E8034 push ecx
                            c.eax = c.esp;  // 004E8035 mov eax, esp
                            Push(c, 0x4B6410u);  // 004E8037 push 0x4B6410
                            goto loc_004E89E9;  // 004E803C jmp 0x004E89E9
                        }
                        c.edx = c.esp + 0xCu;  // 004E8041 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 004E8045 push edx
                        Push(c, c.ecx);  // 004E8046 push ecx
                        c.eax = c.esp;  // 004E8047 mov eax, esp
                        Push(c, 0x19B440u);  // 004E8049 push 0x19B440
                        goto loc_004E8996;  // 004E804E jmp 0x004E8996
                    }
                    if (c.eax != 0x3CD2EFBCu) {  // 004E8058 jz 0x004E8086
                        if (c.eax != 0x4401F2E6u) goto loc_004E89BD;  // 004E805F jnz 0x004E89BD
                        c.edx = R32(c.esp + 0x8u);  // 004E8065 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E8069 push ecx
                        c.eax = c.esp;  // 004E806A mov eax, esp
                        Push(c, 0x4E64D0u);  // 004E806C push 0x4E64D0
                        Push(c, 0x0u);  // 004E8071 push 0x00
                        Push(c, 0x0u);  // 004E8073 push 0x00
                        Push(c, 0x0u);  // 004E8075 push 0x00
                        Push(c, 0x0u);  // 004E8077 push 0x00
                        W32(c.eax, c.edx);  // 004E8079 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E8080);  // 004E807B call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E8080 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E8083 mov al, 0x01
                        return Ret(c);  // 004E8085 ret
                    }
                    Push(c, c.ecx);  // 004E8086 push ecx
                    c.eax = c.esp;  // 004E8087 mov eax, esp
                    Push(c, 0x4C7DC0u);  // 004E8089 push 0x4C7DC0
                    goto loc_004E89E9;  // 004E808E jmp 0x004E89E9
                }
                c.edx = R32(c.esp + 0x8u);  // 004E8093 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E8097 push ecx
                c.eax = c.esp;  // 004E8098 mov eax, esp
                Push(c, 0x4C0AF0u);  // 004E809A push 0x4C0AF0
                Push(c, 0x0u);  // 004E809F push 0x00
                Push(c, 0x0u);  // 004E80A1 push 0x00
                Push(c, 0x0u);  // 004E80A3 push 0x00
                Push(c, 0x0u);  // 004E80A5 push 0x00
                W32(c.eax, c.edx);  // 004E80A7 mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E80AE);  // 004E80A9 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E80AE add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E80B1 mov al, 0x01
                return Ret(c);  // 004E80B3 ret
            }
            if (c.eax <= 0x7591018Au) {  // 004E80B9 jnbe 0x004E8244
                if (c.eax != 0x7591018Au) {  // 004E80BF jz 0x004E8223
                    if (c.eax <= 0x696D134Cu) {  // 004E80CA jnbe 0x004E818D
                        if (c.eax != 0x696D134Cu) {  // 004E80D0 jz 0x004E816C
                            if (c.eax <= 0x56C40B28u) {  // 004E80DB jnbe 0x004E812C
                                if (c.eax != 0x56C40B28u) {  // 004E80DD jz 0x004E811F
                                    if (c.eax != 0x4D100B0Fu) {  // 004E80E4 jz 0x004E80FE
                                        if (c.eax != 0x526D4537u) goto loc_004E89BD;  // 004E80EB jnz 0x004E89BD
                                        Push(c, c.ecx);  // 004E80F1 push ecx
                                        c.eax = c.esp;  // 004E80F2 mov eax, esp
                                        Push(c, 0x18C190u);  // 004E80F4 push 0x18C190
                                        goto loc_004E89E9;  // 004E80F9 jmp 0x004E89E9
                                    }
                                    c.edx = R32(c.esp + 0x8u);  // 004E80FE mov edx, [esp+0x08]
                                    Push(c, c.ecx);  // 004E8102 push ecx
                                    c.eax = c.esp;  // 004E8103 mov eax, esp
                                    Push(c, 0x130B50u);  // 004E8105 push 0x130B50
                                    Push(c, 0x0u);  // 004E810A push 0x00
                                    Push(c, 0x0u);  // 004E810C push 0x00
                                    Push(c, 0x0u);  // 004E810E push 0x00
                                    Push(c, 0x0u);  // 004E8110 push 0x00
                                    W32(c.eax, c.edx);  // 004E8112 mov [eax], edx
                                    CallAt(c, 0x0011A910, 0x004E8119);  // 004E8114 call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 004E8119 add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 004E811C mov al, 0x01
                                    return Ret(c);  // 004E811E ret
                                }
                                Push(c, c.ecx);  // 004E811F push ecx
                                c.eax = c.esp;  // 004E8120 mov eax, esp
                                Push(c, 0x4BB140u);  // 004E8122 push 0x4BB140
                                goto loc_004E89E9;  // 004E8127 jmp 0x004E89E9
                            }
                            if (c.eax != 0x58952D88u) {  // 004E8131 jz 0x004E815F
                                if (c.eax != 0x683C8DBEu) goto loc_004E89BD;  // 004E8138 jnz 0x004E89BD
                                c.edx = R32(c.esp + 0x8u);  // 004E813E mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 004E8142 push ecx
                                c.eax = c.esp;  // 004E8143 mov eax, esp
                                Push(c, 0x4BD140u);  // 004E8145 push 0x4BD140
                                Push(c, 0x0u);  // 004E814A push 0x00
                                Push(c, 0x0u);  // 004E814C push 0x00
                                Push(c, 0x0u);  // 004E814E push 0x00
                                Push(c, 0x0u);  // 004E8150 push 0x00
                                W32(c.eax, c.edx);  // 004E8152 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x004E8159);  // 004E8154 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 004E8159 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 004E815C mov al, 0x01
                                return Ret(c);  // 004E815E ret
                            }
                            Push(c, c.ecx);  // 004E815F push ecx
                            c.eax = c.esp;  // 004E8160 mov eax, esp
                            Push(c, 0x4BF510u);  // 004E8162 push 0x4BF510
                            goto loc_004E89E9;  // 004E8167 jmp 0x004E89E9
                        }
                        c.edx = R32(c.esp + 0x8u);  // 004E816C mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E8170 push ecx
                        c.eax = c.esp;  // 004E8171 mov eax, esp
                        Push(c, 0x4B5F10u);  // 004E8173 push 0x4B5F10
                        Push(c, 0x0u);  // 004E8178 push 0x00
                        Push(c, 0x0u);  // 004E817A push 0x00
                        Push(c, 0x0u);  // 004E817C push 0x00
                        Push(c, 0x0u);  // 004E817E push 0x00
                        W32(c.eax, c.edx);  // 004E8180 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E8187);  // 004E8182 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E8187 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E818A mov al, 0x01
                        return Ret(c);  // 004E818C ret
                    }
                    if (c.eax <= 0x7406EC4Au) {  // 004E8192 jnbe 0x004E81E3
                        if (c.eax != 0x7406EC4Au) {  // 004E8194 jz 0x004E81D6
                            if (c.eax != 0x6E3830C1u) {  // 004E819B jz 0x004E81B5
                                if (c.eax != 0x72B761C2u) goto loc_004E89BD;  // 004E81A2 jnz 0x004E89BD
                                Push(c, c.ecx);  // 004E81A8 push ecx
                                c.eax = c.esp;  // 004E81A9 mov eax, esp
                                Push(c, 0x4BC7A0u);  // 004E81AB push 0x4BC7A0
                                goto loc_004E89E9;  // 004E81B0 jmp 0x004E89E9
                            }
                            c.edx = R32(c.esp + 0x8u);  // 004E81B5 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 004E81B9 push ecx
                            c.eax = c.esp;  // 004E81BA mov eax, esp
                            Push(c, 0x154990u);  // 004E81BC push 0x154990
                            Push(c, 0x0u);  // 004E81C1 push 0x00
                            Push(c, 0x0u);  // 004E81C3 push 0x00
                            Push(c, 0x0u);  // 004E81C5 push 0x00
                            Push(c, 0x0u);  // 004E81C7 push 0x00
                            W32(c.eax, c.edx);  // 004E81C9 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x004E81D0);  // 004E81CB call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 004E81D0 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 004E81D3 mov al, 0x01
                            return Ret(c);  // 004E81D5 ret
                        }
                        Push(c, c.ecx);  // 004E81D6 push ecx
                        c.eax = c.esp;  // 004E81D7 mov eax, esp
                        Push(c, 0x4C1480u);  // 004E81D9 push 0x4C1480
                        goto loc_004E89E9;  // 004E81DE jmp 0x004E89E9
                    }
                    if (c.eax != 0x7511018Au) {  // 004E81E8 jz 0x004E8216
                        if (c.eax != 0x754CBEDBu) goto loc_004E89BD;  // 004E81EF jnz 0x004E89BD
                        c.edx = R32(c.esp + 0x8u);  // 004E81F5 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E81F9 push ecx
                        c.eax = c.esp;  // 004E81FA mov eax, esp
                        Push(c, 0x4BD1C0u);  // 004E81FC push 0x4BD1C0
                        Push(c, 0x0u);  // 004E8201 push 0x00
                        Push(c, 0x0u);  // 004E8203 push 0x00
                        Push(c, 0x0u);  // 004E8205 push 0x00
                        Push(c, 0x0u);  // 004E8207 push 0x00
                        W32(c.eax, c.edx);  // 004E8209 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E8210);  // 004E820B call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E8210 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E8213 mov al, 0x01
                        return Ret(c);  // 004E8215 ret
                    }
                    Push(c, c.ecx);  // 004E8216 push ecx
                    c.eax = c.esp;  // 004E8217 mov eax, esp
                    Push(c, 0x4B4FB0u);  // 004E8219 push 0x4B4FB0
                    goto loc_004E89E9;  // 004E821E jmp 0x004E89E9
                }
                c.edx = R32(c.esp + 0x8u);  // 004E8223 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E8227 push ecx
                c.eax = c.esp;  // 004E8228 mov eax, esp
                Push(c, 0x4B4FF0u);  // 004E822A push 0x4B4FF0
                Push(c, 0x0u);  // 004E822F push 0x00
                Push(c, 0x0u);  // 004E8231 push 0x00
                Push(c, 0x0u);  // 004E8233 push 0x00
                Push(c, 0x0u);  // 004E8235 push 0x00
                W32(c.eax, c.edx);  // 004E8237 mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E823E);  // 004E8239 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E823E add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8241 mov al, 0x01
                return Ret(c);  // 004E8243 ret
            }
            if (c.eax <= 0x7EAB7FB7u) {  // 004E8249 jnbe 0x004E8311
                if (c.eax != 0x7EAB7FB7u) {  // 004E824F jz 0x004E82F0
                    if (c.eax <= 0x797C9804u) {  // 004E825A jnbe 0x004E82B0
                        if (c.eax != 0x797C9804u) {  // 004E825C jz 0x004E82A3
                            if (c.eax != 0x75B21E35u) {  // 004E8263 jz 0x004E8282
                                if (c.eax != 0x7803136Cu) goto loc_004E89BD;  // 004E826A jnz 0x004E89BD
                                c.eax = c.esp + 0xCu;  // 004E8270 lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 004E8274 push eax
                                Push(c, c.ecx);  // 004E8275 push ecx
                                c.eax = c.esp;  // 004E8276 mov eax, esp
                                Push(c, 0x19B760u);  // 004E8278 push 0x19B760
                                goto loc_004E8996;  // 004E827D jmp 0x004E8996
                            }
                            c.edx = R32(c.esp + 0x8u);  // 004E8282 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 004E8286 push ecx
                            c.eax = c.esp;  // 004E8287 mov eax, esp
                            Push(c, 0x137D60u);  // 004E8289 push 0x137D60
                            Push(c, 0x0u);  // 004E828E push 0x00
                            Push(c, 0x0u);  // 004E8290 push 0x00
                            Push(c, 0x0u);  // 004E8292 push 0x00
                            Push(c, 0x0u);  // 004E8294 push 0x00
                            W32(c.eax, c.edx);  // 004E8296 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x004E829D);  // 004E8298 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 004E829D add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 004E82A0 mov al, 0x01
                            return Ret(c);  // 004E82A2 ret
                        }
                        Push(c, c.ecx);  // 004E82A3 push ecx
                        c.eax = c.esp;  // 004E82A4 mov eax, esp
                        Push(c, 0x4C3970u);  // 004E82A6 push 0x4C3970
                        goto loc_004E89E9;  // 004E82AB jmp 0x004E89E9
                    }
                    if (c.eax != 0x7BDB8BFDu) {  // 004E82B5 jz 0x004E82E3
                        if (c.eax != 0x7D9149B1u) goto loc_004E89BD;  // 004E82BC jnz 0x004E89BD
                        c.edx = R32(c.esp + 0x8u);  // 004E82C2 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E82C6 push ecx
                        c.eax = c.esp;  // 004E82C7 mov eax, esp
                        Push(c, 0x4B50D0u);  // 004E82C9 push 0x4B50D0
                        Push(c, 0x0u);  // 004E82CE push 0x00
                        Push(c, 0x0u);  // 004E82D0 push 0x00
                        Push(c, 0x0u);  // 004E82D2 push 0x00
                        Push(c, 0x0u);  // 004E82D4 push 0x00
                        W32(c.eax, c.edx);  // 004E82D6 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E82DD);  // 004E82D8 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E82DD add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E82E0 mov al, 0x01
                        return Ret(c);  // 004E82E2 ret
                    }
                    Push(c, c.ecx);  // 004E82E3 push ecx
                    c.eax = c.esp;  // 004E82E4 mov eax, esp
                    Push(c, 0x138BA0u);  // 004E82E6 push 0x138BA0
                    goto loc_004E89E9;  // 004E82EB jmp 0x004E89E9
                }
                c.edx = R32(c.esp + 0x8u);  // 004E82F0 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E82F4 push ecx
                c.eax = c.esp;  // 004E82F5 mov eax, esp
                Push(c, 0x4BD0C0u);  // 004E82F7 push 0x4BD0C0
                Push(c, 0x0u);  // 004E82FC push 0x00
                Push(c, 0x0u);  // 004E82FE push 0x00
                Push(c, 0x0u);  // 004E8300 push 0x00
                Push(c, 0x0u);  // 004E8302 push 0x00
                W32(c.eax, c.edx);  // 004E8304 mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E830B);  // 004E8306 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E830B add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E830E mov al, 0x01
                return Ret(c);  // 004E8310 ret
            }
            if (c.eax <= 0x827F8FB6u) {  // 004E8316 jnbe 0x004E8367
                if (c.eax != 0x827F8FB6u) {  // 004E8318 jz 0x004E835A
                    if (c.eax != 0x827F8FB4u) {  // 004E831F jz 0x004E8339
                        if (c.eax != 0x827F8FB5u) goto loc_004E89BD;  // 004E8326 jnz 0x004E89BD
                        Push(c, c.ecx);  // 004E832C push ecx
                        c.eax = c.esp;  // 004E832D mov eax, esp
                        Push(c, 0x4B60E0u);  // 004E832F push 0x4B60E0
                        goto loc_004E89E9;  // 004E8334 jmp 0x004E89E9
                    }
                    c.edx = R32(c.esp + 0x8u);  // 004E8339 mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 004E833D push ecx
                    c.eax = c.esp;  // 004E833E mov eax, esp
                    Push(c, 0x4B61F0u);  // 004E8340 push 0x4B61F0
                    Push(c, 0x0u);  // 004E8345 push 0x00
                    Push(c, 0x0u);  // 004E8347 push 0x00
                    Push(c, 0x0u);  // 004E8349 push 0x00
                    Push(c, 0x0u);  // 004E834B push 0x00
                    W32(c.eax, c.edx);  // 004E834D mov [eax], edx
                    CallAt(c, 0x0011A910, 0x004E8354);  // 004E834F call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004E8354 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004E8357 mov al, 0x01
                    return Ret(c);  // 004E8359 ret
                }
                Push(c, c.ecx);  // 004E835A push ecx
                c.eax = c.esp;  // 004E835B mov eax, esp
                Push(c, 0x4B5FD0u);  // 004E835D push 0x4B5FD0
                goto loc_004E89E9;  // 004E8362 jmp 0x004E89E9
            }
            if (c.eax != 0x82A4A831u) {  // 004E836C jz 0x004E839A
                if (c.eax != 0x8313DA6Du) goto loc_004E89BD;  // 004E8373 jnz 0x004E89BD
                c.edx = R32(c.esp + 0x8u);  // 004E8379 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E837D push ecx
                c.eax = c.esp;  // 004E837E mov eax, esp
                Push(c, 0x4B8670u);  // 004E8380 push 0x4B8670
                Push(c, 0x0u);  // 004E8385 push 0x00
                Push(c, 0x0u);  // 004E8387 push 0x00
                Push(c, 0x0u);  // 004E8389 push 0x00
                Push(c, 0x0u);  // 004E838B push 0x00
                W32(c.eax, c.edx);  // 004E838D mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E8394);  // 004E838F call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E8394 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8397 mov al, 0x01
                return Ret(c);  // 004E8399 ret
            }
            Push(c, c.ecx);  // 004E839A push ecx
            c.eax = c.esp;  // 004E839B mov eax, esp
            Push(c, 0x1BE170u);  // 004E839D push 0x1BE170
            goto loc_004E89E9;  // 004E83A2 jmp 0x004E89E9
        }
        c.edx = R32(c.esp + 0x8u);  // 004E83A7 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 004E83AB push ecx
        c.eax = c.esp;  // 004E83AC mov eax, esp
        Push(c, 0x4CEC40u);  // 004E83AE push 0x4CEC40
        Push(c, 0x0u);  // 004E83B3 push 0x00
        Push(c, 0x0u);  // 004E83B5 push 0x00
        Push(c, 0x0u);  // 004E83B7 push 0x00
        Push(c, 0x0u);  // 004E83B9 push 0x00
        W32(c.eax, c.edx);  // 004E83BB mov [eax], edx
        CallAt(c, 0x0011A910, 0x004E83C2);  // 004E83BD call 0x0011A910
        c.esp = c.esp + 0x18u;  // 004E83C2 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 004E83C5 mov al, 0x01
        return Ret(c);  // 004E83C7 ret
    }
    if (c.eax > 0xC0890830u) goto loc_004E86ED;  // 004E83CD jnbe 0x004E86ED
    if (c.eax == 0xC0890830u) goto loc_004E86CC;  // 004E83D3 jz 0x004E86CC
    if (c.eax > 0xA0D13C40u) goto loc_004E8582;  // 004E83DE jnbe 0x004E8582
    if (c.eax == 0xA0D13C40u) goto loc_004E8561;  // 004E83E4 jz 0x004E8561
    if (c.eax <= 0x95E7E5B8u) {  // 004E83EF jnbe 0x004E84B2
        if (c.eax != 0x95E7E5B8u) {  // 004E83F5 jz 0x004E8491
            if (c.eax <= 0x9503ADAFu) {  // 004E8400 jnbe 0x004E8451
                if (c.eax != 0x9503ADAFu) {  // 004E8402 jz 0x004E8444
                    if (c.eax != 0x877A5E58u) {  // 004E8409 jz 0x004E8423
                        if (c.eax != 0x8F9142FCu) goto loc_004E89BD;  // 004E8410 jnz 0x004E89BD
                        Push(c, c.ecx);  // 004E8416 push ecx
                        c.eax = c.esp;  // 004E8417 mov eax, esp
                        Push(c, 0x4B5030u);  // 004E8419 push 0x4B5030
                        goto loc_004E89E9;  // 004E841E jmp 0x004E89E9
                    }
                    c.edx = R32(c.esp + 0x8u);  // 004E8423 mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 004E8427 push ecx
                    c.eax = c.esp;  // 004E8428 mov eax, esp
                    Push(c, 0x4B69E0u);  // 004E842A push 0x4B69E0
                    Push(c, 0x0u);  // 004E842F push 0x00
                    Push(c, 0x0u);  // 004E8431 push 0x00
                    Push(c, 0x0u);  // 004E8433 push 0x00
                    Push(c, 0x0u);  // 004E8435 push 0x00
                    W32(c.eax, c.edx);  // 004E8437 mov [eax], edx
                    CallAt(c, 0x0011A910, 0x004E843E);  // 004E8439 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004E843E add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004E8441 mov al, 0x01
                    return Ret(c);  // 004E8443 ret
                }
                Push(c, c.ecx);  // 004E8444 push ecx
                c.eax = c.esp;  // 004E8445 mov eax, esp
                Push(c, 0x4CE390u);  // 004E8447 push 0x4CE390
                goto loc_004E89E9;  // 004E844C jmp 0x004E89E9
            }
            if (c.eax != 0x9503CDAFu) {  // 004E8456 jz 0x004E8484
                if (c.eax != 0x9537FF97u) goto loc_004E89BD;  // 004E845D jnz 0x004E89BD
                c.edx = R32(c.esp + 0x8u);  // 004E8463 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E8467 push ecx
                c.eax = c.esp;  // 004E8468 mov eax, esp
                Push(c, 0x120E40u);  // 004E846A push 0x120E40
                Push(c, 0x0u);  // 004E846F push 0x00
                Push(c, 0x0u);  // 004E8471 push 0x00
                Push(c, 0x0u);  // 004E8473 push 0x00
                Push(c, 0x0u);  // 004E8475 push 0x00
                W32(c.eax, c.edx);  // 004E8477 mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E847E);  // 004E8479 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E847E add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8481 mov al, 0x01
                return Ret(c);  // 004E8483 ret
            }
            Push(c, c.ecx);  // 004E8484 push ecx
            c.eax = c.esp;  // 004E8485 mov eax, esp
            Push(c, 0x4CE440u);  // 004E8487 push 0x4CE440
            goto loc_004E89E9;  // 004E848C jmp 0x004E89E9
        }
        c.edx = R32(c.esp + 0x8u);  // 004E8491 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 004E8495 push ecx
        c.eax = c.esp;  // 004E8496 mov eax, esp
        Push(c, 0x4BC600u);  // 004E8498 push 0x4BC600
        Push(c, 0x0u);  // 004E849D push 0x00
        Push(c, 0x0u);  // 004E849F push 0x00
        Push(c, 0x0u);  // 004E84A1 push 0x00
        Push(c, 0x0u);  // 004E84A3 push 0x00
        W32(c.eax, c.edx);  // 004E84A5 mov [eax], edx
        CallAt(c, 0x0011A910, 0x004E84AC);  // 004E84A7 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 004E84AC add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 004E84AF mov al, 0x01
        return Ret(c);  // 004E84B1 ret
    }
    if (c.eax > 0x9D0649E1u) goto loc_004E851C;  // 004E84B7 jnbe 0x004E851C
    if (c.eax == 0x9D0649E1u) goto loc_004E850F;  // 004E84B9 jz 0x004E850F
    if (c.eax != 0x9AF90F54u) {  // 004E84C0 jz 0x004E84DA
        if (c.eax != 0x9AFF4045u) goto loc_004E89BD;  // 004E84C7 jnz 0x004E89BD
        Push(c, c.ecx);  // 004E84CD push ecx
        c.eax = c.esp;  // 004E84CE mov eax, esp
        Push(c, 0x4C3220u);  // 004E84D0 push 0x4C3220
        goto loc_004E89E9;  // 004E84D5 jmp 0x004E89E9
    }
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004E84DA cvttss2si edx, [esp+0x14]
    c.eax = c.esp + 0xCu;  // 004E84E0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004E84E4 push eax
    c.ecx = c.esp + 0x8u;  // 004E84E5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004E84E9 push ecx
    Push(c, c.ecx);  // 004E84EA push ecx
    W32(c.esp + 0x10u, c.edx);  // 004E84EB mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x14u);  // 004E84EF mov edx, [esp+0x14]
    c.eax = c.esp;  // 004E84F3 mov eax, esp
    W32(c.eax, c.edx);  // 004E84F5 mov [eax], edx
    Push(c, 0x19B390u);  // 004E84F7 push 0x19B390
loc_004E84FC:
    Push(c, 0x0u);  // 004E84FC push 0x00
    Push(c, 0x0u);  // 004E84FE push 0x00
    Push(c, 0x0u);  // 004E8500 push 0x00
    Push(c, 0x0u);  // 004E8502 push 0x00
    CallAt(c, 0x0045BBB0, 0x004E8509);  // 004E8504 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 004E8509 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 004E850C mov al, 0x01
    return Ret(c);  // 004E850E ret
loc_004E850F:
    Push(c, c.ecx);  // 004E850F push ecx
    c.eax = c.esp;  // 004E8510 mov eax, esp
    Push(c, 0x4BD3C0u);  // 004E8512 push 0x4BD3C0
    goto loc_004E89E9;  // 004E8517 jmp 0x004E89E9
loc_004E851C:
    if (c.eax != 0x9ECEB50Du) {  // 004E8521 jz 0x004E854F
        if (c.eax != 0x9EECE3FEu) goto loc_004E89BD;  // 004E8528 jnz 0x004E89BD
        c.edx = R32(c.esp + 0x8u);  // 004E852E mov edx, [esp+0x08]
        Push(c, c.ecx);  // 004E8532 push ecx
        c.eax = c.esp;  // 004E8533 mov eax, esp
        Push(c, 0x14F000u);  // 004E8535 push 0x14F000
        Push(c, 0x0u);  // 004E853A push 0x00
        Push(c, 0x0u);  // 004E853C push 0x00
        Push(c, 0x0u);  // 004E853E push 0x00
        Push(c, 0x0u);  // 004E8540 push 0x00
        W32(c.eax, c.edx);  // 004E8542 mov [eax], edx
        CallAt(c, 0x0011A910, 0x004E8549);  // 004E8544 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 004E8549 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 004E854C mov al, 0x01
        return Ret(c);  // 004E854E ret
    }
    c.eax = c.esp + 0xCu;  // 004E854F lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004E8553 push eax
    Push(c, c.ecx);  // 004E8554 push ecx
    c.eax = c.esp;  // 004E8555 mov eax, esp
    Push(c, 0x4BC2A0u);  // 004E8557 push 0x4BC2A0
    goto loc_004E8996;  // 004E855C jmp 0x004E8996
loc_004E8561:
    c.edx = R32(c.esp + 0x8u);  // 004E8561 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 004E8565 push ecx
    c.eax = c.esp;  // 004E8566 mov eax, esp
    Push(c, 0x4BD240u);  // 004E8568 push 0x4BD240
    Push(c, 0x0u);  // 004E856D push 0x00
    Push(c, 0x0u);  // 004E856F push 0x00
    Push(c, 0x0u);  // 004E8571 push 0x00
    Push(c, 0x0u);  // 004E8573 push 0x00
    W32(c.eax, c.edx);  // 004E8575 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004E857C);  // 004E8577 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004E857C add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004E857F mov al, 0x01
    return Ret(c);  // 004E8581 ret
loc_004E8582:
    if (c.eax <= 0xADBE0D94u) {  // 004E8587 jnbe 0x004E863B
        if (c.eax != 0xADBE0D94u) {  // 004E858D jz 0x004E8629
            if (c.eax <= 0xA2474DF8u) {  // 004E8598 jnbe 0x004E85E9
                if (c.eax != 0xA2474DF8u) {  // 004E859A jz 0x004E85DC
                    if (c.eax != 0xA1AA5CF9u) {  // 004E85A1 jz 0x004E85BB
                        if (c.eax != 0xA1AA5CFAu) goto loc_004E89BD;  // 004E85A8 jnz 0x004E89BD
                        Push(c, c.ecx);  // 004E85AE push ecx
                        c.eax = c.esp;  // 004E85AF mov eax, esp
                        Push(c, 0x4B5140u);  // 004E85B1 push 0x4B5140
                        goto loc_004E89E9;  // 004E85B6 jmp 0x004E89E9
                    }
                    c.edx = R32(c.esp + 0x8u);  // 004E85BB mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 004E85BF push ecx
                    c.eax = c.esp;  // 004E85C0 mov eax, esp
                    Push(c, 0x4C23E0u);  // 004E85C2 push 0x4C23E0
                    Push(c, 0x0u);  // 004E85C7 push 0x00
                    Push(c, 0x0u);  // 004E85C9 push 0x00
                    Push(c, 0x0u);  // 004E85CB push 0x00
                    Push(c, 0x0u);  // 004E85CD push 0x00
                    W32(c.eax, c.edx);  // 004E85CF mov [eax], edx
                    CallAt(c, 0x0011A910, 0x004E85D6);  // 004E85D1 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004E85D6 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004E85D9 mov al, 0x01
                    return Ret(c);  // 004E85DB ret
                }
                Push(c, c.ecx);  // 004E85DC push ecx
                c.eax = c.esp;  // 004E85DD mov eax, esp
                Push(c, 0x4D1AE0u);  // 004E85DF push 0x4D1AE0
                goto loc_004E89E9;  // 004E85E4 jmp 0x004E89E9
            }
            if (c.eax != 0xA2474DFBu) {  // 004E85EE jz 0x004E861C
                if (c.eax != 0xAB87E936u) goto loc_004E89BD;  // 004E85F5 jnz 0x004E89BD
                c.edx = R32(c.esp + 0x8u);  // 004E85FB mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E85FF push ecx
                c.eax = c.esp;  // 004E8600 mov eax, esp
                Push(c, 0x4B8880u);  // 004E8602 push 0x4B8880
                Push(c, 0x0u);  // 004E8607 push 0x00
                Push(c, 0x0u);  // 004E8609 push 0x00
                Push(c, 0x0u);  // 004E860B push 0x00
                Push(c, 0x0u);  // 004E860D push 0x00
                W32(c.eax, c.edx);  // 004E860F mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E8616);  // 004E8611 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E8616 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8619 mov al, 0x01
                return Ret(c);  // 004E861B ret
            }
            Push(c, c.ecx);  // 004E861C push ecx
            c.eax = c.esp;  // 004E861D mov eax, esp
            Push(c, 0x4D1C00u);  // 004E861F push 0x4D1C00
            goto loc_004E89E9;  // 004E8624 jmp 0x004E89E9
        }
        c.edx = c.esp + 0xCu;  // 004E8629 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004E862D push edx
        Push(c, c.ecx);  // 004E862E push ecx
        c.eax = c.esp;  // 004E862F mov eax, esp
        Push(c, 0x181CF0u);  // 004E8631 push 0x181CF0
        goto loc_004E8996;  // 004E8636 jmp 0x004E8996
    }
    if (c.eax <= 0xBE1ABEEDu) {  // 004E8640 jnbe 0x004E8696
        if (c.eax != 0xBE1ABEEDu) {  // 004E8642 jz 0x004E8684
            if (c.eax != 0xB7FCE9A4u) {  // 004E8649 jz 0x004E8677
                if (c.eax != 0xBD424965u) goto loc_004E89BD;  // 004E8650 jnz 0x004E89BD
                c.edx = R32(c.esp + 0x8u);  // 004E8656 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E865A push ecx
                c.eax = c.esp;  // 004E865B mov eax, esp
                Push(c, 0x4B8D90u);  // 004E865D push 0x4B8D90
                Push(c, 0x0u);  // 004E8662 push 0x00
                Push(c, 0x0u);  // 004E8664 push 0x00
                Push(c, 0x0u);  // 004E8666 push 0x00
                Push(c, 0x0u);  // 004E8668 push 0x00
                W32(c.eax, c.edx);  // 004E866A mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E8671);  // 004E866C call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E8671 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8674 mov al, 0x01
                return Ret(c);  // 004E8676 ret
            }
            Push(c, c.ecx);  // 004E8677 push ecx
            c.eax = c.esp;  // 004E8678 mov eax, esp
            Push(c, 0x4D1D20u);  // 004E867A push 0x4D1D20
            goto loc_004E89E9;  // 004E867F jmp 0x004E89E9
        }
        c.edx = c.esp + 0xCu;  // 004E8684 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004E8688 push edx
        Push(c, c.ecx);  // 004E8689 push ecx
        c.eax = c.esp;  // 004E868A mov eax, esp
        Push(c, 0x4C05F0u);  // 004E868C push 0x4C05F0
        goto loc_004E8996;  // 004E8691 jmp 0x004E8996
    }
    if (c.eax != 0xBE98DD45u) {  // 004E869B jz 0x004E86BA
        if (c.eax != 0xBFDA4599u) goto loc_004E89BD;  // 004E86A2 jnz 0x004E89BD
        c.edx = c.esp + 0xCu;  // 004E86A8 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004E86AC push edx
        Push(c, c.ecx);  // 004E86AD push ecx
        c.eax = c.esp;  // 004E86AE mov eax, esp
        Push(c, 0x4BE0F0u);  // 004E86B0 push 0x4BE0F0
        goto loc_004E8996;  // 004E86B5 jmp 0x004E8996
    }
    c.edx = c.esp + 0xCu;  // 004E86BA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004E86BE push edx
    Push(c, c.ecx);  // 004E86BF push ecx
    c.eax = c.esp;  // 004E86C0 mov eax, esp
    Push(c, 0x4CDEE0u);  // 004E86C2 push 0x4CDEE0
    goto loc_004E8996;  // 004E86C7 jmp 0x004E8996
loc_004E86CC:
    c.edx = R32(c.esp + 0x8u);  // 004E86CC mov edx, [esp+0x08]
    Push(c, c.ecx);  // 004E86D0 push ecx
    c.eax = c.esp;  // 004E86D1 mov eax, esp
    Push(c, 0x4BCFC0u);  // 004E86D3 push 0x4BCFC0
    Push(c, 0x0u);  // 004E86D8 push 0x00
    Push(c, 0x0u);  // 004E86DA push 0x00
    Push(c, 0x0u);  // 004E86DC push 0x00
    Push(c, 0x0u);  // 004E86DE push 0x00
    W32(c.eax, c.edx);  // 004E86E0 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004E86E7);  // 004E86E2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004E86E7 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004E86EA mov al, 0x01
    return Ret(c);  // 004E86EC ret
loc_004E86ED:
    if (c.eax <= 0xDCF1E45Fu) {  // 004E86F2 jnbe 0x004E887D
        if (c.eax != 0xDCF1E45Fu) {  // 004E86F8 jz 0x004E886B
            if (c.eax <= 0xC65BD5C9u) {  // 004E8703 jnbe 0x004E87CB
                if (c.eax != 0xC65BD5C9u) {  // 004E8709 jz 0x004E87AA
                    if (c.eax <= 0xC265FC7Eu) {  // 004E8714 jnbe 0x004E8765
                        if (c.eax != 0xC265FC7Eu) {  // 004E8716 jz 0x004E8758
                            if (c.eax != 0xC0890833u) {  // 004E871D jz 0x004E8737
                                if (c.eax != 0xC265FC7Du) goto loc_004E89BD;  // 004E8724 jnz 0x004E89BD
                                Push(c, c.ecx);  // 004E872A push ecx
                                c.eax = c.esp;  // 004E872B mov eax, esp
                                Push(c, 0x4BB510u);  // 004E872D push 0x4BB510
                                goto loc_004E89E9;  // 004E8732 jmp 0x004E89E9
                            }
                            c.edx = R32(c.esp + 0x8u);  // 004E8737 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 004E873B push ecx
                            c.eax = c.esp;  // 004E873C mov eax, esp
                            Push(c, 0x4BD040u);  // 004E873E push 0x4BD040
                            Push(c, 0x0u);  // 004E8743 push 0x00
                            Push(c, 0x0u);  // 004E8745 push 0x00
                            Push(c, 0x0u);  // 004E8747 push 0x00
                            Push(c, 0x0u);  // 004E8749 push 0x00
                            W32(c.eax, c.edx);  // 004E874B mov [eax], edx
                            CallAt(c, 0x0011A910, 0x004E8752);  // 004E874D call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 004E8752 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 004E8755 mov al, 0x01
                            return Ret(c);  // 004E8757 ret
                        }
                        Push(c, c.ecx);  // 004E8758 push ecx
                        c.eax = c.esp;  // 004E8759 mov eax, esp
                        Push(c, 0x4BB490u);  // 004E875B push 0x4BB490
                        goto loc_004E89E9;  // 004E8760 jmp 0x004E89E9
                    }
                    if (c.eax != 0xC3A3968Au) {  // 004E876A jz 0x004E8798
                        if (c.eax != 0xC41EC28Cu) goto loc_004E89BD;  // 004E8771 jnz 0x004E89BD
                        c.edx = R32(c.esp + 0x8u);  // 004E8777 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E877B push ecx
                        c.eax = c.esp;  // 004E877C mov eax, esp
                        Push(c, 0x4E6A40u);  // 004E877E push 0x4E6A40
                        Push(c, 0x0u);  // 004E8783 push 0x00
                        Push(c, 0x0u);  // 004E8785 push 0x00
                        Push(c, 0x0u);  // 004E8787 push 0x00
                        Push(c, 0x0u);  // 004E8789 push 0x00
                        W32(c.eax, c.edx);  // 004E878B mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E8792);  // 004E878D call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E8792 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E8795 mov al, 0x01
                        return Ret(c);  // 004E8797 ret
                    }
                    c.eax = c.esp + 0xCu;  // 004E8798 lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 004E879C push eax
                    Push(c, c.ecx);  // 004E879D push ecx
                    c.eax = c.esp;  // 004E879E mov eax, esp
                    Push(c, 0x18C0B0u);  // 004E87A0 push 0x18C0B0
                    goto loc_004E8996;  // 004E87A5 jmp 0x004E8996
                }
                c.edx = R32(c.esp + 0x8u);  // 004E87AA mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E87AE push ecx
                c.eax = c.esp;  // 004E87AF mov eax, esp
                Push(c, 0x4BEB80u);  // 004E87B1 push 0x4BEB80
                Push(c, 0x0u);  // 004E87B6 push 0x00
                Push(c, 0x0u);  // 004E87B8 push 0x00
                Push(c, 0x0u);  // 004E87BA push 0x00
                Push(c, 0x0u);  // 004E87BC push 0x00
                W32(c.eax, c.edx);  // 004E87BE mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E87C5);  // 004E87C0 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E87C5 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E87C8 mov al, 0x01
                return Ret(c);  // 004E87CA ret
            }
            if (c.eax <= 0xD2B62058u) {  // 004E87D0 jnbe 0x004E8826
                if (c.eax != 0xD2B62058u) {  // 004E87D2 jz 0x004E8819
                    if (c.eax != 0xC6B8033Du) {  // 004E87D9 jz 0x004E87F8
                        if (c.eax != 0xCFCDC790u) goto loc_004E89BD;  // 004E87E0 jnz 0x004E89BD
                        c.eax = c.esp + 0xCu;  // 004E87E6 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 004E87EA push eax
                        Push(c, c.ecx);  // 004E87EB push ecx
                        c.eax = c.esp;  // 004E87EC mov eax, esp
                        Push(c, 0x4BB590u);  // 004E87EE push 0x4BB590
                        goto loc_004E8996;  // 004E87F3 jmp 0x004E8996
                    }
                    c.edx = R32(c.esp + 0x8u);  // 004E87F8 mov edx, [esp+0x08]
                    Push(c, c.ecx);  // 004E87FC push ecx
                    c.eax = c.esp;  // 004E87FD mov eax, esp
                    Push(c, 0x4B5420u);  // 004E87FF push 0x4B5420
                    Push(c, 0x0u);  // 004E8804 push 0x00
                    Push(c, 0x0u);  // 004E8806 push 0x00
                    Push(c, 0x0u);  // 004E8808 push 0x00
                    Push(c, 0x0u);  // 004E880A push 0x00
                    W32(c.eax, c.edx);  // 004E880C mov [eax], edx
                    CallAt(c, 0x0011A910, 0x004E8813);  // 004E880E call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004E8813 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004E8816 mov al, 0x01
                    return Ret(c);  // 004E8818 ret
                }
                Push(c, c.ecx);  // 004E8819 push ecx
                c.eax = c.esp;  // 004E881A mov eax, esp
                Push(c, 0x4BAFF0u);  // 004E881C push 0x4BAFF0
                goto loc_004E89E9;  // 004E8821 jmp 0x004E89E9
            }
            if (c.eax != 0xD76F2396u) {  // 004E882B jz 0x004E8859
                if (c.eax != 0xD8BF4967u) goto loc_004E89BD;  // 004E8832 jnz 0x004E89BD
                c.edx = R32(c.esp + 0x8u);  // 004E8838 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E883C push ecx
                c.eax = c.esp;  // 004E883D mov eax, esp
                Push(c, 0x4B5080u);  // 004E883F push 0x4B5080
                Push(c, 0x0u);  // 004E8844 push 0x00
                Push(c, 0x0u);  // 004E8846 push 0x00
                Push(c, 0x0u);  // 004E8848 push 0x00
                Push(c, 0x0u);  // 004E884A push 0x00
                W32(c.eax, c.edx);  // 004E884C mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E8853);  // 004E884E call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E8853 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E8856 mov al, 0x01
                return Ret(c);  // 004E8858 ret
            }
            c.eax = c.esp + 0xCu;  // 004E8859 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 004E885D push eax
            Push(c, c.ecx);  // 004E885E push ecx
            c.eax = c.esp;  // 004E885F mov eax, esp
            Push(c, 0x4B8A80u);  // 004E8861 push 0x4B8A80
            goto loc_004E8996;  // 004E8866 jmp 0x004E8996
        }
        c.edx = c.esp + 0xCu;  // 004E886B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004E886F push edx
        Push(c, c.ecx);  // 004E8870 push ecx
        c.eax = c.esp;  // 004E8871 mov eax, esp
        Push(c, 0x4B8740u);  // 004E8873 push 0x4B8740
        goto loc_004E8996;  // 004E8878 jmp 0x004E8996
    }
    if (c.eax <= 0xF83F637Eu) {  // 004E8882 jnbe 0x004E8947
        if (c.eax != 0xF83F637Eu) {  // 004E8888 jz 0x004E893A
            if (c.eax <= 0xDFFFAA7Bu) {  // 004E8893 jnbe 0x004E88F8
                if (c.eax != 0xDFFFAA7Bu) {  // 004E8895 jz 0x004E88D7
                    if (c.eax != 0xDFFFAA79u) {  // 004E889C jz 0x004E88CA
                        if (c.eax != 0xDFFFAA7Au) goto loc_004E89BD;  // 004E88A3 jnz 0x004E89BD
                        c.edx = R32(c.esp + 0x8u);  // 004E88A9 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 004E88AD push ecx
                        c.eax = c.esp;  // 004E88AE mov eax, esp
                        Push(c, 0x4BB2E0u);  // 004E88B0 push 0x4BB2E0
                        Push(c, 0x0u);  // 004E88B5 push 0x00
                        Push(c, 0x0u);  // 004E88B7 push 0x00
                        Push(c, 0x0u);  // 004E88B9 push 0x00
                        Push(c, 0x0u);  // 004E88BB push 0x00
                        W32(c.eax, c.edx);  // 004E88BD mov [eax], edx
                        CallAt(c, 0x0011A910, 0x004E88C4);  // 004E88BF call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004E88C4 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004E88C7 mov al, 0x01
                        return Ret(c);  // 004E88C9 ret
                    }
                    Push(c, c.ecx);  // 004E88CA push ecx
                    c.eax = c.esp;  // 004E88CB mov eax, esp
                    Push(c, 0x4BB270u);  // 004E88CD push 0x4BB270
                    goto loc_004E89E9;  // 004E88D2 jmp 0x004E89E9
                }
                c.edx = R32(c.esp + 0x8u);  // 004E88D7 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 004E88DB push ecx
                c.eax = c.esp;  // 004E88DC mov eax, esp
                Push(c, 0x4BB410u);  // 004E88DE push 0x4BB410
                Push(c, 0x0u);  // 004E88E3 push 0x00
                Push(c, 0x0u);  // 004E88E5 push 0x00
                Push(c, 0x0u);  // 004E88E7 push 0x00
                Push(c, 0x0u);  // 004E88E9 push 0x00
                W32(c.eax, c.edx);  // 004E88EB mov [eax], edx
                CallAt(c, 0x0011A910, 0x004E88F2);  // 004E88ED call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004E88F2 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004E88F5 mov al, 0x01
                return Ret(c);  // 004E88F7 ret
            }
            if (c.eax != 0xE47B5578u) {  // 004E88FD jz 0x004E8919
                if (c.eax != 0xEB787224u) goto loc_004E89BD;  // 004E8904 jnz 0x004E89BD
                c.eax = c.esp + 0xCu;  // 004E890A lea eax, [esp+0x0C]
                Push(c, c.eax);  // 004E890E push eax
                Push(c, c.ecx);  // 004E890F push ecx
                c.eax = c.esp;  // 004E8910 mov eax, esp
                Push(c, 0x4BE090u);  // 004E8912 push 0x4BE090
                goto loc_004E8996;  // 004E8917 jmp 0x004E8996
            }
            c.edx = R32(c.esp + 0x8u);  // 004E8919 mov edx, [esp+0x08]
            Push(c, c.ecx);  // 004E891D push ecx
            c.eax = c.esp;  // 004E891E mov eax, esp
            Push(c, 0x4BC470u);  // 004E8920 push 0x4BC470
            Push(c, 0x0u);  // 004E8925 push 0x00
            Push(c, 0x0u);  // 004E8927 push 0x00
            Push(c, 0x0u);  // 004E8929 push 0x00
            Push(c, 0x0u);  // 004E892B push 0x00
            W32(c.eax, c.edx);  // 004E892D mov [eax], edx
            CallAt(c, 0x0011A910, 0x004E8934);  // 004E892F call 0x0011A910
            c.esp = c.esp + 0x18u;  // 004E8934 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 004E8937 mov al, 0x01
            return Ret(c);  // 004E8939 ret
        }
        Push(c, c.ecx);  // 004E893A push ecx
        c.eax = c.esp;  // 004E893B mov eax, esp
        Push(c, 0x4B5F90u);  // 004E893D push 0x4B5F90
        goto loc_004E89E9;  // 004E8942 jmp 0x004E89E9
    }
    if (c.eax > 0xFD794300u) goto loc_004E89AF;  // 004E894C jnbe 0x004E89AF
    if (c.eax != 0xFD794300u) {  // 004E894E jz 0x004E8989
        if (c.eax != 0xF94B7FA5u) {  // 004E8955 jz 0x004E897F
            if (c.eax != 0xFC6C3136u) goto loc_004E89BD;  // 004E895C jnz 0x004E89BD
            c.edx = R32(c.esp + 0x8u);  // 004E895E mov edx, [esp+0x08]
            Push(c, c.ecx);  // 004E8962 push ecx
            c.eax = c.esp;  // 004E8963 mov eax, esp
            Push(c, 0x4BE150u);  // 004E8965 push 0x4BE150
            Push(c, 0x0u);  // 004E896A push 0x00
            Push(c, 0x0u);  // 004E896C push 0x00
            Push(c, 0x0u);  // 004E896E push 0x00
            Push(c, 0x0u);  // 004E8970 push 0x00
            W32(c.eax, c.edx);  // 004E8972 mov [eax], edx
            CallAt(c, 0x0011A910, 0x004E8979);  // 004E8974 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 004E8979 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 004E897C mov al, 0x01
            return Ret(c);  // 004E897E ret
        }
        Push(c, c.ecx);  // 004E897F push ecx
        c.eax = c.esp;  // 004E8980 mov eax, esp
        Push(c, 0x4B8960u);  // 004E8982 push 0x4B8960
        goto loc_004E89E9;  // 004E8987 jmp 0x004E89E9
    }
    c.edx = c.esp + 0xCu;  // 004E8989 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004E898D push edx
    Push(c, c.ecx);  // 004E898E push ecx
    c.eax = c.esp;  // 004E898F mov eax, esp
    Push(c, 0x4BC370u);  // 004E8991 push 0x4BC370
loc_004E8996:
    c.ecx = R32(c.esp + 0x14u);  // 004E8996 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 004E899A push 0x00
    Push(c, 0x0u);  // 004E899C push 0x00
    Push(c, 0x0u);  // 004E899E push 0x00
    Push(c, 0x0u);  // 004E89A0 push 0x00
    W32(c.eax, c.ecx);  // 004E89A2 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x004E89A9);  // 004E89A4 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 004E89A9 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 004E89AC mov al, 0x01
    return Ret(c);  // 004E89AE ret
loc_004E89AF:
    if (c.eax == 0xFEB3A855u) goto loc_004E89E1;  // 004E89B4 jz 0x004E89E1
    if (c.eax == 0xFF04651Eu) goto loc_004E89C0;  // 004E89BB jz 0x004E89C0
loc_004E89BD:
    SetLow8(c.eax, 0u);  // 004E89BD xor al, al
    return Ret(c);  // 004E89BF ret
loc_004E89C0:
    c.edx = R32(c.esp + 0x8u);  // 004E89C0 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 004E89C4 push ecx
    c.eax = c.esp;  // 004E89C5 mov eax, esp
    Push(c, 0x122CF0u);  // 004E89C7 push 0x122CF0
    Push(c, 0x0u);  // 004E89CC push 0x00
    Push(c, 0x0u);  // 004E89CE push 0x00
    Push(c, 0x0u);  // 004E89D0 push 0x00
    Push(c, 0x0u);  // 004E89D2 push 0x00
    W32(c.eax, c.edx);  // 004E89D4 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004E89DB);  // 004E89D6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004E89DB add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004E89DE mov al, 0x01
    return Ret(c);  // 004E89E0 ret
loc_004E89E1:
    Push(c, c.ecx);  // 004E89E1 push ecx
    c.eax = c.esp;  // 004E89E2 mov eax, esp
    Push(c, 0x120B00u);  // 004E89E4 push 0x120B00
loc_004E89E9:
    c.ecx = R32(c.esp + 0x10u);  // 004E89E9 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 004E89ED push 0x00
    Push(c, 0x0u);  // 004E89EF push 0x00
    Push(c, 0x0u);  // 004E89F1 push 0x00
    Push(c, 0x0u);  // 004E89F3 push 0x00
    W32(c.eax, c.ecx);  // 004E89F5 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004E89FC);  // 004E89F7 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004E89FC add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004E89FF mov al, 0x01
    return Ret(c);  // 004E8A01 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004BD670) { decomp::BroLvl_tunisia_Event3Event4Spots(ctx); }
DECOMP_FUNC(004D9AB0) { decomp::BroLvl_tunisia_GetFunctionByHash(ctx); }
DECOMP_FUNC(004E0AC0) { decomp::BroLvl_tunisia_BuildHashMaps2_4E0AC0(ctx); }
DECOMP_FUNC(004E7D20) { decomp::LevelScript_tunisia_CallFunctionByHash(ctx); }
