// script / EILEDORF mission section, agent 1 round 77: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_eiledorf_SetupAmbience_RunOn_73DB70 (0073DB70): the texts script_origin, BG_Eilen_ext_1, fog_lxn_15c15c5c_g_mist, rain_heavy_lc; calls ScriptString_SetText, ScriptString_FromText, ScriptString_Release, BroScr_PlayLevelMusic; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_eiledorf_SetupAmbience_RunOn_73DB70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073DB70 push 0xFFFFFFFF
    Push(c, 0x3654E6u);  // 0073DB72 push 0x3654E6
    c.eax = R32(c.fs_base);  // 0073DB77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073DB7D push eax
    W32(c.fs_base, c.esp);  // 0073DB7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0073DB85 sub esp, 0x20
    c.eax = R32(0x922030u);  // 0073DB88 mov eax, [0x00922030]
    W8(c.eax + 0x99Au, uint8_t(0x0u));  // 0073DB8D mov byte ptr [eax+0x99A], 0x00
    c.ecx = R32(0x922030u);  // 0073DB94 mov ecx, [0x00922030]
    Push(c, 0x82DFEBu);  // 0073DB9A push 0x82DFEB
    c.ecx = c.ecx + 0x95Cu;  // 0073DB9F add ecx, 0x95C
    CallAt(c, 0x0011DD20, 0x0073DBAA);  // 0073DBA5 call 0x0011DD20
    Push(c, 0x83AB88u);  // 0073DBAA push 0x83AB88
    c.ecx = c.esp + 0x4u;  // 0073DBAF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073DBB8);  // 0073DBB3 call 0x0011EB50
    c.ecx = R32(0x922044u);  // 0073DBB8 mov ecx, [0x00922044]
    Push(c, c.ecx);  // 0073DBBE push ecx
    c.edx = c.esp + 0x18u;  // 0073DBBF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0073DBC3 push edx
    W32(c.esp + 0x30u, 0x0u);  // 0073DBC4 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922B20u), 0x0073DBD2);  // 0073DBCC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073DBD2 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 0073DBD4 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0073DBD8 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0073DBDB mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 0073DBDF mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0073DBE2 push 0x00
    c.ecx = c.esp + 0x14u;  // 0073DBE4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0073DBE8 push ecx
    c.edx = c.esp + 0x10u;  // 0073DBE9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073DBED push edx
    W32(c.esp + 0x24u, c.eax);  // 0073DBEE mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x0073DBF8);  // 0073DBF2 call [0x009222F0]
    c.ecx = R32(0x922030u);  // 0073DBF8 mov ecx, [0x00922030]
    W32(c.ecx + 0x898u, c.eax);  // 0073DBFE mov [ecx+0x898], eax
    c.esp = c.esp + 0x14u;  // 0073DC04 add esp, 0x14
    c.ecx = c.esp;  // 0073DC07 lea ecx, [esp]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0073DC0A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DC17);  // 0073DC12 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073DC17 mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 0073DC1D mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x898u);  // 0073DC23 mov eax, [edx+0x898]
    Push(c, c.ecx);  // 0073DC29 push ecx
    Push(c, c.eax);  // 0073DC2A push eax
    CallAt(c, R32(0x9224FCu), 0x0073DC31);  // 0073DC2B call [0x009224FC]
    c.esp = c.esp + 0x4u;  // 0073DC31 add esp, 0x04
    c.ecx = c.esp;  // 0073DC34 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0073DC36 mov [esp+0x04], esp
    Push(c, 0x81DF00u);  // 0073DC3A push 0x81DF00
    CallAt(c, 0x0011EB50, 0x0073DC44);  // 0073DC3F call 0x0011EB50
    CallAt(c, 0x00182670, 0x0073DC49);  // 0073DC44 call 0x00182670
    c.esp = c.esp + 0x4u;  // 0073DC49 add esp, 0x04
    Push(c, 0x81DEE8u);  // 0073DC4C push 0x81DEE8
    c.ecx = c.esp + 0x4u;  // 0073DC51 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073DC5A);  // 0073DC55 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073DC5A mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x898u);  // 0073DC60 mov eax, [edx+0x898]
    Push(c, 0x0u);  // 0073DC66 push 0x00
    Push(c, 0x0u);  // 0073DC68 push 0x00
    Push(c, 0x0u);  // 0073DC6A push 0x00
    c.ecx = c.esp + 0xCu;  // 0073DC6C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073DC70 push ecx
    Push(c, c.eax);  // 0073DC71 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0073DC72 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0073DC80);  // 0073DC7A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0073DC80 add esp, 0x14
    c.ecx = c.esp;  // 0073DC83 lea ecx, [esp]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0073DC86 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DC93);  // 0073DC8E call 0x0011D640
    Push(c, 0x81DED0u);  // 0073DC93 push 0x81DED0
    c.ecx = c.esp + 0x8u;  // 0073DC98 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073DCA1);  // 0073DC9C call 0x0011EB50
    c.eax = R32(0x922044u);  // 0073DCA1 mov eax, [0x00922044]
    Push(c, 0x0u);  // 0073DCA6 push 0x00
    Push(c, 0x0u);  // 0073DCA8 push 0x00
    Push(c, 0x0u);  // 0073DCAA push 0x00
    c.edx = c.esp + 0x10u;  // 0073DCAC lea edx, [esp+0x10]
    Push(c, c.edx);  // 0073DCB0 push edx
    Push(c, c.eax);  // 0073DCB1 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 0073DCB2 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0073DCC0);  // 0073DCBA call [0x009221DC]
    c.ecx = R32(0x922030u);  // 0073DCC0 mov ecx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0073DCC6 add esp, 0x14
    W32(c.ecx + 0x850u, c.eax);  // 0073DCC9 mov [ecx+0x850], eax
    c.ecx = c.esp + 0x4u;  // 0073DCCF lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0073DCD3 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DCE0);  // 0073DCDB call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0073DCE0 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0073DCE4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 0073DCEB add esp, 0x2C
    return Ret(c);  // 0073DCEE ret
}

// BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E540 (0073E540): a piece of BroLvl_eilendorf_TanksPassedCorner (+0x1E0); the texts SQD_KEL_MVT_02_HustleItUp, SQD_KEL_MVT_01_GetTheLead; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C; an SEH frame
void BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E540(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073E540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073E546 push 0xFFFFFFFF
    Push(c, 0x3655BAu);  // 0073E548 push 0x3655BA
    Push(c, c.eax);  // 0073E54D push eax
    c.eax = R32(0x922030u);  // 0073E54E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073E553 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073E55A sub esp, 0x08
    if (c.eax != 0) {  // 0073E55F jz 0x0073E566
        c.eax = c.eax + 0x4u;  // 0073E561 add eax, 0x04
        goto loc_0073E568;  // 0073E564 jmp 0x0073E568
    }
    c.eax = 0u;  // 0073E566 xor eax, eax
loc_0073E568:
    c.eax = R32(c.eax);  // 0073E568 mov eax, [eax]
    Push(c, 0x42F9BDEDu);  // 0073E56A push 0x42F9BDED
    Push(c, c.eax);  // 0073E56F push eax
    CallAt(c, R32(0x922188u), 0x0073E576);  // 0073E570 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0073E576 add esp, 0x08
    c.eax = 0x32304Cu;  // 0073E579 mov eax, 0x32304C
    Push(c, c.eax);  // 0073E57E push eax
    Push(c, c.ecx);  // 0073E57F push ecx
    c.ecx = R32(0x922030u);  // 0073E580 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 0073E586 mov edx, [ecx+0x908]
    c.eax = c.esp;  // 0073E58C mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E58E mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0073E592 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0073E599);  // 0073E594 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073E599 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0073E5A3);  // 0073E59E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0073E5A3 add esp, 0x0C
    Push(c, 0x81E050u);  // 0073E5A6 push 0x81E050
    c.ecx = c.esp + 0x4u;  // 0073E5AB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073E5B4);  // 0073E5AF call 0x0011EB50
    c.eax = R32(0x922030u);  // 0073E5B4 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0073E5B9 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 0073E5BF push 0x00
    Push(c, 0xF7458E42u);  // 0073E5C1 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073E5C6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073E5CA push ecx
    Push(c, c.eax);  // 0073E5CB push eax
    W32(c.esp + 0x20u, 0x0u);  // 0073E5CC mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0073E5DA);  // 0073E5D4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E5DA add esp, 0x10
    c.ecx = c.esp;  // 0073E5DD lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E5E0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E5ED);  // 0073E5E8 call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E5ED mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073E5F3 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073E5F8 push eax
    Push(c, c.ecx);  // 0073E5F9 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0073E5FA mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0073E600 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E602 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073E606 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E60D);  // 0073E608 call 0x0011E570
    Push(c, 0x40A00000u);  // 0073E60D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0073E617);  // 0073E612 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0073E617 add esp, 0x0C
    Push(c, 0x81E034u);  // 0073E61A push 0x81E034
    c.ecx = c.esp + 0x8u;  // 0073E61F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073E628);  // 0073E623 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073E628 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0073E62E mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0073E634 push 0x00
    Push(c, 0xF7458E42u);  // 0073E636 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 0073E63B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073E63F push ecx
    Push(c, c.eax);  // 0073E640 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0073E641 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0073E64F);  // 0073E649 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073E64F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0073E652 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073E656 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073E663);  // 0073E65E call 0x0011D640
    c.edx = R32(0x922030u);  // 0073E663 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073E669 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073E66E push eax
    Push(c, c.ecx);  // 0073E66F push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0073E670 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0073E676 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073E678 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073E67C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073E683);  // 0073E67E call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 0073E683 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0073E687 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0073E68E add esp, 0x1C
    return Ret(c);  // 0073E691 ret
}

// BroLvl_eiledorf_SetLod0Characters_WaitOnObject_742070 (00742070): the texts Eilendorf_LOD0_Characters, c_1stInffall_Lod1_Multi_4, c_kellyeur1_lod0, c_schmiteur1_lod0; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject; the script interface's 0x922494, 0x9224A4, 0x922548; an SEH frame
void BroLvl_eiledorf_SetLod0Characters_WaitOnObject_742070(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00742070 push 0xFFFFFFFF
    Push(c, 0x365B30u);  // 00742072 push 0x365B30
    c.eax = R32(c.fs_base);  // 00742077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074207D push eax
    W32(c.fs_base, c.esp);  // 0074207E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00742085 sub esp, 0x08
    Push(c, c.esi);  // 00742088 push esi
    Push(c, c.edi);  // 00742089 push edi
    Push(c, 0x81E9D8u);  // 0074208A push 0x81E9D8
    c.ecx = c.esp + 0xCu;  // 0074208F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00742098);  // 00742093 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00742098 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0074209C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0074209D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x007420AB);  // 007420A5 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007420AB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 007420AE add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 007420B1 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007420B5 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 007420B7 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007420C0);  // 007420BB call 0x0011D640
    Push(c, 0x0u);  // 007420C0 push 0x00
    Push(c, c.esi);  // 007420C2 push esi
    CallAt(c, R32(0x9224A4u), 0x007420C9);  // 007420C3 call [0x009224A4]
    Push(c, c.esi);  // 007420C9 push esi
    CallAt(c, 0x0011E780, 0x007420CF);  // 007420CA call 0x0011E780
    c.esp = c.esp + 0xCu;  // 007420CF add esp, 0x0C
    Push(c, 0x81E9BCu);  // 007420D2 push 0x81E9BC
    c.ecx = c.esp + 0xCu;  // 007420D7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007420E0);  // 007420DB call 0x0011EB50
    c.ecx = R32(0x922030u);  // 007420E0 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x948u);  // 007420E6 mov eax, [ecx+0x948]
    Push(c, c.esi);  // 007420EC push esi
    c.edx = c.esp + 0xCu;  // 007420ED lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007420F1 push edx
    Push(c, c.eax);  // 007420F2 push eax
    W32(c.esp + 0x24u, 0x1u);  // 007420F3 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00742101);  // 007420FB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00742101 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00742104 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00742108 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00742111);  // 0074210C call 0x0011D640
    Push(c, 0x81E9BCu);  // 00742111 push 0x81E9BC
    c.ecx = c.esp + 0xCu;  // 00742116 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074211F);  // 0074211A call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074211F mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x964u);  // 00742124 mov eax, [eax+0x964]
    Push(c, c.esi);  // 0074212A push esi
    c.ecx = c.esp + 0xCu;  // 0074212B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074212F push ecx
    Push(c, c.eax);  // 00742130 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00742131 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x0074213F);  // 00742139 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074213F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00742142 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00742146 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0074214F);  // 0074214A call 0x0011D640
    Push(c, 0x81A974u);  // 0074214F push 0x81A974
    c.ecx = c.esp + 0xCu;  // 00742154 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074215D);  // 00742158 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0074215D mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00742163 mov eax, [edx+0x848]
    Push(c, c.esi);  // 00742169 push esi
    c.ecx = c.esp + 0xCu;  // 0074216A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074216E push ecx
    Push(c, c.eax);  // 0074216F push eax
    W32(c.esp + 0x24u, 0x3u);  // 00742170 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x0074217E);  // 00742178 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074217E add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00742181 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00742185 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0074218E);  // 00742189 call 0x0011D640
    Push(c, 0x81E9A8u);  // 0074218E push 0x81E9A8
    c.ecx = c.esp + 0x10u;  // 00742193 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074219C);  // 00742197 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0074219C mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 007421A2 mov eax, [edx+0x908]
    Push(c, c.esi);  // 007421A8 push esi
    c.ecx = c.esp + 0x10u;  // 007421A9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007421AD push ecx
    W32(c.esp + 0x20u, 0x4u);  // 007421AE mov dword ptr [esp+0x20], 0x04
    Push(c, c.eax);  // 007421B6 push eax
    CallAt(c, R32(0x922548u), 0x007421BD);  // 007421B7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007421BD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007421C0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 007421C4 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007421CD);  // 007421C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007421CD mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 007421D1 pop edi
    c.esi = Pop(c);  // 007421D2 pop esi
    W32(c.fs_base, c.ecx);  // 007421D3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007421DA add esp, 0x14
    return Ret(c);  // 007421DD ret
}

// BroLvl_eiledorf_WaitTillLoop_746300 (00746300): the texts sherman1_target; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitTill, Scr_Wait, Scr_Free; the script interface's 0x922188, 0x92222C, 0x922B20, 0x9228C8, 0x9228D4, 0x922238; a loop; an SEH frame
void BroLvl_eiledorf_WaitTillLoop_746300(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00746300 push 0xFFFFFFFF
    Push(c, 0x36603Cu);  // 00746302 push 0x36603C
    c.eax = R32(c.fs_base);  // 00746307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074630D push eax
    W32(c.fs_base, c.esp);  // 0074630E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00746315 sub esp, 0x24
    Push(c, c.ebx);  // 00746318 push ebx
    Push(c, c.ebp);  // 00746319 push ebp
    c.ebx = 0u;  // 0074631A xor ebx, ebx
    Push(c, c.esi);  // 0074631C push esi
    Push(c, c.edi);  // 0074631D push edi
    W32(c.esp + 0x10u, c.ebx);  // 0074631E mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00746322 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00746326 mov [esp+0x18], ebx
    c.esi = R32(c.esp + 0x44u);  // 0074632A mov esi, [esp+0x44]
    Push(c, 0x6730AE8u);  // 0074632E push 0x6730AE8
    Push(c, c.esi);  // 00746333 push esi
    W32(c.esp + 0x44u, c.ebx);  // 00746334 mov [esp+0x44], ebx
    CallAt(c, R32(0x922188u), 0x0074633E);  // 00746338 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0074633E add esp, 0x08
    Push(c, 0x81EC88u);  // 00746341 push 0x81EC88
    c.ecx = c.esp + 0x48u;  // 00746346 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0074634F);  // 0074634A call 0x0011EB50
    Push(c, c.ebx);  // 0074634F push ebx
    c.ecx = c.esp + 0x14u;  // 00746350 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00746354 push ecx
    c.eax = 0x2D36ED4Eu;  // 00746355 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0074635A push eax
    c.edx = c.esp + 0x50u;  // 0074635B lea edx, [esp+0x50]
    Push(c, c.edx);  // 0074635F push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00746360 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x0074636A);  // 00746365 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074636A add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 0074636D lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00746371 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0074637A);  // 00746375 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0074637A mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    c.ebp = c.eax;  // 00746380 mov ebp, eax
    if (ua == ub) goto loc_00746432;  // 00746382 jz 0x00746432
    c.ebx = 0x3D70A110u;  // 00746388 mov ebx, 0x3D70A110
    c.ecx = c.ecx;  // 0074638D lea ecx, [ecx]
loc_00746390:
    Push(c, c.ebp);  // 00746390 push ebp
    CallAt(c, R32(0x92222Cu), 0x00746397);  // 00746391 call [0x0092222C]
    c.edi = c.eax;  // 00746397 mov edi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 00746399 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0074639D add esp, 0x04
    if (c.edi >= c.eax) {  // 007463A2 jb 0x007463B5
        c.ecx = c.edi + 0x4u;  // 007463A4 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 007463A7 push ecx
        c.edx = c.edi + 0x1u;  // 007463A8 lea edx, [edi+0x01]
        Push(c, c.edx);  // 007463AB push edx
        c.ecx = c.esp + 0x18u;  // 007463AC lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x007463B5);  // 007463B0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 007463B5 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + c.edi * 4);  // 007463B9 mov ecx, [eax+edi*4]
    c.eax = c.eax + c.edi * 4;  // 007463BC lea eax, [eax+edi*4]
    Push(c, c.ecx);  // 007463BF push ecx
    c.edx = c.esp + 0x2Cu;  // 007463C0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007463C4 push edx
    CallAt(c, R32(0x922B20u), 0x007463CB);  // 007463C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007463CB mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 007463CD mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 007463D1 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 007463D4 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 007463D8 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 007463DC mov eax, [eax+0x08]
    Push(c, c.ecx);  // 007463DF push ecx
    Push(c, c.esi);  // 007463E0 push esi
    W32(c.esp + 0x34u, c.eax);  // 007463E1 mov [esp+0x34], eax
    CallAt(c, R32(0x9228C8u), 0x007463EB);  // 007463E5 call [0x009228C8]
    c.esp = c.esp + 0x10u;  // 007463EB add esp, 0x10
    Push(c, c.ebx);  // 007463EE push ebx
    Push(c, c.ecx);  // 007463EF push ecx
    c.eax = c.esp;  // 007463F0 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007463F2 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 007463F6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007463FD);  // 007463F8 call 0x0011E570
    Push(c, 0x3F000000u);  // 007463FD push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00746407);  // 00746402 call 0x0011E4F0
    Push(c, c.esi);  // 00746407 push esi
    CallAt(c, R32(0x9228D4u), 0x0074640E);  // 00746408 call [0x009228D4]
    Push(c, 0x40800000u);  // 0074640E push 0x40800000
    Push(c, 0x40000000u);  // 00746413 push 0x40000000
    CallAt(c, R32(0x922238u), 0x0074641E);  // 00746418 call [0x00922238]
    FstpF(c, c.esp + 0x14u);  // 0074641E fstp [esp+0x14]
    c.esp = c.esp + 0x14u;  // 00746422 add esp, 0x14
    CallAt(c, 0x0011E4F0, 0x0074642A);  // 00746425 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074642A add esp, 0x04
    goto loc_00746390;  // 0074642D jmp 0x00746390
loc_00746432:
    c.eax = R32(c.esp + 0x10u);  // 00746432 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00746438 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00746440 jz 0x0074644B
        Push(c, c.eax);  // 00746442 push eax
        CallAt(c, 0x002F5E10, 0x00746448);  // 00746443 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00746448 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0074644B mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0074644F pop edi
    c.esi = Pop(c);  // 00746450 pop esi
    c.ebp = Pop(c);  // 00746451 pop ebp
    W32(c.fs_base, c.ecx);  // 00746452 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00746459 pop ebx
    c.esp = c.esp + 0x30u;  // 0074645A add esp, 0x30
    return Ret(c);  // 0074645D ret
}

// BroLvl_eiledorf_WaitLoop_7498F0 (007498F0): calls Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_CountAliveSentients, Scr_Wait, Scr_HashScriptString, Scr_Free, ScriptString_Release; the script interface's 0x9221A4; a loop; an SEH frame (the same code as BroLvl_troina_WaitLoop_67A560, 0x0067A560, of TROINA)
void BroLvl_eiledorf_WaitLoop_7498F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007498F0 push 0xFFFFFFFF
    Push(c, 0x366442u);  // 007498F2 push 0x366442
    c.eax = R32(c.fs_base);  // 007498F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007498FD push eax
    W32(c.fs_base, c.esp);  // 007498FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00749905 sub esp, 0x14
    Push(c, c.ebx);  // 00749908 push ebx
    Push(c, c.esi);  // 00749909 push esi
    c.ebx = 0u;  // 0074990A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0074990C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749910 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749914 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00749918 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 0074991C push ebx
    c.ecx = c.esp + 0x14u;  // 0074991D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00749921 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749922 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749927 push eax
    c.edx = c.esp + 0x3Cu;  // 00749928 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0074992C push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0074992D mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F5D0, 0x00749937);  // 00749932 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 00749937 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0074993B add esp, 0x10
    if (c.eax == c.ebx) goto loc_0074998C;  // 00749940 jz 0x0074998C
    c.esi = R32(c.esp + 0x34u);  // 00749942 mov esi, [esp+0x34]
loc_00749946:
    c.esp = c.esp - 0xCu;  // 00749946 sub esp, 0x0C
    c.ecx = c.esp;  // 00749949 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 0074994B lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 0074994F mov [esp+0x14], esp
    Push(c, c.eax);  // 00749953 push eax
    W32(c.ecx, c.ebx);  // 00749954 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00749956 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00749959 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00749961);  // 0074995C call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 00749961 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00749965 push ecx
    CallAt(c, 0x00749610, 0x0074996B);  // 00749966 call 0x00749610
    c.eax = R32(c.eax);  // 0074996B mov eax, [eax]
    c.edx = 0u;  // 0074996D xor edx, edx
    c.esp = c.esp + 0x10u;  // 0074996F add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00749974 setl dl
    c.eax = c.edx;  // 00749977 mov eax, edx
    if (c.eax != c.ebx) goto loc_0074998C;  // 0074997B jnz 0x0074998C
    Push(c, 0x3F800000u);  // 0074997D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00749987);  // 00749982 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00749987 add esp, 0x04
    goto loc_00749946;  // 0074998A jmp 0x00749946
loc_0074998C:
    c.eax = R32(0x922030u);  // 0074998C mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 00749993 jz 0x0074999A
        c.esi = c.eax + 0x4u;  // 00749995 lea esi, [eax+0x04]
        goto loc_0074999C;  // 00749998 jmp 0x0074999C
    }
    c.esi = 0u;  // 0074999A xor esi, esi
loc_0074999C:
    c.eax = c.esp + 0x38u;  // 0074999C lea eax, [esp+0x38]
    Push(c, c.eax);  // 007499A0 push eax
    c.ecx = c.esp + 0x10u;  // 007499A1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007499A5 push ecx
    CallAt(c, 0x0011D8B0, 0x007499AB);  // 007499A6 call 0x0011D8B0
    c.eax = R32(c.eax);  // 007499AB mov eax, [eax]
    c.ecx = R32(c.esi);  // 007499AD mov ecx, [esi]
    Push(c, c.eax);  // 007499AF push eax
    Push(c, c.ecx);  // 007499B0 push ecx
    CallAt(c, R32(0x9221A4u), 0x007499B7);  // 007499B1 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 007499B7 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 007499BB add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 007499C0 mov byte ptr [esp+0x24], 0x01
    if (ua != ub) {  // 007499C5 jz 0x007499D0
        Push(c, c.eax);  // 007499C7 push eax
        CallAt(c, 0x002F5E10, 0x007499CD);  // 007499C8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007499CD add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 007499D0 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 007499D4 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x007499DD);  // 007499D8 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 007499DD lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007499E1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007499EE);  // 007499E9 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 007499EE mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 007499F2 pop esi
    W32(c.fs_base, c.ecx);  // 007499F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007499FA pop ebx
    c.esp = c.esp + 0x20u;  // 007499FB add esp, 0x20
    return Ret(c);  // 007499FE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073DB70) { decomp::BroLvl_eiledorf_SetupAmbience_RunOn_73DB70(ctx); }
DECOMP_FUNC(0073E540) { decomp::BroLvl_eiledorf_TanksPassedCorner_WaitTill_73E540(ctx); }
DECOMP_FUNC(00742070) { decomp::BroLvl_eiledorf_SetLod0Characters_WaitOnObject_742070(ctx); }
DECOMP_FUNC(00746300) { decomp::BroLvl_eiledorf_WaitTillLoop_746300(ctx); }
DECOMP_FUNC(007498F0) { decomp::BroLvl_eiledorf_WaitLoop_7498F0(ctx); }
