// script / OMAHEACH mission section, agent 2 round 35: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaheach_Wait_FreeSound_smk_ruin_plume_md_a (006926B0): calls Scr_Wait, the script interface's GScr_FreeSound, the script interface's GScr_GetEntArray ("smk_ruin_plume_md_a", "origin_1st_88_plume"), the script interface's GScr_PlaySound; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_Wait_FreeSound_smk_ruin_plume_md_a(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006926B0 push 0xFFFFFFFF
    Push(c, 0x35B68Au);  // 006926B2 push 0x35B68A
    c.eax = R32(c.fs_base);  // 006926B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006926BD push eax
    W32(c.fs_base, c.esp);  // 006926BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006926C5 push ecx
    Push(c, 0x427C0000u);  // 006926C6 push 0x427C0000
    CallAt(c, 0x0011E4F0, 0x006926D0);  // 006926CB call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 006926D0 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 006926D4 push eax
    CallAt(c, R32(0x9221F4u), 0x006926DB);  // 006926D5 call [0x009221F4]
    c.esp = c.esp + 0x8u;  // 006926DB add esp, 0x08
    Push(c, 0x815A00u);  // 006926DE push 0x815A00
    c.ecx = c.esp + 0x4u;  // 006926E3 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006926EC);  // 006926E7 call 0x0011EB50
    Push(c, 0x8159ECu);  // 006926EC push 0x8159EC
    c.ecx = c.esp + 0x1Cu;  // 006926F1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0x0u);  // 006926F5 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011EB50, 0x00692702);  // 006926FD call 0x0011EB50
    Push(c, 0x0u);  // 00692702 push 0x00
    Push(c, 0x0u);  // 00692704 push 0x00
    Push(c, 0x0u);  // 00692706 push 0x00
    c.ecx = c.esp + 0x24u;  // 00692708 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0069270C push 0xD786B4C
    Push(c, c.ecx);  // 00692711 push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00692712 mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069271D);  // 00692717 call [0x009221C4]
    Push(c, 0x0u);  // 0069271D push 0x00
    Push(c, 0x0u);  // 0069271F push 0x00
    Push(c, 0x0u);  // 00692721 push 0x00
    c.edx = c.esp + 0x20u;  // 00692723 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00692727 push edx
    Push(c, c.eax);  // 00692728 push eax
    CallAt(c, R32(0x9221DCu), 0x0069272F);  // 00692729 call [0x009221DC]
    c.ecx = R32(0x921F94u);  // 0069272F mov ecx, [0x00921F94]
    W32(c.ecx + 0xA28u, c.eax);  // 00692735 mov [ecx+0xA28], eax
    c.esp = c.esp + 0x28u;  // 0069273B add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 0069273E lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00692742 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x0069274C);  // 00692747 call 0x0011D640
    c.ecx = c.esp;  // 0069274C lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0069274F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069275C);  // 00692757 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0069275C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00692760 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00692767 add esp, 0x10
    return Ret(c);  // 0069276A ret
}

// BroLvl_omaheach_PlaySound_GetOrigin_vehicle_explode (00694FD0): calls the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_FreeSound; in an SEH frame, its script strings released
void BroLvl_omaheach_PlaySound_GetOrigin_vehicle_explode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00694FD0 push 0xFFFFFFFF
    Push(c, 0x35B90Au);  // 00694FD2 push 0x35B90A
    c.eax = R32(c.fs_base);  // 00694FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00694FDD push eax
    W32(c.fs_base, c.esp);  // 00694FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00694FE5 sub esp, 0x1C
    Push(c, c.esi);  // 00694FE8 push esi
    Push(c, c.edi);  // 00694FE9 push edi
    Push(c, 0x7F4E40u);  // 00694FEA push 0x7F4E40
    c.ecx = c.esp + 0xCu;  // 00694FEF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00694FF8);  // 00694FF3 call 0x0011EB50
    c.esi = R32(c.esp + 0x38u);  // 00694FF8 mov esi, [esp+0x38]
    Push(c, 0x0u);  // 00694FFC push 0x00
    Push(c, 0x0u);  // 00694FFE push 0x00
    Push(c, 0x0u);  // 00695000 push 0x00
    c.eax = c.esp + 0x14u;  // 00695002 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00695006 push eax
    Push(c, c.esi);  // 00695007 push esi
    W32(c.esp + 0x40u, 0x0u);  // 00695008 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221DCu), 0x00695016);  // 00695010 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00695016 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00695019 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0069501D mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0069501F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069502C);  // 00695027 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069502C lea ecx, [esp+0x18]
    Push(c, c.esi);  // 00695030 push esi
    Push(c, c.ecx);  // 00695031 push ecx
    CallAt(c, R32(0x922B20u), 0x00695038);  // 00695032 call [0x00922B20]
    c.edx = R32(c.eax);  // 00695038 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0069503A mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069503E mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00695041 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00695045 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 00695048 push 0x44834000
    c.eax = c.esp + 0x18u;  // 0069504D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00695051 push eax
    Push(c, 0x40000000u);  // 00695052 push 0x40000000
    Push(c, 0x3E800000u);  // 00695057 push 0x3E800000
    W32(c.esp + 0x2Cu, c.edx);  // 0069505C mov [esp+0x2C], edx
    CallAt(c, R32(0x922444u), 0x00695066);  // 00695060 call [0x00922444]
    Push(c, 0x40000000u);  // 00695066 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00695070);  // 0069506B call 0x0011E4F0
    Push(c, c.edi);  // 00695070 push edi
    CallAt(c, R32(0x9221F4u), 0x00695077);  // 00695071 call [0x009221F4]
    c.ecx = R32(c.esp + 0x44u);  // 00695077 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x20u;  // 0069507B add esp, 0x20
    c.edi = Pop(c);  // 0069507E pop edi
    c.esi = Pop(c);  // 0069507F pop esi
    W32(c.fs_base, c.ecx);  // 00695080 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00695087 add esp, 0x28
    return Ret(c);  // 0069508A ret
}

// BroLvl_omaheach_EndOnString_GetEntArray_radio_dead (006951E0): calls Scr_EndOnString ("radio_dead"), the script interface's GScr_GetEntArray ("radio_dish"), the script interface's Ent_RotateYaw, Scr_Wait, the script interface's Ent_RotateYaw, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_GetEntArray_radio_dead(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006951E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006951E6 push 0xFFFFFFFF
    Push(c, 0x35B940u);  // 006951E8 push 0x35B940
    Push(c, c.eax);  // 006951ED push eax
    c.eax = R32(0x921F94u);  // 006951EE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006951F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006951FA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 006951FF push esi
    if (ua != 0) {  // 00695200 jz 0x00695207
        c.ecx = c.eax + 0x4u;  // 00695202 lea ecx, [eax+0x04]
        goto loc_00695209;  // 00695205 jmp 0x00695209
    }
    c.ecx = 0u;  // 00695207 xor ecx, ecx
loc_00695209:
    Push(c, 0x815D94u);  // 00695209 push 0x815D94
    Push(c, c.ecx);  // 0069520E push ecx
    c.ecx = R32(c.ecx);  // 0069520F mov ecx, [ecx]
    c.eax = c.esp;  // 00695211 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00695213 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00695217 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069521E);  // 00695219 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0069521E add esp, 0x08
    Push(c, 0x815D88u);  // 00695221 push 0x815D88
    c.ecx = c.esp + 0x8u;  // 00695226 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069522F);  // 0069522A call 0x0011EB50
    Push(c, 0x0u);  // 0069522F push 0x00
    Push(c, 0x0u);  // 00695231 push 0x00
    Push(c, 0x0u);  // 00695233 push 0x00
    c.edx = c.esp + 0x10u;  // 00695235 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00695239 push 0xD786B4C
    Push(c, c.edx);  // 0069523E push edx
    W32(c.esp + 0x28u, 0x0u);  // 0069523F mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069524D);  // 00695247 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069524D add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00695250 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00695254 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00695256 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695263);  // 0069525E call 0x0011D640
loc_00695263:
    Push(c, 0x0u);  // 00695263 push 0x00
    Push(c, 0x0u);  // 00695265 push 0x00
    Push(c, 0x3F800000u);  // 00695267 push 0x3F800000
    Push(c, 0xC2C80000u);  // 0069526C push 0xC2C80000
    Push(c, c.esi);  // 00695271 push esi
    CallAt(c, R32(0x9227B0u), 0x00695278);  // 00695272 call [0x009227B0]
    Push(c, 0x40000000u);  // 00695278 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00695282);  // 0069527D call 0x0011E4F0
    Push(c, 0x0u);  // 00695282 push 0x00
    Push(c, 0x0u);  // 00695284 push 0x00
    Push(c, 0x3F800000u);  // 00695286 push 0x3F800000
    Push(c, 0x42C80000u);  // 0069528B push 0x42C80000
    Push(c, c.esi);  // 00695290 push esi
    CallAt(c, R32(0x9227B0u), 0x00695297);  // 00695291 call [0x009227B0]
    Push(c, 0x40000000u);  // 00695297 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006952A1);  // 0069529C call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 006952A1 add esp, 0x30
    goto loc_00695263;  // 006952A4 jmp 0x00695263
}

// BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_04_stopwatch (00695600): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's HudElem_SetShaderTimer8 ("stopwatch"), Scr_Wait, the script interface's GScr_HudDestroy; in an SEH frame, its script strings released
void BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_04_stopwatch(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695600 push 0xFFFFFFFF
    Push(c, 0x35B96Cu);  // 00695602 push 0x35B96C
    c.eax = R32(c.fs_base);  // 00695607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069560D push eax
    W32(c.fs_base, c.esp);  // 0069560E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00695615 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00695618 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0069561C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 0069561D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x0069562B);  // 00695625 call [0x0092248C]
    c.eax = R32(c.eax);  // 0069562B mov eax, [eax]
    Push(c, 0x32u);  // 0069562D push 0x32
    Push(c, c.eax);  // 0069562F push eax
    W32(c.esp + 0xCu, c.eax);  // 00695630 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x0069563A);  // 00695634 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 0069563A mov ecx, [esp+0x0C]
    Push(c, 0xF0u);  // 0069563E push 0xF0
    Push(c, c.ecx);  // 00695643 push ecx
    CallAt(c, R32(0x922A50u), 0x0069564A);  // 00695644 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 0069564A mov edx, [esp+0x14]
    Push(c, 0x1u);  // 0069564E push 0x01
    Push(c, c.edx);  // 00695650 push edx
    CallAt(c, R32(0x922A58u), 0x00695657);  // 00695651 call [0x00922A58]
    c.eax = R32(c.esp + 0x1Cu);  // 00695657 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 0069565B push 0x01
    Push(c, c.eax);  // 0069565D push eax
    CallAt(c, R32(0x922A60u), 0x00695664);  // 0069565E call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 00695664 add esp, 0x24
    Push(c, 0x7F6484u);  // 00695667 push 0x7F6484
    c.ecx = c.esp + 0x8u;  // 0069566C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00695675);  // 00695670 call 0x0011EB50
    Push(c, 0x40u);  // 00695675 push 0x40
    Push(c, 0x40u);  // 00695677 push 0x40
    c.ecx = c.esp + 0xCu;  // 00695679 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0069567D push ecx
    Push(c, 0x42700000u);  // 0069567E push 0x42700000
    c.edx = c.esp + 0x10u;  // 00695683 lea edx, [esp+0x10]
    Push(c, 0x40A00000u);  // 00695687 push 0x40A00000
    Push(c, c.edx);  // 0069568C push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0069568D mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922900u), 0x0069569B);  // 00695695 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 0069569B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0069569E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006956A2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006956AF);  // 006956AA call 0x0011D640
    Push(c, 0x40A00000u);  // 006956AF push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006956B9);  // 006956B4 call 0x0011E4F0
    c.eax = c.esp + 0x4u;  // 006956B9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006956BD push eax
    CallAt(c, R32(0x92291Cu), 0x006956C4);  // 006956BE call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 006956C4 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 006956C8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 006956CF add esp, 0x20
    return Ret(c);  // 006956D2 ret
}

// BroLvl_omaheach_EndOnString_Client_GetButton1_player_fired (00695970): calls Scr_EndOnString ("player_fired"), the script interface's Client_GetButton1, Scr_Wait, the script interface's Client_GetButton1, Scr_HashName ("player_fired"), the script interface's Scr_QueueNotify (notify hash 0x3D4CCCCD)
void BroLvl_omaheach_EndOnString_Client_GetButton1_player_fired(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00695970 push ecx
    c.eax = R32(0x921F94u);  // 00695971 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.esi);  // 00695978 push esi
    if (ua != 0) {  // 00695979 jz 0x00695980
        c.ecx = c.eax + 0x4u;  // 0069597B lea ecx, [eax+0x04]
        goto loc_00695982;  // 0069597E jmp 0x00695982
    }
    c.ecx = 0u;  // 00695980 xor ecx, ecx
loc_00695982:
    Push(c, 0x815E18u);  // 00695982 push 0x815E18
    Push(c, c.ecx);  // 00695987 push ecx
    c.ecx = R32(c.ecx);  // 00695988 mov ecx, [ecx]
    c.eax = c.esp;  // 0069598A mov eax, esp
    W32(c.eax, c.ecx);  // 0069598C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00695993);  // 0069598E call 0x0011D930
    c.edx = R32(0x921F94u);  // 00695993 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 00695999 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0069599F push eax
    CallAt(c, R32(0x922808u), 0x006959A6);  // 006959A0 call [0x00922808]
    c.esp = c.esp + 0xCu;  // 006959A6 add esp, 0x0C
    if (c.eax != 0) goto loc_006959D3;  // 006959AB jnz 0x006959D3
    c.ecx = c.ecx;  // 006959AD lea ecx, [ecx]
loc_006959B0:
    Push(c, 0x3D4CCCCDu);  // 006959B0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006959BA);  // 006959B5 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006959BA mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006959BF mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006959C5 push eax
    CallAt(c, R32(0x922808u), 0x006959CC);  // 006959C6 call [0x00922808]
    c.esp = c.esp + 0x8u;  // 006959CC add esp, 0x08
    if (c.eax == 0) goto loc_006959B0;  // 006959D1 jz 0x006959B0
loc_006959D3:
    c.eax = R32(0x921F94u);  // 006959D3 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006959DA jz 0x006959E1
        c.esi = c.eax + 0x4u;  // 006959DC lea esi, [eax+0x04]
        goto loc_006959E3;  // 006959DF jmp 0x006959E3
    }
    c.esi = 0u;  // 006959E1 xor esi, esi
loc_006959E3:
    c.ecx = c.esp + 0x4u;  // 006959E3 lea ecx, [esp+0x04]
    Push(c, 0x815E18u);  // 006959E7 push 0x815E18
    Push(c, c.ecx);  // 006959EC push ecx
    CallAt(c, 0x0011D890, 0x006959F2);  // 006959ED call 0x0011D890
    c.edx = R32(c.eax);  // 006959F2 mov edx, [eax]
    c.eax = R32(c.esi);  // 006959F4 mov eax, [esi]
    Push(c, c.edx);  // 006959F6 push edx
    Push(c, c.eax);  // 006959F7 push eax
    CallAt(c, R32(0x9221A4u), 0x006959FE);  // 006959F8 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006959FE add esp, 0x10
    c.esi = Pop(c);  // 00695A01 pop esi
    c.ecx = Pop(c);  // 00695A02 pop ecx
    return Ret(c);  // 00695A03 ret
}

// BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_HashScriptString_delete (00697430): calls ScrCall_ScrEnt_GetScriptNoteworthy (2 times), Scr_HashScriptString, Scr_HashName ("delete"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_HashScriptString_delete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00697430 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00697436 push 0xFFFFFFFF
    Push(c, 0x35BB92u);  // 00697438 push 0x35BB92
    Push(c, c.eax);  // 0069743D push eax
    W32(c.fs_base, c.esp);  // 0069743E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00697445 sub esp, 0x0C
    Push(c, c.ebx);  // 00697448 push ebx
    c.eax = c.esp + 0x4u;  // 00697449 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0069744D push eax
    c.ecx = c.esp + 0x24u;  // 0069744E lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x00697457);  // 00697452 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 0069745A lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0069745E setnz bl
    CallAt(c, 0x0011D640, 0x00697466);  // 00697461 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00697468 pop ebx
    if (ua == 0) goto loc_006974D4;  // 00697469 jz 0x006974D4
    Push(c, c.esi);  // 0069746B push esi
    c.ecx = c.esp + 0x4u;  // 0069746C lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00697470 push ecx
    c.ecx = c.esp + 0x24u;  // 00697471 lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x0069747A);  // 00697475 call 0x0011A0D0
    Push(c, c.eax);  // 0069747A push eax
    c.edx = c.esp + 0xCu;  // 0069747B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0069747F push edx
    W32(c.esp + 0x20u, 0x0u);  // 00697480 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D8B0, 0x0069748D);  // 00697488 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0069748D mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0069748F add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00697492 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00697496 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006974A3);  // 0069749E call 0x0011D640
    c.eax = c.esp + 0xCu;  // 006974A3 lea eax, [esp+0x0C]
    Push(c, 0x7F513Cu);  // 006974A7 push 0x7F513C
    Push(c, c.eax);  // 006974AC push eax
    CallAt(c, 0x0011D890, 0x006974B2);  // 006974AD call 0x0011D890
    c.ecx = R32(c.eax);  // 006974B2 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 006974B4 add esp, 0x08
    ua = c.esi; ub = c.ecx;
    c.esi = Pop(c);  // 006974B9 pop esi
    if (ua != ub) goto loc_006974D4;  // 006974BA jnz 0x006974D4
    Push(c, 0x3F800000u);  // 006974BC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006974C6);  // 006974C1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 006974C6 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 006974CA push ecx
    CallAt(c, R32(0x922540u), 0x006974D1);  // 006974CB call [0x00922540]
    c.esp = c.esp + 0x8u;  // 006974D1 add esp, 0x08
loc_006974D4:
    c.ecx = R32(c.esp + 0xCu);  // 006974D4 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006974D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006974DF add esp, 0x18
    return Ret(c);  // 006974E2 ret
}

// BroLvl_omaheach_ScrSentient_SetFloat_18_SetFloat_7e4_targetname (006974F0): calls the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_ScrSentient_SetFloat_18_SetFloat_7e4_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006974F0 push 0xFFFFFFFF
    Push(c, 0x35BBACu);  // 006974F2 push 0x35BBAC
    c.eax = R32(c.fs_base);  // 006974F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006974FD push eax
    W32(c.fs_base, c.esp);  // 006974FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00697505 push ecx
    Push(c, c.esi);  // 00697506 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00697507 fild [esp+0x20]
    c.esi = R32(c.esp + 0x18u);  // 0069750B mov esi, [esp+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 0069750F mov dword ptr [esp+0x10], 0x00
    FstpF(c, c.esp + 0x20u);  // 00697517 fstp [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 0069751B mov eax, [esp+0x20]
    Push(c, c.eax);  // 0069751F push eax
    Push(c, c.esi);  // 00697520 push esi
    CallAt(c, R32(0x922DF4u), 0x00697527);  // 00697521 call [0x00922DF4]
    Push(c, 0x49742400u);  // 00697527 push 0x49742400
    Push(c, c.esi);  // 0069752C push esi
    CallAt(c, R32(0x922D0Cu), 0x00697533);  // 0069752D call [0x00922D0C]
    c.esp = c.esp + 0x10u;  // 00697533 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00697536 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069753B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00697544);  // 0069753F call 0x0011EB50
    Push(c, 0x0u);  // 00697544 push 0x00
    Push(c, 0x0u);  // 00697546 push 0x00
    c.ecx = c.esp + 0x20u;  // 00697548 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069754C push ecx
    c.edx = c.esp + 0x28u;  // 0069754D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00697551 push edx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00697552 mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x0069755D);  // 00697557 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069755D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00697563 mov [esp+0x20], eax
    if (ua == ub) {  // 00697567 jnz 0x00697571
        W32(c.esp + 0x20u, 0x0u);  // 00697569 mov dword ptr [esp+0x20], 0x00
    }
    c.eax = c.esp + 0x20u;  // 00697571 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00697575 push eax
    Push(c, c.esi);  // 00697576 push esi
    CallAt(c, R32(0x922688u), 0x0069757D);  // 00697577 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0069757D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00697580 lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00697584 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0069758E);  // 00697589 call 0x0011D640
    c.eax = 0x32304Cu;  // 0069758E mov eax, 0x32304C
    Push(c, c.eax);  // 00697593 push eax
    Push(c, c.ecx);  // 00697594 push ecx
    c.eax = c.esp;  // 00697595 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00697597 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0069759B mov [eax], esi
    CallAt(c, 0x0011E570, 0x006975A2);  // 0069759D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006975A2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006975A5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006975A9 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006975B6);  // 006975B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006975B6 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006975BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006975C1 pop esi
    c.esp = c.esp + 0x10u;  // 006975C2 add esp, 0x10
    return Ret(c);  // 006975C5 ret
}

// BroLvl_omaheach_RandomInt_PlaySoundWithNotify_SQD_HAW_INA_02_Incoming (00698910): calls the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_INA_02_Incoming", "SQD_BLO_INA_02_Incoming"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_SPD_03_GetDown"); in an SEH frame, its script strings released
void BroLvl_omaheach_RandomInt_PlaySoundWithNotify_SQD_HAW_INA_02_Incoming(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00698910 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00698916 push 0xFFFFFFFF
    Push(c, 0x35BD50u);  // 00698918 push 0x35BD50
    Push(c, c.eax);  // 0069891D push eax
    W32(c.fs_base, c.esp);  // 0069891E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00698925 sub esp, 0x08
    Push(c, 0x2u);  // 00698928 push 0x02
    CallAt(c, R32(0x92222Cu), 0x00698930);  // 0069892A call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00698930 add esp, 0x04
    ua = c.eax; ub = 0x1u;
    c.ecx = c.esp;  // 00698936 lea ecx, [esp]
    if (ua == ub) {  // 00698939 jnz 0x0069895A
        Push(c, 0x8161E0u);  // 0069893B push 0x8161E0
        CallAt(c, 0x0011EB50, 0x00698945);  // 00698940 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 00698945 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x8A0u);  // 0069894A mov eax, [eax+0x8A0]
        W32(c.esp + 0x10u, 0x0u);  // 00698950 mov dword ptr [esp+0x10], 0x00
        goto loc_00698978;  // 00698958 jmp 0x00698978
    }
    Push(c, 0x7F599Cu);  // 0069895A push 0x7F599C
    CallAt(c, 0x0011EB50, 0x00698964);  // 0069895F call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00698964 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 0069896A mov eax, [edx+0x854]
    W32(c.esp + 0x10u, 0x1u);  // 00698970 mov dword ptr [esp+0x10], 0x01
loc_00698978:
    Push(c, 0x0u);  // 00698978 push 0x00
    c.ecx = c.esp + 0x4u;  // 0069897A lea ecx, [esp+0x04]
    Push(c, 0x0u);  // 0069897E push 0x00
    Push(c, c.ecx);  // 00698980 push ecx
    Push(c, c.eax);  // 00698981 push eax
    CallAt(c, R32(0x92220Cu), 0x00698988);  // 00698982 call [0x0092220C]
    c.ecx = c.esp + 0x10u;  // 00698988 lea ecx, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0069898C add esp, 0x10
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0069898F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069899C);  // 00698997 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0069899C push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006989A6);  // 006989A1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006989A6 add esp, 0x04
    Push(c, 0x8161C8u);  // 006989A9 push 0x8161C8
    c.ecx = c.esp + 0x8u;  // 006989AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006989B7);  // 006989B2 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006989B7 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006989BD mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006989C3 push 0x00
    Push(c, 0x0u);  // 006989C5 push 0x00
    c.ecx = c.esp + 0xCu;  // 006989C7 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006989CB push ecx
    Push(c, c.eax);  // 006989CC push eax
    W32(c.esp + 0x20u, 0x2u);  // 006989CD mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x92220Cu), 0x006989DB);  // 006989D5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006989DB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006989DE lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006989E2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006989EF);  // 006989EA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006989EF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006989F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 006989FA add esp, 0x14
    return Ret(c);  // 006989FD ret
}

// BroLvl_omaheach_Call (006999B0): calls 0x692F50; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006999B0 push 0xFFFFFFFF
    Push(c, 0x35BE72u);  // 006999B2 push 0x35BE72
    c.eax = R32(c.fs_base);  // 006999B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006999BD push eax
    W32(c.fs_base, c.esp);  // 006999BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006999C5 sub esp, 0x18
    Push(c, c.ecx);  // 006999C8 push ecx
    c.ecx = c.esp;  // 006999C9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 006999CB mov [esp+0x04], esp
    Push(c, 0x0u);  // 006999CF push 0x00
    W32(c.esp + 0x28u, 0x0u);  // 006999D1 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5D0, 0x006999DE);  // 006999D9 call 0x0011D5D0
    Push(c, c.ecx);  // 006999DE push ecx
    c.ecx = c.esp;  // 006999DF mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006999E1 mov [esp+0x0C], esp
    Push(c, 0x0u);  // 006999E5 push 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006999E7 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D5D0, 0x006999F1);  // 006999EC call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 006999F1 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp - 0xCu;  // 006999F9 sub esp, 0x0C
    c.eax = c.esp;  // 006999FC mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006999FE movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 00699A04 mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 00699A08 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00699A0A movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00699A10 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00699A14 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00699A1A mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00699A1E mov [eax+0x04], edx
    Push(c, c.ecx);  // 00699A21 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00699A22 mov [eax+0x08], ecx
    c.edx = c.esp + 0x50u;  // 00699A25 lea edx, [esp+0x50]
    c.ecx = c.esp;  // 00699A29 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00699A2B mov [esp+0x20], esp
    Push(c, c.edx);  // 00699A2F push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00699A30 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D5E0, 0x00699A3A);  // 00699A35 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x44u);  // 00699A3A mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 00699A3E mov edx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 00699A42 sub esp, 0x0C
    c.eax = c.esp;  // 00699A45 mov eax, esp
    W32(c.eax, c.ecx);  // 00699A47 mov [eax], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00699A49 mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 00699A4D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00699A50 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 00699A54 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00699A55 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00699A58 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00699A5A mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 00699A5E mov [eax], edx
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00699A60 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x00692F50, 0x00699A6A);  // 00699A65 call 0x00692F50
    x86_trap(c, 0x699A6A, "int3");  // 00699A6A int3
}

// BroLvl_omaheach_UseAnimTree_SetFlaggedAnimKnobAll_omaha_wounded (0069A110): calls the script interface's GScr_UseAnimTree ("omaha_wounded"), the script interface's GScr_SetFlaggedAnimKnobAll, Mission_WaitForMessage; in an SEH frame, its script strings released
void BroLvl_omaheach_UseAnimTree_SetFlaggedAnimKnobAll_omaha_wounded(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069A110 push 0xFFFFFFFF
    Push(c, 0x35BEB8u);  // 0069A112 push 0x35BEB8
    c.eax = R32(c.fs_base);  // 0069A117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A11D push eax
    W32(c.fs_base, c.esp);  // 0069A11E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0069A125 push ecx
    Push(c, c.ebx);  // 0069A126 push ebx
    Push(c, c.ebp);  // 0069A127 push ebp
    Push(c, c.esi);  // 0069A128 push esi
    Push(c, c.edi);  // 0069A129 push edi
    Push(c, 0x815ADCu);  // 0069A12A push 0x815ADC
    c.ecx = c.esp + 0x14u;  // 0069A12F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069A138);  // 0069A133 call 0x0011EB50
    c.esi = R32(c.esp + 0x24u);  // 0069A138 mov esi, [esp+0x24]
    c.eax = c.esp + 0x10u;  // 0069A13C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0069A140 push eax
    Push(c, c.esi);  // 0069A141 push esi
    W32(c.esp + 0x24u, 0x0u);  // 0069A142 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225F0u), 0x0069A150);  // 0069A14A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0069A150 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069A153 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069A157 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A164);  // 0069A15F call 0x0011D640
    c.edi = R32(0x8CAB08u);  // 0069A164 mov edi, [0x008CAB08]
    c.ebx = 0x199A4u;  // 0069A16A mov ebx, 0x199A4
    c.ebp = 0xB7F3F874u;  // 0069A16F mov ebp, 0xB7F3F874
    goto loc_0069A180;  // 0069A174 jmp 0x0069A180
loc_0069A180:
    c.ecx = R32(0x8CAB14u);  // 0069A180 mov ecx, [0x008CAB14]
    Push(c, 0x1u);  // 0069A186 push 0x01
    Push(c, 0x3F800000u);  // 0069A188 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0069A18D push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0069A192 push 0x3F800000
    Push(c, c.ecx);  // 0069A197 push ecx
    Push(c, c.edi);  // 0069A198 push edi
    Push(c, 0xB7F3F874u);  // 0069A199 push 0xB7F3F874
    Push(c, c.esi);  // 0069A19E push esi
    CallAt(c, R32(0x9225E4u), 0x0069A1A5);  // 0069A19F call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 0069A1A5 add esp, 0x20
    Push(c, c.ebx);  // 0069A1A8 push ebx
    Push(c, c.ebp);  // 0069A1A9 push ebp
    Push(c, c.ecx);  // 0069A1AA push ecx
    c.eax = c.esp;  // 0069A1AB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0069A1AD mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0069A1B1 mov [eax], esi
    CallAt(c, 0x00135630, 0x0069A1B8);  // 0069A1B3 call 0x00135630
    c.esp = c.esp + 0xCu;  // 0069A1B8 add esp, 0x0C
    goto loc_0069A180;  // 0069A1BB jmp 0x0069A180
}

// BroLvl_omaha_beach_TankCoverLines (0069A1C0): calls ScrCall_SendGameMessageBoldCStr_GELA ("Get behind that tank!  Use it for cover!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E05L01_HAW_GetBehindT"), Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_OMAHEACH ("Ha!  We're gonna be in Berlin by Christmas!"), the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_HaWeregonnabein"); in an SEH frame, its script strings released
void BroLvl_omaha_beach_TankCoverLines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069A1C0 push 0xFFFFFFFF
    Push(c, 0x35BED2u);  // 0069A1C2 push 0x35BED2
    c.eax = R32(c.fs_base);  // 0069A1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A1CD push eax
    W32(c.fs_base, c.esp);  // 0069A1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069A1D5 sub esp, 0x08
    Push(c, 0x816304u);  // 0069A1D8 push 0x816304
    CallAt(c, 0x006025B0, 0x0069A1E2);  // 0069A1DD call 0x006025B0
    c.esp = c.esp + 0x4u;  // 0069A1E2 add esp, 0x04
    Push(c, 0x8162E8u);  // 0069A1E5 push 0x8162E8
    c.ecx = c.esp + 0x4u;  // 0069A1EA lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0069A1F3);  // 0069A1EE call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069A1F3 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 0069A1F8 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 0069A1FE push 0x00
    Push(c, 0x4DC7AA96u);  // 0069A200 push 0x4DC7AA96
    c.ecx = c.esp + 0x8u;  // 0069A205 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0069A209 push ecx
    Push(c, c.eax);  // 0069A20A push eax
    W32(c.esp + 0x20u, 0x0u);  // 0069A20B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0069A219);  // 0069A213 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069A219 add esp, 0x10
    c.ecx = c.esp;  // 0069A21C lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0069A21F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A22C);  // 0069A227 call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069A22C mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 0069A232 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 0069A237 push eax
    Push(c, c.ecx);  // 0069A238 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 0069A239 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 0069A23F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0069A241 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0069A245 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0069A24C);  // 0069A247 call 0x0011E570
    Push(c, 0x8162BCu);  // 0069A24C push 0x8162BC
    CallAt(c, 0x006D1000, 0x0069A256);  // 0069A251 call 0x006D1000
    c.esp = c.esp + 0xCu;  // 0069A256 add esp, 0x0C
    Push(c, 0x8162A4u);  // 0069A259 push 0x8162A4
    c.ecx = c.esp + 0x8u;  // 0069A25E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0069A267);  // 0069A262 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069A267 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 0069A26D mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0069A273 push 0x00
    Push(c, 0x0u);  // 0069A275 push 0x00
    c.ecx = c.esp + 0xCu;  // 0069A277 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0069A27B push ecx
    Push(c, c.eax);  // 0069A27C push eax
    W32(c.esp + 0x20u, 0x1u);  // 0069A27D mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0069A28B);  // 0069A285 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069A28B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0069A28E lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0069A292 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069A29F);  // 0069A29A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0069A29F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0069A2A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0069A2AA add esp, 0x14
    return Ret(c);  // 0069A2AD ret
}

// BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_higgins_prop (006B3FB0): calls the script interface's GScr_UseAnimTree ("omaha_higgins_prop"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_higgins_prop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B3FB0 push 0xFFFFFFFF
    Push(c, 0x35DD5Du);  // 006B3FB2 push 0x35DD5D
    c.eax = R32(c.fs_base);  // 006B3FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B3FBD push eax
    W32(c.fs_base, c.esp);  // 006B3FBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B3FC5 push ecx
    Push(c, c.ebx);  // 006B3FC6 push ebx
    Push(c, c.esi);  // 006B3FC7 push esi
    Push(c, c.edi);  // 006B3FC8 push edi
    Push(c, 0x815B18u);  // 006B3FC9 push 0x815B18
    c.ecx = c.esp + 0x10u;  // 006B3FCE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B3FD7);  // 006B3FD2 call 0x0011EB50
    c.esi = R32(c.esp + 0x20u);  // 006B3FD7 mov esi, [esp+0x20]
    c.eax = c.esp + 0xCu;  // 006B3FDB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006B3FDF push eax
    Push(c, c.esi);  // 006B3FE0 push esi
    W32(c.esp + 0x20u, 0x0u);  // 006B3FE1 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9225F0u), 0x006B3FEF);  // 006B3FE9 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006B3FEF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006B3FF2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006B3FF6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B4003);  // 006B3FFE call 0x0011D640
    c.ebx = R32(0x8CAB38u);  // 006B4003 mov ebx, [0x008CAB38]
    Push(c, 0xCu);  // 006B4009 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B4011);  // 006B400B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B4011 add esp, 0x04
    if (c.eax != 0) {  // 006B4016 jz 0x006B402A
        W32(c.eax, 0x7F5BA0u);  // 006B4018 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A8AF0u);  // 006B401E mov dword ptr [eax+0x04], 0x6A8AF0
        W32(c.eax + 0x8u, c.esi);  // 006B4025 mov [eax+0x08], esi
        goto loc_006B402C;  // 006B4028 jmp 0x006B402C
    }
    c.eax = 0u;  // 006B402A xor eax, eax
loc_006B402C:
    Push(c, 0x0u);  // 006B402C push 0x00
    Push(c, c.eax);  // 006B402E push eax
    Push(c, c.esi);  // 006B402F push esi
    Push(c, 0x0u);  // 006B4030 push 0x00
    Push(c, 0x0u);  // 006B4032 push 0x00
    Push(c, 0x0u);  // 006B4034 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B403C);  // 006B4036 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B403C add esp, 0x18
    c.edi = 0xADC1542Du;  // 006B403F mov edi, 0xADC1542D
    goto loc_006B4050;  // 006B4044 jmp 0x006B4050
loc_006B4050:
    c.ecx = R32(0x8CAB2Cu);  // 006B4050 mov ecx, [0x008CAB2C]
    Push(c, 0x1u);  // 006B4056 push 0x01
    Push(c, 0x3F800000u);  // 006B4058 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 006B405D push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 006B4062 push 0x3F800000
    Push(c, c.ecx);  // 006B4067 push ecx
    Push(c, c.ebx);  // 006B4068 push ebx
    Push(c, 0xADC1542Du);  // 006B4069 push 0xADC1542D
    Push(c, c.esi);  // 006B406E push esi
    CallAt(c, R32(0x9225E4u), 0x006B4075);  // 006B406F call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 006B4075 add esp, 0x20
    Push(c, c.edi);  // 006B4078 push edi
    Push(c, c.ecx);  // 006B4079 push ecx
    c.eax = c.esp;  // 006B407A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B407C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006B4080 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006B4087);  // 006B4082 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B4087 add esp, 0x08
    goto loc_006B4050;  // 006B408A jmp 0x006B4050
}

// BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_gameplay_start (006BD830): calls ScrWait_NotifyName ("gameplay_start"), Scr_StartThreadFunctor1 (2 times); threads of BroLvl_omaha_beach_HigginsTugboat, BroLvl_omaha_beach_CheckBunkers
void BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_gameplay_start(X86Context& c) {
    c.eax = R32(0x921F94u);  // 006BD830 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BD837 jz 0x006BD83E
        c.ecx = c.eax + 0x4u;  // 006BD839 lea ecx, [eax+0x04]
        goto loc_006BD840;  // 006BD83C jmp 0x006BD840
    }
    c.ecx = 0u;  // 006BD83E xor ecx, ecx
loc_006BD840:
    Push(c, 0x81693Cu);  // 006BD840 push 0x81693C
    Push(c, c.ecx);  // 006BD845 push ecx
    c.ecx = R32(c.ecx);  // 006BD846 mov ecx, [ecx]
    c.eax = c.esp;  // 006BD848 mov eax, esp
    W32(c.eax, c.ecx);  // 006BD84A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006BD851);  // 006BD84C call 0x0011E750
    c.eax = R32(0x921F94u);  // 006BD851 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BD856 add esp, 0x08
    if (c.eax != 0) {  // 006BD85B jz 0x006BD862
        c.ecx = c.eax + 0x4u;  // 006BD85D lea ecx, [eax+0x04]
        goto loc_006BD864;  // 006BD860 jmp 0x006BD864
    }
    c.ecx = 0u;  // 006BD862 xor ecx, ecx
loc_006BD864:
    c.edx = R32(c.ecx);  // 006BD864 mov edx, [ecx]
    Push(c, c.ecx);  // 006BD866 push ecx
    c.eax = c.esp;  // 006BD867 mov eax, esp
    Push(c, 0x6BD120u);  // 006BD869 push 0x6BD120
    Push(c, 0x0u);  // 006BD86E push 0x00
    Push(c, 0x0u);  // 006BD870 push 0x00
    Push(c, 0x0u);  // 006BD872 push 0x00
    Push(c, 0x0u);  // 006BD874 push 0x00
    W32(c.eax, c.edx);  // 006BD876 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006BD87D);  // 006BD878 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006BD87D mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BD882 add esp, 0x18
    if (c.eax != 0) {  // 006BD887 jz 0x006BD88E
        c.eax = c.eax + 0x4u;  // 006BD889 add eax, 0x04
        goto loc_006BD890;  // 006BD88C jmp 0x006BD890
    }
    c.eax = 0u;  // 006BD88E xor eax, eax
loc_006BD890:
    c.eax = R32(c.eax);  // 006BD890 mov eax, [eax]
    Push(c, c.ecx);  // 006BD892 push ecx
    c.ecx = c.esp;  // 006BD893 mov ecx, esp
    Push(c, 0x6B0070u);  // 006BD895 push 0x6B0070
    Push(c, 0x0u);  // 006BD89A push 0x00
    Push(c, 0x0u);  // 006BD89C push 0x00
    Push(c, 0x0u);  // 006BD89E push 0x00
    Push(c, 0x0u);  // 006BD8A0 push 0x00
    W32(c.ecx, c.eax);  // 006BD8A2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006BD8A9);  // 006BD8A4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006BD8A9 add esp, 0x18
    return Ret(c);  // 006BD8AC ret
}

// BroLvl_omaheach_Wait_SetGoalNodeByTargetname_first_88_chain_node_2 (006C5350): calls Scr_Wait, BroLvl_omaheach_SetGoalNodeByTargetname ("first_88_chain_node_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_omaha_beach_Nest1, BroLvl_omaha_beach_DepotDrones
void BroLvl_omaheach_Wait_SetGoalNodeByTargetname_first_88_chain_node_2(X86Context& c) {
    Push(c, c.ecx);  // 006C5350 push ecx
    Push(c, c.esi);  // 006C5351 push esi
    Push(c, 0x3EE66666u);  // 006C5352 push 0x3EE66666
    CallAt(c, 0x0011E4F0, 0x006C535C);  // 006C5357 call 0x0011E4F0
    c.ecx = c.esp;  // 006C535C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 006C535E mov [esp+0x08], esp
    Push(c, 0x8184E4u);  // 006C5362 push 0x8184E4
    CallAt(c, 0x0011EB50, 0x006C536C);  // 006C5367 call 0x0011EB50
    CallAt(c, 0x00692D20, 0x006C5371);  // 006C536C call 0x00692D20
    c.eax = R32(0x921F94u);  // 006C5371 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C5376 add esp, 0x04
    if (c.eax != 0) {  // 006C537B jz 0x006C5382
        c.eax = c.eax + 0x4u;  // 006C537D add eax, 0x04
        goto loc_006C5384;  // 006C5380 jmp 0x006C5384
    }
    c.eax = 0u;  // 006C5382 xor eax, eax
loc_006C5384:
    c.esi = R32(c.eax);  // 006C5384 mov esi, [eax]
    Push(c, 0xCu);  // 006C5386 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C538E);  // 006C5388 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C538E add esp, 0x04
    if (c.eax != 0) {  // 006C5393 jz 0x006C53A7
        W32(c.eax, 0x7F5BA0u);  // 006C5395 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C4910u);  // 006C539B mov dword ptr [eax+0x04], 0x6C4910
        W32(c.eax + 0x8u, c.esi);  // 006C53A2 mov [eax+0x08], esi
        goto loc_006C53A9;  // 006C53A5 jmp 0x006C53A9
    }
    c.eax = 0u;  // 006C53A7 xor eax, eax
loc_006C53A9:
    Push(c, 0x0u);  // 006C53A9 push 0x00
    Push(c, c.eax);  // 006C53AB push eax
    Push(c, c.esi);  // 006C53AC push esi
    Push(c, 0x0u);  // 006C53AD push 0x00
    Push(c, 0x0u);  // 006C53AF push 0x00
    Push(c, 0x0u);  // 006C53B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C53B9);  // 006C53B3 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006C53B9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C53BE add esp, 0x18
    if (c.eax != 0) {  // 006C53C3 jz 0x006C53CA
        c.eax = c.eax + 0x4u;  // 006C53C5 add eax, 0x04
        goto loc_006C53CC;  // 006C53C8 jmp 0x006C53CC
    }
    c.eax = 0u;  // 006C53CA xor eax, eax
loc_006C53CC:
    c.esi = R32(c.eax);  // 006C53CC mov esi, [eax]
    Push(c, 0xCu);  // 006C53CE push 0x0C
    CallAt(c, R32(0x922928u), 0x006C53D6);  // 006C53D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C53D6 add esp, 0x04
    if (c.eax != 0) {  // 006C53DB jz 0x006C53EF
        W32(c.eax, 0x7F5BA0u);  // 006C53DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B7D70u);  // 006C53E3 mov dword ptr [eax+0x04], 0x6B7D70
        W32(c.eax + 0x8u, c.esi);  // 006C53EA mov [eax+0x08], esi
        goto loc_006C53F1;  // 006C53ED jmp 0x006C53F1
    }
    c.eax = 0u;  // 006C53EF xor eax, eax
loc_006C53F1:
    Push(c, 0x0u);  // 006C53F1 push 0x00
    Push(c, c.eax);  // 006C53F3 push eax
    Push(c, c.esi);  // 006C53F4 push esi
    Push(c, 0x0u);  // 006C53F5 push 0x00
    Push(c, 0x0u);  // 006C53F7 push 0x00
    Push(c, 0x0u);  // 006C53F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C5401);  // 006C53FB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C5401 add esp, 0x18
    c.esi = Pop(c);  // 006C5404 pop esi
    c.ecx = Pop(c);  // 006C5405 pop ecx
    return Ret(c);  // 006C5406 ret
}

// BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_objective_complete_6 (006CBA50): calls ScrWait_NotifyName ("objective_complete_6"), Scr_StartThreadFunctor1 (2 times); threads of BroLvl_omaha_beach_EnteringWarehouse
void BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_objective_complete_6(X86Context& c) {
    c.ecx = R32(0x921F94u);  // 006CBA50 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x844u);  // 006CBA56 mov eax, [ecx+0x844]
    c.edx = 0u;  // 006CBA5C xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x5u)) ? 1u : 0u);  // 006CBA61 setnle dl
    c.eax = c.edx;  // 006CBA64 mov eax, edx
    if (c.eax != 0) goto loc_006CBAD7;  // 006CBA68 jnz 0x006CBAD7
    Push(c, 0x815CA0u);  // 006CBA6A push 0x815CA0
    Push(c, c.ecx);  // 006CBA6F push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 006CBA70 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 006CBA73 mov eax, esp
    W32(c.eax, c.ecx);  // 006CBA75 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CBA7C);  // 006CBA77 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006CBA7C mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CBA81 add esp, 0x08
    if (c.eax != 0) {  // 006CBA86 jz 0x006CBA8D
        c.ecx = c.eax + 0x4u;  // 006CBA88 lea ecx, [eax+0x04]
        goto loc_006CBA8F;  // 006CBA8B jmp 0x006CBA8F
    }
    c.ecx = 0u;  // 006CBA8D xor ecx, ecx
loc_006CBA8F:
    c.edx = R32(c.ecx);  // 006CBA8F mov edx, [ecx]
    Push(c, c.ecx);  // 006CBA91 push ecx
    c.eax = c.esp;  // 006CBA92 mov eax, esp
    Push(c, 0x6B23F0u);  // 006CBA94 push 0x6B23F0
    Push(c, 0x0u);  // 006CBA99 push 0x00
    Push(c, 0x0u);  // 006CBA9B push 0x00
    Push(c, 0x0u);  // 006CBA9D push 0x00
    Push(c, 0x0u);  // 006CBA9F push 0x00
    W32(c.eax, c.edx);  // 006CBAA1 mov [eax], edx
    CallAt(c, 0x0011A910, 0x006CBAA8);  // 006CBAA3 call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CBAA8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CBAAD add esp, 0x18
    if (c.eax != 0) {  // 006CBAB2 jz 0x006CBAB9
        c.eax = c.eax + 0x4u;  // 006CBAB4 add eax, 0x04
        goto loc_006CBABB;  // 006CBAB7 jmp 0x006CBABB
    }
    c.eax = 0u;  // 006CBAB9 xor eax, eax
loc_006CBABB:
    c.eax = R32(c.eax);  // 006CBABB mov eax, [eax]
    Push(c, c.ecx);  // 006CBABD push ecx
    c.ecx = c.esp;  // 006CBABE mov ecx, esp
    Push(c, 0x6C9050u);  // 006CBAC0 push 0x6C9050
    Push(c, 0x0u);  // 006CBAC5 push 0x00
    Push(c, 0x0u);  // 006CBAC7 push 0x00
    Push(c, 0x0u);  // 006CBAC9 push 0x00
    Push(c, 0x0u);  // 006CBACB push 0x00
    W32(c.ecx, c.eax);  // 006CBACD mov [ecx], eax
    CallAt(c, 0x0011A910, 0x006CBAD4);  // 006CBACF call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006CBAD4 add esp, 0x18
loc_006CBAD7:
    return Ret(c);  // 006CBAD7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006926B0) { decomp::BroLvl_omaheach_Wait_FreeSound_smk_ruin_plume_md_a(ctx); }
DECOMP_FUNC(00694FD0) { decomp::BroLvl_omaheach_PlaySound_GetOrigin_vehicle_explode(ctx); }
DECOMP_FUNC(006951E0) { decomp::BroLvl_omaheach_EndOnString_GetEntArray_radio_dead(ctx); }
DECOMP_FUNC(00695600) { decomp::BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_04_stopwatch(ctx); }
DECOMP_FUNC(00695970) { decomp::BroLvl_omaheach_EndOnString_Client_GetButton1_player_fired(ctx); }
DECOMP_FUNC(00697430) { decomp::BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_HashScriptString_delete(ctx); }
DECOMP_FUNC(006974F0) { decomp::BroLvl_omaheach_ScrSentient_SetFloat_18_SetFloat_7e4_targetname(ctx); }
DECOMP_FUNC(00698910) { decomp::BroLvl_omaheach_RandomInt_PlaySoundWithNotify_SQD_HAW_INA_02_Incoming(ctx); }
DECOMP_FUNC(006999B0) { decomp::BroLvl_omaheach_Call(ctx); }
DECOMP_FUNC(0069A110) { decomp::BroLvl_omaheach_UseAnimTree_SetFlaggedAnimKnobAll_omaha_wounded(ctx); }
DECOMP_FUNC(0069A1C0) { decomp::BroLvl_omaha_beach_TankCoverLines(ctx); }
DECOMP_FUNC(006B3FB0) { decomp::BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_higgins_prop(ctx); }
DECOMP_FUNC(006BD830) { decomp::BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_gameplay_start(ctx); }
DECOMP_FUNC(006C5350) { decomp::BroLvl_omaheach_Wait_SetGoalNodeByTargetname_first_88_chain_node_2(ctx); }
DECOMP_FUNC(006CBA50) { decomp::BroLvl_omaheach_ScrWait_NotifyName_StartThreadFunctor1_objective_complete_6(ctx); }
