// script / BUCHHOLZ mission section, agent 2 round 33: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_MusicPlay_Wait_Bg_buch_snow (00760120): calls the script interface's GScr_MusicPlay, Scr_Wait, BroScr_PlayLevelMusic ("Bg_buch_snow"); sets to 1 the byte +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_MusicPlay_Wait_Bg_buch_snow(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00760120 push 0xFFFFFFFF
    Push(c, 0x367988u);  // 00760122 push 0x367988
    c.eax = R32(c.fs_base);  // 00760127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076012D push eax
    W32(c.fs_base, c.esp);  // 0076012E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00760135 sub esp, 0x08
    c.eax = R32(0x922078u);  // 00760138 mov eax, [0x00922078]
    Push(c, 0x8205E4u);  // 0076013D push 0x8205E4
    c.ecx = c.esp + 0x4u;  // 00760142 lea ecx, [esp+0x04]
    W8(c.eax + 0x68u, uint8_t(0x0u));  // 00760146 mov byte ptr [eax+0x68], 0x00
    CallAt(c, 0x0011EB50, 0x0076014F);  // 0076014A call 0x0011EB50
    c.ecx = c.esp;  // 0076014F lea ecx, [esp]
    Push(c, c.ecx);  // 00760152 push ecx
    W32(c.esp + 0x14u, 0x0u);  // 00760153 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x00760161);  // 0076015B call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00760161 add esp, 0x04
    c.ecx = c.esp;  // 00760164 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00760167 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760174);  // 0076016F call 0x0011D640
    Push(c, 0x43200000u);  // 00760174 push 0x43200000
    CallAt(c, 0x0011E4F0, 0x0076017E);  // 00760179 call 0x0011E4F0
    c.edx = R32(0x922078u);  // 0076017E mov edx, [0x00922078]
    c.ecx = c.esp;  // 00760184 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00760186 mov [esp+0x08], esp
    Push(c, 0x8205D4u);  // 0076018A push 0x8205D4
    W8(c.edx + 0x68u, uint8_t(0x1u));  // 0076018F mov byte ptr [edx+0x68], 0x01
    CallAt(c, 0x0011EB50, 0x00760198);  // 00760193 call 0x0011EB50
    CallAt(c, 0x00182670, 0x0076019D);  // 00760198 call 0x00182670
    c.ecx = R32(c.esp + 0xCu);  // 0076019D mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007601A1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 007601A8 add esp, 0x18
    return Ret(c);  // 007601AB ret
}

// BroLvl_buchholz_Wait_PlaySoundWithNotify_BUC_E11L06_TAN_ThatsTheWa (00760E50): calls Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_E11L06_TAN_ThatsTheWa"); in an SEH frame, its script strings released
void BroLvl_buchholz_Wait_PlaySoundWithNotify_BUC_E11L06_TAN_ThatsTheWa(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00760E50 push 0xFFFFFFFF
    Push(c, 0x367A70u);  // 00760E52 push 0x367A70
    c.eax = R32(c.fs_base);  // 00760E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00760E5D push eax
    W32(c.fs_base, c.esp);  // 00760E5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00760E65 push ecx
    Push(c, 0x3FC00000u);  // 00760E66 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00760E70);  // 00760E6B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00760E70 add esp, 0x04
    Push(c, 0x8206C0u);  // 00760E73 push 0x8206C0
    c.ecx = c.esp + 0x4u;  // 00760E78 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00760E81);  // 00760E7C call 0x0011EB50
    c.ecx = R32(0x92208Cu);  // 00760E81 mov ecx, [0x0092208C]
    Push(c, 0x0u);  // 00760E87 push 0x00
    Push(c, 0xF7458E42u);  // 00760E89 push 0xF7458E42
    c.eax = c.esp + 0x8u;  // 00760E8E lea eax, [esp+0x08]
    Push(c, c.eax);  // 00760E92 push eax
    Push(c, c.ecx);  // 00760E93 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 00760E94 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x00760EA2);  // 00760E9C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00760EA2 add esp, 0x10
    c.ecx = c.esp;  // 00760EA5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00760EA8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760EB5);  // 00760EB0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00760EB5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00760EB9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00760EC0 add esp, 0x10
    return Ret(c);  // 00760EC3 ret
}

// BroLvl_buchholz__ftol_AnimScriptedNoNotify_761AB0 (00761AB0): calls _ftol, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs (the same code as BroLvl_kasspass__ftol_AnimScriptedNoNotify, 0x004EDAE0, of KASSPASS)
void BroLvl_buchholz__ftol_AnimScriptedNoNotify_761AB0(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x20u)));  // 00761AB0 fld [esp+0x20]
    Push(c, c.esi);  // 00761AB4 push esi
    CallAt(c, 0x001F0BF4, 0x00761ABA);  // 00761AB5 call 0x001F0BF4
    c.esi = R32(c.esp + 0x8u);  // 00761ABA mov esi, [esp+0x08]
    Push(c, c.eax);  // 00761ABE push eax
    c.eax = c.esp + 0x1Cu;  // 00761ABF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00761AC3 push eax
    c.ecx = c.esp + 0x14u;  // 00761AC4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00761AC8 push ecx
    Push(c, 0xE2EA7DCEu);  // 00761AC9 push 0xE2EA7DCE
    Push(c, c.esi);  // 00761ACE push esi
    CallAt(c, R32(0x9224C0u), 0x00761AD5);  // 00761ACF call [0x009224C0]
    c.esp = c.esp + 0x10u;  // 00761AD5 add esp, 0x10
    c.eax = c.esp;  // 00761AD8 mov eax, esp
    Push(c, c.ecx);  // 00761ADA push ecx
    W32(c.eax, 0x0u);  // 00761ADB mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00761AE1 mov eax, esp
    W32(c.eax, 0x0u);  // 00761AE3 mov dword ptr [eax], 0x00
    c.eax = 0x199A4u;  // 00761AE9 mov eax, 0x199A4
    Push(c, c.eax);  // 00761AEE push eax
    c.ecx = 0xE2EA7DCEu;  // 00761AEF mov ecx, 0xE2EA7DCE
    Push(c, c.ecx);  // 00761AF4 push ecx
    Push(c, c.ecx);  // 00761AF5 push ecx
    c.eax = c.esp;  // 00761AF6 mov eax, esp
    W32(c.eax, c.esi);  // 00761AF8 mov [eax], esi
    CallAt(c, 0x0011E650, 0x00761AFF);  // 00761AFA call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00761AFF add esp, 0x14
    c.esi = Pop(c);  // 00761B02 pop esi
    return Ret(c);  // 00761B03 ret
}

// BroLvl_buchholz_Call_765440 (00765440): calls 0x7653C0 (the same code as BroLvl_mons1_Call, 0x006E5880, of MONS1)
void BroLvl_buchholz_Call_765440(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 00765440 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0xCu);  // 00765445 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00765449 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0076544D push eax
    Push(c, c.ecx);  // 0076544E push ecx
    Push(c, c.ecx);  // 0076544F push ecx
    c.eax = c.esp;  // 00765450 mov eax, esp
    Push(c, c.ecx);  // 00765452 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00765453 mov ecx, [esp+0x14]
    W32(c.eax, c.edx);  // 00765457 mov [eax], edx
    c.eax = c.esp;  // 00765459 mov eax, esp
    W32(c.eax, c.ecx);  // 0076545B mov [eax], ecx
    CallAt(c, 0x007653C0, 0x00765462);  // 0076545D call 0x007653C0
    c.esp = c.esp + 0x10u;  // 00765462 add esp, 0x10
    return Ret(c);  // 00765465 ret
}

// BroLvl_buchholz_Call_7679D0 (007679D0): calls 0x767900
void BroLvl_buchholz_Call_7679D0(X86Context& c) {
    Push(c, c.ecx);  // 007679D0 push ecx
    Push(c, c.ecx);  // 007679D1 push ecx
    c.eax = c.esp;  // 007679D2 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 007679D4 mov [esp+0x04], esp
    Push(c, c.ecx);  // 007679D8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 007679D9 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922E84u);  // 007679DC mov ecx, [0x00922E84]
    c.eax = c.esp;  // 007679E2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007679E4 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 007679E8 mov [eax], ecx
    c.eax = 0u;  // 007679EA xor eax, eax
    Push(c, c.eax);  // 007679EC push eax
    Push(c, c.ecx);  // 007679ED push ecx
    c.ecx = c.esp;  // 007679EE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007679F0 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 007679F4 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x007679FE);  // 007679F9 call 0x0011D5E0
    c.edx = R32(c.esp + 0x20u);  // 007679FE mov edx, [esp+0x20]
    Push(c, c.edx);  // 00767A02 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00767A03 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 00767A07 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00767A08 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00767A0C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00767A0E mov [esp+0x28], esp
    Push(c, c.ecx);  // 00767A12 push ecx
    W32(c.eax, c.ecx);  // 00767A13 mov [eax], ecx
    c.eax = c.esp;  // 00767A15 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00767A17 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00767A1B mov [eax], edx
    CallAt(c, 0x00767900, 0x00767A22);  // 00767A1D call 0x00767900
    c.esp = c.esp + 0x20u;  // 00767A22 add esp, 0x20
    return Ret(c);  // 00767A25 ret
}

// BroLvl_buchholz_Call_76D820 (0076D820): calls 0x76AF00; in an SEH frame, its script strings released
void BroLvl_buchholz_Call_76D820(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076D820 push 0xFFFFFFFF
    Push(c, 0x368503u);  // 0076D822 push 0x368503
    c.eax = R32(c.fs_base);  // 0076D827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D82D push eax
    W32(c.fs_base, c.esp);  // 0076D82E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076D835 push ecx
    Push(c, c.ecx);  // 0076D836 push ecx
    c.eax = c.esp;  // 0076D837 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0076D839 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0076D83D push ecx
    W8(c.eax, uint8_t(0x0u));  // 0076D83E mov byte ptr [eax], 0x00
    c.eax = c.esp + 0x20u;  // 0076D841 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0076D845 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076D847 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076D84B push eax
    W32(c.esp + 0x18u, 0x0u);  // 0076D84C mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0076D859);  // 0076D854 call 0x0011D5E0
    Push(c, c.ecx);  // 0076D859 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0076D85A mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0076D85E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076D860 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0076D864 mov [eax], ecx
    CallAt(c, 0x0076AF00, 0x0076D86B);  // 0076D866 call 0x0076AF00
    c.esp = c.esp + 0xCu;  // 0076D86B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0076D86E lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076D872 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076D87F);  // 0076D87A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076D87F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076D883 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076D88A add esp, 0x10
    return Ret(c);  // 0076D88D ret
}

// BroLvl_buchholz_Ev3HouseCrash (00774880): calls BroLvl_buchholz_Ev3HouseCrash
void BroLvl_buchholz_Ev3HouseCrash(X86Context& c) {
    c.eax = R32(0x922078u);  // 00774880 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00774887 jz 0x0077488E
        c.eax = c.eax + 0x4u;  // 00774889 add eax, 0x04
        goto loc_00774890;  // 0077488C jmp 0x00774890
    }
    c.eax = 0u;  // 0077488E xor eax, eax
loc_00774890:
    Push(c, c.ecx);  // 00774890 push ecx
    c.ecx = c.esp;  // 00774891 mov ecx, esp
    W8(c.ecx, uint8_t(0x1u));  // 00774893 mov byte ptr [ecx], 0x01
    c.eax = R32(c.eax);  // 00774896 mov eax, [eax]
    Push(c, c.ecx);  // 00774898 push ecx
    c.ecx = c.esp;  // 00774899 mov ecx, esp
    W32(c.ecx, c.eax);  // 0077489B mov [ecx], eax
    CallAt(c, 0x007744A0, 0x007748A2);  // 0077489D call 0x007744A0
    c.esp = c.esp + 0x8u;  // 007748A2 add esp, 0x08
    return Ret(c);  // 007748A5 ret
}

// BroLvl_buchholz_Wait_GetEntArrayFirst_ev12_objective_org (00774A60): calls Scr_Wait, BroLvl_buchholz_GetEntArrayFirst ("ev12_objective_org"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjective
void BroLvl_buchholz_Wait_GetEntArrayFirst_ev12_objective_org(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00774A60 sub esp, 0x14
    Push(c, 0x3F800000u);  // 00774A63 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00774A6D);  // 00774A68 call 0x0011E4F0
    c.ecx = c.esp;  // 00774A6D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00774A6F mov [esp+0x04], esp
    Push(c, 0x820FDCu);  // 00774A73 push 0x820FDC
    CallAt(c, 0x0011EB50, 0x00774A7D);  // 00774A78 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00774A7D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00774A81 push eax
    CallAt(c, 0x00764E40, 0x00774A87);  // 00774A82 call 0x00764E40
    c.ecx = R32(c.eax);  // 00774A87 mov ecx, [eax]
    Push(c, c.ecx);  // 00774A89 push ecx
    c.edx = c.esp + 0x14u;  // 00774A8A lea edx, [esp+0x14]
    Push(c, c.edx);  // 00774A8E push edx
    CallAt(c, R32(0x922B20u), 0x00774A95);  // 00774A8F call [0x00922B20]
    c.edx = R32(c.eax);  // 00774A95 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00774A97 add esp, 0x04
    c.ecx = c.esp;  // 00774A9A mov ecx, esp
    W32(c.ecx, c.edx);  // 00774A9C mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00774A9E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00774AA1 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00774AA4 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00774AA7 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00774AA8 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00774AAB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00774AAD mov [esp+0x14], esp
    W32(c.eax, 0xAu);  // 00774AB1 mov dword ptr [eax], 0x0A
    CallAt(c, 0x007748B0, 0x00774ABC);  // 00774AB7 call 0x007748B0
    c.esp = c.esp + 0x24u;  // 00774ABC add esp, 0x24
    return Ret(c);  // 00774ABF ret
}

// BroLvl_buchholz_Call (0077AA60): calls 0x77A050
void BroLvl_buchholz_Call(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0077AA60 sub esp, 0x0C
    c.xmm[0] = X86Xmm{};  // 0077AA63 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0077AA66 sub esp, 0x0C
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0077AA69 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 0077AA6F mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0077AA73 mov eax, esp
    W32(c.eax, c.ecx);  // 0077AA75 mov [eax], ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0077AA77 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0077AA7D mov edx, [esp+0x10]
    W32(c.eax + 0x4u, c.edx);  // 0077AA81 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x20u);  // 0077AA84 mov edx, [esp+0x20]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0077AA88 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 0077AA8E mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077AA92 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0077AA93 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0077AA96 mov eax, esp
    Push(c, c.ecx);  // 0077AA98 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0077AA99 mov ecx, [esp+0x24]
    W32(c.eax, c.edx);  // 0077AA9D mov [eax], edx
    c.eax = c.esp;  // 0077AA9F mov eax, esp
    W32(c.eax, c.ecx);  // 0077AAA1 mov [eax], ecx
    CallAt(c, 0x0077A050, 0x0077AAA8);  // 0077AAA3 call 0x0077A050
    c.esp = c.esp + 0x20u;  // 0077AAA8 add esp, 0x20
    return Ret(c);  // 0077AAAB ret
}

// BroLvl_buchholz_WaitTill_HashMapAssignString (0077DF90): calls Scr_WaitTill, BroLvl_buchholz_HashMapAssignString, the script interface's Scr_QueueNotify (notify hash 0x80FD56D5)
void BroLvl_buchholz_WaitTill_HashMapAssignString(X86Context& c) {
    c.ecx = R32(0x922078u);  // 0077DF90 mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x914u)));  // 0077DF96 mov al, byte ptr [ecx+0x914]
    if ((c.eax & 0xFF) == 0) {  // 0077DF9E jnz 0x0077DFB6
        c.eax = 0x6A51B4F0u;  // 0077DFA0 mov eax, 0x6A51B4F0
        Push(c, c.eax);  // 0077DFA5 push eax
        Push(c, c.ecx);  // 0077DFA6 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0077DFA7 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0077DFAA mov eax, esp
        W32(c.eax, c.ecx);  // 0077DFAC mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0077DFB3);  // 0077DFAE call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0077DFB3 add esp, 0x08
    }
    c.eax = 0xE3C75D90u;  // 0077DFB6 mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0077DFBB mov ecx, 0x1C593687
    Push(c, c.eax);  // 0077DFC0 push eax
    Push(c, c.ecx);  // 0077DFC1 push ecx
    CallAt(c, 0x0077CB10, 0x0077DFC7);  // 0077DFC2 call 0x0077CB10
    c.edx = R32(0x922078u);  // 0077DFC7 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x918u);  // 0077DFCD mov eax, [edx+0x918]
    Push(c, 0x80FD56D5u);  // 0077DFD3 push 0x80FD56D5
    Push(c, c.eax);  // 0077DFD8 push eax
    CallAt(c, R32(0x9221A4u), 0x0077DFDF);  // 0077DFD9 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0077DFDF add esp, 0x10
    return Ret(c);  // 0077DFE2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00760120) { decomp::BroLvl_buchholz_MusicPlay_Wait_Bg_buch_snow(ctx); }
DECOMP_FUNC(00760E50) { decomp::BroLvl_buchholz_Wait_PlaySoundWithNotify_BUC_E11L06_TAN_ThatsTheWa(ctx); }
DECOMP_FUNC(00761AB0) { decomp::BroLvl_buchholz__ftol_AnimScriptedNoNotify_761AB0(ctx); }
DECOMP_FUNC(00765440) { decomp::BroLvl_buchholz_Call_765440(ctx); }
DECOMP_FUNC(007679D0) { decomp::BroLvl_buchholz_Call_7679D0(ctx); }
DECOMP_FUNC(0076D820) { decomp::BroLvl_buchholz_Call_76D820(ctx); }
DECOMP_FUNC(00774880) { decomp::BroLvl_buchholz_Ev3HouseCrash(ctx); }
DECOMP_FUNC(00774A60) { decomp::BroLvl_buchholz_Wait_GetEntArrayFirst_ev12_objective_org(ctx); }
DECOMP_FUNC(0077AA60) { decomp::BroLvl_buchholz_Call(ctx); }
DECOMP_FUNC(0077DF90) { decomp::BroLvl_buchholz_WaitTill_HashMapAssignString(ctx); }
