// script / OMAHEACH mission section, agent 2 round 39: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaheach_EndOnString_ScrWait_NotifyName_player_boat_done (00696F60): calls Scr_EndOnString ("player_boat_done"), Scr_EndOnString ("death"), ScrWait_NotifyName ("lci_sinking"), the script interface's GScr_PlaySound ("lci_prop_turrets_f"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("lci_prop_turrets_l"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("lci_prop_turrets_r"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_ScrWait_NotifyName_player_boat_done(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00696F60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00696F66 push 0xFFFFFFFF
    Push(c, 0x35BB80u);  // 00696F68 push 0x35BB80
    Push(c, c.eax);  // 00696F6D push eax
    c.eax = R32(0x921F94u);  // 00696F6E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00696F73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00696F7A sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 00696F7F push esi
    Push(c, c.edi);  // 00696F80 push edi
    if (ua != 0) {  // 00696F81 jz 0x00696F88
        c.ecx = c.eax + 0x4u;  // 00696F83 lea ecx, [eax+0x04]
        goto loc_00696F8A;  // 00696F86 jmp 0x00696F8A
    }
    c.ecx = 0u;  // 00696F88 xor ecx, ecx
loc_00696F8A:
    Push(c, 0x815F04u);  // 00696F8A push 0x815F04
    Push(c, c.ecx);  // 00696F8F push ecx
    c.ecx = R32(c.ecx);  // 00696F90 mov ecx, [ecx]
    c.eax = c.esp;  // 00696F92 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00696F94 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00696F98 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00696F9F);  // 00696F9A call 0x0011D930
    c.esi = R32(c.esp + 0x38u);  // 00696F9F mov esi, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00696FA3 add esp, 0x08
    Push(c, 0x831F60u);  // 00696FA6 push 0x831F60
    Push(c, c.ecx);  // 00696FAB push ecx
    c.eax = c.esp;  // 00696FAC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00696FAE mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00696FB2 mov [eax], esi
    CallAt(c, 0x0011D930, 0x00696FB9);  // 00696FB4 call 0x0011D930
    c.eax = R32(0x921F94u);  // 00696FB9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 00696FBE add esp, 0x08
    if (c.eax != 0) {  // 00696FC3 jz 0x00696FCA
        c.eax = c.eax + 0x4u;  // 00696FC5 add eax, 0x04
        goto loc_00696FCC;  // 00696FC8 jmp 0x00696FCC
    }
    c.eax = 0u;  // 00696FCA xor eax, eax
loc_00696FCC:
    c.edx = R32(c.eax);  // 00696FCC mov edx, [eax]
    Push(c, 0x815FB0u);  // 00696FCE push 0x815FB0
    Push(c, c.ecx);  // 00696FD3 push ecx
    c.ecx = c.esp;  // 00696FD4 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00696FD6 mov [esp+0x38], esp
    W32(c.ecx, c.edx);  // 00696FDA mov [ecx], edx
    CallAt(c, 0x0011E750, 0x00696FE1);  // 00696FDC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00696FE1 add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 00696FE4 or edi, 0xFFFFFFFF
    goto loc_00696FF0;  // 00696FE7 jmp 0x00696FF0
loc_00696FF0:
    Push(c, 0x815F9Cu);  // 00696FF0 push 0x815F9C
    c.ecx = c.esp + 0xCu;  // 00696FF5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00696FFE);  // 00696FF9 call 0x0011EB50
    Push(c, 0x0u);  // 00696FFE push 0x00
    Push(c, 0x0u);  // 00697000 push 0x00
    Push(c, 0x0u);  // 00697002 push 0x00
    c.eax = c.esp + 0x14u;  // 00697004 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00697008 push eax
    Push(c, c.esi);  // 00697009 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 0069700A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00697018);  // 00697012 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697018 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069701B lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 0069701F mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697028);  // 00697023 call 0x0011D640
    Push(c, 0x815F90u);  // 00697028 push 0x815F90
    c.ecx = c.esp + 0x10u;  // 0069702D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00697036);  // 00697031 call 0x0011EB50
    Push(c, 0x0u);  // 00697036 push 0x00
    Push(c, 0x0u);  // 00697038 push 0x00
    Push(c, 0x0u);  // 0069703A push 0x00
    c.ecx = c.esp + 0x18u;  // 0069703C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00697040 push ecx
    Push(c, c.esi);  // 00697041 push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 00697042 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00697050);  // 0069704A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697050 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00697053 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 00697057 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697060);  // 0069705B call 0x0011D640
    Push(c, 0x3E800000u);  // 00697060 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 00697065 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697070);  // 0069706A call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697070 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697074 mov edx, [esp+0x38]
    Push(c, c.edx);  // 00697078 push edx
    CallAt(c, 0x0011E4F0, 0x0069707E);  // 00697079 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0069707E add esp, 0x0C
    Push(c, 0x815F7Cu);  // 00697081 push 0x815F7C
    c.ecx = c.esp + 0x14u;  // 00697086 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069708F);  // 0069708A call 0x0011EB50
    Push(c, 0x0u);  // 0069708F push 0x00
    Push(c, 0x0u);  // 00697091 push 0x00
    Push(c, 0x0u);  // 00697093 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00697095 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00697099 push eax
    Push(c, c.esi);  // 0069709A push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 0069709B mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221DCu), 0x006970A9);  // 006970A3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006970A9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006970AC lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 006970B0 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006970B9);  // 006970B4 call 0x0011D640
    Push(c, 0x815F90u);  // 006970B9 push 0x815F90
    c.ecx = c.esp + 0x18u;  // 006970BE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006970C7);  // 006970C2 call 0x0011EB50
    Push(c, 0x0u);  // 006970C7 push 0x00
    Push(c, 0x0u);  // 006970C9 push 0x00
    Push(c, 0x0u);  // 006970CB push 0x00
    c.ecx = c.esp + 0x20u;  // 006970CD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006970D1 push ecx
    Push(c, c.esi);  // 006970D2 push esi
    W32(c.esp + 0x3Cu, 0x3u);  // 006970D3 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221DCu), 0x006970E1);  // 006970DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006970E1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006970E4 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 006970E8 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006970F1);  // 006970EC call 0x0011D640
    Push(c, 0x3E800000u);  // 006970F1 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 006970F6 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697101);  // 006970FB call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697101 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697105 mov edx, [esp+0x38]
    Push(c, c.edx);  // 00697109 push edx
    CallAt(c, 0x0011E4F0, 0x0069710F);  // 0069710A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0069710F add esp, 0x0C
    Push(c, 0x815F68u);  // 00697112 push 0x815F68
    c.ecx = c.esp + 0x1Cu;  // 00697117 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00697120);  // 0069711B call 0x0011EB50
    Push(c, 0x0u);  // 00697120 push 0x00
    Push(c, 0x0u);  // 00697122 push 0x00
    Push(c, 0x0u);  // 00697124 push 0x00
    c.eax = c.esp + 0x24u;  // 00697126 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069712A push eax
    Push(c, c.esi);  // 0069712B push esi
    W32(c.esp + 0x3Cu, 0x4u);  // 0069712C mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221DCu), 0x0069713A);  // 00697134 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069713A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0069713D lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 00697141 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0069714A);  // 00697145 call 0x0011D640
    Push(c, 0x815F90u);  // 0069714A push 0x815F90
    c.ecx = c.esp + 0x20u;  // 0069714F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00697158);  // 00697153 call 0x0011EB50
    Push(c, 0x0u);  // 00697158 push 0x00
    Push(c, 0x0u);  // 0069715A push 0x00
    Push(c, 0x0u);  // 0069715C push 0x00
    c.ecx = c.esp + 0x28u;  // 0069715E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00697162 push ecx
    Push(c, c.esi);  // 00697163 push esi
    W32(c.esp + 0x3Cu, 0x5u);  // 00697164 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221DCu), 0x00697172);  // 0069716C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697172 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00697175 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edi);  // 00697179 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697182);  // 0069717D call 0x0011D640
    Push(c, 0x3E800000u);  // 00697182 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 00697187 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697192);  // 0069718C call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697192 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697196 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0069719A push edx
    CallAt(c, 0x0011E4F0, 0x006971A0);  // 0069719B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006971A0 add esp, 0x0C
    goto loc_00696FF0;  // 006971A3 jmp 0x00696FF0
}

// BroLvl_omaha_beach_DepotOuterDoors (0069C150): calls the script interface's GScr_GetEntArray ("depot_outerdoor_left"), the script interface's GScr_GetEntArray ("depot_outerdoor_right"), the script interface's Ent_RotateYaw (2 times), the script interface's GScr_ConnectPaths (2 times), the script interface's GScr_GetEntArray ("building_5_left_guy"), the script interface's GScr_GetEntArray ("building_5_right_guy"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_str_PROLOGUE ("node_building_5_left"), Scr_StartThread_ent_str_PROLOGUE ("node_building_5_right"); in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotOuterDoors(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069C150 push 0xFFFFFFFF
    Push(c, 0x35C19Au);  // 0069C152 push 0x35C19A
    c.eax = R32(c.fs_base);  // 0069C157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069C15D push eax
    W32(c.fs_base, c.esp);  // 0069C15E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069C165 sub esp, 0x0C
    Push(c, c.ebx);  // 0069C168 push ebx
    Push(c, c.esi);  // 0069C169 push esi
    Push(c, c.edi);  // 0069C16A push edi
    Push(c, 0x8167E0u);  // 0069C16B push 0x8167E0
    c.ecx = c.esp + 0x10u;  // 0069C170 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C179);  // 0069C174 call 0x0011EB50
    Push(c, 0x0u);  // 0069C179 push 0x00
    Push(c, 0x0u);  // 0069C17B push 0x00
    Push(c, 0x0u);  // 0069C17D push 0x00
    c.eax = c.esp + 0x18u;  // 0069C17F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069C183 push 0xD786B4C
    Push(c, c.eax);  // 0069C188 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0069C189 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069C197);  // 0069C191 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0069C197 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069C19A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069C19D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069C1A1 mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 0069C1A3 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C1AC);  // 0069C1A7 call 0x0011D640
    Push(c, 0x8167C8u);  // 0069C1AC push 0x8167C8
    c.ecx = c.esp + 0x10u;  // 0069C1B1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C1BA);  // 0069C1B5 call 0x0011EB50
    Push(c, 0x0u);  // 0069C1BA push 0x00
    Push(c, 0x0u);  // 0069C1BC push 0x00
    Push(c, 0x0u);  // 0069C1BE push 0x00
    c.ecx = c.esp + 0x18u;  // 0069C1C0 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069C1C4 push 0xD786B4C
    Push(c, c.ecx);  // 0069C1C9 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 0069C1CA mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069C1D8);  // 0069C1D2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069C1D8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069C1DB lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0069C1DF mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 0069C1E1 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C1EA);  // 0069C1E5 call 0x0011D640
    Push(c, 0x0u);  // 0069C1EA push 0x00
    Push(c, 0x0u);  // 0069C1EC push 0x00
    Push(c, 0x3F000000u);  // 0069C1EE push 0x3F000000
    Push(c, 0xC2B40000u);  // 0069C1F3 push 0xC2B40000
    Push(c, c.edi);  // 0069C1F8 push edi
    CallAt(c, R32(0x9227B0u), 0x0069C1FF);  // 0069C1F9 call [0x009227B0]
    Push(c, 0x0u);  // 0069C1FF push 0x00
    Push(c, 0x0u);  // 0069C201 push 0x00
    Push(c, 0x3F000000u);  // 0069C203 push 0x3F000000
    Push(c, 0xC2B40000u);  // 0069C208 push 0xC2B40000
    Push(c, c.esi);  // 0069C20D push esi
    CallAt(c, R32(0x9227B0u), 0x0069C214);  // 0069C20E call [0x009227B0]
    Push(c, c.edi);  // 0069C214 push edi
    CallAt(c, R32(0x922574u), 0x0069C21B);  // 0069C215 call [0x00922574]
    Push(c, c.esi);  // 0069C21B push esi
    CallAt(c, R32(0x922574u), 0x0069C222);  // 0069C21C call [0x00922574]
    c.esp = c.esp + 0x30u;  // 0069C222 add esp, 0x30
    Push(c, 0x8167B4u);  // 0069C225 push 0x8167B4
    c.ecx = c.esp + 0x10u;  // 0069C22A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C233);  // 0069C22E call 0x0011EB50
    Push(c, 0x0u);  // 0069C233 push 0x00
    Push(c, 0x0u);  // 0069C235 push 0x00
    Push(c, 0x0u);  // 0069C237 push 0x00
    c.edx = c.esp + 0x18u;  // 0069C239 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069C23D push 0xD786B4C
    Push(c, c.edx);  // 0069C242 push edx
    W32(c.esp + 0x34u, 0x2u);  // 0069C243 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x0069C251);  // 0069C24B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069C251 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069C254 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069C258 mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 0069C25A mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C263);  // 0069C25E call 0x0011D640
    Push(c, 0x81679Cu);  // 0069C263 push 0x81679C
    c.ecx = c.esp + 0x10u;  // 0069C268 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C271);  // 0069C26C call 0x0011EB50
    Push(c, 0x0u);  // 0069C271 push 0x00
    Push(c, 0x0u);  // 0069C273 push 0x00
    Push(c, 0x0u);  // 0069C275 push 0x00
    W32(c.esp + 0x2Cu, 0x3u);  // 0069C277 mov dword ptr [esp+0x2C], 0x03
    Push(c, 0xD786B4Cu);  // 0069C27F push 0xD786B4C
    c.eax = c.esp + 0x1Cu;  // 0069C284 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069C288 push eax
    CallAt(c, R32(0x9221C4u), 0x0069C28F);  // 0069C289 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069C28F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069C292 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0069C296 mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 0069C298 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C2A1);  // 0069C29C call 0x0011D640
    Push(c, 0x0u);  // 0069C2A1 push 0x00
    Push(c, c.esi);  // 0069C2A3 push esi
    CallAt(c, R32(0x922520u), 0x0069C2AA);  // 0069C2A4 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0069C2AA add esp, 0x08
    Push(c, 0x7F6000u);  // 0069C2AD push 0x7F6000
    Push(c, c.ecx);  // 0069C2B2 push ecx
    c.esi = c.eax;  // 0069C2B3 mov esi, eax
    c.eax = c.esp;  // 0069C2B5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069C2B7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069C2BB mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069C2C2);  // 0069C2BD call 0x0011E750
    Push(c, 0x0u);  // 0069C2C2 push 0x00
    Push(c, c.edi);  // 0069C2C4 push edi
    CallAt(c, R32(0x922520u), 0x0069C2CB);  // 0069C2C5 call [0x00922520]
    c.esp = c.esp + 0x10u;  // 0069C2CB add esp, 0x10
    Push(c, 0x7F6000u);  // 0069C2CE push 0x7F6000
    Push(c, c.ecx);  // 0069C2D3 push ecx
    c.edi = c.eax;  // 0069C2D4 mov edi, eax
    c.eax = c.esp;  // 0069C2D6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069C2D8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0069C2DC mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069C2E3);  // 0069C2DE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069C2E3 add esp, 0x08
    Push(c, 0x816784u);  // 0069C2E6 push 0x816784
    c.ecx = c.esp + 0x10u;  // 0069C2EB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C2F4);  // 0069C2EF call 0x0011EB50
    Push(c, c.eax);  // 0069C2F4 push eax
    Push(c, c.ecx);  // 0069C2F5 push ecx
    c.eax = c.esp;  // 0069C2F6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069C2F8 mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 0069C2FC push 0x69C070
    Push(c, 0x0u);  // 0069C301 push 0x00
    Push(c, 0x0u);  // 0069C303 push 0x00
    Push(c, 0x0u);  // 0069C305 push 0x00
    Push(c, 0x0u);  // 0069C307 push 0x00
    W32(c.esp + 0x3Cu, 0x4u);  // 0069C309 mov dword ptr [esp+0x3C], 0x04
    W32(c.eax, c.esi);  // 0069C311 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0069C318);  // 0069C313 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0069C318 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 0069C31B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 0069C31F mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C328);  // 0069C323 call 0x0011D640
    Push(c, 0x81676Cu);  // 0069C328 push 0x81676C
    c.ecx = c.esp + 0x14u;  // 0069C32D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069C336);  // 0069C331 call 0x0011EB50
    Push(c, c.eax);  // 0069C336 push eax
    Push(c, c.ecx);  // 0069C337 push ecx
    c.eax = c.esp;  // 0069C338 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069C33A mov [esp+0x1C], esp
    Push(c, 0x69C070u);  // 0069C33E push 0x69C070
    Push(c, 0x0u);  // 0069C343 push 0x00
    Push(c, 0x0u);  // 0069C345 push 0x00
    Push(c, 0x0u);  // 0069C347 push 0x00
    Push(c, 0x0u);  // 0069C349 push 0x00
    W32(c.esp + 0x3Cu, 0x5u);  // 0069C34B mov dword ptr [esp+0x3C], 0x05
    W32(c.eax, c.edi);  // 0069C353 mov [eax], edi
    CallAt(c, 0x0045A7C0, 0x0069C35A);  // 0069C355 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0069C35A add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0069C35D lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 0069C361 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069C36A);  // 0069C365 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0069C36A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0069C36E pop edi
    c.esi = Pop(c);  // 0069C36F pop esi
    W32(c.fs_base, c.ecx);  // 0069C370 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069C377 pop ebx
    c.esp = c.esp + 0x18u;  // 0069C378 add esp, 0x18
    return Ret(c);  // 0069C37B ret
}

// BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine2_enemies (006A0440): calls ScrWait_NotifyName ("mine2_enemies"), Scr_GetEntArray ("engineer_killaz1"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_OMAHEACH ("Germans!"), the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_ENE_06_Germans"), Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_OMAHEACH ("Dammit! Cover the engineers while they clear those barricades."), the script interface's GScr_PlaySoundWithNotify ("OMA_E04L01_HAW_DammitCove"), Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_AllClearLines; in an SEH frame, its script strings released
void BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine2_enemies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A0440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0446 push 0xFFFFFFFF
    Push(c, 0x35C68Cu);  // 006A0448 push 0x35C68C
    Push(c, c.eax);  // 006A044D push eax
    c.eax = R32(0x921F94u);  // 006A044E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A0453 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006A045A sub esp, 0x14
    Push(c, c.ebx);  // 006A045D push ebx
    Push(c, c.ebp);  // 006A045E push ebp
    c.ebx = 0u;  // 006A045F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006A0463 push esi
    Push(c, c.edi);  // 006A0464 push edi
    if (ua != ub) {  // 006A0465 jz 0x006A046C
        c.ecx = c.eax + 0x4u;  // 006A0467 lea ecx, [eax+0x04]
        goto loc_006A046E;  // 006A046A jmp 0x006A046E
    }
    c.ecx = 0u;  // 006A046C xor ecx, ecx
loc_006A046E:
    Push(c, 0x816E44u);  // 006A046E push 0x816E44
    Push(c, c.ecx);  // 006A0473 push ecx
    c.ecx = R32(c.ecx);  // 006A0474 mov ecx, [ecx]
    c.eax = c.esp;  // 006A0476 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A0478 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006A047C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A0483);  // 006A047E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A0483 add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 006A0486 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006A048A mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A048E mov [esp+0x20], ebx
    Push(c, 0x816E30u);  // 006A0492 push 0x816E30
    c.ecx = c.esp + 0x14u;  // 006A0497 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 006A049B mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006A04A4);  // 006A049F call 0x0011EB50
    Push(c, c.ebx);  // 006A04A4 push ebx
    c.edx = c.esp + 0x1Cu;  // 006A04A5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A04A9 push edx
    c.eax = 0xD786B4Cu;  // 006A04AA mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A04AF push eax
    c.eax = c.esp + 0x1Cu;  // 006A04B0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A04B4 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006A04B5 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x006A04BF);  // 006A04BA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A04BF add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A04C2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006A04C6 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006A04CF);  // 006A04CA call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006A04CF mov ecx, [esp+0x20]
    c.edx = R32(0x921F94u);  // 006A04D3 mov edx, [0x00921F94]
    W32(c.edx + 0xA74u, c.ecx);  // 006A04D9 mov [edx+0xA74], ecx
    c.eax = R32(0x921F94u);  // 006A04DF mov eax, [0x00921F94]
    W32(c.eax + 0x9E4u, c.ebx);  // 006A04E4 mov [eax+0x9E4], ebx
    c.ecx = R32(c.esp + 0x20u);  // 006A04EA mov ecx, [esp+0x20]
    c.eax = 0u;  // 006A04EE xor eax, eax
    c.esi = 0u;  // 006A04F0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A04F4 setnle al
    if (c.eax == c.ebx) goto loc_006A057F;  // 006A04F9 jz 0x006A057F
loc_006A0500:
    c.eax = R32(0x921F94u);  // 006A0500 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006A0507 jz 0x006A050E
        c.edi = c.eax + 0x4u;  // 006A0509 lea edi, [eax+0x04]
        goto loc_006A0510;  // 006A050C jmp 0x006A0510
    }
    c.edi = 0u;  // 006A050E xor edi, edi
loc_006A0510:
    if (c.esi < c.ecx) {  // 006A0512 jnb 0x006A051D
        c.ecx = R32(c.esp + 0x18u);  // 006A0514 mov ecx, [esp+0x18]
        c.ebp = c.ecx + c.esi * 4;  // 006A0518 lea ebp, [ecx+esi*4]
        goto loc_006A0535;  // 006A051B jmp 0x006A0535
    }
    c.eax = c.esi + 0x1u;  // 006A051D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006A0520 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006A0523 push edx
    Push(c, c.eax);  // 006A0524 push eax
    c.ecx = c.esp + 0x20u;  // 006A0525 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A052E);  // 006A0529 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A052E mov eax, [esp+0x18]
    c.ebp = c.eax + c.esi * 4;  // 006A0532 lea ebp, [eax+esi*4]
loc_006A0535:
    c.edi = R32(c.edi);  // 006A0535 mov edi, [edi]
    Push(c, 0x10u);  // 006A0537 push 0x10
    CallAt(c, R32(0x922928u), 0x006A053F);  // 006A0539 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A053F add esp, 0x04
    if (c.eax != c.ebx) {  // 006A0544 jz 0x006A055E
        W32(c.eax, 0x7F4A28u);  // 006A0546 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x69A760u);  // 006A054C mov dword ptr [eax+0x04], 0x69A760
        W32(c.eax + 0x8u, c.edi);  // 006A0553 mov [eax+0x08], edi
        c.ecx = R32(c.ebp);  // 006A0556 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 006A0559 mov [eax+0x0C], ecx
        goto loc_006A0560;  // 006A055C jmp 0x006A0560
    }
    c.eax = 0u;  // 006A055E xor eax, eax
loc_006A0560:
    Push(c, c.ebx);  // 006A0560 push ebx
    Push(c, c.eax);  // 006A0561 push eax
    Push(c, c.edi);  // 006A0562 push edi
    Push(c, c.ebx);  // 006A0563 push ebx
    Push(c, c.ebx);  // 006A0564 push ebx
    Push(c, c.ebx);  // 006A0565 push ebx
    CallAt(c, R32(0x92216Cu), 0x006A056C);  // 006A0566 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 006A056C mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006A0570 add esp, 0x18
    c.esi = c.esi + 1u;  // 006A0573 inc esi
    c.eax = 0u;  // 006A0574 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A0578 setl al
    if (c.eax != c.ebx) goto loc_006A0500;  // 006A057D jnz 0x006A0500
loc_006A057F:
    Push(c, 0x816E24u);  // 006A057F push 0x816E24
    CallAt(c, 0x006D1000, 0x006A0589);  // 006A0584 call 0x006D1000
    c.esp = c.esp + 0x4u;  // 006A0589 add esp, 0x04
    Push(c, 0x816E0Cu);  // 006A058C push 0x816E0C
    c.ecx = c.esp + 0x14u;  // 006A0591 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A059A);  // 006A0595 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A059A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006A05A0 mov eax, [edx+0x968]
    Push(c, c.ebx);  // 006A05A6 push ebx
    Push(c, 0x4DC7AA96u);  // 006A05A7 push 0x4DC7AA96
    c.ecx = c.esp + 0x18u;  // 006A05AC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A05B0 push ecx
    Push(c, c.eax);  // 006A05B1 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006A05B2 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x006A05BD);  // 006A05B7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A05BD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A05C0 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006A05C4 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006A05CD);  // 006A05C8 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A05CD mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006A05D3 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006A05D8 push eax
    Push(c, c.ecx);  // 006A05D9 push ecx
    c.ecx = R32(c.edx + 0x968u);  // 006A05DA mov ecx, [edx+0x968]
    c.eax = c.esp;  // 006A05E0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A05E2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006A05E6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A05ED);  // 006A05E8 call 0x0011E570
    Push(c, 0x816DCCu);  // 006A05ED push 0x816DCC
    CallAt(c, 0x006D1000, 0x006A05F7);  // 006A05F2 call 0x006D1000
    c.esp = c.esp + 0xCu;  // 006A05F7 add esp, 0x0C
    Push(c, 0x816DB0u);  // 006A05FA push 0x816DB0
    c.ecx = c.esp + 0x14u;  // 006A05FF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0608);  // 006A0603 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A0608 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006A060E mov eax, [edx+0x8A0]
    Push(c, c.ebx);  // 006A0614 push ebx
    Push(c, c.ebx);  // 006A0615 push ebx
    c.ecx = c.esp + 0x18u;  // 006A0616 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A061A push ecx
    Push(c, c.eax);  // 006A061B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006A061C mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x006A0627);  // 006A0621 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A0627 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A062A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006A062E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006A0637);  // 006A0632 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 006A0637 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006A063D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006A0645 jz 0x006A0650
        Push(c, c.eax);  // 006A0647 push eax
        CallAt(c, 0x002F5E10, 0x006A064D);  // 006A0648 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A064D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006A0650 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006A0654 pop edi
    c.esi = Pop(c);  // 006A0655 pop esi
    c.ebp = Pop(c);  // 006A0656 pop ebp
    W32(c.fs_base, c.ecx);  // 006A0657 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A065E pop ebx
    c.esp = c.esp + 0x20u;  // 006A065F add esp, 0x20
    return Ret(c);  // 006A0662 ret
}

// BroLvl_omaha_beach_HigginsSinking (006A8530): calls Scr_GetEntArray ("higgin"), DynArray_Shuffle, ScrWait_NotifyName ("lci_sinking"), DynArray_Resize, the script interface's GScr_Vehicle_Kill, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, DynArray_Resize ("oma_Higgins_screams"), the script interface's GScr_PlaySound, the script interface's Scr_RandomInt, Scr_Wait, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_HigginsSinking(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8530 push 0xFFFFFFFF
    Push(c, 0x35CFCCu);  // 006A8532 push 0x35CFCC
    c.eax = R32(c.fs_base);  // 006A8537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A853D push eax
    W32(c.fs_base, c.esp);  // 006A853E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006A8545 sub esp, 0x10
    Push(c, c.ebx);  // 006A8548 push ebx
    c.ebx = 0u;  // 006A8549 xor ebx, ebx
    Push(c, c.esi);  // 006A854B push esi
    Push(c, c.edi);  // 006A854C push edi
    W32(c.esp + 0x10u, c.ebx);  // 006A854D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006A8551 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006A8555 mov [esp+0x18], ebx
    Push(c, 0x8175B0u);  // 006A8559 push 0x8175B0
    c.ecx = c.esp + 0x10u;  // 006A855E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 006A8562 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x006A856B);  // 006A8566 call 0x0011EB50
    Push(c, c.ebx);  // 006A856B push ebx
    c.ecx = c.esp + 0x14u;  // 006A856C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A8570 push ecx
    c.eax = 0xD786B4Cu;  // 006A8571 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A8576 push eax
    c.edx = c.esp + 0x18u;  // 006A8577 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A857B push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006A857C mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006A8586);  // 006A8581 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A8586 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A8589 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006A858D mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006A8596);  // 006A8591 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 006A8596 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A859A push eax
    CallAt(c, 0x001A95E0, 0x006A85A0);  // 006A859B call 0x001A95E0
    c.eax = R32(0x921F94u);  // 006A85A0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006A85A5 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A85AA jz 0x006A85B1
        c.ecx = c.eax + 0x4u;  // 006A85AC lea ecx, [eax+0x04]
        goto loc_006A85B3;  // 006A85AF jmp 0x006A85B3
    }
    c.ecx = 0u;  // 006A85B1 xor ecx, ecx
loc_006A85B3:
    Push(c, 0x815FB0u);  // 006A85B3 push 0x815FB0
    Push(c, c.ecx);  // 006A85B8 push ecx
    c.ecx = R32(c.ecx);  // 006A85B9 mov ecx, [ecx]
    c.eax = c.esp;  // 006A85BB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A85BD mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006A85C1 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A85C8);  // 006A85C3 call 0x0011E750
    c.ecx = R32(c.esp + 0x20u);  // 006A85C8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006A85CC xor eax, eax
    c.esp = c.esp + 0x8u;  // 006A85CE add esp, 0x08
    c.esi = 0u;  // 006A85D1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A85D5 setnle al
    if (c.eax == c.ebx) goto loc_006A86EF;  // 006A85DA jz 0x006A86EF
loc_006A85E0:
    if (c.esi >= c.ecx) {  // 006A85E2 jb 0x006A85F5
        c.eax = c.esi + 0x4u;  // 006A85E4 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006A85E7 push eax
        c.ecx = c.esi + 0x1u;  // 006A85E8 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006A85EB push ecx
        c.ecx = c.esp + 0x18u;  // 006A85EC lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006A85F5);  // 006A85F0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 006A85F5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006A85F9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006A85FC mov eax, [eax]
    Push(c, c.eax);  // 006A85FE push eax
    CallAt(c, R32(0x92289Cu), 0x006A8605);  // 006A85FF call [0x0092289C]
    c.eax = R32(c.esp + 0x1Cu);  // 006A8605 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006A8609 add esp, 0x04
    if (c.esi >= c.eax) {  // 006A860E jb 0x006A8621
        c.ecx = c.esi + 0x4u;  // 006A8610 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006A8613 push ecx
        c.edx = c.esi + 0x1u;  // 006A8614 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006A8617 push edx
        c.ecx = c.esp + 0x18u;  // 006A8618 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006A8621);  // 006A861C call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 006A8621 mov eax, [esp+0x10]
    c.edi = R32(c.eax + c.esi * 4);  // 006A8625 mov edi, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 006A8628 lea eax, [eax+esi*4]
    Push(c, 0xCu);  // 006A862B push 0x0C
    CallAt(c, R32(0x922928u), 0x006A8633);  // 006A862D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A8633 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A8638 jz 0x006A864C
        W32(c.eax, 0x7F5BA0u);  // 006A863A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x699380u);  // 006A8640 mov dword ptr [eax+0x04], 0x699380
        W32(c.eax + 0x8u, c.edi);  // 006A8647 mov [eax+0x08], edi
        goto loc_006A864E;  // 006A864A jmp 0x006A864E
    }
    c.eax = 0u;  // 006A864C xor eax, eax
loc_006A864E:
    Push(c, c.ebx);  // 006A864E push ebx
    Push(c, c.eax);  // 006A864F push eax
    Push(c, c.edi);  // 006A8650 push edi
    Push(c, c.ebx);  // 006A8651 push ebx
    Push(c, c.ebx);  // 006A8652 push ebx
    Push(c, c.ebx);  // 006A8653 push ebx
    CallAt(c, R32(0x922168u), 0x006A865A);  // 006A8654 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 006A865A add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x006A8663);  // 006A865D call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 006A8665 jz 0x006A8670
        Push(c, c.ebx);  // 006A8667 push ebx
        CallAt(c, 0x0011E540, 0x006A866D);  // 006A8668 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 006A866D add esp, 0x04
    }
    if (c.esi == c.ebx) {  // 006A8672 jnz 0x006A86BF
        Push(c, 0x81759Cu);  // 006A8674 push 0x81759C
        c.ecx = c.esp + 0x10u;  // 006A8679 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006A8682);  // 006A867D call 0x0011EB50
        ua = R32(c.esp + 0x18u); ub = c.ebx;
        W8(c.esp + 0x24u, uint8_t(0x2u));  // 006A8686 mov byte ptr [esp+0x24], 0x02
        if (ua <= ub) {  // 006A868B jnbe 0x006A869A
            Push(c, 0x4u);  // 006A868D push 0x04
            Push(c, 0x1u);  // 006A868F push 0x01
            c.ecx = c.esp + 0x18u;  // 006A8691 lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x006A869A);  // 006A8695 call 0x00015A90
        }
        c.ecx = R32(c.esp + 0x10u);  // 006A869A mov ecx, [esp+0x10]
        c.eax = R32(c.ecx);  // 006A869E mov eax, [ecx]
        Push(c, c.ebx);  // 006A86A0 push ebx
        Push(c, c.ebx);  // 006A86A1 push ebx
        Push(c, c.ebx);  // 006A86A2 push ebx
        c.edx = c.esp + 0x18u;  // 006A86A3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006A86A7 push edx
        Push(c, c.eax);  // 006A86A8 push eax
        CallAt(c, R32(0x9221DCu), 0x006A86AF);  // 006A86A9 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A86AF add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 006A86B2 lea ecx, [esp+0x0C]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006A86B6 mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x006A86BF);  // 006A86BA call 0x0011D640
    }
    Push(c, 0x3u);  // 006A86BF push 0x03
    CallAt(c, R32(0x92222Cu), 0x006A86C7);  // 006A86C1 call [0x0092222C]
    c.eax = c.eax + 0x2u;  // 006A86C7 add eax, 0x02
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006A86CA cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006A86CE movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006A86D8);  // 006A86D3 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x1Cu);  // 006A86D8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006A86DC add esp, 0x04
    c.esi = c.esi + 1u;  // 006A86DF inc esi
    c.eax = 0u;  // 006A86E0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A86E4 setl al
    if (c.eax != c.ebx) goto loc_006A85E0;  // 006A86E9 jnz 0x006A85E0
loc_006A86EF:
    c.eax = R32(c.esp + 0x10u);  // 006A86EF mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006A86F5 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 006A86FD jz 0x006A8708
        Push(c, c.eax);  // 006A86FF push eax
        CallAt(c, 0x002F5E10, 0x006A8705);  // 006A8700 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8705 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006A8708 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006A870C pop edi
    c.esi = Pop(c);  // 006A870D pop esi
    W32(c.fs_base, c.ecx);  // 006A870E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A8715 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006A8716 add esp, 0x1C
    return Ret(c);  // 006A8719 ret
}

// BroLvl_omaha_beach_DepotOpel1Damage (006AF0E0): calls the script interface's GScr_GetEntArray ("trigger_opel_dmg_1"), the script interface's GScr_GetEntArray ("depot_opel_1"), BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, the script interface's GScr_IsSentient, ScrCall_ScrSentient_GetTeam, the script interface's GScr_PlaySound ("allies", "vehicle_explode"), the script interface's GScr_SetModel ("p_omaha_opel_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Wait, the script interface's GScr_PlaySound ("smk_ruin_plume_md_a"); in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotOpel1Damage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006AF0E0 push 0xFFFFFFFF
    Push(c, 0x35D82Eu);  // 006AF0E2 push 0x35D82E
    c.eax = R32(c.fs_base);  // 006AF0E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AF0ED push eax
    W32(c.fs_base, c.esp);  // 006AF0EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006AF0F5 sub esp, 0x30
    Push(c, c.ebx);  // 006AF0F8 push ebx
    Push(c, c.ebp);  // 006AF0F9 push ebp
    Push(c, c.esi);  // 006AF0FA push esi
    Push(c, c.edi);  // 006AF0FB push edi
    c.esi = 0u;  // 006AF0FC xor esi, esi
    Push(c, 0x817D24u);  // 006AF0FE push 0x817D24
    c.ecx = c.esp + 0x18u;  // 006AF103 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 006AF107 mov [esp+0x14], esi
    CallAt(c, 0x0011EB50, 0x006AF110);  // 006AF10B call 0x0011EB50
    Push(c, c.esi);  // 006AF110 push esi
    Push(c, c.esi);  // 006AF111 push esi
    Push(c, c.esi);  // 006AF112 push esi
    c.eax = c.esp + 0x20u;  // 006AF113 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AF117 push 0xD786B4C
    Push(c, c.eax);  // 006AF11C push eax
    W32(c.esp + 0x5Cu, c.esi);  // 006AF11D mov [esp+0x5C], esi
    CallAt(c, R32(0x9221C4u), 0x006AF127);  // 006AF121 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006AF127 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AF12A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF12D lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006AF131 mov [esp+0x1C], eax
    W32(c.esp + 0x48u, c.edi);  // 006AF135 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF13E);  // 006AF139 call 0x0011D640
    Push(c, 0x817D14u);  // 006AF13E push 0x817D14
    c.ecx = c.esp + 0x18u;  // 006AF143 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF14C);  // 006AF147 call 0x0011EB50
    Push(c, c.esi);  // 006AF14C push esi
    Push(c, c.esi);  // 006AF14D push esi
    Push(c, c.esi);  // 006AF14E push esi
    c.ecx = c.esp + 0x20u;  // 006AF14F lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AF153 push 0xD786B4C
    Push(c, c.ecx);  // 006AF158 push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 006AF159 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AF167);  // 006AF161 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AF167 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF16A lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006AF16E mov ebp, eax
    W32(c.esp + 0x48u, c.edi);  // 006AF170 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF179);  // 006AF174 call 0x0011D640
    W32(c.esp + 0x14u, c.esi);  // 006AF179 mov [esp+0x14], esi
    c.ecx = c.ecx;  // 006AF17D lea ecx, [ecx]
loc_006AF180:
    c.edx = c.esp + 0x10u;  // 006AF180 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006AF184 push edx
    c.eax = c.esp + 0x18u;  // 006AF185 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006AF189 push eax
    c.eax = 0xCE270885u;  // 006AF18A mov eax, 0xCE270885
    Push(c, c.eax);  // 006AF18F push eax
    Push(c, c.ecx);  // 006AF190 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006AF191 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006AF195 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006AF197 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 006AF19B mov [eax], ecx
    CallAt(c, 0x0045CF40, 0x006AF1A2);  // 006AF19D call 0x0045CF40
    c.edx = R32(c.esp + 0x20u);  // 006AF1A2 mov edx, [esp+0x20]
    Push(c, c.edx);  // 006AF1A6 push edx
    CallAt(c, R32(0x922220u), 0x006AF1AD);  // 006AF1A7 call [0x00922220]
    c.esp = c.esp + 0x14u;  // 006AF1AD add esp, 0x14
    if (c.eax != 0) {  // 006AF1B2 jz 0x006AF1F1
        c.eax = c.esp + 0x20u;  // 006AF1B4 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006AF1B8 push eax
        c.ecx = c.esp + 0x14u;  // 006AF1B9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011B2D0, 0x006AF1C2);  // 006AF1BD call 0x0011B2D0
        Push(c, 0x832084u);  // 006AF1C2 push 0x832084
        Push(c, c.eax);  // 006AF1C7 push eax
        W32(c.esp + 0x50u, 0x2u);  // 006AF1C8 mov dword ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D7C0, 0x006AF1D5);  // 006AF1D0 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006AF1D5 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 006AF1D8 lea ecx, [esp+0x20]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 006AF1DC mov bl, al
        W32(c.esp + 0x48u, c.edi);  // 006AF1DE mov [esp+0x48], edi
        CallAt(c, 0x0011D640, 0x006AF1E7);  // 006AF1E2 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_006AF180;  // 006AF1E9 jz 0x006AF180
        c.ecx = R32(c.esp + 0x14u);  // 006AF1EB mov ecx, [esp+0x14]
        goto loc_006AF208;  // 006AF1EF jmp 0x006AF208
    }
    c.ecx = R32(c.esp + 0x14u);  // 006AF1F1 mov ecx, [esp+0x14]
    c.eax = 0u;  // 006AF1F5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(0x4B0u)) ? 1u : 0u);  // 006AF1FD setnle al
    if (c.eax == 0) goto loc_006AF180;  // 006AF202 jz 0x006AF180
loc_006AF208:
    c.eax = R32(c.esp + 0x54u);  // 006AF208 mov eax, [esp+0x54]
    c.esi = c.esi + c.ecx;  // 006AF20C add esi, ecx
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_006AF180;  // 006AF210 jl 0x006AF180
    Push(c, 0x7F4E40u);  // 006AF216 push 0x7F4E40
    c.ecx = c.esp + 0x18u;  // 006AF21B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF224);  // 006AF21F call 0x0011EB50
    Push(c, 0x0u);  // 006AF224 push 0x00
    Push(c, 0x0u);  // 006AF226 push 0x00
    Push(c, 0x0u);  // 006AF228 push 0x00
    c.ecx = c.esp + 0x20u;  // 006AF22A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AF22E push ecx
    Push(c, c.ebp);  // 006AF22F push ebp
    W32(c.esp + 0x5Cu, 0x3u);  // 006AF230 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221DCu), 0x006AF23E);  // 006AF238 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AF23E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF241 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 006AF245 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF24E);  // 006AF249 call 0x0011D640
    Push(c, 0x817D04u);  // 006AF24E push 0x817D04
    c.ecx = c.esp + 0x18u;  // 006AF253 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF25C);  // 006AF257 call 0x0011EB50
    Push(c, 0x0u);  // 006AF25C push 0x00
    c.edx = c.esp + 0x18u;  // 006AF25E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AF262 push edx
    Push(c, c.ebp);  // 006AF263 push ebp
    W32(c.esp + 0x54u, 0x4u);  // 006AF264 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922548u), 0x006AF272);  // 006AF26C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006AF272 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006AF275 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 006AF279 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF282);  // 006AF27D call 0x0011D640
    c.eax = c.esp + 0x34u;  // 006AF282 lea eax, [esp+0x34]
    Push(c, c.ebp);  // 006AF286 push ebp
    Push(c, c.eax);  // 006AF287 push eax
    CallAt(c, R32(0x922B20u), 0x006AF28E);  // 006AF288 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AF28E mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006AF290 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AF294 mov edx, [eax+0x04]
    Push(c, 0x42A00000u);  // 006AF297 push 0x42A00000
    Push(c, 0x43960000u);  // 006AF29C push 0x43960000
    W32(c.esp + 0x3Cu, c.edx);  // 006AF2A1 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006AF2A5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 006AF2A8 lea ecx, [esp+0x38]
    Push(c, 0x43C80000u);  // 006AF2AC push 0x43C80000
    Push(c, c.ecx);  // 006AF2B1 push ecx
    W32(c.esp + 0x48u, c.eax);  // 006AF2B2 mov [esp+0x48], eax
    CallAt(c, R32(0x922428u), 0x006AF2BC);  // 006AF2B6 call [0x00922428]
    Push(c, 0x427C0000u);  // 006AF2BC push 0x427C0000
    CallAt(c, 0x0011E4F0, 0x006AF2C6);  // 006AF2C1 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006AF2C6 add esp, 0x1C
    Push(c, 0x815A00u);  // 006AF2C9 push 0x815A00
    c.ecx = c.esp + 0x1Cu;  // 006AF2CE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AF2D7);  // 006AF2D2 call 0x0011EB50
    Push(c, 0x0u);  // 006AF2D7 push 0x00
    Push(c, 0x0u);  // 006AF2D9 push 0x00
    Push(c, 0x0u);  // 006AF2DB push 0x00
    c.edx = c.esp + 0x24u;  // 006AF2DD lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AF2E1 push edx
    Push(c, c.ebp);  // 006AF2E2 push ebp
    W32(c.esp + 0x5Cu, 0x5u);  // 006AF2E3 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x006AF2F1);  // 006AF2EB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AF2F1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006AF2F4 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 006AF2F8 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF301);  // 006AF2FC call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006AF301 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006AF305 pop edi
    c.esi = Pop(c);  // 006AF306 pop esi
    c.ebp = Pop(c);  // 006AF307 pop ebp
    W32(c.fs_base, c.ecx);  // 006AF308 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AF30F pop ebx
    c.esp = c.esp + 0x3Cu;  // 006AF310 add esp, 0x3C
    return Ret(c);  // 006AF313 ret
}

// BroLvl_omaha_beach_DepotOpel1Damage_OMAHEACH_6AF320 (006AF320): calls the script interface's GScr_GetEntArray ("trigger_opel_dmg_2"), the script interface's GScr_GetEntArray ("depot_opel_2"), BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, the script interface's GScr_IsSentient, ScrCall_ScrSentient_GetTeam, the script interface's GScr_PlaySound ("allies", "vehicle_explode"), the script interface's GScr_SetModel ("p_omaha_opel_d1"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Wait, the script interface's GScr_PlaySound ("smk_ruin_plume_md_a"); in an SEH frame, its script strings released (the same code as BroLvl_omaha_beach_DepotOpel1Damage, 0x006AF0E0, of OMAHEACH)
void BroLvl_omaha_beach_DepotOpel1Damage_OMAHEACH_6AF320(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006AF320 push 0xFFFFFFFF
    Push(c, 0x35D868u);  // 006AF322 push 0x35D868
    c.eax = R32(c.fs_base);  // 006AF327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AF32D push eax
    W32(c.fs_base, c.esp);  // 006AF32E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006AF335 sub esp, 0x30
    Push(c, c.ebx);  // 006AF338 push ebx
    Push(c, c.ebp);  // 006AF339 push ebp
    Push(c, c.esi);  // 006AF33A push esi
    Push(c, c.edi);  // 006AF33B push edi
    c.esi = 0u;  // 006AF33C xor esi, esi
    Push(c, 0x817D48u);  // 006AF33E push 0x817D48
    c.ecx = c.esp + 0x18u;  // 006AF343 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 006AF347 mov [esp+0x14], esi
    CallAt(c, 0x0011EB50, 0x006AF350);  // 006AF34B call 0x0011EB50
    Push(c, c.esi);  // 006AF350 push esi
    Push(c, c.esi);  // 006AF351 push esi
    Push(c, c.esi);  // 006AF352 push esi
    c.eax = c.esp + 0x20u;  // 006AF353 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AF357 push 0xD786B4C
    Push(c, c.eax);  // 006AF35C push eax
    W32(c.esp + 0x5Cu, c.esi);  // 006AF35D mov [esp+0x5C], esi
    CallAt(c, R32(0x9221C4u), 0x006AF367);  // 006AF361 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006AF367 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AF36A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF36D lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006AF371 mov [esp+0x1C], eax
    W32(c.esp + 0x48u, c.edi);  // 006AF375 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF37E);  // 006AF379 call 0x0011D640
    Push(c, 0x817D38u);  // 006AF37E push 0x817D38
    c.ecx = c.esp + 0x18u;  // 006AF383 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF38C);  // 006AF387 call 0x0011EB50
    Push(c, c.esi);  // 006AF38C push esi
    Push(c, c.esi);  // 006AF38D push esi
    Push(c, c.esi);  // 006AF38E push esi
    c.ecx = c.esp + 0x20u;  // 006AF38F lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006AF393 push 0xD786B4C
    Push(c, c.ecx);  // 006AF398 push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 006AF399 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AF3A7);  // 006AF3A1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AF3A7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF3AA lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006AF3AE mov ebp, eax
    W32(c.esp + 0x48u, c.edi);  // 006AF3B0 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF3B9);  // 006AF3B4 call 0x0011D640
    W32(c.esp + 0x14u, c.esi);  // 006AF3B9 mov [esp+0x14], esi
    c.ecx = c.ecx;  // 006AF3BD lea ecx, [ecx]
loc_006AF3C0:
    c.edx = c.esp + 0x10u;  // 006AF3C0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006AF3C4 push edx
    c.eax = c.esp + 0x18u;  // 006AF3C5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006AF3C9 push eax
    c.eax = 0xCE270885u;  // 006AF3CA mov eax, 0xCE270885
    Push(c, c.eax);  // 006AF3CF push eax
    Push(c, c.ecx);  // 006AF3D0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006AF3D1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006AF3D5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006AF3D7 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 006AF3DB mov [eax], ecx
    CallAt(c, 0x0045CF40, 0x006AF3E2);  // 006AF3DD call 0x0045CF40
    c.edx = R32(c.esp + 0x20u);  // 006AF3E2 mov edx, [esp+0x20]
    Push(c, c.edx);  // 006AF3E6 push edx
    CallAt(c, R32(0x922220u), 0x006AF3ED);  // 006AF3E7 call [0x00922220]
    c.esp = c.esp + 0x14u;  // 006AF3ED add esp, 0x14
    if (c.eax != 0) {  // 006AF3F2 jz 0x006AF431
        c.eax = c.esp + 0x20u;  // 006AF3F4 lea eax, [esp+0x20]
        Push(c, c.eax);  // 006AF3F8 push eax
        c.ecx = c.esp + 0x14u;  // 006AF3F9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011B2D0, 0x006AF402);  // 006AF3FD call 0x0011B2D0
        Push(c, 0x832084u);  // 006AF402 push 0x832084
        Push(c, c.eax);  // 006AF407 push eax
        W32(c.esp + 0x50u, 0x2u);  // 006AF408 mov dword ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D7C0, 0x006AF415);  // 006AF410 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006AF415 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 006AF418 lea ecx, [esp+0x20]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 006AF41C mov bl, al
        W32(c.esp + 0x48u, c.edi);  // 006AF41E mov [esp+0x48], edi
        CallAt(c, 0x0011D640, 0x006AF427);  // 006AF422 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_006AF3C0;  // 006AF429 jz 0x006AF3C0
        c.ecx = R32(c.esp + 0x14u);  // 006AF42B mov ecx, [esp+0x14]
        goto loc_006AF448;  // 006AF42F jmp 0x006AF448
    }
    c.ecx = R32(c.esp + 0x14u);  // 006AF431 mov ecx, [esp+0x14]
    c.eax = 0u;  // 006AF435 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(0x4B0u)) ? 1u : 0u);  // 006AF43D setnle al
    if (c.eax == 0) goto loc_006AF3C0;  // 006AF442 jz 0x006AF3C0
loc_006AF448:
    c.eax = R32(c.esp + 0x54u);  // 006AF448 mov eax, [esp+0x54]
    c.esi = c.esi + c.ecx;  // 006AF44C add esi, ecx
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_006AF3C0;  // 006AF450 jl 0x006AF3C0
    Push(c, 0x7F4E40u);  // 006AF456 push 0x7F4E40
    c.ecx = c.esp + 0x18u;  // 006AF45B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF464);  // 006AF45F call 0x0011EB50
    Push(c, 0x0u);  // 006AF464 push 0x00
    Push(c, 0x0u);  // 006AF466 push 0x00
    Push(c, 0x0u);  // 006AF468 push 0x00
    c.ecx = c.esp + 0x20u;  // 006AF46A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AF46E push ecx
    Push(c, c.ebp);  // 006AF46F push ebp
    W32(c.esp + 0x5Cu, 0x3u);  // 006AF470 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221DCu), 0x006AF47E);  // 006AF478 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AF47E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006AF481 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 006AF485 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF48E);  // 006AF489 call 0x0011D640
    Push(c, 0x817D04u);  // 006AF48E push 0x817D04
    c.ecx = c.esp + 0x18u;  // 006AF493 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AF49C);  // 006AF497 call 0x0011EB50
    Push(c, 0x0u);  // 006AF49C push 0x00
    c.edx = c.esp + 0x18u;  // 006AF49E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AF4A2 push edx
    Push(c, c.ebp);  // 006AF4A3 push ebp
    W32(c.esp + 0x54u, 0x4u);  // 006AF4A4 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922548u), 0x006AF4B2);  // 006AF4AC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006AF4B2 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006AF4B5 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 006AF4B9 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF4C2);  // 006AF4BD call 0x0011D640
    c.eax = c.esp + 0x34u;  // 006AF4C2 lea eax, [esp+0x34]
    Push(c, c.ebp);  // 006AF4C6 push ebp
    Push(c, c.eax);  // 006AF4C7 push eax
    CallAt(c, R32(0x922B20u), 0x006AF4CE);  // 006AF4C8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AF4CE mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006AF4D0 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AF4D4 mov edx, [eax+0x04]
    Push(c, 0x42A00000u);  // 006AF4D7 push 0x42A00000
    Push(c, 0x43960000u);  // 006AF4DC push 0x43960000
    W32(c.esp + 0x3Cu, c.edx);  // 006AF4E1 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 006AF4E5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 006AF4E8 lea ecx, [esp+0x38]
    Push(c, 0x43C80000u);  // 006AF4EC push 0x43C80000
    Push(c, c.ecx);  // 006AF4F1 push ecx
    W32(c.esp + 0x48u, c.eax);  // 006AF4F2 mov [esp+0x48], eax
    CallAt(c, R32(0x922428u), 0x006AF4FC);  // 006AF4F6 call [0x00922428]
    Push(c, 0x427C0000u);  // 006AF4FC push 0x427C0000
    CallAt(c, 0x0011E4F0, 0x006AF506);  // 006AF501 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006AF506 add esp, 0x1C
    Push(c, 0x815A00u);  // 006AF509 push 0x815A00
    c.ecx = c.esp + 0x1Cu;  // 006AF50E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AF517);  // 006AF512 call 0x0011EB50
    Push(c, 0x0u);  // 006AF517 push 0x00
    Push(c, 0x0u);  // 006AF519 push 0x00
    Push(c, 0x0u);  // 006AF51B push 0x00
    c.edx = c.esp + 0x24u;  // 006AF51D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AF521 push edx
    Push(c, c.ebp);  // 006AF522 push ebp
    W32(c.esp + 0x5Cu, 0x5u);  // 006AF523 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x006AF531);  // 006AF52B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AF531 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006AF534 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 006AF538 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x006AF541);  // 006AF53C call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 006AF541 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 006AF545 pop edi
    c.esi = Pop(c);  // 006AF546 pop esi
    c.ebp = Pop(c);  // 006AF547 pop ebp
    W32(c.fs_base, c.ecx);  // 006AF548 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AF54F pop ebx
    c.esp = c.esp + 0x3Cu;  // 006AF550 add esp, 0x3C
    return Ret(c);  // 006AF553 ret
}

// BroLvl_omaheach_ScrWait_NotifyName_DynArray_Resize_higgins_blow (006AFE80): calls ScrWait_NotifyName ("higgins_blow"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, DynArray_Resize, the script interface's GScr_DisconnectPaths, DynArray_Resize, the script interface's GScr_Vehicle_Kill, DynArray_Resize, Scr_StartThreadFunctor1
void BroLvl_omaheach_ScrWait_NotifyName_DynArray_Resize_higgins_blow(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006AFE80 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8CCu);  // 006AFE85 mov ecx, [eax+0x8CC]
    c.esp = c.esp - 0x1Cu;  // 006AFE8B sub esp, 0x1C
    c.edx = 0u;  // 006AFE8E xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 006AFE92 setnle dl
    Push(c, c.ebx);  // 006AFE95 push ebx
    Push(c, c.ebp);  // 006AFE96 push ebp
    Push(c, c.esi);  // 006AFE97 push esi
    Push(c, c.edi);  // 006AFE98 push edi
    c.ecx = c.edx;  // 006AFE99 mov ecx, edx
    if (c.ecx == 0) goto loc_006B0060;  // 006AFE9D jz 0x006B0060
    c.edi = 0u;  // 006AFEA3 xor edi, edi
    c.esi = 0x1u;  // 006AFEA5 mov esi, 0x01
    c.ebx = c.ebx;  // 006AFEAA lea ebx, [ebx]
loc_006AFEB0:
    c.eax = R32(c.eax + 0x4u);  // 006AFEB0 mov eax, [eax+0x04]
    Push(c, 0x8169ACu);  // 006AFEB3 push 0x8169AC
    Push(c, c.ecx);  // 006AFEB8 push ecx
    c.ecx = c.esp;  // 006AFEB9 mov ecx, esp
    W32(c.ecx, c.eax);  // 006AFEBB mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006AFEC2);  // 006AFEBD call 0x0011E750
    c.eax = R32(0x921F94u);  // 006AFEC2 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA18u);  // 006AFEC7 mov ecx, [eax+0xA18]
    c.esp = c.esp + 0x8u;  // 006AFECD add esp, 0x08
    c.ecx = c.ecx - 1u;  // 006AFED0 dec ecx
    W32(c.eax + 0xA18u, c.ecx);  // 006AFED1 mov [eax+0xA18], ecx
    c.ebx = R32(0x921F94u);  // 006AFED7 mov ebx, [0x00921F94]
    c.eax = R32(c.ebx + 0x8CCu);  // 006AFEDD mov eax, [ebx+0x8CC]
    c.ebx = c.ebx + 0x8C4u;  // 006AFEE3 add ebx, 0x8C4
    c.ebp = c.esi - 0x1u;  // 006AFEE9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 006AFEEE jb 0x006AFEFC
        c.ecx = c.esi + 0x3u;  // 006AFEF0 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006AFEF3 push ecx
        Push(c, c.esi);  // 006AFEF4 push esi
        c.ecx = c.ebx;  // 006AFEF5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006AFEFC);  // 006AFEF7 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 006AFEFC mov ebx, [ebx]
    c.edx = R32(c.ebx + c.edi * 1);  // 006AFEFE mov edx, [ebx+edi*1]
    c.ebx = c.ebx + c.edi;  // 006AFF01 add ebx, edi
    Push(c, c.edx);  // 006AFF03 push edx
    c.eax = c.esp + 0x24u;  // 006AFF04 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006AFF08 push eax
    CallAt(c, R32(0x922B20u), 0x006AFF0F);  // 006AFF09 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AFF0F mov ecx, [eax]
    c.ebx = R32(0x921F94u);  // 006AFF11 mov ebx, [0x00921F94]
    W32(c.esp + 0x1Cu, c.ecx);  // 006AFF17 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AFF1B mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 006AFF1E mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 006AFF22 mov eax, [eax+0x08]
    c.ebx = c.ebx + 0x8C4u;  // 006AFF25 add ebx, 0x8C4
    W32(c.esp + 0x24u, c.eax);  // 006AFF2B mov [esp+0x24], eax
    c.eax = R32(c.ebx + 0x8u);  // 006AFF2F mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 006AFF32 add esp, 0x08
    if (c.ebp >= c.eax) {  // 006AFF37 jb 0x006AFF45
        c.ecx = c.esi + 0x3u;  // 006AFF39 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006AFF3C push ecx
        Push(c, c.esi);  // 006AFF3D push esi
        c.ecx = c.ebx;  // 006AFF3E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006AFF45);  // 006AFF40 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006AFF45 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 006AFF47 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006AFF4A add eax, edi
    Push(c, c.edx);  // 006AFF4C push edx
    CallAt(c, R32(0x922B90u), 0x006AFF53);  // 006AFF4D call [0x00922B90]
    c.ebx = R32(0x921F94u);  // 006AFF53 mov ebx, [0x00921F94]
    c.eax = c.eax + 0x64u;  // 006AFF59 add eax, 0x64
    c.ebx = c.ebx + 0x8C4u;  // 006AFF5C add ebx, 0x8C4
    W32(c.esp + 0x14u, c.eax);  // 006AFF62 mov [esp+0x14], eax
    c.eax = R32(c.ebx + 0x8u);  // 006AFF66 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x4u;  // 006AFF69 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006AFF6E jb 0x006AFF7C
        c.eax = c.esi + 0x3u;  // 006AFF70 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006AFF73 push eax
        Push(c, c.esi);  // 006AFF74 push esi
        c.ecx = c.ebx;  // 006AFF75 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006AFF7C);  // 006AFF77 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006AFF7C mov eax, [ebx]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 006AFF7E cvtsi2ss xmm0, [esp+0x10]
    c.edx = R32(c.eax + c.edi * 1);  // 006AFF84 mov edx, [eax+edi*1]
    c.ecx = c.esp + 0x14u;  // 006AFF87 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006AFF8B push ecx
    c.eax = c.eax + c.edi;  // 006AFF8C add eax, edi
    Push(c, c.ecx);  // 006AFF8E push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 006AFF8F movss [esp], xmm0
    Push(c, c.edx);  // 006AFF94 push edx
    CallAt(c, R32(0x922558u), 0x006AFF9B);  // 006AFF95 call [0x00922558]
    c.ebx = R32(0x921F94u);  // 006AFF9B mov ebx, [0x00921F94]
    c.eax = R32(c.ebx + 0x8CCu);  // 006AFFA1 mov eax, [ebx+0x8CC]
    c.ebx = c.ebx + 0x8C4u;  // 006AFFA7 add ebx, 0x8C4
    c.esp = c.esp + 0xCu;  // 006AFFAD add esp, 0x0C
    if (c.ebp >= c.eax) {  // 006AFFB2 jb 0x006AFFC0
        c.eax = c.esi + 0x3u;  // 006AFFB4 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006AFFB7 push eax
        Push(c, c.esi);  // 006AFFB8 push esi
        c.ecx = c.ebx;  // 006AFFB9 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006AFFC0);  // 006AFFBB call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006AFFC0 mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 006AFFC2 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006AFFC5 add eax, edi
    Push(c, c.ecx);  // 006AFFC7 push ecx
    CallAt(c, R32(0x922570u), 0x006AFFCE);  // 006AFFC8 call [0x00922570]
    c.ebx = R32(0x921F94u);  // 006AFFCE mov ebx, [0x00921F94]
    c.eax = R32(c.ebx + 0x8CCu);  // 006AFFD4 mov eax, [ebx+0x8CC]
    c.ebx = c.ebx + 0x8C4u;  // 006AFFDA add ebx, 0x8C4
    c.esp = c.esp + 0x4u;  // 006AFFE0 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006AFFE5 jb 0x006AFFF3
        c.edx = c.esi + 0x3u;  // 006AFFE7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006AFFEA push edx
        Push(c, c.esi);  // 006AFFEB push esi
        c.ecx = c.ebx;  // 006AFFEC mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006AFFF3);  // 006AFFEE call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006AFFF3 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 006AFFF5 add eax, edi
    c.eax = R32(c.eax);  // 006AFFF7 mov eax, [eax]
    Push(c, c.eax);  // 006AFFF9 push eax
    CallAt(c, R32(0x92289Cu), 0x006B0000);  // 006AFFFA call [0x0092289C]
    c.ebx = R32(0x921F94u);  // 006B0000 mov ebx, [0x00921F94]
    c.eax = R32(c.ebx + 0x8CCu);  // 006B0006 mov eax, [ebx+0x8CC]
    c.ebx = c.ebx + 0x8C4u;  // 006B000C add ebx, 0x8C4
    c.esp = c.esp + 0x4u;  // 006B0012 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006B0017 jb 0x006B0025
        c.ecx = c.esi + 0x3u;  // 006B0019 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 006B001C push ecx
        Push(c, c.esi);  // 006B001D push esi
        c.ecx = c.ebx;  // 006B001E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006B0025);  // 006B0020 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006B0025 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 006B0027 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 006B002A push ecx
    c.ecx = c.esp;  // 006B002B mov ecx, esp
    Push(c, 0x699380u);  // 006B002D push 0x699380
    Push(c, 0x0u);  // 006B0032 push 0x00
    Push(c, 0x0u);  // 006B0034 push 0x00
    c.eax = c.eax + c.edi;  // 006B0036 add eax, edi
    Push(c, 0x0u);  // 006B0038 push 0x00
    Push(c, 0x0u);  // 006B003A push 0x00
    W32(c.ecx, c.edx);  // 006B003C mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006B0043);  // 006B003E call 0x0011A910
    c.eax = R32(0x921F94u);  // 006B0043 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x8CCu);  // 006B0048 mov edx, [eax+0x8CC]
    c.esp = c.esp + 0x18u;  // 006B004E add esp, 0x18
    c.esi = c.esi + 1u;  // 006B0051 inc esi
    c.ecx = c.esi - 0x1u;  // 006B0052 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006B0055 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_006AFEB0;  // 006B005A jl 0x006AFEB0
loc_006B0060:
    c.edi = Pop(c);  // 006B0060 pop edi
    c.esi = Pop(c);  // 006B0061 pop esi
    c.ebp = Pop(c);  // 006B0062 pop ebp
    c.ebx = Pop(c);  // 006B0063 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006B0064 add esp, 0x1C
    return Ret(c);  // 006B0067 ret
}

// BroLvl_omaheach_beach_SpawnGroup_beach_guy (006B0D00): calls BroLvl_omaha_beach_SpawnGroup ("beach_guy"), BroLvl_omaha_beach_SpawnGroup ("hill_guy_start"), BroLvl_omaha_beach_SpawnGroup ("beach_drone2_start"), BroLvl_omaha_beach_SpawnGroup ("bend_start"), BroLvl_omaha_beach_SpawnGroup ("beach_mg1"), BroLvl_omaha_beach_SpawnGroup ("jcauto9658")
void BroLvl_omaheach_beach_SpawnGroup_beach_guy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 006B0D00 push ecx
    c.eax = R32(0x921F94u);  // 006B0D01 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.esi);  // 006B0D08 push esi
    if (ua != 0) {  // 006B0D09 jz 0x006B0D10
        c.esi = c.eax + 0x4u;  // 006B0D0B lea esi, [eax+0x04]
        goto loc_006B0D12;  // 006B0D0E jmp 0x006B0D12
    }
    c.esi = 0u;  // 006B0D10 xor esi, esi
loc_006B0D12:
    Push(c, c.ecx);  // 006B0D12 push ecx
    c.eax = c.esp;  // 006B0D13 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0D15 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x1u));  // 006B0D19 mov byte ptr [eax], 0x01
    c.eax = 0xD786B4Cu;  // 006B0D1C mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0D21 push eax
    Push(c, c.ecx);  // 006B0D22 push ecx
    c.ecx = c.esp;  // 006B0D23 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0D25 mov [esp+0x10], esp
    Push(c, 0x817ED0u);  // 006B0D29 push 0x817ED0
    CallAt(c, 0x0011EB50, 0x006B0D33);  // 006B0D2E call 0x0011EB50
    Push(c, c.ecx);  // 006B0D33 push ecx
    c.ecx = R32(c.esi);  // 006B0D34 mov ecx, [esi]
    c.eax = c.esp;  // 006B0D36 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0D38 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0D3C mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0D43);  // 006B0D3E call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0D43 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0D48 add esp, 0x10
    if (c.eax != 0) {  // 006B0D4D jz 0x006B0D54
        c.esi = c.eax + 0x4u;  // 006B0D4F lea esi, [eax+0x04]
        goto loc_006B0D56;  // 006B0D52 jmp 0x006B0D56
    }
    c.esi = 0u;  // 006B0D54 xor esi, esi
loc_006B0D56:
    Push(c, c.ecx);  // 006B0D56 push ecx
    c.eax = c.esp;  // 006B0D57 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0D59 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0D5D mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0D60 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0D65 push eax
    Push(c, c.ecx);  // 006B0D66 push ecx
    c.ecx = c.esp;  // 006B0D67 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0D69 mov [esp+0x10], esp
    Push(c, 0x817EC0u);  // 006B0D6D push 0x817EC0
    CallAt(c, 0x0011EB50, 0x006B0D77);  // 006B0D72 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B0D77 mov edx, [esi]
    Push(c, c.ecx);  // 006B0D79 push ecx
    c.eax = c.esp;  // 006B0D7A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0D7C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B0D80 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B0D87);  // 006B0D82 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0D87 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0D8C add esp, 0x10
    if (c.eax != 0) {  // 006B0D91 jz 0x006B0D98
        c.esi = c.eax + 0x4u;  // 006B0D93 lea esi, [eax+0x04]
        goto loc_006B0D9A;  // 006B0D96 jmp 0x006B0D9A
    }
    c.esi = 0u;  // 006B0D98 xor esi, esi
loc_006B0D9A:
    Push(c, c.ecx);  // 006B0D9A push ecx
    c.eax = c.esp;  // 006B0D9B mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0D9D mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0DA1 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0DA4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0DA9 push eax
    Push(c, c.ecx);  // 006B0DAA push ecx
    c.ecx = c.esp;  // 006B0DAB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0DAD mov [esp+0x10], esp
    Push(c, 0x817EACu);  // 006B0DB1 push 0x817EAC
    CallAt(c, 0x0011EB50, 0x006B0DBB);  // 006B0DB6 call 0x0011EB50
    Push(c, c.ecx);  // 006B0DBB push ecx
    c.ecx = R32(c.esi);  // 006B0DBC mov ecx, [esi]
    c.eax = c.esp;  // 006B0DBE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0DC0 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0DC4 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0DCB);  // 006B0DC6 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0DCB mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0DD0 add esp, 0x10
    if (c.eax != 0) {  // 006B0DD5 jz 0x006B0DDC
        c.esi = c.eax + 0x4u;  // 006B0DD7 lea esi, [eax+0x04]
        goto loc_006B0DDE;  // 006B0DDA jmp 0x006B0DDE
    }
    c.esi = 0u;  // 006B0DDC xor esi, esi
loc_006B0DDE:
    Push(c, c.ecx);  // 006B0DDE push ecx
    c.eax = c.esp;  // 006B0DDF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0DE1 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0DE5 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0DE8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0DED push eax
    Push(c, c.ecx);  // 006B0DEE push ecx
    c.ecx = c.esp;  // 006B0DEF mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0DF1 mov [esp+0x10], esp
    Push(c, 0x817EA0u);  // 006B0DF5 push 0x817EA0
    CallAt(c, 0x0011EB50, 0x006B0DFF);  // 006B0DFA call 0x0011EB50
    c.edx = R32(c.esi);  // 006B0DFF mov edx, [esi]
    Push(c, c.ecx);  // 006B0E01 push ecx
    c.eax = c.esp;  // 006B0E02 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0E04 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B0E08 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B0E0F);  // 006B0E0A call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0E0F mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0E14 add esp, 0x10
    if (c.eax != 0) {  // 006B0E19 jz 0x006B0E20
        c.esi = c.eax + 0x4u;  // 006B0E1B lea esi, [eax+0x04]
        goto loc_006B0E22;  // 006B0E1E jmp 0x006B0E22
    }
    c.esi = 0u;  // 006B0E20 xor esi, esi
loc_006B0E22:
    Push(c, c.ecx);  // 006B0E22 push ecx
    c.eax = c.esp;  // 006B0E23 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0E25 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0E29 mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0E2C mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0E31 push eax
    Push(c, c.ecx);  // 006B0E32 push ecx
    c.ecx = c.esp;  // 006B0E33 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0E35 mov [esp+0x10], esp
    Push(c, 0x817E94u);  // 006B0E39 push 0x817E94
    CallAt(c, 0x0011EB50, 0x006B0E43);  // 006B0E3E call 0x0011EB50
    Push(c, c.ecx);  // 006B0E43 push ecx
    c.ecx = R32(c.esi);  // 006B0E44 mov ecx, [esi]
    c.eax = c.esp;  // 006B0E46 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0E48 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0E4C mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B0E53);  // 006B0E4E call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B0E53 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B0E58 add esp, 0x10
    if (c.eax != 0) {  // 006B0E5D jz 0x006B0E64
        c.esi = c.eax + 0x4u;  // 006B0E5F lea esi, [eax+0x04]
        goto loc_006B0E66;  // 006B0E62 jmp 0x006B0E66
    }
    c.esi = 0u;  // 006B0E64 xor esi, esi
loc_006B0E66:
    Push(c, c.ecx);  // 006B0E66 push ecx
    c.eax = c.esp;  // 006B0E67 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006B0E69 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 006B0E6D mov byte ptr [eax], 0x00
    c.eax = 0xD786B4Cu;  // 006B0E70 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B0E75 push eax
    Push(c, c.ecx);  // 006B0E76 push ecx
    c.ecx = c.esp;  // 006B0E77 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006B0E79 mov [esp+0x10], esp
    Push(c, 0x817E88u);  // 006B0E7D push 0x817E88
    CallAt(c, 0x0011EB50, 0x006B0E87);  // 006B0E82 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B0E87 mov edx, [esi]
    Push(c, c.ecx);  // 006B0E89 push ecx
    c.eax = c.esp;  // 006B0E8A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0E8C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006B0E90 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B0E97);  // 006B0E92 call 0x006A8FA0
    c.esp = c.esp + 0x10u;  // 006B0E97 add esp, 0x10
    c.esi = Pop(c);  // 006B0E9A pop esi
    c.ecx = Pop(c);  // 006B0E9B pop ecx
    return Ret(c);  // 006B0E9C ret
}

// BroLvl_omaha_beach_Event11RescueSquad (006B2D40): calls the script interface's GScr_GetEntArray ("church_save"), ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_GetEntArray ("tank_crew"), BroScr_ArrayThread, Scr_Wait, Scr_GetEntArray ("tank_chasers"), DynArray_Resize, the script interface's GScr_IsSentient, Scr_Wait, Scr_Free (3 times); sets to 1 the bytes +0x38, +0x38, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event11RescueSquad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B2D40 push 0xFFFFFFFF
    Push(c, 0x35DC03u);  // 006B2D42 push 0x35DC03
    c.eax = R32(c.fs_base);  // 006B2D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B2D4D push eax
    W32(c.fs_base, c.esp);  // 006B2D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006B2D55 sub esp, 0x20
    Push(c, c.ebx);  // 006B2D58 push ebx
    Push(c, c.ebp);  // 006B2D59 push ebp
    Push(c, c.esi);  // 006B2D5A push esi
    Push(c, c.edi);  // 006B2D5B push edi
    Push(c, 0x818288u);  // 006B2D5C push 0x818288
    c.ecx = c.esp + 0x14u;  // 006B2D61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2D6A);  // 006B2D65 call 0x0011EB50
    c.edi = 0u;  // 006B2D6A xor edi, edi
    Push(c, c.edi);  // 006B2D6C push edi
    Push(c, c.edi);  // 006B2D6D push edi
    Push(c, c.edi);  // 006B2D6E push edi
    c.eax = c.esp + 0x1Cu;  // 006B2D6F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B2D73 push 0xD786B4C
    Push(c, c.eax);  // 006B2D78 push eax
    W32(c.esp + 0x4Cu, c.edi);  // 006B2D79 mov [esp+0x4C], edi
    CallAt(c, R32(0x9221C4u), 0x006B2D83);  // 006B2D7D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2D83 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2D86 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B2D8A mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006B2D8C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B2D99);  // 006B2D94 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B2D99 push 0x83AA58
    Push(c, c.ecx);  // 006B2D9E push ecx
    c.eax = c.esp;  // 006B2D9F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2DA1 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B2DA5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B2DAC);  // 006B2DA7 call 0x0011E750
    Push(c, 0x818264u);  // 006B2DAC push 0x818264
    CallAt(c, 0x0052CD50, 0x006B2DB6);  // 006B2DB1 call 0x0052CD50
    c.esp = c.esp + 0xCu;  // 006B2DB6 add esp, 0x0C
    W32(c.esp + 0x24u, c.edi);  // 006B2DB9 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006B2DBD mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 006B2DC1 mov [esp+0x2C], edi
    Push(c, 0x818258u);  // 006B2DC5 push 0x818258
    c.ecx = c.esp + 0x14u;  // 006B2DCA lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0x1u);  // 006B2DCE mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x006B2DDB);  // 006B2DD6 call 0x0011EB50
    Push(c, c.edi);  // 006B2DDB push edi
    c.ecx = c.esp + 0x28u;  // 006B2DDC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B2DE0 push ecx
    c.eax = 0xD786B4Cu;  // 006B2DE1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B2DE6 push eax
    c.edx = c.esp + 0x1Cu;  // 006B2DE7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B2DEB push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006B2DEC mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x006B2DF6);  // 006B2DF1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B2DF6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B2DF9 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006B2DFD mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x006B2E07);  // 006B2E02 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B2E07 mov ecx, [0x00921F94]
    c.eax = R32(c.esp + 0x2Cu);  // 006B2E0D mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 006B2E11 push ecx
    W32(c.ecx + 0x880u, c.eax);  // 006B2E12 mov [ecx+0x880], eax
    c.eax = c.esp;  // 006B2E18 mov eax, esp
    c.edx = c.esp + 0x28u;  // 006B2E1A lea edx, [esp+0x28]
    W32(c.esp + 0x18u, c.esp);  // 006B2E1E mov [esp+0x18], esp
    Push(c, c.edx);  // 006B2E22 push edx
    W32(c.eax, 0x6A4230u);  // 006B2E23 mov dword ptr [eax], 0x6A4230
    CallAt(c, 0x001A75D0, 0x006B2E2E);  // 006B2E29 call 0x001A75D0
    Push(c, 0x3DCCCCCDu);  // 006B2E2E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006B2E38);  // 006B2E33 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006B2E38 add esp, 0x0C
    c.ebx = 0x2D36ED4Eu;  // 006B2E3B mov ebx, 0x2D36ED4E
loc_006B2E40:
    W32(c.esp + 0x18u, c.edi);  // 006B2E40 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006B2E44 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006B2E48 mov [esp+0x20], edi
    Push(c, 0x818248u);  // 006B2E4C push 0x818248
    c.ecx = c.esp + 0x18u;  // 006B2E51 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006B2E55 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x006B2E5F);  // 006B2E5A call 0x0011EB50
    Push(c, c.edi);  // 006B2E5F push edi
    c.eax = c.esp + 0x1Cu;  // 006B2E60 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B2E64 push eax
    c.ecx = c.esp + 0x1Cu;  // 006B2E65 lea ecx, [esp+0x1C]
    Push(c, c.ebx);  // 006B2E69 push ebx
    Push(c, c.ecx);  // 006B2E6A push ecx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 006B2E6B mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x006B2E75);  // 006B2E70 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B2E75 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B2E78 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006B2E7C mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x006B2E86);  // 006B2E81 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006B2E86 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006B2E8A xor ecx, ecx
    c.ebp = 0u;  // 006B2E8C xor ebp, ebp
    c.esi = 0u;  // 006B2E8E xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006B2E92 setnle cl
    if (c.ecx == c.edi) goto loc_006B2F0D;  // 006B2E97 jz 0x006B2F0D
    c.esp = c.esp;  // 006B2E99 lea esp, [esp]
loc_006B2EA0:
    if (c.esi >= c.eax) {  // 006B2EA2 jb 0x006B2EB5
        c.eax = c.esi + 0x1u;  // 006B2EA4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006B2EA7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006B2EAA push ecx
        Push(c, c.eax);  // 006B2EAB push eax
        c.ecx = c.esp + 0x20u;  // 006B2EAC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x006B2EB5);  // 006B2EB0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x18u);  // 006B2EB5 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 006B2EB9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006B2EBC mov eax, [eax]
    Push(c, c.eax);  // 006B2EBE push eax
    CallAt(c, R32(0x922220u), 0x006B2EC5);  // 006B2EBF call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006B2EC5 add esp, 0x04
    if (c.eax != 0) {  // 006B2ECA jz 0x006B2ECD
        c.ebp = c.ebp + 1u;  // 006B2ECC inc ebp
    }
    c.eax = R32(c.esp + 0x20u);  // 006B2ECD mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 006B2ED1 inc esi
    c.ecx = 0u;  // 006B2ED2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B2ED6 setl cl
    if (c.ecx != c.edi) goto loc_006B2EA0;  // 006B2EDB jnz 0x006B2EA0
    if (c.ebp == c.edi) goto loc_006B2F0D;  // 006B2EDF jz 0x006B2F0D
    Push(c, 0x3F800000u);  // 006B2EE1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B2EEB);  // 006B2EE6 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 006B2EEB mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006B2EEF add esp, 0x04
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006B2EF4 mov byte ptr [esp+0x38], 0x01
    if (ua == ub) goto loc_006B2E40;  // 006B2EF9 jz 0x006B2E40
    Push(c, c.eax);  // 006B2EFF push eax
    CallAt(c, 0x002F5E10, 0x006B2F05);  // 006B2F00 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006B2F05 add esp, 0x04
    goto loc_006B2E40;  // 006B2F08 jmp 0x006B2E40
loc_006B2F0D:
    c.eax = R32(c.esp + 0x18u);  // 006B2F0D mov eax, [esp+0x18]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006B2F13 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 006B2F18 jz 0x006B2F23
        Push(c, c.eax);  // 006B2F1A push eax
        CallAt(c, 0x002F5E10, 0x006B2F20);  // 006B2F1B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2F20 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 006B2F23 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006B2F29 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 006B2F31 jz 0x006B2F3C
        Push(c, c.eax);  // 006B2F33 push eax
        CallAt(c, 0x002F5E10, 0x006B2F39);  // 006B2F34 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2F39 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 006B2F3C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006B2F40 pop edi
    c.esi = Pop(c);  // 006B2F41 pop esi
    c.ebp = Pop(c);  // 006B2F42 pop ebp
    W32(c.fs_base, c.ecx);  // 006B2F43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B2F4A pop ebx
    c.esp = c.esp + 0x2Cu;  // 006B2F4B add esp, 0x2C
    return Ret(c);  // 006B2F4E ret
}

// BroLvl_omaha_beach_FirstDoorKick (006BCEC0): calls the script interface's GScr_GetEntArray ("first_door_trigger"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_omaha_beach_Event7KickMetalDoor ("door_kick_node", "first_door"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_omaheach_SetGoalNodeByTargetname ("chain_after_kick_2"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_ENE_06_Germans"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xDA522777, 0x3FC00000, 0x3F4CCCCD); threads of BroLvl_omaha_beach_HoleGuys, BroLvl_omaha_beach_StaircaseGuys, BroLvl_omaha_beach_TrenchGuys; in an SEH frame, its script strings released
void BroLvl_omaha_beach_FirstDoorKick(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006BCEC0 push 0xFFFFFFFF
    Push(c, 0x35E6E7u);  // 006BCEC2 push 0x35E6E7
    c.eax = R32(c.fs_base);  // 006BCEC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BCECD push eax
    W32(c.fs_base, c.esp);  // 006BCECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006BCED5 sub esp, 0x18
    Push(c, c.esi);  // 006BCED8 push esi
    Push(c, 0x818AD8u);  // 006BCED9 push 0x818AD8
    c.ecx = c.esp + 0x8u;  // 006BCEDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006BCEE7);  // 006BCEE2 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006BCEE7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BCEEC push eax
    Push(c, c.ecx);  // 006BCEED push ecx
    W32(c.esp + 0x10u, c.esp);  // 006BCEEE mov [esp+0x10], esp
    c.esi = c.esp;  // 006BCEF2 mov esi, esp
    Push(c, 0x0u);  // 006BCEF4 push 0x00
    Push(c, 0x0u);  // 006BCEF6 push 0x00
    Push(c, 0x0u);  // 006BCEF8 push 0x00
    c.eax = c.esp + 0x18u;  // 006BCEFA lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006BCEFE push 0xD786B4C
    Push(c, c.eax);  // 006BCF03 push eax
    W32(c.esp + 0x40u, 0x0u);  // 006BCF04 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006BCF12);  // 006BCF0C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BCF12 add esp, 0x14
    W32(c.esi, c.eax);  // 006BCF15 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006BCF1C);  // 006BCF17 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006BCF1C add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006BCF1F lea ecx, [esp+0x04]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006BCF23 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BCF30);  // 006BCF2B call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BCF30 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BCF37 jz 0x006BCF3E
        c.eax = c.eax + 0x4u;  // 006BCF39 add eax, 0x04
        goto loc_006BCF40;  // 006BCF3C jmp 0x006BCF40
    }
    c.eax = 0u;  // 006BCF3E xor eax, eax
loc_006BCF40:
    c.eax = R32(c.eax);  // 006BCF40 mov eax, [eax]
    Push(c, 0xDA522777u);  // 006BCF42 push 0xDA522777
    Push(c, c.eax);  // 006BCF47 push eax
    CallAt(c, R32(0x9221A4u), 0x006BCF4E);  // 006BCF48 call [0x009221A4]
    Push(c, 0x3FC00000u);  // 006BCF4E push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006BCF58);  // 006BCF53 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006BCF58 add esp, 0x0C
    c.eax = 0u;  // 006BCF5B xor eax, eax
    Push(c, c.eax);  // 006BCF5D push eax
    Push(c, c.ecx);  // 006BCF5E push ecx
    c.ecx = c.esp;  // 006BCF5F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006BCF61 mov [esp+0x10], esp
    Push(c, c.eax);  // 006BCF65 push eax
    CallAt(c, 0x0011D5D0, 0x006BCF6B);  // 006BCF66 call 0x0011D5D0
    c.xmm[0] = X86Xmm{};  // 006BCF6B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 006BCF6E movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 006BCF76 push ecx
    c.eax = c.esp;  // 006BCF77 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006BCF79 mov [esp+0x10], esp
    c.esp = c.esp - 0xCu;  // 006BCF7D sub esp, 0x0C
    c.ecx = c.esp;  // 006BCF80 mov ecx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006BCF82 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 006BCF88 mov edx, [esp+0x28]
    W32(c.ecx, c.edx);  // 006BCF8C mov [ecx], edx
    W8(c.eax, uint8_t(0x1u));  // 006BCF8E mov byte ptr [eax], 0x01
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 006BCF91 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 006BCF97 mov eax, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 006BCF9B mov [ecx+0x04], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006BCF9E movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 006BCFA4 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006BCFA8 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 006BCFA9 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 006BCFAC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006BCFAE mov [esp+0x20], esp
    Push(c, 0x818AC8u);  // 006BCFB2 push 0x818AC8
    W32(c.esp + 0x44u, 0x1u);  // 006BCFB7 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x006BCFC4);  // 006BCFBF call 0x0011EB50
    Push(c, c.ecx);  // 006BCFC4 push ecx
    c.ecx = c.esp;  // 006BCFC5 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006BCFC7 mov [esp+0x2C], esp
    Push(c, 0x818ABCu);  // 006BCFCB push 0x818ABC
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006BCFD0 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x006BCFDA);  // 006BCFD5 call 0x0011EB50
    Push(c, c.ecx);  // 006BCFDA push ecx
    c.ecx = R32(0x921F94u);  // 006BCFDB mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006BCFE1 mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006BCFE7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006BCFE9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006BCFED mov [eax], edx
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 006BCFEF mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x00698EC0, 0x006BCFFC);  // 006BCFF7 call 0x00698EC0
    Push(c, 0xCu);  // 006BCFFC push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD004);  // 006BCFFE call [0x00922928]
    c.esi = R32(c.esp + 0x54u);  // 006BD004 mov esi, [esp+0x54]
    c.esp = c.esp + 0x28u;  // 006BD008 add esp, 0x28
    if (c.eax != 0) {  // 006BD00D jz 0x006BD021
        W32(c.eax, 0x7F5BA0u);  // 006BD00F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A98B0u);  // 006BD015 mov dword ptr [eax+0x04], 0x6A98B0
        W32(c.eax + 0x8u, c.esi);  // 006BD01C mov [eax+0x08], esi
        goto loc_006BD023;  // 006BD01F jmp 0x006BD023
    }
    c.eax = 0u;  // 006BD021 xor eax, eax
loc_006BD023:
    Push(c, 0x0u);  // 006BD023 push 0x00
    Push(c, c.eax);  // 006BD025 push eax
    Push(c, c.esi);  // 006BD026 push esi
    Push(c, 0x0u);  // 006BD027 push 0x00
    Push(c, 0x0u);  // 006BD029 push 0x00
    Push(c, 0x0u);  // 006BD02B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD033);  // 006BD02D call [0x0092216C]
    Push(c, 0xCu);  // 006BD033 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD03B);  // 006BD035 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006BD03B add esp, 0x1C
    if (c.eax != 0) {  // 006BD040 jz 0x006BD054
        W32(c.eax, 0x7F5BA0u);  // 006BD042 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6ADD10u);  // 006BD048 mov dword ptr [eax+0x04], 0x6ADD10
        W32(c.eax + 0x8u, c.esi);  // 006BD04F mov [eax+0x08], esi
        goto loc_006BD056;  // 006BD052 jmp 0x006BD056
    }
    c.eax = 0u;  // 006BD054 xor eax, eax
loc_006BD056:
    Push(c, 0x0u);  // 006BD056 push 0x00
    Push(c, c.eax);  // 006BD058 push eax
    Push(c, c.esi);  // 006BD059 push esi
    Push(c, 0x0u);  // 006BD05A push 0x00
    Push(c, 0x0u);  // 006BD05C push 0x00
    Push(c, 0x0u);  // 006BD05E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD066);  // 006BD060 call [0x0092216C]
    Push(c, 0x3F4CCCCDu);  // 006BD066 push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x006BD070);  // 006BD06B call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 006BD070 add esp, 0x18
    c.ecx = c.esp;  // 006BD073 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006BD075 mov [esp+0x30], esp
    Push(c, 0x818AA8u);  // 006BD079 push 0x818AA8
    CallAt(c, 0x0011EB50, 0x006BD083);  // 006BD07E call 0x0011EB50
    CallAt(c, 0x00692D20, 0x006BD088);  // 006BD083 call 0x00692D20
    Push(c, 0x3F4CCCCDu);  // 006BD088 push 0x3F4CCCCD
    CallAt(c, 0x0011E4F0, 0x006BD092);  // 006BD08D call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006BD092 add esp, 0x08
    Push(c, 0x816E0Cu);  // 006BD095 push 0x816E0C
    c.ecx = c.esp + 0x30u;  // 006BD09A lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x006BD0A3);  // 006BD09E call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006BD0A3 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006BD0A8 mov eax, [eax+0x968]
    Push(c, 0x0u);  // 006BD0AE push 0x00
    Push(c, 0x0u);  // 006BD0B0 push 0x00
    c.ecx = c.esp + 0x34u;  // 006BD0B2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006BD0B6 push ecx
    Push(c, c.eax);  // 006BD0B7 push eax
    W32(c.esp + 0x34u, 0x3u);  // 006BD0B8 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x92220Cu), 0x006BD0C6);  // 006BD0C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BD0C6 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 006BD0C9 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006BD0CD mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BD0DA);  // 006BD0D5 call 0x0011D640
    Push(c, 0xCu);  // 006BD0DA push 0x0C
    CallAt(c, R32(0x922928u), 0x006BD0E2);  // 006BD0DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BD0E2 add esp, 0x04
    if (c.eax != 0) {  // 006BD0E7 jz 0x006BD0FB
        W32(c.eax, 0x7F5BA0u);  // 006BD0E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BC950u);  // 006BD0EF mov dword ptr [eax+0x04], 0x6BC950
        W32(c.eax + 0x8u, c.esi);  // 006BD0F6 mov [eax+0x08], esi
        goto loc_006BD0FD;  // 006BD0F9 jmp 0x006BD0FD
    }
    c.eax = 0u;  // 006BD0FB xor eax, eax
loc_006BD0FD:
    Push(c, 0x0u);  // 006BD0FD push 0x00
    Push(c, c.eax);  // 006BD0FF push eax
    Push(c, c.esi);  // 006BD100 push esi
    Push(c, 0x0u);  // 006BD101 push 0x00
    Push(c, 0x0u);  // 006BD103 push 0x00
    Push(c, 0x0u);  // 006BD105 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BD10D);  // 006BD107 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 006BD10D mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006BD111 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006BD114 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006BD11B pop esi
    c.esp = c.esp + 0x24u;  // 006BD11C add esp, 0x24
    return Ret(c);  // 006BD11F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00696F60) { decomp::BroLvl_omaheach_EndOnString_ScrWait_NotifyName_player_boat_done(ctx); }
DECOMP_FUNC(0069C150) { decomp::BroLvl_omaha_beach_DepotOuterDoors(ctx); }
DECOMP_FUNC(006A0440) { decomp::BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine2_enemies(ctx); }
DECOMP_FUNC(006A8530) { decomp::BroLvl_omaha_beach_HigginsSinking(ctx); }
DECOMP_FUNC(006AF0E0) { decomp::BroLvl_omaha_beach_DepotOpel1Damage(ctx); }
DECOMP_FUNC(006AF320) { decomp::BroLvl_omaha_beach_DepotOpel1Damage_OMAHEACH_6AF320(ctx); }
DECOMP_FUNC(006AFE80) { decomp::BroLvl_omaheach_ScrWait_NotifyName_DynArray_Resize_higgins_blow(ctx); }
DECOMP_FUNC(006B0D00) { decomp::BroLvl_omaheach_beach_SpawnGroup_beach_guy(ctx); }
DECOMP_FUNC(006B2D40) { decomp::BroLvl_omaha_beach_Event11RescueSquad(ctx); }
DECOMP_FUNC(006BCEC0) { decomp::BroLvl_omaha_beach_FirstDoorKick(ctx); }
