// script / TROINA mission section, agent 2 round 34: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav (00663CA0): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("TRO_E01_MXBG_Intro.wav"), Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Troina_Urban"); in an SEH frame, its script strings released
void BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00663CA0 push 0xFFFFFFFF
    Push(c, 0x358BE6u);  // 00663CA2 push 0x358BE6
    c.eax = R32(c.fs_base);  // 00663CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00663CAD push eax
    W32(c.fs_base, c.esp);  // 00663CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00663CB5 sub esp, 0x08
    Push(c, 0x0u);  // 00663CB8 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00663CC0);  // 00663CBA call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 00663CC0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00663CCA);  // 00663CC5 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00663CCA add esp, 0x08
    Push(c, 0x813880u);  // 00663CCD push 0x813880
    c.ecx = c.esp + 0x4u;  // 00663CD2 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00663CDB);  // 00663CD6 call 0x0011EB50
    c.eax = c.esp;  // 00663CDB lea eax, [esp]
    Push(c, c.eax);  // 00663CDE push eax
    W32(c.esp + 0x14u, 0x0u);  // 00663CDF mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x00663CED);  // 00663CE7 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00663CED add esp, 0x04
    c.ecx = c.esp;  // 00663CF0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00663CF3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00663D00);  // 00663CFB call 0x0011D640
    Push(c, 0x42080000u);  // 00663D00 push 0x42080000
    CallAt(c, 0x0011E4F0, 0x00663D0A);  // 00663D05 call 0x0011E4F0
    Push(c, 0x0u);  // 00663D0A push 0x00
    CallAt(c, R32(0x92230Cu), 0x00663D12);  // 00663D0C call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 00663D12 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00663D1C);  // 00663D17 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00663D1C add esp, 0x0C
    Push(c, 0x81361Cu);  // 00663D1F push 0x81361C
    c.ecx = c.esp + 0x8u;  // 00663D24 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00663D2D);  // 00663D28 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 00663D2D lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00663D31 push ecx
    W32(c.esp + 0x14u, 0x1u);  // 00663D32 mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922308u), 0x00663D40);  // 00663D3A call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00663D40 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00663D43 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00663D47 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00663D54);  // 00663D4F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00663D54 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00663D58 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00663D5F add esp, 0x14
    return Ret(c);  // 00663D62 ret
}

// BroLvl_troina_ForceShoot (00665270): calls BroScr_ForceShoot
void BroLvl_troina_ForceShoot(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00665270 sub esp, 0x08
    Push(c, c.ecx);  // 00665273 push ecx
    c.eax = c.esp;  // 00665274 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00665276 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0066527A push ecx
    W32(c.eax, 0x1u);  // 0066527B mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 00665281 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00665287 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00665289 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0066528D push ecx
    W32(c.eax, c.ecx);  // 0066528E mov [eax], ecx
    W32(c.esp + 0xCu, c.esp);  // 00665290 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00665294 mov eax, esp
    Push(c, c.ecx);  // 00665296 push ecx
    c.ecx = c.esp;  // 00665297 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00665299 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 0066529D push 0x922E90
    W32(c.eax, 0x0u);  // 006652A2 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x006652AD);  // 006652A8 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 006652AD mov edx, [esp+0x2C]
    c.ecx = R32(c.esp + 0x20u);  // 006652B1 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 006652B5 push edx
    c.edx = R32(c.esp + 0x28u);  // 006652B6 mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 006652BA sub esp, 0x0C
    c.eax = c.esp;  // 006652BD mov eax, esp
    W32(c.eax, c.ecx);  // 006652BF mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 006652C1 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 006652C5 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 006652C8 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 006652CC push ecx
    W32(c.eax + 0x8u, c.ecx);  // 006652CD mov [eax+0x08], ecx
    c.eax = c.esp;  // 006652D0 mov eax, esp
    W32(c.eax, c.edx);  // 006652D2 mov [eax], edx
    c.eax = c.esp + 0x28u;  // 006652D4 lea eax, [esp+0x28]
    W32(c.esp + 0x40u, c.esp);  // 006652D8 mov [esp+0x40], esp
    Push(c, c.eax);  // 006652DC push eax
    CallAt(c, 0x001D5410, 0x006652E2);  // 006652DD call 0x001D5410
    c.esp = c.esp + 0x30u;  // 006652E2 add esp, 0x30
    return Ret(c);  // 006652E5 ret
}

// BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_6666E0 (006666E0): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("TRO_E04_MXBG_DeathOfDenley"), Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Troina_Urban"); in an SEH frame, its script strings released (the same code as BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav, 0x00663CA0, of TROINA)
void BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_6666E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006666E0 push 0xFFFFFFFF
    Push(c, 0x358EB8u);  // 006666E2 push 0x358EB8
    c.eax = R32(c.fs_base);  // 006666E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006666ED push eax
    W32(c.fs_base, c.esp);  // 006666EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006666F5 sub esp, 0x08
    Push(c, 0x0u);  // 006666F8 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00666700);  // 006666FA call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 00666700 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0066670A);  // 00666705 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0066670A add esp, 0x08
    Push(c, 0x813B34u);  // 0066670D push 0x813B34
    c.ecx = c.esp + 0x4u;  // 00666712 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0066671B);  // 00666716 call 0x0011EB50
    c.eax = c.esp;  // 0066671B lea eax, [esp]
    Push(c, c.eax);  // 0066671E push eax
    W32(c.esp + 0x14u, 0x0u);  // 0066671F mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x0066672D);  // 00666727 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 0066672D add esp, 0x04
    c.ecx = c.esp;  // 00666730 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00666733 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666740);  // 0066673B call 0x0011D640
    Push(c, 0x42800000u);  // 00666740 push 0x42800000
    CallAt(c, 0x0011E4F0, 0x0066674A);  // 00666745 call 0x0011E4F0
    Push(c, 0x0u);  // 0066674A push 0x00
    CallAt(c, R32(0x92230Cu), 0x00666752);  // 0066674C call [0x0092230C]
    Push(c, 0x3E4CCCCDu);  // 00666752 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0066675C);  // 00666757 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0066675C add esp, 0x0C
    Push(c, 0x81361Cu);  // 0066675F push 0x81361C
    c.ecx = c.esp + 0x8u;  // 00666764 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0066676D);  // 00666768 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 0066676D lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00666771 push ecx
    W32(c.esp + 0x14u, 0x1u);  // 00666772 mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922308u), 0x00666780);  // 0066677A call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00666780 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00666783 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00666787 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666794);  // 0066678F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00666794 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00666798 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0066679F add esp, 0x14
    return Ret(c);  // 006667A2 ret
}

// BroLvl_troina_GetAngles_GetOrigin (00667140): calls the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_troina_GetAngles_GetOrigin(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00667140 sub esp, 0x30
    c.eax = R32(0x921F4Cu);  // 00667143 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 00667148 push esi
    c.esi = R32(c.eax + 0x8E8u);  // 00667149 mov esi, [eax+0x8E8]
    Push(c, c.edi);  // 0066714F push edi
    c.edi = R32(0x8CA5D0u);  // 00667150 mov edi, [0x008CA5D0]
    c.ecx = c.esp + 0x20u;  // 00667156 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 0066715A push esi
    Push(c, c.ecx);  // 0066715B push ecx
    CallAt(c, R32(0x922BA0u), 0x00667162);  // 0066715C call [0x00922BA0]
    c.edx = R32(c.eax);  // 00667162 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00667164 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00667168 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0066716B mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066716F mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 00667172 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00667176 push esi
    Push(c, c.eax);  // 00667177 push eax
    W32(c.esp + 0x20u, c.edx);  // 00667178 mov [esp+0x20], edx
    CallAt(c, R32(0x922B20u), 0x00667182);  // 0066717C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00667182 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00667184 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00667188 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0066718B push edi
    W32(c.esp + 0x2Cu, c.edx);  // 0066718C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00667190 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00667193 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00667197 push ecx
    c.edx = c.esp + 0x2Cu;  // 00667198 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0066719C push edx
    Push(c, 0xD8F46512u);  // 0066719D push 0xD8F46512
    Push(c, c.esi);  // 006671A2 push esi
    W32(c.esp + 0x40u, c.eax);  // 006671A3 mov [esp+0x40], eax
    CallAt(c, R32(0x9224C0u), 0x006671AD);  // 006671A7 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006671AD add esp, 0x24
    c.eax = 0xD8F46512u;  // 006671B0 mov eax, 0xD8F46512
    Push(c, c.eax);  // 006671B5 push eax
    Push(c, c.ecx);  // 006671B6 push ecx
    c.eax = c.esp;  // 006671B7 mov eax, esp
    W32(c.eax, c.esi);  // 006671B9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006671C0);  // 006671BB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006671C0 add esp, 0x08
    c.edi = Pop(c);  // 006671C3 pop edi
    c.esi = Pop(c);  // 006671C4 pop esi
    c.esp = c.esp + 0x30u;  // 006671C5 add esp, 0x30
    return Ret(c);  // 006671C8 ret
}

// BroLvl_troina_GetAngles_GetOrigin_6671D0 (006671D0): calls the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill (the same code as BroLvl_troina_GetAngles_GetOrigin, 0x00667140, of TROINA)
void BroLvl_troina_GetAngles_GetOrigin_6671D0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 006671D0 sub esp, 0x30
    c.eax = R32(0x921F4Cu);  // 006671D3 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 006671D8 push esi
    c.esi = R32(c.eax + 0x8E8u);  // 006671D9 mov esi, [eax+0x8E8]
    Push(c, c.edi);  // 006671DF push edi
    c.edi = R32(0x8CA5DCu);  // 006671E0 mov edi, [0x008CA5DC]
    c.ecx = c.esp + 0x20u;  // 006671E6 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 006671EA push esi
    Push(c, c.ecx);  // 006671EB push ecx
    CallAt(c, R32(0x922BA0u), 0x006671F2);  // 006671EC call [0x00922BA0]
    c.edx = R32(c.eax);  // 006671F2 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 006671F4 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 006671F8 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 006671FB mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 006671FF mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 00667202 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00667206 push esi
    Push(c, c.eax);  // 00667207 push eax
    W32(c.esp + 0x20u, c.edx);  // 00667208 mov [esp+0x20], edx
    CallAt(c, R32(0x922B20u), 0x00667212);  // 0066720C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00667212 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00667214 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00667218 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0066721B push edi
    W32(c.esp + 0x2Cu, c.edx);  // 0066721C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00667220 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00667223 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00667227 push ecx
    c.edx = c.esp + 0x2Cu;  // 00667228 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0066722C push edx
    Push(c, 0xD8F46512u);  // 0066722D push 0xD8F46512
    Push(c, c.esi);  // 00667232 push esi
    W32(c.esp + 0x40u, c.eax);  // 00667233 mov [esp+0x40], eax
    CallAt(c, R32(0x9224C0u), 0x0066723D);  // 00667237 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0066723D add esp, 0x24
    c.eax = 0xD8F46512u;  // 00667240 mov eax, 0xD8F46512
    Push(c, c.eax);  // 00667245 push eax
    Push(c, c.ecx);  // 00667246 push ecx
    c.eax = c.esp;  // 00667247 mov eax, esp
    W32(c.eax, c.esi);  // 00667249 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00667250);  // 0066724B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00667250 add esp, 0x08
    c.edi = Pop(c);  // 00667253 pop edi
    c.esi = Pop(c);  // 00667254 pop esi
    c.esp = c.esp + 0x30u;  // 00667255 add esp, 0x30
    return Ret(c);  // 00667258 ret
}

// BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_667970 (00667970): calls the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("TRO_E05_MXBG_OldTown"), Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Troina_Urban"); in an SEH frame, its script strings released (the same code as BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav, 0x00663CA0, of TROINA)
void BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_667970(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00667970 push 0xFFFFFFFF
    Push(c, 0x358FD0u);  // 00667972 push 0x358FD0
    c.eax = R32(c.fs_base);  // 00667977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066797D push eax
    W32(c.fs_base, c.esp);  // 0066797E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00667985 sub esp, 0x08
    Push(c, 0x0u);  // 00667988 push 0x00
    CallAt(c, R32(0x92230Cu), 0x00667990);  // 0066798A call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 00667990 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0066799A);  // 00667995 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0066799A add esp, 0x08
    Push(c, 0x813BE8u);  // 0066799D push 0x813BE8
    c.ecx = c.esp + 0x4u;  // 006679A2 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006679AB);  // 006679A6 call 0x0011EB50
    c.eax = c.esp;  // 006679AB lea eax, [esp]
    Push(c, c.eax);  // 006679AE push eax
    W32(c.esp + 0x14u, 0x0u);  // 006679AF mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x006679BD);  // 006679B7 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006679BD add esp, 0x04
    c.ecx = c.esp;  // 006679C0 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006679C3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006679D0);  // 006679CB call 0x0011D640
    Push(c, 0x42340000u);  // 006679D0 push 0x42340000
    CallAt(c, 0x0011E4F0, 0x006679DA);  // 006679D5 call 0x0011E4F0
    Push(c, 0x0u);  // 006679DA push 0x00
    CallAt(c, R32(0x92230Cu), 0x006679E2);  // 006679DC call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006679E2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006679EC);  // 006679E7 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006679EC add esp, 0x0C
    Push(c, 0x81361Cu);  // 006679EF push 0x81361C
    c.ecx = c.esp + 0x8u;  // 006679F4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006679FD);  // 006679F8 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 006679FD lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00667A01 push ecx
    W32(c.esp + 0x14u, 0x1u);  // 00667A02 mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922308u), 0x00667A10);  // 00667A0A call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00667A10 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00667A13 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00667A17 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00667A24);  // 00667A1F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00667A24 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00667A28 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00667A2F add esp, 0x14
    return Ret(c);  // 00667A32 ret
}

// BroLvl_troina_PlaySoundWithNotify_Wait_TRO_E12L06_KEL_88InTheChu (00667DF0): calls the script interface's GScr_PlaySoundWithNotify ("TRO_E12L06_KEL_88InTheChu"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_ADDL23_HAW_Everybody"); in an SEH frame, its script strings released
void BroLvl_troina_PlaySoundWithNotify_Wait_TRO_E12L06_KEL_88InTheChu(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00667DF0 push 0xFFFFFFFF
    Push(c, 0x35903Eu);  // 00667DF2 push 0x35903E
    c.eax = R32(c.fs_base);  // 00667DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00667DFD push eax
    W32(c.fs_base, c.esp);  // 00667DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00667E05 sub esp, 0x08
    Push(c, 0x813C6Cu);  // 00667E08 push 0x813C6C
    c.ecx = c.esp + 0x4u;  // 00667E0D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00667E16);  // 00667E11 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00667E16 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x840u);  // 00667E1B mov eax, [eax+0x840]
    Push(c, 0x0u);  // 00667E21 push 0x00
    Push(c, 0x3A873F32u);  // 00667E23 push 0x3A873F32
    c.ecx = c.esp + 0x8u;  // 00667E28 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00667E2C push ecx
    Push(c, c.eax);  // 00667E2D push eax
    W32(c.esp + 0x20u, 0x0u);  // 00667E2E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00667E3C);  // 00667E36 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00667E3C add esp, 0x10
    c.ecx = c.esp;  // 00667E3F lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00667E42 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00667E4F);  // 00667E4A call 0x0011D640
    Push(c, 0x40A00000u);  // 00667E4F push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00667E59);  // 00667E54 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00667E59 add esp, 0x04
    Push(c, 0x813C50u);  // 00667E5C push 0x813C50
    c.ecx = c.esp + 0x8u;  // 00667E61 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00667E6A);  // 00667E65 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00667E6A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 00667E70 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 00667E76 push 0x00
    Push(c, 0x3A873F32u);  // 00667E78 push 0x3A873F32
    c.ecx = c.esp + 0xCu;  // 00667E7D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00667E81 push ecx
    Push(c, c.eax);  // 00667E82 push eax
    W32(c.esp + 0x20u, 0x1u);  // 00667E83 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x00667E91);  // 00667E8B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00667E91 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00667E94 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00667E98 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00667EA5);  // 00667EA0 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00667EA5 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00667EA9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00667EB0 add esp, 0x14
    return Ret(c);  // 00667EB3 ret
}

// BroLvl_troina_StartThread_ent_f_b_b_TROINA_WaitTill (0066A9A0): calls Scr_StartThread_ent_f_b_b_TROINA, Scr_WaitTill; threads of BroScr_LetterboxFade
void BroLvl_troina_StartThread_ent_f_b_b_TROINA_WaitTill(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0066A9A0 mov eax, [0x00921F4C]
    c.esp = c.esp - 0x8u;  // 0066A9A5 sub esp, 0x08
    if (c.eax != 0) {  // 0066A9AA jz 0x0066A9B1
        c.ecx = c.eax + 0x4u;  // 0066A9AC lea ecx, [eax+0x04]
        goto loc_0066A9B3;  // 0066A9AF jmp 0x0066A9B3
    }
    c.ecx = 0u;  // 0066A9B1 xor ecx, ecx
loc_0066A9B3:
    c.xmm[0] = X86Xmm{};  // 0066A9B3 xorps xmm0, xmm0
    SetLow8(c.eax, 0x1u);  // 0066A9B6 mov al, 0x01
    W8(c.esp + 0x2u, uint8_t((c.eax & 0xFF)));  // 0066A9B8 mov byte ptr [esp+0x02], al
    W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 0066A9BC mov byte ptr [esp+0x03], al
    c.eax = c.esp + 0x2u;  // 0066A9C0 lea eax, [esp+0x02]
    Push(c, c.eax);  // 0066A9C4 push eax
    c.edx = c.esp + 0x7u;  // 0066A9C5 lea edx, [esp+0x07]
    Push(c, c.edx);  // 0066A9C9 push edx
    c.eax = c.esp + 0xCu;  // 0066A9CA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0066A9CE push eax
    Push(c, c.ecx);  // 0066A9CF push ecx
    c.ecx = R32(c.ecx);  // 0066A9D0 mov ecx, [ecx]
    c.eax = c.esp;  // 0066A9D2 mov eax, esp
    Push(c, 0x141890u);  // 0066A9D4 push 0x141890
    Push(c, 0x0u);  // 0066A9D9 push 0x00
    Push(c, 0x0u);  // 0066A9DB push 0x00
    Push(c, 0x0u);  // 0066A9DD push 0x00
    Push(c, 0x0u);  // 0066A9DF push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066A9E1 movss [esp+0x28], xmm0
    W32(c.eax, c.ecx);  // 0066A9E7 mov [eax], ecx
    CallAt(c, 0x00690C20, 0x0066A9EE);  // 0066A9E9 call 0x00690C20
    c.eax = R32(0x921F4Cu);  // 0066A9EE mov eax, [0x00921F4C]
    c.esp = c.esp + 0x24u;  // 0066A9F3 add esp, 0x24
    if (c.eax != 0) {  // 0066A9F8 jz 0x0066A9FF
        c.eax = c.eax + 0x4u;  // 0066A9FA add eax, 0x04
        goto loc_0066AA01;  // 0066A9FD jmp 0x0066AA01
    }
    c.eax = 0u;  // 0066A9FF xor eax, eax
loc_0066AA01:
    c.edx = R32(c.eax);  // 0066AA01 mov edx, [eax]
    c.ecx = 0x8BC1F9E3u;  // 0066AA03 mov ecx, 0x8BC1F9E3
    Push(c, c.ecx);  // 0066AA08 push ecx
    Push(c, c.ecx);  // 0066AA09 push ecx
    c.ecx = c.esp;  // 0066AA0A mov ecx, esp
    W32(c.ecx, c.edx);  // 0066AA0C mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0066AA13);  // 0066AA0E call 0x0011E570
    c.esp = c.esp + 0x10u;  // 0066AA13 add esp, 0x10
    return Ret(c);  // 0066AA16 ret
}

// BroLvl_troina_Call (0066DDF0): calls 0x668E60; in an SEH frame, its script strings released
void BroLvl_troina_Call(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0066DDF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066DDF6 push 0xFFFFFFFF
    Push(c, 0x359622u);  // 0066DDF8 push 0x359622
    Push(c, c.eax);  // 0066DDFD push eax
    W32(c.fs_base, c.esp);  // 0066DDFE mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 0066DE05 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x30u);  // 0066DE0A mov ecx, [esp+0x30]
    Push(c, c.eax);  // 0066DE0E push eax
    c.eax = R32(c.esp + 0x28u);  // 0066DE0F mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0066DE13 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0066DE14 mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0066DE18 sub esp, 0x0C
    c.edx = c.esp;  // 0066DE1B mov edx, esp
    W32(c.edx, c.eax);  // 0066DE1D mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 0066DE1F mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 0066DE23 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0066DE26 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0066DE27 mov [edx+0x08], eax
    c.edx = c.esp + 0x38u;  // 0066DE2A lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0066DE2E mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0066DE30 mov [esp+0x48], esp
    Push(c, c.edx);  // 0066DE34 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0066DE35 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0066DE42);  // 0066DE3D call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0066DE42 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0066DE46 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0066DE4A sub esp, 0x0C
    c.eax = c.esp;  // 0066DE4D mov eax, esp
    W32(c.eax, c.ecx);  // 0066DE4F mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0066DE51 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0066DE55 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 0066DE58 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0066DE5C push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0066DE5D mov [eax+0x08], ecx
    c.eax = c.esp;  // 0066DE60 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0066DE62 mov [esp+0x58], esp
    W32(c.eax, c.edx);  // 0066DE66 mov [eax], edx
    CallAt(c, 0x00668E60, 0x0066DE6D);  // 0066DE68 call 0x00668E60
    x86_trap(c, 0x66DE6D, "int3");  // 0066DE6D int3
}

// BroLvl_troina_Call_674DE0 (00674DE0): calls 0x674C60; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Call, 0x00626F50, of PIANLUPO)
void BroLvl_troina_Call_674DE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00674DE0 push 0xFFFFFFFF
    Push(c, 0x359DF6u);  // 00674DE2 push 0x359DF6
    c.eax = R32(c.fs_base);  // 00674DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00674DED push eax
    W32(c.fs_base, c.esp);  // 00674DEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00674DF5 push ecx
    c.eax = R32(0x922EA4u);  // 00674DF6 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 00674DFB mov edx, [esp+0x20]
    Push(c, c.eax);  // 00674DFF push eax
    Push(c, c.ecx);  // 00674E00 push ecx
    c.ecx = R32(0x922E84u);  // 00674E01 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00674E07 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00674E09 mov [esp+0x08], esp
    Push(c, c.edx);  // 00674E0D push edx
    Push(c, c.ecx);  // 00674E0E push ecx
    W32(c.eax, c.ecx);  // 00674E0F mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 00674E11 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00674E15 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00674E17 mov [esp+0x30], esp
    Push(c, c.eax);  // 00674E1B push eax
    W32(c.esp + 0x20u, 0x0u);  // 00674E1C mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00674E29);  // 00674E24 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 00674E29 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00674E2D mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00674E31 push ecx
    Push(c, c.ecx);  // 00674E32 push ecx
    c.eax = c.esp;  // 00674E33 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00674E35 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00674E39 mov [eax], edx
    CallAt(c, 0x00674C60, 0x00674E40);  // 00674E3B call 0x00674C60
    c.esp = c.esp + 0x18u;  // 00674E40 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00674E43 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00674E47 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00674E54);  // 00674E4F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00674E54 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00674E58 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00674E5F add esp, 0x10
    return Ret(c);  // 00674E62 ret
}

// BroLvl_troina_Call_6750A0 (006750A0): calls 0x674F10; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Call_6271C0, 0x006271C0, of PIANLUPO)
void BroLvl_troina_Call_6750A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006750A0 push 0xFFFFFFFF
    Push(c, 0x359E34u);  // 006750A2 push 0x359E34
    c.eax = R32(c.fs_base);  // 006750A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006750AD push eax
    W32(c.fs_base, c.esp);  // 006750AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006750B5 push ecx
    c.eax = R32(0x922EA4u);  // 006750B6 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 006750BB mov edx, [esp+0x20]
    Push(c, c.eax);  // 006750BF push eax
    Push(c, c.ecx);  // 006750C0 push ecx
    c.ecx = R32(0x922E84u);  // 006750C1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006750C7 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006750C9 mov [esp+0x08], esp
    Push(c, c.ecx);  // 006750CD push ecx
    W32(c.eax, c.ecx);  // 006750CE mov [eax], ecx
    c.eax = c.esp;  // 006750D0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006750D2 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 006750D6 push ecx
    W32(c.eax, c.edx);  // 006750D7 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 006750D9 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 006750DD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 006750DF mov [esp+0x30], esp
    Push(c, c.eax);  // 006750E3 push eax
    W32(c.esp + 0x20u, 0x0u);  // 006750E4 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x006750F1);  // 006750EC call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006750F1 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 006750F5 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 006750F9 push ecx
    Push(c, c.ecx);  // 006750FA push ecx
    c.eax = c.esp;  // 006750FB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006750FD mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00675101 mov [eax], edx
    CallAt(c, 0x00674F10, 0x00675108);  // 00675103 call 0x00674F10
    c.esp = c.esp + 0x18u;  // 00675108 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0067510B lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0067510F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067511C);  // 00675117 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0067511C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00675120 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00675127 add esp, 0x10
    return Ret(c);  // 0067512A ret
}

// BroLvl_troina_EndOn_StartThreadFunctor1_end_passive (006798B0): calls the script interface's Scr_EndOn, Scr_StartThreadFunctor1, Scr_Wait, Scr_WaitTill, Scr_HashName ("end_passive"), the script interface's Scr_QueueNotify, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c (notify hashes 0x3F000000, 0x4B095440)
void BroLvl_troina_EndOn_StartThreadFunctor1_end_passive(X86Context& c) {
    Push(c, c.esi);  // 006798B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006798B1 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 006798B5 push 0x6730AE8
    Push(c, c.esi);  // 006798BA push esi
    CallAt(c, R32(0x922188u), 0x006798C1);  // 006798BB call [0x00922188]
    c.esp = c.esp + 0x4u;  // 006798C1 add esp, 0x04
    c.eax = c.esp;  // 006798C4 mov eax, esp
    Push(c, 0x6746B0u);  // 006798C6 push 0x6746B0
    Push(c, 0x0u);  // 006798CB push 0x00
    Push(c, 0x0u);  // 006798CD push 0x00
    Push(c, 0x0u);  // 006798CF push 0x00
    Push(c, 0x0u);  // 006798D1 push 0x00
    W32(c.eax, c.esi);  // 006798D3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006798DA);  // 006798D5 call 0x0011A910
    Push(c, 0x3F000000u);  // 006798DA push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006798E4);  // 006798DF call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006798E4 add esp, 0x1C
    c.eax = 0x32304Cu;  // 006798E7 mov eax, 0x32304C
    Push(c, c.eax);  // 006798EC push eax
    Push(c, c.ecx);  // 006798ED push ecx
    c.eax = c.esp;  // 006798EE mov eax, esp
    W32(c.eax, c.esi);  // 006798F0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006798F7);  // 006798F2 call 0x0011E570
    c.eax = c.esp + 0x10u;  // 006798F7 lea eax, [esp+0x10]
    Push(c, 0x814700u);  // 006798FB push 0x814700
    Push(c, c.eax);  // 00679900 push eax
    CallAt(c, 0x0011D890, 0x00679906);  // 00679901 call 0x0011D890
    c.ecx = R32(c.eax);  // 00679906 mov ecx, [eax]
    Push(c, c.ecx);  // 00679908 push ecx
    Push(c, c.esi);  // 00679909 push esi
    CallAt(c, R32(0x9221A4u), 0x00679910);  // 0067990A call [0x009221A4]
    Push(c, 0x0u);  // 00679910 push 0x00
    Push(c, c.esi);  // 00679912 push esi
    CallAt(c, R32(0x922D14u), 0x00679919);  // 00679913 call [0x00922D14]
    Push(c, 0x0u);  // 00679919 push 0x00
    Push(c, c.esi);  // 0067991B push esi
    CallAt(c, R32(0x922D24u), 0x00679922);  // 0067991C call [0x00922D24]
    Push(c, 0x4B095440u);  // 00679922 push 0x4B095440
    Push(c, c.esi);  // 00679927 push esi
    CallAt(c, R32(0x922C8Cu), 0x0067992E);  // 00679928 call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 0067992E add esp, 0x30
    c.esi = Pop(c);  // 00679931 pop esi
    return Ret(c);  // 00679932 ret
}

// BroLvl_troina_EndOn_C5121AEE_IsDefined_TROINA (0067A0F0): calls the script interface's Scr_EndOn (2 times), ScrField_C5121AEE_IsDefined_TROINA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, Scr_Wait
void BroLvl_troina_EndOn_C5121AEE_IsDefined_TROINA(X86Context& c) {
    Push(c, c.esi);  // 0067A0F0 push esi
    Push(c, c.edi);  // 0067A0F1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0067A0F2 mov edi, [esp+0x0C]
    Push(c, 0xA79D83C5u);  // 0067A0F6 push 0xA79D83C5
    Push(c, c.edi);  // 0067A0FB push edi
    CallAt(c, R32(0x922188u), 0x0067A102);  // 0067A0FC call [0x00922188]
    Push(c, 0x6730AE8u);  // 0067A102 push 0x6730AE8
    Push(c, c.edi);  // 0067A107 push edi
    CallAt(c, R32(0x922188u), 0x0067A10E);  // 0067A108 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0067A10E add esp, 0x10
loc_0067A111:
    Push(c, c.ecx);  // 0067A111 push ecx
    c.eax = c.esp;  // 0067A112 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0067A114 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 0067A118 mov [eax], edi
    CallAt(c, 0x00675B20, 0x0067A11F);  // 0067A11A call 0x00675B20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0067A11F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0067A121 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0067A156;  // 0067A126 jz 0x0067A156
    c.esi = 0u;  // 0067A128 xor esi, esi
    c.ebx = c.ebx;  // 0067A12A lea ebx, [ebx]
loc_0067A130:
    Push(c, c.edi);  // 0067A130 push edi
    CallAt(c, 0x0011DB20, 0x0067A136);  // 0067A131 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0067A136 add esp, 0x04
    if (c.eax == 0) {  // 0067A13B jnz 0x0067A142
        c.eax = 0x922E94u;  // 0067A13D mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 0067A142 push 0xC5121AEE
    c.ecx = c.eax;  // 0067A147 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0067A14E);  // 0067A149 call 0x0045CD50
    if (int32_t(c.esi) >= int32_t(R32(c.eax + 0x8u))) goto loc_0067A156;  // 0067A151 jnl 0x0067A156
    c.esi = c.esi + 1u;  // 0067A153 inc esi
    goto loc_0067A130;  // 0067A154 jmp 0x0067A130
loc_0067A156:
    Push(c, 0x0u);  // 0067A156 push 0x00
    CallAt(c, 0x0011E4F0, 0x0067A15D);  // 0067A158 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067A15D add esp, 0x04
    goto loc_0067A111;  // 0067A160 jmp 0x0067A111
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00663CA0) { decomp::BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav(ctx); }
DECOMP_FUNC(00665270) { decomp::BroLvl_troina_ForceShoot(ctx); }
DECOMP_FUNC(006666E0) { decomp::BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_6666E0(ctx); }
DECOMP_FUNC(00667140) { decomp::BroLvl_troina_GetAngles_GetOrigin(ctx); }
DECOMP_FUNC(006671D0) { decomp::BroLvl_troina_GetAngles_GetOrigin_6671D0(ctx); }
DECOMP_FUNC(00667970) { decomp::BroLvl_troina_MusicStop_Wait_TRO_E01_MXBG_Intro_wav_667970(ctx); }
DECOMP_FUNC(00667DF0) { decomp::BroLvl_troina_PlaySoundWithNotify_Wait_TRO_E12L06_KEL_88InTheChu(ctx); }
DECOMP_FUNC(0066A9A0) { decomp::BroLvl_troina_StartThread_ent_f_b_b_TROINA_WaitTill(ctx); }
DECOMP_FUNC(0066DDF0) { decomp::BroLvl_troina_Call(ctx); }
DECOMP_FUNC(00674DE0) { decomp::BroLvl_troina_Call_674DE0(ctx); }
DECOMP_FUNC(006750A0) { decomp::BroLvl_troina_Call_6750A0(ctx); }
DECOMP_FUNC(006798B0) { decomp::BroLvl_troina_EndOn_StartThreadFunctor1_end_passive(ctx); }
DECOMP_FUNC(0067A0F0) { decomp::BroLvl_troina_EndOn_C5121AEE_IsDefined_TROINA(ctx); }
