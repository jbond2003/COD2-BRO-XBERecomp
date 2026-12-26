// script / OMAHEACH mission section, agent 2 round 37: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaha_beach_SetCutsceneModels (00693FF0): calls the script interface's GScr_FindZone ("omaha_beach_cutscene"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_hawkomh2_Lod0"), the script interface's GScr_SetModel ("c_brookomh2_Lod0"), the script interface's GScr_SetModel ("c_kellyomh2_Lod0"), the script interface's GScr_SetModel ("c_schmitomh2_lod0"); in an SEH frame, its script strings released
void BroLvl_omaha_beach_SetCutsceneModels(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00693FF0 push 0xFFFFFFFF
    Push(c, 0x35B7F8u);  // 00693FF2 push 0x35B7F8
    c.eax = R32(c.fs_base);  // 00693FF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00693FFD push eax
    W32(c.fs_base, c.esp);  // 00693FFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00694005 sub esp, 0x08
    Push(c, c.esi);  // 00694008 push esi
    Push(c, 0x815C34u);  // 00694009 push 0x815C34
    c.ecx = c.esp + 0x8u;  // 0069400E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694017);  // 00694012 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00694017 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0069401B push eax
    W32(c.esp + 0x18u, 0x0u);  // 0069401C mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x0069402A);  // 00694024 call [0x00922494]
    c.ecx = R32(0x921F94u);  // 0069402A mov ecx, [0x00921F94]
    W32(c.ecx + 0xA20u, c.eax);  // 00694030 mov [ecx+0xA20], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00694036 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00694039 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0069403C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00694040 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00694049);  // 00694044 call 0x0011D640
    c.edx = R32(0x921F94u);  // 00694049 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA20u);  // 0069404F mov eax, [edx+0xA20]
    Push(c, 0x0u);  // 00694055 push 0x00
    Push(c, c.eax);  // 00694057 push eax
    CallAt(c, R32(0x9224A4u), 0x0069405E);  // 00694058 call [0x009224A4]
    c.eax = R32(0x921F94u);  // 0069405E mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA20u);  // 00694063 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 00694069 push ecx
    CallAt(c, 0x0011E780, 0x0069406F);  // 0069406A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0069406F add esp, 0x0C
    Push(c, 0x815C24u);  // 00694072 push 0x815C24
    c.ecx = c.esp + 0x8u;  // 00694077 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694080);  // 0069407B call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00694080 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA20u);  // 00694085 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x8A0u);  // 0069408B mov eax, [eax+0x8A0]
    Push(c, c.ecx);  // 00694091 push ecx
    c.edx = c.esp + 0x8u;  // 00694092 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00694096 push edx
    Push(c, c.eax);  // 00694097 push eax
    W32(c.esp + 0x20u, 0x1u);  // 00694098 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x006940A6);  // 006940A0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006940A6 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006940A9 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006940AD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006940B6);  // 006940B1 call 0x0011D640
    Push(c, 0x815C10u);  // 006940B6 push 0x815C10
    c.ecx = c.esp + 0x8u;  // 006940BB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006940C4);  // 006940BF call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006940C4 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA20u);  // 006940C9 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x854u);  // 006940CF mov eax, [eax+0x854]
    Push(c, c.ecx);  // 006940D5 push ecx
    c.ecx = c.esp + 0x8u;  // 006940D6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006940DA push ecx
    Push(c, c.eax);  // 006940DB push eax
    W32(c.esp + 0x20u, 0x2u);  // 006940DC mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x006940EA);  // 006940E4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006940EA add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 006940ED lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006940F1 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006940FA);  // 006940F5 call 0x0011D640
    Push(c, 0x815BFCu);  // 006940FA push 0x815BFC
    c.ecx = c.esp + 0x8u;  // 006940FF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00694108);  // 00694103 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00694108 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA20u);  // 0069410D mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x840u);  // 00694113 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 00694119 push ecx
    c.edx = c.esp + 0x8u;  // 0069411A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0069411E push edx
    Push(c, c.eax);  // 0069411F push eax
    W32(c.esp + 0x20u, 0x3u);  // 00694120 mov dword ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922548u), 0x0069412E);  // 00694128 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0069412E add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00694131 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00694135 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0069413E);  // 00694139 call 0x0011D640
    Push(c, 0x815BE8u);  // 0069413E push 0x815BE8
    c.ecx = c.esp + 0xCu;  // 00694143 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069414C);  // 00694147 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069414C mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA20u);  // 00694151 mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0x968u);  // 00694157 mov eax, [eax+0x968]
    Push(c, c.ecx);  // 0069415D push ecx
    c.ecx = c.esp + 0xCu;  // 0069415E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00694162 push ecx
    Push(c, c.eax);  // 00694163 push eax
    W32(c.esp + 0x20u, 0x4u);  // 00694164 mov dword ptr [esp+0x20], 0x04
    CallAt(c, R32(0x922548u), 0x00694172);  // 0069416C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00694172 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00694175 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00694179 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00694182);  // 0069417D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00694182 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00694186 pop esi
    W32(c.fs_base, c.ecx);  // 00694187 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0069418E add esp, 0x14
    return Ret(c);  // 00694191 ret
}

// BroLvl_omaheach_EndOnString_GetTagOrigin_player_boat_done (00696830): calls Scr_EndOnString ("player_boat_done"), the script interface's GScr_GetTagOrigin ("tag_flash_f"), the script interface's GScr_Spawn ("script_origin"), the script interface's Ent_AttachToTagChecked ("tag_flash_f"), the script interface's GScr_PlaySound ("lci_front_gun"), the script interface's Scr_RandomFloat, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_GetTagOrigin_player_boat_done(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00696830 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00696836 push 0xFFFFFFFF
    Push(c, 0x35BB00u);  // 00696838 push 0x35BB00
    Push(c, c.eax);  // 0069683D push eax
    c.eax = R32(0x921F94u);  // 0069683E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00696843 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0069684A sub esp, 0x20
    ua = c.eax;
    Push(c, c.esi);  // 0069684F push esi
    Push(c, c.edi);  // 00696850 push edi
    if (ua != 0) {  // 00696851 jz 0x00696858
        c.ecx = c.eax + 0x4u;  // 00696853 lea ecx, [eax+0x04]
        goto loc_0069685A;  // 00696856 jmp 0x0069685A
    }
    c.ecx = 0u;  // 00696858 xor ecx, ecx
loc_0069685A:
    Push(c, 0x815F04u);  // 0069685A push 0x815F04
    Push(c, c.ecx);  // 0069685F push ecx
    c.ecx = R32(c.ecx);  // 00696860 mov ecx, [ecx]
    c.eax = c.esp;  // 00696862 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00696864 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00696868 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069686F);  // 0069686A call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0069686F add esp, 0x08
    Push(c, 0x815F18u);  // 00696872 push 0x815F18
    c.ecx = c.esp + 0xCu;  // 00696877 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00696880);  // 0069687B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00696880 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 00696886 mov eax, [edx+0x8BC]
    LoadSS(c, 0, R32(0x922EB8u));  // 0069688C movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x8u;  // 00696894 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00696898 push ecx
    c.edx = c.esp + 0x14u;  // 00696899 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069689D push edx
    Push(c, c.eax);  // 0069689E push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0069689F mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006968A7 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006968AD movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006968B3 movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x006968BF);  // 006968B9 call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 006968BF mov ecx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 006968C3 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x24u);  // 006968C7 mov edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.ecx);  // 006968CB mov [esp+0x2C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 006968CF or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006968D2 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006968D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 006968D9 mov [esp+0x1C], eax
    W32(c.esp + 0x24u, c.edx);  // 006968DD mov [esp+0x24], edx
    W32(c.esp + 0x30u, c.edi);  // 006968E1 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006968EA);  // 006968E5 call 0x0011D640
    Push(c, 0x83AB88u);  // 006968EA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006968EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006968F8);  // 006968F3 call 0x0011EB50
    Push(c, 0x0u);  // 006968F8 push 0x00
    c.eax = c.esp + 0x20u;  // 006968FA lea eax, [esp+0x20]
    Push(c, c.eax);  // 006968FE push eax
    c.ecx = c.esp + 0x10u;  // 006968FF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00696903 push ecx
    W32(c.esp + 0x3Cu, 0x1u);  // 00696904 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9222F0u), 0x00696912);  // 0069690C call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00696912 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00696915 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00696919 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 0069691B mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00696924);  // 0069691F call 0x0011D640
    Push(c, 0x815F18u);  // 00696924 push 0x815F18
    c.ecx = c.esp + 0xCu;  // 00696929 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00696932);  // 0069692D call 0x0011EB50
    c.edx = R32(0x921F94u);  // 00696932 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 00696938 mov eax, [edx+0x8BC]
    c.ecx = c.esp + 0x8u;  // 0069693E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00696942 push ecx
    Push(c, c.eax);  // 00696943 push eax
    Push(c, c.esi);  // 00696944 push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 00696945 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9224F8u), 0x00696953);  // 0069694D call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00696953 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00696956 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 0069695A mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00696963);  // 0069695E call 0x0011D640
    goto loc_00696970;  // 00696963 jmp 0x00696970
loc_00696970:
    Push(c, 0x815EB8u);  // 00696970 push 0x815EB8
    c.ecx = c.esp + 0x10u;  // 00696975 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069697E);  // 00696979 call 0x0011EB50
    Push(c, 0x0u);  // 0069697E push 0x00
    Push(c, 0x0u);  // 00696980 push 0x00
    Push(c, 0x0u);  // 00696982 push 0x00
    c.edx = c.esp + 0x18u;  // 00696984 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00696988 push edx
    Push(c, c.esi);  // 00696989 push esi
    W32(c.esp + 0x44u, 0x3u);  // 0069698A mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221DCu), 0x00696998);  // 00696992 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00696998 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069699B lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 0069699F mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006969A8);  // 006969A3 call 0x0011D640
    Push(c, 0x3F000000u);  // 006969A8 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x006969B3);  // 006969AD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006969B3 fadd [0x0083ECA0]
    FstpF(c, c.esp);  // 006969B9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006969C1);  // 006969BC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006969C1 add esp, 0x04
    goto loc_00696970;  // 006969C4 jmp 0x00696970
}

// BroLvl_omaheach_PlaySound_Wait_MONS1_Event4_PFaust_FIRE (0069A61A): calls the script interface's GScr_PlaySound ("MONS1_Event4_PFaust_FIRE"), Scr_Wait, the script interface's GScr_Delete, Scr_Wait, the script interface's GScr_GetNode ("targetname", "tk_safe"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's ScrEnt_SetHealth, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308; in an SEH frame, its script strings released
void BroLvl_omaheach_PlaySound_Wait_MONS1_Event4_PFaust_FIRE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0069A61A lea ebx, [ebx]
loc_0069A620:
    Push(c, 0x816350u);  // 0069A620 push 0x816350
    c.ecx = c.esp + 0x18u;  // 0069A625 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069A62E);  // 0069A629 call 0x0011EB50
    Push(c, 0x0u);  // 0069A62E push 0x00
    Push(c, 0x0u);  // 0069A630 push 0x00
    Push(c, 0x0u);  // 0069A632 push 0x00
    c.edx = c.esp + 0x20u;  // 0069A634 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069A638 push edx
    Push(c, c.edi);  // 0069A639 push edi
    W32(c.esp + 0x58u, 0x5u);  // 0069A63A mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221DCu), 0x0069A648);  // 0069A642 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069A648 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0069A64B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0069A64F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A658);  // 0069A653 call 0x0011D640
    Push(c, 0x3F000000u);  // 0069A658 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0069A662);  // 0069A65D call 0x0011E4F0
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0069A662 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 0069A666 subss xmm0, [0x0083EB24]
    c.eax = 0u;  // 0069A66E xor eax, eax
    c.esp = c.esp + 0x4u;  // 0069A670 add esp, 0x04
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0069A673 cvttss2si ebx, xmm0
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0069A679 setnle al
    if (c.eax != 0) goto loc_0069A620;  // 0069A67E jnz 0x0069A620
    Push(c, c.edi);  // 0069A680 push edi
    CallAt(c, R32(0x922540u), 0x0069A687);  // 0069A681 call [0x00922540]
    Push(c, 0x3F800000u);  // 0069A687 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069A691);  // 0069A68C call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0069A691 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069A694 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0069A699 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069A6A2);  // 0069A69D call 0x0011EB50
    c.ebx = 0x6u;  // 0069A6A2 mov ebx, 0x06
    Push(c, 0x816348u);  // 0069A6A7 push 0x816348
    c.ecx = c.esp + 0x1Cu;  // 0069A6AC lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebx);  // 0069A6B0 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0069A6B9);  // 0069A6B4 call 0x0011EB50
    Push(c, 0x0u);  // 0069A6B9 push 0x00
    Push(c, 0x0u);  // 0069A6BB push 0x00
    c.eax = c.esp + 0x24u;  // 0069A6BD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069A6C1 push eax
    c.ecx = c.esp + 0x24u;  // 0069A6C2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069A6C6 push ecx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0069A6C7 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221CCu), 0x0069A6D2);  // 0069A6CC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069A6D2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 0069A6D7 mov [esp+0x20], eax
    if (ua == ub) {  // 0069A6DB jnz 0x0069A6E5
        W32(c.esp + 0x20u, 0x0u);  // 0069A6DD mov dword ptr [esp+0x20], 0x00
    }
    c.ecx = c.esp + 0x18u;  // 0069A6E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0069A6E9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0069A6F2);  // 0069A6ED call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0069A6F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0069A6F6 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A6FF);  // 0069A6FA call 0x0011D640
    c.edx = c.esp + 0x20u;  // 0069A6FF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069A703 push edx
    Push(c, c.esi);  // 0069A704 push esi
    CallAt(c, R32(0x922688u), 0x0069A70B);  // 0069A705 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0069A70B add esp, 0x08
    c.eax = 0x32304Cu;  // 0069A70E mov eax, 0x32304C
    Push(c, c.eax);  // 0069A713 push eax
    Push(c, c.ecx);  // 0069A714 push ecx
    c.eax = c.esp;  // 0069A715 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069A717 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069A71B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069A722);  // 0069A71D call 0x0011E570
    Push(c, 0x96u);  // 0069A722 push 0x96
    Push(c, c.esi);  // 0069A727 push esi
    CallAt(c, R32(0x922B94u), 0x0069A72E);  // 0069A728 call [0x00922B94]
    Push(c, 0x0u);  // 0069A72E push 0x00
    Push(c, c.esi);  // 0069A730 push esi
    CallAt(c, R32(0x922D14u), 0x0069A737);  // 0069A731 call [0x00922D14]
    Push(c, 0x0u);  // 0069A737 push 0x00
    Push(c, c.esi);  // 0069A739 push esi
    CallAt(c, R32(0x922D24u), 0x0069A740);  // 0069A73A call [0x00922D24]
    c.ecx = R32(c.esp + 0x5Cu);  // 0069A740 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x20u;  // 0069A744 add esp, 0x20
    c.edi = Pop(c);  // 0069A747 pop edi
    c.esi = Pop(c);  // 0069A748 pop esi
    c.ebp = Pop(c);  // 0069A749 pop ebp
    W32(c.fs_base, c.ecx);  // 0069A74A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069A751 pop ebx
    c.esp = c.esp + 0x38u;  // 0069A752 add esp, 0x38
    return Ret(c);  // 0069A755 ret
}

// BroLvl_omaha_beach_AllClearLines (0069A760): calls the script interface's 0x176B0, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("death"), the script interface's Scr_QueueNotify, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("all clear sarge!"), the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_ALC_01_AllClearSa"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("nice shooting!"), the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_CHA_01_NiceShooti") (notify hashes 0xFFFFFFFF, 0xB062D73C, 0x3F000000); in an SEH frame, its script strings released
void BroLvl_omaha_beach_AllClearLines(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0069A760 push 0xFFFFFFFF
    Push(c, 0x35BF60u);  // 0069A762 push 0x35BF60
    c.eax = R32(c.fs_base);  // 0069A767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A76D push eax
    W32(c.fs_base, c.esp);  // 0069A76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069A775 sub esp, 0x08
    Push(c, c.esi);  // 0069A778 push esi
    c.esi = R32(c.esp + 0x20u);  // 0069A779 mov esi, [esp+0x20]
    Push(c, 0x1u);  // 0069A77D push 0x01
    Push(c, c.esi);  // 0069A77F push esi
    CallAt(c, R32(0x922B8Cu), 0x0069A786);  // 0069A780 call [0x00922B8C]
    Push(c, 0x0u);  // 0069A786 push 0x00
    Push(c, c.esi);  // 0069A788 push esi
    CallAt(c, R32(0x922520u), 0x0069A78F);  // 0069A789 call [0x00922520]
    c.esp = c.esp + 0x10u;  // 0069A78F add esp, 0x10
    Push(c, 0x831F60u);  // 0069A792 push 0x831F60
    Push(c, c.ecx);  // 0069A797 push ecx
    c.ecx = c.esp;  // 0069A798 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0069A79A mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 0069A79E mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0069A7A5);  // 0069A7A0 call 0x0011E750
    c.eax = R32(0x921F94u);  // 0069A7A5 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0xA74u);  // 0069A7AA mov edx, [eax+0xA74]
    c.esp = c.esp + 0x8u;  // 0069A7B0 add esp, 0x08
    c.edx = c.edx - 1u;  // 0069A7B3 dec edx
    W32(c.eax + 0xA74u, c.edx);  // 0069A7B4 mov [eax+0xA74], edx
    c.eax = R32(0x921F94u);  // 0069A7BA mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA74u);  // 0069A7BF mov ecx, [eax+0xA74]
    if (int32_t(c.ecx) <= 0) {  // 0069A7C7 jnle 0x0069A8C2
        c.eax = R32(c.eax + 0x4u);  // 0069A7CD mov eax, [eax+0x04]
        Push(c, 0xB062D73Cu);  // 0069A7D0 push 0xB062D73C
        Push(c, c.eax);  // 0069A7D5 push eax
        CallAt(c, R32(0x9221A4u), 0x0069A7DC);  // 0069A7D6 call [0x009221A4]
        c.eax = R32(0x921F94u);  // 0069A7DC mov eax, [0x00921F94]
        c.ecx = R32(c.eax + 0x9E4u);  // 0069A7E1 mov ecx, [eax+0x9E4]
        c.esp = c.esp + 0x8u;  // 0069A7E7 add esp, 0x08
        ua = c.ecx;
        Push(c, 0x3F000000u);  // 0069A7EC push 0x3F000000
        if (ua == 0) {  // 0069A7F1 jnz 0x0069A86A
            CallAt(c, 0x0011E4F0, 0x0069A7F8);  // 0069A7F3 call 0x0011E4F0
            Push(c, 0x8163C4u);  // 0069A7F8 push 0x8163C4
            CallAt(c, 0x005B45B0, 0x0069A802);  // 0069A7FD call 0x005B45B0
            c.esp = c.esp + 0x8u;  // 0069A802 add esp, 0x08
            Push(c, 0x7F5A88u);  // 0069A805 push 0x7F5A88
            c.ecx = c.esp + 0x8u;  // 0069A80A lea ecx, [esp+0x08]
            CallAt(c, 0x0011EB50, 0x0069A813);  // 0069A80E call 0x0011EB50
            c.ecx = R32(0x921F94u);  // 0069A813 mov ecx, [0x00921F94]
            c.eax = R32(c.ecx + 0x968u);  // 0069A819 mov eax, [ecx+0x968]
            Push(c, 0x0u);  // 0069A81F push 0x00
            Push(c, 0x0u);  // 0069A821 push 0x00
            c.edx = c.esp + 0xCu;  // 0069A823 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0069A827 push edx
            Push(c, c.eax);  // 0069A828 push eax
            W32(c.esp + 0x24u, 0x0u);  // 0069A829 mov dword ptr [esp+0x24], 0x00
            CallAt(c, R32(0x92220Cu), 0x0069A837);  // 0069A831 call [0x0092220C]
            c.esp = c.esp + 0x10u;  // 0069A837 add esp, 0x10
            c.ecx = c.esp + 0x4u;  // 0069A83A lea ecx, [esp+0x04]
            W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069A83E mov dword ptr [esp+0x14], 0xFFFFFFFF
            CallAt(c, 0x0011D640, 0x0069A84B);  // 0069A846 call 0x0011D640
            c.eax = R32(0x921F94u);  // 0069A84B mov eax, [0x00921F94]
            W32(c.eax + 0x9E4u, 0x1u);  // 0069A850 mov dword ptr [eax+0x9E4], 0x01
            c.ecx = R32(c.esp + 0xCu);  // 0069A85A mov ecx, [esp+0x0C]
            W32(c.fs_base, c.ecx);  // 0069A85E mov fs:[0x00000000], ecx
            c.esi = Pop(c);  // 0069A865 pop esi
            c.esp = c.esp + 0x14u;  // 0069A866 add esp, 0x14
            return Ret(c);  // 0069A869 ret
        }
        CallAt(c, 0x0011E4F0, 0x0069A86F);  // 0069A86A call 0x0011E4F0
        Push(c, 0x8163B4u);  // 0069A86F push 0x8163B4
        CallAt(c, 0x005B45B0, 0x0069A879);  // 0069A874 call 0x005B45B0
        c.esp = c.esp + 0x8u;  // 0069A879 add esp, 0x08
        Push(c, 0x816398u);  // 0069A87C push 0x816398
        c.ecx = c.esp + 0xCu;  // 0069A881 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0069A88A);  // 0069A885 call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 0069A88A mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x968u);  // 0069A890 mov eax, [ecx+0x968]
        Push(c, 0x0u);  // 0069A896 push 0x00
        Push(c, 0x0u);  // 0069A898 push 0x00
        c.edx = c.esp + 0x10u;  // 0069A89A lea edx, [esp+0x10]
        Push(c, c.edx);  // 0069A89E push edx
        Push(c, c.eax);  // 0069A89F push eax
        W32(c.esp + 0x24u, 0x1u);  // 0069A8A0 mov dword ptr [esp+0x24], 0x01
        CallAt(c, R32(0x92220Cu), 0x0069A8AE);  // 0069A8A8 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0069A8AE add esp, 0x10
        c.ecx = c.esp + 0x8u;  // 0069A8B1 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0069A8B5 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0069A8C2);  // 0069A8BD call 0x0011D640
    }
    c.ecx = R32(c.esp + 0xCu);  // 0069A8C2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0069A8C6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069A8CD pop esi
    c.esp = c.esp + 0x14u;  // 0069A8CE add esp, 0x14
    return Ret(c);  // 0069A8D1 ret
}

// BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine3_enemies (006A0920): calls ScrWait_NotifyName ("mine3_enemies"), Scr_GetEntArray ("engineer_killaz2"), BroScr_ArrayThread, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("More krauts!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04r_SMI_Morekraut"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_KASSPASS ("Cover those engineers, goddammit!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E04L02_HAW_CoverThose"), Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_AllClearLines; in an SEH frame, its script strings released
void BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine3_enemies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A0920 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0926 push 0xFFFFFFFF
    Push(c, 0x35C6E0u);  // 006A0928 push 0x35C6E0
    Push(c, c.eax);  // 006A092D push eax
    c.eax = R32(0x921F94u);  // 006A092E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A0933 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006A093A sub esp, 0x14
    Push(c, c.ebx);  // 006A093D push ebx
    c.ebx = 0u;  // 006A093E xor ebx, ebx
    if (c.eax != c.ebx) {  // 006A0942 jz 0x006A0949
        c.ecx = c.eax + 0x4u;  // 006A0944 lea ecx, [eax+0x04]
        goto loc_006A094B;  // 006A0947 jmp 0x006A094B
    }
    c.ecx = 0u;  // 006A0949 xor ecx, ecx
loc_006A094B:
    Push(c, 0x816CC4u);  // 006A094B push 0x816CC4
    Push(c, c.ecx);  // 006A0950 push ecx
    c.ecx = R32(c.ecx);  // 006A0951 mov ecx, [ecx]
    c.eax = c.esp;  // 006A0953 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006A0955 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006A0959 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A0960);  // 006A095B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006A0960 add esp, 0x08
    W32(c.esp + 0xCu, c.ebx);  // 006A0963 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006A0967 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006A096B mov [esp+0x14], ebx
    Push(c, 0x816ECCu);  // 006A096F push 0x816ECC
    c.ecx = c.esp + 0x8u;  // 006A0974 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 006A0978 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006A0981);  // 006A097C call 0x0011EB50
    Push(c, c.ebx);  // 006A0981 push ebx
    c.edx = c.esp + 0x10u;  // 006A0982 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006A0986 push edx
    c.eax = 0xD786B4Cu;  // 006A0987 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A098C push eax
    c.eax = c.esp + 0x10u;  // 006A098D lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A0991 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006A0992 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006A099C);  // 006A0997 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A099C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006A099F lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006A09A3 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006A09AC);  // 006A09A7 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006A09AC mov ecx, [esp+0x14]
    c.edx = R32(0x921F94u);  // 006A09B0 mov edx, [0x00921F94]
    Push(c, c.ecx);  // 006A09B6 push ecx
    c.eax = c.esp;  // 006A09B7 mov eax, esp
    W32(c.edx + 0xA74u, c.ecx);  // 006A09B9 mov [edx+0xA74], ecx
    W32(c.eax, 0x69A760u);  // 006A09BF mov dword ptr [eax], 0x69A760
    c.eax = c.esp + 0x10u;  // 006A09C5 lea eax, [esp+0x10]
    W32(c.esp + 0xCu, c.esp);  // 006A09C9 mov [esp+0x0C], esp
    Push(c, c.eax);  // 006A09CD push eax
    CallAt(c, 0x001A75D0, 0x006A09D3);  // 006A09CE call 0x001A75D0
    Push(c, 0x40000000u);  // 006A09D3 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006A09DD);  // 006A09D8 call 0x0011E4F0
    Push(c, 0x816EBCu);  // 006A09DD push 0x816EBC
    CallAt(c, 0x005B45B0, 0x006A09E7);  // 006A09E2 call 0x005B45B0
    c.esp = c.esp + 0x10u;  // 006A09E7 add esp, 0x10
    Push(c, 0x816EA0u);  // 006A09EA push 0x816EA0
    c.ecx = c.esp + 0x8u;  // 006A09EF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A09F8);  // 006A09F3 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006A09F8 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 006A09FE mov eax, [ecx+0x968]
    Push(c, c.ebx);  // 006A0A04 push ebx
    Push(c, c.ebx);  // 006A0A05 push ebx
    c.edx = c.esp + 0xCu;  // 006A0A06 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006A0A0A push edx
    Push(c, c.eax);  // 006A0A0B push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006A0A0C mov byte ptr [esp+0x30], 0x02
    CallAt(c, R32(0x92220Cu), 0x006A0A17);  // 006A0A11 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A0A17 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006A0A1A lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006A0A1E mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006A0A27);  // 006A0A22 call 0x0011D640
    Push(c, 0x40400000u);  // 006A0A27 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006A0A31);  // 006A0A2C call 0x0011E4F0
    Push(c, 0x816E7Cu);  // 006A0A31 push 0x816E7C
    CallAt(c, 0x0052CD50, 0x006A0A3B);  // 006A0A36 call 0x0052CD50
    c.esp = c.esp + 0x8u;  // 006A0A3B add esp, 0x08
    Push(c, 0x816E60u);  // 006A0A3E push 0x816E60
    c.ecx = c.esp + 0x8u;  // 006A0A43 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A0A4C);  // 006A0A47 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A0A4C mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006A0A51 mov eax, [eax+0x8A0]
    Push(c, c.ebx);  // 006A0A57 push ebx
    Push(c, c.ebx);  // 006A0A58 push ebx
    c.ecx = c.esp + 0xCu;  // 006A0A59 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006A0A5D push ecx
    Push(c, c.eax);  // 006A0A5E push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 006A0A5F mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x92220Cu), 0x006A0A6A);  // 006A0A64 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A0A6A add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006A0A6D lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006A0A71 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006A0A7A);  // 006A0A75 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 006A0A7A mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006A0A80 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 006A0A88 jz 0x006A0A93
        Push(c, c.eax);  // 006A0A8A push eax
        CallAt(c, 0x002F5E10, 0x006A0A90);  // 006A0A8B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A0A90 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006A0A93 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006A0A97 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A0A9E pop ebx
    c.esp = c.esp + 0x20u;  // 006A0A9F add esp, 0x20
    return Ret(c);  // 006A0AA2 ret
}

// BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_14 (006A6D80): calls the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetFloat_0c, the script interface's GScr_HudSetTextByHash, the script interface's GScr_GetTime, the script interface's Client_GetFlag20, the script interface's GScr_GetTime, the script interface's GScr_HudDestroy, Scr_WaitFrames, the script interface's Client_GetFlag20, the script interface's GScr_HudSetTextByHash, the script interface's GScr_HudDestroy, Scr_StartThreadFunctor1
void BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_14(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 006A6D80 sub esp, 0x08
    Push(c, c.esi);  // 006A6D83 push esi
    c.eax = c.esp + 0x8u;  // 006A6D84 lea eax, [esp+0x08]
    Push(c, c.edi);  // 006A6D88 push edi
    Push(c, c.eax);  // 006A6D89 push eax
    CallAt(c, R32(0x92248Cu), 0x006A6D90);  // 006A6D8A call [0x0092248C]
    c.eax = R32(c.eax);  // 006A6D90 mov eax, [eax]
    Push(c, 0x1u);  // 006A6D92 push 0x01
    Push(c, c.eax);  // 006A6D94 push eax
    W32(c.esp + 0x14u, c.eax);  // 006A6D95 mov [esp+0x14], eax
    CallAt(c, R32(0x922A58u), 0x006A6D9F);  // 006A6D99 call [0x00922A58]
    c.ecx = R32(c.esp + 0x14u);  // 006A6D9F mov ecx, [esp+0x14]
    Push(c, 0x146u);  // 006A6DA3 push 0x146
    Push(c, c.ecx);  // 006A6DA8 push ecx
    CallAt(c, R32(0x922A48u), 0x006A6DAF);  // 006A6DA9 call [0x00922A48]
    c.edx = R32(c.esp + 0x1Cu);  // 006A6DAF mov edx, [esp+0x1C]
    Push(c, 0xB0u);  // 006A6DB3 push 0xB0
    Push(c, c.edx);  // 006A6DB8 push edx
    CallAt(c, R32(0x922A50u), 0x006A6DBF);  // 006A6DB9 call [0x00922A50]
    c.eax = R32(c.esp + 0x24u);  // 006A6DBF mov eax, [esp+0x24]
    Push(c, 0x3FB33333u);  // 006A6DC3 push 0x3FB33333
    Push(c, c.eax);  // 006A6DC8 push eax
    CallAt(c, R32(0x922A70u), 0x006A6DCF);  // 006A6DC9 call [0x00922A70]
    Push(c, 0x71566E95u);  // 006A6DCF push 0x71566E95
    CallAt(c, R32(0x922364u), 0x006A6DDA);  // 006A6DD4 call [0x00922364]
    CallAt(c, R32(0x9223C4u), 0x006A6DE0);  // 006A6DDA call [0x009223C4]
    c.ecx = R32(0x921F94u);  // 006A6DE0 mov ecx, [0x00921F94]
    c.edi = c.eax;  // 006A6DE6 mov edi, eax
    c.eax = R32(c.ecx + 0x7F8u);  // 006A6DE8 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 006A6DEE push eax
    c.esi = 0u;  // 006A6DEF xor esi, esi
    CallAt(c, R32(0x922810u), 0x006A6DF7);  // 006A6DF1 call [0x00922810]
    c.esp = c.esp + 0x2Cu;  // 006A6DF7 add esp, 0x2C
    if (c.eax != 0) goto loc_006A6E46;  // 006A6DFC jnz 0x006A6E46
    c.edi = c.edi;  // 006A6DFE mov edi, edi
loc_006A6E00:
    CallAt(c, R32(0x9223C4u), 0x006A6E06);  // 006A6E00 call [0x009223C4]
    c.eax = c.eax - c.edi;  // 006A6E06 sub eax, edi
    if (int32_t(c.eax) <= int32_t(0x1F40u)) goto loc_006A6E26;  // 006A6E0D jle 0x006A6E26
    if (c.esi != 0) goto loc_006A6E26;  // 006A6E11 jnz 0x006A6E26
    c.edx = c.esp + 0x8u;  // 006A6E13 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006A6E17 push edx
    CallAt(c, R32(0x92291Cu), 0x006A6E1E);  // 006A6E18 call [0x0092291C]
    c.esp = c.esp + 0x4u;  // 006A6E1E add esp, 0x04
    c.esi = 0x1u;  // 006A6E21 mov esi, 0x01
loc_006A6E26:
    Push(c, 0x0u);  // 006A6E26 push 0x00
    CallAt(c, 0x0011E540, 0x006A6E2D);  // 006A6E28 call 0x0011E540
    c.eax = R32(0x921F94u);  // 006A6E2D mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006A6E32 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006A6E38 push eax
    CallAt(c, R32(0x922810u), 0x006A6E3F);  // 006A6E39 call [0x00922810]
    c.esp = c.esp + 0x8u;  // 006A6E3F add esp, 0x08
    if (c.eax == 0) goto loc_006A6E00;  // 006A6E44 jz 0x006A6E00
loc_006A6E46:
    Push(c, 0xFFFFFFFFu);  // 006A6E46 push 0xFFFFFFFF
    CallAt(c, R32(0x922364u), 0x006A6E4E);  // 006A6E48 call [0x00922364]
    c.esp = c.esp + 0x4u;  // 006A6E4E add esp, 0x04
    if (c.esi == 0) {  // 006A6E53 jnz 0x006A6E63
        c.ecx = c.esp + 0x8u;  // 006A6E55 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 006A6E59 push ecx
        CallAt(c, R32(0x92291Cu), 0x006A6E60);  // 006A6E5A call [0x0092291C]
        c.esp = c.esp + 0x4u;  // 006A6E60 add esp, 0x04
    }
    c.eax = R32(0x921F94u);  // 006A6E63 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006A6E6A jz 0x006A6E71
        c.eax = c.eax + 0x4u;  // 006A6E6C add eax, 0x04
        goto loc_006A6E73;  // 006A6E6F jmp 0x006A6E73
    }
    c.eax = 0u;  // 006A6E71 xor eax, eax
loc_006A6E73:
    c.edx = R32(c.eax);  // 006A6E73 mov edx, [eax]
    Push(c, c.ecx);  // 006A6E75 push ecx
    c.ecx = c.esp;  // 006A6E76 mov ecx, esp
    Push(c, 0x696B00u);  // 006A6E78 push 0x696B00
    Push(c, 0x0u);  // 006A6E7D push 0x00
    Push(c, 0x0u);  // 006A6E7F push 0x00
    Push(c, 0x0u);  // 006A6E81 push 0x00
    Push(c, 0x0u);  // 006A6E83 push 0x00
    W32(c.ecx, c.edx);  // 006A6E85 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006A6E8C);  // 006A6E87 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006A6E8C add esp, 0x18
    c.edi = Pop(c);  // 006A6E8F pop edi
    c.esi = Pop(c);  // 006A6E90 pop esi
    c.esp = c.esp + 0x8u;  // 006A6E91 add esp, 0x08
    return Ret(c);  // 006A6E94 ret
}

// BroLvl_omaha_beach_Event8cQuietAction (006B27D0): calls the script interface's GScr_GetEntArray ("quiet_action"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_GELA ("***EVENT 8c - HEDGEROWS/CLEAR ANTI-TANK GUN***"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("sfx: Guy Pissing"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("hint: use melee attack to not alert soldiers"); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event8cQuietAction(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B27D0 push 0xFFFFFFFF
    Push(c, 0x35DB77u);  // 006B27D2 push 0x35DB77
    c.eax = R32(c.fs_base);  // 006B27D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B27DD push eax
    W32(c.fs_base, c.esp);  // 006B27DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B27E5 push ecx
    Push(c, c.esi);  // 006B27E6 push esi
    Push(c, 0x8181B0u);  // 006B27E7 push 0x8181B0
    c.ecx = c.esp + 0x8u;  // 006B27EC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B27F5);  // 006B27F0 call 0x0011EB50
    Push(c, 0x0u);  // 006B27F5 push 0x00
    Push(c, 0x0u);  // 006B27F7 push 0x00
    Push(c, 0x0u);  // 006B27F9 push 0x00
    c.eax = c.esp + 0x10u;  // 006B27FB lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006B27FF push 0xD786B4C
    Push(c, c.eax);  // 006B2804 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006B2805 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B2813);  // 006B280D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2813 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006B2816 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006B281A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006B281C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B2829);  // 006B2824 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B2829 push 0x83AA58
    Push(c, c.ecx);  // 006B282E push ecx
    c.eax = c.esp;  // 006B282F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006B2831 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006B2835 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B283C);  // 006B2837 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B283C mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B2841 add esp, 0x08
    if (c.eax != 0) {  // 006B2846 jz 0x006B284D
        c.eax = c.eax + 0x4u;  // 006B2848 add eax, 0x04
        goto loc_006B284F;  // 006B284B jmp 0x006B284F
    }
    c.eax = 0u;  // 006B284D xor eax, eax
loc_006B284F:
    c.esi = R32(c.eax);  // 006B284F mov esi, [eax]
    Push(c, 0xCu);  // 006B2851 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B2859);  // 006B2853 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B2859 add esp, 0x04
    if (c.eax != 0) {  // 006B285E jz 0x006B2872
        W32(c.eax, 0x7F5BA0u);  // 006B2860 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A2BE0u);  // 006B2866 mov dword ptr [eax+0x04], 0x6A2BE0
        W32(c.eax + 0x8u, c.esi);  // 006B286D mov [eax+0x08], esi
        goto loc_006B2874;  // 006B2870 jmp 0x006B2874
    }
    c.eax = 0u;  // 006B2872 xor eax, eax
loc_006B2874:
    Push(c, 0x0u);  // 006B2874 push 0x00
    Push(c, c.eax);  // 006B2876 push eax
    Push(c, c.esi);  // 006B2877 push esi
    Push(c, 0x0u);  // 006B2878 push 0x00
    Push(c, 0x0u);  // 006B287A push 0x00
    Push(c, 0x0u);  // 006B287C push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B2884);  // 006B287E call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B2884 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B2889 add esp, 0x18
    if (c.eax != 0) {  // 006B288E jz 0x006B2895
        c.eax = c.eax + 0x4u;  // 006B2890 add eax, 0x04
        goto loc_006B2897;  // 006B2893 jmp 0x006B2897
    }
    c.eax = 0u;  // 006B2895 xor eax, eax
loc_006B2897:
    c.esi = R32(c.eax);  // 006B2897 mov esi, [eax]
    Push(c, 0xCu);  // 006B2899 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B28A1);  // 006B289B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B28A1 add esp, 0x04
    if (c.eax != 0) {  // 006B28A6 jz 0x006B28BA
        W32(c.eax, 0x7F5BA0u);  // 006B28A8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695970u);  // 006B28AE mov dword ptr [eax+0x04], 0x695970
        W32(c.eax + 0x8u, c.esi);  // 006B28B5 mov [eax+0x08], esi
        goto loc_006B28BC;  // 006B28B8 jmp 0x006B28BC
    }
    c.eax = 0u;  // 006B28BA xor eax, eax
loc_006B28BC:
    Push(c, 0x0u);  // 006B28BC push 0x00
    Push(c, c.eax);  // 006B28BE push eax
    Push(c, c.esi);  // 006B28BF push esi
    Push(c, 0x0u);  // 006B28C0 push 0x00
    Push(c, 0x0u);  // 006B28C2 push 0x00
    Push(c, 0x0u);  // 006B28C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B28CC);  // 006B28C6 call [0x0092216C]
    Push(c, 0x818180u);  // 006B28CC push 0x818180
    CallAt(c, 0x006025B0, 0x006B28D6);  // 006B28D1 call 0x006025B0
    Push(c, 0x3F800000u);  // 006B28D6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B28E0);  // 006B28DB call 0x0011E4F0
    Push(c, 0x81816Cu);  // 006B28E0 push 0x81816C
    CallAt(c, 0x005B45B0, 0x006B28EA);  // 006B28E5 call 0x005B45B0
    Push(c, 0x3F800000u);  // 006B28EA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B28F4);  // 006B28EF call 0x0011E4F0
    Push(c, 0x81813Cu);  // 006B28F4 push 0x81813C
    CallAt(c, 0x005B45B0, 0x006B28FE);  // 006B28F9 call 0x005B45B0
    c.ecx = R32(c.esp + 0x34u);  // 006B28FE mov ecx, [esp+0x34]
    c.esp = c.esp + 0x2Cu;  // 006B2902 add esp, 0x2C
    W32(c.fs_base, c.ecx);  // 006B2905 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006B290C pop esi
    c.esp = c.esp + 0x10u;  // 006B290D add esp, 0x10
    return Ret(c);  // 006B2910 ret
}

// BroLvl_omaheach_Start_beach_DepotEndFix88 (006B2FB0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("end_street"), ScrWait_NotifyName ("trigger"), Scr_HashName ("objective_complete_13"), the script interface's Scr_QueueNotify, ScrCall_SendGameMessageBoldCStr_GELA ("***EVENT 16 - Destroy Depot***") (notify hash 0xFFFFFFFF); threads of BroLvl_omaha_beach_DepotEndFix88; in an SEH frame, its script strings released
void BroLvl_omaheach_Start_beach_DepotEndFix88(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006B2FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B2FB6 push 0xFFFFFFFF
    Push(c, 0x35DC15u);  // 006B2FB8 push 0x35DC15
    Push(c, c.eax);  // 006B2FBD push eax
    c.eax = R32(0x921F94u);  // 006B2FBE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B2FC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006B2FCA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 006B2FCF push esi
    if (ua != 0) {  // 006B2FD0 jz 0x006B2FD7
        c.eax = c.eax + 0x4u;  // 006B2FD2 add eax, 0x04
        goto loc_006B2FD9;  // 006B2FD5 jmp 0x006B2FD9
    }
    c.eax = 0u;  // 006B2FD7 xor eax, eax
loc_006B2FD9:
    c.esi = R32(c.eax);  // 006B2FD9 mov esi, [eax]
    Push(c, 0xCu);  // 006B2FDB push 0x0C
    CallAt(c, R32(0x922928u), 0x006B2FE3);  // 006B2FDD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B2FE3 add esp, 0x04
    if (c.eax != 0) {  // 006B2FE8 jz 0x006B2FFC
        W32(c.eax, 0x7F5BA0u);  // 006B2FEA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695BF0u);  // 006B2FF0 mov dword ptr [eax+0x04], 0x695BF0
        W32(c.eax + 0x8u, c.esi);  // 006B2FF7 mov [eax+0x08], esi
        goto loc_006B2FFE;  // 006B2FFA jmp 0x006B2FFE
    }
    c.eax = 0u;  // 006B2FFC xor eax, eax
loc_006B2FFE:
    Push(c, 0x0u);  // 006B2FFE push 0x00
    Push(c, c.eax);  // 006B3000 push eax
    Push(c, c.esi);  // 006B3001 push esi
    Push(c, 0x0u);  // 006B3002 push 0x00
    Push(c, 0x0u);  // 006B3004 push 0x00
    Push(c, 0x0u);  // 006B3006 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B300E);  // 006B3008 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B300E mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B3013 add esp, 0x18
    if (c.eax != 0) {  // 006B3018 jz 0x006B301F
        c.eax = c.eax + 0x4u;  // 006B301A add eax, 0x04
        goto loc_006B3021;  // 006B301D jmp 0x006B3021
    }
    c.eax = 0u;  // 006B301F xor eax, eax
loc_006B3021:
    c.esi = R32(c.eax);  // 006B3021 mov esi, [eax]
    Push(c, 0xCu);  // 006B3023 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B302B);  // 006B3025 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B302B add esp, 0x04
    if (c.eax != 0) {  // 006B3030 jz 0x006B3044
        W32(c.eax, 0x7F5BA0u);  // 006B3032 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A4620u);  // 006B3038 mov dword ptr [eax+0x04], 0x6A4620
        W32(c.eax + 0x8u, c.esi);  // 006B303F mov [eax+0x08], esi
        goto loc_006B3046;  // 006B3042 jmp 0x006B3046
    }
    c.eax = 0u;  // 006B3044 xor eax, eax
loc_006B3046:
    Push(c, 0x0u);  // 006B3046 push 0x00
    Push(c, c.eax);  // 006B3048 push eax
    Push(c, c.esi);  // 006B3049 push esi
    Push(c, 0x0u);  // 006B304A push 0x00
    Push(c, 0x0u);  // 006B304C push 0x00
    Push(c, 0x0u);  // 006B304E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3056);  // 006B3050 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B3056 add esp, 0x18
    Push(c, 0x8182F0u);  // 006B3059 push 0x8182F0
    c.ecx = c.esp + 0x8u;  // 006B305E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006B3067);  // 006B3062 call 0x0011EB50
    Push(c, 0x0u);  // 006B3067 push 0x00
    Push(c, 0x0u);  // 006B3069 push 0x00
    Push(c, 0x0u);  // 006B306B push 0x00
    c.eax = c.esp + 0x10u;  // 006B306D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006B3071 push 0xD786B4C
    Push(c, c.eax);  // 006B3076 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006B3077 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B3085);  // 006B307F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B3085 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006B3088 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006B308C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006B308E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B309B);  // 006B3096 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B309B push 0x83AA58
    Push(c, c.ecx);  // 006B30A0 push ecx
    c.eax = c.esp;  // 006B30A1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006B30A3 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006B30A7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B30AE);  // 006B30A9 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B30AE mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B30B3 add esp, 0x08
    if (c.eax != 0) {  // 006B30B8 jz 0x006B30BF
        c.esi = c.eax + 0x4u;  // 006B30BA lea esi, [eax+0x04]
        goto loc_006B30C1;  // 006B30BD jmp 0x006B30C1
    }
    c.esi = 0u;  // 006B30BF xor esi, esi
loc_006B30C1:
    c.ecx = c.esp + 0x8u;  // 006B30C1 lea ecx, [esp+0x08]
    Push(c, 0x8182D8u);  // 006B30C5 push 0x8182D8
    Push(c, c.ecx);  // 006B30CA push ecx
    CallAt(c, 0x0011D890, 0x006B30D0);  // 006B30CB call 0x0011D890
    c.edx = R32(c.eax);  // 006B30D0 mov edx, [eax]
    c.eax = R32(c.esi);  // 006B30D2 mov eax, [esi]
    Push(c, c.edx);  // 006B30D4 push edx
    Push(c, c.eax);  // 006B30D5 push eax
    CallAt(c, R32(0x9221A4u), 0x006B30DC);  // 006B30D6 call [0x009221A4]
    Push(c, 0x8182B8u);  // 006B30DC push 0x8182B8
    CallAt(c, 0x006025B0, 0x006B30E6);  // 006B30E1 call 0x006025B0
    c.ecx = R32(c.esp + 0x20u);  // 006B30E6 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 006B30EA add esp, 0x14
    W32(c.fs_base, c.ecx);  // 006B30ED mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006B30F4 pop esi
    c.esp = c.esp + 0x14u;  // 006B30F5 add esp, 0x14
    return Ret(c);  // 006B30F8 ret
}

// BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_lci_exp (006B39E0): calls the script interface's GScr_UseAnimTree ("omaha_lci_exp"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_Kill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs; in an SEH frame, its script strings released
void BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_lci_exp(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B39E0 push 0xFFFFFFFF
    Push(c, 0x35DCEDu);  // 006B39E2 push 0x35DCED
    c.eax = R32(c.fs_base);  // 006B39E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B39ED push eax
    W32(c.fs_base, c.esp);  // 006B39EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006B39F5 sub esp, 0x34
    Push(c, c.esi);  // 006B39F8 push esi
    Push(c, c.edi);  // 006B39F9 push edi
    Push(c, 0x815AFCu);  // 006B39FA push 0x815AFC
    c.ecx = c.esp + 0xCu;  // 006B39FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006B3A08);  // 006B3A03 call 0x0011EB50
    c.esi = R32(c.esp + 0x4Cu);  // 006B3A08 mov esi, [esp+0x4C]
    c.eax = c.esp + 0x8u;  // 006B3A0C lea eax, [esp+0x08]
    Push(c, c.eax);  // 006B3A10 push eax
    Push(c, c.esi);  // 006B3A11 push esi
    W32(c.esp + 0x4Cu, 0x0u);  // 006B3A12 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9225F0u), 0x006B3A20);  // 006B3A1A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006B3A20 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006B3A23 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006B3A27 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B3A34);  // 006B3A2F call 0x0011D640
    c.edi = R32(0x8CAD48u);  // 006B3A34 mov edi, [0x008CAD48]
    Push(c, 0xCu);  // 006B3A3A push 0x0C
    CallAt(c, R32(0x922928u), 0x006B3A42);  // 006B3A3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B3A42 add esp, 0x04
    if (c.eax != 0) {  // 006B3A47 jz 0x006B3A5B
        W32(c.eax, 0x7F5BA0u);  // 006B3A49 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A6EA0u);  // 006B3A4F mov dword ptr [eax+0x04], 0x6A6EA0
        W32(c.eax + 0x8u, c.esi);  // 006B3A56 mov [eax+0x08], esi
        goto loc_006B3A5D;  // 006B3A59 jmp 0x006B3A5D
    }
    c.eax = 0u;  // 006B3A5B xor eax, eax
loc_006B3A5D:
    Push(c, 0x0u);  // 006B3A5D push 0x00
    Push(c, c.eax);  // 006B3A5F push eax
    Push(c, c.esi);  // 006B3A60 push esi
    Push(c, 0x0u);  // 006B3A61 push 0x00
    Push(c, 0x0u);  // 006B3A63 push 0x00
    Push(c, 0x0u);  // 006B3A65 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3A6D);  // 006B3A67 call [0x0092216C]
    Push(c, c.esi);  // 006B3A6D push esi
    CallAt(c, R32(0x92289Cu), 0x006B3A74);  // 006B3A6E call [0x0092289C]
    c.ecx = c.esp + 0x40u;  // 006B3A74 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006B3A78 push esi
    Push(c, c.ecx);  // 006B3A79 push ecx
    CallAt(c, R32(0x922BA0u), 0x006B3A80);  // 006B3A7A call [0x00922BA0]
    c.edx = R32(c.eax);  // 006B3A80 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006B3A82 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B3A86 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006B3A89 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B3A8D mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 006B3A90 lea eax, [esp+0x54]
    Push(c, c.esi);  // 006B3A94 push esi
    Push(c, c.eax);  // 006B3A95 push eax
    W32(c.esp + 0x40u, c.edx);  // 006B3A96 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x006B3AA0);  // 006B3A9A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B3AA0 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006B3AA2 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B3AA6 mov edx, [eax+0x04]
    Push(c, c.edi);  // 006B3AA9 push edi
    W32(c.esp + 0x4Cu, c.edx);  // 006B3AAA mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006B3AAE mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 006B3AB1 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006B3AB5 push ecx
    c.edx = c.esp + 0x4Cu;  // 006B3AB6 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 006B3ABA push edx
    Push(c, 0x53C1451Eu);  // 006B3ABB push 0x53C1451E
    Push(c, c.esi);  // 006B3AC0 push esi
    W32(c.esp + 0x60u, c.eax);  // 006B3AC1 mov [esp+0x60], eax
    CallAt(c, R32(0x9224C0u), 0x006B3ACB);  // 006B3AC5 call [0x009224C0]
    c.esp = c.esp + 0x3Cu;  // 006B3ACB add esp, 0x3C
    c.eax = c.esp;  // 006B3ACE mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006B3AD0 mov [esp+0x50], esp
    Push(c, c.ecx);  // 006B3AD4 push ecx
    W32(c.eax, 0x0u);  // 006B3AD5 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006B3ADB mov eax, esp
    W32(c.eax, 0x0u);  // 006B3ADD mov dword ptr [eax], 0x00
    W32(c.esp + 0x54u, c.esp);  // 006B3AE3 mov [esp+0x54], esp
    c.eax = 0x199A4u;  // 006B3AE7 mov eax, 0x199A4
    Push(c, c.eax);  // 006B3AEC push eax
    c.ecx = 0x53C1451Eu;  // 006B3AED mov ecx, 0x53C1451E
    Push(c, c.ecx);  // 006B3AF2 push ecx
    Push(c, c.ecx);  // 006B3AF3 push ecx
    c.eax = c.esp;  // 006B3AF4 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 006B3AF6 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 006B3AFA mov [eax], esi
    CallAt(c, 0x0011E650, 0x006B3B01);  // 006B3AFC call 0x0011E650
    c.ecx = R32(c.esp + 0x50u);  // 006B3B01 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x14u;  // 006B3B05 add esp, 0x14
    c.edi = Pop(c);  // 006B3B08 pop edi
    W32(c.fs_base, c.ecx);  // 006B3B09 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006B3B10 pop esi
    c.esp = c.esp + 0x40u;  // 006B3B11 add esp, 0x40
    return Ret(c);  // 006B3B14 ret
}

// BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning (006C32B0): calls the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_WaitTill, the script interface's GScr_GetEntArray ("trigger_nest_1_wave_2"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x9C814421); in an SEH frame, its script strings released
void BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C32B0 push 0xFFFFFFFF
    Push(c, 0x35E994u);  // 006C32B2 push 0x35E994
    c.eax = R32(c.fs_base);  // 006C32B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C32BD push eax
    W32(c.fs_base, c.esp);  // 006C32BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006C32C5 push ecx
    c.eax = R32(c.esp + 0x18u);  // 006C32C6 mov eax, [esp+0x18]
    Push(c, c.esi);  // 006C32CA push esi
    Push(c, 0x0u);  // 006C32CB push 0x00
    Push(c, c.eax);  // 006C32CD push eax
    CallAt(c, R32(0x922520u), 0x006C32D4);  // 006C32CE call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C32D4 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C32D7 push 0x7F6000
    Push(c, c.ecx);  // 006C32DC push ecx
    c.esi = c.eax;  // 006C32DD mov esi, eax
    c.eax = c.esp;  // 006C32DF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C32E1 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C32E5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006C32EC);  // 006C32E7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C32EC add esp, 0x08
    c.eax = 0x6730AE8u;  // 006C32EF mov eax, 0x6730AE8
    Push(c, c.eax);  // 006C32F4 push eax
    Push(c, c.ecx);  // 006C32F5 push ecx
    c.eax = c.esp;  // 006C32F6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C32F8 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C32FC mov [eax], esi
    CallAt(c, 0x0011E570, 0x006C3303);  // 006C32FE call 0x0011E570
    c.eax = R32(0x921F94u);  // 006C3303 mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x960u);  // 006C3308 mov edx, [eax+0x960]
    c.esp = c.esp + 0x8u;  // 006C330E add esp, 0x08
    c.edx = c.edx - 1u;  // 006C3311 dec edx
    W32(c.eax + 0x960u, c.edx);  // 006C3312 mov [eax+0x960], edx
    c.eax = R32(0x921F94u);  // 006C3318 mov eax, [0x00921F94]
    if (R32(c.eax + 0x960u) != 0x2u) goto loc_006C33C3;  // 006C3324 jnz 0x006C33C3
    Push(c, 0x818C8Cu);  // 006C332A push 0x818C8C
    c.ecx = c.esp + 0x8u;  // 006C332F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006C3338);  // 006C3333 call 0x0011EB50
    Push(c, 0x0u);  // 006C3338 push 0x00
    Push(c, 0x0u);  // 006C333A push 0x00
    Push(c, 0x0u);  // 006C333C push 0x00
    c.ecx = c.esp + 0x10u;  // 006C333E lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006C3342 push 0xD786B4C
    Push(c, c.ecx);  // 006C3347 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 006C3348 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006C3356);  // 006C3350 call [0x009221C4]
    Push(c, 0xE2A210CFu);  // 006C3356 push 0xE2A210CF
    Push(c, c.eax);  // 006C335B push eax
    CallAt(c, R32(0x9221A4u), 0x006C3362);  // 006C335C call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006C3362 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 006C3365 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006C3369 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C3376);  // 006C3371 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C3376 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C337D jz 0x006C3384
        c.eax = c.eax + 0x4u;  // 006C337F add eax, 0x04
        goto loc_006C3386;  // 006C3382 jmp 0x006C3386
    }
    c.eax = 0u;  // 006C3384 xor eax, eax
loc_006C3386:
    c.esi = R32(c.eax);  // 006C3386 mov esi, [eax]
    Push(c, 0xCu);  // 006C3388 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C3390);  // 006C338A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C3390 add esp, 0x04
    if (c.eax != 0) {  // 006C3395 jz 0x006C33A9
        W32(c.eax, 0x7F5BA0u);  // 006C3397 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C27C0u);  // 006C339D mov dword ptr [eax+0x04], 0x6C27C0
        W32(c.eax + 0x8u, c.esi);  // 006C33A4 mov [eax+0x08], esi
        goto loc_006C33AB;  // 006C33A7 jmp 0x006C33AB
    }
    c.eax = 0u;  // 006C33A9 xor eax, eax
loc_006C33AB:
    Push(c, 0x0u);  // 006C33AB push 0x00
    Push(c, c.eax);  // 006C33AD push eax
    Push(c, c.esi);  // 006C33AE push esi
    Push(c, 0x0u);  // 006C33AF push 0x00
    Push(c, 0x0u);  // 006C33B1 push 0x00
    Push(c, 0x0u);  // 006C33B3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C33BB);  // 006C33B5 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006C33BB mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006C33C0 add esp, 0x18
loc_006C33C3:
    c.ecx = R32(c.eax + 0x960u);  // 006C33C3 mov ecx, [eax+0x960]
    if (int32_t(c.ecx) > 0) goto loc_006C33E9;  // 006C33CB jnle 0x006C33E9
    c.ecx = R32(c.eax + 0x964u);  // 006C33CD mov ecx, [eax+0x964]
    if (int32_t(c.ecx) > 0) goto loc_006C33E9;  // 006C33D5 jnle 0x006C33E9
    c.edx = R32(c.eax + 0x4u);  // 006C33D7 mov edx, [eax+0x04]
    Push(c, 0x9C814421u);  // 006C33DA push 0x9C814421
    Push(c, c.edx);  // 006C33DF push edx
    CallAt(c, R32(0x9221A4u), 0x006C33E6);  // 006C33E0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006C33E6 add esp, 0x08
loc_006C33E9:
    c.ecx = R32(c.esp + 0x8u);  // 006C33E9 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006C33ED mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C33F4 pop esi
    c.esp = c.esp + 0x10u;  // 006C33F5 add esp, 0x10
    return Ret(c);  // 006C33F8 ret
}

// BroLvl_omaha_beach_BlowBarricadeLines (006CA970): calls the script interface's GScr_GetEntArray ("blow_barricade"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_OMAHEACH ("Now what?"), the script interface's GScr_PlaySoundWithNotify ("OMA_E06L01_SMI_NowWhat"), Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_GELA ("Let those engineers do their job, Smith."), the script interface's GScr_PlaySoundWithNotify ("OMA_E06L02_HAW_LetThoseEn"), Scr_WaitTill; threads of BroLvl_omaha_beach_BarricadeEngineers; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BlowBarricadeLines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006CA970 push 0xFFFFFFFF
    Push(c, 0x35EED4u);  // 006CA972 push 0x35EED4
    c.eax = R32(c.fs_base);  // 006CA977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CA97D push eax
    W32(c.fs_base, c.esp);  // 006CA97E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006CA985 sub esp, 0x08
    Push(c, c.esi);  // 006CA988 push esi
    Push(c, 0x8194D8u);  // 006CA989 push 0x8194D8
    c.ecx = c.esp + 0x8u;  // 006CA98E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CA997);  // 006CA992 call 0x0011EB50
    Push(c, 0x0u);  // 006CA997 push 0x00
    Push(c, 0x0u);  // 006CA999 push 0x00
    Push(c, 0x0u);  // 006CA99B push 0x00
    c.eax = c.esp + 0x10u;  // 006CA99D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006CA9A1 push 0xD786B4C
    Push(c, c.eax);  // 006CA9A6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006CA9A7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x006CA9B5);  // 006CA9AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CA9B5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006CA9B8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006CA9BC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CA9BE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CA9CB);  // 006CA9C6 call 0x0011D640
    Push(c, 0x83AA58u);  // 006CA9CB push 0x83AA58
    Push(c, c.ecx);  // 006CA9D0 push ecx
    c.eax = c.esp;  // 006CA9D1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CA9D3 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006CA9D7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CA9DE);  // 006CA9D9 call 0x0011E750
    Push(c, 0xCu);  // 006CA9DE push 0x0C
    CallAt(c, R32(0x922928u), 0x006CA9E6);  // 006CA9E0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006CA9E6 add esp, 0x0C
    if (c.eax != 0) {  // 006CA9EB jz 0x006CA9FF
        W32(c.eax, 0x7F5BA0u);  // 006CA9ED mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C8060u);  // 006CA9F3 mov dword ptr [eax+0x04], 0x6C8060
        W32(c.eax + 0x8u, c.esi);  // 006CA9FA mov [eax+0x08], esi
        goto loc_006CAA01;  // 006CA9FD jmp 0x006CAA01
    }
    c.eax = 0u;  // 006CA9FF xor eax, eax
loc_006CAA01:
    Push(c, 0x0u);  // 006CAA01 push 0x00
    Push(c, c.eax);  // 006CAA03 push eax
    Push(c, c.esi);  // 006CAA04 push esi
    Push(c, 0x0u);  // 006CAA05 push 0x00
    Push(c, 0x0u);  // 006CAA07 push 0x00
    Push(c, 0x0u);  // 006CAA09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CAA11);  // 006CAA0B call [0x0092216C]
    Push(c, 0x8194CCu);  // 006CAA11 push 0x8194CC
    CallAt(c, 0x006D1000, 0x006CAA1B);  // 006CAA16 call 0x006D1000
    c.esp = c.esp + 0x1Cu;  // 006CAA1B add esp, 0x1C
    Push(c, 0x8194B4u);  // 006CAA1E push 0x8194B4
    c.ecx = c.esp + 0x8u;  // 006CAA23 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CAA2C);  // 006CAA27 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006CAA2C mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 006CAA32 mov eax, [ecx+0x968]
    Push(c, 0x0u);  // 006CAA38 push 0x00
    Push(c, 0x4DC7AA96u);  // 006CAA3A push 0x4DC7AA96
    c.edx = c.esp + 0xCu;  // 006CAA3F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006CAA43 push edx
    Push(c, c.eax);  // 006CAA44 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006CAA45 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006CAA53);  // 006CAA4D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CAA53 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006CAA56 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CAA5A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CAA67);  // 006CAA62 call 0x0011D640
    c.eax = 0x4DC7AA96u;  // 006CAA67 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CAA6C push eax
    Push(c, c.ecx);  // 006CAA6D push ecx
    c.ecx = R32(0x921F94u);  // 006CAA6E mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006CAA74 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006CAA7A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CAA7C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006CAA80 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006CAA87);  // 006CAA82 call 0x0011E570
    Push(c, 0x819488u);  // 006CAA87 push 0x819488
    CallAt(c, 0x006025B0, 0x006CAA91);  // 006CAA8C call 0x006025B0
    c.esp = c.esp + 0xCu;  // 006CAA91 add esp, 0x0C
    Push(c, 0x81946Cu);  // 006CAA94 push 0x81946C
    c.ecx = c.esp + 0xCu;  // 006CAA99 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006CAAA2);  // 006CAA9D call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CAAA2 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006CAAA7 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006CAAAD push 0x00
    Push(c, 0x4DC7AA96u);  // 006CAAAF push 0x4DC7AA96
    c.ecx = c.esp + 0x10u;  // 006CAAB4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006CAAB8 push ecx
    Push(c, c.eax);  // 006CAAB9 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006CAABA mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006CAAC8);  // 006CAAC2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CAAC8 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006CAACB lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CAACF mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CAADC);  // 006CAAD7 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CAADC mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CAAE2 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CAAE7 push eax
    Push(c, c.ecx);  // 006CAAE8 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006CAAE9 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006CAAEF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CAAF1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006CAAF5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CAAFC);  // 006CAAF7 call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 006CAAFC mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 006CAB00 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006CAB03 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CAB0A pop esi
    c.esp = c.esp + 0x14u;  // 006CAB0B add esp, 0x14
    return Ret(c);  // 006CAB0E ret
}

// BroLvl_omaha_beach_BoatHitLines (006CE190): calls ScrCall_SendGameMessageBoldCStr_OMAHEACH ("We're hit!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E02L01_BLO_WereHit"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("We're taking on water!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E02L02_KEL_WereTaking"), Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, the script interface's G_FreeAllCodNotes, BroLvl_omaha_beach_BoatLandingDone; in an SEH frame, its script strings released
void BroLvl_omaha_beach_BoatHitLines(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006CE190 push 0xFFFFFFFF
    Push(c, 0x35F1A2u);  // 006CE192 push 0x35F1A2
    c.eax = R32(c.fs_base);  // 006CE197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CE19D push eax
    W32(c.fs_base, c.esp);  // 006CE19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006CE1A5 sub esp, 0x08
    Push(c, c.esi);  // 006CE1A8 push esi
    Push(c, 0x8198F0u);  // 006CE1A9 push 0x8198F0
    CallAt(c, 0x006D1000, 0x006CE1B3);  // 006CE1AE call 0x006D1000
    c.esp = c.esp + 0x4u;  // 006CE1B3 add esp, 0x04
    Push(c, 0x8198D8u);  // 006CE1B6 push 0x8198D8
    c.ecx = c.esp + 0x8u;  // 006CE1BB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CE1C4);  // 006CE1BF call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CE1C4 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x854u);  // 006CE1C9 mov eax, [eax+0x854]
    Push(c, 0x0u);  // 006CE1CF push 0x00
    Push(c, 0x4DC7AA96u);  // 006CE1D1 push 0x4DC7AA96
    c.ecx = c.esp + 0xCu;  // 006CE1D6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006CE1DA push ecx
    Push(c, c.eax);  // 006CE1DB push eax
    W32(c.esp + 0x24u, 0x0u);  // 006CE1DC mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x006CE1EA);  // 006CE1E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CE1EA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006CE1ED lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CE1F1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CE1FE);  // 006CE1F9 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CE1FE mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CE204 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CE209 push eax
    Push(c, c.ecx);  // 006CE20A push ecx
    c.ecx = R32(c.edx + 0x854u);  // 006CE20B mov ecx, [edx+0x854]
    c.eax = c.esp;  // 006CE211 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CE213 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006CE217 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CE21E);  // 006CE219 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006CE21E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CE223 add esp, 0x08
    if (c.eax != 0) {  // 006CE228 jz 0x006CE22F
        c.eax = c.eax + 0x4u;  // 006CE22A add eax, 0x04
        goto loc_006CE231;  // 006CE22D jmp 0x006CE231
    }
    c.eax = 0u;  // 006CE22F xor eax, eax
loc_006CE231:
    c.esi = R32(c.eax);  // 006CE231 mov esi, [eax]
    Push(c, 0xCu);  // 006CE233 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE23B);  // 006CE235 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE23B add esp, 0x04
    if (c.eax != 0) {  // 006CE240 jz 0x006CE254
        W32(c.eax, 0x7F5BA0u);  // 006CE242 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6963B0u);  // 006CE248 mov dword ptr [eax+0x04], 0x6963B0
        W32(c.eax + 0x8u, c.esi);  // 006CE24F mov [eax+0x08], esi
        goto loc_006CE256;  // 006CE252 jmp 0x006CE256
    }
    c.eax = 0u;  // 006CE254 xor eax, eax
loc_006CE256:
    Push(c, 0x0u);  // 006CE256 push 0x00
    Push(c, c.eax);  // 006CE258 push eax
    Push(c, c.esi);  // 006CE259 push esi
    Push(c, 0x0u);  // 006CE25A push 0x00
    Push(c, 0x0u);  // 006CE25C push 0x00
    Push(c, 0x0u);  // 006CE25E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CE266);  // 006CE260 call [0x0092216C]
    Push(c, 0x8198C0u);  // 006CE266 push 0x8198C0
    CallAt(c, 0x005B45B0, 0x006CE270);  // 006CE26B call 0x005B45B0
    c.esp = c.esp + 0x1Cu;  // 006CE270 add esp, 0x1C
    Push(c, 0x8198A4u);  // 006CE273 push 0x8198A4
    c.ecx = c.esp + 0xCu;  // 006CE278 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006CE281);  // 006CE27C call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CE281 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006CE287 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 006CE28D push 0x00
    Push(c, 0x4DC7AA96u);  // 006CE28F push 0x4DC7AA96
    c.ecx = c.esp + 0x10u;  // 006CE294 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006CE298 push ecx
    Push(c, c.eax);  // 006CE299 push eax
    W32(c.esp + 0x24u, 0x1u);  // 006CE29A mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x006CE2A8);  // 006CE2A2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CE2A8 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006CE2AB lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006CE2AF mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CE2BC);  // 006CE2B7 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CE2BC mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CE2C2 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CE2C7 push eax
    Push(c, c.ecx);  // 006CE2C8 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 006CE2C9 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 006CE2CF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CE2D1 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006CE2D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CE2DC);  // 006CE2D7 call 0x0011E570
    c.edx = R32(0x921F94u);  // 006CE2DC mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006CE2E2 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 006CE2E8 push 0x01
    Push(c, c.eax);  // 006CE2EA push eax
    CallAt(c, R32(0x922844u), 0x006CE2F1);  // 006CE2EB call [0x00922844]
    c.esp = c.esp + 0x10u;  // 006CE2F1 add esp, 0x10
    CallAt(c, R32(0x922A3Cu), 0x006CE2FA);  // 006CE2F4 call [0x00922A3C]
    CallAt(c, 0x006CD5C0, 0x006CE2FF);  // 006CE2FA call 0x006CD5C0
    c.ecx = R32(c.esp + 0xCu);  // 006CE2FF mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006CE303 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CE30A pop esi
    c.esp = c.esp + 0x14u;  // 006CE30B add esp, 0x14
    return Ret(c);  // 006CE30E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00693FF0) { decomp::BroLvl_omaha_beach_SetCutsceneModels(ctx); }
DECOMP_FUNC(00696830) { decomp::BroLvl_omaheach_EndOnString_GetTagOrigin_player_boat_done(ctx); }
DECOMP_FUNC(0069A61A) { decomp::BroLvl_omaheach_PlaySound_Wait_MONS1_Event4_PFaust_FIRE(ctx); }
DECOMP_FUNC(0069A760) { decomp::BroLvl_omaha_beach_AllClearLines(ctx); }
DECOMP_FUNC(006A0920) { decomp::BroLvl_omaheach_ScrWait_NotifyName_GetEntArray_mine3_enemies(ctx); }
DECOMP_FUNC(006A6D80) { decomp::BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_14(ctx); }
DECOMP_FUNC(006B27D0) { decomp::BroLvl_omaha_beach_Event8cQuietAction(ctx); }
DECOMP_FUNC(006B2FB0) { decomp::BroLvl_omaheach_Start_beach_DepotEndFix88(ctx); }
DECOMP_FUNC(006B39E0) { decomp::BroLvl_omaheach_UseAnimTree_ScrIface_Alloc_omaha_lci_exp(ctx); }
DECOMP_FUNC(006C32B0) { decomp::BroLvl_omaheach_ForceSpawn_ScrWait_NotifyName_finished_spawning(ctx); }
DECOMP_FUNC(006CA970) { decomp::BroLvl_omaha_beach_BlowBarricadeLines(ctx); }
DECOMP_FUNC(006CE190) { decomp::BroLvl_omaha_beach_BoatHitLines(ctx); }
